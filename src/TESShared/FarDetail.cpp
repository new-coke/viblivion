// Full-detail ring of exterior cells past the loaded grid, render only (see FarDetail.h).
#ifdef VIBLIVION
#include "TESShared/FarDetail.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "BSShader/BSShaderManager.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/GridDistant.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESTerrainLODManager.h"
#include "TESShared/TESWorldSpace.h"
#include <stdlib.h>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// [LOD] iFarDetailCells: cells of full detail past each side of the loaded grid (uGridsToLoad); 0, the default, is off.
SettingT<INISettingCollection> iFarDetailCells("iFarDetailCells:LOD", 0);
extern SettingT<INISettingCollection> uGridsToLoad;
// Size of the grid the land shader keeps at full texture detail (ShadowLightShader.cpp).
extern int g_iLoadedGridSize;

namespace
{
#ifdef __SWITCH__
const SInt32 kiMaxCells = 2;   // each step adds a whole shell of loaded cells; the handheld's memory is tight
#else
const SInt32 kiMaxCells = 8;
#endif
// Ring loads let into the exterior cell loader at once; the grid's own pre-loads go first.
const UInt32 kuiMaxQueued = 2;
// Cells attached a frame: each updates its whole scene graph once.
const SInt32 kiAttachesPerFrame = 2;

struct Entry
{
    NiPointer<NiNode> spNode;   // the cell's 3D, as attached; a different Get3D() means the cell was reloaded
    SInt32 iX;
    SInt32 iY;
    UInt32 uiAttachFrame;
    bool abLandCulled[4];       // the land quads' own cull flags, given back on release
    bool bLandHidden;           // land culled while the ring shell it is in is not complete (LOD land shows)
    bool bShown;                // models in: the cell's distant LOD is culled
};

std::unordered_map<UInt32, Entry> s_kEntries;   // by TESWorldSpace::GetKeyForCellCoord
std::unordered_set<UInt32> s_kShown;
NiPointer<NiNode> s_spRoot;
TESWorldSpace* s_pWorld;
SInt32 s_iCenterX = 0x7FFFFFFF;
SInt32 s_iCenterY = 0x7FFFFFFF;
SInt32 s_iCells = -1;
UInt32 s_uiFrame;
bool s_bDistantDirty;   // a shown cell was dropped: the distant LOD grid rebuilds its culled cells
bool s_bRangeSet;       // the LOD land clip rect and land texture grid are widened

UInt32 CellKey(SInt32 aiX, SInt32 aiY)
{
    return (UInt32)TESWorldSpace::GetKeyForCellCoord((SInt16)aiX, (SInt16)aiY);
}

SInt32 GridHalf()
{
    return (SInt32)(uGridsToLoad.uValue.u >> 1);
}

NiAVObject* ChildAt(NiNode* apNode, UInt32 auiIndex)
{
    return (apNode && auiIndex < apNode->GetArrayCount()) ? apNode->GetAt(auiIndex) : 0;
}

// The land node of quad i: the cell's children are the actor and marker nodes, then the four quads (Load3D).
NiAVObject* LandQuad(NiNode* ap3D, UInt32 i)
{
    NiAVObject* pQuad = ChildAt(ap3D, i + 2);
    NiNode* pQuadNode = pQuad ? pQuad->IsNode() : 0;
    return ChildAt(pQuadNode, TESObjectCELL::QNC_LAND);
}

void SetLandHidden(Entry& arEntry, bool abHidden)
{
    arEntry.bLandHidden = abHidden;
    for (UInt32 i = 0; i < 4; i++)
    {
        NiAVObject* pLand = LandQuad(arEntry.spNode, i);
        if (pLand)
            pLand->SetAppCulled(abHidden ? true : arEntry.abLandCulled[i]);
    }
}

// Gives the cell's 3D back as the buffer had it.
void Restore(Entry& arEntry)
{
    NiNode* p3D = arEntry.spNode;
    if (!p3D)
        return;
    if (arEntry.bLandHidden)
        SetLandHidden(arEntry, false);
    NiAVObject* pActors = ChildAt(p3D, TESObjectCELL::CCN_ACTOR);
    if (pActors)
        pActors->SetAppCulled(TESObjectCELL::IsNodeCulled(TESObjectCELL::CCN_ACTOR));
    if (s_spRoot && p3D->GetParent() == s_spRoot)
        s_spRoot->DetachChild(p3D);
}

bool InGrid(SInt32 aiX, SInt32 aiY)
{
    SInt32 iHalf = GridHalf();
    return abs(aiX - tes->GetCurrentGridX()) <= iHalf && abs(aiY - tes->GetCurrentGridY()) <= iHalf;
}

void Release(std::unordered_map<UInt32, Entry>::iterator aIt)
{
    Entry& rEntry = aIt->second;
    Restore(rEntry);
    if (rEntry.bShown)
    {
        s_kShown.erase(aIt->first);
        // Inside the grid the distant LOD grid culls the cell itself.
        if (!InGrid(rEntry.iX, rEntry.iY))
            s_bDistantDirty = true;
    }
    s_kEntries.erase(aIt);
}

// Widens the LOD land clip rect and the full-texture land grid over the complete ring shells.
void ApplyRange(SInt32 aiShells)
{
    g_iLoadedGridSize = uGridsToLoad.uValue.i + 2 * aiShells;
    tagRECT kRect;
    tes->GetLoadedAreaRect(kRect, 0.0f);
    SInt32 iGrow = aiShells << 12;
    kRect.left -= iGrow;
    kRect.bottom -= iGrow;
    kRect.right += iGrow;
    kRect.top += iGrow;
    BSShaderManager::SetLoadedRange(&kRect);
    s_bRangeSet = aiShells > 0;
}

void FlushDistant()
{
    if (!s_bDistantDirty)
        return;
    s_bDistantDirty = false;
    GridDistantArray* pGrid = tes->GetGridDistantArray();
    if (pGrid && !tes->GetInterior() && tes->GetWorldSpace() && TESTerrainLODManager::IsLandLODEnabled())
        pGrid->UpdateDistant3DForWorld(tes->GetWorldSpace());
}

void EnsureRoot()
{
    NiNode* pParent = tes->GetRoot();
    if (!pParent)
        return;
    if (!s_spRoot)
        s_spRoot = new NiNode(0);
    if (s_spRoot->GetParent() != pParent)
    {
        pParent->AttachChild(s_spRoot, true);
        s_spRoot->UpdateProperties();
        s_spRoot->Update(0.0f, false);
    }
}

void Attach(TESObjectCELL* apCell, SInt32 aiX, SInt32 aiY)
{
    // The load builds the land mesh unless the loading menu was up then.
    TESObjectLAND* pLand = apCell->GetLand();
    if (pLand)
        pLand->LoadVertices(true);
    NiNode* p3D = apCell->Get3D();
    if (!p3D)
        return;
    Entry kEntry;
    kEntry.spNode = p3D;
    kEntry.iX = aiX;
    kEntry.iY = aiY;
    kEntry.uiAttachFrame = s_uiFrame;
    kEntry.bLandHidden = false;
    kEntry.bShown = false;
    for (UInt32 i = 0; i < 4; i++)
    {
        NiAVObject* pQuadLand = LandQuad(p3D, i);
        kEntry.abLandCulled[i] = pQuadLand ? pQuadLand->GetAppCulled() : false;
    }
    // The actors there run no AI out here; they would stand frozen.
    NiAVObject* pActors = ChildAt(p3D, TESObjectCELL::CCN_ACTOR);
    if (pActors)
        pActors->SetAppCulled(true);
    s_spRoot->AttachChild(p3D, true);
    // A cell that was in the grid had its unfinished model loads cancelled when it left.
    apCell->QueueReferences();
    p3D->UpdateProperties();
    p3D->Update(0.0f, false);
    s_kEntries[CellKey(aiX, aiY)] = kEntry;
}

// One ring cell: keeps it attached, attaches it once loaded, or queues its load. True when it is attached.
bool VisitCell(TESWorldSpace* apWorld, SInt32 aiX, SInt32 aiY, bool abRefresh, UInt32& arQueued, SInt32& arAttaches)
{
    UInt32 uiKey = CellKey(aiX, aiY);
    TESObjectCELL* pCell = apWorld->GetCellFromCellCoord(aiX, aiY);
    std::unordered_map<UInt32, Entry>::iterator it = s_kEntries.find(uiKey);
    if (it != s_kEntries.end())
    {
        Entry& rEntry = it->second;
        if (pCell && (SInt8)pCell->GetState() == TESObjectCELL::CS_LOADED && pCell->Get3D() == rEntry.spNode
            && rEntry.spNode->GetParent() == s_spRoot)
        {
            if (abRefresh)
                tes->KeepExteriorBuffered(pCell);   // the LRU would drop the ring's oldest loads first
            return true;
        }
        Release(it);   // unloaded, reloaded or taken by the grid
    }
    if (pCell && (SInt8)pCell->GetState() == TESObjectCELL::CS_LOADED && pCell->Get3D()
        && !pExteriorCellLoader->CellIsQueued(aiX, aiY))
    {
        if (arAttaches <= 0)
            return false;
        // To the LRU front: a cell the grid just let go sits at the end, first to be unloaded.
        tes->KeepExteriorBuffered(pCell);
        if ((SInt8)pCell->GetState() != TESObjectCELL::CS_LOADED || !pCell->Get3D())
            return false;
        Attach(pCell, aiX, aiY);
        arAttaches--;
        return true;
    }
    if (arQueued < kuiMaxQueued && !pExteriorCellLoader->CellIsQueued(aiX, aiY)
        && (!pCell || (SInt8)pCell->GetState() == TESObjectCELL::CS_NOTLOADED))
    {
        pExteriorCellLoader->QueueCellLoad(apWorld, aiX, aiY);
        arQueued++;
    }
    return false;
}

// Culls the distant LOD of one attached cell whose models are all in.
void CheckModelsDone(TESWorldSpace* apWorld)
{
    std::vector<UInt32> kPending;
    for (std::unordered_map<UInt32, Entry>::iterator it = s_kEntries.begin(); it != s_kEntries.end(); ++it)
    {
        if (!it->second.bShown && s_uiFrame - it->second.uiAttachFrame > 2)
            kPending.push_back(it->first);
    }
    if (kPending.empty())
        return;
    UInt32 uiKey = kPending[s_uiFrame % kPending.size()];
    Entry& rEntry = s_kEntries[uiKey];
    TESObjectCELL* pCell = apWorld->GetCellFromCellCoord(rEntry.iX, rEntry.iY);
    if (!pCell || pCell->Get3D() != rEntry.spNode || pModelLoader->IsFileQueuedForCell(pCell))
        return;
    rEntry.bShown = true;
    s_kShown.insert(uiKey);
    GridDistantArray* pGrid = tes->GetGridDistantArray();
    if (pGrid)
        pGrid->HideCellLOD(rEntry.iX, rEntry.iY);
}
}

SInt32 FarDetail::QMaxCells()
{
    return kiMaxCells;
}

SInt32 FarDetail::QCells()
{
    SInt32 i = iFarDetailCells.uValue.i;
    return i < 0 ? 0 : (i > kiMaxCells ? kiMaxCells : i);
}

void FarDetail::SetCells(SInt32 aiCells)
{
    iFarDetailCells.uValue.i = aiCells < 0 ? 0 : (aiCells > kiMaxCells ? kiMaxCells : aiCells);
}

bool FarDetail::IsCellShown(SInt32 aiX, SInt32 aiY)
{
    return !s_kShown.empty() && s_kShown.count(CellKey(aiX, aiY)) != 0;
}

void FarDetail::ReleaseCell(TESObjectCELL* apCell)
{
    if (s_kEntries.empty() || !apCell || apCell->GetInterior() || apCell->GetWorldSpace() != s_pWorld)
        return;
    std::unordered_map<UInt32, Entry>::iterator it = s_kEntries.find(CellKey(apCell->GetDataX(), apCell->GetDataY()));
    if (it != s_kEntries.end())
        Release(it);
}

void FarDetail::ReleaseAll()
{
    for (std::unordered_map<UInt32, Entry>::iterator it = s_kEntries.begin(); it != s_kEntries.end(); ++it)
    {
        Restore(it->second);
        if (it->second.bShown)
            s_bDistantDirty = true;
    }
    s_kEntries.clear();
    s_kShown.clear();
    if (s_bRangeSet)
    {
        g_iLoadedGridSize = uGridsToLoad.uValue.i;
        if (tes->GetCurrentGridX() != 0x7FFFFFFF)
            ApplyRange(0);
        s_bRangeSet = false;
    }
    s_iCenterX = s_iCenterY = 0x7FFFFFFF;
}

void FarDetail::Update()
{
    s_uiFrame++;
    TESWorldSpace* pWorld = tes ? tes->GetWorldSpace() : 0;
    SInt32 iCells = QCells();
    if (!tes || tes->GetInterior() || !pWorld || !pExteriorCellLoader || !pModelLoader || !iCells
        || tes->GetCurrentGridX() == 0x7FFFFFFF)
    {
        if (!s_kEntries.empty() || s_bRangeSet)
            ReleaseAll();
        if (tes && !iCells)
            tes->SetExteriorBufferSlots(0);   // back to the INI size: the ring's cells unload
        if (tes && pWorld)
            FlushDistant();
        s_iCells = iCells;
        return;
    }
    if (pWorld != s_pWorld)
    {
        ReleaseAll();
        s_pWorld = pWorld;
    }
    EnsureRoot();
    if (!s_spRoot)
        return;
    SInt32 iHalf = GridHalf();
    SInt32 iCX = tes->GetCurrentGridX();
    SInt32 iCY = tes->GetCurrentGridY();
    bool bMoved = iCX != s_iCenterX || iCY != s_iCenterY || iCells != s_iCells;
    if (bMoved)
    {
        s_iCenterX = iCX;
        s_iCenterY = iCY;
        s_iCells = iCells;
        // Cells out of the ring: the grid took them, or they fell behind.
        for (std::unordered_map<UInt32, Entry>::iterator it = s_kEntries.begin(); it != s_kEntries.end();)
        {
            SInt32 iDX = abs(it->second.iX - iCX);
            SInt32 iDY = abs(it->second.iY - iCY);
            SInt32 iD = iDX > iDY ? iDX : iDY;
            std::unordered_map<UInt32, Entry>::iterator itNext = it;
            ++itNext;
            if (iD <= iHalf || iD > iHalf + iCells)
                Release(it);
            it = itNext;
        }
    }
    // Room for the grid, the ring and a row of pre-loads; grown before the ring's cells go in.
    UInt32 uiSide = uGridsToLoad.uValue.u + 2 * iCells + 2;
    UInt32 uiSlots = uiSide * uiSide;
    if (bMoved && uiSlots > tes->GetExteriorBufferSize())
        tes->SetExteriorBufferSlots(uiSlots);
    // Nearest shell first; a shell counts as complete once every cell of it is attached.
    UInt32 uiQueued = pExteriorCellLoader->QueuedCellCount();
    SInt32 iAttaches = kiAttachesPerFrame;
    SInt32 iShells = 0;
    bool bComplete = true;
    for (SInt32 r = 1; r <= iCells; r++)
    {
        SInt32 d = iHalf + r;
        bool bShell = true;
        for (SInt32 i = -d; i <= d; i++)
        {
            bShell &= VisitCell(pWorld, iCX + i, iCY - d, bMoved, uiQueued, iAttaches);
            bShell &= VisitCell(pWorld, iCX + i, iCY + d, bMoved, uiQueued, iAttaches);
        }
        for (SInt32 i = -d + 1; i <= d - 1; i++)
        {
            bShell &= VisitCell(pWorld, iCX - d, iCY + i, bMoved, uiQueued, iAttaches);
            bShell &= VisitCell(pWorld, iCX + d, iCY + i, bMoved, uiQueued, iAttaches);
        }
        if (bComplete && bShell)
            iShells = r;
        else
            bComplete = false;
    }
    if (bMoved)
        tes->SetExteriorBufferSlots(uiSlots);   // the ring is at the LRU front now, so shrinking drops the rest
    // Full land only in the complete shells, LOD land past them.
    for (std::unordered_map<UInt32, Entry>::iterator it = s_kEntries.begin(); it != s_kEntries.end(); ++it)
    {
        SInt32 iDX = abs(it->second.iX - iCX);
        SInt32 iDY = abs(it->second.iY - iCY);
        bool bHide = (iDX > iDY ? iDX : iDY) - iHalf > iShells;
        if (bHide != it->second.bLandHidden)
            SetLandHidden(it->second, bHide);
    }
    ApplyRange(iShells);
    CheckModelsDone(pWorld);
    FlushDistant();
}
#endif
