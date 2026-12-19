#include "TESShared/TerrainLODFallback.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "BSShared/BSArchive.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDDSReader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include <algorithm>
#include <cmath>
#include <memory>

bool TerrainLODCell::Read(TESFile& file)
{
    bool hasHeights = false;
    tint.fill({255, 255, 255});
    FILE_TEX_DATA layer{};
    layer.cBlock = 4;
    do
    {
        const auto kind = file.GetTESChunk();
        if (kind == VHGT_ID)
        {
            HGT_STRUCT h{};
            if (file.GetChunkSize() < 4 + 1089 || file.GetChunkSize() > sizeof(h) || !file.GetChunkData(&h, sizeof(h)))
                continue;
            float first = h.fOrigin;
            for (int y = 0; y <= 32; ++y)
            {
                first += static_cast<int8_t>(h.pVdelta[y * 33]);
                if (y % 16) continue;
                float z = first;
                for (int x = 0; x <= 32; ++x)
                {
                    if (x) z += static_cast<int8_t>(h.pVdelta[y * 33 + x]);
                    if (!(x % 16)) heights[(y / 16) * 3 + x / 16] = z * 8;
                }
            }
            hasHeights = std::isfinite(first);
        }
        else if (kind == VCLR_ID)
        {
            RGB colors[33 * 33];
            if (file.GetChunkSize() == sizeof(colors) && file.GetChunkData(colors, sizeof(colors)))
                for (int q = 0; q < 4; ++q)
                    tint[q] = colors[(8 + (q / 2) * 16) * 33 + 8 + (q % 2) * 16];
        }
        else if (kind == BTXT_ID || kind == ATXT_ID)
        {
            FILE_TEX_DATA tex{};
            layer.cBlock = 4;
            if (file.GetChunkSize() != sizeof(tex) || !file.GetChunkData(&tex, sizeof(tex)) || tex.cBlock >= 4)
                continue;
            if (tex.iTextureID) TESForm::AddCompileIndex(tex.iTextureID, &file);
            if (kind == BTXT_ID) base[tex.cBlock] = tex.iTextureID;
            else layer = tex;
        }
        else if (kind == VTXT_ID && layer.cBlock < 4)
        {
            FILE_TEX_VERT_DATA weights[17 * 17];
            const auto bytes = file.GetChunkSize();
            if (bytes && bytes <= sizeof(weights) && !(bytes % sizeof(*weights)) && file.GetChunkData(weights, bytes))
            {
                float sum = 0;
                for (unsigned i = 0; i < bytes / sizeof(*weights); ++i)
                    if (weights[i].iVertIndex < 289 && weights[i].fPercent > 0)
                        sum += (std::min)(1.f, weights[i].fPercent);
                layers.push_back({layer.iTextureID, layer.cBlock, sum / 289.f});
            }
        }
    } while (file.NextChunk());
    return hasHeights;
}

namespace
{
    using RGB = TerrainLODCell::RGB;

    RGB materialColor(uint32_t id)
    {
        auto* tex = dynamic_cast<TESLandTexture*>(TESForm::GetFormByNumericID(id));
        char path[MAX_PATH];
        snprintf(path, sizeof(path), "Textures\\Landscape\\%s", tex ? tex->GetTextureName() : "Default.dds");
        std::unique_ptr<BSFile> file(FileFinder::GetBSFile(path, NiFile::READ_ONLY, 4096, ARCHIVE_TYPE_TEXTURES));
        if (file && file->Open(false, false))
        {
            NiDDSReader reader;
            NiPointer<NiPixelData> data = reader.ReadFile(*file, nullptr);
            if (data && data->GetNumMipmapLevels())
            {
                // Convert just the smallest mip, including block-compressed landscape materials.
                unsigned mip = data->GetNumMipmapLevels() - 1;
                NiPointer<NiPixelData> lastMip = new NiPixelData(data->GetWidth(mip), data->GetHeight(mip), data->GetPixelFormat(), 1, 1);
                if (lastMip->GetSizeInBytes(0) == data->GetSizeInBytes(mip))
                {
                    memcpy(lastMip->GetPixels(), data->GetPixels(mip), lastMip->GetSizeInBytes(0));
                    auto* converter = NiImageConverter::GetImageConverter();
                    NiPointer<NiPixelData> rgba = converter ? converter->ConvertPixelData(*lastMip, NiPixelFormat::RGBA32, nullptr, false) : nullptr;
                    if (rgba)
                    {
                        uint64_t sum[3]{};
                        const uint8_t* pixel = rgba->GetPixels();
                        unsigned count = rgba->GetWidth() * rgba->GetHeight();
                        for (unsigned i = 0; i < count; ++i, pixel += 4)
                            for (int c = 0; c < 3; ++c) sum[c] += pixel[c];
                        if (count) return {uint8_t(sum[0]/count), uint8_t(sum[1]/count), uint8_t(sum[2]/count)};
                    }
                }
            }
        }
        return {128, 128, 128};
    }

    NiPoint3 surfaceNormal(const std::array<float, 9>& heights, int x, int y)
    {
        const int l = (std::max)(0, x-1), r = (std::min)(2, x+1);
        const int b = (std::max)(0, y-1), t = (std::min)(2, y+1);
        NiPoint3 normal((heights[y*3+l]-heights[y*3+r])/((r-l)*2048.f),
                        (heights[b*3+x]-heights[t*3+x])/((t-b)*2048.f), 1.f);
        normal.Unitize();
        return normal;
    }
}

void TerrainLODFallback::AddCell(int x, int y, const TerrainLODCell& land, std::map<uint32_t, RGB>& materials)
{
    auto color = [&](uint32_t id) {
        auto it = materials.find(id);
        if (it == materials.end()) it = materials.emplace(id, materialColor(id)).first;
        return it->second;
    };
    Patch patch{x, y, land.heights, {}};
    for (unsigned q = 0; q < 4; ++q)
    {
        const RGB base = color(land.base[q]);
        float blended[3]{}, total = 0;
        for (auto& layer : land.layers)
            if (layer.quadrant == q && layer.coverage > 0)
            {
                auto rgb = color(layer.texture);
                total += layer.coverage;
                for (int c = 0; c < 3; ++c) blended[c] += layer.coverage * rgb[c];
            }
        for (int c = 0; c < 3; ++c)
            patch.colors[q][c] = uint8_t((blended[c] + (std::max)(0.f, 1.f-total)*base[c]) /
                                         (std::max)(1.f, total) * land.tint[q][c] / 255.f);
    }
    patches.push_back(patch);
}

void TerrainLODFallback::Fill(int originCellX, int originCellY, NiPointer<NiTriStrips>& mesh,
                              NiPointer<NiTexture>& diffuse, NiPointer<NiTexture>& normal) const
{
    if (patches.empty()) return;
    if (!mesh)
    {
        // Only cells with LAND contribute strips. Never bridge gaps in a sparse world.
        const UInt16 cells = static_cast<UInt16>(patches.size());
        auto* vertices = NiAlloc(NiPoint3, cells * 9);
        auto* normals = NiAlloc(NiPoint3, cells * 9);
        auto* uv = NiAlloc(NiPoint2, cells * 9);
        auto* lengths = NiAlloc(UInt16, cells * 2);
        auto* indices = NiAlloc(UInt16, cells * 12);
        for (unsigned i = 0; i < cells; ++i)
        {
            const auto& p = patches[i];
            for (int y = 0; y < 3; ++y)
                for (int x = 0; x < 3; ++x)
                {
                    const int j = i*9 + y*3 + x;
                    const float u = p.x*2.f+x, v = p.y*2.f+y;
                    vertices[j] = NiPoint3(u*2048.f, v*2048.f, p.heights[y*3+x]);
                    normals[j] = surfaceNormal(p.heights, x, y);
                    uv[j] = NiPoint2(u/64.f, 1.f-v/64.f);
                    if (y < 2)
                    {
                        lengths[i*2+y] = 6;
                        indices[i*12+y*6+x*2] = UInt16(j+3);
                        indices[i*12+y*6+x*2+1] = UInt16(j);
                    }
                }
        }
        mesh = new NiTriStrips(cells*9, vertices, normals, nullptr, uv, 1, NiGeometryData::NBT_METHOD_NONE,
                               cells*8, cells*2, lengths, indices);
        mesh->SetTranslate(originCellX * 4096.f, originCellY * 4096.f, 0.f);
    }
    if (diffuse && normal) return;
    NiTexture::FormatPrefs prefs;
    auto makeTexture = [&](bool normals) {
        NiPointer<NiPixelData> data = new NiPixelData(64, 64, NiPixelFormat::RGBA32, 1, 1);
        uint8_t* pixels = data->GetPixels();
        for (unsigned i = 0; i < 64*64; ++i)
        {
            pixels[i*4] = pixels[i*4+1] = 128;
            pixels[i*4+2] = normals ? 255 : 128;
            pixels[i*4+3] = 255;
        }
        for (const auto& p : patches)
            for (int q = 0; q < 4; ++q)
            {
                uint8_t* pixel = pixels + ((63-p.y*2-q/2)*64+p.x*2+q%2)*4;
                if (normals)
                {
                    const auto n = surfaceNormal(p.heights, (q%2)*2, (q/2)*2);
                    pixel[0] = uint8_t((n.x+1)*127.5f+.5f);
                    pixel[1] = uint8_t((n.y+1)*127.5f+.5f);
                    pixel[2] = uint8_t((n.z+1)*127.5f+.5f);
                }
                else memcpy(pixel, p.colors[q].data(), 3);
            }
        return NiSourceTexture::Create(data, prefs);
    };
    if (!diffuse) diffuse = makeTexture(false);
    if (!normal) normal = makeTexture(true);
}
