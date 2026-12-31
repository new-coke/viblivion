// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiRenderer.cpp).
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Ni2DBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinPartition.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include <windows.h>

// GLOBAL PC1.2.1 0x00B3F928 XB1.2.1 0x82A85348 PC1.2 0x00BA4828 PC1.1 0x00B01C80 PC1.0 0x00AE8000 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiRenderer* NiRenderer::ms_pkRenderer;

// GLOBAL PC1.2.1 0x00B3F92C XB1.2.1 ? PC1.2 0x00BA482C PC1.1 0x00B01C84 PC1.0 0x00AE8004 XB1.0 ?. Name src: FNV PDB
NiPoint3 NiRenderer::PosAdjust;

// INIT PC1.2.1 0x00A09A30 XB1.2.1 ? PC1.2 0x00A05A40 PC1.1 0x009DB820 PC1.0 0x009CA1D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F938 XB1.2.1 0x82A85358 PC1.2 0x00BA4838 PC1.1 0x00B01C90 PC1.0 0x00AE8010 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiRenderer, NiObject);

// FUNCTION PC1.2.1 0x00701700 XB1.2.1 0x825FE2A0 PC1.2 0x008CCEF0 PC1.1 0x006F2F60 PC1.0 0x006F3140 XB1.0 ?.
NiRenderer::NiRenderer() throw() :
    m_bRenderTargetGroupActive(false),
    m_eFrameState(FRAMESTATE_OUTSIDE_FRAME),
    m_uiFrameID(0),
    m_bBatchRendering(false)
{
    m_eFrameState = FRAMESTATE_OUTSIDE_FRAME;
    m_eOffScreenFrameState = FRAMESTATE_OUTSIDE_FRAME;
    m_uiFrameID = 0;
    m_bRenderTargetGroupActive = false;
    m_bBatchRendering = false;
    ms_pkRenderer = this;
}

// Name src: Gamebryo 2.3.0.1. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007014C0 XB1.2.1 ? PC1.2 0x008CCD10 PC1.1 0x006F2D70 PC1.0 0x006F2F50 XB1.0 ?.
void NiRenderer::RemoveMaterial(NiMaterialProperty* pkMaterial)
{
    if (ms_pkRenderer)
        ms_pkRenderer->PurgeMaterial(pkMaterial);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007014E0 XB1.2.1 ? PC1.2 0x008CCD30 PC1.1 0x006F2D90 PC1.0 0x006F2F70 XB1.0 ?.
void NiRenderer::RemoveScreenTextureRendererData(NiScreenTexture* pkScreenTexture)
{
    if (ms_pkRenderer)
        ms_pkRenderer->PurgeScreenTextureRendererData(pkScreenTexture);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00701500 XB1.2.1 ? PC1.2 0x008CCD50 PC1.1 0x006F2DB0 PC1.0 0x006F2F90 XB1.0 ?.
void NiRenderer::RemoveSkinPartitionRendererData(NiSkinPartition* pkSkinPartition)
{
    if (ms_pkRenderer)
        ms_pkRenderer->PurgeSkinPartitionRendererData(pkSkinPartition);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00701520 XB1.2.1 ? PC1.2 0x008CCD70 PC1.1 0x006F2DD0 PC1.0 0x006F2FB0 XB1.0 ?.
void NiRenderer::RemoveSkinInstance(NiSkinInstance* pkSkinInstance)
{
    if (ms_pkRenderer)
        ms_pkRenderer->PurgeSkinInstance(pkSkinInstance);
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00701540 XB1.2.1 0x825FE0B8 PC1.2 0x008CCD90 PC1.1 0x006F2DF0 PC1.0 0x006F2FD0 XB1.0 ?.
bool NiRenderer::MapWindowPointToBufferPoint(UInt32 uiX, UInt32 uiY, float& fX, float& fY)
{
    NiRenderTargetGroup* pkCurrentRTGroup = static_cast<NiDX9Renderer*>(this)->m_bRenderTargetGroupActive ?
        GetCurrentRenderTargetGroup() : GetDefaultRenderTargetGroup();
    UInt32 uiXSize = pkCurrentRTGroup->GetWidth(0);
    UInt32 uiYSize = pkCurrentRTGroup->GetHeight(0);
    if (uiXSize && uiYSize)
    {
        fX = (float)uiX / (float)uiXSize;
        fY = 1.0f - (float)uiY / (float)uiYSize;
        return true;
    }
    return false;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007015F0 XB1.2.1 0x825FE1C0 PC1.2 0x008CCE40 PC1.1 0x006F2EA0 PC1.0 0x006F3080 XB1.0 ?.
void NiRenderer::Do_BeginBatch(NiPropertyState* pkPropertyState, NiDynamicEffectState* pkEffectState)
{
    m_pkCurrProp = pkPropertyState;
    m_pkCurrEffects = pkEffectState;
}

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00701610 XB1.2.1 0x825FE090 PC1.2 0x008CCE60 PC1.1 0x006F2EC0 PC1.0 0x006F30A0 XB1.0 ?.
const NiPixelFormat* NiRenderer::FindClosestDepthStencilFormat(const NiPixelFormat* pkFrontBufferFormat) const
{
    return FindClosestDepthStencilFormat(pkFrontBufferFormat, 32, 8);
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00701A30 XB1.2.1 0x825FE778 PC1.2 0x008CD230 PC1.1 0x006F3320 PC1.0 0x006F3500 XB1.0 ?.
void NiRenderer::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiObject::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiRenderer::ms_RTTI.GetName()));
}

// FUNCTION PC1.2.1 0x0076BED0 XB1.2.1 ? PC1.2 0x008A4DF0 PC1.1 0x006D0A90 PC1.0 0x006D0A60 XB1.0 ?.

// Batch rendering falls back to immediate rendering when the batch is not
// recording: record the geometry's state, then dispatch through the vtable.
// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00701840 XB1.2.1 0x825FE3E0 PC1.2 0x008CD040 PC1.1 0x006F30A0 PC1.0 0x006F3280 XB1.0 ?.
void NiRenderer::Do_BatchRenderShape(NiTriShape* pkTriShape)
{
    m_pkCurrProp = (pkTriShape)->GetPropertyState();
    m_pkCurrEffects = (pkTriShape)->GetEffectState();
    RenderShape(pkTriShape);
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00701790 XB1.2.1 0x825FE348 PC1.2 0x008CCF90 PC1.1 0x006F3000 PC1.0 0x006F31E0 XB1.0 ?.
NiRenderer::~NiRenderer()
{
    ms_pkRenderer = NULL;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00701480 XB1.2.1 0x825FDF70 PC1.2 0x008CCCD0 PC1.1 0x006F2D30 PC1.0 0x006F2F10 XB1.0 ?.
void NiRenderer::RemoveEffect(NiDynamicEffect* pkEffect)
{
    if (ms_pkRenderer)
        ms_pkRenderer->PurgeEffect(pkEffect);
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007018F0 XB1.2.1 0x825FE558 PC1.2 0x008CD0F0 PC1.1 0x006F3150 PC1.0 0x006F3330 XB1.0 ?.
void NiRenderer::Do_BatchRenderStrips(NiTriStrips* pkTriStrips)
{
    m_pkCurrProp = pkTriStrips->GetPropertyStateP();
    m_pkCurrEffects = pkTriStrips->GetEffectState();
    RenderTristrips(pkTriStrips);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00701630 XB1.2.1 ? PC1.2 0x008CCE80 PC1.1 0x006F2EE0 PC1.0 0x006F30C0 XB1.0 ?.
void NiRenderer::_SDMShutdown()
{
    ms_pkRenderer = NULL;
}

// FUNCTION PC1.2.1 0x00701A10 XB1.2.1 0x825FE728 PC1.2 0x008CD210 PC1.1 0x006F3300 PC1.0 0x006F34E0 XB1.0 ?.

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x007014A0 XB1.2.1 ? PC1.2 0x008CCCF0 PC1.1 0x006F2D50 PC1.0 0x006F2F30 XB1.0 ?.
void NiRenderer::RemoveGeometryData(NiGeometryData* pkData)
{
    if (ms_pkRenderer)
        ms_pkRenderer->PurgeGeometryData(pkData);
}

// Width and height of the default back buffer.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00701640 XB1.2.1 0x825FE1D0 PC1.2 0x008CCE90 PC1.1 0x006F2EF0 PC1.0 0x006F30D0 XB1.0 ?.
UInt32 NiRenderer::GetBackbufferWidth()
{
    NiRenderTargetGroup* pGroup = GetDefaultRenderTargetGroup();
    if (!pGroup)
        return 0;
    Ni2DBuffer* pBuffer = pGroup->GetBuffer(0);
    if (!pBuffer)
        return 0;
    return pBuffer->GetWidth();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00701670 XB1.2.1 0x825FE238 PC1.2 0x008CCEC0 PC1.1 0x006F2F10 PC1.0 0x006F30F0 XB1.0 ?.
UInt32 NiRenderer::GetBackbufferHeight()
{
    NiRenderTargetGroup* pGroup = GetDefaultRenderTargetGroup();
    if (!pGroup)
        return 0;
    Ni2DBuffer* pBuffer = pGroup->GetBuffer(0);
    if (!pBuffer)
        return 0;
    return pBuffer->GetHeight();
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00405710 XB1.2.1 ? PC1.2 0x004056D0 PC1.1 0x00405090 PC1.0 0x004050E0 XB1.0 ?.
void NiRenderer::SetAccumulator(NiAccumulator* accumulator)
{
    m_spAccum = accumulator;
}

#ifndef VIBLIVION
// Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00405760 XB1.2.1 ? PC1.2 0x00405720 PC1.1 0x00405010 PC1.0 0x00405060 XB1.0 ?.
NiPointer<NiPropertyState> NiGeometry::GetPropertyState() const
{
    return m_spPropertyState;
}
#endif

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiRenderer::Do_EndBatch(void)
{
}

#ifndef XENON // the Xbox build compiles error messages out
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiDX9Renderer::Error(const char* format, ...)
{
}
#endif

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void NiDX9Renderer::Message(const char* format, ...)
{
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void (NiDX9Renderer::Warning)(const char* format, ...)
{
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006A1DE0 XB1.2.1 ? PC1.2 0x008CCF80 PC1.1 0x006F2FF0 PC1.0 0x006F31D0 XB1.0 ?.
bool NiRenderer::PrecacheGeometry(NiGeometry* pkGeometry, UInt32 uiBonesPerPartition, UInt32 uiBonesPerVertex, NiD3DShaderDeclaration* apShaderDesc)
{
    return false;
}

// Name & args src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00701970 XB1.2.1 0x825FE660 PC1.2 0x008CD170 PC1.1 0x006F3200 PC1.0 0x006F33E0 XB1.0 ?.
void NiRenderer::SetCameraData(const NiCamera* pkCamera)
{
    NiPoint3 right = pkCamera->GetWorldRightVector();
    NiPoint3 up = pkCamera->GetWorldUpVector();
    NiPoint3 direction = pkCamera->GetWorldDirection();
    SetCameraData(pkCamera->GetWorldLocation(), direction, up, right,
        pkCamera->GetViewFrustum(),
        *reinterpret_cast<const NiRect<float>*>(&pkCamera->GetViewPort()));
}
