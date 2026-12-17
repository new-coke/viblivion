// The backend targets Vulkan 1.2 on every device: the instance asks for 1.2, and what it uses beyond 1.2 core
// (extended dynamic state 1, and where present synchronization2, dynamic rendering and extended dynamic state 2)
// comes from extensions, also on 1.3+ drivers, where 1.3 core names and feature structs are out of reach of a 1.2
// application. Serves MoltenVK, NVK on Maxwell and Mesa's dozen as it does desktop drivers. Synchronization2, dynamic
// rendering and extended dynamic state 2 are optional for Kepler on NVIDIA's R470 driver and GCN 1-3 on AMD's last
// Windows 7 driver (21.5.2).
#pragma once

#include "RHI/Vulkan/VkCommon.h"

namespace rhi
{
namespace vk
{
namespace baseline
{

struct Support
{
    bool bOk = false;            // everything required is there
    bool bMaintenance4 = false;  // optional: relaxed vertex/fragment interface matching
    bool b4444 = false;          // optional: VK_EXT_4444_formats (A4R4G4B4 textures)
    bool bRendering = false;     // optional: VK_KHR_dynamic_rendering, else render pass objects
    bool bEds2 = false;  // optional: VK_EXT_extended_dynamic_state2, else depth bias enable is pipeline state
    bool bSync2 = false;  // optional: VK_KHR_synchronization2, else its calls are translated to the 1.0 ones
    std::vector<const char*> kExtensions;   // device extensions to enable
    std::string kMissing;        // what is absent when !bOk
};

// VK_RHI_FALLBACK=1 forces every fallback; a list (rendering,eds2,push,sync2) forces those named.
bool Forced(const char* pName);

// Checks a physical device for the 1.2 baseline and its extensions and features.
Support Query(VkPhysicalDevice hPhysical);

// Extension feature structs to enable, chained in front of pNext; the storage lives in Enable.
struct Enable
{
    VkPhysicalDeviceDynamicRenderingFeaturesKHR kRendering = {
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DYNAMIC_RENDERING_FEATURES_KHR};
    VkPhysicalDeviceSynchronization2FeaturesKHR kSync2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SYNCHRONIZATION_2_FEATURES_KHR};
    VkPhysicalDeviceExtendedDynamicStateFeaturesEXT kEds = {
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_FEATURES_EXT};
    VkPhysicalDeviceExtendedDynamicState2FeaturesEXT kEds2 = {
        VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_2_FEATURES_EXT};
    VkPhysicalDeviceMaintenance4FeaturesKHR kMaint4 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_MAINTENANCE_4_FEATURES_KHR};
    VkPhysicalDevice4444FormatsFeaturesEXT k4444 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_4444_FORMATS_FEATURES_EXT};
};
void* Chain(Enable& e, const Support& s, void* pNext);

// After volkLoadDevice: the core-named entry points the backend calls, from their extensions.
void LoadEntryPoints(const Support& s);

}  // namespace baseline
}  // namespace vk
}  // namespace rhi
