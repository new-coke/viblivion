// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/SpeedTree/BSTreeManager.h).
#ifndef TESSHARED_SPEEDTREE_BSTREEMANAGER_H
#define TESSHARED_SPEEDTREE_BSTREEMANAGER_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"

class BSTreeNode;
template <class T> class NiPointer;
class TESObjectREFR;
class TESBoundTreeObject;
class TESObjectTREE;
class TESObjectTREE;
class BSTreeModel;
template <class TKEY, class TVAL> class NiTPointerMap;
template <class T0, class T1> class LockFreeMap;

// Owner of the placed tree nodes.
// CLASS BSTreeManager. Name src: OR PDB
class NiExtraData;
class NiProperty;
class NiTexture;
class NiZBufferProperty;
class NiVertexColorProperty;
class NiAlphaProperty;
class BSXFlags;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Tree load request held by the 1.0/1.1 tree load task (8 bytes at task 14). Name src: EXE
// Type location src: inferred.
// CLASS BSTreeLoadData. Name src: EXE
struct BSTreeLoadData
{
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x0055C6E0 PC1.0 F0x0055CD30 XB1.0 ?.
    BSTreeLoadData() : pRef(0), pTree(0) {}
    TESObjectREFR* pRef;              // 00. Name src: inferred
    TESObjectTREE* pTree;             // 04. Name src: inferred
};

// Background IO client interface (1.1 RTTI .?AV?$IOInterface@UBSTreeLoadData@@@@ base of .?AVBSTreeManager@@).
#include "TESShared/IOInterface.h"

class BSTreeManager : public IOInterface<BSTreeLoadData>
#else
class BSTreeManager
#endif
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
public:
    // Whether a tree reference can be built without the background task: the task is idle and the tree's
    // model for the reference seed (or every model when no slot is free) is initialized. Name src: inferred
    bool IsTreeLoadPending(TESObjectREFR* apRef);
    // Deletes the previous background tree and queues the tree load task for a reference. Name src: inferred
    void QueueTreeLoad(TESObjectREFR* apRef, class TESObjectTREE* apTree);
    // Background task body: builds the reference's tree node and preloads its billboard texture. Name src: inferred
    void BackgroundLoadTree(TESObjectREFR* apRef, class TESObjectTREE* apTree);
    // Empty 1.0/1.1 vtable slot 01. Name src: inferred
    // FOLDED 1.0 0x00463110. Name src: inferred
    virtual void OnLoadFinished() {}
#endif
    friend bool AreLeavesShown();
    friend void DestroyTreeManager();
    friend class TESObjectCELL;
    friend class TESObjectTREE;
public:
    static void ClearModelCache(bool abClearManagerOnlyHeldOnly);
    static void ResetTreeLODLimits();
protected:
    // GLOBAL PC1.2.1 0x00B39E80 XB1.2.1 0x82AF2D80 PC1.2 0x00B39E80 PC1.1 0x00AF9980 PC1.0 0x00AE0900 XB1.0 ?. Name src: OR PDB
    static BSCriticalSection TreeCritSection;


















    // GLOBAL PC1.2.1 0x00B39E20 XB1.2.1 ? PC1.2 0x00B39E20 PC1.1 0x00AF9810 PC1.0 0x00AE0790 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fTreeWindVariance;
    // GLOBAL PC1.2.1 0x00B39E18 XB1.2.1 ? PC1.2 0x00B39E18 PC1.1 0x00AF98C0 PC1.0 0x00AE0840 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fTreeSizeConversion;
    // GLOBAL PC1.2.1 0x00B39E08 XB1.2.1 ? PC1.2 0x00B39E08 PC1.1 0x00AF98A8 PC1.0 0x00AE0828 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fTreeNearDistanceBase;
    // GLOBAL PC1.2.1 0x00B39E10 XB1.2.1 ? PC1.2 0x00B39E10 PC1.1 0x00AF9868 PC1.0 0x00AE07E8 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fTreeFarDistanceBase;
    // GLOBAL PC1.2.1 0x00B39E30 XB1.2.1 ? PC1.2 0x00B39E30 PC1.1 0x00AF9870 PC1.0 0x00AE07F0 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fLeafRustleTimeScale;
    // GLOBAL PC1.2.1 0x00B39E40 XB1.2.1 ? PC1.2 0x00B39E40 PC1.1 0x00AF9898 PC1.0 0x00AE0818 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fLeafRustleSpeedSwayInfluence;
    // GLOBAL PC1.2.1 0x00B39E50 XB1.2.1 ? PC1.2 0x00B39E50 PC1.1 0x00AF98C8 PC1.0 0x00AE0848 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fLeafRustleAmountSwayInfluence;
    // GLOBAL PC1.2.1 0x00B39E28 XB1.2.1 ? PC1.2 0x00B39E28 PC1.1 0x00AF9818 PC1.0 0x00AE0798 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fLeafRockTimeScale;
    // GLOBAL PC1.2.1 0x00B39E38 XB1.2.1 ? PC1.2 0x00B39E38 PC1.1 0x00AF9824 PC1.0 0x00AE07A4 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fLeafRockSpeedSwayInfluence;
    // GLOBAL PC1.2.1 0x00B39E48 XB1.2.1 ? PC1.2 0x00B39E48 PC1.1 0x00AF9808 PC1.0 0x00AE0788 XB1.0 ?. Name src: OR PDB
    static SettingT<GameSettingCollection> fLeafRockAmountSwayInfluence;
    // GLOBAL PC1.2.1 0x00B12630 XB1.2.1 ? PC1.2 0x00B12630 PC1.1 0x00AF9880 PC1.0 0x00AE0800 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> iCanopyShadowScale;
    // GLOBAL PC1.2.1 0x00B125F8 XB1.2.1 ? PC1.2 0x00B125F8 PC1.1 0x00AF9834 PC1.0 0x00AE07B4 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fTreeLODExponent;
    // GLOBAL PC1.2.1 0x00B12620 XB1.2.1 ? PC1.2 0x00B12620 PC1.1 0x00AF988C PC1.0 0x00AE080C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fTreeForceMinBudAngle;
    // GLOBAL PC1.2.1 0x00B12628 XB1.2.1 ? PC1.2 0x00B12628 PC1.1 0x00AF98E8 PC1.0 0x00AE0868 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fTreeForceMaxBudAngle;
    // GLOBAL PC1.2.1 0x00B12618 XB1.2.1 ? PC1.2 0x00B12618 PC1.1 0x00AF983C PC1.0 0x00AE07BC XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fTreeForceLeafDimming;
    // GLOBAL PC1.2.1 0x00B12600 XB1.2.1 ? PC1.2 0x00B12600 PC1.1 0x00AF9860 PC1.0 0x00AE07E0 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fTreeForceLLA;
    // GLOBAL PC1.2.1 0x00B12608 XB1.2.1 ? PC1.2 0x00B12608 PC1.1 0x00AF98B8 PC1.0 0x00AE0838 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fTreeForceCS;
    // GLOBAL PC1.2.1 0x00B12610 XB1.2.1 ? PC1.2 0x00B12610 PC1.1 0x00AF98FC PC1.0 0x00AE087C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fTreeForceBranchDimming;
    // GLOBAL PC1.2.1 0x00B12638 XB1.2.1 ? PC1.2 0x00B12638 PC1.1 0x00AF98D8 PC1.0 0x00AE0854 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fCanopyShadowGrassMult;
    // GLOBAL PC1.2.1 0x00B125F0 XB1.2.1 ? PC1.2 0x00B125F0 PC1.1 0x00AF98B0 PC1.0 0x00AE0830 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bForceFullLOD;
    // GLOBAL PC1.2.1 0x00B125E8 XB1.2.1 0x82A74650 PC1.2 0x00B125E8 PC1.1 0x00AF9878 PC1.0 0x00AE07F8 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> bEnableTrees;
    BSTreeManager();
    ~BSTreeManager();
public:
    // Returns the manager, creating it when create is set.
    static BSTreeManager* GetInstance(bool abCreateIfNotFound);
    BSTreeNode* CreateTreeForReference(TESObjectREFR* apTreeRefr, TESObjectTREE* apTreeObj);
    static void Create(bool abRecreateIfFound);
    // Name src: OR PDB
    static void Destroy();
    static void ClearCanopyShadow();
    static void Update(class NiCamera* apCamera, bool abMenuMode);
#ifdef VIBLIVION
    // Syncs CSpeedTreeRT's camera position and look direction to the presented world camera during DrawWorld so
    // SpeedTree leaf cards and distant billboards track 0 ms sub-tick mouse look and restore afterward.
    static void SyncCamera(class NiCamera* apCamera);
#endif
protected:
    void UpdateWindMatrices();
public:
    // Stores a created tree node for its reference, deleting it if the slot is taken.
    void AddBackgroundLoadedTree(TESObjectREFR* apRef, BSTreeNode* apNode);
    // Removes and deletes the tree node of a reference.
    void RemoveBackgoundLoadedTree(TESObjectREFR* apRef);
    NiPointer<class BSTreeModel>* GetModelArray(class TESObjectTREE* apTree);
    NiPointer<class BSTreeModel> GetModel(class TESObjectTREE* apTree, UInt32 aiSeed);

protected:
    NiTPointerMap<TESObjectTREE*, NiPointer<BSTreeModel>*>* pModelMap; // 00. Name src: OR PDB
protected:
    NiPointer<NiTexture> spCanopyShadow;        // 04. Name src: OR PDB
    NiPointer<NiZBufferProperty> spLeafZBufferProp; // 08. Name src: OR PDB
    NiPointer<class NiMaterialProperty> spBillboardMatProp; // 0C. Name src: OR PDB
    NiPointer<NiVertexColorProperty> spBillboardVertProp; // 10. Name src: OR PDB
    NiPointer<NiAlphaProperty> spDistantAlphaProp; // 14. Name src: OR PDB
    NiPointer<BSXFlags> spHavokFlags;           // 18. Name src: OR PDB
    float fWindSpeed;                   // 1C. Name src: OR PDB
    bool bShowTrees;                    // 20. Name src: OR PDB
    bool bShowLeaves;                   // 21. Name src: OR PDB
    bool bForceCompute;                 // 22. Name src: OR PDB
    bool m_bForceFullLOD;                // 23 Name src: inferred
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    BSTreeNode* pBackgroundLoadedTree;  // 2C (after the IOInterface base). Name src: inferred
#else
    LockFreeMap<TESObjectREFR*, BSTreeNode*>* pBackgroundLoadedTreeMap; // 24. Name src: OR PDB
#endif

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiZBufferProperty* GetLeafZBufferProperty() { return GetInstance(true)->spLeafZBufferProp; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static BSXFlags* GetHavokFlags() { return GetInstance(true)->spHavokFlags; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82210A40 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool AreTreesVisible() { return bEnableTrees.uValue.b && GetInstance(true)->bShowTrees; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 0x82263E10 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool AreLeavesVisible() { return AreTreesVisible() && GetInstance(true)->bShowLeaves; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetTreesVisible(bool abVisible) { GetInstance(true)->bShowTrees = abVisible; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetLeavesVisible(bool abVisible) { GetInstance(true)->bShowLeaves = abVisible; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static bool GetForceFullLOD() { return GetInstance(true)->m_bForceFullLOD; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetForceBranchDimming() { return fTreeForceBranchDimming.uValue.f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetForceLeafDimming() { return fTreeForceLeafDimming.uValue.f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetForceCurveScalar() { return fTreeForceCS.uValue.f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetForceMinimumBudAngle() { return fTreeForceMinBudAngle.uValue.f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetForceMaximumBudAngle() { return fTreeForceMaxBudAngle.uValue.f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetSizeConversion() { return fTreeSizeConversion.uValue.f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetFarDistanceBase() { return fTreeFarDistanceBase.uValue.f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetNearDistanceBase() { return fTreeNearDistanceBase.uValue.f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static NiAlphaProperty* GetDistantBillboardAlphaProperty() { return GetInstance(true)->spDistantAlphaProp; }
    // Name src: OR PDB
    static float GetNearDistance();
    // Name src: OR PDB
    static float GetFarDistance();
    static NiTexture* GetCanopyShadow();
public:
    // GLOBAL PC1.2.1 0x00B39E00 XB1.2.1 0x82AF1520 PC1.2 0x00B39E00 PC1.1 0x00AF9800 PC1.0 0x00AE0780 XB1.0 ?. Name src: FNV PDB
    static NiCamera* pWorldCamera;
};


extern BSTreeManager* pTreeManager;

#endif
