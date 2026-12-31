// File src: inferred.
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderTargetGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiScreenElements.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"

// GLOBAL PC1.2.1 0x00B46914 XB1.2.1 0x82A8B084 PC1.2 0x00BA2494 PC1.1 0x00B6C8C4 PC1.0 0x00B52C3C XB1.0 ?. Name src: inferred
float g_afNighteyeSpellInput[4];

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007F4F70 XB1.2.1 0x8270F940 PC1.2 0x008041E0 PC1.1 0x00899130 PC1.0 0x00898EF0 XB1.0 ?.
bool NighteyeShader::IsActive() const
{
    return g_afNighteyeSpellInput[0] > 0.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007F4F90 XB1.2.1 0x8276D440 PC1.2 F0x008728B0 PC1.1 0x008427D0 PC1.0 0x00803DE0 XB1.0 ?.
SInt32 NighteyeShader::GetShaderType()
{
    return 0xA;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007F58D0 XB1.2.1 0x827101E0 PC1.2 0x00804B30 PC1.1 0x00899A00 PC1.0 0x008997C0 XB1.0 ?.
UInt32 NighteyeShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    NiD3DPassPtr spPass;
    NiPointer<NiD3DTextureStage> spStage;
    if (!uiMode)
    {
        spPass = spPass9C[0];
        spStage = (NiD3DTextureStage*)spPass->m_kStages.GetAt(0);
        spStage->SetTexture(spRenderedTexture7C->GetTexture());
        m_kPasses.SetAt(m_uiPassCount, spPass);
        ++m_uiPassCount;
    }
    return 0;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007F4FA0 XB1.2.1 0x8270F4F8 PC1.2 0x00804200 PC1.1 0x00899150 PC1.0 0x00898F10 XB1.0 ?.
bool NighteyeShader::SetupGeometry(NiGeometry* apGeometry)
{
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("timingdata", 0x10000007, 0, 0, 1, "", 0x10, 4, afTimingData, false);
        m_spPixelConstantMap->AddEntry("spellinput", 0x10000007, 0, 1, 1, "", 0x10, 4, g_afNighteyeSpellInput, false);
    }
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("texRatio0", 0x10000007, 0, 6, 1, "", 0x10, 4, afTexRatio0, false);
        m_spVertexConstantMap->AddEntry("texRatio1", 0x10000007, 0, 7, 1, "", 0x10, 4, afTexRatio1, false);
    }
    return NiD3DShader::SetupGeometry(apGeometry);
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007F59C0 XB1.2.1 0x8270FB30 PC1.2 0x00804C20 PC1.1 0x00899B20 PC1.0 0x008998E0 XB1.0 ?.
BSShaderManager::SDInfo* NighteyeShader::CreateShader()
{
    NighteyeShader* pShader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(BSShaderManager::pRenderer, 2, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 7, 5, 1, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pShader = new NighteyeShader;
    pShader->Initialize();
    pShader->LoadShaders();
    pShader->LoadStagesAndPasses();
    pPair->spShader = pShader;
    ((BSShader*)(NiD3DShader*)pPair->spShader)->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    return pPair;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F54F0 XB1.2.1 0x8270FF88 PC1.2 0x00804750 PC1.1 0x008996E0 PC1.0 0x008994A0 XB1.0 ?.
bool NighteyeShader::LoadStagesAndPasses()
{
    NiPointer<NiD3DTextureStage> spStage;
    spPass9C[0] = NiD3DPass::CreateNewPass();
    spStage = NiD3DTextureStage::CreateNewStage();
    BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
    spStage->SetFilterMode(NiTexturingProperty::FILTER_NEAREST);
    spPass9C[0]->SetStage(spPass9C[0]->m_uiCurrentStage, spStage);
    if (spPass9C[0] != 0)
    {
        {
            NiD3DPass* pPass = spPass9C[0];
            if (!pPass->m_pkRenderStateGroup)
                pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
            pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZENABLE, 0, false);
        }
        {
            NiD3DPass* pPass = spPass9C[0];
            if (!pPass->m_pkRenderStateGroup)
                pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
            pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
        }
        {
            NiD3DPass* pPass = spPass9C[0];
            if (!pPass->m_pkRenderStateGroup)
                pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
            pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
        }
        {
            NiD3DPass* pPass = spPass9C[0];
            if (!pPass->m_pkRenderStateGroup)
                pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
            pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
        }
        {
            NiD3DPass* pPass = spPass9C[0];
            if (!pPass->m_pkRenderStateGroup)
                pPass->m_pkRenderStateGroup = NiD3DRenderStateGroup::GetFreeRenderStateGroup();
            pPass->m_pkRenderStateGroup->SetRenderState(D3DRS_COLORWRITEENABLE, 15, false);
        }
    }
    SetPassShaders();
    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007F5350 XB1.2.1 0x8270F6D8 PC1.2 0x008045B0 PC1.1 0x00899550 PC1.0 0x00899310 XB1.0 ?.
void NighteyeShader::LoadShaders()
{
    BSShader::tshader kVertex;
    kVertex.pFilename = "imagespace\\1x\\v\\base.v.hlsl";
    kVertex.pMacros[0].Name = 0;
    memset(&kVertex.pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    BSShader::tshader kPixel;
    kPixel.pFilename = "imagespace\\1x\\p\\nighteye.p.hlsl";
    kPixel.pMacros[0].Name = 0;
    memset(&kPixel.pMacros[0].Definition, 0, BSSHADER_MACRO_TAIL(0, Definition));
    char szPath[0x104];
    char szName[0x104];
    for (int i = 0; i < 1; i++)
    {
        if (kVertex.pFilename)
        {
            BSShader::MakePath(kVertex.pFilename, szPath);
            sprintf(szName, "NIGHTEYE%03i.vso", i);
            spVertexShader90[i] = BSShader::CompileVertexShaderHLSL(szPath, kVertex.pMacros, "vs_1_1", szName, 0, 0);
        }
    }
    for (int i = 0; i < 1; i++)
    {
        if (kPixel.pFilename)
        {
            BSShader::MakePath(kPixel.pFilename, szPath);
            sprintf(szName, "NIGHTEYE%03i.pso", i);
            spPixelShader94[i] = BSShader::CompilePixelShaderHLSL(szPath, kPixel.pMacros, "ps_1_3", szName, 0, 0);
        }
    }
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007F5120 XB1.2.1 0x8270FC98 PC1.2 0x00804380 PC1.1 0x00899320 PC1.0 0x008990E0 XB1.0 ?.
void NighteyeShader::Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect)
{
    NiRenderTargetGroup* pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
    UInt32 uiSourceWidth = (*appSource)->GetWidth();
    UInt32 uiTargetWidth = pGroup->GetWidth(0);
    float fRatioX = (float)uiTargetWidth / (float)uiSourceWidth;
    pGroup = ((NiD3DRenderer*)NiRenderer::GetRenderer())->GetDefaultRenderTargetGroup();
    UInt32 uiSourceHeight = (*appSource)->GetHeight();
    UInt32 uiTargetHeight = pGroup->GetHeight(0);
    float fRatioY = (float)uiTargetHeight / (float)uiSourceHeight;
    NiRect<float> kRect;
    kRect.m_left = 0.0f;
    kRect.m_right = 1.0f;
    kRect.m_top = 1.0f;
    kRect.m_bottom = 0.0f;
    if (g_bBlurP20Flag)
    {
        fRatioX = 1.0f;
        fRatioY = 1.0f;
    }
    uiMode = 0;
    UInt32 uiWidth = (*appSource)->GetWidth();
    float fHalfX = 0.5f / (float)uiWidth;
    UInt32 uiHeight = (*appSource)->GetHeight();
    float fHalfY = 0.5f / (float)uiHeight;
    afTexRatio0[0] = fRatioX;
    afTexRatio0[1] = fRatioY;
    afTexRatio0[2] = fHalfX + 0.0f;
    afTexRatio0[3] = 0.0f + fHalfY;
#ifdef VIBLIVION
    BSShader::ConfigureImageSpaceUpscale(*appSource, *appTarget,
        spPass9C[0] ? (NiD3DTextureStage*)spPass9C[0]->m_kStages.GetAt(0) : 0, fRatioX, fRatioY, afTexRatio0[2],
        afTexRatio0[3]);
#endif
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
    if (*appTarget)
        BSRenderedTexture::StartOffscreen(1, (*appTarget)->GetRenderTargetGroup());
    else
        BSRenderedTexture::Start(1, 0);
    NiD3DRenderer* pRenderer = (NiD3DRenderer*)NiRenderer::GetRenderer();
    pRenderer->SetScreenSpaceCameraData((const NiRect<float>*)&kRect);
    ((NiScreenElements*)apGeometry)->Draw(NiRenderer::GetRenderer());
    if (*appTarget)
        BSRenderedTexture::StopOffscreen();
}

// FUNCTION PC1.2.1 0x007F4E50 XB1.2.1 0x8270F968 PC1.2 0x008040C0 PC1.1 0x00899020 PC1.0 0x00898DE0 XB1.0 ?.
NighteyeShader::~NighteyeShader()
{
    spVertexShader90[0] = 0;
    spPixelShader94[0] = 0;
    spPass9C[0] = 0;
}

// FUNCTION PC1.2.1 0x007F5780 XB1.2.1 0x8270F810 PC1.2 0x008049E0 PC1.1 0x008998C0 PC1.0 0x00899680 XB1.0 ?.
NighteyeShader::NighteyeShader()
{
    uiMode = 0;
    spVertexShader90[0] = 0;
    spPixelShader94[0] = 0;
    spPass9C[0] = 0;
    m_bUsesNiRenderState = true;
}

// GLOBAL PC1.2.1 0x00A2F928 XB1.2.1 0x820BD540 PC1.2 0x00A2F928 PC1.1 0x009FC56C PC1.0 0x009EB4E0 XB1.0 ?. Name src: inferred
double g_dNighteyeOne = 1.0;

// Stores the Nighteye spell parameters, clamping the first to 0..1.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007F4DE0 XB1.2.1 0x8270F478 PC1.2 0x00804050 PC1.1 0x00898FA0 PC1.0 0x00898D60 XB1.0 ?.
void NighteyeShader::SetSpellInputs(float afAmount, float afB, float afC, float afD)
{
    g_afNighteyeSpellInput[0] = 1.0f < max(0.0f, afAmount) ? 1.0f : max(0.0f, afAmount);
    g_afNighteyeSpellInput[1] = afB;
    g_afNighteyeSpellInput[2] = afC;
    g_afNighteyeSpellInput[3] = afD;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x007F56E0 XB1.2.1 0x8271D7E8 PC1.2 0x00804940 PC1.1 F0x008A2370 PC1.0 F0x008A1800 XB1.0 ?.
void NighteyeShader::SetPassShaders()
{
    spPass9C[0]->m_spVertexShader = spVertexShader90[0].m_pObject;
    spPass9C[0]->m_spPixelShader = spPixelShader94[0].m_pObject;
}

// FUNCTION PC1.2.1 F0x006C4090 XB1.2.1 ? PC1.2 F0x008F8590 PC1.1 F0x00788920 PC1.0 F0x0076AC10 XB1.0 ?.
BSBatchRenderer::~BSBatchRenderer()
{
    delete apTextures;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 F0x008000F0 XB1.2.1 ? PC1.2 F0x007BD5F0 PC1.1 F0x0085FF90 PC1.0 F0x00898D40 XB1.0 ?.
void NighteyeShader::ReloadShaders()
{
    LoadShaders();
    SetPassShaders();
}
