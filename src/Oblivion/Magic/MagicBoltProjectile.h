// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Magic/MagicBoltProjectile.h).
#ifndef OBLIVION_MAGICBOLTPROJECTILE_H
#define OBLIVION_MAGICBOLTPROJECTILE_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Types.h"

class NiNode;
class bhkRigidBody;
class BoltShaderProperty;

class TESGameSoundHandle;

// Loaded state kept in pAreaBolts until the load finishes.
// Type location src: FNV PDB.
// CLASS BoltSavedData. Name src: OR PDB
struct BoltSavedData
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BoltSavedData() : pAreaBoltData(0) {}

    NiPoint3 StartingLocation;               // 00. Name src: OR PDB
    NiQuaternion Rotation;      // 0C. Name src: OR PDB
    float fBoltTimer;                // 1C. Name src: OR PDB
    UInt32* pAreaBoltData;           // 20 count, then the bolt reference IDs. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS MagicBoltProjectile. Name src: EXE
class MagicBoltProjectile : public MagicProjectile
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum State
    {
        TRUNK = 0,
        BRANCH = 1,
        PERSIST = 2,
    };
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x006988A0 XB1.2.1 0x82450498 PC1.2 0x00698200 PC1.1 0x006813D0 PC1.0 0x006816F0 XB1.0 ?.
    MagicBoltProjectile(MagicCaster* apCaster, MagicItem* apSpell, EffectItem* apDominantEffect,
        EffectSetting* apAVEffect, NiPoint3 aOrigin, NiPoint3 aRotation);
    // FUNCTION PC1.2.1 0x00696AA0 XB1.2.1 0x82450358 PC1.2 0x00696400 PC1.1 0x0067F470 PC1.0 0x0067F790 XB1.0 ?.
    MagicBoltProjectile();
    // FUNCTION PC1.2.1 0x00698C00 XB1.2.1 0x824507F0 PC1.2 0x00698560 PC1.1 0x006816F0 PC1.0 0x00681A10 XB1.0 ?.
    virtual ~MagicBoltProjectile();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00696760 XB1.2.1 0x82452710 PC1.2 0x006960C0 PC1.1 0x0067F2A0 PC1.0 0x0067F5C0 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006967B0 XB1.2.1 0x824527B0 PC1.2 0x00696110 PC1.1 0x00680080 PC1.0 0x006803A0 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00696920 XB1.2.1 0x82452990 PC1.2 0x00696280 PC1.1 0x0067F2F0 PC1.0 0x0067F610 XB1.0 ?.
    virtual void LoadGame(UInt32 mask, UInt32 unk);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x006974F0 XB1.2.1 0x82452BE0 PC1.2 0x00696E50 PC1.1 0x00680200 PC1.0 0x00680520 XB1.0 ?.
    virtual void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00698410 XB1.2.1 0x824521F8 PC1.2 0x00697D70 PC1.1 0x00680FC0 PC1.0 0x006812E0 XB1.0 ?.
    void InitHavok();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00697680 XB1.2.1 0x82452D90 PC1.2 0x00696FE0 PC1.1 0x00680350 PC1.0 0x00680670 XB1.0 ?.
    virtual void FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006970A0 XB1.2.1 0x82451990 PC1.2 0x00696A00 PC1.1 0x0067FCB0 PC1.0 0x0067FFD0 XB1.0 ?.
    virtual void Collide(NiPoint3 aContactPoint, bhkRigidBody* apTargetBody, TESObjectREFR* apCollidee, bool abFizzle);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00696CE0 XB1.2.1 0x82450C60 PC1.2 0x00696640 PC1.1 0x0067F680 PC1.0 0x0067F9A0 XB1.0 ?.
    void Init3D();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006965C0 XB1.2.1 0x824510E8 PC1.2 0x00695F20 PC1.1 0x0067FB30 PC1.0 0x0067FE50 XB1.0 ?.
    virtual bool PostProcess();
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00697A80 XB1.2.1 0x824512E0 PC1.2 0x006973E0 PC1.1 0x006806D0 PC1.0 0x006809F0 XB1.0 ?.
    virtual void Update(float afDelta);

    // Secondary bolt of an area effect.
    // Type location src: inferred.
    // CLASS AreaBolt. Name src: OR PDB
    struct AreaBolt
    {
        NiPointer<BoltShaderProperty> spBoltProperty; // 00. Name src: OR PDB
        NiPointer<NiNode> spBoltNode;       // 04. Name src: OR PDB
        NiPoint3 SourceLoc;                // 08. Name src: OR PDB
        NiPointer<NiAVObject> spSource; // 14. Name src: OR PDB
        NiPointer<NiAVObject> spTarget;  // 18. Name src: OR PDB
        AreaBolt* pNext;                // 1C. Name src: OR PDB

        // FUNCTION PC1.2.1 0x00696C00 XB1.2.1 0x82450BE0 PC1.2 0x00696560 PC1.1 0x0067F5B0 PC1.0 0x0067F8D0 XB1.0 ?.
        ~AreaBolt();
    };

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x006980B0 XB1.2.1 0x82451E70 PC1.2 0x00697A10 PC1.1 0x00680CA0 PC1.0 0x00680FC0 XB1.0 ?.
    virtual void AddAreaTarget(MagicTarget* apTarget, ActiveEffect* apActiveEffect);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00696460 XB1.2.1 0x82450FA0 PC1.2 0x00695DC0 PC1.1 0x0067FA10 PC1.0 0x0067FD30 XB1.0 ?.
    void UpdateBranch(float afDelta, AreaBolt* apBolt);
#ifdef VIBLIVION
    // Accessors used by SimInterp::ScopedPresentation to interpolate secondary AreaBolt branches and keep 1st-person
    // shock bolts anchored to the presented casting hand during 0 ms sub-tick mouse turns.
    State GetBoltState() const { return eState; }
    AreaBolt* GetAreaBolts() const { return pAreaBolts; }
    NiNode* GetBoltNode() const { return spBoltNode; }
    NiAVObject* GetBoltTargetNode() const { return spTarget; }
#endif

private:
    NiPointer<class BoltShaderProperty> spBoltProperty;         // 7C. Name src: OR PDB
    MagicBoltProjectile::State eState;                   // 80. Name src: OR PDB
    AreaBolt* pAreaBolts;           // 84. Name src: OR PDB
    NiPointer<NiNode> spBoltNode;        // 88. Name src: OR PDB
    NiPointer<NiAVObject> spSource; // 8C. Name src: OR PDB
    NiPointer<NiAVObject> spTarget;  // 90. "Bip01 Spine2" of unk98. Name src: OR PDB
    NiPointer<NiNode> spSoundNode;    // 94. Name src: OR PDB
    TESObjectREFR* pTarget;           // 98. Name src: OR PDB
    TESGameSoundHandle* pSound;     // 9C. Name src: OR PDB
    float fCollideTime;                    // A0. Name src: OR PDB
};

#endif
