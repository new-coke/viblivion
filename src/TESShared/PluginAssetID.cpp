#include "TESShared/PluginAssetID.h"
#include "Port/Platform.h"
#if defined(__linux__) && defined(VIBLIVION_SDL)
#include "Oblivion/Misc/Main.h"
#include <SDL_events.h>
#endif
#include "TESShared/TerrainLODFallback.h"
#include "TESShared/PluginFormID.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/TESLand.h"
#include "TESShared/DistantLODLoader.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "TESShared/FileIO/Archive.h"
#include "TESShared/FileIO/FileFinder.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <iterator>
#include <tuple>
#include <unordered_map>
#include <vector>

namespace
{
    struct Placement
    {
        uint32_t world;
        uint32_t base;
        uint32_t local;
        NiPoint3 position;
        NiPoint3 rotation;
        float scale;
        bool distant;
    };
    using Cell = std::tuple<uint32_t, int, int>;
    using TerrainKey = std::tuple<uint32_t, int, int>;
    void pumpEvents()
    {
#if defined(__linux__) && defined(VIBLIVION_SDL)
        if (appMain && GetCurrentThreadId() == appMain->GetThread())
            SDL_PumpEvents();
#else
        port::PumpLoadWindowEvents();
#endif
    }

    struct FaceDirectory
    {
        bool complete = false;
        std::unordered_map<uint32_t, std::set<uint32_t>> candidates;

        void Add(const char* path)
        {
            const char* slash = strrchr(path, '\\');
            const char* name = slash ? slash + 1 : path;
            if (strlen(name) != 14 || name[8] != '_' || name[9] < '0' || name[9] > '2' ||
                _stricmp(name + 10, ".dds") || strspn(name, "0123456789ABCDEFabcdef") != 8)
                return;
            const uint32_t id = static_cast<uint32_t>(strtoul(name, nullptr, 16));
            candidates[(id & PluginFormID::LocalMask) | (uint32_t(name[9] - '0') << 24)].insert(id);
        }

        explicit FaceDirectory(const char* plugin)
        {
            char pattern[MAX_PATH];
            const int length = snprintf(pattern, sizeof(pattern), "Data\\Textures\\Faces\\%s\\*.dds", plugin);
            if (length < 0 || size_t(length) >= sizeof(pattern)) return;
            WIN32_FIND_DATAA entry;
            HANDLE found = FindFirstFileA(pattern, &entry);
            if (found != INVALID_HANDLE_VALUE)
            {
                do
                {
                    if (!(entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) Add(entry.cFileName);
                } while (FindNextFileA(found, &entry));
                FindClose(found);
            }
            BSSimpleList<const char*> names;
            ArchiveManager::AddToFileList(&names, pattern, pattern, ARCHIVE_TYPE_TEXTURES, &complete);
            for (auto* p = &names; p && p->m_item; p = p->m_pkNext)
            {
                Add(p->m_item);
                delete[] p->m_item;
            }
        }
    };

    struct AssetReader : TESFile
    {
        using TESFile::TESFile;
        ~AssetReader() { FreeDecompressedBuffer(); }
    };

    struct LandRecord
    {
        mutable std::shared_ptr<AssetReader> source;
        uint32_t offset;
        mutable std::unique_ptr<TerrainLODCell> parsed;

        const TerrainLODCell* Read() const
        {
            if (source)
            {
                if (source->SetOffset(offset) && source->GetTESForm() == LAND_ID &&
                    !(source->GetFormData()->flags & (0x1000 | 0x20)))
                {
                    auto cell = std::make_unique<TerrainLODCell>();
                    if (cell->Read(*source)) parsed = std::move(cell);
                }
                source.reset();
            }
            return parsed.get();
        }
    };

    struct Assets
    {
        uint32_t primary = PluginFormID::Invalid;
        uint32_t mergedSlot = PluginFormID::Invalid;
        uint32_t mergedBakedSlot = PluginFormID::Invalid;
        std::map<Cell, std::vector<Placement>> cells;
        std::array<std::map<TerrainKey, std::set<uint32_t>>, 3> tiles;
        std::map<uint32_t, std::vector<uint32_t>> worldsPerLocal;
        std::map<Cell, LandRecord> land;
        std::set<TerrainKey> populatedTiles;
        mutable std::map<TerrainKey, std::shared_ptr<const TerrainLODFallback>> fallback;
        mutable std::map<uint32_t, TerrainLODCell::RGB> materialColors;
        mutable std::mutex cacheMutex;
        mutable std::array<std::map<TerrainKey, uint32_t>, 3> resolvedTiles;
        mutable std::map<std::pair<uint32_t, int>, uint32_t> faces;
        std::unordered_map<uint32_t, FaceDirectory> faceDirectories;
    };
    std::shared_ptr<const Assets> assets = std::make_shared<Assets>();

    int cellCoord(float value)
    {
        return static_cast<int>(std::floor(value / 4096.f));
    }

    void indexReferences(TESFile& plugin, TESDataHandler& data, Assets& index,
                         std::unordered_map<uint32_t, Placement>& winners)
    {
        auto source = std::make_shared<AssetReader>(plugin.GetPath(), plugin.GetFilename(), NiFile::READ_ONLY);
        auto& reader = *source;
        reader.SetCompileIndex(plugin.GetCompileIndex());
        if (!reader.GenIndexTable(data.GetFileList(), false) || !reader.OpenTES(NiFile::READ_ONLY, false))
            return;
        // NextForm reads the first chunk and inflates compressed records even when only the header is needed.
        const std::string path = std::string(plugin.GetPath()) + plugin.GetFilename();
        std::unique_ptr<FILE, decltype(&fclose)> headers(fopen(path.c_str(), "rb"), fclose);
        if (!headers) return;
        char buffer[16384];
        uint32_t start = 0, end = 0, records = 0;
        const uint32_t size = reader.GetFileSize();
        uint32_t world = 0;
        int cellX = 0, cellY = 0;
        bool exteriorCell = false;
        bool distantGroup = false;
        for (uint32_t next = 0; size - next >= sizeof(FORM);)
        {
            if (!(records++ & 255)) pumpEvents();
            const uint32_t offset = next;
            if (offset + sizeof(FORM) > end)
            {
                start = offset;
                const uint32_t bytes = (std::min)(size - start, uint32_t(sizeof(buffer)));
                if (_fseeki64(headers.get(), start, SEEK_SET) || fread(buffer, 1, bytes, headers.get()) != bytes)
                    break;
                end = start + bytes;
            }
            FORM header;
            memcpy(&header, buffer + (offset - start), sizeof(header));
            const auto type = TESForm::GetFormTypeFromFormString(header.form);
            next += sizeof(FORM);
            if (type == GRUP_ID)
            {
                if (header.length < sizeof(FORM) || header.length > size - offset) break;
                distantGroup = header.iFormID == 10;
                if (header.iFormID == 0)
                {
                    world = 0;
                    if (header.flags != formEnumString[WRLD_ID].iFormString &&
                        (header.flags != formEnumString[CELL_ID].iFormString || winners.empty()))
                        next = offset + header.length;
                }
                else if (header.iFormID == 1)
                {
                    world = reader.ResolveFileFormID(header.flags);
                    exteriorCell = false;
                }
                else if (!world && header.iFormID == 9)
                    next = offset + header.length;
                continue;
            }
            if (type == TOFT_ID) continue; // TESFile::GetNextForm advances by the header alone for TOFT.
            if (header.length > size - next) break;
            next += header.length;
            if (type == CELL_ID && world)
            {
                distantGroup = false;
                exteriorCell = false;
                if (!reader.SetOffset(offset) || reader.GetTESForm() != CELL_ID) break;
                do
                {
                    if (reader.GetTESChunk() == XCLC_ID && reader.GetChunkSize() == 8)
                    {
                        int32_t xy[2];
                        exteriorCell = reader.GetChunkData(xy, 8);
                        if (exteriorCell)
                        {
                            cellX = xy[0];
                            cellY = xy[1];
                        }
                        break;
                    }
                } while (reader.NextChunk());
            }
            else if (type == LAND_ID && world && exteriorCell && !(header.flags & 0x1000))
            {
                const Cell cell{world, cellX, cellY};
                if (header.flags & 0x20) index.land.erase(cell);
                else index.land[cell] = {source, offset, {}};
            }
            else if (type == REFR_ID && !(header.flags & 0x1000))
            {
                const auto id = reader.ResolveFileFormID(header.iFormID);
                winners.erase(id);
                DISTANT_3D_REF_DATA ref{};
                if (world && !(header.flags & (0x20 | 0x800)) && reader.SetOffset(offset) &&
                    TESObjectREFR::GetDistant3DDataFromFile(&reader, &ref))
                {
                    const uint32_t base = ref.pBaseObj->GetFormID();
                    auto key = PluginFormID::Decode(base);
                    if (key.slot != PluginFormID::Invalid && std::isfinite(ref.PosNorm.x) &&
                        std::isfinite(ref.PosNorm.y) && std::abs(ref.PosNorm.x) < 134217728.f &&
                        std::abs(ref.PosNorm.y) < 134217728.f)
                    {
                        winners.emplace(id,
                                        Placement{world, base, key.local, ref.PosNorm, ref.Rotation, ref.fScaleColor,
                                                  distantGroup || (header.flags & 0x8000) != 0 ||
                                                      ref.pBaseObj->GetFormType() == TREE_ID});
                    }
                }
            }
        }
    }

    void addTile(Assets& index, const char* name)
    {
        const char* slash = strrchr(name, '\\');
        if (slash)
            name = slash + 1;
        int id, x, y;
        char suffix[16], extra;
        if (sscanf(name, "%d.%d.%d.32%15s%c", &id, &x, &y, suffix, &extra) != 4)
            return;
        auto kind = PluginAssetID::Mesh;
        if (!_stricmp(suffix, "_FN.dds"))
            kind = PluginAssetID::Normal;
        else if (!_stricmp(suffix, ".dds"))
            kind = PluginAssetID::Diffuse;
        else if (_stricmp(suffix, ".nif"))
            return;
        index.tiles[kind][{uint32_t(id) & PluginFormID::LocalMask, x, y}].insert(uint32_t(id));
    }

    void indexTerrain(Assets& index, const char* pattern, ARCHIVE_TYPE type)
    {
        WIN32_FIND_DATAA entry;
        HANDLE found = FindFirstFileA(pattern, &entry);
        if (found != INVALID_HANDLE_VALUE)
        {
            do
            {
                addTile(index, entry.cFileName);
            } while (FindNextFileA(found, &entry));
            FindClose(found);
        }
        BSSimpleList<const char*> names;
        ArchiveManager::AddToFileList(&names, pattern, pattern, type);
        for (auto* p = &names; p && p->m_item; p = p->m_pkNext)
        {
            addTile(index, p->m_item);
            delete[] p->m_item;
        }
    }

    uint32_t archiveWorld(const char* path, const std::vector<uint32_t>& worlds, ARCHIVE_TYPE type)
    {
        if (!FileFinder::pFinder || FileFinder::pFinder->Exist(path, nullptr, 0, type) != FileFinder::ARCHIVE)
            return PluginFormID::Invalid;
        Archive* archive = ArchiveManager::GetArchiveForFile(path, type);
        if (!archive)
            return PluginFormID::Invalid;
        char archiveStem[_MAX_FNAME];
        _splitpath_s(archive->FileName(), nullptr, 0, nullptr, 0, archiveStem, sizeof(archiveStem), nullptr, 0);
        uint32_t match = PluginFormID::Invalid;
        size_t longest = 0;
        for (uint32_t id : worlds)
        {
            TESForm* form = TESForm::GetFormByNumericID(id);
            TESFile* owner = form ? form->GetFile(0) : nullptr;
            if (!owner)
                continue;
            char stem[_MAX_FNAME];
            _splitpath_s(owner->GetFilename(), nullptr, 0, nullptr, 0, stem, sizeof(stem), nullptr, 0);
            size_t n = strlen(stem);
            if (!n || n < longest || _strnicmp(archiveStem, stem, n) ||
                (archiveStem[n] && _strnicmp(archiveStem + n, " - ", 3)))
                continue;
            match = n == longest ? PluginFormID::Invalid : id;
            longest = n;
        }
        return match;
    }

    // Compare vertices on the half-cell lattice against the active LAND records.
    // Adjacent cells share their boundary samples, including at negative coordinates.
    enum class TerrainFit { Match, Conflict, Unknown };

    TerrainFit matchesLandscape(const Assets& index, uint32_t world, int x, int y, NiTriStrips& mesh)
    {
        std::lock_guard<std::mutex> lock(index.cacheMutex);
        std::set<std::pair<int, int>> matched;
        const NiPoint3 tileOrigin(x * 4096.f, y * 4096.f, 0.f);
        for (unsigned i = 0; i < mesh.GetVertexCount(); ++i)
        {
            const NiPoint3 v = mesh.GetLocalTransform() * mesh.GetVertices()[i] - tileOrigin;
            if (!(v.x >= -1 && v.x <= 131073 && v.y >= -1 && v.y <= 131073 && std::isfinite(v.z)))
                continue;
            int ix = int(std::round(v.x / 2048.f)), iy = int(std::round(v.y / 2048.f));
            if (std::abs(v.x - ix * 2048) > 1 || std::abs(v.y - iy * 2048) > 1)
                continue;
            for (int dx = 0; dx <= 1 - (ix % 2); ++dx)
                for (int dy = 0; dy <= 1 - (iy % 2); ++dy)
                {
                    auto cell = index.land.find({world, x + ix / 2 - dx, y + iy / 2 - dy});
                    if (cell == index.land.end()) continue;
                    auto* land = cell->second.Read();
                    if (!land) continue;
                    float height = land->heights[(iy % 2 + 2 * dy) * 3 + ix % 2 + 2 * dx];
                    if (std::abs(height - v.z) > 16)
                        return TerrainFit::Conflict;
                    matched.emplace(ix, iy);
                }
        }
        if (matched.size() >= 3)
        {
            auto it = matched.begin();
            auto a = *it++, b = *it++;
            for (; it != matched.end(); ++it)
                if ((b.first-a.first)*(it->second-a.second) != (b.second-a.second)*(it->first-a.first))
                    return TerrainFit::Match;
        }
        return TerrainFit::Unknown;
    }

    bool wanted(TESBoundObject& object, GridDistant::LoadType type)
    {
        return type == GridDistant::LOAD_BOTH ||
               type == (object.GetFormType() == TREE_ID ? GridDistant::LOAD_TREES : GridDistant::LOAD_OBJECTS);
    }

    void append(DISTANT_LOD_DATA& out, TESBoundObject* base, const NiPoint3& pos, const NiPoint3& rot, float scale)
    {
        if (!base || !wanted(*base, out.iWhatToLoad))
            return;
        DISTANT_3D_DATA* group = nullptr;
        if (!out.DataMap.GetAt(base, group))
        {
            group = new DISTANT_3D_DATA;
            group->iCount = 0;
            group->Locations.SetGrowBy(96);
            group->Rotations.SetGrowBy(96);
            group->Colors.SetGrowBy(32);
            out.DataMap.SetAt(base, group);
        }
        // The renderer stores three coordinates per instance in a 16-bit NiTArray.
        if (group->iCount >= (UINT16_MAX - 96) / 3)
            return;
        group->Locations.Add(pos.x);
        group->Locations.Add(pos.y);
        group->Locations.Add(pos.z);
        group->Rotations.Add(rot.x);
        group->Rotations.Add(rot.y);
        group->Rotations.Add(rot.z);
        group->Colors.Add(scale);
        ++group->iCount;
    }

    const Placement* matchPlacement(const std::vector<Placement>& refs, uint32_t local, const NiPoint3& pos,
                                    const NiPoint3& rot)
    {
        const Placement* found = nullptr;
        auto start = std::lower_bound(refs.begin(), refs.end(), local,
                                      [](const Placement& ref, uint32_t id) { return ref.local < id; });
        for (; start != refs.end() && start->local == local; ++start)
        {
            const Placement& r = *start;
            // LOD generators pack ground-normal fractions into the position.
            if (!(std::abs(r.position.x - pos.x) <= 2 && std::abs(r.position.y - pos.y) <= 2 &&
                  std::abs(r.position.z - pos.z) <= 2 && std::abs(r.rotation.x - rot.x) < 0.001f &&
                  std::abs(r.rotation.y - rot.y) < 0.001f && std::abs(r.rotation.z - rot.z) < 0.001f))
                continue;
            if (found)
                return nullptr;
            found = &r;
        }
        return found;
    }

    bool byLocal(const Placement& lhs, const Placement& rhs)
    {
        return lhs.local < rhs.local;
    }

    const std::vector<Placement>& cellReferences(const Assets& index, TESWorldSpace* world, int x, int y)
    {
        static const std::vector<Placement> empty;
        if (!world)
            return empty;
        auto it = index.cells.find({world->GetFormID(), x, y});
        return it == index.cells.end() ? empty : it->second;
    }

    // slowLODGen records the original two-digit mod index in the TES4 description.
    uint32_t mergedBakedSlot(const TESFile& plugin)
    {
        const char marker[] = "load order position ";
        const char* slot = strstr(plugin.GetDescription(), marker);
        if (!slot)
            return PluginFormID::Invalid;
        slot += sizeof(marker) - 1;
        if (strspn(slot, "0123456789ABCDEFabcdef") != 2 || slot[2] != ' ')
            return PluginFormID::Invalid;
        const auto value = static_cast<uint32_t>(strtoul(slot, nullptr, 16));
        return value && value < 0xff ? value : PluginFormID::Invalid;
    }

    TESObjectSTAT* mergedCellModel(const Assets& index, uint32_t id, const DISTANT_LOD_DATA& cell)
    {
        if ((id >> 24) != index.mergedBakedSlot || !cell.pWorld)
            return nullptr;
        const auto form = PluginFormID::Find(index.mergedSlot, id & PluginFormID::LocalMask);
        auto* object = dynamic_cast<TESObjectSTAT*>(TESForm::GetFormByNumericID(form));
        if (!object || object->GetDeleted())
            return nullptr;
        // The queued .lod is named for the LOD world, including in child worldspaces.
        auto* parent = cell.pWorld->GetParent();
        auto* world = parent ? parent : cell.pWorld;
        char model[MAX_PATH];
        const int length = snprintf(model, sizeof(model), "MergedLOD\\%s_%d_%d.nif",
                                    world->GetFormEditorID(), cell.iX, cell.iY);
        return length > 0 && size_t(length) < sizeof(model) && !_stricmp(model, object->GetModel()) ? object : nullptr;
    }

    bool readRows(BSFile& file, DISTANT_LOD_DATA& out, const std::vector<Placement>& refs, const Assets& index,
                  std::set<const Placement*>& seen)
    {
        if (!file.Open(false, false))
            return false;
        uint32_t remaining = file.GetFileSize();
        auto read = [&](void* dest, uint32_t bytes) {
            if (bytes > remaining || file.NiBinaryStream::Read(dest, bytes) != bytes)
                return false;
            remaining -= bytes;
            return true;
        };
        uint32_t rows;
        if (!read(&rows, 4) || rows > remaining / 8)
            return false;
        bool placedMergedModel = false;
        for (uint32_t i = 0; i < rows; ++i)
        {
            uint32_t id, count;
            if (!read(&id, 4) || !read(&count, 4) || count > remaining / 28)
                return false;
            if (!count)
                continue;
            const bool fromPrimary = (id >> 24) == 0 && index.primary != PluginFormID::Invalid;
            auto* merged = count == 1 ? mergedCellModel(index, id, out) : nullptr;
            auto* base =
                fromPrimary && id
                    ? dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(PluginFormID::Find(index.primary, id)))
                    : nullptr;
            if ((fromPrimary && (!base || !wanted(*base, out.iWhatToLoad))) || (!fromPrimary && !merged && refs.empty()))
            {
                // Compressed BSA members have a separate physical cursor. Read
                // through it so short reads never publish a partial cell.
                uint32_t skip = count * 28;
                char discard[4096];
                while (skip)
                {
                    uint32_t n = (std::min)(skip, uint32_t(sizeof(discard)));
                    if (!read(discard, n))
                        return false;
                    skip -= n;
                }
                continue;
            }
            std::vector<NiPoint3> positions(count), rotations(count);
            std::vector<float> scales(count);
            static_assert(sizeof(NiPoint3) == 12, "LOD stores XYZ float triplets");
            if (!read(positions.data(), count * 12) || !read(rotations.data(), count * 12) ||
                !read(scales.data(), count * 4))
                return false;
            for (uint32_t j = 0; j < count; ++j)
            {
                // The generated STAT has no REFR. The cell file places it once at
                // the center, with ground-normal/color fractions packed into XYZ and scale.
                if (merged && std::abs(positions[j].x - (out.iX + 0.5f) * 4096.f) <= 1.f &&
                    std::abs(positions[j].y - (out.iY + 0.5f) * 4096.f) <= 1.f && std::isfinite(positions[j].z) &&
                    rotations[j] == NiPoint3::ZERO && std::floor(scales[j]) == 100.f)
                {
                    if (!placedMergedModel)
                        append(out, merged, positions[j], rotations[j], scales[j]);
                    placedMergedModel = true;
                    continue;
                }
                auto* r = matchPlacement(refs, id & PluginFormID::LocalMask, positions[j], rotations[j]);
                float scaleColor = scales[j];
                if (!fromPrimary)
                {
                    if (!r || !seen.insert(r).second)
                        continue;
                    base = dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(r->base));
                    // A replacement can match the old local ID and transform. Its winning
                    // REFR supplies the size; the baked fractional part is the LOD color.
                    const float percent = std::floor(r->scale);
                    const float color = scaleColor - std::floor(scaleColor);
                    const float packed = percent + color;
                    scaleColor = std::floor(packed) == percent ? packed : r->scale;
                }
                else if (r && base && r->base == base->GetFormID())
                    seen.insert(r);
                append(out, base, positions[j], rotations[j], scaleColor);
            }
        }
        return true;
    }
}

void PluginAssetID::IndexAssets(TESDataHandler& data)
{
    auto next = std::make_shared<Assets>();
    auto* master = data.GetListFile((char*)"Oblivion.esm");
    if (!master || master->GetCompileIndex() == PluginFormID::Invalid)
        master = data.GetListFile((char*)"OblivionSE.esm");
    if (master)
        next->primary = master->GetCompileIndex();
    std::unordered_map<uint32_t, Placement> winners;
    for (uint32_t i = 0; i < data.CountCompiled(); ++i)
    {
        TESFile* f = data.GetCompiledFile(i);
        next->faceDirectories.emplace(f->GetCompileIndex(), f->GetFilename());
        if (!_stricmp(f->GetFilename(), "MergedLOD.esm"))
        {
            next->mergedSlot = f->GetCompileIndex();
            next->mergedBakedSlot = mergedBakedSlot(*f);
        }
        if (f->GetCompileIndex() != next->primary)
            indexReferences(*f, data, *next, winners);
    }
    for (const auto& entry : next->land)
    {
        uint32_t world;
        int x, y;
        std::tie(world, x, y) = entry.first;
        next->populatedTiles.emplace(world, int(std::floor(x/32.0))*32, int(std::floor(y/32.0))*32);
    }
    for (const auto& item : winners)
    {
        const auto& r = item.second;
        next->cells[{r.world, cellCoord(r.position.x), cellCoord(r.position.y)}].push_back(r);
    }
    for (auto& item : next->cells)
        std::sort(item.second.begin(), item.second.end(), byLocal);
    for (auto* p = data.GetWorldSpaceList(); p && p->m_item; p = p->m_pkNext)
        next->worldsPerLocal[PluginFormID::Decode(p->m_item->GetFormID()).local].push_back(p->m_item->GetFormID());
    indexTerrain(*next, "Data\\Meshes\\Landscape\\LOD\\*.nif", ARCHIVE_TYPE_MESHES);
    indexTerrain(*next, "Data\\Textures\\LandscapeLOD\\Generated\\*.dds", ARCHIVE_TYPE_TEXTURES);
    std::atomic_store(&assets, std::shared_ptr<const Assets>(next));
}

void PluginAssetID::Clear()
{
    std::atomic_store(&assets, std::shared_ptr<const Assets>(std::make_shared<Assets>()));
}

uint32_t PluginAssetID::ForFace(TESForm& form, int part, const std::function<bool(uint32_t)>& exists)
{
    if (part < 0 || part > 2) return PluginFormID::Invalid;
    auto a = std::atomic_load(&assets);
    const auto key = PluginFormID::Decode(form.GetFormID());
    uint32_t authored = key.local;
    TESFile* source = form.GetFile(0);
    if (source) source->GetFileFormID(form.GetFormID(), authored);
    auto dir = a->faceDirectories.find(source ? source->GetCompileIndex() : PluginFormID::Invalid);
    if (dir == a->faceDirectories.end())
    {
        if (exists(authored)) return authored;
        return key.local != authored && exists(key.local) ? key.local : PluginFormID::Invalid;
    }
    const auto& directory = dir->second;
    const auto it = directory.candidates.find(key.local | (uint32_t(part) << 24));
    const auto* ids = it == directory.candidates.end() ? nullptr : &it->second;
    if (directory.complete)
    {
        if (!ids) return PluginFormID::Invalid;
        if (ids->count(authored)) return authored;
        if (ids->count(key.local)) return key.local;
        return key.slot != a->primary && ids->size() == 1 ? *ids->begin() : PluginFormID::Invalid;
    }

    // Hash-only BSAs support exact lookups but cannot enumerate baked slots.
    const auto cacheKey = std::make_pair(form.GetFormID(), part);
    {
        std::lock_guard<std::mutex> lock(a->cacheMutex);
        auto cached = a->faces.find(cacheKey);
        if (cached != a->faces.end()) return cached->second;
    }
    auto available = [&](uint32_t id) {
        if (ids && ids->count(id)) return true;
        char path[MAX_PATH];
        int n = snprintf(path, sizeof(path), "Textures\\Faces\\%s\\%08X_%d.dds", source->GetFilename(), id, part);
        return n > 0 && size_t(n) < sizeof(path) && ArchiveManager::FindFile(path, ARCHIVE_TYPE_TEXTURES);
    };
    uint32_t result = PluginFormID::Invalid;
    if (available(authored)) result = authored;
    else if (key.local != authored && available(key.local)) result = key.local;
    else if (key.slot != a->primary)
    {
        for (uint32_t slot = 1; slot <= 0xff; ++slot)
        {
            const auto id = (slot << 24) | key.local;
            if (id == authored || !available(id)) continue;
            if (result != PluginFormID::Invalid)
            {
                result = PluginFormID::Invalid;
                break;
            }
            result = id;
        }
    }
    std::lock_guard<std::mutex> lock(a->cacheMutex);
    return a->faces.emplace(cacheKey, result).first->second;
}

uint32_t PluginAssetID::ForTerrainTile(TESForm& world, int x, int y, TerrainFile kind)
{
    auto a = std::atomic_load(&assets);
    uint32_t worldID = world.GetFormID();
    auto key = PluginFormID::Decode(worldID);
    if (key.slot == a->primary)
        return key.local;
    auto candidates = a->tiles[kind].find({key.local, x, y});
    auto owners = a->worldsPerLocal.find(key.local);
    TESFile* source = world.GetFile(0);
    if (!source || candidates == a->tiles[kind].end() || owners == a->worldsPerLocal.end())
        return PluginFormID::Invalid;
    const TerrainKey tile{worldID, x, y};
    {
        std::lock_guard<std::mutex> lock(a->cacheMutex);
        auto cached = a->resolvedTiles[kind].find(tile);
        if (cached != a->resolvedTiles[kind].end())
            return cached->second;
    }
    uint32_t meshID = kind == Mesh ? PluginFormID::Invalid : ForTerrainTile(world, x, y, Mesh);
    uint32_t result = PluginFormID::Invalid;
    for (auto id : candidates->second)
    {
        // Index zero belongs to the game's master when it defines a same-local world.
        if (id == key.local && std::find(owners->second.begin(), owners->second.end(), id) != owners->second.end())
            continue;
        const char* format = kind == Mesh      ? "Data\\Meshes\\Landscape\\LOD\\%d.%02d.%02d.32.nif"
                             : kind == Diffuse ? "Data\\Textures\\LandscapeLOD\\Generated\\%d.%02d.%02d.32.dds"
                                               : "Data\\Textures\\LandscapeLOD\\Generated\\%d.%02d.%02d.32_FN.dds";
        char path[MAX_PATH];
        snprintf(path, sizeof(path), format, static_cast<int32_t>(id), x, y);
        bool matched = false;
        if (kind == Mesh)
        {
            BSStream stream;
            if (!stream.Load(path, nullptr) || !stream.GetObjectCount())
                continue;
            auto* mesh = dynamic_cast<NiTriStrips*>(stream.GetObjectAt(0));
            if (!mesh || !mesh->GetModelData() || !mesh->GetVertices())
                continue;
            matched = matchesLandscape(*a, worldID, x, y, *mesh) == TerrainFit::Match;
            if (matched)
                for (auto other : owners->second)
                    if (other != worldID && (PluginFormID::Decode(other).slot == a->primary ||
                        (a->populatedTiles.count({other, x, y}) &&
                         matchesLandscape(*a, other, x, y, *mesh) != TerrainFit::Conflict)))
                    {
                        matched = false;
                        break;
                    }
        }
        else if (meshID != PluginFormID::Invalid)
        {
            uint32_t named = archiveWorld(path, owners->second, ARCHIVE_TYPE_TEXTURES);
            matched = named == PluginFormID::Invalid ? id == meshID : named == worldID;
        }
        if (!matched)
            continue;
        if (result != PluginFormID::Invalid)
        {
            result = PluginFormID::Invalid;
            break;
        }
        result = id;
    }
    std::lock_guard<std::mutex> lock(a->cacheMutex);
    return a->resolvedTiles[kind].emplace(tile, result).first->second;
}

bool PluginAssetID::HasTerrainLand(uint32_t world, int x, int y)
{
    return std::atomic_load(&assets)->populatedTiles.count({world, x, y}) != 0;
}

std::shared_ptr<const TerrainLODFallback> PluginAssetID::GetTerrainFallback(uint32_t world, int x, int y)
{
    auto a = std::atomic_load(&assets);
    const TerrainKey key{world, x, y};
    if (!a->populatedTiles.count(key)) return {};
    std::lock_guard<std::mutex> lock(a->cacheMutex);
    auto it = a->fallback.find(key);
    if (it != a->fallback.end()) return it->second;
    std::shared_ptr<TerrainLODFallback> tile;
    for (int i = 0; i < 32; ++i)
        for (auto cell = a->land.lower_bound({world, x+i, y}); cell != a->land.end(); ++cell)
        {
            uint32_t w;
            int cx, cy;
            std::tie(w, cx, cy) = cell->first;
            if (w != world || cx != x+i || cy >= y+32) break;
            if (auto* land = cell->second.Read())
            {
                if (!tile) tile = std::make_shared<TerrainLODFallback>();
                tile->AddCell(i, cy-y, *land, a->materialColors);
            }
        }
    return a->fallback.emplace(key, tile).first->second;
}

bool PluginAssetID::HasDistantReferences(TESWorldSpace& world, int x, int y)
{
    auto a = std::atomic_load(&assets);
    auto hasDistant = [&](TESWorldSpace* w) {
        const auto& refs = cellReferences(*a, w, x, y);
        return std::any_of(refs.begin(), refs.end(), [](const Placement& r) { return r.distant; });
    };
    return hasDistant(&world) || hasDistant(world.GetParent());
}

bool PluginAssetID::ReadDistantCell(BSFile* input, DISTANT_LOD_DATA& out)
{
    std::unique_ptr<BSFile> file(input);
    auto a = std::atomic_load(&assets);
    const auto& child = cellReferences(*a, out.pWorld, out.iX, out.iY);
    const auto& parent = cellReferences(*a, out.pWorld ? out.pWorld->GetParent() : nullptr, out.iX, out.iY);
    std::vector<Placement> combined;
    if (!child.empty() && !parent.empty())
    {
        combined.reserve(child.size() + parent.size());
        std::merge(child.begin(), child.end(), parent.begin(), parent.end(), std::back_inserter(combined), byLocal);
    }
    const auto& refs = !combined.empty() ? combined : child.empty() ? parent : child;
    std::set<const Placement*> seen;
    DISTANT_LOD_DATA staged;
    staged.pWorld = out.pWorld;
    staged.iX = out.iX;
    staged.iY = out.iY;
    staged.iWhatToLoad = out.iWhatToLoad;
    bool valid = file && readRows(*file, staged, refs, *a, seen);
    if (valid)
    {
        void* pos = staged.DataMap.GetFirstPos();
        while (pos)
        {
            TESBoundObject* key;
            DISTANT_3D_DATA* value;
            staged.DataMap.GetNext(pos, key, value);
            out.DataMap.SetAt(key, value);
        }
        staged.DataMap.RemoveAll();
    }
    for (const auto& r : refs)
        if (r.distant && (!valid || !seen.count(&r)))
            append(out, dynamic_cast<TESBoundObject*>(TESForm::GetFormByNumericID(r.base)), r.position, r.rotation,
                   r.scale);
    return valid || out.DataMap.GetCount() != 0;
}
