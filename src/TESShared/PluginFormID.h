#pragma once
#include <stdint.h>

// TES4 records store a master ordinal and a 24-bit local ID. In memory the
// master ordinal has been resolved to a slot in the entire load order.
namespace PluginFormID
{
    constexpr uint32_t FirstExtended = 0xfe;
    constexpr uint32_t ReservedSlot = 0xff;
    constexpr uint32_t Created = 0xfffff;
    constexpr uint32_t Invalid = UINT32_MAX;
    constexpr uint32_t LocalMask = 0xffffff;
    struct Key { uint32_t slot, local; };

    // Files are enumerated densely. A compile index skips the legacy runtime sentinel.
    constexpr uint32_t SlotForOrdinal(uint32_t ordinal)
    {
        return ordinal < ReservedSlot ? ordinal : ordinal < Created - 1 ? ordinal + 1 : Invalid;
    }
    constexpr uint32_t OrdinalForSlot(uint32_t slot)
    {
        return slot < ReservedSlot ? slot : slot > ReservedSlot && slot < Created ? slot - 1 : Invalid;
    }
    constexpr bool IsCreated(uint32_t id) { return (id >> 24) == 0xff; }
    uint32_t Encode(uint32_t slot, uint32_t local);
    uint32_t Find(uint32_t slot, uint32_t local);
    Key Decode(uint32_t handle);
    void Clear();
}
