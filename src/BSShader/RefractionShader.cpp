// File src: inferred.
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/RefractionShader.h"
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
#include "BSShader/BSShader.h"

// Flag set while the refraction target is available.

// INIT PC1.2.1 0x00A11D50 XB1.2.1 ? PC1.2 0x00A05320 PC1.1 0x009EE9A0 PC1.0 0x009DD350 XB1.0 ?.
// DEST PC1.2.1 0x00A278E0 XB1.2.1 ? PC1.2 0x00A26F80 PC1.1 0x009FB400 PC1.0 0x009E9D90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B474AC XB1.2.1 0x82A8BB70 PC1.2 0x00BA302C PC1.1 0x00B6D580 PC1.0 0x00B538F8 XB1.0 ?. Name src: inferred
NiPointer<BSRenderedTexture> g_spRefractionSource;

// Name src: inferred.
// FUNCTION PC1.2.1 F0x007F56E0 XB1.2.1 ? PC1.2 F0x00804940 PC1.1 0x008A2370 PC1.0 0x008A1800 XB1.0 ?.
void RefractionShader::SetPassShaders()
{
    aspPass9C[0]->m_spVertexShader = (NiD3DVertexShader*)aspVertexShader90[0];
    aspPass9C[0]->m_spPixelShader = (NiD3DPixelShader*)aspPixelShader94[0];
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x008000F0 XB1.2.1 ? PC1.2 F0x007BD5F0 PC1.1 F0x0085FF90 PC1.0 F0x00898D40 XB1.0 ?.
void RefractionShader::ReloadShaders()
{
    LoadShaders();
    SetPassShaders();
}

// ---- moved from BSShader.cpp: exe layout puts these in this TU ----
// FUNCTION PC1.2.1 0x00800110 XB1.2.1 0x8271CE10 PC1.2 0x0080F370 PC1.1 0x008A1970 PC1.0 0x008A0DF0 XB1.0 ?.
RefractionShader::~RefractionShader()
{
    aspVertexShader90[0] = 0;
    aspPixelShader94[0] = 0;
    aspPass9C[0] = 0;
    pkTextureA0 = 0;
    if (g_spRefractionSource)
        BSShaderManager::pTextureManager->ReturnRenderedTexture(g_spRefractionSource);
    g_spRefractionSource = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008002E0 XB1.2.1 0x8271CDF0 PC1.2 0x0080F540 PC1.1 0x008A1B20 PC1.0 0x008A0FB0 XB1.0 ?.
bool RefractionShader::IsActive() const
{
    return g_spRefractionSource != (void*)0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x008002F0 XB1.2.1 0x8271C8E8 PC1.2 0x0080F550 PC1.1 0x008A1B30 PC1.0 0x008A0FC0 XB1.0 ?.
bool RefractionShader::SetupGeometry(NiGeometry* apGeometry)
{
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("texRatio0", 0x10000007, 0, 6, 1, "", 0x10, 4, afTexRatio0, false);
        m_spVertexConstantMap->AddEntry("texRatio1", 0x10000007, 0, 7, 1, "", 0x10, 4, afTexRatio1, false);
    }
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("Ambient Color", 0x10000007, 0, 1, 1, "", 0x10, 4, &BSShaderLightingProperty::pShaderLightConstants[0].r, false);
    }
    return NiD3DShader::SetupGeometry(apGeometry);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00800440 XB1.2.1 0x8271D268 PC1.2 0x0080F6A0 PC1.1 0x008A1CD0 PC1.0 0x008A1160 XB1.0 ?.
void RefractionShader::Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect)
{
    NiRenderTargetGroup* pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
    UInt32 uiTextureWidth = (*appSource)->GetWidth();
    float fRatioX = (float)pGroup->GetWidth(0) / (float)uiTextureWidth;
    pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
    UInt32 uiTextureHeight = (*appSource)->GetHeight();
    float fRatioY = (float)pGroup->GetHeight(0) / (float)uiTextureHeight;
    if (g_bBlurP20Flag)
    {
        fRatioX = 1.0f;
        fRatioY = 1.0f;
    }
    NiRect<float> kRect;
    kRect.m_left = 0.0f;
    kRect.m_right = 1.0f;
    kRect.m_bottom = 0.0f;
    kRect.m_top = 1.0f;
    float fInvWidth = 0.5f / (float)((*appSource)->GetWidth());
    float fInvHeight = 0.5f / (float)((*appSource)->GetHeight());
    afTexRatio0[0] = fRatioX;
    afTexRatio0[1] = fRatioY;
    afTexRatio0[2] = fInvWidth + 0.0f;
    afTexRatio0[3] = 0.0f + fInvHeight;
    afTexRatio1[3] = 0.0f + fInvHeight;
    afTexRatio1[0] = fRatioX;
    afTexRatio1[1] = fRatioY;
    afTexRatio1[2] = fInvWidth + 0.0f;
#ifdef VIBLIVION
    BSShader::ConfigureImageSpaceUpscale(*appSource, *appTarget,
        aspPass9C[0] ? (NiD3DTextureStage*)aspPass9C[0]->m_kStages.GetAt(0) : 0, fRatioX, fRatioY, afTexRatio0[2],
        afTexRatio0[3]);
    afTexRatio1[2] = afTexRatio0[2];
    afTexRatio1[3] = afTexRatio0[3];
#endif
    uiMode = 0;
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
    SetRenderedTexture(*appSource);
    pkTextureA0 = g_spRefractionSource->GetTexture();
    BSRenderedTexture* pTarget = *appTarget;
    if (pTarget)
        BSRenderedTexture::StartOffscreen(1, pTarget->GetRenderTargetGroup());
    else
        BSRenderedTexture::Start(1, 0);
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    pRenderer->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    if (*appTarget)
        BSRenderedTexture::StopOffscreen();
    pkTextureA0 = 0;
    BSShaderManager::pTextureManager->ReturnRenderedTexture(g_spRefractionSource);
    g_spRefractionSource = 0;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00800750 XB1.2.1 0x8271CA80 PC1.2 0x0080F9B0 PC1.1 0x008A1FC0 PC1.0 0x008A1450 XB1.0 ?.
void RefractionShader::LoadShaders()
{
    char szName[0x104];
    char szPath[0x104];
    BSShader::tshader kVertex;
    BSShader::tshader kPixel;
    kVertex.pFilename = "imagespace\\1x\\v\\base.v.hlsl";
    kVertex.pMacros[0].Name = "TEX2";
    kVertex.pMacros[0].Definition = "";
    kVertex.pMacros[1].Name = 0;
    kVertex.pMacros[1].Definition = 0;
    memset(&kVertex.pMacros[2].Name, 0, BSSHADER_MACRO_TAIL(2, Name));
    kPixel.pFilename = "imagespace\\2x\\p\\refraction_P20.p.hlsl";
    kPixel.pMacros[0].Name = 0;
    kPixel.pMacros[0].Definition = 0;
    kPixel.pMacros[1].Name = 0;
    memset(&kPixel.pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    for (int i = 0; i < 1; i++)
    {
        if (kVertex.pFilename)
        {
            BSShader::MakePath(kVertex.pFilename, szPath);
            sprintf(szName, "REFRACT2%03i.vso", i);
            aspVertexShader90[i] = BSShader::CompileVertexShaderHLSL(szPath, kVertex.pMacros, "vs_1_1", szName, 0, 0);
        }
    }
    for (int i = 0; i < 1; i++)
    {
        if (kPixel.pFilename)
        {
            BSShader::MakePath(kPixel.pFilename, szPath);
            sprintf(szName, "REFRACT2%03i.pso", i);
            aspPixelShader94[i] = BSShader::CompilePixelShaderHLSL(szPath, kPixel.pMacros, "ps_2_0", szName, 0, 0);
        }
    }
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00800900 XB1.2.1 0x8271D5B0 PC1.2 0x0080FB60 PC1.1 0x008A2160 PC1.0 0x008A15F0 XB1.0 ?.
bool RefractionShader::LoadStagesAndPasses()
{
    NiPointer<NiD3DTextureStage> spStage;
    aspPass9C[0] = NiD3DPass::CreateNewPass();
    for (SInt32 i = 0; i < 2; ++i)
    {
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, i, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
        aspPass9C[0]->SetStage(aspPass9C[0]->m_uiCurrentStage, spStage);
    }
    {
        NiD3DPass* pPass = aspPass9C[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = aspPass9C[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = aspPass9C[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = aspPass9C[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
    }
    {
        NiD3DPass* pPass = aspPass9C[0];
        if (!pPass->m_pkRenderStateGroup)
            pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
        pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
    }
    SetPassShaders();
    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x00800B10 XB1.2.1 0x8271CBD8 PC1.2 0x0080FD70 PC1.1 0x008A2410 PC1.0 0x008A18A0 XB1.0 ?.
void NighteyeShader::ClearPassStages()
{
    ClearPass(spPass9C[0]);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00800B30 XB1.2.1 0x8271CBF0 PC1.2 0x0080FD90 PC1.1 0x008A2420 PC1.0 0x008A18B0 XB1.0 ?.
BSRenderedTexture* GetNormalsTexture(bool abCreate)
{
    if (!g_spRefractionSource && abCreate)
    {
        g_spRefractionSource = BSShaderManager::pTextureManager->BorrowRenderedTexture(NiRenderer::GetRenderer(), BSTextureManager::TEX_REFRACTION_NORMALS);
        return g_spRefractionSource;
    }
    return g_spRefractionSource;
}

// FUNCTION PC1.2.1 0x00800B70 XB1.2.1 0x8271CC68 PC1.2 0x0080FDD0 PC1.1 0x008A2460 PC1.0 0x008A18F0 XB1.0 ?.
RefractionShader::RefractionShader()
{
    uiMode = 0;
    aspVertexShader90[0] = 0;
    aspPixelShader94[0] = 0;
    aspPass9C[0] = 0;
    pkTextureA0 = 0;
    m_bUsesNiRenderState = 1;
}

// FUNCTION PC1.2.1 0x00800CD0 XB1.2.1 0x8271D830 PC1.2 0x0080FF30 PC1.1 0x008A25B0 PC1.0 0x008A1A40 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00800CF0 XB1.2.1 0x8271D880 PC1.2 0x0080FF50 PC1.1 0x008A25D0 PC1.0 0x008A1A60 XB1.0 ?.
UInt32 RefractionShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    NiD3DPassPtr spPass;
    NiPointer<NiD3DTextureStage> spStage;
    if (!uiMode)
    {
        spPass = aspPass9C[0];
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
        spStage->SetTexture(spRenderedTexture7C->GetTexture());
        if (pkTextureA0 != 0)
        {
            spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(1);
            spStage->SetTexture(pkTextureA0);
        }
        m_kPasses.SetAt(m_uiPassCount, spPass);
        ++m_uiPassCount;
    }
    return 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00800E20 XB1.2.1 0x8271D100 PC1.2 0x00810080 PC1.1 0x008A2730 PC1.0 0x008A1BC0 XB1.0 ?.
BSShaderManager::SDInfo* RefractionShader::CreateShader()
{
    RefractionShader* pShader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 2, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 7, 5, 1, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pShader = new RefractionShader;
    pShader->Initialize();
    pShader->LoadShaders();
    pShader->LoadStagesAndPasses();
    pPair->spShader = pShader;
    ((BSShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x00800FB0 XB1.2.1 ? PC1.2 0x008104A0 PC1.1 0x008B1030 PC1.0 0x008B04E0 XB1.0 ?.
void SetShaderCachePath(const char* apName)
{
    strcpy(g_acShaderNameBuffer, apName);
}
