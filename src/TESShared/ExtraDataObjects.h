// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ExtraDataObjects.h).

#ifndef TESSHARED_EXTRAACTION_H
#define TESSHARED_EXTRAACTION_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "TESShared/BSString.h"
#include "TESShared/ExtraDataList.h"

// Type location src: OR PDB.
// CLASS ExtraAction. Name src: EXE
class ExtraAction : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 0x00429D30 XB1.2.1 ? PC1.2 0x00429B40 PC1.1 0x00427B10 PC1.0 0x00427C00 XB1.0 ?.
    ExtraAction();
    // Locals src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    UInt8 eAction; // 0C. Name src: OR PDB
    TESObjectREFR* pActionRef; // 10. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAANIM_H
#define TESSHARED_EXTRAANIM_H

class Animation;

// Type location src: OR PDB.
// CLASS ExtraAnim. Name src: EXE
class ExtraAnim : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004298C0 XB1.2.1 ? PC1.2 0x004296D0 PC1.1 0x00427750 PC1.0 0x00427840 XB1.0 ?.
    ExtraAnim(Animation* value);
    // FUNCTION PC1.2.1 0x004298E0 XB1.2.1 ? PC1.2 0x004296F0 PC1.1 0x00428D50 PC1.0 0x00428E50 XB1.0 ?.
    virtual ~ExtraAnim();

    Animation* pAnimation; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRACHARGE_H
#define TESSHARED_EXTRACHARGE_H

// Type location src: OR PDB.
// CLASS ExtraCharge. Name src: EXE
class ExtraCharge : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00429EE0 XB1.2.1 ? PC1.2 0x00429CF0 PC1.1 0x00427F80 PC1.0 0x00428080 XB1.0 ?.
    ExtraCharge(float value = 0.0f);
    // Locals src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    float fCharge;     // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRACONTAINERCHANGES_H
#define TESSHARED_EXTRACONTAINERCHANGES_H

class InventoryChanges;

// Extra data of type 0x1A: the inventory changes of a reference.
// Type location src: OR PDB.
// CLASS ExtraContainerChanges. Name src: EXE
class ExtraContainerChanges : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042AEC0 XB1.2.1 0x82140070 PC1.2 0x0042ACD0 PC1.1 0x00429210 PC1.0 0x00429320 XB1.0 ?.
    ExtraContainerChanges(InventoryChanges* changes);
    // FUNCTION PC1.2.1 0x00429D70 XB1.2.1 ? PC1.2 0x00429B80 PC1.1 0x00429060 PC1.0 0x00429160 XB1.0 ?.
    virtual ~ExtraContainerChanges();

    InventoryChanges* pChanges;    // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRACOUNT_H
#define TESSHARED_EXTRACOUNT_H

// Extra data of type 0x2A: the stack count of a reference.
// Type location src: OR PDB.
// CLASS ExtraCount. Name src: EXE
class ExtraCount : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraCount(SInt16 count);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004290F0 XB1.2.1 0x8213F6F8 PC1.2 0x00428F00 PC1.1 0x00427D80 PC1.0 0x00427E80 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    SInt16 iCount;       // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRACRIMEGOLD_H
#define TESSHARED_EXTRACRIMEGOLD_H

// Extra data of type 0x3D: accumulated crime gold.
// Type location src: OR PDB.
// CLASS ExtraCrimeGold. Name src: EXE
class ExtraCrimeGold : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraCrimeGold(float gold);

    float fCrimeGold;         // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRADROPPEDITEMLIST_H
#define TESSHARED_EXTRADROPPEDITEMLIST_H

#include "TESShared/BSSimpleList.h"

class AlchemyItem;
class TESObjectREFR;

// Type location src: OR PDB.
// CLASS ExtraDroppedItemList. Name src: EXE
class ExtraDroppedItemList : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 0x0042A860 XB1.2.1 ? PC1.2 0x0042A670 PC1.1 0x004293C0 PC1.0 0x004294D0 XB1.0 ?.
    ExtraDroppedItemList();
    // FUNCTION PC1.2.1 0x0042A880 XB1.2.1 ? PC1.2 0x0042A690 PC1.1 0x004293E0 PC1.0 0x004294F0 XB1.0 ?.
    virtual ~ExtraDroppedItemList();

    // Items dropped by the reference.
    BSSimpleList<TESObjectREFR*> DroppedItemList; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAEDITORREFMOVEDATA_H
#define TESSHARED_EXTRAEDITORREFMOVEDATA_H

class TESObjectREFR;

// Extra data of type 0x57: the placement of a reference before an editor move.
// Type location src: OR PDB.
// CLASS ExtraEditorRefMoveData. Name src: EXE
class ExtraEditorRefMoveData : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042B090 XB1.2.1 ? PC1.2 0x0042AEA0 PC1.1 0x004295B0 PC1.0 0x004296C0 XB1.0 ?.
    ExtraEditorRefMoveData(TESObjectREFR* apRef);

    NiPoint3 realAngle;                         // 0C. Name src: OR PDB
    NiPoint3 realLocation;                         // 18. Name src: OR PDB
    NiPoint3 oldLocation;                       // 24. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAENABLESTATECHILDREN_H
#define TESSHARED_EXTRAENABLESTATECHILDREN_H

class TESObjectREFR;

// Type location src: OR PDB.
// CLASS ExtraEnableStateChildren. Name src: EXE
class ExtraEnableStateChildren : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 0x0042A600 XB1.2.1 ? PC1.2 0x0042A410 PC1.1 0x00429360 PC1.0 0x00429470 XB1.0 ?.
    ExtraEnableStateChildren();
    // FUNCTION PC1.2.1 0x0042A620 XB1.2.1 ? PC1.2 0x0042A430 PC1.1 0x00429380 PC1.0 0x00429490 XB1.0 ?.
    virtual ~ExtraEnableStateChildren();

    // References whose enable state follows this one.
    BSSimpleList<TESObjectREFR*> ChildList; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAENABLESTATEPARENT_H
#define TESSHARED_EXTRAENABLESTATEPARENT_H

// CLASS ExtraEnableStateParent. Name src: EXE
class TESObjectREFR;
// Type location src: OR PDB.
class ExtraEnableStateParent : public BSExtraData
{
public:
    // The XESP record: the parent form ID and the flags.
    // Type location src: FNV PDB.
    // CLASS ExtraEnableStateParent::EnableStateParentFileData. Name src: inferred
    struct EnableStateParentFileData
    {
        UInt32 iParentID;   // 00. Name src: OR PDB
        UInt8 cFlags;       // 04. Name src: OR PDB
    };

    // FUNCTION PC1.2.1 0x0042A5E0 XB1.2.1 ? PC1.2 0x0042A3F0 PC1.1 0x00428750 PC1.0 0x00428850 XB1.0 ?.
    ExtraEnableStateParent();
    // Locals src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsInverse();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetInverse(bool abInverse)
    {
        if (abInverse)
            cFlags |= 1;
        else
            cFlags &= ~1;
    }

    TESObjectREFR* pParent; // 0C. Name src: OR PDB
    UInt8 cFlags;                     // 10. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAFOLLOWER_H
#define TESSHARED_EXTRAFOLLOWER_H

class Actor;

// Type location src: OR PDB.
// CLASS ExtraFollower. Name src: EXE
class ExtraFollower : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 0x00429B20 XB1.2.1 ? PC1.2 0x00429930 PC1.1 0x00428EF0 PC1.0 0x00428FF0 XB1.0 ?.
    ExtraFollower();
    // FUNCTION PC1.2.1 0x00429BA0 XB1.2.1 ? PC1.2 0x004299B0 PC1.1 0x00428F70 PC1.0 0x00429070 XB1.0 ?.
    virtual ~ExtraFollower();

    // Actors following the reference.
    BSSimpleList<Actor*>* pActorlist; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAFRIENDHITLIST_H
#define TESSHARED_EXTRAFRIENDHITLIST_H

class Actor;

#include "TESShared/BSTimer.h"
// GLOBAL PC1.2.1 0x00B368A0 XB1.2.1 ? PC1.2 0x00B368A0 PC1.1 0x00AF5A10 PC1.0 0x00ADCBB0 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fFriendHitTimer;

// One friendly actor that hit the owner, with the hit count and the time since the first hit.
// Type location src: OR PDB.
// CLASS FriendHit. Name src: OR PDB
class FriendHit
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004298A0 XB1.2.1 ? PC1.2 0x004296B0 PC1.1 0x00428C80 PC1.0 0x00428D80 XB1.0 ?.
    FriendHit(TESObjectREFR* apref);
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    ~FriendHit();

    TESObjectREFR* pRef;   // 00. Name src: OR PDB
    UInt16 iHits;                     // 04. Name src: OR PDB
    float ftimer;     // 08. Name src: OR PDB
};

// Extra data of type 0x4E: friendly actors that recently hit the reference.
// Type location src: OR PDB.
// CLASS ExtraFriendHitList. Name src: EXE
class ExtraFriendHitList : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 0x0042A980 XB1.2.1 0x82140C78 PC1.2 0x0042A790 PC1.1 0x00429420 PC1.0 0x00429530 XB1.0 ?.
    ExtraFriendHitList();
    // FUNCTION PC1.2.1 0x0042AA00 XB1.2.1 ? PC1.2 0x0042A810 PC1.1 0x004294A0 PC1.0 0x004295B0 XB1.0 ?.
    virtual ~ExtraFriendHitList();

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042AA70 XB1.2.1 ? PC1.2 0x0042A880 PC1.1 0x004294F0 PC1.0 0x00429600 XB1.0 ?.
    void AddFriendHit(TESObjectREFR* apref);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042AAE0 XB1.2.1 ? PC1.2 0x0042A8F0 PC1.1 0x00429560 PC1.0 0x00429670 XB1.0 ?.
    SInt32 GetHitCount(TESObjectREFR* apref);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042AFC0 XB1.2.1 ? PC1.2 0x0042ADD0 PC1.1 0x00429810 PC1.0 0x00429920 XB1.0 ?.
    void RemoveFriendHit(TESObjectREFR* actor);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042AFF0 XB1.2.1 ? PC1.2 0x0042AE00 PC1.1 0x00429840 PC1.0 0x00429950 XB1.0 ?.
    void IncrementTimers(TESObjectREFR* actor);

    BSSimpleList<FriendHit*>* pListHits; // 0C. Name src: OR PDB
    typedef BSSimpleList<FriendHit*> FriendHitList;
};

#endif

#ifndef TESSHARED_EXTRAGHOST_H
#define TESSHARED_EXTRAGHOST_H

// Extra data of type 0x25: marks a reference as a ghost.
// Type location src: OR PDB.
// CLASS ExtraGhost. Name src: EXE
class ExtraGhost : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraGhost();
};

#endif

#ifndef TESSHARED_EXTRAGLOBAL_H
#define TESSHARED_EXTRAGLOBAL_H

class TESGlobal;

// Extra data of type 0x28.
// Type location src: OR PDB.
// CLASS ExtraGlobal. Name src: EXE
class ExtraGlobal : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraGlobal(TESGlobal* global);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00429050 XB1.2.1 0x8213F598 PC1.2 0x00428E60 PC1.1 0x00427CA0 PC1.0 0x00427DA0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    TESGlobal* pGlobal;  // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAHAGGLEAMOUNT_H
#define TESSHARED_EXTRAHAGGLEAMOUNT_H

// Type location src: OR PDB.
// CLASS ExtraHaggleAmount. Name src: EXE
class ExtraHaggleAmount : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraHaggleAmount(float value);
    float famount;     // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAHASNORUMORS_H
#define TESSHARED_EXTRAHASNORUMORS_H

// Type location src: OR PDB.
// CLASS ExtraHasNoRumors. Name src: EXE
class ExtraHasNoRumors : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraHasNoRumors(bool abVal);
    bool bNoRumors;    // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAHEADINGTARGET_H
#define TESSHARED_EXTRAHEADINGTARGET_H

class TESObjectREFR;

// Extra data holding the reference an actor turns towards.
// Type location src: OR PDB.
// CLASS ExtraHeadingTarget. Name src: EXE
class ExtraHeadingTarget : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042AB10 XB1.2.1 ? PC1.2 0x0042A920 PC1.1 0x00428CA0 PC1.0 0x00428DA0 XB1.0 ?.
    ExtraHeadingTarget(TESObjectREFR* apRef);
    virtual ~ExtraHeadingTarget();

    TESObjectREFR* pheadingtarget;      // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAHEALTH_H
#define TESSHARED_EXTRAHEALTH_H

// Extra data of type 0x2B: the current health of a reference.
// Type location src: OR PDB.
// CLASS ExtraHealth. Name src: EXE
class ExtraHealth : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraHealth(float value);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00429180 XB1.2.1 0x8213F850 PC1.2 0x00428F90 PC1.1 0x00427E30 PC1.0 0x00427F30 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    float fHealth;     // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAINFOGENERALTOPIC_H
#define TESSHARED_EXTRAINFOGENERALTOPIC_H

class TESObjectREFR;

// Dialogue data owned by ExtraInfoGeneralTopic.
class TESQuest;
class TESTopic;
class TESTopicInfo;
class DialogueResponse;

#include "Oblivion/Dialogue/MenuTopic.h"

// Type location src: OR PDB.
// CLASS ExtraInfoGeneralTopic. Name src: EXE
class ExtraInfoGeneralTopic : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042A140 XB1.2.1 ? PC1.2 0x00429F50 PC1.1 0x004281F0 PC1.0 0x004282F0 XB1.0 ?.
    ExtraInfoGeneralTopic(MenuTopic* value);
    // FUNCTION PC1.2.1 0x0042A0B0 XB1.2.1 ? PC1.2 0x00429EC0 PC1.1 0x00429130 PC1.0 0x00429250 XB1.0 ?.
    virtual ~ExtraInfoGeneralTopic();

    MenuTopic* pInfoGen;     // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAINVESTMENTGOLD_H
#define TESSHARED_EXTRAINVESTMENTGOLD_H

// Type location src: OR PDB.
// CLASS ExtraInvestmentGold. Name src: EXE
class ExtraInvestmentGold : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042A070 XB1.2.1 ? PC1.2 0x00429E80 PC1.1 0x004281B0 PC1.0 0x004282B0 XB1.0 ?.
    ExtraInvestmentGold(UInt32 value);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    UInt32 iGold; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAITEMDROPPER_H
#define TESSHARED_EXTRAITEMDROPPER_H

class TESObjectREFR;

// Extra data of type 0x41: the reference that dropped this item.
// Type location src: OR PDB.
// CLASS ExtraItemDropper. Name src: EXE
class ExtraItemDropper : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraItemDropper();

    TESObjectREFR* pDropper; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRALASTFINISHEDSEQUENCE_H
#define TESSHARED_EXTRALASTFINISHEDSEQUENCE_H

// Extra data of type 0x4A: the name of the last animation sequence that finished.
// Type location src: OR PDB.
// CLASS ExtraLastFinishedSequence. Name src: EXE
class ExtraLastFinishedSequence : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042A720 XB1.2.1 ? PC1.2 0x0042A530 PC1.1 0x00428A00 PC1.0 0x00428B00 XB1.0 ?.
    ExtraLastFinishedSequence(const char* name);
    // FUNCTION PC1.2.1 0x0042A7C0 XB1.2.1 ? PC1.2 0x0042A5D0 PC1.1 0x00428A80 PC1.0 0x00428B80 XB1.0 ?.
    virtual ~ExtraLastFinishedSequence();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004297F0 XB1.2.1 0x82140A48 PC1.2 0x00429600 PC1.1 0x00428AD0 PC1.0 0x00428BD0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    char* pLastSequenceName;         // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRALEVCREAMODIFIER_H
#define TESSHARED_EXTRALEVCREAMODIFIER_H

// Type location src: OR PDB.
// CLASS ExtraLevCreaModifier. Name src: EXE
class ExtraLevCreaModifier : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 0x0042A6C0 XB1.2.1 ? PC1.2 0x0042A4D0 PC1.1 0x004288D0 PC1.0 0x004289D0 XB1.0 ?.
    ExtraLevCreaModifier();
    // Locals src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    SInt32 iModifier; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRALEVELEDITEM_H
#define TESSHARED_EXTRALEVELEDITEM_H

// Extra data of type 0x36: the leveled list a reference was spawned from.
// Type location src: OR PDB.
// CLASS ExtraLeveledItem. Name src: EXE
class ExtraLeveledItem : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraLeveledItem(SInt32 aiIndex);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00429140 XB1.2.1 0x8213F7B0 PC1.2 0x00428F50 PC1.1 0x00427DD0 PC1.0 0x00427ED0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    SInt32 iIndex;    // 0C. Name src: OR PDB
    bool bdefault;    // 10. Name src: OR PDB
    UInt8 pad11[3]; // 11. Name src: inferred
};

#endif

#ifndef TESSHARED_EXTRALIGHT_H
#define TESSHARED_EXTRALIGHT_H

struct REFR_LIGHT;

// Type location src: OR PDB.
// CLASS ExtraLight. Name src: EXE
class ExtraLight : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00429970 XB1.2.1 ? PC1.2 0x00429780 PC1.1 0x004277F0 PC1.0 0x004278E0 XB1.0 ?.
    ExtraLight(REFR_LIGHT* value);
    // FUNCTION PC1.2.1 0x0042B150 XB1.2.1 ? PC1.2 0x0042AF60 PC1.1 0x004298D0 PC1.0 0x004299E0 XB1.0 ?.
    virtual ~ExtraLight();

    REFR_LIGHT* pLight;           // 0C. Name src: OR PDB
};

#endif

#ifndef GAME_EXTRALOCK_H
#define GAME_EXTRALOCK_H

#include "Types.h"
#include "SDK/BSMemory/MemoryHeap.h"

class TESForm;

// Lock of a reference.
// Type location src: OR PDB.
// CLASS REFR_LOCK. Name src: OR PDB
struct REFR_LOCK
{
    // Lock level value of a lock level index.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00429A30 XB1.2.1 0x8213ED90 PC1.2 0x00429840 PC1.1 0x004278C0 PC1.0 0x004279B0 XB1.0 ?.
    static SInt32 EnumToNumericValue(LOCK_LEVEL aeVal);
    // Record as stored in the file, with the key as a form ID.
    // Type location src: inferred.
    // CLASS REFR_LOCK::ReadWriteData. Name src: OR PDB
    struct ReadWriteData
    {
        char cBaseLevel;                // 00. Name src: OR PDB
        UInt32 pKey;                    // 04. Name src: OR PDB
        char cFlags;                    // 08. Name src: OR PDB
    };

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    REFR_LOCK() : cBaseLevel(0), pKey(0), cFlags(0) {}
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00428E70 XB1.2.1 ? PC1.2 0x00428C80 PC1.1 0x00427860 PC1.0 0x00427950 XB1.0 ?.
    bool IsLocked();
    // Lock level, raised by the player's level for leveled locks.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00429990 XB1.2.1 0x8213EC50 PC1.2 0x004297A0 PC1.1 0x00427810 PC1.0 0x00427900 XB1.0 ?.
    SInt32 GetLevel();
    // Difficulty tier of the current lock level.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0042ACD0 XB1.2.1 ? PC1.2 0x0042AAE0 PC1.1 0x00428E30 PC1.0 0x00428F30 XB1.0 ?.
    LOCK_LEVEL GetLockLevel();
    // Difficulty tier (0-5) of a lock level, from the lock level thresholds. Name src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004299E0 XB1.2.1 0x8213ED10 PC1.2 0x004297F0 PC1.1 0x00427870 PC1.0 0x00427960 XB1.0 ?.
    static LOCK_LEVEL NumericValueToEnum(SInt32 level);

    char cBaseLevel;                    // 00. Name src: OR PDB
    UInt8 pad01[3];                     // 01. Name src: inferred
    class TESKey* pKey;                      // 04. Name src: OR PDB
    char cFlags;                        // 08. Name src: OR PDB
    UInt8 pad09[3];                     // 09. Name src: inferred
};

// Lock record of saves and plugins before the trap field was dropped.
// Type location src: inferred.
// CLASS OLD_REFR_LOCK. Name src: OR PDB
struct OLD_REFR_LOCK
{
    // Record as stored in the file, with form IDs.
    // Type location src: inferred.
    // CLASS OLD_REFR_LOCK::ReadWriteData. Name src: OR PDB
    struct ReadWriteData
    {
        char cLevel;                    // 00. Name src: OR PDB
        UInt32 pKey;                    // 04. Name src: OR PDB
        UInt32 pTrap;                   // 08. Name src: OR PDB
        char cFlags;                    // 0C. Name src: OR PDB
    };

    char cLevel;                        // 00. Name src: OR PDB
    class TESKey* pKey;                 // 04. Name src: OR PDB
    class SpellItem* pTrap;             // 08. Name src: OR PDB
    char cFlags;                        // 0C. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS ExtraLock. Name src: EXE
class ExtraLock : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00429A80 XB1.2.1 ? PC1.2 0x00429890 PC1.1 0x00427910 PC1.0 0x00427A00 XB1.0 ?.
    ExtraLock(REFR_LOCK* apLock = 0);
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x00427930 PC1.0 0x00427A20 XB1.0 ?.
    virtual ~ExtraLock()
    {
        operator delete(pLock);
    }

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00429AA0 XB1.2.1 0x8213EE78 PC1.2 0x004298B0 PC1.1 0x00427970 PC1.0 0x00427A60 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00428E80 XB1.2.1 ? PC1.2 0x00428C90 PC1.1 0x00427950 PC1.0 0x00427A40 XB1.0 ?.
    void LockDoor();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00428E90 XB1.2.1 ? PC1.2 0x00428CA0 PC1.1 0x00427960 PC1.0 0x00427A50 XB1.0 ?.
    void UnLockDoor();

    REFR_LOCK* pLock;                     // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAMAPMARKER_H
#define TESSHARED_EXTRAMAPMARKER_H

#include "TESShared/MapMarkerData.h"

// Extra data of type 0x2E: map marker data of a reference.
// Type location src: OR PDB.
// CLASS ExtraMapMarker. Name src: EXE
class ExtraMapMarker : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00429CA0 XB1.2.1 ? PC1.2 0x00429AB0 PC1.1 0x00427A90 PC1.0 0x00427B80 XB1.0 ?.
    ExtraMapMarker(MapMarkerData* value);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00428F00 XB1.2.1 0x8213F208 PC1.2 0x00428D10 PC1.1 0x00427AB0 PC1.0 0x00427BA0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);
    // FUNCTION PC1.2.1 0x00429CC0 XB1.2.1 ? PC1.2 0x00429AD0 PC1.1 0x00429000 PC1.0 0x00429100 XB1.0 ?.
    virtual ~ExtraMapMarker();

    MapMarkerData* pMapData;    // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAMERCHANTCONTAINER_H
#define TESSHARED_EXTRAMERCHANTCONTAINER_H

// Type location src: OR PDB.
// CLASS ExtraMerchantContainer. Name src: EXE
class ExtraMerchantContainer : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 0x0042A680 XB1.2.1 ? PC1.2 0x0042A490 PC1.1 0x00428810 PC1.0 0x00428910 XB1.0 ?.
    ExtraMerchantContainer();
    // Locals src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    TESObjectREFR* pContainer; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAOBLIVIONENTRY_H
#define TESSHARED_EXTRAOBLIVIONENTRY_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"

#include "TESShared/ExtraDataList.h"

class Animation;

// The animation group and time saved with a reference.
// Type location src: inferred.
// CLASS ANIM_SAVE_DATA. Name src: OR PDB
struct ANIM_SAVE_DATA
{
    UInt16 eGroup; // 00. Name src: OR PDB
    float fTime;   // 04. Name src: OR PDB
};

// Extra data of type 0x34.
// Type location src: FNV PDB.
// CLASS ExtraAnimSave. Name src: OR PDB
class ExtraAnimSave : public BSExtraData
{
public:
    virtual ~ExtraAnimSave();

    ANIM_SAVE_DATA data; // 0C. Name src: OR PDB
};

class TESObjectREFR;

// Extra data of type 0x3E: position an Oblivion gate traveller returns to.
// Type location src: OR PDB.
// CLASS ExtraOblivionEntry. Name src: EXE
class ExtraOblivionEntry : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraOblivionEntry(TESObjectREFR* apActor, TESObjectREFR* apGate);
    // FUNCTION PC1.2.1 0x0042A510 XB1.2.1 ? PC1.2 0x0042A320 PC1.1 0x00428660 PC1.0 0x00428760 XB1.0 ?.
    ExtraOblivionEntry();

    NiPoint3 OblivionEntryCoord;       // 0C. Name src: OR PDB
    TESObjectREFR* pOblivionEntryGate; // 18. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAORIGINALREFERENCE_H
#define TESSHARED_EXTRAORIGINALREFERENCE_H

// Type location src: OR PDB.
// CLASS ExtraOriginalReference. Name src: EXE
class ExtraOriginalReference : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00429DE0 XB1.2.1 ? PC1.2 0x00429BF0 PC1.1 0x00427BA0 PC1.0 0x00427C90 XB1.0 ?.
    ExtraOriginalReference(TESObjectREFR* value);
    // Locals src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    class TESObjectREFR* pReference; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAOWNERSHIP_H
#define TESSHARED_EXTRAOWNERSHIP_H

class TESForm;

// Extra data of type 0x27.
// Type location src: OR PDB.
// CLASS ExtraOwnership. Name src: EXE
class ExtraOwnership : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraOwnership(TESForm* owner);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00429000 XB1.2.1 0x8213F4E8 PC1.2 0x00428E10 PC1.1 0x00427C30 PC1.0 0x00427D30 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    TESForm* pOwner;     // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAPACKAGE_H
#define TESSHARED_EXTRAPACKAGE_H

class TESPackage;
class TESObjectREFR;

// Extra data of type 0x1F: the package a reference is running.
// Type location src: OR PDB.
// CLASS ExtraPackage. Name src: EXE
class ExtraPackage : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraPackage(TESPackage* package, SInt32 aiIndex, TESObjectREFR* ref, bool abComplete, bool abActivated);

    TESPackage* pPack;              // 0C. Name src: OR PDB
    SInt32 iindex;                   // 10. Name src: OR PDB
    TESObjectREFR* pTarg;           // 14. Name src: OR PDB
    bool bActionComplete;                     // 18. Name src: OR PDB
    bool bActivated;                    // 19. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAPACKAGESTARTLOCATION_H
#define TESSHARED_EXTRAPACKAGESTARTLOCATION_H

class TESWorldSpace;
class TESObjectCELL;

// CLASS ExtraPackageStartLocation. Name src: EXE
// Package start location: the world or interior cell plus position and z rotation.
// Type location src: FNV PDB.
// CLASS WORLD_LOCATION. Name src: OR PDB
struct WORLD_LOCATION
{
    // The XPSL record: the location form ID, position and z rotation.
    // Type location src: inferred.
    // CLASS WORLD_LOCATION::ReadWriteData. Name src: OR PDB
    struct ReadWriteData
    {
        UInt32 pLocationForm;   // 00. Name src: OR PDB
        NiPoint3 locPt;         // 04. Name src: OR PDB
        float fZRot;            // 10. Name src: OR PDB
    };

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    WORLD_LOCATION() : pLocationForm(0), fZRot(0.0f)
    {
        locPt.x = 0.0f;
        locPt.y = 0.0f;
        locPt.z = 0.0f;
    }

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    WORLD_LOCATION(TESForm* apLocationForm, const NiPoint3& aPt, float afZRot)
        : pLocationForm(apLocationForm), locPt(aPt), fZRot(afZRot) {}

    TESForm* pLocationForm; // 00. Name src: OR PDB
    NiPoint3 locPt;         // 04. Name src: OR PDB
    float fZRot;            // 10. Name src: OR PDB
};

// Type location src: OR PDB.
class ExtraPackageStartLocation : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042AE70 XB1.2.1 0x821C57D0 PC1.2 0x0042AC80 PC1.1 0x004291B0 PC1.0 0x004292D0 XB1.0 ?.
    ExtraPackageStartLocation(TESWorldSpace* apWorld, TESObjectCELL* apIntCell, const NiPoint3& aPt, float afzrotation);
    // Locals src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    WORLD_LOCATION worldLoc;   // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAPERSISTENTCELL_H
#define TESSHARED_EXTRAPERSISTENTCELL_H

class TESObjectCELL;

// Extra data of type 0x11: the cell a persistent reference really lives in.
// Type location src: OR PDB.
// CLASS ExtraPersistentCell. Name src: EXE
class ExtraPersistentCell : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraPersistentCell(TESObjectCELL* cell);

    TESObjectCELL* pPersistentCell; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAPERSUASIONPERCENT_H
#define TESSHARED_EXTRAPERSUASIONPERCENT_H

// Type location src: OR PDB.
// CLASS ExtraPersuasionPercent. Name src: EXE
class ExtraPersuasionPercent : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 0x0042A6E0 XB1.2.1 ? PC1.2 0x0042A4F0 PC1.1 0x00428930 PC1.0 0x00428A30 XB1.0 ?.
    ExtraPersuasionPercent();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    float fpercent;      // 0C. Name src: OR PDB
    float fTimeStamp;      // 10. Name src: OR PDB
    char iday;      // 14. Name src: OR PDB
    UInt8 pad15[3];   // 15. Name src: inferred
    CALENDAR_MONTH imonth;     // 18 calendar month. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAPOISON_H
#define TESSHARED_EXTRAPOISON_H

// Type location src: OR PDB.
// CLASS ExtraPoison. Name src: EXE
class ExtraPoison : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042A700 XB1.2.1 ? PC1.2 0x0042A510 PC1.1 0x004289A0 PC1.0 0x00428AA0 XB1.0 ?.
    ExtraPoison(AlchemyItem* apPoison);
    // Locals src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    AlchemyItem* pPoison; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAQUICKKEY_H
#define TESSHARED_EXTRAQUICKKEY_H

// Type location src: OR PDB.
// CLASS ExtraQuickKey. Name src: EXE
class ExtraQuickKey : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042A090 XB1.2.1 ? PC1.2 0x00429EA0 PC1.1 0x004281D0 PC1.0 0x004282D0 XB1.0 ?.
    ExtraQuickKey(char acValue);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    char cquickkey; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRARAGDOLLDATA_H
#define TESSHARED_EXTRARAGDOLLDATA_H

class RagDollData;

// Extra data of type 0x19: the saved ragdoll pose of a dead actor.
// Type location src: OR PDB.
// CLASS ExtraRagDollData. Name src: EXE
class ExtraRagDollData : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 0x0042A300 XB1.2.1 ? PC1.2 0x0042A110 PC1.1 0x004284F0 PC1.0 0x004285F0 XB1.0 ?.
    ExtraRagDollData();
    // FUNCTION PC1.2.1 0x0042A320 XB1.2.1 ? PC1.2 0x0042A130 PC1.1 0x00429230 PC1.0 0x00429340 XB1.0 ?.
    virtual ~ExtraRagDollData();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00429560 XB1.2.1 0x82140280 PC1.2 0x00429370 PC1.1 0x00428510 PC1.0 0x00428610 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    RagDollData* pRagDollData;  // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRARANDOMTELEPORTMARKER_H
#define TESSHARED_EXTRARANDOMTELEPORTMARKER_H

// Type location src: OR PDB.
// CLASS ExtraRandomTeleportMarker. Name src: EXE
class ExtraRandomTeleportMarker : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 0x0042A660 XB1.2.1 ? PC1.2 0x0042A470 PC1.1 0x004287B0 PC1.0 0x004288B0 XB1.0 ?.
    ExtraRandomTeleportMarker();
    // Locals src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    TESObjectREFR* pMarker; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRARANK_H
#define TESSHARED_EXTRARANK_H

// Extra data of type 0x29.
// Type location src: OR PDB.
// CLASS ExtraRank. Name src: EXE
class ExtraRank : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraRank(SInt32 rank);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004290A0 XB1.2.1 0x8213F648 PC1.2 0x00428EB0 PC1.1 0x00427D10 PC1.0 0x00427E10 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    SInt32 iRank;        // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAREFERENCEPOINTER_H
#define TESSHARED_EXTRAREFERENCEPOINTER_H

class TESObjectREFR;

// Extra data of type 0x22: a pointer to another reference.
// Type location src: OR PDB.
// CLASS ExtraReferencePointer. Name src: EXE
class ExtraReferencePointer : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraReferencePointer(TESObjectREFR* ref);

    TESObjectREFR* pRef; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAREFRACTIONPROPERTY_H
#define TESSHARED_EXTRAREFRACTIONPROPERTY_H

// Extra data of type 0x51: the refraction strength of a reference.
// Type location src: OR PDB.
// CLASS ExtraRefractionProperty. Name src: EXE
class ExtraRefractionProperty : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraRefractionProperty(float refraction);

    float fRefractionPower; // 0C  Name src: FNV PDB. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRARUNONCEPACKS_H
#define TESSHARED_EXTRARUNONCEPACKS_H

class TESPackage;

// A run-once package and the time it ran.
// Type location src: inferred.
// CLASS RunOncePackage. Name src: OR PDB
struct RunOncePackage
{
    TESPackage* pPackage;   // 00. Name src: OR PDB
    char cday;              // 04. Name src: OR PDB
    UInt8 pad05[3];         // 05. Name src: inferred
};

// Type location src: OR PDB.
// CLASS ExtraRunOncePacks. Name src: EXE
class ExtraRunOncePacks : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 0x0042A3B0 XB1.2.1 ? PC1.2 0x0042A1C0 PC1.1 0x004285F0 PC1.0 0x004286F0 XB1.0 ?.
    ExtraRunOncePacks();
    // FUNCTION PC1.2.1 0x0042A3D0 XB1.2.1 ? PC1.2 0x0042A1E0 PC1.1 0x00429290 PC1.0 0x004293A0 XB1.0 ?.
    virtual ~ExtraRunOncePacks();

    // Sets the flag of a run-once package, adding it to the list when missing.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0042A440 XB1.2.1 0x821404A0 PC1.2 0x0042A250 PC1.1 0x004292E0 PC1.0 0x004293F0 XB1.0 ?.
    void AddRunOncePack(TESPackage* apPack, char acDay);

    BSSimpleList<RunOncePackage*>* pPackageList; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRASAVEDMOVEMENTDATA_H
#define TESSHARED_EXTRASAVEDMOVEMENTDATA_H

// Type location src: OR PDB.
// CLASS ExtraSavedMovementData. Name src: EXE
class ExtraSavedMovementData : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 0x0042A8C0 XB1.2.1 ? PC1.2 0x0042A6D0 PC1.1 0x00428BD0 PC1.0 0x00428CD0 XB1.0 ?.
    ExtraSavedMovementData();
    // FUNCTION PC1.2.1 0x0042A8F0 XB1.2.1 ? PC1.2 0x0042A700 PC1.1 0x00428C00 PC1.0 0x00428D00 XB1.0 ?.
    virtual ~ExtraSavedMovementData();

    UInt8 cVersion;                   // 0C. Name src: OR PDB
    UInt8 pad0D[3];  // Name src: inferred
    // Saved movement buffers, allocated from g_formHeap. Names unknown.
    void* pAnimationBuffer;                    // 10. Name src: OR PDB
    void* pAttachedAnimationBuffer;                    // 14. Name src: OR PDB
    void* pHavokBuffer;                    // 18. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRASCALE_H
#define TESSHARED_EXTRASCALE_H

// Type location src: OR PDB.
// CLASS ExtraScale. Name src: EXE
class ExtraScale : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00429FB0 XB1.2.1 ? PC1.2 0x00429DC0 PC1.1 0x00428090 PC1.0 0x00428190 XB1.0 ?.
    ExtraScale(float afScale);
    // Locals src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    float fScale;      // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRASCRIPT_H
#define TESSHARED_EXTRASCRIPT_H

class Script;
class ScriptLocals;

// Type location src: OR PDB.
// CLASS ExtraScript. Name src: EXE
class ExtraScript : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00429F20 XB1.2.1 ? PC1.2 0x00429D30 PC1.1 0x00428070 PC1.0 0x00428170 XB1.0 ?.
    ExtraScript(Script* script);
    // FUNCTION PC1.2.1 0x00429F40 XB1.2.1 ? PC1.2 0x00429D50 PC1.1 0x004290C0 PC1.0 0x004291E0 XB1.0 ?.
    virtual ~ExtraScript();

    Script* pScript;                 // 0C. Name src: OR PDB
    ScriptLocals* pScriptVars;     // 10. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRASEED_H
#define TESSHARED_EXTRASEED_H

// Type location src: OR PDB.
// CLASS ExtraSeed. Name src: EXE
class ExtraSeed : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042A160 XB1.2.1 ? PC1.2 0x00429F70 PC1.1 0x004282B0 PC1.0 0x004283B0 XB1.0 ?.
    ExtraSeed(UInt8 value);
    // Locals src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    UInt8 iSeed; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRASOUL_H
#define TESSHARED_EXTRASOUL_H

// Type location src: OR PDB.
// CLASS ExtraSoul. Name src: EXE
class ExtraSoul : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00429F00 XB1.2.1 ? PC1.2 0x00429D10 PC1.1 0x00428000 PC1.0 0x00428100 XB1.0 ?.
    ExtraSoul(SOUL_LEVEL aeSoul);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    char cSoul; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRASOUND_H
#define TESSHARED_EXTRASOUND_H

class TESGameSoundHandle;

// Type location src: OR PDB.
// CLASS ExtraSound. Name src: EXE
class ExtraSound : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042AB70 XB1.2.1 ? PC1.2 0x0042A980 PC1.1 0x00428D10 PC1.0 0x00428E10 XB1.0 ?.
    ExtraSound(TESGameSoundHandle* apSound);
    // FUNCTION PC1.2.1 0x0042AB90 XB1.2.1 ? PC1.2 0x0042A9A0 PC1.1 0x00429650 PC1.0 0x00429760 XB1.0 ?.
    virtual ~ExtraSound();

    TESGameSoundHandle* pHandle;                // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRASTARTINGPOSITION_H
#define TESSHARED_EXTRASTARTINGPOSITION_H

class TESObjectREFR;

// Position and rotation of a reference.
// Type location src: inferred.
// CLASS FILE_POS_ROT. Name src: OR PDB
struct FILE_POS_ROT
{
    NiPoint3 pos;                   // 00. Name src: OR PDB
    NiPoint3 rot;                   // 0C. Name src: OR PDB
};

// Extra data of type 0x14: a reference's starting position and rotation.
// Type location src: OR PDB.
// CLASS ExtraStartingPosition. Name src: EXE
class ExtraStartingPosition : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraStartingPosition(TESObjectREFR* ref);

    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00428DA0 XB1.2.1 0x8213EB00 PC1.2 0x00428BB0 PC1.1 0x00427770 PC1.0 0x00427860 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    FILE_POS_ROT startPosition;       // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRATELEPORT_H
#define TESSHARED_EXTRATELEPORT_H

class DoorTeleportData;

// Extra data of type 0x32: the destination of a load door.
// Type location src: OR PDB.
// CLASS ExtraTeleport. Name src: EXE
class ExtraTeleport : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00429C10 XB1.2.1 ? PC1.2 0x00429A20 PC1.1 0x00427A10 PC1.0 0x00427B00 XB1.0 ?.
    ExtraTeleport(DoorTeleportData* data);
    // FUNCTION PC1.2.1 0x00429C30 XB1.2.1 ? PC1.2 0x00429A40 PC1.1 0x00428FA0 PC1.0 0x004290A0 XB1.0 ?.
    virtual ~ExtraTeleport();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00428EA0 XB1.2.1 0x8213F058 PC1.2 0x00428CB0 PC1.1 0x00427A30 PC1.0 0x00427B20 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    DoorTeleportData* pTeleportData; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRATIMELEFT_H
#define TESSHARED_EXTRATIMELEFT_H

// Type location src: OR PDB.
// CLASS ExtraTimeLeft. Name src: EXE
class ExtraTimeLeft : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraTimeLeft(float time);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00429230 XB1.2.1 0x8213F9B0 PC1.2 0x00429040 PC1.1 0x00427F20 PC1.0 0x00428020 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    float fTime;                     // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRATRAVELHORSE_H
#define TESSHARED_EXTRATRAVELHORSE_H

// Type location src: OR PDB.
// CLASS ExtraTravelHorse. Name src: EXE
class ExtraTravelHorse : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 0x0042A6A0 XB1.2.1 ? PC1.2 0x0042A4B0 PC1.1 0x00428870 PC1.0 0x00428970 XB1.0 ?.
    ExtraTravelHorse();
#ifdef VIBLIVION
    virtual ~ExtraTravelHorse();
    void LinkTravelHorse();
    void UnlinkTravelHorse();
    static void ClearTravelHorse(TESObjectREFR* apTarget);
#endif
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    TESObjectREFR* pHorse; // 0C. Name src: OR PDB
#ifdef VIBLIVION
    ExtraTravelHorse* pPrevTravelHorse;
    ExtraTravelHorse* pNextTravelHorse;
#endif
};

#endif

#ifndef TESSHARED_EXTRATRESPASSPACKAGE_H
#define TESSHARED_EXTRATRESPASSPACKAGE_H

class TESPackage;

// Type location src: OR PDB.
// CLASS ExtraTresPassPackage. Name src: EXE
class ExtraTresPassPackage : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0042A1E0 XB1.2.1 ? PC1.2 0x00429FF0 PC1.1 0x004283E0 PC1.0 0x004284E0 XB1.0 ?.
    ExtraTresPassPackage(TrespassPackage* value);
    // FUNCTION PC1.2.1 0x0042A200 XB1.2.1 0x821400D0 PC1.2 0x0042A010 PC1.1 0x00428400 PC1.0 0x00428500 XB1.0 ?.
    virtual ~ExtraTresPassPackage();

    class TrespassPackage* pPack; // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAUSES_H
#define TESSHARED_EXTRAUSES_H

// Extra data of type 0x2C: the remaining uses of a reference.
// Type location src: OR PDB.
// CLASS ExtraUses. Name src: EXE
class ExtraUses : public BSExtraData
{
public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraUses(UInt8 value);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004291E0 XB1.2.1 0x8213F900 PC1.2 0x00428FF0 PC1.1 0x00427EB0 PC1.0 0x00427FB0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    UInt8 cUses;       // 0C. Name src: OR PDB
};

#endif

#ifndef TESSHARED_EXTRAWORN_H
#define TESSHARED_EXTRAWORN_H

// Extra data of type 0x1B: the item is worn.
// Type location src: OR PDB.
// CLASS ExtraWorn. Name src: EXE
class ExtraWorn : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraWorn();
};

#endif

#ifndef TESSHARED_EXTRAWORNLEFT_H
#define TESSHARED_EXTRAWORNLEFT_H

// Extra data of type 0x1C: the item is worn in the left hand.
// Type location src: OR PDB.
// CLASS ExtraWornLeft. Name src: EXE
class ExtraWornLeft : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraWornLeft();
};

#endif

#ifndef TESSHARED_EXTRAXTARGET_H
#define TESSHARED_EXTRAXTARGET_H

// Type location src: OR PDB.
// CLASS ExtraXTarget. Name src: EXE
class ExtraXTarget : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 0x0042A820 XB1.2.1 ? PC1.2 0x0042A630 PC1.1 0x00428B50 PC1.0 0x00428C50 XB1.0 ?.
    ExtraXTarget();
    // Locals src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    virtual bool Compare(BSExtraData* other);

    TESObjectREFR* pTarget; // 0C. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS ExtraBoundArmor. Name src: EXE
class ExtraBoundArmor : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraBoundArmor();
};

// Type location src: OR PDB.
// CLASS ExtraCannotWear. Name src: EXE
class ExtraCannotWear : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraCannotWear();
};

// Type location src: OR PDB.
// CLASS ExtraDistantData. Name src: EXE
class ExtraDistantData : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraDistantData();

    NiPoint3 LandNormal;            // 0C. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS ExtraLeveledCreature. Name src: EXE
class ExtraLeveledCreature : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraLeveledCreature();
};

// Type location src: OR PDB.
// CLASS ExtraStartingWorldOrCell. Name src: EXE
class ExtraStartingWorldOrCell : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraStartingWorldOrCell();

    TESForm* pStartingWorldOrCell;  // 0C. Name src: OR PDB
};

// Type location src: OR PDB.
// CLASS ExtraUsedMarkers. Name src: EXE
class ExtraUsedMarkers : public BSExtraData
{
public:
    // FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
    ExtraUsedMarkers();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004295D0 XB1.2.1 ? PC1.2 0x004293E0 PC1.1 0x004285A0 PC1.0 0x004286A0 XB1.0 ?.
    bool GetMarkerUsed(UInt32 aiMarkerIndex);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004295F0 XB1.2.1 ? PC1.2 0x00429400 PC1.1 0x004285C0 PC1.0 0x004286C0 XB1.0 ?.
    void SetMarkerUsed(UInt32 aiMarkerIndex, bool abVal);

    UInt32 iUsedMarkers;      // 0C. Name src: OR PDB
};

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"

class NiPointLight;

// Light of a reference: its point light and the dimmer it fades toward.
// Type location src: OR PDB.
// CLASS REFR_LIGHT. Name src: OR PDB
struct REFR_LIGHT
{
    NiPointer<NiPointLight> spLight;    // 00. Name src: OR PDB
    float fWantDimmer;                  // 04. Name src: OR PDB
};

#endif
