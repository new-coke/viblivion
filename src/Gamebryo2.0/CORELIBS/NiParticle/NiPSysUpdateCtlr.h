// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysUpdateCtlr.h).
#ifndef GAMEBRYO_NIPSYSUPDATECTLR_H
#define GAMEBRYO_NIPSYSUPDATECTLR_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"

// Type location src: OR PDB.
// CLASS NiPSysUpdateCtlr. Name src: EXE
class NiPSysUpdateCtlr : public NiTimeController
{
public:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753BB0 XB1.2.1 0x8264F260 PC1.2 0x00919120 PC1.1 0x007A7710 PC1.0 0x007A7830 XB1.0 ?.
    static NiObject* CreateObject();
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    __declspec(nothrow) NiPSysUpdateCtlr();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00753BA0 XB1.2.1 ? PC1.2 0x00919110 PC1.1 0x007A7700 PC1.0 0x007A7820 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753D60 XB1.2.1 0x8264F2F0 PC1.2 0x009192D0 PC1.1 0x007A78D0 PC1.0 0x007A7A20 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    // Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00753DC0 XB1.2.1 0x8264F548 PC1.2 0x00919330 PC1.1 0x007A7930 PC1.0 0x007A7A80 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00753BE0 XB1.2.1 0x8264F360 PC1.2 0x00919180 PC1.1 0x007A7770 PC1.0 0x007A7890 XB1.0 ?.
    virtual void Update(float fTime);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00753CC0 XB1.2.1 0x8264F498 PC1.2 0x00919260 PC1.1 0x007A7860 PC1.0 0x007A7980 XB1.0 ?.
    virtual void SetTarget(NiObjectNET* pkTarget);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00753D30 XB1.2.1 ? PC1.2 F0x0091A4D0 PC1.1 F0x007A8990 PC1.0 0x007A79F0 XB1.0 ?.
    virtual bool TargetIsRequiredType() const;
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiPSysUpdateCtlr();
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x006D0540 XB1.2.1 ? PC1.2 F0x00919150 PC1.1 F0x007A8920 PC1.0 F0x0072A270 XB1.0 ?.
    virtual bool IsEqual(NiObject* object);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00754E80 XB1.2.1 ? PC1.2 F0x0091A440 PC1.1 F0x007A8900 PC1.0 F0x007A89C0 XB1.0 ?.
    virtual void LoadBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00754EB0 XB1.2.1 ? PC1.2 F0x0091A460 PC1.1 F0x007A8910 PC1.0 F0x0072A260 XB1.0 ?.
    virtual void SaveBinary(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00754E90 XB1.2.1 ? PC1.2 F0x0091A450 PC1.1 F0x0072A010 PC1.0 F0x0072A250 XB1.0 ?.
    virtual void LinkObject(NiStream& stream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 F0x00754EA0 XB1.2.1 ? PC1.2 F0x0097D400 PC1.1 F0x0072A020 PC1.0 F0x00780D70 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& stream);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CopyMembers(NiPSysUpdateCtlr* pkDest, NiCloningProcess& kCloning);
};

#ifdef VIBLIVION
// Under the fixed 60 Hz simulation tick (Main::OnIdle) particle systems advance only on tick frames. Each tick notes
// the systems it updated; Main::DrawWorld opens a ScopedLead around the world draw that causally back-interpolates
// particle positions, ages, rotations, fade sizes, colors, sub-tick births, and mesh-particle nodes to the unified
// render time t = T_{n-1} + alpha * dT, then restores exact T_n tick state in ~ScopedLead so simulation state,
// randomness, and emitter lifetimes remain bit-identical to 60 Hz without Hz thresholds or extrapolation snaps.
namespace PSysFrameLead
{
    void BeginTicks(float afMaxBaseTickStep);  // main thread, before each simulation tick
    void EndTicks();                           // main thread, after simulation ticks
    void Retire();                             // main thread, release retired systems when worker tasks are idle
    void Reset();                              // world replaced: retire all noted systems

    class ScopedLead
    {
    public:
        ScopedLead(bool abEnable, float afAlpha, bool abAllowRetire);
        ~ScopedLead();

    private:
        ScopedLead(const ScopedLead&);
        ScopedLead& operator=(const ScopedLead&);
        bool m_bActive;
    };
}
#endif

#endif
