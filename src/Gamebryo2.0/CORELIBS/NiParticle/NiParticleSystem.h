// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h).
#ifndef GAMEBRYO_NIPARTICLESYSTEM_H
#define GAMEBRYO_NIPARTICLESYSTEM_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiParticles.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysModifier.h"

class NiGeometryData;

class NiStream;

class NiCloningProcess;

class NiPSysModifier;

class NiObject;

class name;

// Type location src: OR PDB.
// CLASS NiParticleSystem. Name src: EXE
class NiParticleSystem : public NiParticles
{
    friend void ResetAllParticleSystems(NiNode* apObject);
protected:
    // GLOBAL PC1.2.1 0x00B40820 XB1.2.1 ? PC1.2 0x00BA51A4 PC1.1 0x00B62ACC PC1.0 0x00B48E4C XB1.0 ?. Name src: OR PDB
    static UInt32 iMainThreadID;
public:
    // GLOBAL PC1.2.1 0x00B4081C XB1.2.1 ? PC1.2 0x00BA51A0 PC1.1 0x00B62AC8 PC1.0 0x00B48E48 XB1.0 ?. Name src: OR PDB
    static bool ms_bParallelUpdateEnabled;
protected:
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetMainThreadID(UInt32 a) { iMainThreadID = a; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetNumParticles() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt16 GetMaxNumParticles() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLastTime() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetWorldSpace() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWorldSpace(bool v);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00749FE0 XB1.2.1 0x82641228 PC1.2 0x0090F6A0 PC1.1 0x00730360 PC1.0 0x00730570 XB1.0 ?.
    static NiObject* CreateObject();
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00749EE0 XB1.2.1 0x82641128 PC1.2 0x0090F5A0 PC1.1 0x00730260 PC1.0 0x00730470 XB1.0 ?.
    NiParticleSystem() throw();
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00749ED0 XB1.2.1 0x82641118 PC1.2 0x0090F540 PC1.1 0x00730210 PC1.0 0x00730420 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00749F90 XB1.2.1 0x826411D8 PC1.2 0x0090F650 PC1.1 0x00730310 PC1.0 0x00730520 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00749B70 XB1.2.1 0x82640DF8 PC1.2 0x0090F180 PC1.1 0x0072FF70 PC1.0 0x00730180 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00749BC0 XB1.2.1 0x82640E78 PC1.2 0x0090F1D0 PC1.1 0x0072FFC0 PC1.0 0x007301D0 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007496D0 XB1.2.1 0x82640578 PC1.2 0x0090ED70 PC1.1 0x0072FA50 PC1.0 0x0072FC90 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00749C00 XB1.2.1 0x82640ED0 PC1.2 0x0090F210 PC1.1 0x00730000 PC1.0 0x00730210 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00749710 XB1.2.1 0x82640750 PC1.2 0x0090EDB0 PC1.1 0x0072FA90 PC1.0 0x0072FCD0 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00749D70 XB1.2.1 0x82640FA0 PC1.2 0x0090F3E0 PC1.1 0x00730090 PC1.0 0x007302A0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007495E0 XB1.2.1 0x82640460 PC1.2 0x0090EC80 PC1.1 0x0072F900 PC1.0 0x0072FB40 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00749360 XB1.2.1 0x826403F8 PC1.2 0x0090EA00 PC1.1 0x0072F600 PC1.0 0x0072F8B0 XB1.0 ?.
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate,
        bool bSelectiveUpdateTransforms, bool& bRigid);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007492B0 XB1.2.1 0x826400B8 PC1.2 0x0090E950 PC1.1 0x0072F560 PC1.0 0x0072F810 XB1.0 ?.
    virtual void UpdateDownwardPass(float fTime, bool bUpdateControllers);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007492E0 XB1.2.1 0x826402E0 PC1.2 0x0090E980 PC1.1 0x0072F580 PC1.0 0x0072F830 XB1.0 ?.
    virtual void UpdateSelectedDownwardPass(float fTime);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007492E0 XB1.2.1 ? PC1.2 F0x0090E980 PC1.1 F0x0072F580 PC1.0 F0x0072F830 XB1.0 ?.
    virtual void UpdateRigidDownwardPass(float fTime);
protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00749310 XB1.2.1 0x82640118 PC1.2 0x0090E9B0 PC1.1 0x0072F5B0 PC1.0 0x0072F860 XB1.0 ?.
    virtual void UpdateWorldData();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00749550 XB1.2.1 0x82640348 PC1.2 0x0090EBF0 PC1.1 0x0072F870 PC1.0 0x0072FAB0 XB1.0 ?.
    virtual void UpdateWorldBound();
public:
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007226F0 XB1.2.1 ? PC1.2 F0x008EE010 PC1.1 F0x0072F550 PC1.0 F0x0072F800 XB1.0 ?.
    virtual void SetModelData(NiGeometryData* pkModelData);
    // Target slot 26, the particle-system update entry used by NiPSysUpdateCtlr.
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x007493D0 XB1.2.1 0x82640188 PC1.2 0x0090EA70 PC1.1 0x0072F720 PC1.0 0x0072F960 XB1.0 ?.
    virtual void UpdateSystem(float fTime);
    // Name & args & locals src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 0x007498F0 XB1.2.1 0x826409E8 PC1.2 0x0090EF00 PC1.1 0x0072FD00 PC1.0 0x0072FF10 XB1.0 ?.
    virtual void Do_UpdateSystem(float fTime);
#ifdef VIBLIVION
    float GetLastUpdateTime() const { return m_fLastTime; }  // PSysFrameLead (NiPSysUpdateCtlr.h)
#endif
    // No user destructor: the deleting destructor (0x74ECF0) stores no vtable (compiler-generated).

    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiIsKindOf -> NiPSysData::IsKindOf; +&; +::ms_RTTI).
    // FUNCTION PC1.2.1 0x00749510 XB1.2.1 0x82640288 PC1.2 0x0090EBB0 PC1.1 0x0072F840 PC1.0 0x0072FA80 XB1.0 ?.
    void InitializeNewParticle(UInt16 usNewParticle);
    // Name & args & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00749990 XB1.2.1 0x82640AC0 PC1.2 0x0090EFA0 PC1.1 0x0072FDA0 PC1.0 0x0072FFB0 XB1.0 ?.
    void AddModifier(NiPSysModifier* pkModifier);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysModifier* GetModifierByName(const char* pcName);

protected:
    // Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x00749470 XB1.2.1 0x82640668 PC1.2 0x0090EB10 PC1.1 0x0072F7B0 PC1.0 0x0072F9F0 XB1.0 ?.
    void PerformSystemReset();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
    // FUNCTION PC1.2.1 0x00749A70 XB1.2.1 0x82640C90 PC1.2 0x0090F080 PC1.1 0x0072FE80 PC1.0 0x00730090 XB1.0 ?.
    void CopyMembers(NiParticleSystem* destination,
        NiCloningProcess& cloning);

    bool m_bWorldSpace;                  // C0. Name src: Gamebryo 1.2.2.6
    NiPSysModifierList m_kModifierList;     // C4. Name src: Gamebryo 1.2.2.6
    NiPSysModifierMap m_kNameToModifierMap;    // D4. Name src: Gamebryo 1.2.2.6
    float m_fLastTime;                   // E8. Name src: Gamebryo 1.2.2.6
    bool m_bResetSystem;                 // EC. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ResetParticleSystem();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned int GetModifierCount() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPSysModifier* GetModifierAt(unsigned int uiIndex);

protected:
    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void FindMinBeginKeyTimeRecursive(NiAVObject* pkObject,
            float& fMinTime);
public:

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float GetMinBeginKeyTime(NiAVObject* pkScene);
};

void ResetAllParticleSystems(NiNode* apObject);   // the friend above, for ordinary lookup (clang)

#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.inl"

// Name src: OR PDB. Body: Gamebryo 2.3 donor.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline float NiParticleSystem::GetMinBeginKeyTime(NiAVObject* pkScene)
{
    float fMinBeginKeyTime = NI_INFINITY;
    FindMinBeginKeyTimeRecursive(pkScene, fMinBeginKeyTime);
    return fMinBeginKeyTime;
}

#endif
