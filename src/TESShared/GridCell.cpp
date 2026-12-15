// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/GridCell.cpp).
#include "BSShader/ShadowLightShader.h"
#include "BSHavok/bhkWorld.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderAccumulator.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiFrustum.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStripsData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include <intrin.h>
#include "TESShared/GridCell.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/Renderer.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESWater.h"

// GLOBAL PC1.2.1 0x00B06A28 XB1.2.1 0x82A6E972 PC1.2 0x00B06A28 PC1.1 0x00AC8544 PC1.0 0x00AB2F44 XB1.0 ?. Name src: OR PDB
bool GridCellArray::bRecreateCanopyShadowMaskTexture = true;



// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DC4F0 XB1.2.1 ? PC1.2 0x009DC210 PC1.1 0x009A2C10 PC1.0 0x0099CA50 XB1.0 ?.
// DEST PC1.2.1 0x00A187A0 XB1.2.1 ? PC1.2 0x00A184C0 PC1.1 0x009F0210 PC1.0 0x009DEBC0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06A2C XB1.2.1 0x82A704CC PC1.2 0x00B06A2C PC1.1 0x00AEF1F0 PC1.0 0x00AD84C0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> uGridsToLoad("uGridsToLoad:General", (SInt32)0x00000005);
#ifdef VIBLIVION
// [LOD] iFarDetailCells (port, FarDetail.cpp): cells of full detail past each side of the loaded grid; 0 is off.
SettingT<INISettingCollection> iFarDetailCells("iFarDetailCells:LOD", 0);
#endif

// FUNCTION PC1.2.1 0x00483570 XB1.2.1 0x821ADDA8 PC1.2 0x00483390 PC1.1 0x0047C300 PC1.0 0x0047C440 XB1.0 ?.

// GLOBAL PC1.2.1 0x00B3440C XB1.2.1 ? PC1.2 0x00B3440C PC1.1 0x00AEF1B4 PC1.0 0x00AD8484 XB1.0 ?. Name src: inferred
bool g_bManagedNodesSwitch;

// FUNCTION PC1.2.1 0x00483350 XB1.2.1 0x821ADC90 PC1.2 0x00483170 PC1.1 0x0047B350 PC1.0 0x0047B490 XB1.0 ?.
GridCellArray::GridCellArray()
{
    FixGridsToLoadINISetting();
    iDimension = uGridsToLoad.uValue.u;
    pGridCellA = new GridCell[this->iDimension * this->iDimension];
    memset(pGridCellA, 0, iDimension * iDimension * sizeof(GridCell));
    NiPoint3 kZero;
    kZero.x = 0.0f;
    kZero.y = 0.0f;
    kZero.z = 0.0f;
    WorldCenter = kZero;
    GridCellArray::SetRecreateCanopyShadowMaskTexture(true);
    spTexRendered = 0;
    bLandAttached = false;
}

// Clamps uGridsToLoad to an odd count of at least 5.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00483320 XB1.2.1 ? PC1.2 0x00483140 PC1.1 0x0047B330 PC1.0 0x0047B470 XB1.0 ?.
void GridCellArray::FixGridsToLoadINISetting()
{
    if (uGridsToLoad.uValue.u < 5)
        uGridsToLoad.uValue.u = 5;
    else if (!(uGridsToLoad.uValue.u & 1))
        uGridsToLoad.uValue.u++;
}

// Shader accumulator manager, only the call made here.

// Slot of the loaded cell at a grid position.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00482150 XB1.2.1 ? PC1.2 0x00481F70 PC1.1 0x0047ACD0 PC1.0 0x0047AE10 XB1.0 ?.
GridCell* GridCellArray::Get(UInt32 aiX, UInt32 aiY)
{
    return &pGridCellA[iDimension * aiX + aiY];
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00482170 XB1.2.1 ? PC1.2 0x00481F90 PC1.1 0x0047ACF0 PC1.0 0x0047AE30 XB1.0 ?.
void GridCellArray::Set(UInt32 aiX, UInt32 aiY, TESObjectCELL* apCell)
{
    if (apCell)
    {
        GridCell* pgridcell = &pGridCellA[iDimension * aiX + aiY];
        pgridcell->pCell = apCell;
        pgridcell->pWater->UpdateFromCell(apCell);
    }
    else
    {
        ClearItem(aiX, aiY);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004821B0 XB1.2.1 ? PC1.2 0x00481FD0 PC1.1 0x0047AD30 PC1.0 0x0047AE70 XB1.0 ?.
bool GridCellArray::GetAttached(UInt32 aiX, UInt32 aiY)
{
    GridCell* pgridcell = Get(aiX, aiY);
    if (pgridcell->pCell)
        return pgridcell->pCell->GetState() == 6;
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00482080 XB1.2.1 0x821ADF20 PC1.2 0x00481EA0 PC1.1 0x0047AD60 PC1.0 0x0047AEA0 XB1.0 ?.
void GridCellArray::Init()
{
    GridArray::Init();
    TESObjectCELL::InitStatics();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004821E0 XB1.2.1 0x821ADFB0 PC1.2 0x00482000 PC1.1 0x0047AD70 PC1.0 0x0047AEB0 XB1.0 ?.
inline void GridCellArray::KillAll()
{
    GridArray::KillAll();
    bool ucKill = pDataHandler->GetClearingData();
    if (ucKill)
        TESObjectCELL::KillStatics();
}

// FUNCTION PC1.2.1 0x00483460 XB1.2.1 0x821ADE08 PC1.2 0x00483280 PC1.1 0x0047B450 PC1.0 0x0047B590 XB1.0 ?.
GridCellArray::~GridCellArray()
{
    KillAll();
    ClearCanopyShadowMaskTexture();
    for (UInt32 x = 0; x < iDimension; x++)
    {
        for (UInt32 y = 0; y < iDimension; y++)
        {
            GridCell* pSlot = &pGridCellA[GetDimension() * x + y];
            delete pSlot->pWater;
            pSlot->pWater = 0;
        }
    }
    delete pGridCellA;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00482090 XB1.2.1 0x821AE020 PC1.2 0x00481EB0 PC1.1 0x0047AD90 PC1.0 0x0047AED0 XB1.0 ?.
bool GridCellArray::SetCenter(SInt32 aiX, SInt32 aiY)
{
    bool bResult = false;
    if (GridArray::SetCenter(aiX, aiY))
    {
        WorldCenter.x = (float)(aiX << 12);
        this->WorldCenter.y = (float)(aiY << 12);
        WorldCenter.z = 0.0f;
        TESObjectCELL::MoveExteriorWorld(WorldCenter);
        bLandAttached = bResult;
        bResult = true;
    }
    return bResult;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00482200 XB1.2.1 0x821AE0E8 PC1.2 0x00482020 PC1.1 0x0047ADF0 PC1.0 0x0047AF30 XB1.0 ?.
void GridCellArray::Detach(UInt32 aiX, UInt32 aiY)
{
    GridCell* pgridcell = &pGridCellA[iDimension * aiX + aiY];
    if (pgridcell->pCell)
    {
        pgridcell->pCell->Detach();
        ClearItem(aiX, aiY);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00482240 XB1.2.1 0x821AE148 PC1.2 0x00482060 PC1.1 0x0047AE30 PC1.0 0x0047AF70 XB1.0 ?.
void GridCellArray::ClearItem(UInt32 aiX, UInt32 aiY)
{
    pGridCellA[iDimension * aiX + aiY].pCell = 0;
    bLandAttached = false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00482260 XB1.2.1 0x821AE170 PC1.2 0x00482080 PC1.1 0x0047AE50 PC1.0 0x0047AF90 XB1.0 ?.
void GridCellArray::MoveItem(UInt32 aiX1, UInt32 aiY1, UInt32 aiX2, UInt32 aiY2)
{
    GridCell* pSource = &pGridCellA[iDimension * aiX1 + aiY1];
    if (pSource)
        pGridCellA[this->iDimension * aiX2 + aiY2].pCell = pSource->pCell;
    else
        ClearItem(aiX2, aiY2);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004822A0 XB1.2.1 0x821AE1C8 PC1.2 0x004820C0 PC1.1 0x0047AE90 PC1.0 0x0047AFD0 XB1.0 ?.
void GridCellArray::SwapItem(UInt32 aiX1, UInt32 aiY1, UInt32 aiX2, UInt32 aiY2)
{
    TESObjectCELL* pTemp = pGridCellA[iDimension * aiX1 + aiY1].pCell;
    GridCell* pgc = &pGridCellA[this->iDimension * aiX2 + aiY2];
    if (pgc)
        pGridCellA[iDimension * aiX1 + aiY1].pCell = pgc->pCell;
    else
        ClearItem(aiX1, aiY1);
    pGridCellA[iDimension * aiX2 + aiY2].pCell = pTemp;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00482310 XB1.2.1 0x821AE268 PC1.2 0x00482130 PC1.1 0x0047AF00 PC1.0 0x0047B040 XB1.0 ?.
void GridCellArray::AttachAllLand3D()
{
    if (bLandAttached)
        return;
    UInt32 idim = iDimension;
    for (UInt32 ix = 0; ix < idim; ++ix)
    {
        for (UInt32 iy = 0; iy < idim; ++iy)
        {
            GridCell* pgc = &pGridCellA[this->iDimension * ix + iy];
            if (pgc && pgc->pCell)
            {
                pgc->pCell->GetLand()->Attach3D();
                pgc->pCell->SetupMopp();
            }
        }
    }
    ((TESWaterSystem*)tes->GetWaterSystem())->UpdateWaterDepth();
    this->bLandAttached = true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00482390 XB1.2.1 ? PC1.2 0x004821B0 PC1.1 0x0047AF80 PC1.0 0x0047B0C0 XB1.0 ?.
void GridCellArray::AttachToWorld(NiNode* apRoot, UInt32 aiX, UInt32 aiY)
{
    GridCell* pgridcell = &pGridCellA[iDimension * aiX + aiY];
    if (pgridcell->pCell)
    {
        pgridcell->pCell->AttachToWorld(apRoot);
        pgridcell->pWater->UpdateFromCell(pgridcell->pCell);
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004823D0 XB1.2.1 0x821AE310 PC1.2 0x004821F0 PC1.1 0x0047AFC0 PC1.0 0x0047B100 XB1.0 ?.
void GridCellArray::UpdateManagedNodes(float afTime)
{
    TESObjectCELL::UpdateExteriorWorld(afTime);
    UInt32 idim = iDimension; UInt32 idimedge = idim - 1;
    g_bManagedNodesSwitch = !g_bManagedNodesSwitch;
    for (UInt32 x = 0; x < idim; x++)
    {
        for (UInt32 y = 0; y < idim; y++)
        {
            bool bupdate = true;
            if (x == 0 || y == 0 || x == idimedge || y == idimedge)
            {
                if ((x ^ y) & 1)
                    bupdate = false;
                if (g_bManagedNodesSwitch)
                    bupdate = !bupdate;
            }
            if (!bupdate)
                continue;
            GridCell* pItem = &pGridCellA[this->iDimension * x + y];
            if (pItem->pCell)
                pItem->pCell->UpdateManagedNodes(afTime);
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00482470 XB1.2.1 ? PC1.2 0x00482290 PC1.1 0x0047B060 PC1.0 0x0047B1A0 XB1.0 ?.
void GridCellArray::RunAnimations()
{
    for (UInt32 x = 0; x < iDimension; x++)
    {
        for (UInt32 y = 0; y < this->iDimension; y++)
        {
            GridCell* pItem = &pGridCellA[iDimension * x + y];
            if (pItem->pCell)
                pItem->pCell->RunAnimations();
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004824C0 XB1.2.1 0x8215FE10 PC1.2 0x004822E0 PC1.1 0x0047B0A0 PC1.0 0x0047B1E0 XB1.0 ?.
void GridCellArray::ShowLandBorders(bool abShow)
{
    for (UInt32 x = 0; x < iDimension; x++)
    {
        for (UInt32 y = 0; y < this->iDimension; y++)
        {
            GridCell* pSlot = &pGridCellA[iDimension * x + y];
            if (pSlot->pCell && pSlot->pCell->GetAttached())
            {
                TESObjectLAND* pland = pSlot->pCell->GetLand();
                if (pland)
                    pland->DrawLandBorder(abShow);
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00482600 XB1.2.1 ? PC1.2 0x00482420 PC1.1 0x0047B240 PC1.0 0x0047B380 XB1.0 ?.
void GridCellArray::ToggleCollisionGeometry()
{
    bhkWorld* pw = TESObjectCELL::ExteriorWorld();
    if (pw)
    {
        bool btd = !pw->bDebugDisplay;
        for (UInt32 x = 0; x < iDimension; x++)
        {
            for (UInt32 y = 0; y < this->iDimension; y++)
            {
                GridCell* pItem = &pGridCellA[iDimension * x + y];
                if (pItem->pCell && pItem->pCell->GetAttached())
                    pItem->pCell->SetActorCollisionGeometry(btd);
            }
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00482670 XB1.2.1 0x821AE430 PC1.2 0x00482490 PC1.1 0x0047B2B0 PC1.0 0x0047B3F0 XB1.0 ?.
void GridCellArray::ClearCanopyShadowMaskTexture()
{
    if (spTexRendered)
    {
        g_spCanopyShadowMaskTexture = 0;
        BSShaderManager::pTextureManager->ReturnRenderedTexture(this->spTexRendered);
        spTexRendered = 0;
        GridCellArray::SetRecreateCanopyShadowMaskTexture(true);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00482530 XB1.2.1 ? PC1.2 0x00482350 PC1.1 0x0047B100 PC1.0 0x0047B240 XB1.0 ?.
void GridCellArray::ClearItemForCell(TESObjectCELL* apCell)
{
    for (UInt32 ix = 0; ix < iDimension; ix++)
    {
        for (UInt32 iy = 0; iy < this->iDimension; iy++)
        {
            if (pGridCellA[iDimension * ix + iy].pCell == apCell)
                ClearItem(ix, iy);
        }
    }
}


// Origin and size of the canopy shadow mask in world units.
// Canopy shadow texture used by the shaders.

void NiDrawScene(NiCamera* pkCamera, NiAVObject* pkScene, NiCullingProcess& kCuller, NiVisibleArray* pkVisibleSet);

// Rebuilds the canopy shadow mask of the loaded grid when the canopy shadow pass is on. It lays a unit quad per
// loaded cell, textured with the cell's canopy mask (unlocked first) or the shared noise texture, and renders them
// from above with an orthographic camera into the grid's rendered texture, which becomes the canopy texture. When
// every cell uses the noise texture that texture is used directly, and when no cell has a mask the shadows are off.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004826F0 XB1.2.1 0x821AE4C0 PC1.2 0x00482510 PC1.1 0x0047B560 PC1.0 0x0047B6A0 XB1.0 ?.
void GridCellArray::RecreateCanopyShadowMaskTexture()
{
    NiPointer<NiTexturingProperty> sptexprop;
    NiPointer<NiNode> spnodeCamera;
    NiPointer<NiNode> spnodeScene;
    NiPointer<NiTriStrips> spgeom;
    NiPointer<NiTriStripsData> spgeomdata;
    NiPointer<NiCamera> spcamera;
    NiFrustum frust(false);
    NiPointer<NiDirectionalLight> splight;
    NiColorA oldcolor;
    UInt32 idim = this->iDimension;
    bool ballfull = true;
    bool ballempty = true;
    GridCellArray::SetRecreateCanopyShadowMaskTexture(false);
    if (!Renderer::QDoCanopyShadowPass())
        return;
    float fSize = (float)(this->iDimension << 12);
    float fBase = 2048.0f - fSize * 0.5f;
    float fOriginX = fBase + WorldCenter.x;
    float fOriginY = fBase + this->WorldCenter.y;
    BSShaderManager::iEnabledPasses |= 0x20;
    ShadowLightShader::ShadowProjData.x = fOriginX;
    ShadowLightShader::ShadowProjData.y = fOriginY;
    ShadowLightShader::ShadowProjData.w = fSize;
    if (!idim || !((NiRenderer*)Renderer::GetNIRenderer()))
    {
        BSShaderManager::iEnabledPasses &= ~0x20;
        g_spCanopyShadowMaskTexture = 0;
        return;
    }
    float fExtent = (float)idim * 0.5f;
    float fStart = fExtent * -1.0f;
    NiPoint3 ptmin;
    ptmin.x = fStart;
    ptmin.y = fStart;
    ptmin.z = 0.0f;
    spnodeCamera = new NiNode(0);
    NiPoint3* pcoords = NiAlloc(NiPoint3, 4);
    pcoords[0] = NiPoint3(0.0f, 0.0f, 0.0f);
    pcoords[1] = NiPoint3(1.0f, 0.0f, 0.0f);
    pcoords[2] = NiPoint3(1.0f, 1.0f, 0.0f);
    pcoords[3] = NiPoint3(0.0f, 1.0f, 0.0f);
    NiPoint3* pnormals = NiAlloc(NiPoint3, 4);
    pnormals[0] = pnormals[1] = pnormals[2] = pnormals[3] = NiPoint3::UNIT_Z;
    NiPoint2* ptexcoords = NiAlloc(NiPoint2, 4);
    ptexcoords[0] = NiPoint2(0.0f, 0.0f);
    ptexcoords[1] = NiPoint2(1.0f, 0.0f);
    ptexcoords[2] = NiPoint2(1.0f, 1.0f);
    ptexcoords[3] = NiPoint2(0.0f, 1.0f);
    UInt16* pconn = NiAlloc(UInt16, 4);
    pconn[0] = 1;
    pconn[1] = 0;
    pconn[2] = 2;
    pconn[3] = 3;
    UInt16* pconnlen = NiAlloc(UInt16, 1);
    pconnlen[0] = 4;
    spgeomdata = new NiTriStripsData(4, pcoords, pnormals, 0, ptexcoords, 1, NiGeometryData::NBT_METHOD_NONE, 2, 1,
        pconnlen, pconn);
    for (UInt32 y = 0; y < idim; y++)
    {
        for (UInt32 x = 0; x < idim; x++)
        {
            sptexprop = 0;
            TESObjectCELL* pcell = Get(y, x)->pCell;
            if (pcell)
            {
                NiRenderedTexture* ptexCell;
                _D3DLOCKED_RECT* prect;
                SInt32 estate = pcell->GetCanopyShadowMask(ptexCell, prect);
                if (ptexCell && prect && prect->pBits)
                {
                    ((rhi::Texture*)((NiDX9TextureData*)ptexCell->GetRendererData())->GetD3DTexture())
                        ->UnlockRect(0);
                    prect->pBits = 0;
                }
                if (estate == 1 && ptexCell)
                {
                    
                    {
                        sptexprop = new NiTexturingProperty;
                        sptexprop->SetBaseTexture(ptexCell);
                        sptexprop->SetBaseClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);
                        ballfull = false;
                        ballempty = false;
                    }
                }
                else if (estate == 2)
                {
                    sptexprop = TESRegionDataLandscape::GetDefaultFullMaskTextureProp();
                    ballempty = false;
                }
            }
            if (!sptexprop)
                ballfull = false;
            else
            {
                spgeom = new NiTriStrips(spgeomdata);
                spgeom->SetTranslate(ptmin);
                spgeom->AttachProperty(sptexprop);
                spnodeCamera->AttachChild(spgeom, true);
            }
            ptmin.y += 1.0f;
        }
        ptmin.x = 1.0f + ptmin.x;
        ptmin.y = fStart;
    }
    if (ballfull)
    {
        NiTexturingProperty::Map* pBase = TESRegionDataLandscape::GetDefaultFullMaskTextureProp()->GetBaseMap();
        SetGlobalCanopyShadowMaskTexture(pBase ? pBase->GetTexture() : 0);
        return;
    }
    if (ballempty)
    {
        BSShaderManager::iEnabledPasses &= ~0x20;
        g_spCanopyShadowMaskTexture = 0;
        return;
    }
    spnodeScene = new NiNode(0);
    spcamera = new NiCamera;
    spnodeScene->AttachChild(spcamera, true);
    spnodeScene->SetTranslate(0.0f, 0.0f, 1.0f);
    spnodeScene->Update(0.0f, true);
    spcamera->LookAtWorldPoint(NiPoint3::ZERO, NiPoint3::UNIT_Y);
    spcamera->Update(0.0f, true);
    spnodeScene->Update(0.0f, true);
    frust.m_bOrtho = true;
    frust.m_fBottom = frust.m_fLeft = fStart;
    frust.m_fTop = frust.m_fRight = fExtent;
    frust.m_fNear = 1.0f;
    frust.m_fFar = 2.0f;
    spcamera->SetViewFrustum(frust);
    splight = new NiDirectionalLight;
    splight->SetAmbientColor(NiColor::WHITE);
    splight->SetDiffuseColor(NiColor::WHITE);
    spnodeCamera->AttachEffect(splight);
    NiMaterialProperty* pprop = new NiMaterialProperty;
    pprop->SetAmbientColor(NiColor::WHITE);
    pprop->SetDiffuseColor(NiColor::WHITE);
    pprop->SetEmittance(NiColor::WHITE);
    spnodeCamera->AttachProperty(pprop);
    NiVertexColorProperty* pVertexColor = new NiVertexColorProperty;
    pVertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
    pVertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    spnodeCamera->AttachProperty(pVertexColor);
    NiStencilProperty* pStencil = new NiStencilProperty;
    pStencil->SetDrawMode(NiStencilProperty::DRAW_BOTH);
    spnodeCamera->AttachProperty(pStencil);
    if (!spTexRendered)
        this->spTexRendered = BSShaderManager::pTextureManager->BorrowRenderedTexture(NiRenderer::GetRenderer(), BSTextureManager::TEX_TREES_CANOPYSHADOWMASK);
    ((NiRenderer*)Renderer::GetNIRenderer())->GetBackgroundColor(oldcolor);
    ((NiRenderer*)Renderer::GetNIRenderer())->SetBackgroundColor(NiColorA::BLACK);
    spnodeCamera->UpdateEffects();
    spnodeCamera->UpdateProperties();
    spnodeCamera->Update(0.0f, true);
    spnodeScene->Update(0.0f, true);
    spcamera->Update(0.0f, true);
    BSShaderManager::GetAccumulator()->m_bClearZEnabled = false;
    NiCullingProcess culler(0);
    BSRenderedTexture::StartOffscreen(7, spTexRendered->GetRenderTargetGroup());
    NiDrawScene(spcamera, spnodeCamera, culler, 0);
    BSRenderedTexture::StopOffscreen();
    SetGlobalCanopyShadowMaskTexture(spTexRendered->GetTexture());
    BSShaderManager::GetAccumulator()->m_bClearZEnabled = true;
    ((NiRenderer*)Renderer::GetNIRenderer())->SetBackgroundColor(oldcolor);
    }
