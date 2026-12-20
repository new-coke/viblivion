// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicModelHitEffect.h).
#ifndef OBLIVION_MAGICMODELHITEFFECT_H
#define OBLIVION_MAGICMODELHITEFFECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Oblivion/Magic/MagicHitEffect.h"
#include "Types.h"

class NiAVObject;
class Actor;

// Type location src: OR PDB.
// CLASS MagicModelHitEffect. Name src: EXE
class MagicModelHitEffect : public MagicHitEffect
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00924E30 XB1.2.1 ? PC1.2 F0x006C07F0 PC1.1 F0x00686C40 PC1.0 F0x007A3C10 XB1.0 ?.
    virtual TEMP_EFFECT_TYPE GetType() { return MAGIC_HIT_EFFECT_MODEL; }
    // FUNCTION PC1.2.1 0x0069E350 XB1.2.1 0x82459EC0 PC1.2 0x0069DF20 PC1.1 0x00686B90 PC1.0 0x00686EC0 XB1.0 ?.
    MagicModelHitEffect();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069E410 XB1.2.1 ? PC1.2 0x0069DFE0 PC1.1 0x00686C50 PC1.0 0x00686F70 XB1.0 ?.
    MagicModelHitEffect(TESObjectREFR* apTarget, ActiveEffect* apEffect);
    // Plays a model on a target.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069E4F0 XB1.2.1 0x82459FA8 PC1.2 0x0069E0C0 PC1.1 0x00686D20 PC1.0 0x00687040 XB1.0 ?.
    MagicModelHitEffect(TESObjectREFR* apTarget, const char* apFilename, float afTime);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0069E400 XB1.2.1 0x8245AEC0 PC1.2 0x0069DFD0 PC1.1 0x00686C30 PC1.0 0x00686F60 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069EB60 XB1.2.1 0x8245A3E0 PC1.2 0x0069E730 PC1.1 0x006870F0 PC1.0 0x00687410 XB1.0 ?.
    virtual bool Update(float time);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069E2F0 XB1.2.1 ? PC1.2 0x0069FED0 PC1.1 0x006869D0 PC1.0 0x00688C70 XB1.0 ?.
    virtual void InitLoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget);
    // FUNCTION PC1.2.1 0x0069E5D0 XB1.2.1 0x8245A058 PC1.2 0x0069E1A0 PC1.1 0x00686E00 PC1.0 0x00687120 XB1.0 ?.
    virtual ~MagicModelHitEffect();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0069E300 XB1.2.1 0x8245ABE0 PC1.2 0x0069DED0 PC1.1 0x006869E0 PC1.0 0x00686D10 XB1.0 ?.
    virtual bool CheckShouldSave();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    virtual UInt16 GetSaveSize();
#else
    virtual UInt32 GetSaveSize();
#endif
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069E810 XB1.2.1 0x8245AC80 PC1.2 0x0069E3E0 PC1.1 0x00686A30 PC1.0 0x00686D60 XB1.0 ?.
    virtual void SaveGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0069E890 XB1.2.1 0x8245AD30 PC1.2 0x0069E460 PC1.1 0x00686AA0 PC1.0 0x00686DD0 XB1.0 ?.
    virtual bool LoadGame();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069EDD0 XB1.2.1 0x8245A790 PC1.2 0x0069E9A0 PC1.1 0x00687350 PC1.0 0x00687670 XB1.0 ?.
    virtual UInt16 GetSaveSize(ActiveEffect* apEffect, TESObjectREFR* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0069E9A0 XB1.2.1 0x8245A178 PC1.2 0x0069E570 PC1.1 0x00686F50 PC1.0 0x00687270 XB1.0 ?.
    virtual bool Init();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0069EC30 XB1.2.1 0x8245A540 PC1.2 0x0069E800 PC1.1 0x006871C0 PC1.0 0x006874E0 XB1.0 ?.
    virtual void UpdatePosition();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069EE30 XB1.2.1 0x8245A830 PC1.2 0x0069EA00 PC1.1 0x006873A0 PC1.0 0x006876C0 XB1.0 ?.
    virtual void SaveGame(ActiveEffect* effect, TESObjectREFR* apTarget);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0069E730 XB1.2.1 0x8245A940 PC1.2 0x0069E300 PC1.1 0x00686920 PC1.0 0x00686C60 XB1.0 ?.
    virtual void LoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0069EF10 XB1.2.1 0x8245AA58 PC1.2 0x0069EAE0 PC1.1 0x00687470 PC1.0 0x00687790 XB1.0 ?.
    virtual void FinishInitLoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget, void* apData);

protected:
    bool bOwnPath;                    // 28. Name src: OR PDB
    bool b3rdPerson;                    // 29. Name src: OR PDB
public:
    UInt8 pad2A[2];                 // 2A. Name src: inferred
protected:
    const char* pFilename;              // 2C. Name src: OR PDB
    NiPointer<NiAVObject> spObject;      // 30. Name src: OR PDB
    NiPointer<NiAVObject> spTarget;      // 34. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const char* GetFilename() { return pFilename; }
#ifdef VIBLIVION
    NiAVObject* GetObject() const { return spObject; }
#endif
};

#endif
