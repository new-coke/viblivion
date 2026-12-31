// File src: inferred.
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/GethitShader.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRenderStateGroup.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "BSShader/BSShader.h"
struct DECAL_DATA;

// FUNCTION PC1.2.1 0x007EC870 XB1.2.1 0x82707678 PC1.2 0x007FBA70 PC1.1 0x00892830 PC1.0 0x00892580 XB1.0 ?.

// FUNCTION PC1.2.1 0x007EC7D0 XB1.2.1 0x82707608 PC1.2 0x007FB9D0 PC1.1 0x00892790 PC1.0 0x008924E0 XB1.0 ?.
GethitShader::GethitShader()
{
    uiMode = 0;
    m_bUsesNiRenderState = 1;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007EC890 XB1.2.1 0x827088A8 PC1.2 0x007FBA90 PC1.1 0x00892850 PC1.0 0x008925A0 XB1.0 ?.
UInt32 GethitShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    NiD3DPassPtr spPass = 0;
    switch (uiMode)
    {
    case 0:
        spPass = spPass0;
        break;
    case 1:
        spPass = spPass1;
        break;
    case 2:
        spPass = BSShader::spPass[0];
        break;
    }
    m_kPasses.SetAt(m_uiPassCount, spPass);
    ++m_uiPassCount;
    return 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007EC7A0 XB1.2.1 0x827075B0 PC1.2 0x007FB9A0 PC1.1 0x00892760 PC1.0 0x008924B0 XB1.0 ?.
void GethitShader::ClearPassStages()
{
    ClearPass(spPass1);
    ClearPass(spPass0);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007EC950 XB1.2.1 0x827078B8 PC1.2 0x007FBB50 PC1.1 0x00892900 PC1.0 0x00892650 XB1.0 ?.
BSShaderManager::SDInfo* GethitShader::CreateShader()
{
    GethitShader* pShader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 2, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 7, 5, 1, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pShader = new GethitShader;
    pShader->Initialize();
    pShader->LoadShaders();
    pShader->LoadStagesAndPasses();
    pPair->spShader = pShader;
    ((BSShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// GLOBAL PC1.2.1 0x00B2D90C XB1.2.1 ? PC1.2 0x00B287BC PC1.1 0x00AE7BA0 PC1.0 0x00AD2590 XB1.0 ?. Name src: inferred
float g_afGethitDoubleVis[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
// GLOBAL PC1.2.1 0x00B46114 XB1.2.1 ? PC1.2 0x00BA1C94 PC1.1 0x00B6C698 PC1.0 0x00B52A14 XB1.0 ?. Name src: inferred
float g_afGethitBlurParams[4];
// GLOBAL PC1.2.1 0x00B2D8EC XB1.2.1 ? PC1.2 0x00B2879C PC1.1 0x00AE7B80 PC1.0 0x00AD2570 XB1.0 ?. Name src: inferred
static float g_afGethitTexRatio0[4] = { 1.0f, 1.0f, 0.0f, 0.0f };
// GLOBAL PC1.2.1 0x00B2D8FC XB1.2.1 ? PC1.2 0x00B287AC PC1.1 0x00AE7B90 PC1.0 0x00AD2580 XB1.0 ?. Name src: inferred
static float g_afGethitTexRatio1[4] = { 1.0f, 1.0f, 0.0f, 0.0f };

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007EB250 XB1.2.1 0x827076C8 PC1.2 0x007FA450 PC1.1 0x008912C0 PC1.0 0x00891030 XB1.0 ?.
bool GethitShader::SetupGeometry(NiGeometry* apGeometry)
{
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)(NiD3DRenderer*)BSShaderManager::pRenderer);
        m_spPixelConstantMap->AddEntry("fDoubleVis", 0x10000007, 0, 2, 1, "", 0x10, 4, g_afGethitDoubleVis, false);
        m_spPixelConstantMap->AddEntry("fBlurParams", 0x10000007, 0, 1, 1, "", 0x10, 4, g_afGethitBlurParams, false);
    }
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)(NiD3DRenderer*)BSShaderManager::pRenderer);
        m_spVertexConstantMap->AddEntry("texRatio0", 0x10000007, 0, 6, 1, "", 0x10, 4, g_afGethitTexRatio0, false);
        m_spVertexConstantMap->AddEntry("texRatio1", 0x10000007, 0, 7, 1, "", 0x10, 4, g_afGethitTexRatio1, false);
    }
    return NiD3DShader::SetupGeometry(apGeometry);
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007EBC80 XB1.2.1 0x827073A0 PC1.2 0x007FAE80 PC1.1 0x00891C40 PC1.0 0x00891990 XB1.0 ?.
void GethitShader::LoadShaders()
{
    BSShader::tshader akVertex[3];
    akVertex[0].pFilename = "imagespace\\1x\\v\\base.v.hlsl";
    akVertex[0].pMacros[0].Name = 0;
    memset(&akVertex[0].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akVertex[1].pFilename = "imagespace\\1x\\v\\base.v.hlsl";
    akVertex[1].pMacros[0].Name = 0;
    memset(&akVertex[1].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akVertex[2].pFilename = "imagespace\\1x\\v\\base.v.hlsl";
    akVertex[2].pMacros[0].Name = "TEX2";
    akVertex[2].pMacros[0].Definition = "";
    akVertex[2].pMacros[1].Name = 0;
    memset(&akVertex[2].pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    BSShader::tshader akPixel[3];
    akPixel[0].pFilename = "imagespace\\1x\\p\\copy.p.hlsl";
    akPixel[0].pMacros[0].Name = 0;
    memset(&akPixel[0].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akPixel[1].pFilename = "imagespace\\2x\\p\\blur_20.p.hlsl";
    akPixel[1].pMacros[0].Name = 0;
    memset(&akPixel[1].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    akPixel[2].pFilename = "imagespace\\2x\\p\\doublevis_P20.p.hlsl";
    akPixel[2].pMacros[0].Name = 0;
    memset(&akPixel[2].pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    char szPath[0x104];
    char szName[0x104];
    for (SInt32 i = 0; i < 3; ++i)
    {
        if (akVertex[i].pFilename)
        {
            BSShader::MakePath(akVertex[i].pFilename, szPath);
            sprintf(szName, "ISHIT2%03i.vso", i);
            apkVertexShaders[i] = BSShader::CompileVertexShaderHLSL(szPath, akVertex[i].pMacros, "vs_1_1", szName, 0, 0);
        }
        if (akPixel[i].pFilename)
        {
            BSShader::MakePath(akPixel[i].pFilename, szPath);
            sprintf(szName, "ISHIT2%03i.pso", i);
            apkPixelShaders[i] = BSShader::CompilePixelShaderHLSL(szPath, akPixel[i].pMacros, "ps_2_0", szName, 0, 0);
        }
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007EC5E0 XB1.2.1 0x82708810 PC1.2 0x007FB7E0 PC1.1 0x008925B0 PC1.0 0x00892300 XB1.0 ?.
void GethitShader::ReloadShaders()
{
    LoadShaders();
    spPass[0]->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[2];
    spPass[0]->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[2];
    spPass1->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[1];
    spPass1->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[1];
    spPass0->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[0];
    spPass0->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[0];
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007EBEE0 XB1.2.1 0x82708260 PC1.2 0x007FB0E0 PC1.1 0x00891EA0 PC1.0 0x00891BF0 XB1.0 ?.
bool GethitShader::LoadStagesAndPasses()
{
    spPass[0] = NiD3DPass::CreateNewPass();
    NiPointer<NiD3DTextureStage> spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    spPass[0]->SetStage(spPass[0]->m_uiCurrentStage, spStage);
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
    spPass[0]->SetStage(spPass[0]->m_uiCurrentStage, spStage);
    spPass[0]->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[2];
    spPass[0]->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[2];
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
    }
    spPass1 = NiD3DPass::CreateNewPass();
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
    spPass1->AppendStage(spStage);
    spPass1->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[1];
    spPass1->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[1];
    {
        NiD3DPass* pPass = spPass1;
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass1;
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass1;
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass1;
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass1;
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
    }
    spPass0 = NiD3DPass::CreateNewPass();
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_BILERP);
    spPass0->SetStage(spPass0->m_uiCurrentStage, spStage);
    spPass0->m_spVertexShader = (NiD3DVertexShader*)apkVertexShaders[0];
    spPass0->m_spPixelShader = (NiD3DPixelShader*)apkPixelShaders[0];
    {
        NiD3DPass* pPass = spPass0;
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass0;
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass0;
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass0;
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = spPass0;
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
    }
    return true;
}

// GLOBAL PC1.2.1 0x00B46124 XB1.2.1 ? PC1.2 0x00BA1CA4 PC1.1 0x00B6C6A8 PC1.0 0x00B52A24 XB1.0 ?. Name src: inferred
float g_fGethitIntensity;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007EB0E0 XB1.2.1 0x82707158 PC1.2 0x007FA2F0 PC1.1 0x00891160 PC1.0 0x00890ED0 XB1.0 ?.
bool GethitShader::IsActive() const
{
    return g_fGethitIntensity > 0.0f || g_afGethitBlurParams[3] > 0.0f;
}

// GLOBAL PC1.2.1 0x00B2D8EC XB1.2.1 ? PC1.2 0x00B2879C PC1.1 0x00AE7B80 PC1.0 0x00AD2570 XB1.0 ?. Name src: inferred
extern float g_afGethitTexRatio0[4];
// GLOBAL PC1.2.1 0x00B2D8FC XB1.2.1 ? PC1.2 0x00B287AC PC1.1 0x00AE7B90 PC1.0 0x00AD2580 XB1.0 ?. Name src: inferred
extern float g_afGethitTexRatio1[4];

// Name src: inferred.
// FUNCTION PC1.2.1 0x007EB3D0 XB1.2.1 0x82707A20 PC1.2 0x007FA5D0 PC1.1 0x008914B0 PC1.0 0x00891200 XB1.0 ?.
void GethitShader::Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect) throw()
{
    BSRenderedTexture* pTempA = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_GETHIT_BUFFER);
    BSRenderedTexture* pTempB = BSShaderManager::pTextureManager->BorrowRenderedTexture(BSShaderManager::pRenderer, BSTextureManager::TEX_GETHIT_BUFFER);
    NiRect<float> kRect;
    kRect.m_left = 0.0f;
    kRect.m_right = 1.0f;
    kRect.m_top = 1.0f;
    kRect.m_bottom = 0.0f;
    UInt32 uiClear = BSShaderManager::bSLIMode ? 7 : 0;
    float fRatioX;
    float fRatioY;
    if (g_bBlurP20Flag)
    {
        fRatioX = 1.0f;
        fRatioY = 1.0f;
    }
    else
    {
        NiRenderTargetGroup* pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
        UInt32 uiTextureWidth = (*appSource)->GetWidth();
        fRatioX = (float)pGroup->GetWidth(0) / (float)uiTextureWidth;
        pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
        UInt32 uiTextureHeight = (*appSource)->GetHeight();
        fRatioY = (float)pGroup->GetHeight(0) / (float)uiTextureHeight;
    }
    UInt32 uiWidth = (*appSource)->GetWidth();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fHalfX = 0.5f / (float)uiWidth;
#else
    float fHalfX = 0.5 / (float)uiWidth;
#endif
    UInt32 uiHeight = (*appSource)->GetHeight();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fHalfY = 0.5f / (float)uiHeight;
#else
    float fHalfY = 0.5 / (float)uiHeight;
#endif
    g_afGethitTexRatio0[0] = fRatioX;
    g_afGethitTexRatio0[1] = fRatioY;
    g_afGethitTexRatio0[2] = fHalfX + 0.0f;
    g_afGethitTexRatio0[3] = 0.0f + fHalfY;
    uiMode = 0;
    spPass0->m_kStages.GetAt(0)->m_pkTexture = (*appSource)->GetTexture();
    BSRenderedTexture::StartOffscreen(1, pTempA->GetRenderTargetGroup());
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    pRenderer->SetScreenSpaceCameraData(0);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    BSRenderedTexture::StopOffscreen();
    g_afGethitTexRatio0[0] = 1.0f;
    g_afGethitTexRatio0[1] = 1.0f;
    g_afGethitTexRatio0[2] = 0.0f;
    g_afGethitTexRatio0[3] = 0.0f;
    uiMode = 1;
    g_afGethitBlurParams[0] = 0.0f;
    g_afGethitBlurParams[1] = 0.02f;
    BSRenderedTexture::StartOffscreen(uiClear, pTempB->GetRenderTargetGroup());
    NiRenderedTexture* pTexture1 = pTempA ? pTempA->m_spRenderedTexture : NiPointer<NiRenderedTexture>(0);
    spPass1->m_kStages.GetAt(0)->m_pkTexture = pTexture1;
    pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    pRenderer->SetScreenSpaceCameraData(0);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    BSRenderedTexture::StopOffscreen();
    g_afGethitBlurParams[0] = 0.02f;
    g_afGethitBlurParams[1] = 0.0f;
    NiRenderedTexture* pTexture2 = pTempB ? pTempB->m_spRenderedTexture : NiPointer<NiRenderedTexture>(0);
    spPass1->m_kStages.GetAt(0)->m_pkTexture = pTexture2;
    BSRenderedTexture::StartOffscreen(uiClear, pTempA->GetRenderTargetGroup());
    pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    pRenderer->SetScreenSpaceCameraData(0);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    BSRenderedTexture::StopOffscreen();
    g_afGethitTexRatio0[0] = fRatioX;
    g_afGethitTexRatio0[1] = fRatioY;
    g_afGethitTexRatio0[2] = fHalfX + 0.0f;
    g_afGethitTexRatio0[3] = 0.0f + fHalfY;
#ifdef VIBLIVION
    BSShader::ConfigureImageSpaceUpscale(*appSource, *appTarget,
        spPass[0] ? (NiD3DTextureStage*)spPass[0]->m_kStages.GetAt(0) : 0, fRatioX, fRatioY, g_afGethitTexRatio0[2],
        g_afGethitTexRatio0[3]);
#endif
    g_afGethitTexRatio1[0] = 1.0f;
    g_afGethitTexRatio1[1] = 1.0f;
    g_afGethitTexRatio1[2] = 0.0f;
    g_afGethitTexRatio1[3] = 0.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fAngle = (BSShaderManager::pTimerFunction ? BSShaderManager::pTimerFunction(0) : 0.0f) / 3600.0 * 6.28318f;
#else
    float fAngle = (BSShaderManager::pTimerFunction ? BSShaderManager::pTimerFunction(0, 1) : 0.0f) / 3600.0 * 6.28318f;
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fTime = BSShaderManager::pTimerFunction ? BSShaderManager::pTimerFunction(1) : 0.0f;
#else
    float fTime = BSShaderManager::pTimerFunction ? BSShaderManager::pTimerFunction(1, 1) : 0.0f;
#endif
    g_fGethitIntensity = g_fGethitIntensity - fTime * 0.02f;
    if (!(g_fGethitIntensity > 0.0f))
        g_fGethitIntensity = 0.0f;
    g_afGethitDoubleVis[0] = (float)sin(fAngle) * g_fGethitIntensity;
    g_afGethitDoubleVis[1] = (float)cos(fAngle) * g_fGethitIntensity;
    g_afGethitDoubleVis[2] = fRatioX;
    g_afGethitDoubleVis[3] = fRatioY;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    g_afGethitBlurParams[3] = (0.0f < g_afGethitBlurParams[3] - fTime * 0.5f) ? g_afGethitBlurParams[3] - fTime * 0.5f : 0.0f;
#else
    g_afGethitBlurParams[3] = (0.0f < g_afGethitBlurParams[3] - fTime * 0.5) ? g_afGethitBlurParams[3] - fTime * 0.5 : 0.0f;
#endif
    g_afGethitBlurParams[2] = g_fGethitValue30 * g_afGethitBlurParams[3];
    uiMode = 2;
    NiRenderedTexture* pTexture3 = (*appSource) ? (*appSource)->m_spRenderedTexture : NiPointer<NiRenderedTexture>(0);
    spPass[0]->m_kStages.GetAt(0)->m_pkTexture = pTexture3;
    NiRenderedTexture* pTexture4 = pTempA ? pTempA->m_spRenderedTexture : NiPointer<NiRenderedTexture>(0);
    spPass[0]->m_kStages.GetAt(1)->m_pkTexture = pTexture4;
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
    if (*appTarget)
        BSRenderedTexture::StartOffscreen(1, (*appTarget)->GetRenderTargetGroup());
    else
        BSRenderedTexture::Start(1, 0);
    pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    pRenderer->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    if (*appTarget)
        BSRenderedTexture::StopOffscreen();
    spPass[0]->m_kStages.GetAt(0)->m_pkTexture = 0;
    spPass[0]->m_kStages.GetAt(1)->m_pkTexture = 0;
    spPass1->m_kStages.GetAt(0)->m_pkTexture = 0;
    spPass0->m_kStages.GetAt(0)->m_pkTexture = 0;
    BSShaderManager::pTextureManager->ReturnRenderedTexture(pTempA);
    BSShaderManager::pTextureManager->ReturnRenderedTexture(pTempB);
}

// FUNCTION PC1.2.1 0x007EB110 XB1.2.1 0x82707198 PC1.2 0x007FA320 PC1.1 0x00891190 PC1.0 0x00890F00 XB1.0 ?.
GethitShader::~GethitShader()
{
    for (UInt32 i = 0; i < 3; ++i)
    {
        apkVertexShaders[i] = 0;
        apkPixelShaders[i] = 0;
    }
}

// Stores a colour into a slot of the table.
// Name src: inferred.
// FUNCTION PC1.2.1 0x007ECAE0 XB1.2.1 0x82704F40 PC1.2 0x007FBCE0 PC1.1 0x0088DDD0 PC1.0 0x0087EA50 XB1.0 ?.
void SetLightColorSlot(UInt16 ausSlot, NiColorA akValue)
{
    BSShaderLightingProperty::pShaderLightConstants[ausSlot] = akValue;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
UInt32 GethitShader::PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound)
{
    m_pkD3DRenderState->ApplyWireframe((const NiWireframeProperty*)((NiPropertyState*)pkState)->GetAt(8));
    return 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007EB240 XB1.2.1 ? PC1.2 F0x00800CD0 PC1.1 F0x00405350 PC1.0 F0x00802580 XB1.0 ?.
SInt32 GethitShader::GetShaderType()
{
    return 9;
}
