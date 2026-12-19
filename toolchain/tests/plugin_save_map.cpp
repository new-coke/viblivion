// From the repository root, build and run with assertions enabled.
// c++ -std=c++14 -Isrc toolchain/tests/plugin_save_map.cpp src/TESShared/PluginFormID.cpp -o plugin_save_map
#include "TESShared/PluginSaveMap.h"
#include <cassert>
#include <cstring>
#include <string>

using Bytes = std::vector<uint8_t>;

static Bytes Save(PluginSaveMap::Format format, const std::vector<std::string>& plugins)
{
    Bytes bytes;
    PluginSaveMap::Write(
        [&](const void* data, uint32_t size) {
            auto* first = static_cast<const uint8_t*>(data);
            bytes.insert(bytes.end(), first, first + size);
        },
        format, static_cast<uint32_t>(plugins.size()), [&](uint32_t i) { return plugins.at(i).c_str(); });
    return bytes;
}

static PluginSaveMap Load(const Bytes& bytes, PluginSaveMap::Format format, const PluginSaveMap::ResolveName& resolve)
{
    PluginSaveMap map;
    size_t offset = 0;
    const bool valid = map.Read(
        [&](void* data, uint32_t size) {
            if (size > bytes.size() - offset)
                return false;
            std::memcpy(data, bytes.data() + offset, size);
            offset += size;
            return true;
        },
        format, resolve);
    assert(valid && offset == bytes.size());
    return map;
}

int main()
{
    using namespace PluginFormID;
    assert(PluginSaveMap::CanWriteOriginal(254));
    assert(!PluginSaveMap::CanWriteOriginal(255));
    const std::vector<std::string> plugins{"A.esm", "B.esp"};
    const Bytes ess{2, 5, 'A', '.', 'e', 's', 'm', 5, 'B', '.', 'e', 's', 'p'};
    const Bytes obse{2, 5, 0, 'A', '.', 'e', 's', 'm', 5, 0, 'B', '.', 'e', 's', 'p'};
    assert(Save(PluginSaveMap::ESSFormat(0), plugins) == ess);
    assert(Save(PluginSaveMap::OriginalOBSE, plugins) == obse);
    auto moved = [](const char* name) { return std::strcmp(name, "A.esm") == 0 ? 0u : 256u; };
    const auto oldSave = Load(ess, PluginSaveMap::OriginalESS, moved);
    const auto oldCosave = Load(obse, PluginSaveMap::OriginalOBSE, moved);
    assert(oldCosave.CurrentSlot(255) == Created);
    const auto handle = oldSave.Resolve(0x01000800);
    assert(handle == 0xfe000000 && oldCosave.Resolve(0x01000800) == handle);
    assert(!PluginSaveMap::CanWriteOriginal(2));

    std::vector<std::string> expanded(256);
    for (size_t i = 0; i < expanded.size(); ++i)
        expanded[i] = std::to_string(i) + ".esm";
    const auto bytes = Save(PluginSaveMap::ESSFormat(1), expanded);
    Clear();
    // The 256th plugin was in slot 256. Move it back to a classic slot.
    const auto restored = Load(bytes, PluginSaveMap::ESSFormat(2),
                               [](const char* name) { return std::strcmp(name, "255.esm") == 0 ? 1u : Invalid; });
    assert(restored.Resolve(handle) == 0x01000800 && restored.Reverse(0x01000800) == handle);
    assert(restored.Resolve(0xff000800) == 0xff000800);
}
