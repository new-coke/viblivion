// Full-detail ring of exterior cells past the loaded grid, render only (see FarDetail.h).
#ifdef VIBLIVION
#include "FarDetail.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "BSShader/BSShaderManager.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/GridDistant.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiBSLODNode.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TES.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESTerrainLODManager.h"
#include "TESShared/TESWorldSpace.h"
#include <math.h>
#include <stdlib.h>
#include <unordered_map>
#include <unordered_set>
#include <vector>

// [LOD] iFarDetailCells (GridCell.cpp): cells of full detail past each side of the loaded grid; 0, the default, is off.
extern SettingT<INISettingCollection> iFarDetailCells;
extern SettingT<INISettingCollection> uGridsToLoad;

namespace
{
#ifdef __SWITCH__
const SInt32 kiMaxCells = 2;  // each step adds a whole shell of loaded cells; the handheld's memory is tight
#else
const SInt32 kiMaxCells = 8;
#endif
// Ring loads let into the exterior cell loader at once; the grid's own pre-loads go first.
const UInt32 kuiMaxQueued = 2;
// Cells attached a frame: each updates its whole scene graph once.
const SInt32 kiAttachesPerFrame = 2;
// Frames between checks of which ring cells are in range of their real trees.
const UInt32 kuiTreeCheckFrames = 10;
// A cell leaves tree range this much past where it entered, so it does not flip at the edge.
const float kfTreeHysteresis = 1024.0f;

struct Entry
{
    NiPointer<NiNode> spNode;  // the cell's 3D, as attached; a different Get3D() means the cell was reloaded
    SInt32 iX;
    SInt32 iY;
    UInt32 uiAttachFrame;
    bool bLandCulled[4];  // the land quads' own cull flags, given back on release
    bool bLandHidden;  // land culled while the ring shell it is in is not complete (LOD land shows)
    bool bShown;  // models in: the cell's LOD objects are culled
    bool bTreesShown;  // in tree range: its LOD trees are culled and its real trees draw
    bool bTreesCulled;  // its real trees are culled, the LOD trees stand in
};

// The ring's state lives on the heap from its first use until Shutdown, so no static outlives Gamebryo.
struct State
{
    std::unordered_map<UInt32, Entry> kEntries;  // by TESWorldSpace::GetKeyForCellCoord
    std::unordered_set<UInt32> kShown;  // LOD objects and trees culled
    std::unordered_set<UInt32> kObjectsShown;  // LOD objects culled, LOD trees kept
    NiPointer<NiNode> spRoot;
};
State* s_pState;
TESWorldSpace* s_pWorld;
SInt32 s_iCenterX = 0x7FFFFFFF;
SInt32 s_iCenterY = 0x7FFFFFFF;
SInt32 s_iCells = -1;
UInt32 s_uiFrame;
bool s_bDistantDirty;  // a shown cell was dropped: the distant LOD grid rebuilds its culled cells
bool s_bRangeSet;  // the LOD land clip rect and land texture grid are widened

UInt32 CellKey(SInt32 aiX, SInt32 aiY) { return (UInt32)TESWorldSpace::GetKeyForCellCoord((SInt16)aiX, (SInt16)aiY); }

SInt32 GridHalf() { return (SInt32)(uGridsToLoad.uValue.u >> 1); }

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
            pLand->SetAppCulled(abHidden ? true : arEntry.bLandCulled[i]);
    }
}

// The ring cell's cell, while it still has the 3D the ring attached.
TESObjectCELL* EntryCell(const Entry& arEntry)
{
    TESObjectCELL* pCell = s_pWorld ? s_pWorld->GetCellFromCellCoord(arEntry.iX, arEntry.iY) : 0;
    return (pCell && pCell->Get3D() == arEntry.spNode) ? pCell : 0;
}

// Gives the cell's 3D back as the buffer had it.
void Restore(Entry& arEntry)
{
    NiNode* p3D = arEntry.spNode;
    if (!p3D)
        return;
    if (arEntry.bLandHidden)
        SetLandHidden(arEntry, false);
    if (arEntry.bTreesCulled)
    {
        TESObjectCELL* pCell = EntryCell(arEntry);
        if (pCell)
            pCell->SetTreesCulled(false);
        arEntry.bTreesCulled = false;
    }
    NiAVObject* pActors = ChildAt(p3D, TESObjectCELL::CCN_ACTOR);
    if (pActors)
        pActors->SetAppCulled(TESObjectCELL::IsNodeCulled(TESObjectCELL::CCN_ACTOR));
    if (s_pState->spRoot && p3D->GetParent() == s_pState->spRoot)
        s_pState->spRoot->DetachChild(p3D);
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
        s_pState->kShown.erase(aIt->first);
        s_pState->kObjectsShown.erase(aIt->first);
        // Inside the grid the distant LOD grid culls the cell itself.
        if (!InGrid(rEntry.iX, rEntry.iY))
            s_bDistantDirty = true;
    }
    s_pState->kEntries.erase(aIt);
}

// Widens the LOD land clip rect over the complete ring shells; their land still fades to the LOD land texture.
void ApplyRange(SInt32 aiShells)
{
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
    if (!s_pState->spRoot)
        s_pState->spRoot = new NiNode(0);
    if (s_pState->spRoot->GetParent() != pParent)
    {
        pParent->AttachChild(s_pState->spRoot, true);
        s_pState->spRoot->UpdateProperties();
        s_pState->spRoot->Update(0.0f, false);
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
    kEntry.bTreesShown = false;
    kEntry.bTreesCulled = false;
    for (UInt32 i = 0; i < 4; i++)
    {
        NiAVObject* pQuadLand = LandQuad(p3D, i);
        kEntry.bLandCulled[i] = pQuadLand ? pQuadLand->GetAppCulled() : false;
    }
    // The actors there run no AI out here; they would stand frozen.
    NiAVObject* pActors = ChildAt(p3D, TESObjectCELL::CCN_ACTOR);
    if (pActors)
        pActors->SetAppCulled(true);
    s_pState->spRoot->AttachChild(p3D, true);
    // A cell that was in the grid had its unfinished model loads cancelled when it left.
    apCell->QueueReferences();
    p3D->UpdateProperties();
    p3D->Update(0.0f, false);
    s_pState->kEntries[CellKey(aiX, aiY)] = kEntry;
}

// One ring cell: keeps it attached, attaches it once loaded, or queues its load. True when it is attached.
bool VisitCell(TESWorldSpace* apWorld, SInt32 aiX, SInt32 aiY, bool abRefresh, UInt32& arQueued, SInt32& arAttaches)
{
    UInt32 uiKey = CellKey(aiX, aiY);
    TESObjectCELL* pCell = apWorld->GetCellFromCellCoord(aiX, aiY);
    std::unordered_map<UInt32, Entry>::iterator it = s_pState->kEntries.find(uiKey);
    if (it != s_pState->kEntries.end())
    {
        Entry& rEntry = it->second;
        if (pCell && (SInt8)pCell->GetState() == TESObjectCELL::CS_LOADED && pCell->Get3D() == rEntry.spNode &&
            rEntry.spNode->GetParent() == s_pState->spRoot)
        {
            if (abRefresh)
                tes->KeepExteriorBuffered(pCell);  // the LRU would drop the ring's oldest loads first
            return true;
        }
        Release(it);  // unloaded, reloaded or taken by the grid
    }
    if (pCell && (SInt8)pCell->GetState() == TESObjectCELL::CS_LOADED && pCell->Get3D() &&
        !pExteriorCellLoader->CellIsQueued(aiX, aiY))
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
    if (arQueued < kuiMaxQueued && !pExteriorCellLoader->CellIsQueued(aiX, aiY) &&
        (!pCell || (SInt8)pCell->GetState() == TESObjectCELL::CS_NOTLOADED))
    {
        pExteriorCellLoader->QueueCellLoad(apWorld, aiX, aiY);
        arQueued++;
    }
    return false;
}

// Real trees draw their leaves out to about here (SpeedTree halfway to its far LOD); past it LOD trees look right.
float TreeRange()
{
    float fMult = NiBSLODNode::fLODMultTrees.uValue.f;
    float fNear = BSTreeManager::GetNearDistanceBase() * fMult;
    float fFar = BSTreeManager::GetFarDistanceBase() * fMult;
    return fNear + 0.5f * (fFar - fNear);
}

// Ground distance from a point to the farthest corner of a cell.
float FarCornerDistance(const NiPoint3& arPoint, SInt32 aiX, SInt32 aiY)
{
    float fX0 = fabsf((float)(aiX << 12) - arPoint.x);
    float fX1 = fabsf((float)(aiX << 12) + 4096.0f - arPoint.x);
    float fY0 = fabsf((float)(aiY << 12) - arPoint.y);
    float fY1 = fabsf((float)(aiY << 12) + 4096.0f - arPoint.y);
    float fX = fX0 > fX1 ? fX0 : fX1;
    float fY = fY0 > fY1 ? fY0 : fY1;
    return sqrtf(fX * fX + fY * fY);
}

// Whether a shown cell is in range of its real trees; without a camera, as in retail.
bool TreesInRange(const Entry& arEntry, bool abWasInRange)
{
    NiCamera* pCamera = BSTreeManager::pWorldCamera;
    if (!pCamera)
        return true;
    float fRange = TreeRange() + (abWasInRange ? kfTreeHysteresis : 0.0f);
    return FarCornerDistance(pCamera->GetWorldTransform().m_Translate, arEntry.iX, arEntry.iY) <= fRange;
}

// A shown cell either draws its real trees (LOD trees culled) or keeps its LOD trees (real trees culled).
void SetTreesShown(Entry& arEntry, UInt32 auiKey, bool abShown, TESObjectCELL* apCell)
{
    GridDistantArray* pGrid = tes->GetGridDistantArray();
    if (abShown)
    {
        if (arEntry.bTreesCulled)
            apCell->SetTreesCulled(false);
        arEntry.bTreesCulled = false;
        s_pState->kObjectsShown.erase(auiKey);
        s_pState->kShown.insert(auiKey);
        if (pGrid)
            pGrid->HideCellLOD(arEntry.iX, arEntry.iY, true);
    }
    else
    {
        apCell->SetTreesCulled(true);
        arEntry.bTreesCulled = true;
        s_pState->kObjectsShown.insert(auiKey);
        if (s_pState->kShown.erase(auiKey))
            s_bDistantDirty = true;  // the distant LOD grid loads its LOD trees again
        else if (pGrid)
            pGrid->HideCellLOD(arEntry.iX, arEntry.iY, false);
    }
    arEntry.bTreesShown = abShown;
}

// Every few frames: shown cells that came into or left the range of their real trees swap tree kinds.
void CheckTreeRange()
{
    if (s_uiFrame % kuiTreeCheckFrames)
        return;
    for (std::unordered_map<UInt32, Entry>::iterator it = s_pState->kEntries.begin(); it != s_pState->kEntries.end();
         ++it)
    {
        Entry& rEntry = it->second;
        if (!rEntry.bShown)
            continue;
        bool bInRange = TreesInRange(rEntry, rEntry.bTreesShown);
        if (bInRange == rEntry.bTreesShown)
            continue;
        TESObjectCELL* pCell = EntryCell(rEntry);
        if (pCell)
            SetTreesShown(rEntry, it->first, bInRange, pCell);
    }
}

// Culls the distant LOD of one attached cell whose models are all in.
void CheckModelsDone(TESWorldSpace* apWorld)
{
    std::vector<UInt32> kPending;
    for (std::unordered_map<UInt32, Entry>::iterator it = s_pState->kEntries.begin(); it != s_pState->kEntries.end();
         ++it)
    {
        if (!it->second.bShown && s_uiFrame - it->second.uiAttachFrame > 2)
            kPending.push_back(it->first);
    }
    if (kPending.empty())
        return;
    UInt32 uiKey = kPending[s_uiFrame % kPending.size()];
    Entry& rEntry = s_pState->kEntries[uiKey];
    TESObjectCELL* pCell = apWorld->GetCellFromCellCoord(rEntry.iX, rEntry.iY);
    if (!pCell || pCell->Get3D() != rEntry.spNode || pModelLoader->IsFileQueuedForCell(pCell))
        return;
    rEntry.bShown = true;
    SetTreesShown(rEntry, uiKey, TreesInRange(rEntry, false), pCell);
}
}  // namespace

SInt32 FarDetail::QMaxCells() { return kiMaxCells; }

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
    return s_pState && !s_pState->kShown.empty() && s_pState->kShown.count(CellKey(aiX, aiY)) != 0;
}

bool FarDetail::IsCellObjectsShown(SInt32 aiX, SInt32 aiY)
{
    return s_pState && !s_pState->kObjectsShown.empty() && s_pState->kObjectsShown.count(CellKey(aiX, aiY)) != 0;
}

void FarDetail::ReleaseCell(TESObjectCELL* apCell)
{
    if (!s_pState || s_pState->kEntries.empty() || !apCell || apCell->GetInterior() ||
        apCell->GetWorldSpace() != s_pWorld)
        return;
    std::unordered_map<UInt32, Entry>::iterator it =
        s_pState->kEntries.find(CellKey(apCell->GetDataX(), apCell->GetDataY()));
    if (it != s_pState->kEntries.end())
        Release(it);
}

void FarDetail::ReleaseAll()
{
    if (!s_pState)
        return;
    for (std::unordered_map<UInt32, Entry>::iterator it = s_pState->kEntries.begin(); it != s_pState->kEntries.end();
         ++it)
    {
        Restore(it->second);
        if (it->second.bShown)
            s_bDistantDirty = true;
    }
    s_pState->kEntries.clear();
    s_pState->kShown.clear();
    s_pState->kObjectsShown.clear();
    if (s_bRangeSet)
    {
        if (tes && tes->GetCurrentGridX() != 0x7FFFFFFF)
            ApplyRange(0);
        s_bRangeSet = false;
    }
    s_iCenterX = s_iCenterY = 0x7FFFFFFF;
}

void FarDetail::Shutdown()
{
    s_bRangeSet = false;  // the shader manager is going away; leave its loaded range alone
    ReleaseAll();
    s_bDistantDirty = false;
    s_pWorld = 0;
    if (!s_pState)
        return;
    if (s_pState->spRoot && s_pState->spRoot->GetParent())
        s_pState->spRoot->GetParent()->DetachChild(s_pState->spRoot);
    delete s_pState;
    s_pState = 0;
}

void FarDetail::Update()
{
    s_uiFrame++;
    TESWorldSpace* pWorld = tes ? tes->GetWorldSpace() : 0;
    SInt32 iCells = QCells();
    if (!tes || tes->GetInterior() || !pWorld || !pExteriorCellLoader || !pModelLoader || !iCells ||
        tes->GetCurrentGridX() == 0x7FFFFFFF)
    {
        if ((s_pState && !s_pState->kEntries.empty()) || s_bRangeSet)
            ReleaseAll();
        if (tes && !iCells)
            tes->SetExteriorBufferSlots(0);  // back to the INI size: the ring's cells unload
        if (tes && pWorld)
            FlushDistant();
        s_iCells = iCells;
        return;
    }
    if (!s_pState)
        s_pState = new State;
    if (pWorld != s_pWorld)
    {
        ReleaseAll();
        s_pWorld = pWorld;
    }
    EnsureRoot();
    if (!s_pState->spRoot)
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
        for (std::unordered_map<UInt32, Entry>::iterator it = s_pState->kEntries.begin();
             it != s_pState->kEntries.end();)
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
        tes->SetExteriorBufferSlots(uiSlots);  // the ring is at the LRU front now, so shrinking drops the rest
    // Full land only in the complete shells, LOD land past them.
    for (std::unordered_map<UInt32, Entry>::iterator it = s_pState->kEntries.begin(); it != s_pState->kEntries.end();
         ++it)
    {
        SInt32 iDX = abs(it->second.iX - iCX);
        SInt32 iDY = abs(it->second.iY - iCY);
        bool bHide = (iDX > iDY ? iDX : iDY) - iHalf > iShells;
        if (bHide != it->second.bLandHidden)
            SetLandHidden(it->second, bHide);
    }
    ApplyRange(iShells);
    CheckModelsDone(pWorld);
    CheckTreeRange();
    FlushDistant();
}
#endif
