#include "TESShared/PluginSaveMap.h"
#include <cstring>
#include <mutex>
#include "Port/PortLog.h"
#include <cstdlib>

namespace
{
    constexpr uint32_t SaveMagic = 0x33585000; // dense filenames, sparse compile indices
    constexpr uint32_t DenseSaveMagic = 0x31585000;
    constexpr uint32_t DenseImportedSaveMagic = 0x32585000;
    constexpr uint32_t HandleBase = 0xfe000000;
    constexpr uint32_t HandleCount = 0xffffff; // FEFFFFFF is the Shivering Isles save marker.
    struct Registry
    {
        std::mutex mutex;
        std::vector<PluginFormID::Key> keys;
        std::unordered_map<uint64_t, uint32_t> handles;
    };
    Registry& registry() { static Registry r; return r; }
    uint64_t packed(uint32_t slot, uint32_t local) { return (uint64_t(slot) << 24) | local; }

    // <Modified from original>
    uint32_t lookup(uint32_t slot, uint32_t local, bool insert)
    {
        using namespace PluginFormID;
        if (slot == ReservedSlot || slot > Created || local > LocalMask) return 0;
        if (slot < FirstExtended) return (slot << 24) | local;
        if (slot == Created) return 0xff000000 | local;
        auto& r = registry();
        std::lock_guard<std::mutex> lock(r.mutex);
        auto key = packed(slot, local);
        auto it = r.handles.find(key);
        if (it != r.handles.end()) return it->second;
        if (!insert) return 0;
        if (r.keys.size() == HandleCount)
        {
            PortLog("Extended plugins exceed the 16,777,215 distinct FormID handle limit (slot %u, local %06X).\n", slot, local);
            std::abort();
        }
        uint32_t handle = HandleBase + static_cast<uint32_t>(r.keys.size());
        r.keys.push_back({slot, local});
        try { r.handles.emplace(key, handle); }
        catch (...) { r.keys.pop_back(); throw; }
        return handle;
    }
}

uint32_t PluginFormID::Encode(uint32_t slot, uint32_t local) { return lookup(slot, local, true); }
uint32_t PluginFormID::Find(uint32_t slot, uint32_t local) { return lookup(slot, local, false); }

// <Modified from original>
PluginFormID::Key PluginFormID::Decode(uint32_t handle)
{
    uint32_t slot = handle >> 24, local = handle & LocalMask;
    if (slot != FirstExtended) return {IsCreated(handle) ? Created : slot, local};
    auto& r = registry();
    std::lock_guard<std::mutex> lock(r.mutex);
    return local < r.keys.size() ? r.keys[local] : Key{Invalid, 0};
}

void PluginFormID::Clear()
{
    auto& r = registry();
    std::lock_guard<std::mutex> lock(r.mutex);
    r.keys.clear();
    r.handles.clear();
}

// <Modified from original>
bool PluginSaveMap::CanWriteOriginal(uint32_t count)
{
    if (count > PluginFormID::FirstExtended) return false;
    auto& r = registry();
    std::lock_guard<std::mutex> lock(r.mutex);
    return r.keys.empty();
}

// <Modified from original>
void PluginSaveMap::Write(const Writer& write, Format format, uint32_t count, const Name& name)
{
    if (format == Extended)
    {
        write(&SaveMagic, sizeof(SaveMagic));
        write(&count, sizeof(count));
    }
    else
    {
        const auto legacyCount = static_cast<uint8_t>(count);
        write(&legacyCount, sizeof(legacyCount));
    }
    for (uint32_t i = 0; i < count; ++i)
    {
        const char* filename = name(i);
        const auto length = static_cast<uint16_t>(std::strlen(filename));
        if (format == OriginalESS)
        {
            const auto byteLength = static_cast<uint8_t>(length);
            write(&byteLength, sizeof(byteLength));
        }
        else
            write(&length, sizeof(length));
        write(filename, length);
    }
    if (format != Extended) return;
    auto& r = registry();
    std::lock_guard<std::mutex> lock(r.mutex);
    uint32_t size = static_cast<uint32_t>(r.keys.size());
    write(&size, sizeof(size));
    static_assert(sizeof(PluginFormID::Key) == 8, "Saved keys are two 32-bit integers");
    if (size) write(r.keys.data(), size * sizeof(PluginFormID::Key));
}

// <Modified from original>
bool PluginSaveMap::Read(const Reader& read, Format format, const ResolveName& resolve)
{
    using namespace PluginFormID;
    PluginSaveMap next;
    next.extended = format == Extended;
    uint32_t magic = 0;
    if (next.extended && (!read(&magic, sizeof(magic)) ||
        (magic != SaveMagic && magic != DenseSaveMagic && magic != DenseImportedSaveMagic))) return false;
    next.sparseSlots = magic == SaveMagic;
    uint32_t count = 0;
    if (next.extended)
    {
        if (!read(&count, sizeof(count))) return false;
    }
    else
    {
        uint8_t byteCount;
        if (!read(&byteCount, sizeof(byteCount))) return false;
        count = byteCount;
    }
    if (!count || count > Created - next.sparseSlots) return false;
    for (uint32_t i = 0; i < count; ++i)
    {
        uint16_t length = 0;
        char name[260];
        if (format == OriginalESS)
        {
            uint8_t byteLength;
            if (!read(&byteLength, sizeof(byteLength))) return false;
            length = byteLength;
        }
        else if (!read(&length, sizeof(length))) return false;
        if (!length || length >= sizeof(name) ||
            !read(name, length) || std::memchr(name, 0, length)) return false;
        name[length] = 0;
        next.slots.push_back(resolve(name));
    }
    uint32_t size = 0;
    if (next.extended && (!read(&size, 4) || size > HandleCount)) return false;
    for (uint32_t i = 0; i < size; ++i)
    {
        Key key;
        if (!read(&key.slot, 4) || !read(&key.local, 4) || key.slot < FirstExtended ||
            (next.sparseSlots ? OrdinalForSlot(key.slot) : key.slot) >= count || key.local > LocalMask ||
            !next.savedHandles.emplace(packed(key.slot, key.local), HandleBase + i).second) return false;
        next.keys.push_back(key);
    }
    *this = std::move(next);
    return true;
}

// <Modified from original>
uint32_t PluginSaveMap::CurrentSlot(uint32_t slot) const
{
    // OBSE stores the owner of a dynamic script separately from its FormID.
    // The two earlier extended formats assigned a real plugin to index 255.
    if (slot == PluginFormID::Created || (slot == PluginFormID::ReservedSlot && (!extended || sparseSlots)))
        return PluginFormID::Created;
    uint32_t ordinal = sparseSlots ? PluginFormID::OrdinalForSlot(slot) : slot;
    return ordinal < slots.size() ? slots[ordinal] : PluginFormID::Invalid;
}

// <Modified from original>
uint32_t PluginSaveMap::Resolve(uint32_t id) const
{
    using namespace PluginFormID;
    if (!id || IsCreated(id)) return id;
    Key key = {id >> 24, id & LocalMask};
    if (extended && key.slot == FirstExtended)
    {
        if (key.local >= keys.size()) return 0;
        key = keys[key.local];
    }
    return Encode(CurrentSlot(key.slot), key.local);
}

// <Modified from original>
uint32_t PluginSaveMap::Reverse(uint32_t id) const
{
    using namespace PluginFormID;
    Key key = Decode(id);
    if (key.slot == Created) return id;
    if (key.slot == Invalid) return 0;
    for (uint32_t i = 0; i < slots.size(); ++i)
    {
        if (slots[i] != key.slot) continue;
        if (!extended || i < FirstExtended) return (i << 24) | key.local;
        auto found = savedHandles.find(packed(sparseSlots ? SlotForOrdinal(i) : i, key.local));
        return found != savedHandles.end() ? found->second : 0;
    }
    return 0;
}
