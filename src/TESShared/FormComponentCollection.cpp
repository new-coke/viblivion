// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/FormComponentCollection.cpp).
#include <ctype.h>
#include <type_traits>
#include <typeinfo>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include <intrin.h>
#include <malloc.h>
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include "SDK/zlib/zlib121/zlib.h"
#include <stdlib.h>
#include <string.h>
#include "TESShared/BSString.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimation.h"
#include "TESShared/TESAttackDamageForm.h"
#include "TESShared/TESAttributes.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESDescription.h"
#include "TESShared/TESEnchantableForm.h"
#include "TESShared/TESFile.h"
#include "TESShared/FormSourceFileIndex.h"
#include "TESShared/TESForm.h"
#include "TESShared/TESFullName.h"
#include "TESShared/TESHealthForm.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESModelList.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectBOOK.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESAmmo.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESSoulGem.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESProduceForm.h"
#include "TESShared/TESQualityForm.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESRaceForm.h"
#include "TESShared/TESReactionForm.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScriptableForm.h"
#include "TESShared/TESSoundFile.h"
#include "TESShared/TESSpellList.h"
#include "TESShared/TESTexture.h"
#include "TESShared/TESUsesForm.h"
#include "TESShared/TESValueForm.h"
#include "TESShared/TESWeightForm.h"
#include <time.h>
#include "Types.h"
#include <windows.h>

// FUNCTION PC1.2.1 0x0046C620 XB1.2.1 0x821922B8 PC1.2 0x0046C520 PC1.1 0x00465E50 PC1.0 0x00465EA0 XB1.0 ?.
// FUNCTION PC1.2.1 0x00466E60 XB1.2.1 ? PC1.2 0x00466D00 PC1.1 0x00460B70 PC1.0 0x00460B10 XB1.0 ?.
FormComponentCollection::FormComponentCollection()
{
    ClearFormComponentArray();
}

namespace
{
    template <class Component>
    Component* FindComponent(TESForm* form)
    {
        return dynamic_cast<Component*>(form);
    }

    template <class Component, class Form>
    std::enable_if_t<std::is_convertible<Form*, Component*>::value, Component*> FindComponent(Form* form)
    {
        return static_cast<Component*>(form);
    }

    template <class Component, class Form>
    std::enable_if_t<!std::is_convertible<Form*, Component*>::value, Component*> FindComponent(Form*)
    {
        return nullptr;
    }

    template <class Form>
    void FillComponents(BaseFormComponent* (&slots)[26], Form* form)
    {
        slots[0] = static_cast<TESForm*>(form);
        slots[1] = FindComponent<TESAIForm>(form);
        slots[2] = FindComponent<TESAnimation>(form);
        slots[3] = FindComponent<TESActorBaseData>(form);
        slots[4] = FindComponent<TESAttackDamageForm>(form);
        slots[5] = FindComponent<TESAttributes>(form);
        slots[6] = FindComponent<TESBipedModelForm>(form);
        slots[7] = FindComponent<TESContainer>(form);
        slots[8] = FindComponent<TESDescription>(form);
        slots[9] = FindComponent<TESEnchantableForm>(form);
        slots[10] = FindComponent<TESFullName>(form);
        slots[11] = FindComponent<TESHealthForm>(form);
        slots[12] = FindComponent<TESTexture>(form);
        slots[13] = FindComponent<TESLeveledList>(form);
        slots[14] = FindComponent<TESModel>(form);
        slots[15] = FindComponent<TESProduceForm>(form);
        slots[16] = FindComponent<TESQualityForm>(form);
        slots[17] = FindComponent<TESRaceForm>(form);
        slots[18] = FindComponent<TESScriptableForm>(form);
        slots[19] = FindComponent<TESSpellList>(form);
        slots[20] = FindComponent<TESUsesForm>(form);
        slots[21] = FindComponent<TESValueForm>(form);
        slots[22] = FindComponent<TESWeightForm>(form);
        slots[23] = FindComponent<TESSoundFile>(form);
        slots[24] = FindComponent<TESReactionForm>(form);
        slots[25] = FindComponent<TESModelList>(form);
    }

    template <class Form>
    void FillForRecordType(BaseFormComponent* (&slots)[26], TESForm* form)
    {
        // Record tags can also occur on subclasses or partially constructed
        // objects. Only the exact C++ type has the known component layout.
        if (typeid(*form) == typeid(Form))
            FillComponents(slots, static_cast<Form*>(form));
        else
            FillComponents(slots, form);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00466E80 XB1.2.1 0x8218D638 PC1.2 0x00466D20 PC1.1 0x00460B90 PC1.0 0x00460B30 XB1.0 ?.
void FormComponentCollection::InitFormComponentArray(TESForm* apForm)
{
    if (apForm && FormSourceFileIndex::current)
    {
        switch (apForm->GetFormType())
        {
        case APPA_ID: return FillForRecordType<TESObjectAPPA>(pFCArray, apForm);
        case ARMO_ID: return FillForRecordType<TESObjectARMO>(pFCArray, apForm);
        case BOOK_ID: return FillForRecordType<TESObjectBOOK>(pFCArray, apForm);
        case CLOT_ID: return FillForRecordType<TESObjectCLOT>(pFCArray, apForm);
        case WEAP_ID: return FillForRecordType<TESObjectWEAP>(pFCArray, apForm);
        case AMMO_ID: return FillForRecordType<TESAmmo>(pFCArray, apForm);
        case NPC__ID: return FillForRecordType<TESNPC>(pFCArray, apForm);
        case SLGM_ID: return FillForRecordType<TESSoulGem>(pFCArray, apForm);
        }
    }
    FillComponents(pFCArray, apForm);
}

// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
FormComponentCollection::~FormComponentCollection()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00466D80 XB1.2.1 ? PC1.2 0x00466C20 PC1.1 0x00460AA0 PC1.0 0x00460A40 XB1.0 ?.
void FormComponentCollection::InitializeDataAllComponents()
{
    for (SInt32 i = 0; i < 26; i++)
    {
        if (pFCArray[i])
            this->pFCArray[i]->InitializeDataComponent();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00466DA0 XB1.2.1 ? PC1.2 0x00466C40 PC1.1 0x00460AC0 PC1.0 0x00460A60 XB1.0 ?.
void FormComponentCollection::ClearDataAllComponents()
{
    for (SInt32 i = 0; i < 26; i++)
    {
        if (pFCArray[i])
            this->pFCArray[i]->ClearDataComponent();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00466DD0 XB1.2.1 ? PC1.2 0x00466C70 PC1.1 0x00460AE0 PC1.0 0x00460A80 XB1.0 ?.
void FormComponentCollection::CopyAllComponents(FormComponentCollection* apFCC)
{
    if (!apFCC)
        return;
    for (SInt32 i = 0; i < 26; i++)
    {
        if (pFCArray[i] && apFCC->pFCArray[i])
            this->pFCArray[i]->CopyComponent(apFCC->pFCArray[i]);
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00466E10 XB1.2.1 ? PC1.2 0x00466CB0 PC1.1 0x00460B20 PC1.0 0x00460AC0 XB1.0 ?.
bool FormComponentCollection::CompareAllComponents(FormComponentCollection* apFCC)
{
    if (!apFCC)
        return true;
    for (SInt32 i = 0; i < 26; i++)
    {
        if (pFCArray[i])
        {
            if (this->pFCArray[i]->CompareComponent(apFCC->pFCArray[i]))
                return true;
        }
        else if (apFCC->pFCArray[i])
            return true;
    }
    return false;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void FormComponentCollection::ClearFormComponentArray()
{
    memset(this, 0, sizeof(FormComponentCollection));
}
