#pragma once
#include "TESShared/PluginFormID.h"
#include <functional>
#include <vector>
#include <unordered_map>

// New ESS and OBSE MODS blocks use the same representation. Original ESS
// names have byte lengths and original MODS names have 16-bit lengths.
class PluginSaveMap
{
public:
    using Reader = std::function<bool(void*, uint32_t)>;
    using Writer = std::function<void(const void*, uint32_t)>;
    using Name = std::function<const char*(uint32_t)>;
    using ResolveName = std::function<uint32_t(const char*)>;
    enum Format { OriginalESS, OriginalOBSE, Extended };
    static constexpr uint8_t ExpandedPluginsSaveVersion = 1;
    static constexpr uint8_t ExtendedRegionSaveVersion = 2;
    static bool CanWriteOriginal(uint32_t count);
    static Format ESSFormat(uint8_t major) { return major == 0 ? OriginalESS : Extended; }
    static void Write(const Writer& write, Format format, uint32_t count, const Name& name);
    bool Read(const Reader& read, Format format, const ResolveName& resolve);
    uint32_t CurrentSlot(uint32_t savedSlot) const;
    uint32_t Resolve(uint32_t savedID) const;
    uint32_t Reverse(uint32_t currentID) const;
private:
    bool extended = false;
    bool sparseSlots = false;
    std::vector<uint32_t> slots;
    std::vector<PluginFormID::Key> keys;
    std::unordered_map<uint64_t, uint32_t> savedHandles;
};
