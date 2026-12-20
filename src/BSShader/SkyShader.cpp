// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/skyshader.cpp).
#include "BSShader/BlurShader.h"
#include "BSShader/BlurShader_P20.h"
#include "BSShader/BoltShader.h"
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
#include "BSShader/SkyShaderProperty.h"
#include "BSShader/SpeedTreeBranchShader.h"
#include "BSShader/SpeedTreeFrondShader.h"
#include "BSShader/SpeedTreeLeafShader.h"
#include "BSShader/TallGrassShader.h"
#include "BSShader/WaterShader.h"
#include "BSShader/WaterShaderDisplacement.h"
#include "BSShader/WaterShaderHeightMap.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Pixel.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DSCM_Vertex.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderConstantMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include <stdlib.h>
#include "TESShared/GlobalFunc.h"
#include "Types.h"
#include "TESShared/Sky/Clouds.h"
extern NiColorA g_akSkyColors[];

// INIT PC1.2.1 0x00A110B0 XB1.2.1 ? PC1.2 0x00A04680 PC1.1 0x009EE140 PC1.0 0x009DCA70 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B431D8 XB1.2.1 ? PC1.2 0x00B9ED18 PC1.1 0x00B6916C PC1.0 0x00B4F4B4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(SkyShader, NiD3DDefaultShader);

// INIT PC1.2.1 0x00A11170 XB1.2.1 ? PC1.2 0x00A04740 PC1.1 0x009EE290 PC1.0 0x009DCC40 XB1.0 ?.
// DEST PC1.2.1 0x00A27550 XB1.2.1 ? PC1.2 0x00A26BF0 PC1.1 0x009FB010 PC1.0 0x009E99A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B43328 XB1.2.1 0x82A8781C PC1.2 0x00B9EE68 PC1.1 0x00B69504 PC1.0 0x00B4F884 XB1.0 ?. Name src: inferred
NiPointer<BSRenderedTexture> g_spHDRLuminanceTexture;

// HDR blur kernel constants uploaded as the "blurdata" pixel shader constant (HDRShader.cpp).
// INIT PC1.2.1 0x00A11180 XB1.2.1 ? PC1.2 0x00A04750 PC1.1 0x009EE2A0 PC1.0 0x009DCC50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B43228 XB1.2.1 ? PC1.2 0x00B9ED68 PC1.1 0x00B69508 PC1.0 0x00B4F888 XB1.0 ?. Name src: inferred
NiColorA g_akHDRBlurData[16];

// Sky constants shared with the pixel shaders.
// GLOBAL PC1.2.1 0x00B43168 XB1.2.1 ? PC1.2 0x00B9ECA8 PC1.1 0x00B6912C PC1.0 0x00B4F474 XB1.0 ?. Name src: inferred
NiColorA g_kSkyEyePos;
// GLOBAL PC1.2.1 0x00B4314C XB1.2.1 ? PC1.2 0x00B9EC8C PC1.1 0x00B690E4 PC1.0 0x00B4F42C XB1.0 ?. Name src: OR PDB
float SkyShader::fPlayerDepth;
// GLOBAL PC1.2.1 0x00B43164 XB1.2.1 ? PC1.2 0x00B9ECA4 PC1.1 0x00B690F8 PC1.0 0x00B4F440 XB1.0 ?. Name src: OR PDB
bool SkyShader::bUnderWater;

// GLOBAL PC1.2.1 0x00B2C73C XB1.2.1 ? PC1.2 0x00B275CC PC1.1 0x00AE7654 PC1.0 0x00AD203C XB1.0 ?. Name src: OR PDB
float SkyShader::pLUMRamp[2] = { 1.0f, 1.0f };

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007BD3D0 XB1.2.1 0x826D8FC8 PC1.2 0x007CBF80 PC1.1 0x00857990 PC1.0 0x008556C0 XB1.0 ?.
UInt32 SkyShader::UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound)
{
    ResetPasses();
    NiColorA kC = BSShaderLightingProperty::pShaderLightConstants[28];
    NiPoint3 kEye(kC.r, kC.g, kC.b);
    kEye -= NiRenderer::PosAdjust;
    g_kSkyEyePos = NiColorA(kEye.x, kEye.y, kEye.z, 0.0f);
    SkyShaderProperty* pProperty = (SkyShaderProperty*)apState->GetShade();
    UInt32 uiType = pProperty->GetSOType();
    NiTexturingProperty* pTexturing = (NiTexturingProperty*)apState->GetTexturing();
    NiTexturingProperty::Map* pTexture;
    bool bSkipTexture = uiType == 2 || uiType == 4;
    if (bSkipTexture)
        pTexture = 0;
    else
        pTexture = pTexturing->GetBaseMap();
    NiAlphaProperty* pState = (NiAlphaProperty*)apState->GetAlpha();
    NiD3DPass* pPass = 0;
    bool bUnused = g_iShaderMode == BSSM_SKYBASEPRE || g_iShaderMode == BSSM_SKYBASEPOST;
    bool bSkip = g_iShaderMode == BSSM_SELFILLUM_SKY && uiType != 2;
    if (bSkip)
    {
        switch (uiType)
        {
        case 0:
            pPass = spPassBC;
            break;
        case 3:
            pPass = spPassC0;
            break;
        case 4:
            pPass = spPassB8;
            break;
        }
    }
    else
    {
        if (g_iShaderMode == 3)
            pPass = spPassB4;
        else if (uiType == 1)
            pPass = spPassAC;
        else
        {
            pPass = spPass[0];
            NiD3DPixelShader* pPixel;
            bool bPixelSet = false;
            if (uiType == 5)
            {
                pPass->SetVertexShader(spSkyHorizFadeVertexShader);
                pPixel = spSkyHorizFadePixelShader;
            }
            else if (uiType == 3)
            {
#ifdef VIBLIVION
                const UInt32 uiCloudLayer = pProperty->GetCloudLayer();
                pVSParam = ParticleShader::GetEffectiveCloudScroll(uiCloudLayer, g_afCloudScroll[uiCloudLayer]);
#else
                pVSParam = g_afCloudScroll[pProperty->GetCloudLayer()];
#endif
                if (bUnderWater)
                {
                    pPass->SetVertexShader(spSkyCloudsFadeVertexShader);
                    pPixel = (NiD3DPixelShader*)(NiRefObject*)spSkyTexFadePixelShader;
                    spPass[0]->SetPixelShader(pPixel);
                    g_kSkyEyePos.b = -fPlayerDepth / 7.0f;
                    bPixelSet = true;
                }
                else
                {
                    pPass->SetVertexShader(spSkyCloudsVertexShader);
                    pPixel = spSkyTexPixelShader;
                }
            }
            else if (pTexture)
            {
                pPass->SetVertexShader(spSkyTexVertexShader);
                pPixel = spSkyTexPixelShader;
            }
            else
            {
                pPass->SetVertexShader((NiD3DVertexShader*)(NiRefObject*)spSkyVertexShader);
                pPixel = (NiD3DPixelShader*)(NiRefObject*)spSkyPixelShader;
            }
            if (!bPixelSet)
                spPass[0]->SetPixelShader(pPixel);
            pPass->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
            if (pProperty->GetSOType() != 5 && pProperty->GetSOType() != 0 && pProperty->GetSOType() != 6)
            {
                pPass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
                pPass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
            }
            else
            {
                pPass->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
                pPass->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
            }
        }
    }
    if (pProperty->GetSOType() == 3)
        pPSParam[0] = pProperty->GetBlendValue();
    else
        pPSParam[0] = 0.0f;
    if (BSShaderManager::bHDR)
        pPSParam[1] = FLerp(pLUMRamp[0], pLUMRamp[1], 0.0f, 1.0f, pProperty->GetBlendValue());
    switch (pProperty->GetSOType())
    {
    case 0:
    case 1:
    case 3:
    case 5:
    case 6:
    case 7:
        g_akSkyColors[0] = pProperty->VertexColor;
        break;
    case 2:
        g_akSkyColors[0] = pSkyColor[0];
        g_akSkyColors[1] = pSkyColor[1];
        g_akSkyColors[2] = pSkyColor[2];

        break;
    default:
        g_akSkyColors[0].r = 0.0f;
        g_akSkyColors[0].g = 0.0f;
        g_akSkyColors[0].b = 0.0f;
        g_akSkyColors[0].a = 1.0f;
        g_akSkyColors[1].r = 0.0f;
        g_akSkyColors[1].g = 0.0f;
        g_akSkyColors[1].b = 0.0f;
        g_akSkyColors[2].r = 0.0f;
        g_akSkyColors[2].g = 0.0f;
        g_akSkyColors[2].b = 0.0f;
        break;
    }
    ClearPass(pPass);
    if (pTexture)
    {
        pPass->m_kStages.GetAt(0)->SetTexture(pTexture->GetTexture());
        pPass->m_kStages.GetAt(0)->SetFilterMode(pTexture->GetFilterMode());
        pPass->m_kStages.GetAt(0)->SetClampMode(pTexture->GetClampMode());
        if (!bSkip && pProperty->GetSOType() == 3)
        {
            pPass->m_kStages.GetAt(1)->SetTexture((NiTexture*)(NiRefObject*)pProperty->spBaseMap);
            pPass->m_kStages.GetAt(1)->SetFilterMode(pTexture->GetFilterMode());
            pPass->m_kStages.GetAt(1)->SetClampMode(pTexture->GetClampMode());
        }
    }
    if (bUnused)
        pPass->GetD3DRenderState()->ApplyAlpha(pState);
    m_kPasses.SetAt(m_uiPassCount, pPass);
    ++m_uiPassCount;
    return 0;
}

// FUNCTION PC1.2.1 0x007BD3B0 XB1.2.1 ? PC1.2 0x007CBF60 PC1.1 0x00857970 PC1.0 0x008556A0 XB1.0 ?.
void EmitVtable_1079()
{
    SkyShader object;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007BA960 XB1.2.1 ? PC1.2 0x007C9510 PC1.1 F0x00817D30 PC1.0 0x00852C00 XB1.0 ?.
SInt32 SkyShader::GetShaderType()
{
    return 0x16;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007BD090 XB1.2.1 0x826D8B70 PC1.2 0x007CBC40 PC1.1 0x008575E0 PC1.0 0x00855310 XB1.0 ?.
void SkyShader::ReloadShaders()
{
    LoadShaders();
    LoadStagesAndPasses();
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007BD330 XB1.2.1 0x826D7AF0 PC1.2 0x007CBEE0 PC1.1 0x00857900 PC1.0 0x00855630 XB1.0 ?.
void SkyShader::ClearPassStages()
{
    ClearPass(spPass[0]);
    ClearPass(spPassAC);
    ClearPass(spPassB4);
    ClearPass(spPassB8);
    ClearPass(spPassBC);
    ClearPass(spPassC0);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007BD0A0 XB1.2.1 0x826D8BA8 PC1.2 0x007CBC50 PC1.1 0x008575F0 PC1.0 0x00855320 XB1.0 ?.
bool SkyShader::Initialize()
{
    bool bResult = BSShader::Initialize();
    NiD3DPass* pPass = spPass[0];
    if (pPass)
    {
        pPass->DecRefCount();
        spPass[0].m_pObject = 0;
    }
    return bResult;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007BDAC0 XB1.2.1 0x826D9708 PC1.2 0x007CC670 PC1.1 0x008580C0 PC1.0 0x00855DF0 XB1.0 ?.
bool SkyShader::SetupGeometry(NiGeometry* apGeometry)
{
    BSShaderProperty* pProperty = (BSShaderProperty*)apGeometry->GetProperty(NiProperty::SHADE);
    int iMatch = 0;
    if (pProperty)
        iMatch = pProperty->GetShaderPropertyType() == 0xB;
    if (!iMatch)
    {
        if (pProperty)
        {
            apGeometry->RemoveProperty(4);
        }
        BSShaderProperty* spNew = new SkyShaderProperty;
        apGeometry->AttachProperty(spNew);
        if (!spNew->SetupGeometry(apGeometry))
        {
            apGeometry->DetachProperty(spNew);
            return false;
        }
    }
    else
    {
        pProperty->SetupGeometry(apGeometry);
    }
    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007BB080 XB1.2.1 0x826D71B8 PC1.2 0x007C9C30 PC1.1 0x00855590 PC1.0 0x008532C0 XB1.0 ?.
void SkyShader::CreateConstantMaps()
{
    if (m_spPixelConstantMap == 0)
    {
        m_spPixelConstantMap = new NiD3DSCM_Pixel((NiD3DRenderer*)m_pkD3DRenderer);
        m_spPixelConstantMap->AddEntry("Params", 0x10000005, 0, 4, 1, "", 8, 4, pPSParam, false);
    }
    if (m_spVertexConstantMap == 0)
    {
        m_spVertexConstantMap = new NiD3DSCM_Vertex((NiD3DRenderer*)m_pkD3DRenderer);
        m_spVertexConstantMap->AddEntry("WorldViewProjTranspose", 0x20000009, 0, 0, 4, 0, 0, 0, 0, false);
        m_spVertexConstantMap->AddEntry("WorldTranspose", 0x20000009, 0, 8, 4, 0, 0, 0, 0, false);
        m_spVertexConstantMap->AddEntry("Color0", 0x10000007, 0, 4, 1, "", 0x10, 4, &g_akSkyColors[0].r, false);
        m_spVertexConstantMap->AddEntry("Color1", 0x10000007, 0, 5, 1, "", 0x10, 4, &g_akSkyColors[1].r, false);
        m_spVertexConstantMap->AddEntry("Color2", 0x10000007, 0, 6, 1, "", 0x10, 4, &g_akSkyColors[2].r, false);
        m_spVertexConstantMap->AddEntry("eyepos", 0x10000007, 0, 7, 1, "", 0x10, 4, &g_kSkyEyePos, false);
        m_spVertexConstantMap->AddEntry("Params", 0x10000004, 0, 0xC, 1, "", 4, 4, &pVSParam, false);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007BD0D0 XB1.2.1 0x826D8C10 PC1.2 0x007CBC80 PC1.1 0x00857620 PC1.0 0x00855350 XB1.0 ?.
NiPointer<NiTriShape> SkyShader::CreateSkyQuad()
{
    NiPoint3* pVertices = (NiPoint3*)FormHeap_Allocate(4 * sizeof(NiPoint3));
    pVertices[0] = NiPoint3(-1.0f, -1.0f, 0.99999899f);
    pVertices[1] = NiPoint3(1.0f, -1.0f, 0.99999899f);
    pVertices[2] = NiPoint3(1.0f, 1.0f, 0.99999899f);
    pVertices[3] = NiPoint3(-1.0f, 1.0f, 0.99999899f);
    UInt16* pTriangles = (UInt16*)FormHeap_Allocate(6 * sizeof(UInt16));
    pTriangles[0] = 0;
    pTriangles[1] = 1;
    pTriangles[2] = 2;
    pTriangles[3] = 3;
    pTriangles[4] = 0;
    pTriangles[5] = 2;
    NiColorA* pColors = new NiColorA[4];
    pColors[0] = NiColorA(NiColorA::BLACK);
    pColors[1] = NiColorA(NiColorA::BLACK);
    pColors[2] = NiColorA(NiColorA::BLACK);
    pColors[3] = NiColorA(NiColorA::BLACK);
    NiPointer<NiTriShape> pRes = new NiTriShape(4, pVertices, 0, pColors, 0, 0, NiGeometryData::NBT_METHOD_NONE, 2, pTriangles);
    NiBound kBound;
    kBound.SetCenterAndRadius(NiPoint3(0.0f, 0.0f, 0.0f), 1000.0f);
    pRes->GetModelData()->SetBound(kBound);
    return pRes;
}





// FUNCTION PC1.2.1 0x007BA440 XB1.2.1 0x826D7E20 PC1.2 0x007C8FF0 PC1.1 0x008549E0 PC1.0 0x00852700 XB1.0 ?.
SkyShader::SkyShader()
{
    spPassB8 = 0;
    spPassBC = 0;
    spPassC0 = 0;
    spSkyFarVertexShader = 0;
    spSkyCloudsSIVertexShader = 0;
    spSkyQuadSIVertexShader = 0;
    spSkySIPixelShader = 0;
    spSkySISunPixelShader = 0;
    spSkySICloudsPixelShader = 0;
    spPassB4 = 0;
    spPassAC = 0;
    spSkyVertexShader = 0;
    spSkyTexVertexShader = 0;
    spSkyQuadVertexShader = 0;
    spSkyOcclusionVertexShader = 0;
    spSkyCloudsVertexShader = 0;
    spSkyCloudsFadeVertexShader = 0;
    spSkyHorizFadeVertexShader = 0;
    spSkyTexPixelShader = 0;
    spSkyTexFadePixelShader = 0;
    spSkyPixelShader = 0;
    spSkySunOcclusionPixelShader = 0;
    spSkyHorizFadePixelShader = 0;
    g_akSkyColors[0] = NiColorA::BLACK;
    g_akSkyColors[1] = NiColorA::BLACK;
    g_akSkyColors[2] = NiColorA::BLACK;
    pSkyColor[0] = NiColorA::BLACK;
    pSkyColor[1] = NiColorA::BLACK;
    pSkyColor[2] = NiColorA::BLACK;
    g_kSkyEyePos = NiColorA::BLACK;
    m_bUsesNiRenderState = true;
}

// FUNCTION PC1.2.1 0x007BA970 XB1.2.1 0x827013E0 PC1.2 0x007C9520 PC1.1 0x00854EE0 PC1.0 0x00852C10 XB1.0 ?.
SkyShader::~SkyShader()
{
    spPassB8 = 0;
    spPassBC = 0;
    spPassC0 = 0;
    spSkyFarVertexShader = 0;
    spSkyCloudsSIVertexShader = 0;
    spSkyQuadSIVertexShader = 0;
    spSkySIPixelShader = 0;
    spSkySISunPixelShader = 0;
    spSkySICloudsPixelShader = 0;
    spPassB4 = 0;
    spPassAC = 0;
    spSkyVertexShader = 0;
    spSkyTexVertexShader = 0;
    spSkyQuadVertexShader = 0;
    spSkyOcclusionVertexShader = 0;
    spSkyCloudsVertexShader = 0;
    spSkyCloudsFadeVertexShader = 0;
    spSkyHorizFadeVertexShader = 0;
    spSkyTexPixelShader = 0;
    spSkyTexFadePixelShader = 0;
    spSkyPixelShader = 0;
    spSkySunOcclusionPixelShader = 0;
    spSkyHorizFadePixelShader = 0;
}
extern const char* GetVertexShaderProfile();
extern const char* GetPixelShaderProfile(UInt8 aucAlternate);

// GLOBAL PC1.2.1 0x00B43154 XB1.2.1 ? PC1.2 0x00B9EC94 PC1.1 0x00B690E8 PC1.0 0x00B4F430 XB1.0 ?. Name src: FNV PDB
float SkyShader::fSunBrightness;
// GLOBAL PC1.2.1 0x00B43158 XB1.2.1 ? PC1.2 0x00B9EC98 PC1.1 0x00B690EC PC1.0 0x00B4F434 XB1.0 ?. Name src: FNV PDB
float SkyShader::fSkyBrightness;

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007BB280 XB1.2.1 0x826D74A0 PC1.2 0x007C9E30 PC1.1 0x008557E0 PC1.0 0x00853510 XB1.0 ?.
void SkyShader::LoadShaders()
{
    char ptempFName[0x104];
    char pcacheFName
[0x104];
    char szFloat[_CVTBUFSIZE];
    BSShader::tshader k0, k1, k2, k3, k4, k5, k6, k7, k8;
    BSShader::tshader k9, k10, k11, k12, k13, k14, k15, k16, k17;
    k0.pFilename = "sky\\v\\sky.v.hlsl";
    k0.pMacros[0].Name = 0;
    k0.pMacros[0].Definition = 0;
    k0.pMacros[1].Name = 0;
    memset(&k0.pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    BSShader::MakePath(k0.pFilename, ptempFName);
    sprintf(pcacheFName
, "SKY.vso");
    spSkyVertexShader = CompileVertexShaderHLSL(ptempFName, k0.pMacros, GetVertexShaderProfile(), pcacheFName
, 0, 0);
    k1.pFilename = "sky\\v\\sky.v.hlsl";
    k1.pMacros[0].Name = "TEX";
    k1.pMacros[0].Definition = 0;
    k1.pMacros[1].Name = 0;
    k1.pMacros[1].Definition = 0;
    memset(&k1.pMacros[2].Name, 0, BSSHADER_MACRO_TAIL(2, Name));
    BSShader::MakePath(k1.pFilename, ptempFName);
    sprintf(pcacheFName
, "SKYT.vso");
    spSkyTexVertexShader = CompileVertexShaderHLSL(ptempFName, k1.pMacros, GetVertexShaderProfile(), pcacheFName
, 0, 0);
    k2.pFilename = "sky\\v\\sky_quad.v.hlsl";
    k2.pMacros[0].Name = 0;
    k2.pMacros[0].Definition = 0;
    k2.pMacros[1].Name = 0;
    memset(&k2.pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    BSShader::MakePath(k2.pFilename, ptempFName);
    sprintf(pcacheFName
, "SKYQUAD.vso");
    spSkyQuadVertexShader = CompileVertexShaderHLSL(ptempFName, k2.pMacros, GetVertexShaderProfile(), pcacheFName
, 0, 0);
    k3.pFilename = "sky\\v\\sky.v.hlsl";
    k3.pMacros[0].Name = "HORIZFADE";
    k3.pMacros[0].Definition = 0;
    k3.pMacros[1].Name = 0;
    k3.pMacros[1].Definition = 0;
    memset(&k3.pMacros[2].Name, 0, BSSHADER_MACRO_TAIL(2, Name));
    BSShader::MakePath(k3.pFilename, ptempFName);
    sprintf(pcacheFName
, "SKYHORIZFADE.vso");
    spSkyHorizFadeVertexShader = CompileVertexShaderHLSL(ptempFName, k3.pMacros, GetVertexShaderProfile(), pcacheFName
, 0, 0);
    k4.pFilename = "sky\\v\\sky.v.hlsl";
    k4.pMacros[0].Name = "OCCLUSION";
    k4.pMacros[0].Definition = 0;
    k4.pMacros[1].Name = 0;
    k4.pMacros[1].Definition = 0;
    memset(&k4.pMacros[2].Name, 0, BSSHADER_MACRO_TAIL(2, Name));
    BSShader::MakePath(k4.pFilename, ptempFName);
    sprintf(pcacheFName
, "SKYOCC.vso");
    spSkyOcclusionVertexShader = CompileVertexShaderHLSL(ptempFName, k4.pMacros, GetVertexShaderProfile(), pcacheFName
, 0, 0);
    k5.pFilename = "sky\\v\\sky.v.hlsl";
    k5.pMacros[0].Name = "TEX";
    k5.pMacros[0].Definition = 0;
    k5.pMacros[1].Name = "CLOUDS";
    k5.pMacros[1].Definition = 0;
    k5.pMacros[2].Name = 0;
    memset(&k5.pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    BSShader::MakePath(k5.pFilename, ptempFName);
    sprintf(pcacheFName
, "SKYCLOUDS.vso");
    spSkyCloudsVertexShader = CompileVertexShaderHLSL(ptempFName, k5.pMacros, GetVertexShaderProfile(), pcacheFName
, 0, 0);
    k6.pFilename = "sky\\v\\sky.v.hlsl";
    k6.pMacros[0].Name = "HORIZFADE";
    k6.pMacros[0].Definition = 0;
    k6.pMacros[1].Name = "TEX";
    k6.pMacros[1].Definition = 0;
    k6.pMacros[2].Name = "CLOUDS";
    k6.pMacros[2].Definition = 0;
    k6.pMacros[3].Name = 0;
    memset(&k6.pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    BSShader::MakePath(k5.pFilename, ptempFName);  // sic: previous tshader (same filename literal)
    sprintf(pcacheFName
, "SKYCLOUDSFADE.vso");
    spSkyCloudsFadeVertexShader = CompileVertexShaderHLSL(ptempFName, k6.pMacros, GetVertexShaderProfile(), pcacheFName
, 0, 0);
    k7.pFilename = "sky\\p\\sky.p.hlsl";
    k7.pMacros[0].Name = 0;
    k7.pMacros[0].Definition = 0;
    k7.pMacros[1].Name = 0;
    memset(&k7.pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    BSShader::MakePath(k7.pFilename, ptempFName);
    sprintf(pcacheFName
, "SKY.pso");
    spSkyPixelShader = CompilePixelShaderHLSL(ptempFName, k7.pMacros, GetPixelShaderProfile(0), pcacheFName
, 0, 0);
    k8.pFilename = "sky\\p\\sky.p.hlsl";
    k8.pMacros[0].Name = "TEX";
    k8.pMacros[0].Definition = 0;
    k8.pMacros[1].Name = 0;
    k8.pMacros[1].Definition = 0;
    memset(&k8.pMacros[2].Name, 0, BSSHADER_MACRO_TAIL(2, Name));
    BSShader::MakePath(k8.pFilename, ptempFName);
    sprintf(pcacheFName
, "SKYTEX.pso");
    spSkyTexPixelShader = CompilePixelShaderHLSL(ptempFName, k8.pMacros, GetPixelShaderProfile(0), pcacheFName
, 0, 0);
    k9.pFilename = "sky\\p\\sky.p.hlsl";
    k9.pMacros[0].Name = "HORIZFADE";
    k9.pMacros[0].Definition = 0;
    k9.pMacros[1].Name = "TEX";
    k9.pMacros[1].Definition = 0;
    k9.pMacros[2].Name = 0;
    k9.pMacros[2].Definition = 0;
    memset(&k9.pMacros[3].Name, 0, BSSHADER_MACRO_TAIL(3, Name));
    BSShader::MakePath(k8.pFilename, ptempFName);  // sic: previous tshader (same filename literal)
    sprintf(pcacheFName
, "SKYTEXFADE.pso");
    spSkyTexFadePixelShader = CompilePixelShaderHLSL(ptempFName, k9.pMacros, GetPixelShaderProfile(0), pcacheFName
, 0, 0);
    _gcvt(SkyShader::fSunBrightness, 12, szFloat);
    k10.pFilename = "sky\\p\\sky.p.hlsl";
    k10.pMacros[0].Name = "OCCLUSION";
    k10.pMacros[0].Definition = 0;
    k10.pMacros[1].Name = 0;
    memset(&k10.pMacros[1].Definition, 0, BSSHADER_MACRO_TAIL(1, Definition));
    BSShader::MakePath(k10.pFilename, ptempFName);
    sprintf(pcacheFName
, "SKYSUNOCCL.pso");
    spSkySunOcclusionPixelShader = CompilePixelShaderHLSL(ptempFName, k10.pMacros, GetPixelShaderProfile(0), pcacheFName
, 0, 0);
    k11.pFilename = "sky\\p\\sky.p.hlsl";
    k11.pMacros[0].Name = "HORIZFADE";
    k11.pMacros[0].Definition = 0;
    k11.pMacros[1].Name = 0;
    k11.pMacros[1].Definition = 0;
    memset(&k11.pMacros[2].Name, 0, BSSHADER_MACRO_TAIL(2, Name));
    BSShader::MakePath(k11.pFilename, ptempFName);
    sprintf(pcacheFName
, "SKYSHORIZFADE.pso");
    spSkyHorizFadePixelShader = CompilePixelShaderHLSL(ptempFName, k11.pMacros, GetPixelShaderProfile(0), pcacheFName
, 0, 0);
    k12.pFilename = "sky\\v\\sky.v.hlsl";
    k12.pMacros[0].Name = "DEPTH_VALUE";
    k12.pMacros[0].Definition = "0.999999";
    k12.pMacros[1].Name = "SI";
    k12.pMacros[1].Definition = 0;
    k12.pMacros[2].Name = 0;
    memset(&k12.pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    BSShader::MakePath(k12.pFilename, ptempFName);
    sprintf(pcacheFName
, "SKYFAR.vso");
    spSkyFarVertexShader = CompileVertexShaderHLSL(ptempFName, k12.pMacros, GetVertexShaderProfile(), pcacheFName
, 0, 0);
    k13.pFilename = "sky\\v\\sky.v.hlsl";
    k13.pMacros[0].Name = "DEPTH_VALUE";
    k13.pMacros[0].Definition = "0.999999";
    k13.pMacros[1].Name = "SI";
    k13.pMacros[1].Definition = 0;
    k13.pMacros[2].Name = "SI_CLOUDS";
    k13.pMacros[2].Definition = "";
    k13.pMacros[3].Name = 0;
    memset(&k13.pMacros[3].Definition, 0, BSSHADER_MACRO_TAIL(3, Definition));
    BSShader::MakePath(k13.pFilename, ptempFName);
    sprintf(pcacheFName
, "SKYCLOUDSI.vso");
    spSkyCloudsSIVertexShader = CompileVertexShaderHLSL(ptempFName, k13.pMacros, GetVertexShaderProfile(), pcacheFName
, 0, 0);
    k14.pFilename = "sky\\v\\sky_quad.v.hlsl";
    k14.pMacros[0].Name = "SI";
    k14.pMacros[0].Definition = 0;
    k14.pMacros[1].Name = 0;
    k14.pMacros[1].Definition = 0;
    memset(&k14.pMacros[2].Name, 0, BSSHADER_MACRO_TAIL(2, Name));
    BSShader::MakePath(k14.pFilename, ptempFName);
    sprintf(pcacheFName
, "SKYQUADSI.vso");
    spSkyQuadSIVertexShader = CompileVertexShaderHLSL(ptempFName, k14.pMacros, GetVertexShaderProfile(), pcacheFName
, 0, 0);
    _gcvt(SkyShader::fSkyBrightness, 12, szFloat);
    k15.pFilename = "sky\\p\\sky.p.hlsl";
    k15.pMacros[0].Name = "SI";
    k15.pMacros[0].Definition = szFloat;
    k15.pMacros[1].Name = 0;
    k15.pMacros[1].Definition = 0;
    memset(&k15.pMacros[2].Name, 0, BSSHADER_MACRO_TAIL(2, Name));
    BSShader::MakePath(k15.pFilename, ptempFName);
    sprintf(pcacheFName
, "SKYSI.pso");
    spSkySIPixelShader = CompilePixelShaderHLSL(ptempFName, k15.pMacros, GetPixelShaderProfile(0), pcacheFName
, 0, 0);
    _gcvt(SkyShader::fSunBrightness, 12, szFloat);
    k16.pFilename = "sky\\p\\sky.p.hlsl";
    k16.pMacros[0].Name = "SI";
    k16.pMacros[0].Definition = szFloat;
    k16.pMacros[1].Name = "SI_SUN";
    k16.pMacros[1].Definition = 0;
    k16.pMacros[2].Name = 0;
    memset(&k16.pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    BSShader::MakePath(k16.pFilename, ptempFName);
    sprintf(pcacheFName
, "SKYSISUN.pso");
    spSkySISunPixelShader = CompilePixelShaderHLSL(ptempFName, k16.pMacros, GetPixelShaderProfile(0), pcacheFName
, 0, 0);
    k17.pFilename = "sky\\p\\sky.p.hlsl";
    k17.pMacros[0].Name = "SI";
    k17.pMacros[0].Definition = 0;
    k17.pMacros[1].Name = "SI_CLOUDS";
    k17.pMacros[1].Definition = 0;
    k17.pMacros[2].Name = 0;
    memset(&k17.pMacros[2].Definition, 0, BSSHADER_MACRO_TAIL(2, Definition));
    BSShader::MakePath(k17.pFilename, ptempFName);
    sprintf(pcacheFName
, "SKYSICLOUDS.pso");
    spSkySICloudsPixelShader = CompilePixelShaderHLSL(ptempFName, k17.pMacros, GetPixelShaderProfile(0), pcacheFName
, 0, 0);
}

// Builds the sky passes.
// Name & locals src: FNV PDB.
// FUNCTION PC1.2.1 0x007BC1B0 XB1.2.1 0x826D8378 PC1.2 0x007CAD60 PC1.1 0x008566E0 PC1.0 0x00854410 XB1.0 ?.
bool SkyShader::LoadStagesAndPasses()
{
    NiPointer<NiD3DTextureStage> spStage;
    if (spPass[0] == 0)
    {
        spPass[0] = NiD3DPass::CreateNewPass();
        NiPointer<NiD3DTextureStage> spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spPass[0]->SetStage(spPass[0]->m_uiCurrentStage, spStage);
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 1, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spPass[0]->SetStage(spPass[0]->m_uiCurrentStage, spStage);
        spPass[0]->SetRenderState(D3DRS_ZENABLE, 1, false);
        spPass[0]->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
        spPass[0]->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
        spPass[0]->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
        spPass[0]->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
        spPass[0]->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
        spPass[0]->SetRenderState(D3DRS_STENCILENABLE, 0, false);
        spPass[0]->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
        spPass[0]->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
    }
    spPass[0]->m_spVertexShader = (NiD3DVertexShader*)(NiRefObject*)spSkyVertexShader;
    if (spPassAC == 0)
    {
        spPassAC = NiD3DPass::CreateNewPass();
        NiPointer<NiD3DTextureStage> spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spPassAC->AppendStage(spStage);
        spPassAC->SetRenderState(D3DRS_ZENABLE, 0, false);
        spPassAC->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
        spPassAC->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
        spPassAC->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA, false);
        spPassAC->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
        spPassAC->SetRenderState(D3DRS_STENCILENABLE, 0, false);
        spPassAC->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
        spPassAC->SetRenderState(D3DRS_COLORWRITEENABLE, 7, false);
    }
    spPassAC->m_spVertexShader = (NiD3DVertexShader*)spSkyTexVertexShader;
    spPassAC->m_spPixelShader = (NiD3DPixelShader*)spSkyTexPixelShader;
    if (!(NiD3DPass*)spPassB4)
    {
        spPassB4 = NiD3DPass::CreateNewPass();
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spPassB4->SetStage(spPassB4->m_uiCurrentStage, spStage);
        spPassB4->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
        spPassB4->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
        spPassB4->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
        spPassB4->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
        spPassB4->SetRenderState(D3DRS_ZENABLE, 1, false);
        spPassB4->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
        spPassB4->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
        spPassB4->SetRenderState(D3DRS_COLORWRITEENABLE, 0, false);
    }
    spPassB4->m_spVertexShader = (NiD3DVertexShader*)spSkyOcclusionVertexShader;
    spPassB4->m_spPixelShader = (NiD3DPixelShader*)spSkySunOcclusionPixelShader;
    if (!(NiD3DPass*)spPassB8)
    {
        spPassB8 = NiD3DPass::CreateNewPass();
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spPassB8->SetStage(spPassB8->m_uiCurrentStage, spStage);
        spPassB8->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
        spPassB8->SetRenderState(D3DRS_ALPHABLENDENABLE, 0, false);
        spPassB8->SetRenderState(D3DRS_ZENABLE, 1, false);
        spPassB8->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
        spPassB8->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
        spPassB8->SetRenderState(D3DRS_COLORWRITEENABLE, 8, false);
    }
    spPassB8->m_spVertexShader = (NiD3DVertexShader*)spSkyQuadSIVertexShader;
    spPassB8->m_spPixelShader = (NiD3DPixelShader*)spSkySIPixelShader;
    if (!(NiD3DPass*)spPassBC)
    {
        spPassBC = NiD3DPass::CreateNewPass();
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spPassBC->AppendStage(spStage);
        spPassBC->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
        spPassBC->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE, false);
        spPassBC->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE, false);
        spPassBC->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
        spPassBC->SetRenderState(D3DRS_ZENABLE, 1, false);
        spPassBC->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
        spPassBC->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
        spPassBC->SetRenderState(D3DRS_COLORWRITEENABLE, 8, false);
    }
    spPassBC->m_spVertexShader = (NiD3DVertexShader*)(NiRefObject*)spSkyFarVertexShader;
    spPassBC->m_spPixelShader = (NiD3DPixelShader*)spSkySISunPixelShader;
    if (!(NiD3DPass*)spPassC0)
    {
        spPassC0 = NiD3DPass::CreateNewPass();
        spStage = NiD3DTextureStage::CreateNewStage();
        BSShader::SetupDefaultStage(spStage, 0, D3DTADDRESS_CLAMP, D3DTEXF_LINEAR);
        spPassC0->SetStage(spPassC0->m_uiCurrentStage, spStage);
#if OBLIVION_VERSION < OBLIVION_1_1_425
        spPassC0->SetRenderState(D3DRS_ALPHATESTENABLE, 1, false);
#else
        spPassC0->SetRenderState(D3DRS_ALPHATESTENABLE, 0, false);
#endif
        spPassC0->SetRenderState(D3DRS_ALPHABLENDENABLE, 1, false);
        spPassC0->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ZERO, false);
        spPassC0->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA, false);
        spPassC0->SetRenderState(D3DRS_ZENABLE, 1, false);
        spPassC0->SetRenderState(D3DRS_ZWRITEENABLE, 0, false);
        spPassC0->SetRenderState(D3DRS_ZFUNC, BS_ZFUNC_LESSEQUAL, false);
        spPassC0->SetRenderState(D3DRS_COLORWRITEENABLE, 8, false);
    }
    spPassC0->m_spVertexShader = (NiD3DVertexShader*)spSkyCloudsSIVertexShader;
    spPassC0->m_spPixelShader = (NiD3DPixelShader*)spSkySICloudsPixelShader;
    return true;
}

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007BD920 XB1.2.1 0x826D9568 PC1.2 0x007CC4D0 PC1.1 0x00857F30 PC1.0 0x00855C60 XB1.0 ?.
BSShaderManager::SDInfo* SkyShader::CreateShader()
{
    SkyShader* pshader;
    BSShaderManager::SDInfo* pPair = new BSShaderManager::SDInfo;
    pPair->spShaderDecl = NiDX9ShaderDeclaration::Create(((NiD3DRenderer*)BSShaderManager::pRenderer), 3, 1);
    pPair->spShaderDecl->SetEntry(0, 0, 0, 2, 0);
    pPair->spShaderDecl->SetEntry(1, 5, 4, 3, 0);
    pPair->spShaderDecl->SetEntry(2, 7, 5, 1, 0);
    NiObject* pDecl = (NiDX9ShaderDeclaration*)pPair->spShaderDecl;
    if (pDecl)
        pDecl->IsKindOf(&NiObject::ms_RTTI);
    pshader = new SkyShader;
    pshader->Initialize();
    pshader->LoadShaders();
    pshader->LoadStagesAndPasses();
    pshader->CreateConstantMaps();
    pshader->SetShaderDecl((NiD3DShaderDeclaration*)(NiDX9ShaderDeclaration*)pPair->spShaderDecl);
    pPair->spShader = pshader;
    return pPair;
}

// INIT PC1.2.1 0x00A110D0 XB1.2.1 ? PC1.2 0x00A046A0 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B431A8 XB1.2.1 ? PC1.2 0x00B9ECE8 PC1.1 0x00B690FC PC1.0 0x00B4F444 XB1.0 ?. Name src: OR PDB
NiColorA SkyShader::pSkyColor[3];

// INIT PC1.2.1 0x00A11120 XB1.2.1 ? PC1.2 0x00A046F0 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B43178 XB1.2.1 ? PC1.2 0x00B9ECB8 PC1.1 0x00B6913C PC1.0 0x00B4F484 XB1.0 ?. Name src: inferred
NiColorA g_akSkyColors[3];
