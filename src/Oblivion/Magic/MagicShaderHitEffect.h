// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicShaderHitEffect.h).
#ifndef OBLIVION_MAGICSHADERHITEFFECT_H
#define OBLIVION_MAGICSHADERHITEFFECT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Oblivion/Magic/MagicHitEffect.h"
#include "TESShared/Magic/MagicSystem.h"
#include "TESShared/TempEffects/BSTempEffect.h"
#include "BSShader/BSShaderProperty.h"

class ParticleShaderProperty;
class TESBoundObject;
class NiObject;

class TESEffectShader;

class TESObjectREFR;
class NiNode;
class NiAVObject;
class TESForm;

// Type location src: OR PDB.
// CLASS MagicShaderHitEffect. Name src: EXE
class MagicShaderHitEffect : public MagicHitEffect
{
    friend class MiddleHighProcess;
    friend class PlayerCharacter;
    friend class ProcessLists;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x007AFE90 XB1.2.1 ? PC1.2 F0x007BEA10 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
    virtual TEMP_EFFECT_TYPE GetType() { return MAGIC_HIT_EFFECT_SHADER; }
    // FUNCTION PC1.2.1 0x006A0980 XB1.2.1 0x8245C568 PC1.2 0x006A0560 PC1.1 0x00688D80 PC1.0 0x006890B0 XB1.0 ?.
    MagicShaderHitEffect(TESObjectREFR* apTarget, TESEffectShader* apEffectData, float afTime);
    // FUNCTION PC1.2.1 0x006A0700 XB1.2.1 0x8245C2F0 PC1.2 0x006A02E0 PC1.1 0x00688B30 PC1.0 0x00688E60 XB1.0 ?.
    MagicShaderHitEffect();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A0800 XB1.2.1 0x8245C408 PC1.2 0x006A03E0 PC1.1 0x00688C10 PC1.0 0x00688F40 XB1.0 ?.
    MagicShaderHitEffect(TESObjectREFR* apTarget, ActiveEffect* apEffect);
    // FUNCTION PC1.2.1 0x006A16D0 XB1.2.1 0x8245C3A8 PC1.2 0x006A12B0 PC1.1 0x00689B10 PC1.0 0x00689E40 XB1.0 ?.
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x006A07F0 XB1.2.1 0x8245E2C8 PC1.2 0x006A03D0 PC1.1 0x00688C00 PC1.0 0x00688F30 XB1.0 ?.
    NiDeclareRTTI;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006A10B0 XB1.2.1 0x8245D518 PC1.2 0x006A0C90 PC1.1 0x00689480 PC1.0 0x006897B0 XB1.0 ?.
    virtual bool Update(float afTimeDelta);
    // FUNCTION PC1.2.1 0x006A0AC0 XB1.2.1 0x8245C690 PC1.2 0x006A06A0 PC1.1 0x00688EB0 PC1.0 0x006891E0 XB1.0 ?.
    virtual ~MagicShaderHitEffect();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A0300 XB1.2.1 0x8245E028 PC1.2 0x0069FEE0 PC1.1 0x006889B0 PC1.0 0x00688CE0 XB1.0 ?.
    virtual bool CheckShouldSave();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    virtual UInt16 GetSaveSize();
#else
    virtual UInt32 GetSaveSize();
#endif
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A05B0 XB1.2.1 0x8245E0B8 PC1.2 0x006A0190 PC1.1 0x00688A00 PC1.0 0x00688D30 XB1.0 ?.
    virtual void SaveGame();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A0610 XB1.2.1 0x8245E140 PC1.2 0x006A01F0 PC1.1 0x00688A50 PC1.0 0x00688D80 XB1.0 ?.
    virtual bool LoadGame();
    // Creates the shader geometry and particles.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A16F0 XB1.2.1 0x8245C8F8 PC1.2 0x006A12D0 PC1.1 0x00689B30 PC1.0 0x00689E60 XB1.0 ?.
    virtual bool Init();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A1590 XB1.2.1 0x8245DC20 PC1.2 0x006A1170 PC1.1 0x006899E0 PC1.0 0x00689D10 XB1.0 ?.
    virtual void ClearTarget();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A12D0 XB1.2.1 0x8245D898 PC1.2 0x006A0EB0 PC1.1 0x006896F0 PC1.0 0x00689A20 XB1.0 ?.
    virtual void UpdatePosition();
protected:
    // Finds the node the shader follows.
    void GetAffectedScenegraph(bool& abActorRoot, bool& abSword, float& afSwordLength, NiAVObject*& apMembraneRoot, NiAVObject*& apParticleRoot);
public:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A0430 XB1.2.1 0x8245DDE0 PC1.2 0x006A0010 PC1.1 0x00688830 PC1.0 0x00688B50 XB1.0 ?.
    virtual void SaveGame(ActiveEffect* effect, TESObjectREFR* apTarget);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A04B0 XB1.2.1 0x8245DE88 PC1.2 0x006A0090 PC1.1 0x006888B0 PC1.0 0x00688BD0 XB1.0 ?.
    virtual void LoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A0540 XB1.2.1 0x8245DF88 PC1.2 0x006A0120 PC1.1 0x00688950 PC1.0 0x00688C80 XB1.0 ?.
    virtual void FinishInitLoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget, void* apData);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006A0400 XB1.2.1 0x8245DDA0 PC1.2 0x0069FFE0 PC1.1 0x00688800 PC1.0 0x00688B20 XB1.0 ?.
    virtual UInt16 GetSaveSize(ActiveEffect* apEffect, TESObjectREFR* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006A0350 XB1.2.1 ? PC1.2 0x0069FF30 PC1.1 0x00689650 PC1.0 0x00689980 XB1.0 ?.
    void ResetAlphaTimer();

protected:
    bool bWeaponEnchantment;                    // 28. Name src: OR PDB
public:
    UInt8 pad29[3];                 // 29. Name src: inferred
protected:
    MagicSystem::EffectID eActiveEffectID;                   // 2C. Name src: OR PDB
    TESBoundObject* pWornObject;                 // 30. Name src: OR PDB
    TESEffectShader* pEffectData;        // 34. Name src: OR PDB
    float fAlphaTimer;                    // 38. Name src: OR PDB
    NiPointer<ParticleShaderProperty> spParticleProperty;      // 3C. Name src: OR PDB
    NiPointer<NiNode> spParticleNode;      // 40. Name src: OR PDB
    bool b3rdPerson;                    // 44. Name src: OR PDB
public:
    UInt8 pad45[3];                 // 45. Name src: inferred
protected:
    NiPointer<BSShaderPPLightingProperty::TextureEffectData> spTexEffectData;      // 48. Name src: OR PDB
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069E2F0 XB1.2.1 ? PC1.2 F0x0069FED0 PC1.1 F0x006869D0 PC1.0 F0x00688C70 XB1.0 ?.
    virtual void InitLoadGame(ActiveEffect* apEffect, TESObjectREFR* apTarget);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetWeaponEnchantment();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetAlphaTimer() { return fAlphaTimer; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESEffectShader* GetEffectShader() { return pEffectData; }
#ifdef VIBLIVION
    // Exposes the outer particle aura node (enchanted weapon flames/frost/sparks and target spell hit particles)
    // to SimInterp so world-attached particle nodes interpolate smoothly across 60 Hz simulation ticks.
    NiNode* GetParticleNode() const { return spParticleNode; }
#endif
};

#endif
