// Vulkan 1.2 plus extensions (see VkBaseline.h).
#include "RHI/Vulkan/VkBaseline.h"

#include <stdlib.h>

namespace rhi
{
namespace vk
{
namespace baseline
{

bool Forced(const char* pName)
{
    const char* p = getenv("VK_RHI_FALLBACK");
    return p && (!strcmp(p, "1") || strstr(p, pName));
}

Support Query(VkPhysicalDevice hPhysical)
{
    Support s;
    VkPhysicalDeviceProperties kProps;
    vkGetPhysicalDeviceProperties(hPhysical, &kProps);
    if (kProps.apiVersion < VK_API_VERSION_1_2)
    {
        s.kMissing = "Vulkan 1.2";
        return s;
    }

    uint32_t uiCount = 0;
    vkEnumerateDeviceExtensionProperties(hPhysical, 0, &uiCount, 0);
    std::vector<VkExtensionProperties> kExts(uiCount);
    vkEnumerateDeviceExtensionProperties(hPhysical, 0, &uiCount, kExts.data());
    auto Has = [&](const char* pName) {
        for (const VkExtensionProperties& e : kExts)
            if (!strcmp(e.extensionName, pName))
                return true;
        return false;
    };
    if (!Has(VK_EXT_EXTENDED_DYNAMIC_STATE_EXTENSION_NAME))
    {
        s.kMissing = VK_EXT_EXTENDED_DYNAMIC_STATE_EXTENSION_NAME;
        return s;
    }
    s.kExtensions.push_back(VK_EXT_EXTENDED_DYNAMIC_STATE_EXTENSION_NAME);

    // Only structs of extensions the device lists go in the query chain.
    Enable q;
    void** ppTail = &q.kEds.pNext;
    const bool bSync2Ext = Has(VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME) && !Forced("sync2");
    if (bSync2Ext)
    {
        *ppTail = &q.kSync2;
        ppTail = &q.kSync2.pNext;
    }
    const bool bRenderingExt = Has(VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME) && !Forced("rendering");
    const bool bEds2Ext = Has(VK_EXT_EXTENDED_DYNAMIC_STATE_2_EXTENSION_NAME) && !Forced("eds2");
    if (bRenderingExt)
    {
        *ppTail = &q.kRendering;
        ppTail = &q.kRendering.pNext;
    }
    if (bEds2Ext)
    {
        *ppTail = &q.kEds2;
        ppTail = &q.kEds2.pNext;
    }
    const bool bMaint4Ext = Has(VK_KHR_MAINTENANCE_4_EXTENSION_NAME);
    const bool b4444Ext = Has(VK_EXT_4444_FORMATS_EXTENSION_NAME);
    if (bMaint4Ext)
    {
        *ppTail = &q.kMaint4;
        ppTail = &q.kMaint4.pNext;
    }
    if (b4444Ext)
        *ppTail = &q.k4444;
    VkPhysicalDeviceFeatures2 kF2 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
    kF2.pNext = &q.kEds;
    vkGetPhysicalDeviceFeatures2(hPhysical, &kF2);
    if (!q.kEds.extendedDynamicState)
        s.kMissing += "extendedDynamicState ";
    s.bSync2 = bSync2Ext && q.kSync2.synchronization2;
    if (s.bSync2)
        s.kExtensions.push_back(VK_KHR_SYNCHRONIZATION_2_EXTENSION_NAME);
    s.bRendering = bRenderingExt && q.kRendering.dynamicRendering;
    if (s.bRendering)
        s.kExtensions.push_back(VK_KHR_DYNAMIC_RENDERING_EXTENSION_NAME);
    s.bEds2 = bEds2Ext && q.kEds2.extendedDynamicState2;
    if (s.bEds2)
        s.kExtensions.push_back(VK_EXT_EXTENDED_DYNAMIC_STATE_2_EXTENSION_NAME);
    s.bMaintenance4 = bMaint4Ext && q.kMaint4.maintenance4;
    if (s.bMaintenance4)
        s.kExtensions.push_back(VK_KHR_MAINTENANCE_4_EXTENSION_NAME);
    s.b4444 = b4444Ext && q.k4444.formatA4R4G4B4;
    if (s.b4444)
        s.kExtensions.push_back(VK_EXT_4444_FORMATS_EXTENSION_NAME);
    s.bOk = s.kMissing.empty();
    return s;
}

void* Chain(Enable& e, const Support& s, void* pNext)
{
    e.kEds.extendedDynamicState = VK_TRUE;
    e.kEds.pNext = pNext;
    void* pHead = &e.kEds;
    if (s.bSync2)
    {
        e.kSync2.synchronization2 = VK_TRUE;
        e.kSync2.pNext = pHead;
        pHead = &e.kSync2;
    }
    if (s.bRendering)
    {
        e.kRendering.dynamicRendering = VK_TRUE;
        e.kRendering.pNext = pHead;
        pHead = &e.kRendering;
    }
    if (s.bEds2)
    {
        e.kEds2.extendedDynamicState2 = VK_TRUE;
        e.kEds2.pNext = pHead;
        pHead = &e.kEds2;
    }
    if (s.bMaintenance4)
    {
        e.kMaint4.maintenance4 = VK_TRUE;
        e.kMaint4.pNext = pHead;
        pHead = &e.kMaint4;
    }
    if (s.b4444)
    {
        e.k4444.formatA4R4G4B4 = VK_TRUE;   // A4B4G4R4 is unused
        e.k4444.pNext = pHead;
        pHead = &e.k4444;
    }
    return pHead;
}

// Without VK_KHR_synchronization2 its three calls the backend makes run as the 1.0 ones: the 1.0 stage and access
// bits keep their values, and the split ones fold into the 1.0 bit that covers them.
static VkPipelineStageFlags Stages1(VkPipelineStageFlags2 m, VkPipelineStageFlags eNone)
{
    VkPipelineStageFlags r = (VkPipelineStageFlags)(m & 0xFFFFFFFFull);
    if (m & (VK_PIPELINE_STAGE_2_COPY_BIT | VK_PIPELINE_STAGE_2_RESOLVE_BIT | VK_PIPELINE_STAGE_2_BLIT_BIT |
             VK_PIPELINE_STAGE_2_CLEAR_BIT))
        r |= VK_PIPELINE_STAGE_TRANSFER_BIT;
    if (m & (VK_PIPELINE_STAGE_2_INDEX_INPUT_BIT | VK_PIPELINE_STAGE_2_VERTEX_ATTRIBUTE_INPUT_BIT))
        r |= VK_PIPELINE_STAGE_VERTEX_INPUT_BIT;
    if (m & VK_PIPELINE_STAGE_2_PRE_RASTERIZATION_SHADERS_BIT)
        r |= VK_PIPELINE_STAGE_VERTEX_SHADER_BIT;   // no tessellation or geometry stages
    return r ? r : eNone;   // 1.0 has no NONE: top of pipe as a source, bottom as a destination
}

static VkAccessFlags Access1(VkAccessFlags2 m)
{
    VkAccessFlags r = (VkAccessFlags)(m & 0xFFFFFFFFull);
    if (m & (VK_ACCESS_2_SHADER_SAMPLED_READ_BIT | VK_ACCESS_2_SHADER_STORAGE_READ_BIT))
        r |= VK_ACCESS_SHADER_READ_BIT;
    if (m & VK_ACCESS_2_SHADER_STORAGE_WRITE_BIT)
        r |= VK_ACCESS_SHADER_WRITE_BIT;
    return r;
}

// One 1.0 barrier per sync2 barrier, so each keeps its own stages.
static VKAPI_ATTR void VKAPI_CALL CmdPipelineBarrier2Sync1(VkCommandBuffer hCmd, const VkDependencyInfo* d)
{
    const VkPipelineStageFlags eTop = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, eBottom = VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
    for (uint32_t i = 0; i < d->memoryBarrierCount; i++)
    {
        const VkMemoryBarrier2& b = d->pMemoryBarriers[i];
        VkMemoryBarrier m = {VK_STRUCTURE_TYPE_MEMORY_BARRIER};
        m.srcAccessMask = Access1(b.srcAccessMask);
        m.dstAccessMask = Access1(b.dstAccessMask);
        vkCmdPipelineBarrier(hCmd, Stages1(b.srcStageMask, eTop), Stages1(b.dstStageMask, eBottom), d->dependencyFlags,
                             1, &m, 0, 0, 0, 0);
    }
    for (uint32_t i = 0; i < d->bufferMemoryBarrierCount; i++)
    {
        const VkBufferMemoryBarrier2& b = d->pBufferMemoryBarriers[i];
        VkBufferMemoryBarrier m = {VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER};
        m.srcAccessMask = Access1(b.srcAccessMask);
        m.dstAccessMask = Access1(b.dstAccessMask);
        m.srcQueueFamilyIndex = b.srcQueueFamilyIndex;
        m.dstQueueFamilyIndex = b.dstQueueFamilyIndex;
        m.buffer = b.buffer;
        m.offset = b.offset;
        m.size = b.size;
        vkCmdPipelineBarrier(hCmd, Stages1(b.srcStageMask, eTop), Stages1(b.dstStageMask, eBottom), d->dependencyFlags,
                             0, 0, 1, &m, 0, 0);
    }
    for (uint32_t i = 0; i < d->imageMemoryBarrierCount; i++)
    {
        const VkImageMemoryBarrier2& b = d->pImageMemoryBarriers[i];
        VkImageMemoryBarrier m = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER};
        m.srcAccessMask = Access1(b.srcAccessMask);
        m.dstAccessMask = Access1(b.dstAccessMask);
        m.oldLayout = b.oldLayout;
        m.newLayout = b.newLayout;
        m.srcQueueFamilyIndex = b.srcQueueFamilyIndex;
        m.dstQueueFamilyIndex = b.dstQueueFamilyIndex;
        m.image = b.image;
        m.subresourceRange = b.subresourceRange;
        vkCmdPipelineBarrier(hCmd, Stages1(b.srcStageMask, eTop), Stages1(b.dstStageMask, eBottom), d->dependencyFlags,
                             0, 0, 0, 0, 1, &m);
    }
}

// Timeline values ride in VkTimelineSemaphoreSubmitInfo (core 1.2); binary semaphores ignore theirs.
static VKAPI_ATTR VkResult VKAPI_CALL QueueSubmit2Sync1(VkQueue hQueue, uint32_t uiCount, const VkSubmitInfo2* pSubmits,
                                                        VkFence hFence)
{
    const uint32_t kMax = 4;
    for (uint32_t s = 0; s < uiCount; s++)
    {
        const VkSubmitInfo2& k = pSubmits[s];
        if (k.waitSemaphoreInfoCount > kMax || k.signalSemaphoreInfoCount > kMax || k.commandBufferInfoCount > kMax)
            return VK_ERROR_UNKNOWN;
        VkSemaphore ahWait[kMax], ahSignal[kMax];
        uint64_t auiWait[kMax], auiSignal[kMax];
        VkPipelineStageFlags aeWaitStages[kMax];
        VkCommandBuffer ahCmd[kMax];
        for (uint32_t i = 0; i < k.waitSemaphoreInfoCount; i++)
        {
            ahWait[i] = k.pWaitSemaphoreInfos[i].semaphore;
            auiWait[i] = k.pWaitSemaphoreInfos[i].value;
            aeWaitStages[i] = Stages1(k.pWaitSemaphoreInfos[i].stageMask, VK_PIPELINE_STAGE_ALL_COMMANDS_BIT);
        }
        for (uint32_t i = 0; i < k.signalSemaphoreInfoCount; i++)
        {
            ahSignal[i] = k.pSignalSemaphoreInfos[i].semaphore;   // 1.0 signals after all commands
            auiSignal[i] = k.pSignalSemaphoreInfos[i].value;
        }
        for (uint32_t i = 0; i < k.commandBufferInfoCount; i++)
            ahCmd[i] = k.pCommandBufferInfos[i].commandBuffer;
        VkTimelineSemaphoreSubmitInfo kValues = {VK_STRUCTURE_TYPE_TIMELINE_SEMAPHORE_SUBMIT_INFO};
        kValues.waitSemaphoreValueCount = k.waitSemaphoreInfoCount;
        kValues.pWaitSemaphoreValues = auiWait;
        kValues.signalSemaphoreValueCount = k.signalSemaphoreInfoCount;
        kValues.pSignalSemaphoreValues = auiSignal;
        VkSubmitInfo kSubmit = {VK_STRUCTURE_TYPE_SUBMIT_INFO};
        kSubmit.pNext = &kValues;
        kSubmit.waitSemaphoreCount = k.waitSemaphoreInfoCount;
        kSubmit.pWaitSemaphores = ahWait;
        kSubmit.pWaitDstStageMask = aeWaitStages;
        kSubmit.commandBufferCount = k.commandBufferInfoCount;
        kSubmit.pCommandBuffers = ahCmd;
        kSubmit.signalSemaphoreCount = k.signalSemaphoreInfoCount;
        kSubmit.pSignalSemaphores = ahSignal;
        VkResult r = vkQueueSubmit(hQueue, 1, &kSubmit, s + 1 == uiCount ? hFence : VK_NULL_HANDLE);
        if (r != VK_SUCCESS)
            return r;
    }
    if (!uiCount && hFence)
        return vkQueueSubmit(hQueue, 0, 0, hFence);
    return VK_SUCCESS;
}

static VKAPI_ATTR void VKAPI_CALL CmdWriteTimestamp2Sync1(VkCommandBuffer hCmd, VkPipelineStageFlags2 eStage,
                                                          VkQueryPool hPool, uint32_t uiQuery)
{
    vkCmdWriteTimestamp(hCmd, (VkPipelineStageFlagBits)Stages1(eStage, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT), hPool,
                        uiQuery);
}

void LoadEntryPoints(const Support& s)
{
    // Unconditional: a 1.3 driver may also answer the core names, which a 1.2 application must not call.
#define VIBLIVION_VK_EXT(name, ext) name = name##ext;
    VIBLIVION_VK_EXT(vkCmdBeginRendering, KHR)
    VIBLIVION_VK_EXT(vkCmdEndRendering, KHR)
    VIBLIVION_VK_EXT(vkCmdPipelineBarrier2, KHR)
    VIBLIVION_VK_EXT(vkQueueSubmit2, KHR)
    VIBLIVION_VK_EXT(vkCmdWriteTimestamp2, KHR)
    VIBLIVION_VK_EXT(vkCmdSetEvent2, KHR)
    VIBLIVION_VK_EXT(vkCmdResetEvent2, KHR)
    VIBLIVION_VK_EXT(vkCmdWaitEvents2, KHR)
    VIBLIVION_VK_EXT(vkCmdSetCullMode, EXT)
    VIBLIVION_VK_EXT(vkCmdSetFrontFace, EXT)
    VIBLIVION_VK_EXT(vkCmdSetPrimitiveTopology, EXT)
    VIBLIVION_VK_EXT(vkCmdSetViewportWithCount, EXT)
    VIBLIVION_VK_EXT(vkCmdSetScissorWithCount, EXT)
    VIBLIVION_VK_EXT(vkCmdBindVertexBuffers2, EXT)
    VIBLIVION_VK_EXT(vkCmdSetDepthTestEnable, EXT)
    VIBLIVION_VK_EXT(vkCmdSetDepthWriteEnable, EXT)
    VIBLIVION_VK_EXT(vkCmdSetDepthCompareOp, EXT)
    VIBLIVION_VK_EXT(vkCmdSetDepthBoundsTestEnable, EXT)
    VIBLIVION_VK_EXT(vkCmdSetStencilTestEnable, EXT)
    VIBLIVION_VK_EXT(vkCmdSetStencilOp, EXT)
    VIBLIVION_VK_EXT(vkCmdSetDepthBiasEnable, EXT)
    VIBLIVION_VK_EXT(vkCmdSetRasterizerDiscardEnable, EXT)
    VIBLIVION_VK_EXT(vkCmdSetPrimitiveRestartEnable, EXT)
#undef VIBLIVION_VK_EXT
    // Promoted-to-1.3 names the backend does not call stay unreachable.
    vkGetDeviceBufferMemoryRequirements = 0;
    vkGetDeviceImageMemoryRequirements = 0;
    vkGetDeviceImageSparseMemoryRequirements = 0;
    if (!s.bRendering)
    {
        vkCmdBeginRendering = 0;
        vkCmdEndRendering = 0;
    }
    if (!s.bSync2)
    {
        vkCmdPipelineBarrier2 = CmdPipelineBarrier2Sync1;
        vkQueueSubmit2 = QueueSubmit2Sync1;
        vkCmdWriteTimestamp2 = CmdWriteTimestamp2Sync1;
        vkCmdSetEvent2 = 0;
        vkCmdResetEvent2 = 0;
        vkCmdWaitEvents2 = 0;
    }
    if (!s.bEds2)
    {
        vkCmdSetDepthBiasEnable = 0;
        vkCmdSetRasterizerDiscardEnable = 0;
        vkCmdSetPrimitiveRestartEnable = 0;
    }
}

}  // namespace baseline
}  // namespace vk
}  // namespace rhi
