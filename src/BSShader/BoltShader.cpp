// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/boltshader.cpp).
#include "BSShader/BlurShader.h"
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
#include "BSShader/BoltShaderProperty.h"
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
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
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
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/IOManager.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectTREE.h"
#include "Types.h"
#include <windows.h>
#ifdef VIBLIVION
#include "BSHavok/bhkWorld.h"
#endif
// Removes the absorb effect object from the scene.
// GLOBAL PC1.2.1 0x00B46900 XB1.2.1 0x82A8B068 PC1.2 0x00BA2480 PC1.1 0x00B6C8A8 PC1.0 0x00B52C20 XB1.0 ?. Name src: inferred
static SInt32 g_iBoltLoadedCount;

// INIT PC1.2.1 0x00A11B80 XB1.2.1 ? PC1.2 0x00A05150 PC1.1 0x009EE760 PC1.0 0x009DD110 XB1.0 ?.
// DEST PC1.2.1 0x00A277F0 XB1.2.1 ? PC1.2 0x00A26E90 PC1.1 0x009FB2B0 PC1.0 0x009E9C40 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4690C XB1.2.1 0x82A8B06C PC1.2 0x00BA248C PC1.1 0x00B6C8B4 PC1.0 0x00B52C2C XB1.0 ?. Name src: inferred
NiPointer<NiTriShape> g_spBoltGeometry;

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F4420 XB1.2.1 0x8270DDB8 PC1.2 0x00803690 PC1.1 0x008978B0 PC1.0 0x00897650 XB1.0 ?.
void BoltShader::Stop(NiNode* apNode, BoltShaderProperty* apProp)
{
    if (!apNode || !apProp)
        return;
    for (UInt32 i = 0; i < apNode->m_kChildren.GetEffectiveSize(); i++)
    {
        NiAVObject* child = apNode->GetAt(i);
        BSShaderProperty* property = child ? (BSShaderProperty*)child->GetProperty(NiProperty::SHADE) : 0;
        BOOL bLightning = !property ? 0 : property->GetShaderPropertyType() == 0xD;
        BSShaderProperty* lightning = bLightning ? property : 0;
        if (lightning && lightning == apProp)
            apNode->DetachChildAt(i);
    }
    if (--g_iBoltLoadedCount <= 0)
    {
        g_spBoltGeometry = 0;
        g_iBoltLoadedCount = 0;
    }
}

// INIT PC1.2.1 0x00A11B90 XB1.2.1 ? PC1.2 0x00A05160 PC1.1 0x009EE770 PC1.0 0x009DD120 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B46904 XB1.2.1 0x82A8B070 PC1.2 0x00BA2484 PC1.1 0x00B6C8AC PC1.0 0x00B52C24 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BoltShader, NiD3DDefaultShader);

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x007F35F0 XB1.2.1 ? PC1.2 F0x007F1D60 PC1.1 0x00886FA0 PC1.0 F0x00896860 XB1.0 ?.
void BoltShader::ReloadShaders()
{
    LoadShaders();
    LoadStagesAndPasses();
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F4540 XB1.2.1 ? PC1.2 0x008037B0 PC1.1 0x008979C0 PC1.0 0x00897760 XB1.0 ?.
void BoltShader::ClearPassStages()
{
    ClearPass(spBoltPass);
}

// FUNCTION PC1.2.1 0x007F4C70 XB1.2.1 0x8270DF10 PC1.2 0x00803EE0 PC1.1 0x00898100 PC1.0 0x00897EA0 XB1.0 ?.

// Shader type of the bolt property is 13.
// GLOBAL PC1.2.1 0x00B468FC XB1.2.1 0x82A8B064 PC1.2 0x00BA247C PC1.1 0x00B6C8A4 PC1.0 0x00B52C1C XB1.0 ?. Name src: FNV PDB
UInt32 BoltShader::iMaxSegments;

// Segment count for the bolt quality, cached on first use.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline UInt32 GetBoltMaxSegments()
{
    if (!BoltShader::iMaxSegments)
        BoltShader::iMaxSegments = BSShaderManager::eShaderLevel >= 2 ? 0xEB : 0x4B;
    return BoltShader::iMaxSegments;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007F4790 XB1.2.1 0x8270DFF0 PC1.2 0x00803A00 PC1.1 0x00897BE0 PC1.0 0x00897980 XB1.0 ?.
UInt32 BoltShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    BSShaderProperty* pProperty = (BSShaderProperty*)apState->GetShade();
    int iBolt;
    if (!pProperty)
        iBolt = 0;
    else
        iBolt = pProperty->GetShaderPropertyType() == 13;
    BoltShaderProperty* pBolt = iBolt ? (BoltShaderProperty*)pProperty : 0;
    if (pBolt)
    {
        NiD3DTextureStage* pStage = spBoltPass->m_kStages.GetAt(0);
        pStage->m_pkTexture = 0;
        pStage->SetClampMode(NiTexturingProperty::WRAP_S_WRAP_T);
#ifdef VIBLIVION
        // Causally interpolate bolt timer, short/long extension distances, and per-segment Y travel into BoltShader's
        // upload scratch buffer at t_render = T_{n-1} + alpha * dT without mutating BoltShaderProperty state.
        // Only interpolate when pBolt updated on the current world simulation tick so post-impact ticks that skip
        // UpdateBolt hold the impact pose steady instead of oscillating at 60 Hz.
        const float fInterpAlpha = ParticleShader::GetEffectiveInterpAlpha();
        const UInt32 uiWorldTickSeq = bhkWorld::QWorldSimTickSeq();
        const bool bInterpBolt = pBolt->bHasPrevBoltTick && uiWorldTickSeq != 0
            && pBolt->uiLastUpdateTickSeq == uiWorldTickSeq && fInterpAlpha < 1.0f - 1e-5f;
        fVars[0] = bInterpBolt ? (pBolt->fPrevTimer + (pBolt->fTimer - pBolt->fPrevTimer) * fInterpAlpha)
                               : pBolt->fTimer;
#else
        fVars[0] = pBolt->fTimer;
#endif
        fVars[1] = (float)pBolt->iNumBolts * (float)pBolt->iSegmentsPerBolt;
        fVars[2] = (float)pBolt->iSegmentsPerBolt;
        fVars[3] = pBolt->fSegmentVariance;
        fVars[4] = (float)pBolt->iBoltStartSegment;
        fVars[5] = (float)pBolt->iBoltEndSegment;
        fVars[6] = pBolt->fBoltSmallWidth;
        fVars[7] = pBolt->fBoltGrowWidth;
        float fFade = pBolt->bWrapped ? -1.0f : 1.0f;
        fVars[8] = fFade;
        fVars[9] = pBolt->fAlpha;
#ifdef VIBLIVION
        if (bInterpBolt)
        {
            fVars[10]
                = pBolt->fPrevDistanceShort + (pBolt->fDistanceShort - pBolt->fPrevDistanceShort) * fInterpAlpha;
            fVars[11] = pBolt->fPrevDistanceLong + (pBolt->fDistanceLong - pBolt->fPrevDistanceLong) * fInterpAlpha;
        }
        else
        {
            fVars[10] = pBolt->fDistanceShort;
            fVars[11] = pBolt->fDistanceLong;
        }
#else
        fVars[10] = pBolt->fDistanceShort;
        fVars[11] = pBolt->fDistanceLong;
#endif
        CoreColor = pBolt->CoreColor;
        GlowColor = pBolt->GlowColor;
#ifdef VIBLIVION
        const UInt32 uiMaxSegs = GetBoltMaxSegments();
        memcpy(pSegmentData, pBolt->pSegmentData, uiMaxSegs << 4);
        if (bInterpBolt && pBolt->fLastSegmentMoveDelta != 0.0f && pBolt->iSegmentsPerBolt > 0)
        {
            const float fBackMove = pBolt->fLastSegmentMoveDelta * (1.0f - fInterpAlpha);
            UInt8 ucWrap = pBolt->bWrapped;
            SInt32 iIndex = pBolt->iBoltStartSegment;
            while ((ucWrap && iIndex < pBolt->iSegmentsPerBolt) || iIndex <= pBolt->iBoltEndSegment)
            {
                for (SInt32 iLane = 0; iLane < pBolt->iNumBolts; ++iLane)
                {
                    const SInt32 iSlot = pBolt->iSegmentsPerBolt * iLane + iIndex;
                    if (iSlot >= 0 && (UInt32)iSlot < uiMaxSegs)
                        ((SegmentData*)pSegmentData)[iSlot].fYPos -= fBackMove;
                }
                ++iIndex;
                if (iIndex >= pBolt->iSegmentsPerBolt && ucWrap)
                {
                    iIndex = 0;
                    ucWrap = 0;
                }
            }
        }
#else
        memcpy(pSegmentData, pBolt->pSegmentData, GetBoltMaxSegments() << 4);
#endif
        m_kPasses.SetAt(m_uiPassCount, spBoltPass);
        ++m_uiPassCount;
    }
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007F3B90 XB1.2.1 0x8270D518 PC1.2 0x00802E00 PC1.1 0x00896FD0 PC1.0 0x00896D70 XB1.0 ?.
SInt32 BoltShader::GetShaderType()
{
    return 0x1A;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007DF570 XB1.2.1 0x826FA768 PC1.2 F0x00808DE0 PC1.1 F0x00886FC0 PC1.0 0x00888B00 XB1.0 ?.
UInt32 BoltShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    return NiD3DShader::PreProcessPipeline(pkGeometry, pkSkin, pkRendererData, pkState, pkEffects, kWorld, kWorldBound);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F46E0 XB1.2.1 0x8270DF60 PC1.2 0x00803950 PC1.1 0x00897B30 PC1.0 0x008978D0 XB1.0 ?.
bool BoltShader::LoadStagesAndPasses()
{
    if (!(NiD3DPass*)spBoltPass)
        spBoltPass = NiD3DPass::CreateNewPass();
    PresetStages();
    return true;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007F3BE0 XB1.2.1 0x8270CEB0 PC1.2 0x00802E50 PC1.1 0x00897040 PC1.0 0x00896DE0 XB1.0 ?.
void BoltShader::RecreateRendererData()
{
    if (m_spShaderDecl)
    {
        spBoltVertexShader->RecreateRendererData();
        spBoltPixelShader->RecreateRendererData();
    }
    NiD3DShader::RecreateRendererData();
}


// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F3C10 XB1.2.1 0x8270D670 PC1.2 0x00802E80 PC1.1 0x00897070 PC1.0 0x00896E10 XB1.0 ?.
void BoltShader::CreateConstantMaps()
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    char acDebugName[0x100];  // 1.0/1.1 /GS cookie: a char buffer whose use was compiled out
#endif
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("WorldViewProjTranspose", 0x20000009, 0, 0, 4, 0, 0, 0, 0, false);
        m_spVertexConstantMap->AddEntry("fVars", 0x10000009, 0, 4, 4, "", 0x40, 4, fVars, false);
        m_spVertexConstantMap->AddEntry("EyePosition", 0x10000007, 0, 8, 1, "", 0x10, 4, &EyePosition, false);
        UInt32 uiSegments = GetBoltMaxSegments();
#ifdef XENON
        // Xbox 360 only: the bolt data starts at register 10.
        m_spVertexConstantMap->AddEntry("bolt data", 0x10000009, 0, 0xA, uiSegments, "", uiSegments << 4, 4, pSegmentData, false);
#else
        m_spVertexConstantMap->AddEntry("bolt data", 0x10000009, 0, 0xE, uiSegments, "", uiSegments << 4, 4, pSegmentData, false);
#endif
    }
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("CoreColor", 0x10000007, 0, 0, 1, "", 0x10, 4, &CoreColor, false);
        m_spPixelConstantMap->AddEntry("GlowColor", 0x10000007, 0, 1, 1, "", 0x10, 4, &GlowColor, false);
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F3FF0 XB1.2.1 0x8270CF18 PC1.2 0x00803260 PC1.1 0x00897480 PC1.0 0x00897220 XB1.0 ?.
void BoltShader::LoadShaders()
{
    BSShader::tshader vertexShaderParams;
    vertexShaderParams.pFilename = "bolt\\v\\bolt.v.hlsl";
    vertexShaderParams.pMacros[0].Name = 0;
    vertexShaderParams.pMacros[0].Definition = 0;
    vertexShaderParams.pMacros[1].Name = 0;
    memset(&vertexShaderParams.pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    char ptempFName[0x104];
    char pcacheFName[0x104];
    BSShader::MakePath(vertexShaderParams.pFilename, ptempFName);
    sprintf(pcacheFName, "BOLT.vso");
    spBoltVertexShader = BSShader::CompileVertexShaderHLSL(ptempFName, vertexShaderParams.pMacros, "vs_1_1", pcacheFName, 0, 0);
    const char* pcProfile = "ps_1_3";
    if (BSShaderManager::eShaderLevel >= 2)
        pcProfile = "ps_2_0";
    BSShader::tshader pixelShaderParams;
    pixelShaderParams.pFilename = "bolt\\p\\bolt.p.hlsl";
    pixelShaderParams.pMacros[0].Name = 0;
    pixelShaderParams.pMacros[0].Definition = 0;
    pixelShaderParams.pMacros[1].Name = 0;
    memset(&pixelShaderParams.pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    BSShader::MakePath(pixelShaderParams.pFilename, ptempFName);
    sprintf(pcacheFName, "BOLT.pso");
    spBoltPixelShader = BSShader::CompilePixelShaderHLSL(ptempFName, pixelShaderParams.pMacros, pcProfile, pcacheFName, 0, 0);
}

// GLOBAL PC1.2.1 0x00B468F8 XB1.2.1 0x82A8B060 PC1.2 0x00BA2478 PC1.1 0x00B6C8A0 PC1.0 0x00B52C18 XB1.0 ?. Name src: inferred
D3DXVECTOR4* g_pkBoltSegmentTable;
// GLOBAL PC1.2.1 0x00B2DC90 XB1.2.1 0x82A50CB8 PC1.2 0x00B28B40 PC1.1 0x00AE7BB8 PC1.0 0x00AD25A8 XB1.0 ?. Name src: FNV PDB
UInt32 BoltShader::iSubSegments = 1;

// Lazily picks the bolt segment count from the quality setting.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F3760 XB1.2.1 0x8270D1B0 PC1.2 0x008029D0 PC1.1 0x00896C10 PC1.0 0x008969B0 XB1.0 ?.
UInt32 BoltShader::GetMaxSegments()
{
    UInt32 uiCount = BoltShader::iMaxSegments;
    if (!uiCount)
    {
        uiCount = (BSShaderManager::eShaderLevel < 2 ? 0 : 0xA0) + 0x4B;
        BoltShader::iMaxSegments = uiCount;
    }
    return uiCount;
}

// Frees the bolt segment table.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F3870 XB1.2.1 0x8270CE60 PC1.2 0x00802AE0 PC1.1 0x00896D00 PC1.0 0x00896AA0 XB1.0 ?.
void BoltShader::ClearSegmentIndexArray()
{
    if (g_pkBoltSegmentTable)
        delete g_pkBoltSegmentTable;
    g_pkBoltSegmentTable = 0;
}

// Builds the bolt segment table on first use.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F3790 XB1.2.1 0x8270D1E0 PC1.2 0x00802A00 PC1.1 0x00896C40 PC1.0 0x008969E0 XB1.0 ?.
D3DXVECTOR4* BoltShader::GetSegmentIndices()
{
    if (!g_pkBoltSegmentTable)
    {
        UInt32 uiSegments = GetBoltMaxSegments() * BoltShader::iSubSegments;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.0/1.1: write through the global, divide twice.
        g_pkBoltSegmentTable = (D3DXVECTOR4*)new float[uiSegments * 4];
        for (UInt32 i = 0; i < uiSegments; ++i)
        {
            float fIndex = (float)i;
            float fStart = fIndex / (float)(SInt32)BoltShader::iSubSegments;
            float fEnd = (fIndex + 1.0f) / (float)(SInt32)BoltShader::iSubSegments;
            g_pkBoltSegmentTable[i].x = fStart;
            g_pkBoltSegmentTable[i].y = fStart;
            g_pkBoltSegmentTable[i].z = fEnd;
            g_pkBoltSegmentTable[i].w = fEnd;
        }
#else
        D3DXVECTOR4* pkTable = (D3DXVECTOR4*)new float[uiSegments * 4];
        g_pkBoltSegmentTable = pkTable;
        for (UInt32 i = 0; i < uiSegments; ++i)
        {
            float fIndex = (float)i;
            float fDivisor = (float)(SInt32)BoltShader::iSubSegments;
            float fStart = fIndex / fDivisor;
            float fEnd = (fIndex + 1.0f) / fDivisor;
            pkTable[i].x = fStart;
            pkTable[i].y = fStart;
            pkTable[i].z = fEnd;
            pkTable[i].w = fEnd;
        }
#endif
    }
    return g_pkBoltSegmentTable;
}


// Builds the shared bolt quad geometry on first use.
// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F4970 XB1.2.1 0x8270E210 PC1.2 0x00803BE0 PC1.1 0x00897DB0 PC1.0 0x00897B50 XB1.0 ?.
NiGeometry* BoltShader::GetBoltGeometry()
{
    if (g_spBoltGeometry == NULL)
    {
        UInt16 usCount = (UInt16)GetBoltMaxSegments();
        if (!usCount)
            return 0;
        UInt32 iCount = usCount * BoltShader::iSubSegments;
        int iTriangles = iCount * 2;
        int iVertices = iCount * 4;
        NiPoint3* pkVertices = new NiPoint3[iVertices];
        UInt16* pusTriangles = new UInt16[iTriangles * 3];
        for (UInt32 i = 0; i < iCount; i++)
        {
            int usBase = i * 4;
            NiPoint3 kV0; kV0.x = -1.0f; kV0.y = -1.0f; kV0.z = 0.0f;
            NiPoint3 kV1; kV1.x = 1.0f; kV1.y = -1.0f; kV1.z = 0.0f;
            NiPoint3 kV2; kV2.x = 1.0f; kV2.y = 1.0f; kV2.z = 0.0f;
            NiPoint3 kV3; kV3.x = -1.0f; kV3.y = 1.0f; kV3.z = 0.0f;
            pkVertices[i * 4 + 0] = kV0;
            pkVertices[i * 4 + 1] = kV1;
            pkVertices[i * 4 + 2] = kV2;
            pkVertices[i * 4 + 3] = kV3;
            pusTriangles[i * 6 + 0] = usBase;
            pusTriangles[i * 6 + 1] = usBase + 1;
            pusTriangles[i * 6 + 2] = usBase + 2;
            pusTriangles[i * 6 + 3] = usBase + 3;
            pusTriangles[i * 6 + 4] = usBase;
            pusTriangles[i * 6 + 5] = usBase + 2;
        }
        NiTriShapeData* pData = new NiTriShapeData(iVertices, pkVertices, 0, 0, 0, 0,
            NiGeometryData::NBT_METHOD_NONE, iTriangles, pusTriangles);
        NiAdditionalGeometryData* pAdditional = new NiAdditionalGeometryData(iVertices, 1);
        pAdditional->SetDataBlockCount(1);
        pAdditional->SetDataBlock(0, (UInt8*)BoltShader::GetSegmentIndices(), iVertices * 4, true);
        pAdditional->SetDataStream(0, 0, 0, 1, iVertices, 4, 4);
        pData->SetAdditionalGeometryData(pAdditional);
        NiTriShape* pShape = new NiTriShape(pData);
        NiBound bound = pShape->GetModelData()->GetBound();
        bound.m_fRadius = 2048.0f;
        pShape->GetModelData()->SetBound(bound);
        g_spBoltGeometry = pShape;
    }
    return g_spBoltGeometry;
}


// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F4D60 XB1.2.1 0x8270E630 PC1.2 0x00803FD0 PC1.1 0x008981E0 PC1.0 0x00897F80 XB1.0 ?.
BoltShaderProperty* BoltShader::Start(NiNode* apNode, bool abStartFromPoint)
{
    if (apNode)
    {
        NiAVObject* pClone = (NiAVObject*)BoltShader::GetBoltGeometry()->Clone();
        apNode->AttachChild(pClone, false);
        BSShaderManager::PrepareObject(pClone, 0x17, 0, 1);
        NiProperty* pProperty = pClone->GetProperty(NiProperty::SHADE);
        BOOL bLightning = !pProperty ? 0 : ((NiShadeProperty*)pProperty)->GetShaderPropertyType() == 0xD;
        NiProperty* pLightning = bLightning ? pProperty : 0;
        if (pLightning)
        {
            BoltShader::GetBoltGeometry();
            g_iBoltLoadedCount++;
            return (BoltShaderProperty*)pLightning;
        }
    }
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007F4C90 XB1.2.1 0x8270E570 PC1.2 0x00803F00 PC1.1 0x00898120 PC1.0 0x00897EC0 XB1.0 ?.
bool BoltShader::SetupGeometry(NiGeometry* apGeometry)
{
    NiObject* pProperty = (NiObject*)apGeometry->GetProperty(NiProperty::SHADE);
    if (!NiObject::IsKindOf(&BoltShaderProperty::ms_RTTI, pProperty))
    {
        BoltShaderProperty* pNew = new BoltShaderProperty;
        apGeometry->AttachProperty(pNew);
        if (!pNew->SetupGeometry(apGeometry))
        {
            apGeometry->DetachProperty(pNew);
            return false;
        }
    }
    return NiD3DShader::SetupGeometry(apGeometry);
}


// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007F3610 XB1.2.1 0x8270D058 PC1.2 0x00802880 PC1.1 0x00896AE0 PC1.0 0x00896880 XB1.0 ?.
UInt32 BoltShader::SetupTransformations(NiGeometry* geometry, const NiSkinInstance* skin, const NiSkinPartition::Partition* partition, NiGeometryData::RendererData* rendererData, const NiPropertyState* state, const NiDynamicEffectState* effects, const NiTransform& world, const NiBound& worldBound)
{
    NiMatrix3 kInverse = world.m_Rotate.Inverse();
    NiPoint3 kOffset = -world.m_Translate;
    const D3DXVECTOR4 kView = *(const D3DXVECTOR4*)&BSShaderLightingProperty::pShaderLightConstants[28];
    float fInvScale = 1.0f / world.m_fScale;
    NiPoint3 kSum = kOffset + NiPoint3(kView.x, kView.y, kView.z);
    kOffset.x = kSum.x * fInvScale;
    kOffset.y = kSum.y * fInvScale;
    kOffset.z = kSum.z * fInvScale;
    NiPoint3 kLocal = kInverse * kOffset;
    NiColorA kEye;
    kEye.r = kLocal.x;
    kEye.g = kLocal.y;
    kEye.b = kLocal.z;
    kEye.a = 1.0f;
    EyePosition = kEye;
    return NiD3DShader::SetupTransformations(geometry, skin, partition, rendererData, state, effects, world, worldBound);
}

// Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F3890 XB1.2.1 0x8270D2F0 PC1.2 0x00802B00 PC1.1 0x00896D20 PC1.0 0x00896AC0 XB1.0 ?.
BoltShader::BoltShader(NiD3DShaderDeclaration* apShaderDecl)
{
    m_bUsesNiRenderState = 1;
    ePass = BSSM_BOLT;
    spBoltPass = 0;
    m_spShaderDecl = apShaderDecl;
    spBoltVertexShader = 0;
    spBoltPixelShader = 0;
    fTimer = 0.0f;
    EyePosition = NiColorA(0.0f, 0.0f, 0.0f, 0.0f);
    CoreColor = NiColorA::WHITE;
    GlowColor = NiColorA::WHITE;
    float fQuarter = (float)GetBoltMaxSegments() * 0.25f;
    float fCeil = (float)ceil(fQuarter);
    UInt32 uiCount = (SInt32)fCeil * 4;
    pSegmentData = new D3DXVECTOR4[uiCount];
    memset(pSegmentData, 0, uiCount * 16);
    memset(fVars, 0, sizeof(fVars));
    memset(fTortuosity, 0, sizeof(fTortuosity));
}

// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x007F4190 XB1.2.1 0x8270DB00 PC1.2 0x00803400 PC1.1 0x00897620 PC1.0 0x008973C0 XB1.0 ?.
void BoltShader::PresetStages()
{
    NiPointer<NiD3DPass> sppass;
    NiPointer<NiD3DTextureStage> spstage;
    sppass = spBoltPass;
    if (sppass->GetStageCount() < 1)
    {
        spstage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spstage, 0, D3DTADDRESS_WRAP, D3DTEXF_LINEAR);
        sppass->AppendStage(spstage);
    }
    sppass->m_spVertexShader = (NiD3DVertexShader*)spBoltVertexShader;
    sppass->m_spPixelShader = (NiD3DPixelShader*)spBoltPixelShader;
    sppass->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE, false);
    sppass->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    sppass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
    sppass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
    sppass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
#ifdef XENON
    sppass->SetRenderState(D3DRS_HIGHPRECISIONBLENDENABLE, 1, false);
#endif
    sppass->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    sppass->SetRenderState(D3DRS_STENCILENABLE, 0, false);
    sppass->SetRenderState(D3DRS_ZENABLE, 1, false);
    sppass->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
    sppass->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
}


// FUNCTION PC1.2.1 0x007F4560 XB1.2.1 0x8270D520 PC1.2 0x008037D0 PC1.1 0x008979D0 PC1.0 0x00897770 XB1.0 ?.
BoltShader::~BoltShader()
{
    g_spBoltGeometry = 0;
    delete pSegmentData;
    pSegmentData = 0;
    spBoltPass = 0;
    spBoltVertexShader = 0;
    spBoltPixelShader = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007F3BA0 XB1.2.1 ? PC1.2 0x00802E10 PC1.1 0x00897000 PC1.0 0x00896DA0 XB1.0 ?.
void FreeBoltGeometry()
{
    g_spBoltGeometry = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F3E00 XB1.2.1 0x8270D8F0 PC1.2 0x00803070 PC1.1 0x008972B0 PC1.0 0x00897050 XB1.0 ?.
BSShaderManager::SDInfo* BoltShader::CreateShader()
{
    BoltShader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 5, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 3, 3, 2, 0);
    pPair->spShaderDecl->SetEntry(2, 5, 4, 3, 0);
    pPair->spShaderDecl->SetEntry(3, 7, 5, 1, 0);
    pPair->spShaderDecl->SetEntry(0, 4, 6, 0x80000000, 0, 0xA, 1, 0);
    NiObject* pDecl = (NiObject*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
    {
        bool bValid = pDecl->IsKindOf(&NiObject::ms_RTTI);
        pDecl = bValid ? pDecl : 0;
    }
    pshader = new BoltShader((NiD3DShaderDeclaration*)pDecl);
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pshader->CreateConstantMaps();
    pPair->spShader = pshader;
    ((BSShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 F0x007E30D0 XB1.2.1 ? PC1.2 F0x007F2100 PC1.1 0x00896FE0 PC1.0 0x00896D80 XB1.0 ?.
void BoltShader::SetCurrentPass(UInt32 aPass, UInt8 aFirstPass)
{
    ePass = aPass;
    bFirstPass = aFirstPass;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007E2D40 XB1.2.1 0x8270CE08 PC1.2 0x007EE570 PC1.1 0x00886F90 PC1.0 0x00888AF0 XB1.0 ?.
bool BoltShader::Initialize()
{
    return BSShader::Initialize();
}
