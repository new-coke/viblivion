// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ExtraDataObjects.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRefObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/TrespassPackage.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <string.h>
#ifdef VIBLIVION
#include <mutex>
#endif
#include "TESShared/Animation.h"
#include "TESShared/InventoryChanges.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/ExtraDataObjects.h"
#include "TESShared/Package.h"
#include "TESShared/RagDollData.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TeleportData.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DA7C0 XB1.2.1 0x829DCC40 PC1.2 0x009DA4E0 PC1.1 0x0099CB10 PC1.0 0x0099A890 XB1.0 ?.
// DEST PC1.2.1 0x00A17920 XB1.2.1 0x82A172C8 PC1.2 0x00A17640 PC1.1 0x009EFB30 PC1.0 0x009DE4E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33880 XB1.2.1 0x82A7002C PC1.2 0x00B33880 PC1.1 0x00AEBA08 PC1.0 0x00AD5C08 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> fLeveledLockMult("fLeveledLockMult", 1.5f);
// INIT PC1.2.1 0x009DA7F0 XB1.2.1 ? PC1.2 0x009DA510 PC1.1 0x0099CB30 PC1.0 0x0099A8B0 XB1.0 ?.
// DEST PC1.2.1 0x00A17930 XB1.2.1 ? PC1.2 0x00A17650 PC1.1 0x009EFB40 PC1.0 0x009DE4F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33888 XB1.2.1 ? PC1.2 0x00B33888 PC1.1 0x00AEB9D8 PC1.0 0x00AD5BD8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sLockLevelNameVeryEasy("sLockLevelNameVeryEasy", "Very Easy");
// INIT PC1.2.1 0x009DA810 XB1.2.1 ? PC1.2 0x009DA530 PC1.1 0x0099CB50 PC1.0 0x0099A8D0 XB1.0 ?.
// DEST PC1.2.1 0x00A17940 XB1.2.1 ? PC1.2 0x00A17660 PC1.1 0x009EFB50 PC1.0 0x009DE500 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33890 XB1.2.1 ? PC1.2 0x00B33890 PC1.1 0x00AEB9E0 PC1.0 0x00AD5BE0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sLockLevelNameEasy("sLockLevelNameEasy", "Easy");
// INIT PC1.2.1 0x009DA830 XB1.2.1 ? PC1.2 0x009DA550 PC1.1 0x0099CB70 PC1.0 0x0099A8F0 XB1.0 ?.
// DEST PC1.2.1 0x00A17950 XB1.2.1 ? PC1.2 0x00A17670 PC1.1 0x009EFB60 PC1.0 0x009DE510 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33898 XB1.2.1 ? PC1.2 0x00B33898 PC1.1 0x00AEBA00 PC1.0 0x00AD5C00 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sLockLevelNameAverage("sLockLevelNameAverage", "Average");
// INIT PC1.2.1 0x009DA850 XB1.2.1 ? PC1.2 0x009DA570 PC1.1 0x0099CB90 PC1.0 0x0099A910 XB1.0 ?.
// DEST PC1.2.1 0x00A17960 XB1.2.1 ? PC1.2 0x00A17680 PC1.1 0x009EFB70 PC1.0 0x009DE520 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B338A0 XB1.2.1 ? PC1.2 0x00B338A0 PC1.1 0x00AEBA3C PC1.0 0x00AD5C3C XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sLockLevelNameHard("sLockLevelNameHard", "Hard");
// INIT PC1.2.1 0x009DA870 XB1.2.1 ? PC1.2 0x009DA590 PC1.1 0x0099CBB0 PC1.0 0x0099A930 XB1.0 ?.
// DEST PC1.2.1 0x00A17970 XB1.2.1 ? PC1.2 0x00A17690 PC1.1 0x009EFB80 PC1.0 0x009DE530 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B338A8 XB1.2.1 ? PC1.2 0x00B338A8 PC1.1 0x00AEB9E8 PC1.0 0x00AD5BE8 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sLockLevelNameVeryHard("sLockLevelNameVeryHard", "Very Hard");
// INIT PC1.2.1 0x009DA890 XB1.2.1 ? PC1.2 0x009DA5B0 PC1.1 0x0099CBD0 PC1.0 0x0099A950 XB1.0 ?.
// DEST PC1.2.1 0x00A17980 XB1.2.1 ? PC1.2 0x00A176A0 PC1.1 0x009EFB90 PC1.0 0x009DE540 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B338B0 XB1.2.1 ? PC1.2 0x00B338B0 PC1.1 0x00AEBA18 PC1.0 0x00AD5C18 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> sLockLevelNameImpossible("sLockLevelNameImpossible", "Impossible");

// GLOBAL PC1.2.1 0x00B03E1C XB1.2.1 ? PC1.2 0x00B03E1C PC1.1 0x00AC5A2C PC1.0 0x00AB0434 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection>* pLockLevelNames[6] = { &sLockLevelNameVeryEasy, &sLockLevelNameEasy, &sLockLevelNameAverage, &sLockLevelNameHard, &sLockLevelNameVeryHard, &sLockLevelNameImpossible };

// INIT PC1.2.1 0x009DA8B0 XB1.2.1 ? PC1.2 0x009DA5D0 PC1.1 0x0099CBF0 PC1.0 0x0099A970 XB1.0 ?.
// DEST PC1.2.1 0x00A17990 XB1.2.1 ? PC1.2 0x00A176B0 PC1.1 0x009EFBA0 PC1.0 0x009DE550 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B338B8 XB1.2.1 ? PC1.2 0x00B338B8 PC1.1 0x00AEBA20 PC1.0 0x00AD5C20 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLockLevelMaxVeryEasy("iLockLevelMaxVeryEasy", 7);
// INIT PC1.2.1 0x009DA8D0 XB1.2.1 ? PC1.2 0x009DA5F0 PC1.1 0x0099CC10 PC1.0 0x0099A990 XB1.0 ?.
// DEST PC1.2.1 0x00A179A0 XB1.2.1 ? PC1.2 0x00A176C0 PC1.1 0x009EFBB0 PC1.0 0x009DE560 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B338C0 XB1.2.1 ? PC1.2 0x00B338C0 PC1.1 0x00AEBA10 PC1.0 0x00AD5C10 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLockLevelMaxEasy("iLockLevelMaxEasy", 20);
// INIT PC1.2.1 0x009DA8F0 XB1.2.1 ? PC1.2 0x009DA610 PC1.1 0x0099CC30 PC1.0 0x0099A9B0 XB1.0 ?.
// DEST PC1.2.1 0x00A179B0 XB1.2.1 ? PC1.2 0x00A176D0 PC1.1 0x009EFBC0 PC1.0 0x009DE570 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B338C8 XB1.2.1 ? PC1.2 0x00B338C8 PC1.1 0x00AEB9CC PC1.0 0x00AD5BCC XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLockLevelMaxAverage("iLockLevelMaxAverage", 40);
// INIT PC1.2.1 0x009DA910 XB1.2.1 ? PC1.2 0x009DA630 PC1.1 0x0099CC50 PC1.0 0x0099A9D0 XB1.0 ?.
// DEST PC1.2.1 0x00A179C0 XB1.2.1 ? PC1.2 0x00A176E0 PC1.1 0x009EFBD0 PC1.0 0x009DE580 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B338D0 XB1.2.1 ? PC1.2 0x00B338D0 PC1.1 0x00AEB9A0 PC1.0 0x00AD5BA0 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLockLevelMaxHard("iLockLevelMaxHard", 80);
// INIT PC1.2.1 0x009DA930 XB1.2.1 ? PC1.2 0x009DA650 PC1.1 0x0099CC70 PC1.0 0x0099A9F0 XB1.0 ?.
// DEST PC1.2.1 0x00A179D0 XB1.2.1 ? PC1.2 0x00A176F0 PC1.1 0x009EFBE0 PC1.0 0x009DE590 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B338D8 XB1.2.1 ? PC1.2 0x00B338D8 PC1.1 0x00AEBA28 PC1.0 0x00AD5C28 XB1.0 ?. Name src: OR PDB
SettingT<GameSettingCollection> iLockLevelMaxVeryHard("iLockLevelMaxVeryHard", 99);

// Args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00428F60 XB1.2.1 0x8213F310 PC1.2 0x00428D70 PC1.1 0x00427B30 PC1.0 0x00427C20 XB1.0 ?.
bool ExtraAction::Compare(BSExtraData* apCompare)
{
    const ExtraAction* pComp = dynamic_cast<const ExtraAction*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return eAction != pComp->eAction ? true : false;
}

// FUNCTION PC1.2.1 0x004298E0 XB1.2.1 ? PC1.2 0x004296F0 PC1.1 0x00428D50 PC1.0 0x00428E50 XB1.0 ?.
ExtraAnim::~ExtraAnim()
{
    delete pAnimation;
}

// Args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429290 XB1.2.1 0x8213FA60 PC1.2 0x004290A0 PC1.1 0x00427FA0 PC1.0 0x004280A0 XB1.0 ?.
bool ExtraCharge::Compare(BSExtraData* apCompare)
{
    const ExtraCharge* pComp = dynamic_cast<const ExtraCharge*>(apCompare);
    if (!pComp)
        return true;
    if (BSExtraData::Compare(apCompare))
        return true;
    return fCharge != pComp->fCharge ? true : false;
}

// FUNCTION PC1.2.1 0x00429D70 XB1.2.1 ? PC1.2 0x00429B80 PC1.1 0x00429060 PC1.0 0x00429160 XB1.0 ?.
ExtraContainerChanges::~ExtraContainerChanges()
{
    delete pChanges;
}

// FUNCTION PC1.2.1 0x0042B060 XB1.2.1 0x82140DD8 PC1.2 0x0042AE70 PC1.1 0x00429590 PC1.0 0x004296A0 XB1.0 ?.

ExtraHeadingTarget::~ExtraHeadingTarget()
{
    pheadingtarget = 0;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429E20 XB1.2.1 ? PC1.2 0x00429C30 PC1.1 0x00427C80 PC1.0 0x00427D80 XB1.0 ?.
ExtraGlobal::ExtraGlobal(TESGlobal* apGlobal) : BSExtraData(EXTRA_GLOBAL)
{
    this->pGlobal = apGlobal;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00429050 XB1.2.1 0x8213F598 PC1.2 0x00428E60 PC1.1 0x00427CA0 PC1.0 0x00427DA0 XB1.0 ?.
bool ExtraGlobal::Compare(BSExtraData* apCompare)
{
    const ExtraGlobal* pComp = dynamic_cast<const ExtraGlobal*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return pGlobal != pComp->pGlobal ? true : false;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429E60 XB1.2.1 ? PC1.2 0x00429C70 PC1.1 0x00427D60 PC1.0 0x00427E60 XB1.0 ?.
ExtraCount::ExtraCount(SInt16 aiCount) : BSExtraData(EXTRA_COUNT)
{
    this->iCount = aiCount;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004290F0 XB1.2.1 0x8213F6F8 PC1.2 0x00428F00 PC1.1 0x00427D80 PC1.0 0x00427E80 XB1.0 ?.
bool ExtraCount::Compare(BSExtraData* apCompare)
{
    const ExtraCount* pComp = dynamic_cast<const ExtraCount*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return iCount != pComp->iCount ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00429140 XB1.2.1 0x8213F7B0 PC1.2 0x00428F50 PC1.1 0x00427DD0 PC1.0 0x00427ED0 XB1.0 ?.
bool ExtraLeveledItem::Compare(BSExtraData* apCompare)
{
    const ExtraLeveledItem* pComp = dynamic_cast<const ExtraLeveledItem*>(apCompare);
    if (!pComp)
        return true;
    return BSExtraData::Compare(apCompare) != 0 ? true : false;
}

// FUNCTION PC1.2.1 0x0042B150 XB1.2.1 ? PC1.2 0x0042AF60 PC1.1 0x004298D0 PC1.0 0x004299E0 XB1.0 ?.
ExtraLight::~ExtraLight()
{
    REFR_LIGHT* light = pLight;
    if (light)
    {
        // The light member is a NiPointer<NiLight>.
        light->spLight.~NiPointer<NiPointLight>();
        operator delete(light);
    }
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429E80 XB1.2.1 ? PC1.2 0x00429C90 PC1.1 0x00427E10 PC1.0 0x00427F10 XB1.0 ?.
ExtraHealth::ExtraHealth(float afHealth) : BSExtraData(EXTRA_HEALTH)
{
    fHealth = afHealth;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00429180 XB1.2.1 0x8213F850 PC1.2 0x00428F90 PC1.1 0x00427E30 PC1.0 0x00427F30 XB1.0 ?.
bool ExtraHealth::Compare(BSExtraData* apCompare)
{
    const ExtraHealth* pComp = dynamic_cast<const ExtraHealth*>(apCompare);
    if (!pComp)
        return true;
    if (BSExtraData::Compare(apCompare))
        return true;
    return fHealth != pComp->fHealth ? true : false;
}

// FUNCTION PC1.2.1 0x0042A0B0 XB1.2.1 ? PC1.2 0x00429EC0 PC1.1 0x00429130 PC1.0 0x00429250 XB1.0 ?.
ExtraInfoGeneralTopic::~ExtraInfoGeneralTopic()
{
    pInfoGen->bGeneralTopic = false;
    MenuTopic* owned = this->pInfoGen;
    if (owned)
    {
        owned->~MenuTopic();
        operator delete(owned);
    }
}

// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429FD0 XB1.2.1 ? PC1.2 0x00429DE0 PC1.1 0x00428110 PC1.0 0x00428210 XB1.0 ?.
ExtraGhost::ExtraGhost() : BSExtraData(EXTRA_GHOST)
{
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004293A0 XB1.2.1 0x8213FD88 PC1.2 0x004291B0 PC1.1 0x00428210 PC1.0 0x00428310 XB1.0 ?.
bool ExtraInvestmentGold::Compare(BSExtraData* apCompare)
{
    const ExtraInvestmentGold* pComp = dynamic_cast<const ExtraInvestmentGold*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return iGold != pComp->iGold ? true : false;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042A290 XB1.2.1 ? PC1.2 0x0042A0A0 PC1.1 0x00428480 PC1.0 0x00428580 XB1.0 ?.
ExtraCrimeGold::ExtraCrimeGold(float afamount) : BSExtraData(EXTRA_CRIMEGOLD)
{
    this->fCrimeGold = afamount;
}

// FUNCTION PC1.2.1 0x0042A880 XB1.2.1 ? PC1.2 0x0042A690 PC1.1 0x004293E0 PC1.0 0x004294F0 XB1.0 ?.
ExtraDroppedItemList::~ExtraDroppedItemList()
{
    DroppedItemList.RemoveAll();
}

// FUNCTION PC1.2.1 0x0042A620 XB1.2.1 ? PC1.2 0x0042A430 PC1.1 0x00429380 PC1.0 0x00429490 XB1.0 ?.
ExtraEnableStateChildren::~ExtraEnableStateChildren()
{
    ChildList.RemoveAll();
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042A2B0 XB1.2.1 ? PC1.2 0x0042A0C0 PC1.1 0x004284A0 PC1.0 0x004285A0 XB1.0 ?.
ExtraLeveledItem::ExtraLeveledItem(SInt32 aiIndex) : BSExtraData(EXTRA_LEVELITEM)
{
    iIndex = aiIndex;
    bdefault = 1;
}

// Args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429620 XB1.2.1 0x821405C0 PC1.2 0x00429430 PC1.1 0x00428770 PC1.0 0x00428870 XB1.0 ?.
bool ExtraEnableStateParent::Compare(BSExtraData* apCompare)
{
    const ExtraEnableStateParent* pcomp = dynamic_cast<const ExtraEnableStateParent*>(apCompare);
    if (!pcomp)
        return true;
    else if (pcomp->pParent != pParent)
        return true;
    else
        return pcomp->cFlags != cFlags ? true : false;
}

// FUNCTION PC1.2.1 0x00429BA0 XB1.2.1 ? PC1.2 0x004299B0 PC1.1 0x00428F70 PC1.0 0x00429070 XB1.0 ?.
ExtraFollower::~ExtraFollower()
{
    pActorlist->RemoveAll();
    delete pActorlist;
}

// Args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429720 XB1.2.1 0x82140848 PC1.2 0x00429530 PC1.1 0x004288F0 PC1.0 0x004289F0 XB1.0 ?.
bool ExtraLevCreaModifier::Compare(BSExtraData* apCompare)
{
    const ExtraLevCreaModifier* pcomp = dynamic_cast<const ExtraLevCreaModifier*>(apCompare);
    if (!pcomp)
        return true;
    return pcomp->iModifier != iModifier ? true : false;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042A720 XB1.2.1 ? PC1.2 0x0042A530 PC1.1 0x00428A00 PC1.0 0x00428B00 XB1.0 ?.
ExtraLastFinishedSequence::ExtraLastFinishedSequence(const char* apSequenceName) : BSExtraData(EXTRA_LASTFINISHEDSEQUENCE)
{
    this->pLastSequenceName = (char*)g_formHeap.AllocateMemory(strlen(apSequenceName) + 1, 1);
    strcpy(this->pLastSequenceName, apSequenceName);
}

// FUNCTION PC1.2.1 0x0042A7C0 XB1.2.1 ? PC1.2 0x0042A5D0 PC1.1 0x00428A80 PC1.0 0x00428B80 XB1.0 ?.
ExtraLastFinishedSequence::~ExtraLastFinishedSequence()
{
    g_formHeap.FreeIfNotNull(pLastSequenceName);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004297F0 XB1.2.1 0x82140A48 PC1.2 0x00429600 PC1.1 0x00428AD0 PC1.0 0x00428BD0 XB1.0 ?.
bool ExtraLastFinishedSequence::Compare(BSExtraData* apCompare)
{
    const ExtraLastFinishedSequence* pcomp = dynamic_cast<const ExtraLastFinishedSequence*>(apCompare);
    if (!pcomp)
        return true;
    return strcmp(pLastSequenceName, pcomp->pLastSequenceName) != 0 ? true : false;
}

// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042A840 XB1.2.1 ? PC1.2 0x0042A650 PC1.1 0x00428BB0 PC1.0 0x00428CB0 XB1.0 ?.
ExtraItemDropper::ExtraItemDropper() : BSExtraData(EXTRA_ITEMDROPPER)
{
    pDropper = 0;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004298A0 XB1.2.1 ? PC1.2 0x004296B0 PC1.1 0x00428C80 PC1.0 0x00428D80 XB1.0 ?.
FriendHit::FriendHit(TESObjectREFR* apref)
{
    this->pRef = apref;
    iHits = 0;
    ftimer = 0.0f;
}

// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
FriendHit::~FriendHit()
{
}

// FUNCTION PC1.2.1 0x0042A980 XB1.2.1 0x82140C78 PC1.2 0x0042A790 PC1.1 0x00429420 PC1.0 0x00429530 XB1.0 ?.
ExtraFriendHitList::ExtraFriendHitList() : BSExtraData(EXTRA_FRIEND_HIT_LIST)
{
    pListHits = new BSSimpleList<FriendHit*>;
}

// FUNCTION PC1.2.1 0x0042AA00 XB1.2.1 ? PC1.2 0x0042A810 PC1.1 0x004294A0 PC1.0 0x004295B0 XB1.0 ?.
ExtraFriendHitList::~ExtraFriendHitList()
{
    BSSimpleList<FriendHit*>* node = pListHits;
    while (node && node->m_item)
    {
        delete node->m_item;
        node = node->m_pkNext;
    }
    this->pListHits->RemoveAll();
    delete pListHits;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042AA70 XB1.2.1 ? PC1.2 0x0042A880 PC1.1 0x004294F0 PC1.0 0x00429600 XB1.0 ?.
void ExtraFriendHitList::AddFriendHit(TESObjectREFR* apref)
{
    BSSimpleList<FriendHit*>* plist = pListHits;
    while (plist)
    {
        if (!plist->GetItem())
            break;
        FriendHit* phit = plist->m_item;
        if (phit->pRef == apref)
        {
            phit->iHits++;
            return;
        }
        plist = plist->m_pkNext;
    }
    FriendHit* phit = new FriendHit(apref);
    phit->iHits++;
    this->pListHits->AddHead(phit);
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042AAE0 XB1.2.1 ? PC1.2 0x0042A8F0 PC1.1 0x00429560 PC1.0 0x00429670 XB1.0 ?.
SInt32 ExtraFriendHitList::GetHitCount(TESObjectREFR* apref)
{
    SInt32 icount = 0;
    for (BSSimpleList<FriendHit*>* plist = pListHits; plist; plist = plist->m_pkNext)
    {
        if (!plist->GetItem())
            break;
        FriendHit* pelm = plist->m_item;
        if (pelm->pRef == apref)
        {
            icount = pelm->iHits;
            break;
        }
    }
    return icount;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042AFC0 XB1.2.1 ? PC1.2 0x0042ADD0 PC1.1 0x00429810 PC1.0 0x00429920 XB1.0 ?.
void ExtraFriendHitList::RemoveFriendHit(TESObjectREFR* apref)
{
    for (BSSimpleList<FriendHit*>* plist = pListHits; plist; plist = plist->m_pkNext)
    {
        if (!plist->GetItem())
            break;
        FriendHit* pelm = plist->m_item;
        if (pelm->pRef == apref)
        {
            this->pListHits->Remove(pelm);
            return;
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042AFF0 XB1.2.1 ? PC1.2 0x0042AE00 PC1.1 0x00429840 PC1.0 0x00429950 XB1.0 ?.
void ExtraFriendHitList::IncrementTimers(TESObjectREFR* apRef)
{
    BSSimpleList<FriendHit*>* plist = pListHits;
    while (plist)
    {
        if (!plist->GetItem())
            break;
        FriendHit* pelm = plist->m_item;
        pelm->ftimer += appTimer.GetSeconds();
        plist = plist->m_pkNext;
    }
    plist = this->pListHits;
    while (plist)
    {
        if (!plist->GetItem())
            break;
        FriendHit* pelm = plist->m_item;
        if (pelm->ftimer > fFriendHitTimer.uValue.f)
        {
            pListHits->Remove(pelm);
            delete pelm;
            plist = pListHits;
        }
        plist = plist->m_pkNext;
    }
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042B090 XB1.2.1 ? PC1.2 0x0042AEA0 PC1.1 0x004295B0 PC1.0 0x004296C0 XB1.0 ?.
ExtraEditorRefMoveData::ExtraEditorRefMoveData(TESObjectREFR* apRef) : BSExtraData(EXTRA_EDITOR_REFMOVE_DATA)
{
    if (apRef)
    {
        realAngle = apRef->GetData()->Angle;
        const NiPoint3* pPos = &apRef->GetLocationOnReference();
        realLocation = *pPos;
        oldLocation = *pPos;
    }
}

// Upper lock levels of the first five difficulty tiers.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004299E0 XB1.2.1 0x8213ED10 PC1.2 0x004297F0 PC1.1 0x00427870 PC1.0 0x00427960 XB1.0 ?.
LOCK_LEVEL REFR_LOCK::NumericValueToEnum(SInt32 aiVal)
{
    if (aiVal <= iLockLevelMaxVeryEasy.uValue.i)
        return LL_VERYEASY;
    if (aiVal <= iLockLevelMaxEasy.uValue.i)
        return LL_EASY;
    if (aiVal <= iLockLevelMaxAverage.uValue.i)
        return LL_AVERAGE;
    if (aiVal <= iLockLevelMaxHard.uValue.i)
        return LL_HARD;
    return (LOCK_LEVEL)((aiVal > iLockLevelMaxVeryHard.uValue.i) + 4);
}

// Lock level gained per player level.
// GLOBAL PC1.2.1 0x00B33880 XB1.2.1 0x82A7002C PC1.2 0x00B33880 PC1.1 0x00AEBA08 PC1.0 0x00AD5C08 XB1.0 ?. Name src: OR PDB
extern SettingT<GameSettingCollection> fLeveledLockMult;

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042AC40 XB1.2.1 ? PC1.2 0x0042AA50 PC1.1 0x00428DB0 PC1.0 0x00428EB0 XB1.0 ?.
ExtraStartingPosition::ExtraStartingPosition(TESObjectREFR* apRef) : BSExtraData(EXTRA_STARTINGPOSITION)
{
    startPosition.pos = apRef->GetLocationOnReference();
    startPosition.rot = apRef->GetData()->Angle;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00428DA0 XB1.2.1 0x8213EB00 PC1.2 0x00428BB0 PC1.1 0x00427770 PC1.0 0x00427860 XB1.0 ?.
bool ExtraStartingPosition::Compare(BSExtraData* apCompare)
{
    const ExtraStartingPosition* pComp = dynamic_cast<const ExtraStartingPosition*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return memcmp(&startPosition.pos, &pComp->startPosition.pos, 0x18) != 0 ? true : false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x0042ACD0 XB1.2.1 ? PC1.2 0x0042AAE0 PC1.1 0x00428E30 PC1.0 0x00428F30 XB1.0 ?.
LOCK_LEVEL REFR_LOCK::GetLockLevel()
{
    return REFR_LOCK::NumericValueToEnum(GetLevel());
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00429990 XB1.2.1 0x8213EC50 PC1.2 0x004297A0 PC1.1 0x00427810 PC1.0 0x00427900 XB1.0 ?.
SInt32 REFR_LOCK::GetLevel()
{
    SInt32 ilevel = cBaseLevel;
    if (cFlags & 4)
    {
        ilevel = (SInt32)(pPlayer->GetLevel() * fLeveledLockMult.uValue.f + ilevel);
        if (ilevel > 99)
            ilevel = 99;
    }
    return ilevel;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00429AA0 XB1.2.1 0x8213EE78 PC1.2 0x004298B0 PC1.1 0x00427970 PC1.0 0x00427A60 XB1.0 ?.
bool ExtraLock::Compare(BSExtraData* apCompare)
{
    const ExtraLock* pComp = dynamic_cast<const ExtraLock*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else if (pLock->cFlags != pComp->pLock->cFlags)
        return true;
    else if (this->pLock->pKey != pComp->pLock->pKey)
        return true;
    else
        return REFR_LOCK::NumericValueToEnum(pLock->cBaseLevel) != REFR_LOCK::NumericValueToEnum(pComp->pLock->cBaseLevel) ? true : false;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00429C10 XB1.2.1 ? PC1.2 0x00429A20 PC1.1 0x00427A10 PC1.0 0x00427B00 XB1.0 ?.
ExtraTeleport::ExtraTeleport(DoorTeleportData* apTeleport) : BSExtraData(EXTRA_TELEPORT)
{
    this->pTeleportData = apTeleport;
}

// FUNCTION PC1.2.1 0x00429C30 XB1.2.1 ? PC1.2 0x00429A40 PC1.1 0x00428FA0 PC1.0 0x004290A0 XB1.0 ?.
ExtraTeleport::~ExtraTeleport()
{
    if (pTeleportData)
        delete this->pTeleportData;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00428EA0 XB1.2.1 0x8213F058 PC1.2 0x00428CB0 PC1.1 0x00427A30 PC1.0 0x00427B20 XB1.0 ?.
bool ExtraTeleport::Compare(BSExtraData* apCompare)
{
    const ExtraTeleport* pComp = dynamic_cast<const ExtraTeleport*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return pTeleportData->Compare(pComp->pTeleportData) ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00428F00 XB1.2.1 0x8213F208 PC1.2 0x00428D10 PC1.1 0x00427AB0 PC1.0 0x00427BA0 XB1.0 ?.
bool ExtraMapMarker::Compare(BSExtraData* apCompare)
{
    const ExtraMapMarker* pComp = dynamic_cast<const ExtraMapMarker*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return pMapData->Compare(pComp->pMapData) != 0 ? true : false;
}

// FUNCTION PC1.2.1 0x00429CC0 XB1.2.1 ? PC1.2 0x00429AD0 PC1.1 0x00429000 PC1.0 0x00429100 XB1.0 ?.
ExtraMapMarker::~ExtraMapMarker()
{
    delete pMapData;
}

// Args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00428FB0 XB1.2.1 0x8213F438 PC1.2 0x00428DC0 PC1.1 0x00427BC0 PC1.0 0x00427CC0 XB1.0 ?.
bool ExtraOriginalReference::Compare(BSExtraData* apCompare)
{
    const ExtraOriginalReference* pComp = dynamic_cast<const ExtraOriginalReference*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return pReference != pComp->pReference ? true : false;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429E00 XB1.2.1 ? PC1.2 0x00429C10 PC1.1 0x00427C10 PC1.0 0x00427D10 XB1.0 ?.
ExtraOwnership::ExtraOwnership(TESForm* apOwner) : BSExtraData(EXTRA_OWNERSHIP)
{
    this->pOwner = apOwner;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00429000 XB1.2.1 0x8213F4E8 PC1.2 0x00428E10 PC1.1 0x00427C30 PC1.0 0x00427D30 XB1.0 ?.
bool ExtraOwnership::Compare(BSExtraData* apCompare)
{
    const ExtraOwnership* pComp = dynamic_cast<const ExtraOwnership*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return pOwner != pComp->pOwner ? true : false;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429E40 XB1.2.1 ? PC1.2 0x00429C50 PC1.1 0x00427CF0 PC1.0 0x00427DF0 XB1.0 ?.
ExtraRank::ExtraRank(SInt32 aiRank) : BSExtraData(EXTRA_RANK)
{
    this->iRank = aiRank;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004290A0 XB1.2.1 0x8213F648 PC1.2 0x00428EB0 PC1.1 0x00427D10 PC1.0 0x00427E10 XB1.0 ?.
bool ExtraRank::Compare(BSExtraData* apCompare)
{
    const ExtraRank* pComp = dynamic_cast<const ExtraRank*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return iRank != pComp->iRank ? true : false;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429EA0 XB1.2.1 ? PC1.2 0x00429CB0 PC1.1 0x00427E90 PC1.0 0x00427F90 XB1.0 ?.
ExtraUses::ExtraUses(UInt8 acUses) : BSExtraData(EXTRA_USES)
{
    cUses = acUses;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004291E0 XB1.2.1 0x8213F900 PC1.2 0x00428FF0 PC1.1 0x00427EB0 PC1.0 0x00427FB0 XB1.0 ?.
bool ExtraUses::Compare(BSExtraData* apCompare)
{
    const ExtraUses* pComp = dynamic_cast<const ExtraUses*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return cUses != pComp->cUses ? true : false;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429EC0 XB1.2.1 ? PC1.2 0x00429CD0 PC1.1 0x00427F00 PC1.0 0x00428000 XB1.0 ?.
ExtraTimeLeft::ExtraTimeLeft(float afTime) : BSExtraData(EXTRA_TIMELEFT)
{
    this->fTime = afTime;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00429230 XB1.2.1 0x8213F9B0 PC1.2 0x00429040 PC1.1 0x00427F20 PC1.0 0x00428020 XB1.0 ?.
bool ExtraTimeLeft::Compare(BSExtraData* apCompare)
{
    const ExtraTimeLeft* pComp = dynamic_cast<const ExtraTimeLeft*>(apCompare);
    if (!pComp)
        return true;
    if (BSExtraData::Compare(apCompare))
        return true;
    return fTime != pComp->fTime ? true : false;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004292F0 XB1.2.1 0x8213FB10 PC1.2 0x00429100 PC1.1 0x00428020 PC1.0 0x00428120 XB1.0 ?.
bool ExtraSoul::Compare(BSExtraData* apCompare)
{
    const ExtraSoul* pComp = dynamic_cast<const ExtraSoul*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return cSoul != pComp->cSoul ? true : false;
}

// FUNCTION PC1.2.1 0x0042AB90 XB1.2.1 ? PC1.2 0x0042A9A0 PC1.1 0x00429650 PC1.0 0x00429760 XB1.0 ?.
ExtraSound::~ExtraSound()
{
    TESGameSoundHandle* owned = pHandle;
    if (owned)
    {
        owned->~TESGameSoundHandle();
        operator delete(owned);
    }
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00429F20 XB1.2.1 ? PC1.2 0x00429D30 PC1.1 0x00428070 PC1.0 0x00428170 XB1.0 ?.
ExtraScript::ExtraScript(Script* apScript) : BSExtraData(EXTRA_SCRIPT)
{
    this->pScript = apScript;
    pScriptVars = 0;
}

// FUNCTION PC1.2.1 0x00429F40 XB1.2.1 ? PC1.2 0x00429D50 PC1.1 0x004290C0 PC1.0 0x004291E0 XB1.0 ?.
ExtraScript::~ExtraScript()
{
    delete pScriptVars;
    this->pScriptVars = 0;
}

// Args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429340 XB1.2.1 0x8213FC50 PC1.2 0x00429150 PC1.1 0x004280B0 PC1.0 0x004281B0 XB1.0 ?.
bool ExtraScale::Compare(BSExtraData* apCompare)
{
    const ExtraScale* pComp = dynamic_cast<const ExtraScale*>(apCompare);
    if (!pComp)
        return true;
    if (BSExtraData::Compare(apCompare))
        return true;
    return fScale != pComp->fScale ? true : false;
}

// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429FF0 XB1.2.1 ? PC1.2 0x00429E00 PC1.1 0x00428130 PC1.0 0x00428230 XB1.0 ?.
ExtraWorn::ExtraWorn() : BSExtraData(EXTRA_WORN)
{
}

// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042A030 XB1.2.1 ? PC1.2 0x00429E40 PC1.1 0x00428170 PC1.0 0x00428270 XB1.0 ?.
ExtraWornLeft::ExtraWornLeft() : BSExtraData(EXTRA_WORN_LEFT)
{
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004293F0 XB1.2.1 0x8213FE38 PC1.2 0x00429200 PC1.1 0x00428260 PC1.0 0x00428360 XB1.0 ?.
bool ExtraQuickKey::Compare(BSExtraData* apCompare)
{
    const ExtraQuickKey* pComp = dynamic_cast<const ExtraQuickKey*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return cquickkey != pComp->cquickkey ? true : false;
}

// Args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429440 XB1.2.1 0x8213FEF0 PC1.2 0x00429250 PC1.1 0x004282D0 PC1.0 0x004283D0 XB1.0 ?.
bool ExtraSeed::Compare(BSExtraData* apCompare)
{
    const ExtraSeed* pcomp = dynamic_cast<const ExtraSeed*>(apCompare);
    if (!pcomp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return iSeed != pcomp->iSeed ? true : false;
}

// Args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429490 XB1.2.1 0x8213FFA0 PC1.2 0x004292A0 PC1.1 0x00428320 PC1.0 0x00428420 XB1.0 ?.
bool ExtraPackageStartLocation::Compare(BSExtraData* apCompare)
{
    const ExtraPackageStartLocation* pComp = dynamic_cast<const ExtraPackageStartLocation*>(apCompare);
    if (!pComp)
        return true;
    else if (BSExtraData::Compare(apCompare))
        return true;
    else
        return memcmp(&worldLoc, &pComp->worldLoc, sizeof(WORLD_LOCATION)) != 0 ? true : false;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042A180 XB1.2.1 ? PC1.2 0x00429F90 PC1.1 0x00428380 PC1.0 0x00428480 XB1.0 ?.
ExtraReferencePointer::ExtraReferencePointer(TESObjectREFR* apRef) : BSExtraData(EXTRA_REFERENCE_POINTER)
{
    this->pRef = apRef;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042A1A0 XB1.2.1 ? PC1.2 0x00429FB0 PC1.1 0x004283A0 PC1.0 0x004284A0 XB1.0 ?.
ExtraPackage::ExtraPackage(TESPackage* apPack, SInt32 aiIndex, TESObjectREFR* apTarg, bool abcomplete, bool abactivated) : BSExtraData(EXTRA_PACKAGE)
{
    pPack = apPack;
    iindex = aiIndex;
    pTarg = apTarg;
    bActionComplete = abcomplete;
    bActivated = abactivated;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042A2E0 XB1.2.1 ? PC1.2 0x0042A0F0 PC1.1 0x004284D0 PC1.0 0x004285D0 XB1.0 ?.
ExtraPersistentCell::ExtraPersistentCell(TESObjectCELL* apCell) : BSExtraData(EXTRA_PERSISTENT_CELL)
{
    this->pPersistentCell = apCell;
}

// FUNCTION PC1.2.1 0x0042A300 XB1.2.1 ? PC1.2 0x0042A110 PC1.1 0x004284F0 PC1.0 0x004285F0 XB1.0 ?.
ExtraRagDollData::ExtraRagDollData() : BSExtraData(EXTRA_RAGDOLLDATA)
{
    pRagDollData = 0;
}

// FUNCTION PC1.2.1 0x0042A320 XB1.2.1 ? PC1.2 0x0042A130 PC1.1 0x00429230 PC1.0 0x00429340 XB1.0 ?.
ExtraRagDollData::~ExtraRagDollData()
{
    if (pRagDollData)
        delete this->pRagDollData;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00429560 XB1.2.1 0x82140280 PC1.2 0x00429370 PC1.1 0x00428510 PC1.0 0x00428610 XB1.0 ?.
bool ExtraRagDollData::Compare(BSExtraData* apCompare)
{
    const ExtraRagDollData* pcomp = dynamic_cast<const ExtraRagDollData*>(apCompare);
    if (!pcomp)
        return true;
    if (BSExtraData::Compare(apCompare))
        return true;
    if (!pRagDollData)
    {
        if (pcomp->pRagDollData != this->pRagDollData)
            return true;
    }
    else if (pRagDollData->Compare(pcomp->pRagDollData))
        return true;
    return false;
}

// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042A390 XB1.2.1 ? PC1.2 0x0042A1A0 PC1.1 0x00428580 PC1.0 0x00428680 XB1.0 ?.
ExtraUsedMarkers::ExtraUsedMarkers() : BSExtraData(EXTRA_USEDMARKERS)
{
    iUsedMarkers = 0;
}

// FUNCTION PC1.2.1 0x0042A5E0 XB1.2.1 ? PC1.2 0x0042A3F0 PC1.1 0x00428750 PC1.0 0x00428850 XB1.0 ?.
ExtraEnableStateParent::ExtraEnableStateParent() : BSExtraData(EXTRA_ENABLESTATEPARENT)
{
    pParent = 0;
    cFlags = 0;
}

// Args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429660 XB1.2.1 0x821406C8 PC1.2 0x00429470 PC1.1 0x004287D0 PC1.0 0x004288D0 XB1.0 ?.
bool ExtraRandomTeleportMarker::Compare(BSExtraData* apCompare)
{
    const ExtraRandomTeleportMarker* pcomp = dynamic_cast<const ExtraRandomTeleportMarker*>(apCompare);
    if (!pcomp)
        return true;
    return pcomp->pMarker != pMarker ? true : false;
}

// Args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004296A0 XB1.2.1 0x82140748 PC1.2 0x004294B0 PC1.1 0x00428830 PC1.0 0x00428930 XB1.0 ?.
bool ExtraMerchantContainer::Compare(BSExtraData* apCompare)
{
    const ExtraMerchantContainer* pcomp = dynamic_cast<const ExtraMerchantContainer*>(apCompare);
    if (!pcomp)
        return true;
    return pcomp->pContainer != pContainer ? true : false;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042A540 XB1.2.1 ? PC1.2 0x0042A350 PC1.1 0x004286A0 PC1.0 0x004287A0 XB1.0 ?.
ExtraOblivionEntry::ExtraOblivionEntry(TESObjectREFR* apActor, TESObjectREFR* apGate) : BSExtraData(EXTRA_OBLIVIONENTRY)
{
    if (apActor && apGate)
    {
        OblivionEntryCoord = apActor->GetLocationOnReference();
        this->pOblivionEntryGate = apGate;
    }
    else
    {
        this->OblivionEntryCoord = NiPoint3::ZERO;
        this->pOblivionEntryGate = 0;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004296E0 XB1.2.1 0x821407C8 PC1.2 0x004294F0 PC1.1 0x00428890 PC1.0 0x00428990 XB1.0 ?.
bool ExtraTravelHorse::Compare(BSExtraData* apCompare)
{
    const ExtraTravelHorse* pcomp = dynamic_cast<const ExtraTravelHorse*>(apCompare);
    if (!pcomp)
        return true;
    return pcomp->pHorse != pHorse ? true : false;
}

// FUNCTION PC1.2.1 0x0042A200 XB1.2.1 0x821400D0 PC1.2 0x0042A010 PC1.1 0x00428400 PC1.0 0x00428500 XB1.0 ?.
ExtraTresPassPackage::~ExtraTresPassPackage()
{
    if (pPack)
    {
        this->pPack->SetIsCreated(true);
        if (pSaveLoadGame->GetLoading())
            pSaveLoadGame->DeleteForm((DialoguePackage*)pPack);
        else if (pPack)
            delete pPack;
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429760 XB1.2.1 0x821408C8 PC1.2 0x00429570 PC1.1 0x00428950 PC1.0 0x00428A50 XB1.0 ?.
bool ExtraPersuasionPercent::Compare(BSExtraData* apCompare)
{
    const ExtraPersuasionPercent* pcomp = dynamic_cast<const ExtraPersuasionPercent*>(apCompare);
    if (!pcomp)
        return true;
    if (pcomp->fTimeStamp != fTimeStamp)
        return true;
    if (pcomp->fpercent != fpercent)
        return true;
    return false;
}

// Args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004297B0 XB1.2.1 0x82140958 PC1.2 0x004295C0 PC1.1 0x004289C0 PC1.0 0x00428AC0 XB1.0 ?.
bool ExtraPoison::Compare(BSExtraData* apCompare)
{
    const ExtraPoison* pcomp = dynamic_cast<const ExtraPoison*>(apCompare);
    if (!pcomp)
        return true;
    return pcomp->pPoison != pPoison ? true : false;
}

// Args src: OR PDB. Locals src: FNV PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429860 XB1.2.1 0x82140AE8 PC1.2 0x00429670 PC1.1 0x00428B70 PC1.0 0x00428C70 XB1.0 ?.
bool ExtraXTarget::Compare(BSExtraData* apCompare)
{
    const ExtraXTarget* pcomp = dynamic_cast<const ExtraXTarget*>(apCompare);
    if (!pcomp)
        return true;
    return pTarget != pcomp->pTarget ? true : false;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042AB30 XB1.2.1 ? PC1.2 0x0042A940 PC1.1 0x00428CD0 PC1.0 0x00428DD0 XB1.0 ?.
ExtraRefractionProperty::ExtraRefractionProperty(float afRefractionPower) : BSExtraData(EXTRA_REFRACTION_PROPERTY)
{
    this->fRefractionPower = afRefractionPower;
}

// FUNCTION PC1.2.1 0x0042A3D0 XB1.2.1 ? PC1.2 0x0042A1E0 PC1.1 0x00429290 PC1.0 0x004293A0 XB1.0 ?.
ExtraRunOncePacks::~ExtraRunOncePacks()
{
    BSSimpleList<RunOncePackage*>* node = pPackageList;
    while (node && node->m_item)
    {
        delete node->m_item;
        node = node->m_pkNext;
    }
    pPackageList->RemoveAll();
    delete pPackageList;
}

// FUNCTION PC1.2.1 0x0042A8F0 XB1.2.1 ? PC1.2 0x0042A700 PC1.1 0x00428C00 PC1.0 0x00428D00 XB1.0 ?.
ExtraSavedMovementData::~ExtraSavedMovementData()
{
    if (pAnimationBuffer)
        g_formHeap.FreeIfNotNull(this->pAnimationBuffer);
    if (pAttachedAnimationBuffer)
        g_formHeap.FreeIfNotNull(this->pAttachedAnimationBuffer);
    if (pHavokBuffer)
        g_formHeap.FreeIfNotNull(this->pHavokBuffer);
}

// FUNCTION PC1.2.1 0x0042AC20 XB1.2.1 0x8213EA88 PC1.2 0x0042AA30 PC1.1 0x004296B0 PC1.0 0x004297C0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042AE10 XB1.2.1 0x8213F3C0 PC1.2 0x0042AC20 PC1.1 0x00429730 PC1.0 0x00429840 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042AF60 XB1.2.1 0x82140B68 PC1.2 0x0042AD70 PC1.1 0x004297D0 PC1.0 0x004298E0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0042AF20 XB1.2.1 0x82140650 PC1.2 0x0042AD30 PC1.1 0x004297B0 PC1.0 0x004298C0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0042ADB0 XB1.2.1 0x8213EF68 PC1.2 0x0042ABC0 PC1.1 0x004296D0 PC1.0 0x004297E0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0042AFA0 XB1.2.1 0x82140D00 PC1.2 0x0042ADB0 PC1.1 0x004297F0 PC1.0 0x00429900 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042A120 XB1.2.1 0x8213FD00 PC1.2 0x00429F30 PC1.1 0x00429190 PC1.0 0x004292B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042AF40 XB1.2.1 0x821409D8 PC1.2 0x0042AD50 PC1.1 0x004293A0 PC1.0 0x004294B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x0042B1E0 XB1.2.1 0x8213EBD0 PC1.2 0x0042AFF0 PC1.1 0x00429950 PC1.0 0x00429A60 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042AD70 XB1.2.1 0x8213EE08 PC1.2 0x0042AB80 PC1.1 0x00428ED0 PC1.0 0x00428FD0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042ADF0 XB1.2.1 0x8213F188 PC1.2 0x0042AC00 PC1.1 0x00429710 PC1.0 0x00429820 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042AEE0 XB1.2.1 0x82140198 PC1.2 0x0042ACF0 PC1.1 0x00429770 PC1.0 0x00429880 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042AF00 XB1.2.1 0x821403C8 PC1.2 0x0042AD10 PC1.1 0x00429790 PC1.0 0x004298A0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042AF80 XB1.2.1 0x82140BE0 PC1.2 0x0042AD90 PC1.1 0x00429400 PC1.0 0x00429510 XB1.0 ?.

// FUNCTION PC1.2.1 0x0042AE50 XB1.2.1 0x8213FBC8 PC1.2 0x0042AC60 PC1.1 0x00429750 PC1.0 0x00429860 XB1.0 ?.

// FUNCTION PC1.2.1 0x0042B130 XB1.2.1 0x82140E38 PC1.2 0x0042AF40 PC1.1 0x004298B0 PC1.0 0x004299C0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042ADD0 XB1.2.1 0x8213EFE0 PC1.2 0x0042ABE0 PC1.1 0x004296F0 PC1.0 0x00429800 XB1.0 ?.

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042AEC0 XB1.2.1 0x82140070 PC1.2 0x0042ACD0 PC1.1 0x00429210 PC1.0 0x00429320 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429D50 XB1.2.1 ? PC1.2 0x00429B60 PC1.1 0x00427B80 PC1.0 0x00427C70 XB1.0 ?.
ExtraContainerChanges::ExtraContainerChanges(InventoryChanges* apChanges) : BSExtraData(EXTRA_CONTAINER_CHANGES)
{
    pChanges = apChanges;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004298C0 XB1.2.1 ? PC1.2 0x004296D0 PC1.1 0x00427750 PC1.0 0x00427840 XB1.0 ?.
ExtraAnim::ExtraAnim(Animation* apAnim) : BSExtraData(EXTRA_ANIM)
{
    pAnimation = apAnim;
}

// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429950 XB1.2.1 ? PC1.2 0x00429760 PC1.1 0x004277D0 PC1.0 0x004278C0 XB1.0 ?.
ExtraStartingWorldOrCell::ExtraStartingWorldOrCell() : BSExtraData(EXTRA_STARTINGWORLDORCELL)
{
    pStartingWorldOrCell = 0;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00429970 XB1.2.1 ? PC1.2 0x00429780 PC1.1 0x004277F0 PC1.0 0x004278E0 XB1.0 ?.
ExtraLight::ExtraLight(REFR_LIGHT* apLight) : BSExtraData(EXTRA_LIGHT)
{
    pLight = apLight;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00429A80 XB1.2.1 ? PC1.2 0x00429890 PC1.1 0x00427910 PC1.0 0x00427A00 XB1.0 ?.
ExtraLock::ExtraLock(REFR_LOCK* apLock) : BSExtraData(EXTRA_LOCK)
{
    pLock = apLock;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00428E80 XB1.2.1 ? PC1.2 0x00428C90 PC1.1 0x00427950 PC1.0 0x00427A40 XB1.0 ?.
void ExtraLock::LockDoor()
{
    pLock->cFlags |= 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00428E90 XB1.2.1 ? PC1.2 0x00428CA0 PC1.1 0x00427960 PC1.0 0x00427A50 XB1.0 ?.
void ExtraLock::UnLockDoor()
{
    pLock->cFlags &= 0xFE;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00428E70 XB1.2.1 ? PC1.2 0x00428C80 PC1.1 0x00427860 PC1.0 0x00427950 XB1.0 ?.
bool REFR_LOCK::IsLocked()
{
    bool result = false;
    if (cFlags & 1)
        result = true;
    return result;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00429A30 XB1.2.1 0x8213ED90 PC1.2 0x00429840 PC1.1 0x004278C0 PC1.0 0x004279B0 XB1.0 ?.
SInt32 REFR_LOCK::EnumToNumericValue(LOCK_LEVEL aeVal)
{
    switch (aeVal)
    {
    case LL_VERYEASY:
        return iLockLevelMaxVeryEasy.uValue.i;
    case LL_EASY:
        return iLockLevelMaxEasy.uValue.i;
    case LL_AVERAGE:
        return iLockLevelMaxAverage.uValue.i;
    case LL_HARD:
        return iLockLevelMaxHard.uValue.i;
    case LL_VERYHARD:
        return iLockLevelMaxVeryHard.uValue.i;
    }
    return 100;
}

// FUNCTION PC1.2.1 0x0042A510 XB1.2.1 ? PC1.2 0x0042A320 PC1.1 0x00428660 PC1.0 0x00428760 XB1.0 ?.
ExtraOblivionEntry::ExtraOblivionEntry() : BSExtraData(EXTRA_OBLIVIONENTRY)
{
    OblivionEntryCoord = NiPoint3::ZERO;
    pOblivionEntryGate = 0;
}

// FUNCTION PC1.2.1 0x00429B20 XB1.2.1 ? PC1.2 0x00429930 PC1.1 0x00428EF0 PC1.0 0x00428FF0 XB1.0 ?.
ExtraFollower::ExtraFollower() : BSExtraData(EXTRA_FOLLOWER)
{
    pActorlist = new BSSimpleList<Actor*>;
}

// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00429BF0 XB1.2.1 ? PC1.2 0x00429A00 PC1.1 0x004279F0 PC1.0 0x00427AE0 XB1.0 ?.
ExtraLeveledCreature::ExtraLeveledCreature() : BSExtraData(EXTRA_LEVELEDCREATURE)
{
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00429CA0 XB1.2.1 ? PC1.2 0x00429AB0 PC1.1 0x00427A90 PC1.0 0x00427B80 XB1.0 ?.
ExtraMapMarker::ExtraMapMarker(MapMarkerData* apMapData) : BSExtraData(EXTRA_MAPMARKER)
{
    pMapData = apMapData;
}

// FUNCTION PC1.2.1 0x00429D30 XB1.2.1 ? PC1.2 0x00429B40 PC1.1 0x00427B10 PC1.0 0x00427C00 XB1.0 ?.
ExtraAction::ExtraAction() : BSExtraData(EXTRA_ACTION)
{
    eAction = 1;
    pActionRef = 0;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00429DE0 XB1.2.1 ? PC1.2 0x00429BF0 PC1.1 0x00427BA0 PC1.0 0x00427C90 XB1.0 ?.
ExtraOriginalReference::ExtraOriginalReference(TESObjectREFR* apRef) : BSExtraData(EXTRA_ORIGINAL_REFERENCE)
{
    pReference = apRef;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00429EE0 XB1.2.1 ? PC1.2 0x00429CF0 PC1.1 0x00427F80 PC1.0 0x00428080 XB1.0 ?.
ExtraCharge::ExtraCharge(float afCharge) : BSExtraData(EXTRA_CHARGE)
{
    fCharge = afCharge;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00429F00 XB1.2.1 ? PC1.2 0x00429D10 PC1.1 0x00428000 PC1.0 0x00428100 XB1.0 ?.
ExtraSoul::ExtraSoul(SOUL_LEVEL aeSoul) : BSExtraData(EXTRA_SOUL)
{
    cSoul = aeSoul;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00429FB0 XB1.2.1 ? PC1.2 0x00429DC0 PC1.1 0x00428090 PC1.0 0x00428190 XB1.0 ?.
ExtraScale::ExtraScale(float afScale) : BSExtraData(EXTRA_SCALE)
{
    fScale = afScale;
}

// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042A010 XB1.2.1 ? PC1.2 0x00429E20 PC1.1 0x00428150 PC1.0 0x00428250 XB1.0 ?.
ExtraBoundArmor::ExtraBoundArmor() : BSExtraData(EXTRA_BOUND_ARMOR)
{
}

// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042A050 XB1.2.1 ? PC1.2 0x00429E60 PC1.1 0x00428190 PC1.0 0x00428290 XB1.0 ?.
ExtraCannotWear::ExtraCannotWear() : BSExtraData(EXTRA_CANNOTWEAR)
{
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042A070 XB1.2.1 ? PC1.2 0x00429E80 PC1.1 0x004281B0 PC1.0 0x004282B0 XB1.0 ?.
ExtraInvestmentGold::ExtraInvestmentGold(UInt32 aiGold) : BSExtraData(EXTRA_INVESTMENT_GOLD)
{
    iGold = aiGold;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042A090 XB1.2.1 ? PC1.2 0x00429EA0 PC1.1 0x004281D0 PC1.0 0x004282D0 XB1.0 ?.
ExtraQuickKey::ExtraQuickKey(char acValue) : BSExtraData(EXTRA_QUICK_KEY)
{
    cquickkey = acValue;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042A140 XB1.2.1 ? PC1.2 0x00429F50 PC1.1 0x004281F0 PC1.0 0x004282F0 XB1.0 ?.
ExtraInfoGeneralTopic::ExtraInfoGeneralTopic(MenuTopic* apItem) : BSExtraData(EXTRA_INFO_GENERAL_TOPIC)
{
    pInfoGen = apItem;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042A160 XB1.2.1 ? PC1.2 0x00429F70 PC1.1 0x004282B0 PC1.0 0x004283B0 XB1.0 ?.
ExtraSeed::ExtraSeed(UInt8 aiSeed) : BSExtraData(EXTRA_SEED)
{
    iSeed = aiSeed;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042AE70 XB1.2.1 0x821C57D0 PC1.2 0x0042AC80 PC1.1 0x004291B0 PC1.0 0x004292D0 XB1.0 ?.
ExtraPackageStartLocation::ExtraPackageStartLocation(TESWorldSpace* apWorld, TESObjectCELL* apIntCell, const NiPoint3& aPt, float afzrotation) : BSExtraData(EXTRA_PACKAGESTARTLOC),
    worldLoc(apWorld ? (TESForm*)apWorld : (TESForm*)apIntCell, aPt, afzrotation)
{
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042A1E0 XB1.2.1 ? PC1.2 0x00429FF0 PC1.1 0x004283E0 PC1.0 0x004284E0 XB1.0 ?.
ExtraTresPassPackage::ExtraTresPassPackage(TrespassPackage* apPack) : BSExtraData(EXTRA_TRESPASS_PACKAGE)
{
    pPack = apPack;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004295D0 XB1.2.1 ? PC1.2 0x004293E0 PC1.1 0x004285A0 PC1.0 0x004286A0 XB1.0 ?.
bool ExtraUsedMarkers::GetMarkerUsed(UInt32 aiMarkerIndex)
{
    bool bretval = false;
    if (aiMarkerIndex < 30)
    {
        UInt32 uiMask = 1;
        uiMask <<= aiMarkerIndex;
        if (iUsedMarkers & uiMask)
            bretval = true;
    }
    return bretval;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004295F0 XB1.2.1 ? PC1.2 0x00429400 PC1.1 0x004285C0 PC1.0 0x004286C0 XB1.0 ?.
void ExtraUsedMarkers::SetMarkerUsed(UInt32 aiMarkerIndex, bool abVal)
{
    if (aiMarkerIndex < 30)
    {
        SInt32 iflag = 1 << aiMarkerIndex;
        if (abVal)
            iUsedMarkers |= iflag;
        else
            this->iUsedMarkers &= ~iflag;
    }
}

// FUNCTION PC1.2.1 0x0042A3B0 XB1.2.1 ? PC1.2 0x0042A1C0 PC1.1 0x004285F0 PC1.0 0x004286F0 XB1.0 ?.
ExtraRunOncePacks::ExtraRunOncePacks() : BSExtraData(EXTRA_RUN_ONCE_PACKAGES)
{
    pPackageList = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0042A440 XB1.2.1 0x821404A0 PC1.2 0x0042A250 PC1.1 0x004292E0 PC1.0 0x004293F0 XB1.0 ?.
void ExtraRunOncePacks::AddRunOncePack(TESPackage* apPack, char acDay)
{
    if (!pPackageList)
        pPackageList = new BSSimpleList<RunOncePackage*>;
    BSSimpleList<RunOncePackage*>* plist = pPackageList;
    while (plist)
    {
        if (!plist->GetItem())
            break;
        RunOncePackage* pRun = plist->m_item;
        if (pRun->pPackage == apPack)
        {
            pRun->pPackage = apPack;
            pRun->cday = acDay;
            return;
        }
        plist = plist->m_pkNext;
    }
    RunOncePackage* ptempRun = (RunOncePackage*)FormHeap_Allocate(sizeof(RunOncePackage));
    pPackageList->AddHead(ptempRun);
    ptempRun->pPackage = apPack;
    ptempRun->cday = acDay;
}

// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042A4C0 XB1.2.1 ? PC1.2 0x0042A2D0 PC1.1 0x00428610 PC1.0 0x00428710 XB1.0 ?.
ExtraDistantData::ExtraDistantData() : BSExtraData(EXTRA_DISTANTDATA)
{
    LandNormal = NiPoint3(0.0f, 0.0f, 0.97f);
}

// FUNCTION PC1.2.1 0x0042A600 XB1.2.1 ? PC1.2 0x0042A410 PC1.1 0x00429360 PC1.0 0x00429470 XB1.0 ?.
ExtraEnableStateChildren::ExtraEnableStateChildren() : BSExtraData(EXTRA_ENABLESTATECHILDREN)
{
}

// FUNCTION PC1.2.1 0x0042A660 XB1.2.1 ? PC1.2 0x0042A470 PC1.1 0x004287B0 PC1.0 0x004288B0 XB1.0 ?.
ExtraRandomTeleportMarker::ExtraRandomTeleportMarker() : BSExtraData(EXTRA_TELEPORTMARKER)
{
    pMarker = 0;
}

// FUNCTION PC1.2.1 0x0042A680 XB1.2.1 ? PC1.2 0x0042A490 PC1.1 0x00428810 PC1.0 0x00428910 XB1.0 ?.
ExtraMerchantContainer::ExtraMerchantContainer() : BSExtraData(EXTRA_MERCHANTCONTAINER)
{
    pContainer = 0;
}

#ifdef VIBLIVION
static ExtraTravelHorse* s_pTravelHorseHead = 0;
static std::mutex s_kTravelHorseMutex;
#endif

// FUNCTION PC1.2.1 0x0042A6A0 XB1.2.1 ? PC1.2 0x0042A4B0 PC1.1 0x00428870 PC1.0 0x00428970 XB1.0 ?.
ExtraTravelHorse::ExtraTravelHorse() : BSExtraData(EXTRA_TRAVELHORSE)
{
    pHorse = 0;
#ifdef VIBLIVION
    pPrevTravelHorse = 0;
    pNextTravelHorse = 0;
#endif
}

#ifdef VIBLIVION
ExtraTravelHorse::~ExtraTravelHorse()
{
    UnlinkTravelHorse();
}

void ExtraTravelHorse::LinkTravelHorse()
{
    std::lock_guard<std::mutex> kLock(s_kTravelHorseMutex);
    if (pPrevTravelHorse || s_pTravelHorseHead == this)
        return;
    pNextTravelHorse = s_pTravelHorseHead;
    if (s_pTravelHorseHead)
        s_pTravelHorseHead->pPrevTravelHorse = this;
    s_pTravelHorseHead = this;
}

void ExtraTravelHorse::UnlinkTravelHorse()
{
    std::lock_guard<std::mutex> kLock(s_kTravelHorseMutex);
    if (!pPrevTravelHorse && s_pTravelHorseHead != this)
        return;
    if (pPrevTravelHorse)
        pPrevTravelHorse->pNextTravelHorse = pNextTravelHorse;
    else
        s_pTravelHorseHead = pNextTravelHorse;
    if (pNextTravelHorse)
        pNextTravelHorse->pPrevTravelHorse = pPrevTravelHorse;
    pPrevTravelHorse = 0;
    pNextTravelHorse = 0;
}

void ExtraTravelHorse::ClearTravelHorse(TESObjectREFR* apTarget)
{
    if (!apTarget)
        return;
    std::lock_guard<std::mutex> kLock(s_kTravelHorseMutex);
    for (ExtraTravelHorse* pCur = s_pTravelHorseHead; pCur;)
    {
        ExtraTravelHorse* pNext = pCur->pNextTravelHorse;
        if (pCur->pHorse == apTarget)
        {
            pCur->pHorse = 0;
            if (pCur->pPrevTravelHorse || s_pTravelHorseHead == pCur)
            {
                if (pCur->pPrevTravelHorse)
                    pCur->pPrevTravelHorse->pNextTravelHorse = pNext;
                else
                    s_pTravelHorseHead = pNext;
                if (pNext)
                    pNext->pPrevTravelHorse = pCur->pPrevTravelHorse;
                pCur->pPrevTravelHorse = 0;
                pCur->pNextTravelHorse = 0;
            }
        }
        pCur = pNext;
    }
}
#endif

// FUNCTION PC1.2.1 0x0042A6C0 XB1.2.1 ? PC1.2 0x0042A4D0 PC1.1 0x004288D0 PC1.0 0x004289D0 XB1.0 ?.
ExtraLevCreaModifier::ExtraLevCreaModifier() : BSExtraData(EXTRA_LEVCREA_MOD)
{
    iModifier = 0;
}

// FUNCTION PC1.2.1 0x0042A6E0 XB1.2.1 ? PC1.2 0x0042A4F0 PC1.1 0x00428930 PC1.0 0x00428A30 XB1.0 ?.
ExtraPersuasionPercent::ExtraPersuasionPercent() : BSExtraData(EXTRA_PERSUASIONPERCENTAGE)
{
    fpercent = 0.0f;
    fTimeStamp = 0.0f;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042A700 XB1.2.1 ? PC1.2 0x0042A510 PC1.1 0x004289A0 PC1.0 0x00428AA0 XB1.0 ?.
ExtraPoison::ExtraPoison(AlchemyItem* apPoison) : BSExtraData(EXTRA_POISON)
{
    pPoison = apPoison;
}

// FUNCTION PC1.2.1 0x0042A820 XB1.2.1 ? PC1.2 0x0042A630 PC1.1 0x00428B50 PC1.0 0x00428C50 XB1.0 ?.
ExtraXTarget::ExtraXTarget() : BSExtraData(EXTRA_XTARGET)
{
    pTarget = 0;
}

// FUNCTION PC1.2.1 0x0042A860 XB1.2.1 ? PC1.2 0x0042A670 PC1.1 0x004293C0 PC1.0 0x004294D0 XB1.0 ?.
ExtraDroppedItemList::ExtraDroppedItemList() : BSExtraData(EXTRA_DROPPEDITEMLIST)
{
}

// FUNCTION PC1.2.1 0x0042A8C0 XB1.2.1 ? PC1.2 0x0042A6D0 PC1.1 0x00428BD0 PC1.0 0x00428CD0 XB1.0 ?.
ExtraSavedMovementData::ExtraSavedMovementData() : BSExtraData(EXTRA_SAVEDMOVEMENTDATA)
{
    cVersion = pSaveLoadGame->GetCurrentVersion();
    pAnimationBuffer = 0;
    pAttachedAnimationBuffer = 0;
    pHavokBuffer = 0;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042AB10 XB1.2.1 ? PC1.2 0x0042A920 PC1.1 0x00428CA0 PC1.0 0x00428DA0 XB1.0 ?.
ExtraHeadingTarget::ExtraHeadingTarget(TESObjectREFR* apRef) : BSExtraData(EXTRA_HEAD_TRACK_TARGET)
{
    pheadingtarget = apRef;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042AB50 XB1.2.1 ? PC1.2 0x0042A960 PC1.1 0x00428CF0 PC1.0 0x00428DF0 XB1.0 ?.
ExtraHasNoRumors::ExtraHasNoRumors(bool abVal) : BSExtraData(EXTRA_NO_RUMORS)
{
    bNoRumors = abVal;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x0042AB70 XB1.2.1 ? PC1.2 0x0042A980 PC1.1 0x00428D10 PC1.0 0x00428E10 XB1.0 ?.
ExtraSound::ExtraSound(TESGameSoundHandle* apSound) : BSExtraData(EXTRA_SOUND)
{
    pHandle = apSound;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 F0x0042AE30 XB1.2.1 ? PC1.2 F0x0042AC40 PC1.1 F0x0041C120 PC1.0 F0x0041C2B0 XB1.0 ?.
// FUNCTION PC1.2.1 0x0042AC00 XB1.2.1 ? PC1.2 0x0042AA10 PC1.1 0x00428D30 PC1.0 0x00428E30 XB1.0 ?.
ExtraHaggleAmount::ExtraHaggleAmount(float afAmount) : BSExtraData(EXTRA_HAGGLE_AMOUNT)
{
    famount = afAmount;
}


// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x00428CC0 PC1.0 0x00428DC0 XB1.0 ?.
