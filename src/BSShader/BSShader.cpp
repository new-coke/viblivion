// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/bsshader.cpp).
#include "BSShader/BlurShader.h"
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
#include "BSShader/ImageSpaceManager.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/CopyShader.h"
#include "BSShader/DebugShader.h"
#include "BSShader/DistantLODShader.h"
#include "BSShader/GeometryDecalShader.h"
#include "BSShader/GethitShader.h"
#include "BSShader/HairShader.h"
#include "BSShader/HDRShader.h"
#include "BSShader/Lighting30Shader.h"
#include "BSShader/MapShader.h"
#include "BSShader/MenuBGShader.h"
#include "BSShader/ParallaxShader.h"
#include "BSShader/ParticleShader.h"
#include "BSShader/PrecipitationShader.h"
#include "BSShader/RefractionShader.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowLightShader.h"
#include "BSShader/ShadowSceneLight.h"
#include "BSShader/SkinShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/TallGrassTriShape.h"
#include "BSShader/TallGrassTriStrips.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStageGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBackToFrontAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBillboardNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDepthStencilBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustumPlanes.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElementsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriBasedGeom.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsDynamicData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiBinaryStream.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include <math.h>
#include <new>
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include <windows.h>
#include "TESShared/FileIO/FileFinder.h"

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0071A9A0 XB1.2.1 0x8260EF58 PC1.2 0x008E6370 PC1.1 F0x00738640 PC1.0 F0x007387F0 XB1.0 ?.
void BSShaderAccumulator::LoadBinary(NiStream& stream)
{
    NiBackToFrontAccumulator::LoadBinary(stream);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x006EB530 XB1.2.1 0x82680E08 PC1.2 0x008E6390 PC1.1 0x00786710 PC1.0 0x0075E970 XB1.0 ?.
void BSShaderAccumulator::LinkObject(NiStream& stream)
{
    NiBackToFrontAccumulator::LinkObject(stream);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00753050 XB1.2.1 0x82658990 PC1.2 0x008E6380 PC1.1 F0x007A8AB0 PC1.0 0x0075F5C0 XB1.0 ?.
bool BSShaderAccumulator::RegisterStreamables(NiStream& stream)
{
    return NiBackToFrontAccumulator::RegisterStreamables(stream);
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x00802640 XB1.2.1 0x826DDED0 PC1.2 0x00811B30 PC1.1 0x008B25D0 PC1.0 0x008B1A80 XB1.0 ?.
bool BSShader::SetupGeometry(NiGeometry* apGeometry)
{
    BSShaderProperty* pprop = new BSShaderProperty;
    apGeometry->AttachProperty(pprop);
    return pprop->SetupGeometry(apGeometry);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00800FE0 XB1.2.1 0x829D74C8 PC1.2 0x008104D0 PC1.1 0x008B1060 PC1.0 0x008B0510 XB1.0 ?.
UInt32 BSShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    m_pkD3DRenderState->UpdateRenderState(pkState);
    return NiD3DShader::PreProcessPipeline(pkGeometry, pkSkin, pkRendererData, pkState, pkEffects, kWorld, kWorldBound);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00801020 XB1.2.1 0x826DDA20 PC1.2 0x00810510 PC1.1 0x008B10A0 PC1.0 0x008B0550 XB1.0 ?.
UInt32 BSShader::UpdatePipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    (void)pkGeometry;
    (void)pkSkin;
    (void)pkRendererData;
    (void)pkState;
    (void)pkEffects;
    (void)kWorld;
    (void)kWorldBound;
    ResetPasses();
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00801420 XB1.2.1 0x826DDB00 PC1.2 0x00810910 PC1.1 0x008B1470 PC1.0 0x008B0920 XB1.0 ?.
void BSShader::ClearPassStages()
{
    ClearPass(spPass[0]);
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007AEF60 XB1.2.1 0x826C7790 PC1.2 0x007BDA40 PC1.1 0x00854EB0 PC1.0 0x00852BD0 XB1.0 ?.
void BSShader::SetCurrentPass(UInt32 aPass, UInt8 aFirstPass)
{
    ePass = aPass;
    bFirstPass = aFirstPass;
}

// FUNCTION PC1.2.1 0x008033B0 XB1.2.1 ? PC1.2 0x00812900 PC1.1 ? PC1.0 ? XB1.0 ?.
template class NiTListBase<NiTPointerAllocator<unsigned int >, BSImageSpaceShader * >;

// FUNCTION PC1.2.1 0x00803670 XB1.2.1 0x82697330 PC1.2 0x00812BC0 PC1.1 0x0089A930 PC1.0 0x008BC730 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008025F0 XB1.2.1 0x826DF4C0 PC1.2 0x00811AE0 PC1.1 0x008B08F0 PC1.0 0x008AFD80 XB1.0 ?.
bool BSShader::Initialize()
{
    if (!NiD3DShader::Initialize(BSShaderManager::pRenderer))
        return false;
    CreateShaders();
    CreateTextures();
    CreateStagesAndPasses();
    m_kPasses.SetSize(1);
    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00801380 XB1.2.1 0x826DDF48 PC1.2 0x00810870 PC1.1 0x008B13E0 PC1.0 0x008B0890 XB1.0 ?.
bool BSShader::CreateStagesAndPasses()
{
    spPass[0] = NiD3DPass::CreateNewPass();
    return true;
}

// Texture that stages keep bound.

// Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x0075FB10 XB1.2.1 ? PC1.2 0x007D76B0 PC1.1 0x006C4520 PC1.0 0x006C4400 XB1.0 ?.
NiPointer<NiTexture> NiD3DTextureStage::GetTexture() const throw()
{
    return m_pkTexture;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00801430 XB1.2.1 0x826DE008 PC1.2 0x00810920 PC1.1 0x008B1480 PC1.0 0x008B0930 XB1.0 ?.
void BSShader::ClearPass(NiD3DPass* apPass)
{
    if (!apPass)
        return;
    SInt32 iStages = apPass->m_uiStageCount;
    for (SInt32 i = 0; i < iStages; ++i)
    {
        NiD3DTextureStage* pStage = apPass->m_kStages.GetAt(i);
        if ((NiTexture*)pStage->GetTexture() != g_spAttenuationXY)
            pStage->m_pkTexture = 0;
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool BSShader::CreateShaders()
{
    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool BSShader::CreateTextures()
{
    return true;
}

// Shared shader name buffer.
// GLOBAL PC1.2.1 0x00B42D80 XB1.2.1 ? PC1.2 0x00B9E8C0 PC1.1 0x00B68D18 PC1.0 0x00B4F060 XB1.0 ?. Name src: inferred
char g_acShaderNameBuffer[256];

// Directory the shader files are loaded from.
// GLOBAL PC1.2.1 0x00B42F68 XB1.2.1 0x82A875E0 PC1.2 0x00B9EAA8 PC1.1 0x00B68F18 PC1.0 0x00B4F260 XB1.0 ?. Name src: inferred
char g_acShaderDirectory[260];

// Name & args & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x00801030 XB1.2.1 0x826DDA50 PC1.2 0x00810520 PC1.1 0x008B10B0 PC1.0 0x008B0560 XB1.0 ?.
void BSShader::MakePath(const char* apFile, char* apResult)
{
    char pext[8];
    char pdrive[16];
    char pfile[128];
    char pshaderdir[260];
    char pdir[260];
    if (apResult)
    {
        _splitpath(apFile, pdrive, pdir, pfile, pext);
        _splitpath(g_acShaderDirectory, pdrive, pshaderdir, 0, 0);
        strcat(pshaderdir, pdir);
        _makepath(apResult, pdrive, pshaderdir, pfile, pext);
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00801110 XB1.2.1 0x826DDB18 PC1.2 0x00810600 PC1.1 0x008B1190 PC1.0 0x008B0640 XB1.0 ?.
void BSShader::SetupDefaultStage(NiD3DTextureStage* apStage, UInt32 aiStageNum, UInt32 aiAddressValue, UInt32 aiMipFilter)
{
    apStage->m_uiStage = aiStageNum;
    apStage->m_pkTextureStageGroup->SetStageState(D3DTSS_TEXCOORDINDEX, aiStageNum, false);
    apStage->m_pkTextureStageGroup->SetStageState(D3DTSS_COLOROP, D3DTOP_DISABLE, false);
    apStage->m_pkTextureStageGroup->SetStageState(D3DTSS_COLORARG1, D3DTA_TEXTURE, false);
    apStage->m_pkTextureStageGroup->SetStageState(D3DTSS_ALPHAOP, D3DTOP_DISABLE, false);
    apStage->m_pkTextureStageGroup->SetStageState(D3DTSS_ALPHAARG1, D3DTA_TEXTURE, false);
    apStage->m_bTextureTransform = false;
    apStage->m_pkTextureStageGroup->SetStageState(D3DTSS_TEXTURETRANSFORMFLAGS, 0, false);
    apStage->m_pkTextureStageGroup->SetSamplerState(D3DSAMP_ADDRESSU, aiAddressValue, false, false);
    apStage->m_pkTextureStageGroup->SetSamplerState(D3DSAMP_ADDRESSV, aiAddressValue, false, false);
    apStage->m_pkTextureStageGroup->SetSamplerState(D3DSAMP_MAGFILTER, aiMipFilter, false, false);
    apStage->m_pkTextureStageGroup->SetSamplerState(D3DSAMP_MINFILTER, aiMipFilter, false, false);
    apStage->m_pkTextureStageGroup->SetSamplerState(D3DSAMP_MIPFILTER, aiMipFilter, false, false);
    apStage->SetFilterMode(NiTexturingProperty::FILTER_TRILERP);
}

#ifdef VIBLIVION
// Keep 1:1 and non-upscale passes on FILTER_NEAREST with the caller's exact half-texel offset;
// when upscaling a scaled scene (Ws x Hs -> W x H), bilinearly filter and center on target pixels
// so resolved MSAA edges stay smooth instead of stair-stepping or shifting top-left.
void BSShader::ConfigureImageSpaceUpscale(BSRenderedTexture* apSource, BSRenderedTexture* apTarget,
    NiD3DTextureStage* apStage, float afRatioX, float afRatioY, float& arHalfX, float& arHalfY, bool abAllowLinear)
{
    if (!apSource)
        return;
    NiRenderTargetGroup* pTgt =
        apTarget ? apTarget->GetRenderTargetGroup() : NiRenderer::GetRenderer()->GetDefaultRenderTargetGroup();
    UInt32 uiSrcW = apSource->GetWidth();
    UInt32 uiSrcH = apSource->GetHeight();
    UInt32 uiTgtW = pTgt ? pTgt->GetWidth(0) : uiSrcW;
    UInt32 uiTgtH = pTgt ? pTgt->GetHeight(0) : uiSrcH;
    bool bUpscale = (uiSrcW < uiTgtW || uiSrcH < uiTgtH);
    if (apStage)
        apStage->SetFilterMode(
            (bUpscale && abAllowLinear) ? NiTexturingProperty::FILTER_BILERP : NiTexturingProperty::FILTER_NEAREST);
    if (bUpscale)
    {
        arHalfX = (0.5f / (float)uiTgtW) * afRatioX;
        arHalfY = (0.5f / (float)uiTgtH) * afRatioY;
    }
}
#endif

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x00801210 XB1.2.1 0x826DDCB0 PC1.2 0x00810700 PC1.1 0x008B1290 PC1.0 0x008B0740 XB1.0 ?.
void GenerateCachePath(char* apCachePath, const char* apFileName, const char* apCacheName, const char* apExtension)
{
    if (apCachePath && apFileName && apCacheName)
    {
        const char* pBase = g_acShaderNameBuffer;
        if (!g_acShaderNameBuffer[0])
            pBase = g_acShaderDirectory;
        strcpy(apCachePath, pBase);
        if (BSShaderManager::bHDR)
            strcat(apCachePath, "HDR.");
        strcat(apCachePath, apCacheName);
    }
}

// Shader model levels.
// GLOBAL PC1.2.1 0x00B42D74 XB1.2.1 0x82A87420 PC1.2 0x00B9E8B4 PC1.1 0x00B68D14 PC1.0 0x00B4F05C XB1.0 ?. Name src: inferred
UInt32 g_uiShaderModelAlternate;

// Pixel shader profile for the active shader model.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007B4780 XB1.2.1 0x826C86A8 PC1.2 0x007C3280 PC1.1 0x0084F270 PC1.0 0x0084D070 XB1.0 ?.
const char* GetPixelShaderProfile(UInt8 aucAlternate)
{
    UInt32 uiModel = aucAlternate ? g_uiShaderModelAlternate : BSShaderManager::eShaderLevel;
    switch (uiModel - 1)
    {
    case 0:
        return "ps_1_3";
    case 1:
        return "ps_2_0";
    case 2:
        return "ps_2_a";
    case 3:
        return "ps_2_b";
    case 4:
        return "ps_2_a";
    case 5:
        return "ps_2_b";
    case 6:
        return "ps_3_0";
    }
    return 0;
}

// Vertex shader profile for the active shader model.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007B47E0 XB1.2.1 0x826C8750 PC1.2 0x007C32E0 PC1.1 0x0084F2D0 PC1.0 0x0084D0D0 XB1.0 ?.
const char* GetVertexShaderProfile()
{
    switch (BSShaderManager::eShaderLevel - 1)
    {
    case 0:
        return "vs_1_1";
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        return "vs_2_0";
    case 6:
        return "vs_3_0";
    }
    return 0;
}

// GLOBAL PC1.2.1 0x00B42E88 XB1.2.1 ? PC1.2 0x00B9E9C8 PC1.1 0x00B68E24 PC1.0 0x00B4F16C XB1.0 ?. Name src: inferred
SInt32 g_iDecalMax;

// Picks the decal limit for the active shader model.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007B4590 XB1.2.1 ? PC1.2 0x007C3090 PC1.1 0x0084F090 PC1.0 0x0084CE80 XB1.0 ?.
void UpdateDecalMax(UInt32 auiMode)
{
    switch (BSShaderManager::eShaderLevel)
    {
    case 1:
    case 2:
        g_iDecalMax = 2;
        return;
    case 3:
        g_iDecalMax = 6;
        return;
    case 4:
        g_iDecalMax = 6;
        return;
    case 5:
    case 6:
    case 7:
        g_iDecalMax = 8;
        return;
    }
    g_iDecalMax = 2;
}

// FUNCTION PC1.2.1 0x00802540 XB1.2.1 0x826DDDB0 PC1.2 0x00811A30 PC1.1 0x008B2530 PC1.0 0x008B19E0 XB1.0 ?.
BSShader::BSShader()
{
    spPass[0] = 0;
    bFirstPass = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x008028E0 XB1.2.1 0x8271DB80 PC1.2 0x00811DD0 PC1.1 0x008BC880 PC1.0 0x008BC670 XB1.0 ?.
void BSImageSpaceShader::Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abNoTarget)
{
    if (abNoTarget == true)
    {
        PushRenderTargetGroup(0, 0);
    }
    else
    {
        BSRenderedTexture* pTarget = *appTarget;
        NiRenderTargetGroup* pGroup = pTarget ? pTarget->GetRenderTargetGroup() : 0;
        PushRenderTargetGroup(pGroup, 0);
    }
    spRenderedTexture7C = *appSource;
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    pRenderer->SetScreenSpaceCameraData(0);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    PopRenderTargetGroups();
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00802890 XB1.2.1 0x826CF1E8 PC1.2 0x00811D80 PC1.1 0x008BC830 PC1.0 0x008BC620 XB1.0 ?.
void BSImageSpaceShader::SetRenderedTexture(BSRenderedTexture* apTexture)
{
    spRenderedTexture7C = apTexture;
}

// FUNCTION PC1.2.1 0x008026C0 XB1.2.1 0x8271DAC8 PC1.2 0x00811BB0 PC1.1 0x008BC690 PC1.0 0x008BC480 XB1.0 ?.
BSImageSpaceShader::BSImageSpaceShader()
{
    spRenderedTexture7C = 0;
    memset(afTimingData, 0, sizeof(afTimingData));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00802830 XB1.2.1 0x8271DA60 PC1.2 0x00811D20 PC1.1 0x008BC7D0 PC1.0 0x008BC5C0 XB1.0 ?.
UInt32 BSImageSpaceShader::PostProcessPipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    spRenderedTexture7C = 0;
    return NiD3DDefaultShader::PostProcessPipeline(apGeometry, apSkin, apRendererData, apState, apEffects, arWorld, arWorldBound);
}

// FUNCTION PC1.2.1 0x008029A0 XB1.2.1 0x8271DB30 PC1.2 0x00811E90 PC1.1 0x008BC940 PC1.0 0x00899AD0 XB1.0 ?.

// FUNCTION PC1.2.1 0x00802760 XB1.2.1 0x8271D9A8 PC1.2 0x00811C50 PC1.1 0x008BC720 PC1.0 0x008BC510 XB1.0 ?.
BSImageSpaceShader::~BSImageSpaceShader()
{
    spRenderedTexture7C = 0;
    memset(afTimingData, 0, sizeof(afTimingData));
}

// FUNCTION PC1.2.1 0x008012E0 XB1.2.1 0x826DDE28 PC1.2 0x008107D0 PC1.1 0x008B1350 PC1.0 0x008B0800 XB1.0 ?.
BSShader::~BSShader()
{
    spPass[0] = 0;
    BSShaderManager::pRenderer->PurgeD3DShader(this);
}

// Table of precompiled shader programs keyed by shader file name.

// GLOBAL PC1.2.1 0x00B430B4 XB1.2.1 ? PC1.2 0x00B9EBF4 PC1.1 0x00B6905C PC1.0 0x00B4F3A4 XB1.0 ?. Name src: inferred
ShaderBufferCreator* g_pkShaderPackageWriter;
// GLOBAL PC1.2.1 0x00B2DD4C XB1.2.1 ? PC1.2 0x00B28BFC PC1.1 0x00AE7BF8 PC1.0 0x00AD25E8 XB1.0 ?. Name src: inferred
bool g_bShaderCacheCheck = true;
// GLOBAL PC1.2.1 0x00B430AE XB1.2.1 ? PC1.2 0x00B9EBEE PC1.1 0x00B69064 PC1.0 0x00B4F3AC XB1.0 ?. Name src: inferred
bool g_bShaderCacheFallback;
// GLOBAL PC1.2.1 0x00B42E8C XB1.2.1 ? PC1.2 0x00B9E9CC PC1.1 0x00B68E28 PC1.0 0x00B4F170 XB1.0 ?. Name src: inferred
extern void (*g_pfnShaderLog)(const char*, ...);

// Compiles (or loads the cached or precompiled) vertex shader program.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x008014E0 XB1.2.1 0x826DE148 PC1.2 0x008109D0 PC1.1 0x008B1540 PC1.0 0x008B09F0 XB1.0 ?.
NiD3DVertexShader* BSShader::CompileVertexShaderHLSL(const char* apPath, const D3DXMACRO* apMacro, const char* apPrefix, const char* apName, UInt32 auiA, UInt32 auiB)
{
    char acCachePath[260];
    FILETIME kCacheTime;
    FILETIME kSourceTime;
    ID3DXBuffer* pCompiled = 0;
    ID3DXBuffer* pError = 0;
    ID3DXConstantTable* pconstTable = 0;
    NiD3DVertexShader* pshader = 0;
    UInt32 uiSize = 0;
    bool bUseCache = true;

    GenerateCachePath(acCachePath, apPath, apName, "vso");
    UInt8* pPrecompiled = 0;
    if (g_pkInitTable)
        pPrecompiled = (UInt8*)g_pkInitTable->Get(apName);
    if (g_bShaderCacheCheck && !pPrecompiled)
    {
        memset(&kCacheTime, 0, sizeof(kCacheTime));
        memset(&kSourceTime, 0, sizeof(kSourceTime));
        bool bCacheFound = BSArchiveFileFinder_GetFileTime(acCachePath, &kCacheTime, 0x20);
        bool bSourceFound = BSArchiveFileFinder_GetFileTime(apPath, &kSourceTime, 0x20);
        if (!bCacheFound && g_bShaderCacheFallback)
        {
            const char* pPath = g_acShaderNameBuffer;
            if (!pPath || !*pPath)
            {
                SetShaderCachePath("cache:\\");
                GenerateCachePath(acCachePath, apPath, apName, "vso");
            }
            bCacheFound = BSArchiveFileFinder_GetFileTime(acCachePath, &kCacheTime, 0x20);
        }
        if (!bSourceFound)
        {
            char perror[260];
            sprintf(perror, "SHADER ERROR : error opening HLSL source file : %s", apPath);
            if (g_pfnShaderLog)
                g_pfnShaderLog(perror, 0);
        }
        if (!bCacheFound)
            bUseCache = false;
        if (kSourceTime.dwHighDateTime > kCacheTime.dwHighDateTime)
            bUseCache = false;
        else if (kSourceTime.dwHighDateTime == kCacheTime.dwHighDateTime && kSourceTime.dwLowDateTime > kCacheTime.dwLowDateTime)
            bUseCache = false;
    }

    bool bOwnsCode = false;
    const void* pCode = 0;
    if (pPrecompiled)
    {
        pCode = pPrecompiled + 0x104;
    }
    else if (!bUseCache)
    {
        D3DXMACRO* pMacro = (D3DXMACRO*)apMacro;
        D3DXMACRO* phdrmacro = 0;
        if (BSShaderManager::bHDR)
        {
            phdrmacro = pMacro;
            while (phdrmacro->Name)
                ++phdrmacro;
            phdrmacro->Name = "HDR";
            phdrmacro->Definition = "";
        }
        BSFile* pFile = FileFinder::GetBSFile(apPath, NiFile::READ_ONLY, 0x2800, 0x20);
        if (pFile && pFile->m_bGood)
        {
            UInt32 uiSourceSize = pFile->GetSize();
            char* pSource = (char*)FormHeap_Allocate(uiSourceSize);
            pFile->NiBinaryStream::Read(pSource, uiSourceSize);
            char pmacro[1300];
            char perror[1300];
            ShaderIncludes includes;
            includes.pcBasePath = apPath;
            pmacro[0] = 0;
            for (UInt32 i = 0; i < 8; i++)
            {
                if (pMacro[i].Name)
                {
                    strcat(pmacro, pMacro[i].Name);
                    if (pMacro[i].Definition && *pMacro[i].Definition)
                    {
                        strcat(pmacro, "=");
                        strcat(pmacro, pMacro[i].Definition);
                    }
                    strcat(pmacro, ", ");
                }
            }
            sprintf(perror, "compiling : %s\n %s %s", apName, apPrefix, pmacro);
            if (g_pfnShaderLog)
                g_pfnShaderLog(perror, 0);
            HRESULT eResult = D3DXCompileShader(pSource, uiSourceSize, apMacro, &includes, "main", apPrefix, 0, &pCompiled, &pError, &pconstTable);
            delete pFile;
            delete pSource;
            if (pError && !pCompiled)
            {
                pmacro[0] = 0;
                for (int i = 0; i < 8; i++)
                {
                    if (!pMacro[i].Name)
                        break;
                    strcat(pmacro, pMacro[i].Name);
                    if (pMacro[i].Definition && *pMacro[i].Definition)
                    {
                        strcat(pmacro, "=");
                        strcat(pmacro, pMacro[i].Definition);
                    }
                    strcat(pmacro, ", ");
                }
                sprintf(perror, "%s\n %s\n %s", apName, pmacro, (const char*)pError->GetBufferPointer());
                if (g_pfnShaderLog)
                    g_pfnShaderLog(perror, 0);
                pError->Release();
                pError = 0;
            }
            if (eResult)
                return 0;
            if (pCompiled)
            {
                FILE* pOut = fopen(acCachePath, "wb");
                if (pOut)
                {
                    uiSize = pCompiled->GetBufferSize();
                    fwrite(pCompiled->GetBufferPointer(), uiSize, 1, pOut);
                    fclose(pOut);
                    ArchiveManager::InvalidateFile(acCachePath);
                    pCode = pCompiled->GetBufferPointer();
                }
                else
                {
                    sprintf(perror, "invalid cache file : %s", acCachePath);
                    if (g_pfnShaderLog)
                        g_pfnShaderLog(perror, 0);
                    pCode = pCompiled->GetBufferPointer();
                }
            }
            if (phdrmacro)
            {
                phdrmacro->Name = 0;
                phdrmacro->Definition = 0;
            }
        }
        else
        {
            if (pFile)
                delete pFile;
            char perror[260];
            sprintf(perror, "SHADER ERROR : error opening hlsl file : %s", apPath);
            if (g_pfnShaderLog)
                g_pfnShaderLog(perror, 0);
            return 0;
        }
    }

    else
    {
        BSFile* pFile = FileFinder::GetBSFile(acCachePath, NiFile::READ_ONLY, 0x2800, 0x20);
        if (pFile)
        {
            if (pFile->m_bGood)
            {
                uiSize = pFile->GetSize();
                pCode = FormHeap_Allocate(uiSize);
                pFile->NiBinaryStream::Read((void*)pCode, uiSize);
                bOwnsCode = true;
            }
            delete pFile;
        }
        else
        {
            char perror[260];
            sprintf(perror, "SHADER ERROR : error opening cache file : %s", acCachePath);
            if (g_pfnShaderLog)
                g_pfnShaderLog(perror, 0);
            return 0;
        }
    }
    if (pCode)
    {
        if (g_pkShaderPackageWriter)
        {
            g_pkShaderPackageWriter->Add(apName, pCode, uiSize);
        }
        else
        {
            rhi::VertexShader* pHandle = 0;
            rhi::Device* pDevice = ((NiD3DRenderer*)BSShaderManager::pRenderer)->m_pkD3DDevice9;
            if (pDevice->CreateVertexShader((const DWORD*)pCode, &pHandle))
            {
                char perror[260];
                sprintf(perror, "SHADER ERROR : failed to create vertex shader : %s", apName);
                if (g_pfnShaderLog)
                    g_pfnShaderLog(perror, 0);
                return 0;
            }
            pshader = new NiD3DVertexShader(BSShaderManager::pRenderer);
            pshader->SetShaderHandle(pHandle);
        }
    }
    if (bOwnsCode)
        FormHeap_Free((void*)pCode);
    return pshader;
}

// Compiles (or loads the cached or precompiled) pixel shader program.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00801C90 XB1.2.1 0x826DEA58 PC1.2 0x00811180 PC1.1 0x008B1CD0 PC1.0 0x008B1180 XB1.0 ?.
NiD3DPixelShader* BSShader::CompilePixelShaderHLSL(const char* apPath, const D3DXMACRO* apMacro, const char* apPrefix, const char* apName, UInt32 auiA, UInt32 auiB)
{
    char acCachePath[260];
    FILETIME kCacheTime;
    FILETIME kSourceTime;
    ID3DXBuffer* pCompiled = 0;
    ID3DXBuffer* pError = 0;
    ID3DXConstantTable* pconstTable = 0;
    NiD3DPixelShader* pshader = 0;
    UInt32 uiSize = 0;
    bool bUseCache = true;

    GenerateCachePath(acCachePath, apPath, apName, "pso");
    UInt8* pPrecompiled = 0;
    if (g_pkInitTable)
        pPrecompiled = (UInt8*)g_pkInitTable->Get(apName);
    if (g_bShaderCacheCheck && !pPrecompiled)
    {
        memset(&kCacheTime, 0, sizeof(kCacheTime));
        memset(&kSourceTime, 0, sizeof(kSourceTime));
        bool bSourceFound = BSArchiveFileFinder_GetFileTime(apPath, &kSourceTime, 0x20);
        bool bCacheFound = BSArchiveFileFinder_GetFileTime(acCachePath, &kCacheTime, 0x20);
        if (!bCacheFound && g_bShaderCacheFallback)
        {
            const char* pPath = g_acShaderNameBuffer;
            if (!pPath || !*pPath)
            {
                SetShaderCachePath("cache:\\");
                GenerateCachePath(acCachePath, apPath, apName, "pso");
            }
            bCacheFound = BSArchiveFileFinder_GetFileTime(acCachePath, &kCacheTime, 0x20);
        }
        if (!bSourceFound)
        {
            char perror[260];
            sprintf(perror, "SHADER ERROR : error opening HLSL source file : %s", apPath);
            if (g_pfnShaderLog)
                g_pfnShaderLog(perror, 0);
        }
        if (!bCacheFound)
            bUseCache = false;
        if (kSourceTime.dwHighDateTime > kCacheTime.dwHighDateTime)
            bUseCache = false;
        else if (kSourceTime.dwHighDateTime == kCacheTime.dwHighDateTime && kSourceTime.dwLowDateTime > kCacheTime.dwLowDateTime)
            bUseCache = false;
    }

    bool bOwnsCode = false;
    const void* pCode = 0;
    if (!(pPrecompiled))
    {
        if (!bUseCache)
        {
            D3DXMACRO* pMacro = (D3DXMACRO*)apMacro;
            D3DXMACRO* phdrmacro = 0;
            if (BSShaderManager::bHDR)
            {
                phdrmacro = pMacro;
                while (phdrmacro->Name)
                    ++phdrmacro;
                phdrmacro->Name = "HDR";
                phdrmacro->Definition = "";
            }
            const char* pProfile = apPrefix;
            if (!strncmp(apPrefix, "ps_2_0", 4))
            {
                pProfile = GetPixelShaderProfile(1);
                if (!pProfile)
                    pProfile = apPrefix;
            }
            BSFile* pFile = FileFinder::GetBSFile(apPath, NiFile::READ_ONLY, 0x2800, 0x20);
            if (!pFile || !pFile->m_bGood)
            {
                if (pFile)
                    delete pFile;
                char perror[260];
                sprintf(perror, "SHADER ERROR : error opening hlsl file : %s", apPath);
                if (g_pfnShaderLog)
                    g_pfnShaderLog(perror, 0);
                return 0;
            }
            UInt32 uiSourceSize = pFile->GetSize();
            char* pSource = (char*)FormHeap_Allocate(uiSourceSize);
            pFile->NiBinaryStream::Read(pSource, uiSourceSize);
            ShaderIncludes includes;
            includes.pcBasePath = apPath;
            char pmacro[1300];
            char perror[1300];
            pmacro[0] = 0;
            for (UInt32 i = 0; i < 8; i++)
            {
                if (pMacro[i].Name)
                {
                    strcat(pmacro, pMacro[i].Name);
                    if (pMacro[i].Definition && *pMacro[i].Definition)
                    {
                        strcat(pmacro, "=");
                        strcat(pmacro, pMacro[i].Definition);
                    }
                    strcat(pmacro, ", ");
                }
            }
            sprintf(perror, "compiling : %s\n %s %s", apName, pProfile, pmacro);
            if (g_pfnShaderLog)
                g_pfnShaderLog(perror, 0);
            HRESULT eResult = D3DXCompileShader(pSource, uiSourceSize, apMacro, &includes, "main", pProfile, 0, &pCompiled, &pError, &pconstTable);
            delete pFile;
            delete pSource;
            if (pError && !pCompiled)
            {
                pmacro[0] = 0;
                for (UInt32 i = 0; i < 8; i++)
                {
                    if (pMacro[i].Name)
                    {
                        strcat(pmacro, pMacro[i].Name);
                        if (pMacro[i].Definition && *pMacro[i].Definition)
                        {
                            strcat(pmacro, "=");
                            strcat(pmacro, pMacro[i].Definition);
                        }
                        strcat(pmacro, ", ");
                    }
                }
                sprintf(perror, "%s\n %s\n %s", apName, pmacro, (const char*)pError->GetBufferPointer());
                if (g_pfnShaderLog)
                    g_pfnShaderLog(perror, 0);
                pError->Release();
                pError = 0;
            }
            if (eResult)
                return 0;
            if (pCompiled)
            {
                FILE* pOut = fopen(acCachePath, "wb");
                uiSize = pCompiled->GetBufferSize();
                fwrite(pCompiled->GetBufferPointer(), uiSize, 1, pOut);
                fflush(pOut);
                fclose(pOut);
                ArchiveManager::InvalidateFile(acCachePath);
                pCode = pCompiled->GetBufferPointer();
            }
            if (phdrmacro)
            {
                phdrmacro->Name = 0;
                phdrmacro->Definition = 0;
            }
        }
        else
        {
            BSFile* pFile = FileFinder::GetBSFile(acCachePath, NiFile::READ_ONLY, 0x2800, 0x20);
            if (!pFile)
            {
                char perror[260];
                sprintf(perror, "SHADER ERROR : error opening cache file : %s", acCachePath);
                if (g_pfnShaderLog)
                    g_pfnShaderLog(perror, 0);
                return 0;
            }
            if (pFile->m_bGood)
            {
                uiSize = pFile->GetSize();
                void* pBuffer = FormHeap_Allocate(uiSize);
                pFile->NiBinaryStream::Read(pBuffer, uiSize);
                pCode = pBuffer;
                bOwnsCode = true;
            }
            delete pFile;
        }
    }
    else
    {
        bUseCache = false;
        pCode = pPrecompiled + 0x104;
    }

    if (pCode)
    {
        if (g_pkShaderPackageWriter)
        {
            g_pkShaderPackageWriter->Add(apName, pCode, uiSize);
        }
        else
        {
            rhi::PixelShader* pHandle = 0;
            rhi::Device* pDevice = ((NiD3DRenderer*)BSShaderManager::pRenderer)->m_pkD3DDevice9;
            if (pDevice->CreatePixelShader((const DWORD*)pCode, &pHandle))
            {
                char perror[260];
                sprintf(perror, "SHADER ERROR : failed to create pixel shader : %s", apName);
                if (g_pfnShaderLog)
                    g_pfnShaderLog(perror, 0);
                return 0;
            }
            pshader = new NiD3DPixelShader(BSShaderManager::pRenderer);
            pshader->SetShaderHandle(pHandle);
        }
    }
    if (bOwnsCode)
        FormHeap_Free((void*)pCode);
    return pshader;
}

// Shader singleton slots, created on first use.
// GLOBAL PC1.2.1 0x00B42EC0 XB1.2.1 ? PC1.2 0x00B9EA00 PC1.1 0x00B68E68 PC1.0 0x00B4F1B0 XB1.0 ?. Name src: inferred
BSShaderManager::SDInfo* g_apShaderSDInfo[0x1C];

// Returns a shader singleton, creating it on first use.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007B4290 XB1.2.1 0x826CB640 PC1.2 0x007C2D90 PC1.1 0x0084ED90 PC1.0 0x0084CB80 XB1.0 ?.
BSShaderManager::SDInfo* BSShaderManager::GetSDInfo(UInt32 auiIndex)
{
    if ((SInt32)auiIndex >= 0 && (SInt32)auiIndex < 0x1C)
    {
    if (!g_apShaderSDInfo[auiIndex])
    {
        switch (auiIndex)
        {
        case 1: g_apShaderSDInfo[auiIndex] = ShadowLightShader::CreateShader(); break;
        case 2: g_apShaderSDInfo[auiIndex] = TallGrassShader::CreateShader(); break;
        case 3: g_apShaderSDInfo[auiIndex] = DistantLODShader::CreateShader(); break;
        case 4:
            BSShaderManager::GetSDInfo(1);
            g_apShaderSDInfo[auiIndex] = SpeedTreeBranchShader::CreateShader();
            break;
        case 5: g_apShaderSDInfo[auiIndex] = SpeedTreeFrondShader::CreateShader(); break;
        case 6: g_apShaderSDInfo[auiIndex] = SpeedTreeLeafShader::CreateShader(); break;
        case 7:
            if ((SInt32)BSShaderManager::eShaderLevel >= 2)
                g_apShaderSDInfo[auiIndex] = BlurShader_P20::CreateShader();
            else
                g_apShaderSDInfo[auiIndex] = BlurShader::CreateShader();
            break;
        case 8:
            if (BSShaderManager::bHDR)
                g_apShaderSDInfo[auiIndex] = HDRShader::CreateShader();
            else
                g_apShaderSDInfo[auiIndex] = 0;
            break;
        case 9: g_apShaderSDInfo[auiIndex] = DebugShader::CreateShader(); break;
        case 10: g_apShaderSDInfo[auiIndex] = SkyShader::CreateShader(); break;
        case 11:
            if ((SInt32)BSShaderManager::eShaderLevel >= 2)
                g_apShaderSDInfo[auiIndex] = GethitShader::CreateShader();
            else
                g_apShaderSDInfo[auiIndex] = 0;
            break;
        case 13: g_apShaderSDInfo[auiIndex] = HairShader::CreateShader(); break;
        case 14: g_apShaderSDInfo[auiIndex] = SkinShader::CreateShader(); break;
        case 15: g_apShaderSDInfo[auiIndex] = ParallaxShader::CreateShader(); break;
        case 16: g_apShaderSDInfo[auiIndex] = GeometryDecalShader::CreateShader(); break;
        case 17: g_apShaderSDInfo[auiIndex] = WaterShader::CreateShader(); break;
        case 18: g_apShaderSDInfo[auiIndex] = NighteyeShader::CreateShader(); break;
        case 19: g_apShaderSDInfo[auiIndex] = WaterShaderHeightMap::CreateShader(); break;
        case 20: g_apShaderSDInfo[auiIndex] = WaterShaderDisplacement::CreateShader(); break;
        case 21:
            if ((SInt32)BSShaderManager::eShaderLevel >= 2)
                g_apShaderSDInfo[auiIndex] = RefractionShader::CreateShader();
            else
                g_apShaderSDInfo[auiIndex] = 0;
            break;
        case 22: g_apShaderSDInfo[auiIndex] = ParticleShader::CreateShader(); break;
        case 23: g_apShaderSDInfo[auiIndex] = BoltShader::CreateShader(); break;
        case 12: g_apShaderSDInfo[auiIndex] = CopyShader::CreateShader(); break;
        case 24:
            if ((SInt32)BSShaderManager::eShaderLevel >= 2)
                g_apShaderSDInfo[auiIndex] = MapShader::CreateShader();
            else
                g_apShaderSDInfo[auiIndex] = 0;
            break;
        case 25: g_apShaderSDInfo[auiIndex] = MenuBGShader::CreateShader(); break;
        case 26:
            if (BSShaderManager::b30Shaders)
                g_apShaderSDInfo[auiIndex] = Lighting30Shader::CreateShader();
            else
                g_apShaderSDInfo[auiIndex] = 0;
            break;
        case 27: g_apShaderSDInfo[auiIndex] = PrecipitationShader::CreateShader(); break;
        }
    }
    return g_apShaderSDInfo[auiIndex];
    }
    return 0;
}

// FUNCTION PC1.2.1 0x00803660 XB1.2.1 ? PC1.2 0x00812BB0 PC1.1 F0x0089A5E0 PC1.0 0x00899A80 XB1.0 ?.

// Sets the sampler states 1 and 2 of a texture stage to one value.
// Name src: inferred.
// FUNCTION PC1.2.1 0x008011E0 XB1.2.1 0x826DDC48 PC1.2 0x008106D0 PC1.1 0x008B1260 PC1.0 0x008B0710 XB1.0 ?.
void SetStageAddressMode(NiD3DTextureStage* apStage, UInt32 auiValue)
{
    apStage->m_pkTextureStageGroup->SetSamplerState(D3DSAMP_ADDRESSU, auiValue, false, false);
    apStage->m_pkTextureStageGroup->SetSamplerState(D3DSAMP_ADDRESSV, auiValue, false, false);
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x008012C0 XB1.2.1 ? PC1.2 0x008107B0 PC1.1 0x008B1330 PC1.0 0x008B07E0 XB1.0 ?.
HRESULT __stdcall ShaderIncludes::Close(LPCVOID pData)
{
    g_formHeap.FreeIfNotNull((void*)pData);
    return 0;
}

#ifdef XENON
HRESULT __stdcall ShaderIncludes::Open(D3DXINCLUDE_TYPE IncludeType, LPCSTR pFileName, LPCVOID pParentData, LPCVOID* ppData, UINT* pBytes,
    LPSTR pFullPath, DWORD cbFullPath)
#else
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00802460 XB1.2.1 - PC1.2 0x00811950 PC1.1 - PC1.0 - XB1.0 -.
HRESULT __stdcall ShaderIncludes::Open(D3DXINCLUDE_TYPE IncludeType, LPCSTR pFileName, LPCVOID pParentData, LPCVOID* ppData, UINT* pBytes)
#endif
{
    char ppath[260];
    ResolveRelativePath(pcBasePath, pFileName, ppath);
    BSFile* pFile = FileFinder::GetBSFile(ppath, NiFile::READ_ONLY, 0x2800, 0x20);
    if (pFile)
    {
        if (pFile->m_bGood)
        {
            UInt32 uiSize = pFile->GetSize();
            void* pBuffer = g_formHeap.AllocateMemory(uiSize, 1);
            UInt32 uiComponent = 1;
            *ppData = pBuffer;
            *pBytes = pFile->BinaryRead(pBuffer, uiSize, &uiComponent, 1);
            delete pFile;
            return 0;
        }
        delete pFile;
    }
    return 0x80004005;
}

// Selects the shader quality mode from the shader versions and the adapter vendor.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007B45F0 XB1.2.1 ? PC1.2 0x007C30F0 PC1.1 0x0084F0E0 PC1.0 0x0084CED0 XB1.0 ?.
void SelectShaderLevel(UInt32 auiPixelVersion, UInt32 auiVertexVersion, bool abForceLow, SInt32 aiExtended, const char* apcVendor, SInt32 aiMemory)
{
    if ((UInt8)((UInt16)auiPixelVersion >> 8) >= 2 && (UInt8)((UInt16)auiVertexVersion >> 8) >= 2)
    {
        BSShaderManager::eShaderLevel = 2;
        BSShaderManager::iEnabledPasses = 0x2F;
    }
    else if ((UInt16)auiPixelVersion >= 0x100 && (UInt16)auiVertexVersion >= 0x100)
    {
        BSShaderManager::eShaderLevel = 1;
        BSShaderManager::bHDR = false;
        BSShaderManager::iEnabledPasses = 0xF;
    }
    else
    {
        BSShaderManager::eShaderLevel = 0;
        BSShaderManager::bHDR = false;
    }
    if (BSShaderManager::eShaderLevel >= 2 && aiExtended && apcVendor)
    {
        if (!_strnicmp(apcVendor, "ati", 3))
        {
            if (aiMemory > 0x60)
            {
                if (BSShaderManager::eShaderLevel == 2)
                    BSShaderManager::eShaderLevel = 6;
                g_uiShaderModelAlternate = 6;
                if (aiMemory > 0xFF)
                    BSShaderManager::b30Shaders = true;
            }
            else
            {
                if (BSShaderManager::eShaderLevel == 2)
                    BSShaderManager::eShaderLevel = 4;
                g_uiShaderModelAlternate = 6;
            }
        }
        else if (!_strnicmp(apcVendor, "nv", 2))
        {
            if (aiMemory > 0x60)
            {
                if (BSShaderManager::eShaderLevel == 2)
                    BSShaderManager::eShaderLevel = 5;
                g_uiShaderModelAlternate = 5;
                if (aiMemory > 0xFF)
                    BSShaderManager::b30Shaders = true;
            }
            else
            {
                if (BSShaderManager::eShaderLevel == 2)
                    BSShaderManager::eShaderLevel = 3;
                g_uiShaderModelAlternate = 5;
            }
        }
        else
        {
            BSShaderManager::eShaderLevel = 2;
            g_uiShaderModelAlternate = 2;
        }
    }
    if (BSShaderManager::eShaderLevel < 2)
        BSShaderManager::iEnabledPasses &= ~0x10;
    UpdateDecalMax(BSShaderManager::eShaderLevel);
    if (abForceLow && BSShaderManager::eShaderLevel)
        BSShaderManager::eShaderLevel = 1;
}

// GLOBAL PC1.2.1 0x00B42E96 XB1.2.1 0x82A8740D PC1.2 0x00B9E9D6 PC1.1 0x00B68E54 PC1.0 0x00B4F19C XB1.0 ?. Name src: inferred
bool g_bBlurP20Flag;

// FUNCTION PC1.2.1 0x008033A0 XB1.2.1 ? PC1.2 0x008128F0 PC1.1 0x0089A5D0 PC1.0 0x00899A50 XB1.0 ?.

// Name src: inferred. Args src: FNV PDB.
// FUNCTION PC1.2.1 F0x00812510 XB1.2.1 ? PC1.2 0x00811EB0 PC1.1 F0x008BC960 PC1.0 F0x008BC750 XB1.0 ?.
bool DistantLODGroup::Add(const UInt32* apInstanceData, UInt32 aiCellKey)
{
    if (usUsed == m_usCount || !apInstanceData)
        return false;
    memcpy(((UInt32*)m_pVertices) + usUsed * 4, apInstanceData, 16);
    ((UInt32*)m_pWeights)[usUsed] = aiCellKey;
    usUsed += 1;
    return true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x008029C0 XB1.2.1 ? PC1.2 0x00811F10 PC1.1 0x00899C90 PC1.0 0x008B7B50 XB1.0 ?.
UInt32 DistantLODGroup::Remove(UInt16 ausIndex)
{
    if (ausIndex < usUsed)
    {
        UInt16 usLast = usUsed - 1;
        UInt16 usTarget = ausIndex;
        if (ausIndex != usLast)
        {
            ((D3DXVECTOR4*)m_pVertices)[ausIndex] = ((D3DXVECTOR4*)m_pVertices)[usLast];
            m_pWeights[ausIndex] = m_pWeights[usLast];
            usTarget = usLast;
        }
        UInt32 uiOffset = usTarget << 4;
        float* pZ = (float*)(m_pVertices + uiOffset + 8);
        *pZ = (float)(*pZ - 10.0f);
        *(float*)(m_pVertices + uiOffset + 12) = 0.0f;
        usUsed--;
        g_iDistantLODVertexUsed--;
    }
    return usUsed;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00802A60 XB1.2.1 0x8275A2A8 PC1.2 0x00811FB0 PC1.1 0x00899D20 PC1.0 0x008B7BE0 XB1.0 ?.
SInt32 DistantLODGroup::RemoveTerrainChunk(UInt32 auiWeight)
{
    for (SInt32 i = usUsed - 1; i >= 0; i--)
    {
        if (auiWeight == m_pWeights[i])
            Remove(i);
    }
    return usUsed;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00800FD0 XB1.2.1 ? PC1.2 F0x008104C0 PC1.1 F0x008B1050 PC1.0 F0x008B0500 XB1.0 ?.
void BSShader::RecreateRendererData()
{
    NiD3DDefaultShader::RecreateRendererData();
}
// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x00800B10 XB1.2.1 ? PC1.2 F0x0080FD70 PC1.1 F0x008A2410 PC1.0 F0x008A18A0 XB1.0 ?.
void RefractionShader::ClearPassStages()
{
    ClearPass(aspPass9C[0]);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
UInt32 SkyShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    m_pkD3DRenderState->ApplyWireframe((const NiWireframeProperty*)((NiPropertyState*)pkState)->GetAt(8));
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
UInt32 NighteyeShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    m_pkD3DRenderState->ApplyWireframe((const NiWireframeProperty*)((NiPropertyState*)pkState)->GetAt(8));
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
UInt32 RefractionShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    m_pkD3DRenderState->ApplyWireframe((const NiWireframeProperty*)((NiPropertyState*)pkState)->GetAt(8));
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void BSShader::CreateConstantMaps(void)
{
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void BSShader::ReloadShaders(void)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
SInt32 BSShader::GetShaderType()
{
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00741360 XB1.2.1 ? PC1.2 F0x004195D0 PC1.1 F0x004185F0 PC1.0 F0x00802B80 XB1.0 ?.
SInt32 RefractionShader::GetShaderType()
{
    return 11;
}

// The shipped build compiles the shader manager's assert out to a shared "return 0" body.
// Name src: inferred.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
UInt32 BSShaderManagerAssert(const char* apExpr, const char* apFile, UInt32 auiLine)
{
    return 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
int ShowAssertionDialog(const char* pcMessage, const char* pcSourcePath, int iFlags)
{
    return 0;
}

// Release stub of the test-model spreadsheet logger; kept out of TESDataHandler.cpp, where 1.0/1.1 call
// it.
// Name src: inferred.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
int LogUnusedTexture(const char* apFile, const char* apFormat, ...)
{
    return 0;
}

// Release stub of the TestAllCells spreadsheet writer; kept out of TES.cpp for the same reason.
// Name src: inferred.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
void TES_AppendToFile(const char* apcFile, const char* apcFormat, ...)
{
}

// GLOBAL PC1.2.1 0x00B46128 XB1.2.1 ? PC1.2 0x00BA1CA8 PC1.1 0x00B6C6AC PC1.0 0x00B52A28 XB1.0 ?. Name src: inferred
float g_fGethitHitIntensity;
// GLOBAL PC1.2.1 0x00B4612C XB1.2.1 ? PC1.2 0x00BA1CAC PC1.1 0x00B6C6B0 PC1.0 0x00B52A2C XB1.0 ?. Name src: inferred
float g_fGethitBlockIntensity;
// GLOBAL PC1.2.1 0x00B46130 XB1.2.1 ? PC1.2 0x00BA1CB0 PC1.1 0x00B6C6B4 PC1.0 0x00B52A30 XB1.0 ?. Name src: inferred
float g_fGethitValue30;
// GLOBAL PC1.2.1 0x00B2C1E8 XB1.2.1 ? PC1.2 0x00B27058 PC1.1 0x00AE7730 PC1.0 0x00AD2054 XB1.0 ?. Name src: inferred
UInt32 g_uiBlurP20PassCount = 1;
// GLOBAL PC1.2.1 0x00B2C1EC XB1.2.1 ? PC1.2 0x00B2705C PC1.1 0x00AE7668 PC1.0 0x00AD2058 XB1.0 ?. Name src: inferred
float g_fBlurP20Radius = 0.01f;
// GLOBAL PC1.2.1 0x00B2C2B0 XB1.2.1 ? PC1.2 0x00B27120 PC1.1 0x00AE7664 PC1.0 0x00AD2120 XB1.0 ?. Name src: inferred
float g_fBlurAlphaAddInterior = 0.1f;
// GLOBAL PC1.2.1 0x00B2C2B4 XB1.2.1 ? PC1.2 0x00B27124 PC1.1 0x00AE7734 PC1.0 0x00AD2124 XB1.0 ?. Name src: inferred
float g_fBlurAlphaAddExterior = 0.3f;
// GLOBAL PC1.2.1 0x00B2C2B8 XB1.2.1 ? PC1.2 0x00B27128 PC1.1 0x00AE7738 PC1.0 0x00AD2128 XB1.0 ?. Name src: inferred
UInt32 g_uiBlurTexSize = 256;

// GLOBAL PC1.2.1 0x00B42D7C XB1.2.1 ? PC1.2 0x00B9E8BC PC1.1 0x00B68E1C PC1.0 0x00B4F164 XB1.0 ?. Name src: inferred
BSImageSpaceRenderer* g_pkShutdownCubeMapCameraData;

// ---- moved from SunDamageEffect.cpp: exe layout puts these in this TU ----
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007B4830 XB1.2.1 0x826C87C8 PC1.2 0x007C3330 PC1.1 0x0084F320 PC1.0 0x0084D120 XB1.0 ?.
void BSShaderManager::SetImageSpaceGlowParam(UInt32 auiBlendType, UInt32 auiBlurPasses, float afBlurRadius, float afAlphaAddInterior, float afAlphaAddExterior, SInt32 aiBlurTexSize)
{
    BlurShader::iBlendType = (BlurShader::eBlendType)auiBlendType;
    g_uiBlurP20PassCount = auiBlurPasses;
    g_fBlurP20Radius = afBlurRadius;
    g_fBlurAlphaAddInterior = afAlphaAddInterior;
    g_fBlurAlphaAddExterior = afAlphaAddExterior;
    g_uiBlurTexSize = aiBlurTexSize;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007B4870 XB1.2.1 ? PC1.2 0x007C3370 PC1.1 0x0084F360 PC1.0 0x0084D160 XB1.0 ?.
void BSShaderManager::SetGethitShaderParam(float afX, float afY, float afZ)
{
    g_fGethitHitIntensity = afX;
    g_fGethitBlockIntensity = afY;
    g_fGethitValue30 = afZ;
}

// Draws one image space shader through the global shader list.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007B4900 XB1.2.1 0x826C8848 PC1.2 0x007C3400 PC1.1 0x0084F3F0 PC1.0 0x0084D1F0 XB1.0 ?.
void BSShaderManager::RenderImageSpaceEffect(BSImageSpaceShader* apShader, NiD3DRenderer* apRenderer, BSRenderedTexture* apTexture, BSRenderedTexture* apTarget)
{
    g_pkShutdownCubeMapCameraData->RenderShader(apShader, apRenderer, apTexture, apTarget);
}
