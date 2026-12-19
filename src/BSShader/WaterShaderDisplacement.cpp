// File src: inferred.
#include "BSShader/BlurShader.h"
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShader.h"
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
#include "BSShader/SkinShader.h"
#include "BSShader/SkyShader.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShapeData.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include <stdlib.h>
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESWater.h"
#include "Types.h"

// FUNCTION PC1.2.1 0x007DE390 XB1.2.1 0x826FA2B0 PC1.2 0x007ED390 PC1.1 0x00885320 PC1.0 0x00886E90 XB1.0 ?.

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007DE080 XB1.2.1 0x826FA278 PC1.2 0x007ED080 PC1.1 0x00885040 PC1.0 0x00886BB0 XB1.0 ?.
void WaterShaderDisplacement::ReloadShaders()
{
    LoadShaders();
    LoadStagesAndPasses();
}

// GLOBAL PC1.2.1 0x00B45FA0 XB1.2.1 0x82A8A764 PC1.2 0x00BA1B20 PC1.1 0x00B6BFDC PC1.0 0x00B528FC XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(WaterShaderDisplacement, NiD3DDefaultShader);

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007DE090 XB1.2.1 0x826F8F18 PC1.2 0x007ED090 PC1.1 0x00885050 PC1.0 0x00886BC0 XB1.0 ?.
void WaterShaderDisplacement::ClearPassStages()
{
    ClearPass(spPassF8);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007DF560 XB1.2.1 0x826F8750 PC1.2 0x007EE560 PC1.1 0x00884450 PC1.0 0x00885FC0 XB1.0 ?.
bool WaterShaderDisplacement::SetupGeometry(NiGeometry* apGeometry)
{
    apGeometry->GetProperty(NiProperty::SHADE);
    return true;
}

// GLOBAL PC1.2.1 0x00B45F40 XB1.2.1 ? PC1.2 0x00BA1AC0 PC1.1 0x00B6BF78 PC1.0 0x00B52898 XB1.0 ?. Name src: OR PDB
float WaterShaderDisplacement::fDamp;

// GLOBAL PC1.2.1 0x00B45F44 XB1.2.1 ? PC1.2 0x00BA1AC4 PC1.1 0x00B6BF7C PC1.0 0x00B5289C XB1.0 ?. Name src: OR PDB
float WaterShaderDisplacement::fBlendAmount;

// GLOBAL PC1.2.1 0x00B45F48 XB1.2.1 ? PC1.2 0x00BA1AC8 PC1.1 0x00B6BF80 PC1.0 0x00B528A0 XB1.0 ?. Name src: OR PDB
SInt32 WaterShaderDisplacement::iNumRipplesPerSecond;

// GLOBAL PC1.2.1 0x00B45F4C XB1.2.1 ? PC1.2 0x00BA1ACC PC1.1 0x00B6BF84 PC1.0 0x00B528A4 XB1.0 ?. Name src: OR PDB
bool WaterShaderDisplacement::bIsMoving;

// GLOBAL PC1.2.1 0x00B45F58 XB1.2.1 ? PC1.2 0x00BA1AD8 PC1.1 0x00B6BF7C PC1.0 0x00B5289C XB1.0 ?. Name src: OR PDB
NiColorA WaterShaderDisplacement::RainVariables;

// GLOBAL PC1.2.1 0x00B45F68 XB1.2.1 ? PC1.2 0x00BA1AE8 PC1.1 0x00B6BFEC PC1.0 0x00B5290C XB1.0 ?. Name src: OR PDB
NiColorA WaterShaderDisplacement::WadingVariables;

// GLOBAL PC1.2.1 0x00B45F78 XB1.2.1 ? PC1.2 0x00BA1AF8 PC1.1 0x00B6BFAC PC1.0 0x00B528CC XB1.0 ?. Name src: OR PDB
NiColorA WaterShaderDisplacement::TransMatrixRowOne;

// GLOBAL PC1.2.1 0x00B45F88 XB1.2.1 ? PC1.2 0x00BA1B08 PC1.1 0x00B6BFBC PC1.0 0x00B528DC XB1.0 ?. Name src: OR PDB
NiColorA WaterShaderDisplacement::TransMatrixRowTwo;

// GLOBAL PC1.2.1 0x00B45FAC XB1.2.1 ? PC1.2 0x00BA1B2C PC1.1 0x00B6BFEC PC1.0 0x00B5290C XB1.0 ?. Name src: OR PDB
NiPoint2 WaterShaderDisplacement::fTextureOffset;

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007DD6B0 XB1.2.1 0x826F8780 PC1.2 0x007EC6B0 PC1.1 0x00884650 PC1.0 0x008861C0 XB1.0 ?.
void WaterShaderDisplacement::CreateConstantMaps()
{
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("Time", 0x10000007, 0, 0, 1, "", 0x10, 4, afTime, false);
        m_spPixelConstantMap->AddEntry("BlendAmount", 0x10000007, 0, 1, 1, "", 0x10, 4, &WaterShaderDisplacement::fBlendAmount, false);
        m_spPixelConstantMap->AddEntry("TextureOffset", 0x10000007, 0, 2, 1, "", 0x10, 4, &WaterShaderDisplacement::fTextureOffset, false);
        m_spPixelConstantMap->AddEntry("fDamp", 0x10000007, 0, 3, 1, "", 0x10, 4, &WaterShaderDisplacement::fDamp, false);
        m_spPixelConstantMap->AddEntry("RainVars", 0x10000007, 0, 4, 1, "", 0x10, 4, &WaterShaderDisplacement::RainVariables, false);
        m_spPixelConstantMap->AddEntry("WadingVars", 0x10000007, 0, 5, 1, "", 0x10, 4, &WaterShaderDisplacement::WadingVariables, false);
    }
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("texRatio0", 0x10000007, 0, 6, 1, "", 0x10, 4, afTexRatio0, false);
        m_spVertexConstantMap->AddEntry("texRatio1", 0x10000007, 0, 7, 1, "", 0x10, 4, afTexRatio1, false);
        m_spVertexConstantMap->AddEntry("TransMatrixRowOne", 0x10000007, 0, 8, 1, "", 0x10, 4, &WaterShaderDisplacement::TransMatrixRowOne, false);
        m_spVertexConstantMap->AddEntry("TransMatrixRowTwo", 0x10000007, 0, 9, 1, "", 0x10, 4, &WaterShaderDisplacement::TransMatrixRowTwo, false);
    }
}

// GLOBAL PC1.2.1 0x00B45F54 XB1.2.1 ? PC1.2 0x00BA1AD4 PC1.1 0x00B6BF88 PC1.0 0x00B528A8 XB1.0 ?. Name src: inferred
WaterShaderDisplacement* g_pkWaterDisplacementShader;

// FUNCTION PC1.2.1 0x007DE240 XB1.2.1 0x826F9018 PC1.2 0x007ED240 PC1.1 0x008851E0 PC1.0 0x00886D50 XB1.0 ?.
WaterShaderDisplacement::WaterShaderDisplacement()
{
    m_bUsesNiRenderState = 1;
    g_pkWaterDisplacementShader = this;
    uiMode = 0;
    NiRenderedTexture::bStaticRenderedTexture = false;
    afTime[1] = 0.0f;
    afTime[2] = 0.1f;
    afTime[3] = 0.1f;
    afUpdateTimer[0] = 1.0f;
    afUpdateTimer[1] = 0.05f;
#ifdef VIBLIVION
    fRainDropTime = 0.0f;
    fRainUpdateTimer = 0.05f;
    fWadingUpdateTimer = 0.05f;
#endif
    fBlendAmount = 0.0f;
    RainVariables.r = 0.1f;
    RainVariables.g = 0.6f;
    RainVariables.b = 0.985f;
    RainVariables.a = 0.01f;
    WadingVariables.r = 0.4f;
    WadingVariables.g = 0.6f;
    WadingVariables.b = 0.985f;
    WadingVariables.a = 0.05f;
    pImpulseQuad = 0;
}

// Releases the displacement textures and clears the pointers that hold them.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007DE0B0 XB1.2.1 0x826F8F30 PC1.2 0x007ED0B0 PC1.1 0x00885060 PC1.0 0x00886BD0 XB1.0 ?.
void WaterShaderDisplacement::FreeUpTextureMemory()
{
    if (spTexture10C)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spTexture10C);
    if (spTexture100)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spTexture100);
    if (spTexture104)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spTexture104);
#ifdef VIBLIVION
    if (spRainPrevHeightMap)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spRainPrevHeightMap);
    if (spInterpHeightMap)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spInterpHeightMap);
    spRainPrevHeightMap = 0;
    spInterpHeightMap = 0;
    WaterShaderDisplacement::spWadingPrevHeightMap = 0;
#endif
    spTexture10C = 0;
    spTexture100 = 0;
    spTexture104 = 0;
    spTextureFC = 0;
    spTexture108 = 0;
    WaterShaderDisplacement::pSource = 0;
    WaterShaderDisplacement::spRenderToNormalMap = 0;
    delete (NiRefObject*)pImpulseQuad;
    pImpulseQuad = 0;
#ifdef VIBLIVION
    fRainDropTime = 0.0f;
    fRainUpdateTimer = 0.025f;
    fWadingUpdateTimer = 0.033f;
#endif
}

// Sets the sampler states 1 and 2 of a texture stage to one value.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007DE3B0 XB1.2.1 0x826FA300 PC1.2 0x007ED3B0 PC1.1 0x00885340 PC1.0 0x00886EB0 XB1.0 ?.
UInt32 WaterShaderDisplacement::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    spPassF8->m_kStages.GetAt(0)->m_pkTexture = 0;
    spPassF8->m_kStages.GetAt(1)->m_pkTexture = 0;
    switch (uiMode)
    {
    case 7:
    {
        NiPointer<NiD3DTextureStage> spStage = spPassF8->GetStage(0);
        SetStageAddressMode(spStage, 3);
        spStage->SetTexture(((BSRenderedTexture*)(NiRefObject*)WaterShaderDisplacement::pSource)->GetTexture());
        break;
    }
    case 2:
    {
        NiPointer<NiD3DTextureStage> spStage = spPassF8->GetStage(0);
        SetStageAddressMode(spStage, 1);
        spStage->SetTexture(spTexture100->GetTexture());
        break;
    }
    case 3:
    {
        NiPointer<NiD3DTextureStage> spStage = spPassF8->GetStage(0);
        SetStageAddressMode(spStage, 1);
        spStage->SetTexture(spTexture104->GetTexture());
        break;
    }
    case 4:
    {
        NiPointer<NiD3DTextureStage> spStage = spPassF8->GetStage(0);
        SetStageAddressMode(spStage, 1);
        spStage->SetTexture(spTexture100->GetTexture());
        break;
    }
    case 5:
    {
        NiPointer<NiD3DTextureStage> spStage = spPassF8->GetStage(0);
        SetStageAddressMode(spStage, 1);
        spStage->SetTexture(spTextureFC->GetTexture());
        break;
    }
    case 6:
    {
        NiPointer<NiD3DTextureStage> spStage = spPassF8->GetStage(0);
        SetStageAddressMode(spStage, bIsMoving ? 3 : 1);
        spStage->SetTexture(spTexture108->GetTexture());
        spStage->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
        spStage = spPassF8->GetStage(1);
        SetStageAddressMode(spStage, bIsMoving ? 3 : 1);
        spStage->SetTexture(spTexture104->GetTexture());
        spStage->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
        break;
    }
    }
    if (bIsMoving)
    {
        NiPointer<NiD3DTextureStage> spStage = spPassF8->GetStage(0);
        SetStageAddressMode(spStage, 3);
    }
    NiD3DVertexShader* pVertex = aspVertexShaders[uiMode];
    spPassF8.m_pObject->m_spVertexShader = pVertex;
    NiD3DPixelShader* pPixel = aspPixelShaders[uiMode];
    spPassF8.m_pObject->m_spPixelShader = pPixel;
    m_kPasses.SetAt(m_uiPassCount, spPassF8);
    ++m_uiPassCount;
    return 0;
}

// Builds the displacement pass.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007DDD90 XB1.2.1 0x826FA018 PC1.2 0x007ECD90 PC1.1 0x00884D50 PC1.0 0x008868C0 XB1.0 ?.
bool WaterShaderDisplacement::LoadStagesAndPasses()
{
    if (!(NiD3DPass*)spPassF8)
    {
        spPassF8 = NiD3DPass::CreateNewPass();
        NiPointer<NiD3DTextureStage> spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spPassF8->SetStage(spPassF8->m_uiCurrentStage, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spPassF8->SetStage(spPassF8->m_uiCurrentStage, spStage);
    }
    spPassF8->SetRenderState(D3DRS_ZENABLE, 0, false);
    spPassF8->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    spPassF8->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    spPassF8->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    spPassF8->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    spPassF8->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE, false);
    spPassF8->m_spVertexShader = (NiD3DVertexShader*)aspVertexShaders[0];
    spPassF8->m_spPixelShader = (NiD3DPixelShader*)aspPixelShaders[0];
    return true;
}

// FUNCTION PC1.2.1 0x007DD4A0 XB1.2.1 0x826F9158 PC1.2 0x007EC4A0 PC1.1 0x00884460 PC1.0 0x00885FD0 XB1.0 ?.
WaterShaderDisplacement::~WaterShaderDisplacement()
{
    for (UInt32 i = 0; i < 8; ++i)
    {
        aspPixelShaders[i] = 0;
        aspVertexShaders[i] = 0;
    }
    spPassF8 = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007DD920 XB1.2.1 0x826F8B00 PC1.2 0x007EC920 PC1.1 0x00884900 PC1.0 0x00886470 XB1.0 ?.
void WaterShaderDisplacement::LoadShaders()
{
    BSShader::tshader akVertex[8];
    BSShader::tshader akPixel[8];
    akVertex[0].pFilename = "water\\2_ab\\v\\displace.v.hlsl";
    akVertex[0].pMacros[0].Name = "RIPPLE_MAKER_WADING";
    akVertex[0].pMacros[0].Definition = "";
    akVertex[0].pMacros[1].Name = 0;
    memset(&akVertex[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akVertex[1].pFilename = "water\\2_ab\\v\\displace.v.hlsl";
    akVertex[1].pMacros[0].Name = "RIPPLE_MAKER_RAIN";
    akVertex[1].pMacros[0].Definition = "";
    akVertex[1].pMacros[1].Name = 0;
    memset(&akVertex[1].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akVertex[2].pFilename = "water\\2_ab\\v\\displace.v.hlsl";
    akVertex[2].pMacros[0].Name = 0;
    memset(&akVertex[2].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akVertex[3].pFilename = "water\\2_ab\\v\\displace.v.hlsl";
    akVertex[3].pMacros[0].Name = 0;
    memset(&akVertex[3].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akVertex[4].pFilename = "water\\2_ab\\v\\displace.v.hlsl";
    akVertex[4].pMacros[0].Name = 0;
    memset(&akVertex[4].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akVertex[5].pFilename = "water\\2_ab\\v\\displace.v.hlsl";
    akVertex[5].pMacros[0].Name = 0;
    memset(&akVertex[5].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akVertex[6].pFilename = "water\\2_ab\\v\\displace.v.hlsl";
    akVertex[6].pMacros[0].Name = 0;
    memset(&akVertex[6].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akVertex[7].pFilename = "water\\2_ab\\v\\displace.v.hlsl";
    akVertex[7].pMacros[0].Name = 0;
    memset(&akVertex[7].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    const char* pcPixelProfile = "ps_1_3";
    const char* pcVertexProfile = "vs_1_1";
    if (BSShaderManager::eShaderLevel >= 2)
    {
        pcPixelProfile = "ps_2_0";
        pcVertexProfile = "vs_2_0";
    }
    akPixel[0].pFilename = "water\\2_ab\\p\\displace.p.hlsl";
    akPixel[0].pMacros[0].Name = "RIPPLE_MAKER_WADING";
    akPixel[0].pMacros[0].Definition = "";
    akPixel[0].pMacros[1].Name = 0;
    memset(&akPixel[0].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[1].pFilename = "water\\2_ab\\p\\displace.p.hlsl";
    akPixel[1].pMacros[0].Name = "RIPPLE_MAKER_RAIN";
    akPixel[1].pMacros[0].Definition = "";
    akPixel[1].pMacros[1].Name = 0;
    memset(&akPixel[1].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[2].pFilename = "water\\2_ab\\p\\displace.p.hlsl";
    akPixel[2].pMacros[0].Name = "HEIGHTMAP_WADING";
    akPixel[2].pMacros[0].Definition = "";
    akPixel[2].pMacros[1].Name = 0;
    memset(&akPixel[2].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[3].pFilename = "water\\2_ab\\p\\displace.p.hlsl";
    akPixel[3].pMacros[0].Name = "HEIGHTMAP_RAIN";
    akPixel[3].pMacros[0].Definition = "";
    akPixel[3].pMacros[1].Name = 0;
    memset(&akPixel[3].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[4].pFilename = "water\\2_ab\\p\\displace.p.hlsl";
    akPixel[4].pMacros[0].Name = "HEIGHTMAP_SMOOTH";
    akPixel[4].pMacros[0].Definition = "";
    akPixel[4].pMacros[1].Name = 0;
    memset(&akPixel[4].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[5].pFilename = "water\\2_ab\\p\\displace.p.hlsl";
    akPixel[5].pMacros[0].Name = "NORMALS";
    akPixel[5].pMacros[0].Definition = "";
    akPixel[5].pMacros[1].Name = 0;
    memset(&akPixel[5].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[6].pFilename = "water\\2_ab\\p\\displace.p.hlsl";
    akPixel[6].pMacros[0].Name = "BLEND_HEIGHTMAPS";
    akPixel[6].pMacros[0].Definition = "";
    akPixel[6].pMacros[1].Name = 0;
    memset(&akPixel[6].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    akPixel[7].pFilename = "water\\2_ab\\p\\displace.p.hlsl";
    akPixel[7].pMacros[0].Name = "TEXCOORD_OFFSET";
    akPixel[7].pMacros[0].Definition = "";
    akPixel[7].pMacros[1].Name = 0;
    memset(&akPixel[7].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    char szPath[0x104];
    char szName[0x104];
    for (SInt32 i = 0; i < 8; ++i)
    {
        if (akVertex[i].pFilename)
        {
            BSShader::MakePath(akVertex[i].pFilename, szPath);
            sprintf(szName, "WATERDISPLACE%03i.vso", i);
            aspVertexShaders[i] = BSShader::CompileVertexShaderHLSL(szPath, akVertex[i].pMacros, pcVertexProfile, szName, 0, 0);
        }
        if (akPixel[i].pFilename)
        {
            BSShader::MakePath(akPixel[i].pFilename, szPath);
            sprintf(szName, "WATERDISPLACE%03i.pso", i);
            aspPixelShaders[i] = BSShader::CompilePixelShaderHLSL(szPath, akPixel[i].pMacros, pcPixelProfile, szName, 0, 1);
        }
    }
}

// Sets the screen-space camera when a frame or off-screen frame is open on an active target group.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline void SetDisplacementViewport(const NiRect<float>* apRect)
{
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    pRenderer->SetScreenSpaceCameraData((const NiRect<float>*)apRect);
}

// GLOBAL PC1.2.1 0x00B45F4D XB1.2.1 ? PC1.2 0x00BA1ACD PC1.1 0x00B6BF85 PC1.0 0x00B528A5 XB1.0 ?. Name src: OR PDB
bool WaterShaderDisplacement::bWadingWater;

// GLOBAL PC1.2.1 0x00B45F98 XB1.2.1 ? PC1.2 0x00BA1B18 PC1.1 0x00B6BFD4 PC1.0 0x00B528F4 XB1.0 ?. Name src: OR PDB
NiPoint2 WaterShaderDisplacement::fLastDisplaceOffset;

// GLOBAL PC1.2.1 0x00B45FB8 XB1.2.1 ? PC1.2 0x00BA1B38 PC1.1 0x00B6BFE4 PC1.0 0x00B52904 XB1.0 ?. Name src: OR PDB
NiPoint2 WaterShaderDisplacement::fDisplaceOffset;
#ifdef VIBLIVION
NiPointer<BSRenderedTexture> WaterShaderDisplacement::spWadingPrevHeightMap;
float WaterShaderDisplacement::fActiveWadingTimer = 0.033f;
bool WaterShaderDisplacement::bForceWadingStep = false;
bool WaterShaderDisplacement::bWadingSteppedThisPass = false;

// Linearly interpolates (or copies when afAlpha == 1.0) two 16-bit UNORM displacement heightmaps on the GPU using the
// vanilla WATERDISPLACE006.pso shader: out = (0.8 / fDamp) * abs(s0) + fBlendAmount * (abs(s1) - (0.8 / fDamp) * abs(s0)).
// Setting fDamp = 0.8f makes (0.8 / fDamp) == 1.0f, yielding exact 16-bit UNORM lerp(apPrev, apCurr, afAlpha).
void WaterShaderDisplacement::BlendHeightMaps(NiGeometry* apGeometry, const NiRect<float>& arRect, UInt32 auiClear,
    BSRenderedTexture* apPrev, BSRenderedTexture* apCurr, float afAlpha, BSRenderedTexture* apOut)
{
    if (!apGeometry || !apPrev || !apCurr || !apOut)
        return;
    if (afAlpha < 0.0f)
        afAlpha = 0.0f;
    else if (afAlpha > 1.0f)
        afAlpha = 1.0f;

    const float fSavedDamp = WaterShaderDisplacement::fDamp;
    const float fSavedBlend = WaterShaderDisplacement::fBlendAmount;
    const UInt32 uiSavedMode = uiMode;
    NiPointer<BSRenderedTexture> spSaved108 = spTexture108;
    NiPointer<BSRenderedTexture> spSaved104 = spTexture104;

    WaterShaderDisplacement::fDamp = 0.8f;
    WaterShaderDisplacement::fBlendAmount = afAlpha;
    spTexture108 = apPrev;
    spTexture104 = apCurr;
    uiMode = 6;

    BSRenderedTexture::StartOffscreen(auiClear, apOut->GetRenderTargetGroup());
    SetDisplacementViewport(&arRect);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    BSRenderedTexture::StopOffscreen();

    spTexture108 = spSaved108;
    spTexture104 = spSaved104;
    uiMode = uiSavedMode;
    WaterShaderDisplacement::fDamp = fSavedDamp;
    WaterShaderDisplacement::fBlendAmount = fSavedBlend;
}
#endif

// Runs the fixed-step displacement simulation: impulses (rain drops or the wading quad) into the
// source height map, ping-pong steps, then the optional blend and normal passes.
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0055E2A0 XB1.2.1 ? PC1.2 F0x007D7640 PC1.1 F0x00711910 PC1.0 F0x006FD120 XB1.0 ?.
// FUNCTION PC1.2.1 0x007DE8A0 XB1.2.1 0x826F94F0 PC1.2 0x007ED8A0 PC1.1 0x008857F0 PC1.0 0x00887360 XB1.0 ?.
void WaterShaderDisplacement::Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect)
{
    NiRenderTargetGroup* pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
    UInt32 uiWidth = (*appSource)->GetWidth();
    float fRatioX = (float)pGroup->GetWidth(0) / (float)uiWidth;
    pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
    UInt32 uiHeight = (*appSource)->GetHeight();
    float fRatioY = (float)pGroup->GetHeight(0) / (float)uiHeight;
    NiRect<float> kRect;
    NiPointer<BSRenderedTexture> spSwap;
    kRect.m_left = 0.0f;
    kRect.m_right = 1.0f;
    kRect.m_top = 1.0f;
    kRect.m_bottom = 0.0f;
    if (g_bBlurP20Flag)
    {
        fRatioX = 1.0f;
        fRatioY = 1.0f;
    }
    UInt32 uiClear = BSShaderManager::bSLIMode ? 7 : 0;
    // Simulation step length.
    if (bIsMoving)
        afUpdateTimer[0] = 0.033f;
    else
        afUpdateTimer[0] = 0.025f;
    if (!spTexture100)
        spTexture100 = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_TESWATER_GREY);
    if (!spTexture104)
        spTexture104 = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_TESWATER_GREY);
    kRect.m_left = 0.0f;
    kRect.m_bottom = 0.0f;
    kRect.m_right = 1.0f;
    kRect.m_top = 1.0f;
    float fHalfTexelX = 0.5f / (float)((*appSource)->GetWidth());
    float fHalfTexelY = 0.5f / (float)((*appSource)->GetHeight());
    if (abFullRect)
    {
        kRect.m_right = 1.0f;
        kRect.m_top = 1.0f;
    }
    else
    {
        kRect.m_right = fRatioX;
        kRect.m_top = fRatioY;
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fDelta = BSShaderManager::pTimerFunction ? BSShaderManager::pTimerFunction(1) : 0.0f;
#else
    float fDelta = BSShaderManager::pTimerFunction ? BSShaderManager::pTimerFunction(1, 1) : 0.0f;
#endif
    afTime[0] = fDelta;
#ifdef VIBLIVION
    // Step rain (40 Hz = 0.025 s) and per-actor wading wakes (30 Hz = 0.033 s) strictly at their discrete PDE step
    // rates so wave speed, damping, wake scroll, and impulse amplitudes never drift with FPS, then blend (H_{n-1}, H_n)
    // on the GPU every display frame via WATERDISPLACE006.pso (fDamp = 0.8) before normal generation.
    if (!spInterpHeightMap)
        spInterpHeightMap = BSShaderManager::pTextureManager->BorrowRenderedTexture(
            BSShaderManager::pRenderer, BSTextureManager::TEX_TESWATER_GREY);

    const auto SetupTexRatioForFilter = [&]() {
        afTexRatio0[0] = fRatioX;
        afTexRatio0[1] = fRatioY;
        afTexRatio0[2] = fHalfTexelX;
        afTexRatio0[3] = fHalfTexelY;
    };

    float fStepDelta = fDelta;
    if (!(fStepDelta >= 0.0f))
        fStepDelta = 0.0f;
    else if (fStepDelta > 0.1f)
        fStepDelta = 0.1f;

    if (bIsMoving)
    {
        bool bInitWadingPrev = false;
        if (!WaterShaderDisplacement::spWadingPrevHeightMap)
        {
            WaterShaderDisplacement::spWadingPrevHeightMap = BSShaderManager::pTextureManager->BorrowRenderedTexture(
                BSShaderManager::pRenderer, BSTextureManager::TEX_TESWATER_GREY);
            bInitWadingPrev = true;
        }
        if (bInitWadingPrev)
        {
            SetupTexRatioForFilter();
            BlendHeightMaps(
                apGeometry, kRect, uiClear, *appSource, *appSource, 1.0f, WaterShaderDisplacement::spWadingPrevHeightMap);
        }

        float fWakeTimer = WaterShaderDisplacement::fActiveWadingTimer;
        UInt32 uiDueSteps = 0;
        while (fWakeTimer >= afUpdateTimer[0] && uiDueSteps < 4)
        {
            fWakeTimer -= afUpdateTimer[0];
            ++uiDueSteps;
        }
        if (fWakeTimer >= afUpdateTimer[0])
            fWakeTimer = 0.0f;
        if (WaterShaderDisplacement::bForceWadingStep && uiDueSteps == 0)
            uiDueSteps = 1;
        WaterShaderDisplacement::fActiveWadingTimer = fWakeTimer;
        WaterShaderDisplacement::bWadingSteppedThisPass = uiDueSteps > 0;
        afUpdateTimer[1] = fWakeTimer;

        if (uiDueSteps > 0)
        {
            // Scroll the previous wake heightmap into the newly updated actor coordinate frame (uiMode = 7), save a
            // clean pre-impulse copy in spWadingPrevHeightMap, stamp the movement impulse quad (uiMode = 0), and run
            // the 30 Hz wave PDE steps (uiMode = 2).
            WaterShaderDisplacement::pSource = *appSource;
            uiMode = 7;
            BSRenderedTexture::StartOffscreen(uiClear, spTexture100->GetRenderTargetGroup());
            SetDisplacementViewport(&kRect);
            ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
            BSRenderedTexture::StopOffscreen();

            if (uiDueSteps == 1)
            {
                SetupTexRatioForFilter();
                BlendHeightMaps(apGeometry, kRect, uiClear, spTexture100, spTexture100, 1.0f,
                    WaterShaderDisplacement::spWadingPrevHeightMap);
            }

            if (WaterShaderDisplacement::bWadingWater)
            {
                BSRenderedTexture::StartOffscreen(0, spTexture100->GetRenderTargetGroup());
                SetDisplacementViewport(&kRect);
                afTexRatio0[1] = 1.0f;
                afTexRatio0[0] = 1.0f;
                uiMode = 0;
                afTexRatio0[2] = 0.0f;
                afTexRatio0[3] = 0.0f;
                NiShader* pShader = 0;
                BSShaderManager::SDInfo* pEntry = BSShaderManager::GetSDInfo(0x14);
                if (pEntry)
                    pShader = (NiShader*)(NiD3DShader*)pEntry->spShader;
                if (!pImpulseQuad)
                {
                    NiPoint3* pkVertex = new NiPoint3[4];
                    pkVertex[0] = NiPoint3(0.0f, 0.01f, 0.0f);
                    pkVertex[1] = NiPoint3(1.0f, 0.01f, 0.0f);
                    pkVertex[2] = NiPoint3(1.0f, -0.01f, 0.0f);
                    pkVertex[3] = NiPoint3(0.0f, -0.01f, 0.0f);
                    UInt16 ausTris[6] = {0, 1, 2, 0, 2, 3};
                    UInt16* pusTris = new UInt16[6];
                    memcpy(pusTris, ausTris, sizeof(ausTris));
                    NiPoint2 kZero(0.0f, 0.0f);
                    NiPoint2 akUV[4] = {kZero, kZero, kZero, kZero};
                    NiPoint2* pkUV = new NiPoint2[4];
                    memcpy(pkUV, akUV, sizeof(akUV));
                    NiTriShapeData* pData
                        = new NiTriShapeData(4, pkVertex, 0, 0, pkUV, 1, NiGeometryData::NBT_METHOD_NONE, 2, pusTris);
                    pImpulseQuad = new NiTriShape(pData);
                    NiStencilProperty* pStencil = new NiStencilProperty;
                    pStencil->SetDrawMode(NiStencilProperty::DRAW_BOTH);
                    pImpulseQuad->AttachProperty(pStencil);
                    pImpulseQuad->UpdateProperties();
                    pImpulseQuad->Update(0.0f, true);
                }
                pImpulseQuad->SetShader(pShader);
                double fA = WaterShaderDisplacement::fLastDisplaceOffset.x - WaterShaderDisplacement::fTextureOffset.x;
                WaterShaderDisplacement::TransMatrixRowOne.r = (float)(WaterShaderDisplacement::fDisplaceOffset.x - fA);
                double dB = WaterShaderDisplacement::fTextureOffset.y + WaterShaderDisplacement::fLastDisplaceOffset.y;
                WaterShaderDisplacement::TransMatrixRowTwo.r = (float)(WaterShaderDisplacement::fDisplaceOffset.y - dB);
                WaterShaderDisplacement::TransMatrixRowOne.b = (float)fA;
                NiPoint2 kDir;
                kDir.x = -WaterShaderDisplacement::TransMatrixRowTwo.r;
                kDir.y = WaterShaderDisplacement::TransMatrixRowOne.r;
                kDir.Unitize();
                kDir.x = kDir.x * 1.5f;
                kDir.y = kDir.y * 1.5f;
                WaterShaderDisplacement::TransMatrixRowOne.g = kDir.x;
                WaterShaderDisplacement::TransMatrixRowTwo.g = kDir.y;
                WaterShaderDisplacement::TransMatrixRowTwo.b = (float)dB;
                if (pImpulseQuad)
                    pImpulseQuad->RenderImmediate(NiRenderer::GetRenderer());
                else
                    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
                BSRenderedTexture::StopOffscreen();
            }

            SetupTexRatioForFilter();
            uiMode = 2;
            for (UInt32 uiStep = 0; uiStep < uiDueSteps; ++uiStep)
            {
                if (uiStep > 0)
                {
                    spSwap = spTexture100;
                    spTexture100 = *appSource;
                    *appSource = spSwap;
                }
                if (uiDueSteps > 1 && uiStep == uiDueSteps - 1)
                {
                    BlendHeightMaps(apGeometry, kRect, uiClear, spTexture100, spTexture100, 1.0f,
                        WaterShaderDisplacement::spWadingPrevHeightMap);
                    uiMode = 2;
                }
                BSRenderedTexture::StartOffscreen(0, (*appSource)->GetRenderTargetGroup());
                SetDisplacementViewport(&kRect);
                ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
                BSRenderedTexture::StopOffscreen();
            }
        }

        SetupTexRatioForFilter();
        const float fWakeAlpha = fWakeTimer / afUpdateTimer[0];
        BlendHeightMaps(apGeometry, kRect, uiClear, WaterShaderDisplacement::spWadingPrevHeightMap, *appSource,
            fWakeAlpha, spInterpHeightMap);
        spTextureFC = spInterpHeightMap;
    }
    else
    {
        bool bInitRainPrev = false;
        if (!spRainPrevHeightMap)
        {
            spRainPrevHeightMap = BSShaderManager::pTextureManager->BorrowRenderedTexture(
                BSShaderManager::pRenderer, BSTextureManager::TEX_TESWATER_GREY);
            bInitRainPrev = true;
        }
        if (bInitRainPrev)
        {
            SetupTexRatioForFilter();
            BlendHeightMaps(apGeometry, kRect, uiClear, *appSource, *appSource, 1.0f, spRainPrevHeightMap);
        }

        fRainUpdateTimer += fStepDelta;
        fRainDropTime += fStepDelta;
        if (fRainDropTime > 0.1f)
            fRainDropTime = 0.1f;

        UInt32 uiDueSteps = 0;
        while (fRainUpdateTimer >= afUpdateTimer[0] && uiDueSteps < 4)
        {
            fRainUpdateTimer -= afUpdateTimer[0];
            ++uiDueSteps;
        }
        if (fRainUpdateTimer >= afUpdateTimer[0])
            fRainUpdateTimer = 0.0f;
        afUpdateTimer[1] = fRainUpdateTimer;

        if (uiDueSteps > 0)
        {
            if (uiDueSteps == 1)
            {
                SetupTexRatioForFilter();
                BlendHeightMaps(apGeometry, kRect, uiClear, *appSource, *appSource, 1.0f, spRainPrevHeightMap);
            }

            SInt32 iDrops = 0;
            if (WaterShaderDisplacement::iNumRipplesPerSecond > 0)
            {
                iDrops = (SInt32)((float)WaterShaderDisplacement::iNumRipplesPerSecond * fRainDropTime);
                if (iDrops > 0)
                {
                    fRainDropTime -= (float)iDrops / (float)WaterShaderDisplacement::iNumRipplesPerSecond;
                    if (fRainDropTime < 0.0f)
                        fRainDropTime = 0.0f;
                }
            }
            if (iDrops > 0)
            {
                BSRenderedTexture::StartOffscreen(0, (*appSource)->GetRenderTargetGroup());
                uiMode = 1;
                afTexRatio0[1] = WaterShaderDisplacement::RainVariables.a;
                afTexRatio0[0] = WaterShaderDisplacement::RainVariables.a;
                for (; iDrops > 0; --iDrops)
                {
                    float fRand = rand() / 32767.0f;
                    afTexRatio0[2] = fRand + fRand - 1.0f;
                    fRand = rand() / 32767.0f;
                    afTexRatio0[3] = fRand + fRand - 1.0f;
                    SetDisplacementViewport(&kRect);
                    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
                }
                BSRenderedTexture::StopOffscreen();
            }

            SetupTexRatioForFilter();
            uiMode = 3;
            for (UInt32 uiStep = 0; uiStep < uiDueSteps; ++uiStep)
            {
                if (uiDueSteps > 1 && uiStep == uiDueSteps - 1)
                {
                    BlendHeightMaps(apGeometry, kRect, uiClear, *appSource, *appSource, 1.0f, spRainPrevHeightMap);
                    uiMode = 3;
                }
                spSwap = spTexture104;
                spTexture104 = *appSource;
                *appSource = spSwap;
                BSRenderedTexture::StartOffscreen(0, (*appSource)->GetRenderTargetGroup());
                SetDisplacementViewport(&kRect);
                ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
                BSRenderedTexture::StopOffscreen();
            }
        }

        SetupTexRatioForFilter();
        const float fRainAlpha = fRainUpdateTimer / afUpdateTimer[0];
        BlendHeightMaps(apGeometry, kRect, uiClear, spRainPrevHeightMap, *appSource, fRainAlpha, spInterpHeightMap);
        spTextureFC = spInterpHeightMap;

        const float fBlend = WaterShaderDisplacement::fBlendAmount;
        if (fBlend > 0.0f && fBlend < 1.0f && *appTarget)
        {
            if (!spTexture10C)
                spTexture10C = BSShaderManager::pTextureManager->BorrowRenderedTexture(
                    BSShaderManager::pRenderer, BSTextureManager::TEX_TESWATER_GREY);
            NiPointer<BSRenderedTexture> spSaved104 = spTexture104;
            spTexture108 = *appTarget;
            spTexture104 = spInterpHeightMap;
            uiMode = 6;
            BSRenderedTexture::StartOffscreen(uiClear, spTexture10C->GetRenderTargetGroup());
            SetDisplacementViewport(&kRect);
            ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
            BSRenderedTexture::StopOffscreen();
            spTexture104 = spSaved104;
            spTextureFC = spTexture10C;
        }
        else if (spTexture10C && fBlend == 1.0f)
        {
            BSShaderManager::pTextureManager->ReturnRenderedTexture(spTexture10C);
            spTexture10C = 0;
        }
    }
#else
    afTime[3] += fDelta;
    afUpdateTimer[1] += fDelta;
    if (bIsMoving)
    {
        WaterShaderDisplacement::pSource = *appSource;
        uiMode = 7;
        BSRenderedTexture::StartOffscreen(uiClear, spTexture100->GetRenderTargetGroup());
        SetDisplacementViewport(&kRect);
        ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
        BSRenderedTexture::StopOffscreen();
    }
    if (bIsMoving)
    {
        BSRenderedTexture::StartOffscreen(0, spTexture100->GetRenderTargetGroup());
        SetDisplacementViewport(&kRect);
    }
    else
        BSRenderedTexture::StartOffscreen(0, (*appSource)->GetRenderTargetGroup());
    if (bIsMoving)
    {
        if (WaterShaderDisplacement::bWadingWater)
        {
            // Wading: a thin quad drawn with the impulse shader along the movement direction.
            afTexRatio0[1] = 1.0f;
            afTexRatio0[0] = 1.0f;
            uiMode = 0;
            afTexRatio0[2] = 0.0f;
            afTexRatio0[3] = 0.0f;
            NiShader* pShader = 0;
            BSShaderManager::SDInfo* pEntry = BSShaderManager::GetSDInfo(0x14);
            if (pEntry)
                pShader = (NiShader*)(NiD3DShader*)pEntry->spShader;
            if (!pImpulseQuad)
            {
                NiPoint3* pkVertex = new NiPoint3[4];
                pkVertex[0] = NiPoint3(0.0f, 0.01f, 0.0f);
                pkVertex[1] = NiPoint3(1.0f, 0.01f, 0.0f);
                pkVertex[2] = NiPoint3(1.0f, -0.01f, 0.0f);
                pkVertex[3] = NiPoint3(0.0f, -0.01f, 0.0f);
                UInt16 ausTris[6] = { 0, 1, 2, 0, 2, 3 };
                UInt16* pusTris = new UInt16[6];
                memcpy(pusTris, ausTris, sizeof(ausTris));
                NiPoint2 kZero(0.0f, 0.0f);
                NiPoint2 akUV[4] = { kZero, kZero, kZero, kZero };
                NiPoint2* pkUV = new NiPoint2[4];
                memcpy(pkUV, akUV, sizeof(akUV));
                NiTriShapeData* pData = new NiTriShapeData(4, pkVertex, 0, 0, pkUV, 1, NiGeometryData::NBT_METHOD_NONE, 2, pusTris);
                pImpulseQuad = new NiTriShape(pData);
                NiStencilProperty* pStencil = new NiStencilProperty;
                pStencil->SetDrawMode(NiStencilProperty::DRAW_BOTH);
                pImpulseQuad->AttachProperty(pStencil);
                pImpulseQuad->UpdateProperties();
                pImpulseQuad->Update(0.0f, true);
            }
            pImpulseQuad->SetShader(pShader);
            double fA = WaterShaderDisplacement::fLastDisplaceOffset.x - WaterShaderDisplacement::fTextureOffset.x;
            WaterShaderDisplacement::TransMatrixRowOne.r = WaterShaderDisplacement::fDisplaceOffset.x - fA;
            double dB = WaterShaderDisplacement::fTextureOffset.y + WaterShaderDisplacement::fLastDisplaceOffset.y;
            WaterShaderDisplacement::TransMatrixRowTwo.r = WaterShaderDisplacement::fDisplaceOffset.y - dB;
            WaterShaderDisplacement::TransMatrixRowOne.b = fA;
            NiPoint2 kDir;
            kDir.x = -WaterShaderDisplacement::TransMatrixRowTwo.r;
            kDir.y = WaterShaderDisplacement::TransMatrixRowOne.r;
            kDir.Unitize();
            kDir.x = kDir.x * 1.5f;
            kDir.y = kDir.y * 1.5f;
            WaterShaderDisplacement::TransMatrixRowOne.g = kDir.x;
            WaterShaderDisplacement::TransMatrixRowTwo.g = kDir.y;
            WaterShaderDisplacement::TransMatrixRowTwo.b = (float)dB;
            if (pImpulseQuad)
                pImpulseQuad->RenderImmediate(NiRenderer::GetRenderer());
            else
                ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
        }
    }
    else
    {
        // Rain: one random impulse per drop due since the last frame.
        uiMode = 1;
        afTexRatio0[1] = WaterShaderDisplacement::RainVariables.a;
        afTexRatio0[0] = WaterShaderDisplacement::RainVariables.a;
        SInt32 iDrops = (SInt32)((float)WaterShaderDisplacement::iNumRipplesPerSecond * afTime[3]);
        afTime[3] = 0.0f;
#ifdef XENON // the rain pass first copies the source through image space shader 0xC
        BSShaderManager::RenderImageSpaceEffect((BSImageSpaceShader*)(NiD3DShader*)BSShaderManager::GetSDInfo(0xC)->spShader,
            BSShaderManager::pRenderer, *appSource, *appSource);
        apGeometry->SetShader(this);
#endif
        for (; iDrops > 0; --iDrops)
        {
            float fRand = rand() / 32767.0f;
            afTexRatio0[2] = fRand + fRand - 1.0f;
            fRand = rand() / 32767.0f;
            afTexRatio0[3] = fRand + fRand - 1.0f;
            SetDisplacementViewport(&kRect);
            ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
        }
    }
    BSRenderedTexture::StopOffscreen();
    afTexRatio0[0] = fRatioX;
    afTexRatio0[1] = fRatioY;
    afTexRatio0[2] = fHalfTexelX + 0.0f;
    afTexRatio0[3] = 0.0f + fHalfTexelY;
    if (bIsMoving)
        uiMode = 2;
    else
        uiMode = 3;
    // Fixed simulation steps, ping-ponging the source slot with a work texture.
    bool bFirst = true;
    while (afUpdateTimer[1] > afUpdateTimer[0])
    {
        if (!bFirst && bIsMoving)
        {
            spSwap = spTexture100;
            spTexture100 = *appSource;
            *appSource = spSwap;
        }
        else if (!bFirst || !bIsMoving)
        {
            spSwap = spTexture104;
            spTexture104 = *appSource;
            *appSource = spSwap;
        }
        else
            bFirst = false;
        afUpdateTimer[1] -= afUpdateTimer[0];
        BSRenderedTexture::StartOffscreen(0, (*appSource)->GetRenderTargetGroup());
        ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
        BSRenderedTexture::StopOffscreen();
    }
    spTextureFC = *appSource;
    float fBlend = WaterShaderDisplacement::fBlendAmount;
    if (!bIsMoving && fBlend > 0.0f && fBlend < 1.0f)
    {
        if (!spTexture10C)
            spTexture10C = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_TESWATER_GREY);
        spTexture108 = *appTarget;
        uiMode = 6;
        BSRenderedTexture::StartOffscreen(uiClear, spTexture10C->GetRenderTargetGroup());
        ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
        BSRenderedTexture::StopOffscreen();
        spTextureFC = spTexture10C;
    }
    else if (spTexture10C && fBlend == 1.0f)
    {
        BSShaderManager::pTextureManager->ReturnRenderedTexture(spTexture10C);
        spTexture10C = 0;
    }
#endif
    if (WaterShaderDisplacement::spRenderToNormalMap)
    {
        uiMode = 5;
        BSRenderedTexture::StartOffscreen(uiClear, ((BSRenderedTexture*)(NiRefObject*)WaterShaderDisplacement::spRenderToNormalMap)->GetRenderTargetGroup());
        ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
        BSRenderedTexture::StopOffscreen();
    }
    kRect.m_left = 0.0f;
    kRect.m_right = 1.0f;
    kRect.m_top = 1.0f;
    kRect.m_bottom = 0.0f;
    WaterShaderDisplacement::pSource = *appSource;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool WaterShaderDisplacement::IsActive() const
{
    return 1;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007DE710 XB1.2.1 0x826FA5F0 PC1.2 0x007ED710 PC1.1 0x00885670 PC1.0 0x008871E0 XB1.0 ?.
BSShaderManager::SDInfo* WaterShaderDisplacement::CreateShader()
{
    WaterShaderDisplacement* pShader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 2, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 7, 5, 1, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pShader = new WaterShaderDisplacement;
    pShader->Initialize();
    pShader->LoadShaders();
    pShader->LoadStagesAndPasses();
    pShader->CreateConstantMaps();
    pShader->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    pPair->spShader = pShader;
    return pPair;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007DF570 XB1.2.1 ? PC1.2 F0x00808DE0 PC1.1 F0x00886FC0 PC1.0 F0x00888B00 XB1.0 ?.
UInt32 WaterShaderDisplacement::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    return NiD3DShader::PreProcessPipeline(pkGeometry, pkSkin, pkRendererData, pkState, pkEffects, kWorld, kWorldBound);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x007E2D40 XB1.2.1 ? PC1.2 F0x007EE570 PC1.1 F0x00886F90 PC1.0 F0x00888AF0 XB1.0 ?.
bool WaterShaderDisplacement::Initialize()
{
    return BSShader::Initialize();
}

// INIT PC1.2.1 0x00A115B0 XB1.2.1 ? PC1.2 0x00A04B80 PC1.1 0x009EE4E0 PC1.0 0x009DCEF0 XB1.0 ?.
// DEST PC1.2.1 0x00A27700 XB1.2.1 ? PC1.2 0x00A26DA0 PC1.1 0x009FB190 PC1.0 0x009E9B50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B45FA8 XB1.2.1 ? PC1.2 0x00BA1B28 PC1.1 0x00B6BFD0 PC1.0 0x00B528F0 XB1.0 ?. Name src: OR PDB
NiPointer<BSRenderedTexture> WaterShaderDisplacement::pSource;

// INIT PC1.2.1 0x00A115C0 XB1.2.1 ? PC1.2 0x00A04B90 PC1.1 0x009EE4F0 PC1.0 0x009DCF00 XB1.0 ?.
// DEST PC1.2.1 0x00A27730 XB1.2.1 ? PC1.2 0x00A26DD0 PC1.1 0x009FB1C0 PC1.0 0x009E9B80 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B45FB4 XB1.2.1 ? PC1.2 0x00BA1B34 PC1.1 0x00B6BFCC PC1.0 0x00B528EC XB1.0 ?. Name src: OR PDB
NiPointer<BSRenderedTexture> WaterShaderDisplacement::spRenderToNormalMap;
