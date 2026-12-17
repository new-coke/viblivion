// Vulkan RHI backend: render pass and framebuffer objects, for drivers without VK_KHR_dynamic_rendering (Kepler on
// NVIDIA's R470 driver, GCN 1-3 on AMD's last Windows driver). Images are already in attachment layout when a pass
// begins (Transition), so every pass keeps its layouts; load ops come from BeginRenderingIfNeeded.
#include "RHI/Vulkan/VkDevice.h"

#include <algorithm>

namespace rhi
{
namespace vk
{

VkRenderPass VulkanDevice::GetRenderPass(const RenderPassKey& k)
{
    std::lock_guard<std::mutex> kLock(m_kRenderPassMutex);
    for (auto& kv : m_kRenderPasses)
        if (!memcmp(&kv.first, &k, sizeof(k)))
            return kv.second;
    VkAttachmentDescription akAtt[kMaxRenderTargets + 1];
    VkAttachmentReference akColor[kMaxRenderTargets], kDepth;
    uint32_t n = 0, uiColorCount = 0;
    for (uint32_t i = 0; i < kMaxRenderTargets; i++)
    {
        akColor[i] = {VK_ATTACHMENT_UNUSED, VK_IMAGE_LAYOUT_UNDEFINED};
        if (k.color[i] == VK_FORMAT_UNDEFINED)
            continue;
        VkAttachmentDescription& a = akAtt[n];
        a = {};
        a.format = k.color[i];
        a.samples = (VkSampleCountFlagBits)k.samples;
        a.loadOp = (VkAttachmentLoadOp)k.load[i];
        a.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        a.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        a.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        a.initialLayout = a.finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        akColor[i] = {n++, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL};
        uiColorCount = i + 1;
    }
    VkSubpassDescription kSub = {};
    kSub.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    kSub.colorAttachmentCount = uiColorCount;
    kSub.pColorAttachments = akColor;
    if (k.depth != VK_FORMAT_UNDEFINED)
    {
        VkAttachmentDescription& a = akAtt[n];
        a = {};
        a.format = k.depth;
        a.samples = (VkSampleCountFlagBits)k.samples;
        a.loadOp = (VkAttachmentLoadOp)k.depthLoad;
        a.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        a.stencilLoadOp = (VkAttachmentLoadOp)k.stencilLoad;
        a.stencilStoreOp = VK_ATTACHMENT_STORE_OP_STORE;
        a.initialLayout = a.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
        kDepth = {n++, VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL};
        kSub.pDepthStencilAttachment = &kDepth;
    }
    // Back-to-back passes on one target: order their attachment writes (no layout change puts a barrier between).
    const VkPipelineStageFlags eStages = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                                         VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT |
                                         VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
    const VkAccessFlags eWrite = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    const VkAccessFlags eRead = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT;
    VkSubpassDependency kDep = {VK_SUBPASS_EXTERNAL,        0, eStages, eStages, eWrite, eRead | eWrite,
                                VK_DEPENDENCY_BY_REGION_BIT};
    VkRenderPassCreateInfo kInfo = {VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO};
    kInfo.attachmentCount = n;
    kInfo.pAttachments = akAtt;
    kInfo.subpassCount = 1;
    kInfo.pSubpasses = &kSub;
    kInfo.dependencyCount = 1;
    kInfo.pDependencies = &kDep;
    VkRenderPass h = VK_NULL_HANDLE;
    VkResult r = vkCreateRenderPass(m_hDevice, &kInfo, 0, &h);
    if (r != VK_SUCCESS)
    {
        ReportVkError("vkCreateRenderPass", r, __FILE__, __LINE__);
        return VK_NULL_HANDLE;
    }
    m_kRenderPasses.push_back(std::make_pair(k, h));
    return h;
}

// Pipelines only need a compatible pass: formats and samples, load ops ignored.
VkRenderPass VulkanDevice::PipelineRenderPass(const PipelineKey& k)
{
    RenderPassKey rk;
    memset(&rk, 0, sizeof(rk));
    memcpy(rk.color, k.rtFormats, sizeof(rk.color));
    rk.depth = k.dsFormat;
    rk.samples = k.samples ? k.samples : 1;
    for (uint8_t& e : rk.load)
        e = VK_ATTACHMENT_LOAD_OP_LOAD;
    rk.depthLoad = rk.stencilLoad = VK_ATTACHMENT_LOAD_OP_LOAD;
    return GetRenderPass(rk);
}

VkFramebuffer VulkanDevice::GetFramebuffer(const FramebufferKey& k, uint32_t uiCount)
{
    std::lock_guard<std::mutex> kLock(m_kFramebufferMutex);
    for (auto& kv : m_kFramebuffers)
        if (!memcmp(&kv.first, &k, sizeof(k)))
            return kv.second;
    VkFramebufferCreateInfo kInfo = {VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO};
    kInfo.renderPass = k.pass;
    kInfo.attachmentCount = uiCount;
    kInfo.pAttachments = k.views;
    kInfo.width = k.width;
    kInfo.height = k.height;
    kInfo.layers = 1;
    VkFramebuffer h = VK_NULL_HANDLE;
    VkResult r = vkCreateFramebuffer(m_hDevice, &kInfo, 0, &h);
    if (r != VK_SUCCESS)
    {
        ReportVkError("vkCreateFramebuffer", r, __FILE__, __LINE__);
        return VK_NULL_HANDLE;
    }
    m_kFramebuffers.push_back(std::make_pair(k, h));
    return h;
}

// An attachment view is being destroyed (after the GPU's last use of it): so are the framebuffers that hold it.
void VulkanDevice::ForgetAttachmentView(VkImageView hView)
{
    std::lock_guard<std::mutex> kLock(m_kFramebufferMutex);
    for (size_t i = 0; i < m_kFramebuffers.size();)
    {
        const FramebufferKey& k = m_kFramebuffers[i].first;
        if (std::find(std::begin(k.views), std::end(k.views), hView) == std::end(k.views))
        {
            i++;
            continue;
        }
        vkDestroyFramebuffer(m_hDevice, m_kFramebuffers[i].second, 0);
        m_kFramebuffers[i] = m_kFramebuffers.back();
        m_kFramebuffers.pop_back();
    }
}

void VulkanDevice::DestroyRenderPasses()
{
    {
        std::lock_guard<std::mutex> kLock(m_kFramebufferMutex);
        for (auto& kv : m_kFramebuffers)
            vkDestroyFramebuffer(m_hDevice, kv.second, 0);
        m_kFramebuffers.clear();
    }
    std::lock_guard<std::mutex> kLock(m_kRenderPassMutex);
    for (auto& kv : m_kRenderPasses)
        vkDestroyRenderPass(m_hDevice, kv.second, 0);
    m_kRenderPasses.clear();
}

}  // namespace vk
}  // namespace rhi
