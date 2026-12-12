// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/skyshaderproperty.cpp).
#include "BSShader/BSShaderManager.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/SkyShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassShaderProperty.h"

// FUNCTION PC1.2.1 0x007C5440 XB1.2.1 0x826CF1F0 PC1.2 0x007D3E70 PC1.1 0x00863E90 PC1.0 0x00863D60 XB1.0 ?.

// INIT PC1.2.1 0x00A11280 XB1.2.1 ? PC1.2 0x00A04850 PC1.1 0x009EE230 PC1.0 0x009DCBE0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B4335C XB1.2.1 0x82A877CC PC1.2 0x00B9EE9C PC1.1 0x00B69260 PC1.0 0x00B4F5E0 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(SkyShaderProperty, BSShaderProperty);

// FUNCTION PC1.2.1 0x007C5190 XB1.2.1 0x826CF060 PC1.2 0x007D3BB0 PC1.1 0x00863BD0 PC1.0 0x00863AA0 XB1.0 ?.
SkyShaderProperty::SkyShaderProperty()
{
    spBaseMap = 0;
    fBlendValue = 0.0f;
    soType = 8;
    usCloudLayer = 0;
    VertexColor = NiColorA::WHITE;
}

// FUNCTION PC1.2.1 0x007C5270 XB1.2.1 0x826CF128 PC1.2 0x007D3CA0 PC1.1 0x00863CC0 PC1.0 0x00863B90 XB1.0 ?.
SkyShaderProperty::~SkyShaderProperty()
{
    spBaseMap = 0;
    fBlendValue = 0.0f;
    soType = 8;
    usCloudLayer = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007C5340 XB1.2.1 ? PC1.2 0x007D3D70 PC1.1 0x00863D80 PC1.0 0x00863C50 XB1.0 ?.
void SkyShaderProperty::CopyMembers(SkyShaderProperty* pDest, NiCloningProcess& arCloneData)
{
    BSShaderProperty::CopyMembers(pDest, arCloneData);
    pDest->spBaseMap = spBaseMap;
    pDest->fBlendValue = fBlendValue;
    pDest->soType = soType;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C5460 XB1.2.1 0x826CF500 PC1.2 0x007D3E90 PC1.1 0x00863EB0 PC1.0 0x00863D80 XB1.0 ?.
NiObject* SkyShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    SkyShaderProperty* pClone = new SkyShaderProperty;
    CopyMembers(pClone, arCloneData);
    return pClone;
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C53B0 XB1.2.1 0x826CF240 PC1.2 0x007D3DE0 PC1.1 0x00863E00 PC1.0 0x00863CD0 XB1.0 ?.
bool SkyShaderProperty::SetupGeometry(NiGeometry* apGeometry)
{
    if (BSShaderManager::bHDR)
    {
        NiGeometry* pView = (NiGeometry*)apGeometry;
        NiPropertyState* pState = pView->GetPropertyState();
        if (!pState)
        {
            apGeometry->UpdateProperties();
            pState = pView->GetPropertyState();
        }
    }
    return true;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C54E0 XB1.2.1 0x826CF328 PC1.2 0x007D3F10 PC1.1 0x00863F20 PC1.0 0x00863DF0 XB1.0 ?.
BSShaderProperty::RenderPassList* SkyShaderProperty::GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* asCount, bool abUpdateList)
{
    if (!pRenderPassList.GetSize())
    {
        UInt32 uiPass = BSSM_SKYBASEPRE;
        if (soType == 1)
            uiPass = BSSM_SKYBASEPOST;
        if (soType != 4)
        {
            RenderPass* pPass = new RenderPass(apGeom, uiPass, 1, 0, 0);
            pRenderPassList.AddHead(pPass);
        }
        if (!BSShaderManager::bHDR && (soType == 0 || soType == 4 || soType == 3))
        {
            RenderPass* pPass = new RenderPass(apGeom, BSSM_SELFILLUM_SKY, 1, 0, 0);
            pRenderPassList.AddHead(pPass);
        }
    }
    return &pRenderPassList;
}

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C5600 XB1.2.1 0x826CF3B8 PC1.2 0x007D4030 PC1.1 0x00864040 PC1.0 0x00863F10 XB1.0 ?.
void SkyShaderProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    BSShaderProperty::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    apStrings->Add(NiGetViewerString("SOType", (int)soType));
    NiTexture* pTexture = (NiTexture*)(NiRefObject*)spBaseMap;
    const char* pcName = (spBaseMap && pTexture->GetName()) ? pTexture->GetName() : "";
    apStrings->Add(NiGetViewerString("Blend Texture", pcName));
    apStrings->Add(NiGetViewerString("Blend Value", fBlendValue));
}

// Defined in BSShaderProperty.cpp.
extern NiTPointerMap<unsigned long, TallGrassShaderProperty::CachedGrass*> g_kCachedGrassMap;
extern "C" int rand(void);
extern "C" void srand(unsigned int);
// Scatters the grass instances of one cell over the pools, with a random offset and a density scale per instance.
// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007C4F50 XB1.2.1 0x826D6EB8 PC1.2 0x007D3970 PC1.1 0x00863930 PC1.0 0x00863800 XB1.0 ?.
void TallGrassShaderProperty::AddGrass(long alTerrainChunkSeed, UInt32 aiCellX, UInt32 aiCellY, NiNode* apGrassNode, const TallGrassShaderProperty::GrassParam* apGrassParam, const NiPoint3* apPositions, const float* afColors, UInt16 aiNumPositions)
{
    g_iShaderVertexUsed += aiNumPositions;
    UInt32 uiIndex = 0;
    UInt16 usLeft = aiNumPositions;
    while (usLeft > 0)
    {
        TallGrassGroup* pPool = 0;
        UInt16 usAvail = TallGrassShaderProperty::GetGrassGroup(apGrassParam, aiCellX, aiCellY, &pPool, apGrassNode);
        if (!pPool)
            return;
        const NiPoint3* pPos = apPositions + uiIndex;
        for (SInt32 i = 0; i < usAvail && usLeft > 0; i++)
        {
            srand(TallGrassShaderProperty::Hash_2DPosition(*pPos));
            float afRecord[4];
            afRecord[0] = pPos->x;
            afRecord[1] = pPos->y;
            afRecord[2] = pPos->z;
            float fScale = ((1.0f - apGrassParam->fColorRange) + apGrassParam->fColorRange * 0.5 * (float)((double)rand() / 65534.0 - 1.0)) * afColors[uiIndex];
            if (fScale >= 1.0f)
                fScale = 0.99f;
            else if (!(0.0f < fScale))
                fScale = 0.0f;
            float fAngle = (float)((double)rand() / 32767.0 * 2.0 - 1.0);
            fAngle = apGrassParam->fHeightRange * fAngle * 100.0;
            float fWhole = (float)(SInt32)fAngle;
            if (fAngle - fWhole < 0.0)
                fWhole = fWhole - 1.0f;
            afRecord[3] = fWhole + fScale;
            pPool->Add((const UInt32*)afRecord, (UInt32)alTerrainChunkSeed);
            uiIndex++;
            usLeft--;
            pPos++;
        }
        pPool->UpdateGroupBound();
    }
    apGrassNode->UpdateWorldBound();
#ifdef TES4_FPS_UNLOCK
    // The chunk index replaces the per-type chunk list (searched linearly, too slow for far grass).
    TallGrassShaderProperty::IndexAddChunk(apGrassParam->iGrassID, alTerrainChunkSeed, (SInt32)aiCellX, (SInt32)aiCellY);
    return;
#endif
    TallGrassShaderProperty::CachedGrass* pcachedgrass = 0;
    g_kCachedGrassMap.GetAt(apGrassParam->iGrassID, pcachedgrass);
    bool bMissing = true;
    NiTListIterator kPos = pcachedgrass->kTerrainChunkList.GetHeadPos();
    while (kPos)
    {
        if (pcachedgrass->kTerrainChunkList.GetNext(kPos) == alTerrainChunkSeed)
        {
            bMissing = false;
            break;
        }
    }
    if (bMissing)
        pcachedgrass->kTerrainChunkList.AddTail(alTerrainChunkSeed);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00741360 XB1.2.1 ? PC1.2 F0x004195D0 PC1.1 F0x004185F0 PC1.0 F0x00802B80 XB1.0 ?.
SInt32 SkyShaderProperty::GetShaderPropertyType()
{
    return 11;
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x00802890 XB1.2.1 ? PC1.2 F0x00811D80 PC1.1 F0x008BC830 PC1.0 F0x008BC620 XB1.0 ?.
void SkyShaderProperty::SetBaseMap(NiRefObject* apObject)
{
    spBaseMap = apObject;
}
