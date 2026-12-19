// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Misc/SceneGraph.h).
#ifndef OBLIVION_SCENEGRAPH_H
#define OBLIVION_SCENEGRAPH_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCullingProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVisibleArray.h"
#include "TESShared/Settings/Setting.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS SceneGraph. Name src: EXE
class SceneGraph : public NiNode
{
    friend class InterfaceManager;
    friend class Main;
    friend class PlayerCharacter;
public:
    // GLOBAL PC1.2.1 0x00B0312C XB1.2.1 ? PC1.2 0x00B0312C PC1.1 0x00AEAE4C PC1.0 0x00AD5544 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fNoLODFarDistancePct;
    // GLOBAL PC1.2.1 0x00B0311C XB1.2.1 ? PC1.2 0x00B0311C PC1.1 0x00AEAE6C PC1.0 0x00AD5564 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fNoLODFarDistanceMin;
    // GLOBAL PC1.2.1 0x00B03124 XB1.2.1 ? PC1.2 0x00B03124 PC1.1 0x00AEAE9C PC1.0 0x00AD5594 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fNoLODFarDistanceMax;
    // GLOBAL PC1.2.1 0x00B03134 XB1.2.1 ? PC1.2 0x00B03134 PC1.1 0x00AEAE7C PC1.0 0x00AD5574 XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fNearDistance;
    // GLOBAL PC1.2.1 0x00B0313C XB1.2.1 ? PC1.2 0x00B0313C PC1.1 0x00AEAE84 PC1.0 0x00AD557C XB1.0 ?. Name src: OR PDB
    static SettingT<INISettingCollection> fDefaultFOV;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x004110F0 XB1.2.1 0x8211E2B0 PC1.2 0x004110C0 PC1.1 0x004109D0 PC1.0 0x00410B30 XB1.0 ?.
    NiDeclareRTTI;
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004114E0 XB1.2.1 0x8211DA10 PC1.2 0x004114B0 PC1.1 0x00410D30 PC1.0 0x00410E90 XB1.0 ?.
    SceneGraph(char* apSceneGraphName, bool abMenuSceneGraph, NiCamera* apCamera);
    // Emits the vtable. Not in the game.
    // FUNCTION PC1.2.1 0x00410FF0 XB1.2.1 ? PC1.2 0x00410FC0 PC1.1 0x004108F0 PC1.0 0x00410A50 XB1.0 ?.
    virtual ~SceneGraph();

    // Far plane distance of the camera.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00410EE0 XB1.2.1 0x8211DFD0 PC1.2 0x00410EB0 PC1.1 0x00410840 PC1.0 0x004109A0 XB1.0 ?.
    float GetFarDistance();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00411160 XB1.2.1 0x8211DDB8 PC1.2 0x00411130 PC1.1 0x00410A40 PC1.0 0x00410BA0 XB1.0 ?.
    void SetCameraFOV(float afFOV, bool abForce);
    // Reattaches the camera to the first child.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00411100 XB1.2.1 0x8211DD20 PC1.2 0x004110D0 PC1.1 0x004109E0 PC1.0 0x00410B40 XB1.0 ?.
    void SetCameraScene();
    // Resets the camera viewport to the full screen.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004112E0 XB1.2.1 ? PC1.2 0x004112B0 PC1.1 0x00410B50 PC1.0 0x00410CB0 XB1.0 ?.
    void UpdateCameraFOV();
    // Moves the far plane of the world camera toward the frame rate based distance.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiCamera* GetCamera() { return spCamera; }
    // Out-of-line first-child getter.
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x005645B0 XB1.2.1 ? PC1.2 F0x00405A80 PC1.1 F0x00557B50 PC1.0 F0x005581E0 XB1.0 ?.
    NiAVObject* GetFirstChildOutOfLine();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiNode* GetCameraRoot() { return (NiNode*)(GetArrayCount() <= 0 ? 0 : m_kChildren.m_pBase[0].m_pObject); }
#ifdef VIBLIVION
    float QCurrentFOV() const { return fCurrentFOV; }
#endif

protected:
    NiPointer<NiCamera> spCamera;   // DC. Name src: OR PDB
    NiVisibleArray* pVisArray;      // E0. Name src: OR PDB
    NiCullingProcess* pCuller; // E4. Name src: OR PDB
    bool bMenuSceneGraph;           // E8. Name src: OR PDB
public:
    UInt8 padE9[3];                 // E9. Name src: inferred
protected:
    float fCurrentFOV;               // EC. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00411330 XB1.2.1 0x8211E0F0 PC1.2 0x00411300 PC1.1 0x00410BB0 PC1.0 0x00410D10 XB1.0 ?.
    void SetViewDistanceBasedOnFrameRate();
};

// Scene graphs of the menus. Names unknown.

#endif
