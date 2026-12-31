// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESObject.cpp).
#include "BSShared/BSCloningProcess.h"
#include "BSShared/BSXFlags.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiBoundingVolume.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DPass.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DTextureStage.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBBlock.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBChip.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiVBDynamicSet.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectGroup.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArrayImpl.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTList.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <math.h>
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/QuantityMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TESShared/BSFadeNode.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESActorBaseData.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESTexture.h"
#include <time.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include <malloc.h>
#include "TESShared/TESObjectSTAT.h"

// GLOBAL PC1.2.1 0x00B081D0 XB1.2.1 ? PC1.2 0x00B081D0 PC1.1 0x00AC9438 PC1.0 0x00AB3E38 XB1.0 ?. Name src: OR PDB
const char* objectLabel[36] = { "Activator", "Apparatus", "Armor", "Book", "Clothing", "Container", "Door", "Ingredient", "Light", "MiscItem", "Static", "Grass", "Tree", "Weapon", "NPC", "Creature", "LeveledCreature", "Spell", "Enchantment", "Potion", "LeveledItem", "Key", "SoulGem", "Ammo", "Flora", "Furniture", "Sound", "LandTexture", "CombatStyle", "LoadScreen", "LeveledSpell", "AnimObject", "WaterType", "SubSpace", "EffectShader", "SigilStone" };






extern TESObject* pJailMarker;
extern TESObject* pDoorMarker;
extern TESObject* pTravelMarker;
extern TESObject* pTempleMarker;
extern TESObject* pHolyMarker;
extern TESObject* pNorthMarker;
extern TESObject* pMapMarker;
extern TESObject* pHorseMarker;
extern TESObject* pXMarker;
extern TESObject* pXMarkerHeading;

// Counters of model loads by scale.
// GLOBAL PC1.2.1 0x00B35AC4 XB1.2.1 ? PC1.2 0x00B35AC4 PC1.1 0x00AF2580 PC1.0 0x00ADA800 XB1.0 ?. Name src: OR PDB
static UInt32 iNumScaledModelsAdded;
// GLOBAL PC1.2.1 0x00B35AC8 XB1.2.1 ? PC1.2 0x00B35AC8 PC1.1 0x00AF2584 PC1.0 0x00ADA804 XB1.0 ?. Name src: OR PDB
static UInt32 iNumScaledModelsCloned;

// Writes the model path of a form with its extension replaced.


// FUNCTION PC1.2.1 0x004B3010 XB1.2.1 ? PC1.2 0x004B2F10 PC1.1 0x004AAB90 PC1.0 0x004AAA50 XB1.0 ?.
TESObject::~TESObject()
{
    if (m_pParentList)
        m_pParentList->lnk_Remove(this);
}

// FUNCTION PC1.2.1 0x004B3640 XB1.2.1 0x821E3A90 PC1.2 0x004B2F50 PC1.1 0x004AB360 PC1.0 0x004AAF50 XB1.0 ?.


// Shared with other empty two-argument virtuals.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0047CFC0 XB1.2.1 ? PC1.2 F0x00987960 PC1.1 F0x007DEE20 PC1.0 F0x00772FD0 XB1.0 ?.
NiAVObject* TESObject::Clone3D(TESObjectREFR* pRequester, bool deepCopy)
{
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004B3640 XB1.2.1 ? PC1.2 F0x004B2F50 PC1.1 F0x004AB360 PC1.0 F0x004AAF50 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B2320 XB1.2.1 0x821E2E50 PC1.2 0x004B2080 PC1.1 0x004AA1D0 PC1.0 0x004AA3C0 XB1.0 ?.
NiAVObject* TESBoundObject::Clone3D(TESObjectREFR* pRequester)
{
    return Clone3D(pRequester, false);
}

// Shared with AlchemyItem and others that do not override it.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B2340 XB1.2.1 0x821E3498 PC1.2 0x004B20A0 PC1.1 0x004AA1F0 PC1.0 0x004AA3E0 XB1.0 ?.
bool TESBoundObject::ReplaceModel()
{
    return ReplaceModel(TESModel::GetModel(this));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B26E0 XB1.2.1 0x821E34E8 PC1.2 0x004B2440 PC1.1 0x004AA2A0 PC1.0 0x004AA490 XB1.0 ?.
bool TESBoundObject::ReplaceModel(const char* pfilename)
{
    // The argument is ignored; the path is always recomputed.
    const char* pModelName = TESModel::GetModel(this);
    pModelLoader->ReleaseFile(pModelName);
    NiAVObject* pData3D = LoadGraphics(0);
    pData3D->UpdateProperties();
    pData3D->UpdateEffects();
    pData3D->Update(0.0f, false);
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B28E0 XB1.2.1 0x821E39A0 PC1.2 0x004B2640 PC1.1 0x004AA210 PC1.0 0x004AA400 XB1.0 ?.
bool TESBoundObject::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef,
                              bool abIdFlag, TESBoundObject* apObjecttoGet, SInt32 aicount)
{
    Actor* pActionActor = dynamic_cast<Actor*>(apActionRef);
    if (!pActionActor || !apItemActivated)
        return false;
    SInt32 icount = apItemActivated->GetExtra()->GetCount();
    if (GetFormType() == INGR_ID && pActionActor == pPlayer && icount > 1)
        return QuantityMenu::Create(icount, -1, 0, icount, apItemActivated);
    pActionActor->PickUpObject(apItemActivated, icount, abIdFlag);
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 F0x004B3640 XB1.2.1 ? PC1.2 F0x004B2F50 PC1.1 F0x004AB360 PC1.0 F0x004AAF50 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B2980 XB1.2.1 0x821E3B10 PC1.2 0x004B26E0 PC1.1 0x004AA2F0 PC1.0 0x004AA4E0 XB1.0 ?.
NiAVObject* TESBoundTreeObject::Clone3D(TESObjectREFR* pRequester, bool deepCopy)
{
    BSTreeNode* pnode = 0;
    if (GetFormType() != TREE_ID)
        return 0;
    if (BSTreeManager::GetInstance(true))
        pnode = BSTreeManager::GetInstance(true)->CreateTreeForReference(pRequester, (TESObjectTREE*)this);
    RefreshBound(pnode);
    if (pnode && pnode->GetModel() && pRequester)
        pRequester->SetSeed(pnode->GetModel()->iSeed);
    return pnode;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B2A00 XB1.2.1 0x821E3C40 PC1.2 0x004B2760 PC1.1 0x004AA370 PC1.0 0x004AA560 XB1.0 ?.
bool TESObject::IsMarker()
{
    if (!this)
        return false;
    switch (GetFormType())
    {
    case DOOR_ID:
        if (pJailMarker == this)
            return true;
        break;
    case STAT_ID:
        if (pDoorMarker == this || pTravelMarker == this || pTempleMarker == this ||
            pHolyMarker == this || pNorthMarker == this || pMapMarker == this ||
            pHorseMarker == this || pXMarker == this || pXMarkerHeading == this)
            return true;
        break;
    case ACTI_ID:
        if (!_stricmp(TESModel::GetModel(this), "EditorMarker.NIF"))
            return true;
        break;
    case LIGH_ID:
        if (!TESModel::GetModelLength(this))
            return true;
        break;
    case SBSP_ID:
        return true;
    }
    UInt32 id = GetFormID();
    return (id >= 0x64 && id <= 0x77) ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B3210 XB1.2.1 0x821E3E08 PC1.2 0x004B2F90 PC1.1 0x004AA860 PC1.0 0x004AAA70 XB1.0 ?.
void TESObject::UnClone3D(TESObjectREFR* apRequester)
{
    if (this == pDoorMarker || this == pTravelMarker)
        apRequester = 0;
    const char* path = GetModelFileName(apRequester);
    if (apRequester && apRequester->TESObjectREFR::GetScale() != 1.0f)
    {
        char pscaledFileName[0x104];
        GetScaledModelFileName(apRequester, pscaledFileName);
        pModelLoader->ReleaseFile(pscaledFileName);
        if (!pModelLoader->FindModel(pscaledFileName))
        {
            pModelLoader->ReleaseFile(path);
            iNumScaledModelsAdded--;
        }
        else
            iNumScaledModelsCloned--;
    }
    else
        pModelLoader->ReleaseFile(path);
    if (GetFormType() == NPC__ID && apRequester != pPlayer)
        ((TESNPC*)this)->ClearHeadIfPossible();
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline const char* TESObject::GetModelFileName(TESObjectREFR* apRef)
{
    const char* pworldFilename = TESBipedModelForm::GetWorldModel(this, apRef);
    if (!pworldFilename)
        pworldFilename = TESModel::GetModel(this);
    return pworldFilename;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B3310 XB1.2.1 0x821E4000 PC1.2 0x004B3090 PC1.1 0x004AA950 PC1.0 0x004AAB60 XB1.0 ?.
NiAVObject* TESObject::LoadGraphics(TESObjectREFR* apRef)
{
    const char* path = GetModelFileName(apRef);
    bool bmarker = false;
    if (apRef)
    {
        TESObject* base = (TESObject*)apRef->GetData()->pObjectReference;
        if (base && base->IsMarker())
            bmarker = true;
        if (apRef->GetScale() != 1.0f)
        {
            char pscaledFilename[0x104];
            GetScaledModelFileName(apRef, pscaledFilename);
            Model* pscaledModel = pModelLoader->FindModel(pscaledFilename);
            if (pscaledModel)
            {
                InterlockedIncrement((LONG*)&pscaledModel->iRefCount);
                iNumScaledModelsCloned++;
                NiAVObject* pData3D = pscaledModel->spObject3D;
                if (pData3D)
                    return pData3D;
            }
        }
    }
    return pModelLoader->LoadFile(path, bmarker, NiBSLODNode::GetLODMult(this), 1);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B2370 XB1.2.1 0x821E4120 PC1.2 0x004B20E0 PC1.1 0x004AA4C0 PC1.0 0x004AA6B0 XB1.0 ?.
bool TESObject::ReplaceModel()
{
    NiAVObject* pData3D = LoadGraphics(0);
    pData3D->UpdateProperties();
    pData3D->UpdateEffects();
    pData3D->Update(0.0f, false);
    return true;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.0/1.1 hold the Clone3D nodes as children of a global node, not in an NiTArray.
extern NiNode g_kClonedNodeRoot;
void RemoveClonedNode(NiNode* node);
#endif

template <> unsigned int NiTArray<NiPointer<NiNode> >::AddFirstEmpty(const NiPointer<NiNode>& element);

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B3750 XB1.2.1 0x821E2E68 PC1.2 0x004B3490 PC1.1 0x004AAE60 PC1.0 0x004AB070 XB1.0 ?.
NiAVObject* TESBoundObject::Clone3D(TESObjectREFR* pRequester, bool deepCopy)
{
    NiNode* pretNode = 0;
    if (this == pDoorMarker || this == pTravelMarker)
        pRequester = 0;
    NiAVObject* pData3D = LoadGraphics(pRequester);
    if (pData3D)
    {
        if (GetNoCollision() && pRequester)
            pRequester->SetNoCollision(true);
        float modelScale;
#ifdef VIBLIVION
        // (Original Oblivion Bug) Never hand out ModelMap's shared prototype directly:
        // BackgroundCloneThread can concurrently clone Model::spObject3D while the main
        // thread attaches/mutates it (e.g. bhkWorld::AddObjectsAndMoveController steals
        // hkRigidBody via bhkRigidBodyT(spbhkBody) -> SethkObject(0), leaving the clone
        // with an empty default bhkRigidBodyCinfo / null hkShape) or steps its live body.
        if (!deepCopy && (GetFormType() == ACTI_ID || GetFormType() == CREA_ID)
            && HasMorpherController(pData3D))
            deepCopy = true;
#else
        if (!deepCopy && pData3D->GetRefCount() == 1)
        {
            bool bScale = false;
            switch (GetFormType())
            {
            case ACTI_ID:
            case CREA_ID:
                if (HasMorpherController(pData3D))
                    deepCopy = true;
                bScale = true;
                break;
            case DOOR_ID:
            {
                NiNode* node = pData3D->IsNode();
                if (node && node->GetAt(0) && node->GetAt(0)->GetControllers())
                {
                    NiObject* po = node->GetAt(0)->GetControllers();
                    NiControllerManager* pmanager = (NiControllerManager*)NiObject::DynamicCast(
                        &NiControllerManager::ms_RTTI, po);
                    if (pmanager && pmanager->GetSequenceByName("Unequip"))
                        bScale = true;
                }
                break;
            }
            case ARMO_ID:
            {
                TESObjectARMO* parmor = dynamic_cast<TESObjectARMO*>(this);
                if (parmor && parmor->TESBipedModelForm::FillsBipedSlot(BO_SHIELD, false))
                    bScale = true;
                break;
            }
            case WEAP_ID:
            case AMMO_ID:
            case NPC__ID:
                bScale = true;
                break;
            }
            if (!bScale)
            {
                NiExtraData* pextraData = pData3D->GetExtraData(BSXFlags::pTag);
                BSXFlags* bsx = (BSXFlags*)pextraData;
                if (!(bsx && bsx->QFlame()))
                {
                    if (pRequester)
                    {
                        modelScale = pData3D->m_kLocal.m_fScale;
                        if (pRequester->GetScale() != modelScale)
                            bScale = true;
                    }
                    if (!bScale)
                    {
                        pretNode = (NiNode*)pData3D;
                    }
                }
            }
        }
#endif
        if (!pretNode)
        {
            float fscale = 1.0f;
            if (pRequester)
                fscale = pRequester->TESObjectREFR::GetScale();
            modelScale = pData3D->m_kLocal.m_fScale;
            if (modelScale == fscale)
                fscale = 1.0f;
            else if (fscale == 0.0f)
            {
                Warning("%s has a scale of 0.  Change it in the editor.", pRequester->GetFullName());
                fscale = 1.0f;
            }
            BSCloningProcess cloneData(fscale);
            if (deepCopy)
            {
                NiPointer<NiObject> obj = tes->CreateDeepCopySameTextures(pData3D, cloneData);
                if (obj && obj->IsNode())
                {
                    pretNode = (NiNode*)(NiObject*)obj;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    g_kClonedNodeRoot.AttachChild(pretNode, true);  // 1.0/1.1: NiNode::AttachChild (1.0 0x701D30)
#else
                    TESBoundObject::spNodeA.AddFirstEmpty(pretNode);
#endif
                }
                else
                {
                    NiNode* node = new NiNode(0);
                    node->AttachChild((NiAVObject*)(NiObject*)obj, true);
                    pretNode = node;
                }
            }
            else
                pretNode = (NiNode*)pData3D->Clone(cloneData);
            if (fscale != 1.0f && (modelScale = pData3D->m_kLocal.m_fScale) == 1.0f)
            {
                pretNode->SetScale(fscale);
                char pscaledFileName[0x104];
                GetScaledModelFileName(pRequester, pscaledFileName);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                if (pModelLoader->pLock)  // 1.0/1.1: model map guarded by the loader lock
                    pModelLoader->pLock->Enter("na");
#endif
                if (!pModelLoader->FindModel(pscaledFileName))
                {
                    Model* pmodel = new Model(pscaledFileName, pretNode);
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
                    if (!pModelLoader->AddModel(pscaledFileName, pmodel))
                        delete pmodel;
                    else
                        iNumScaledModelsAdded++;
#else
                    pModelLoader->AddModel(pscaledFileName, pmodel);
                    iNumScaledModelsAdded++;
#endif
                }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                if (pModelLoader->pLock)
                    pModelLoader->pLock->Leave();
#endif
                NiNode* pbasenode = (NiNode*)Clone3D(pRequester, deepCopy);
                if (pretNode != pbasenode)
                {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                    RemoveClonedNode(pretNode);
#else
                    TESBoundObject::spNodeA.Remove(pretNode);
#endif
                }
                return pbasenode;
            }
        }
        if (pretNode)
        {
            pretNode->m_uFlags &= ~1;
            pretNode->SetScale(1.0f);
            pretNode->SetRotate(NiMatrix3::IDENTITY);
            pretNode->SetTranslate(NiPoint3::ZERO);
            if (pretNode->GetParent())
                pretNode->m_pkParent = 0;
        }
    }
    return pretNode;
}

// FUNCTION PC1.2.1 0x004B2FF0 XB1.2.1 ? PC1.2 0x004B2D30 PC1.1 0x004AAB70 PC1.0 0x004AAD80 XB1.0 ?.
TESBoundObject::TESBoundObject()
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B3030 XB1.2.1 0x821E3570 PC1.2 0x004B2D50 PC1.1 0x004AABB0 PC1.0 0x004AADA0 XB1.0 ?.
void TESBoundObject::CreateDistant3D(NiPoint3* apLocArray, NiPoint3* apRotArray,
    float* apColorArray, UInt32 aiArraySize, UInt32 aiCellChunk, UInt32 aiCellKey, NiNode* apInstancedNode, NiNode* apFullNode)
{
    if (!apFullNode || !apLocArray || !apRotArray || !apColorArray || !aiArraySize)
        return;
    char pfarModel[MAX_PATH];
    TESModel::GetDistantModelName(pfarModel, this);
    if (!pfarModel[0])
        return;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    TESTextureList* pdistantModelTextureList = GetDistantModelTextureList();
#endif
    for (UInt32 i = 0; i < aiArraySize; i++)
    {
        DISTANT_3D_LOC_DATA* pdistantdata = new DISTANT_3D_LOC_DATA;
        pdistantdata->spDistantNode = apFullNode;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pdistantdata->fScale = (float)floor(apColorArray[i]) * 0.01f;
#else
        pdistantdata->fScale = (float)floor(apColorArray[i]) / 100.0;
#endif
        pdistantdata->Position.x = (float)floor(apLocArray[i].x);
        pdistantdata->Position.y = (float)floor(apLocArray[i].y);
        pdistantdata->Position.z = (float)floor(apLocArray[i].z);
        pdistantdata->Rotation.x = apRotArray[i].x;
        pdistantdata->Rotation.y = apRotArray[i].y;
        pdistantdata->Rotation.z = apRotArray[i].z;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        pModelLoader->QueueDistantLOD(pfarModel, pdistantdata);
#else
        pModelLoader->QueueDistantLOD(pfarModel, pdistantdata, pdistantModelTextureList);
#endif
    }
    TESBoundObject::AddBaseDistantData(this, aiArraySize, aiCellKey);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004B2B00 XB1.2.1 0x821E3F80 PC1.2 0x004B2860 PC1.1 0x004AA460 PC1.0 0x004AA650 XB1.0 ?.
void TESObject::GetScaledModelFileName(TESObjectREFR* apRef, char* apScaledFileName)
{
    const char* base = GetModelFileName(apRef);
    float scale = apRef->GetScale() * 100.0f;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    sprintf(apScaledFileName, "%s%i", base, (SInt32)scale);
#else
    sprintf(apScaledFileName, "%s%i", base, FastFloatToInt(scale));
#endif
}

// FUNCTION PC1.2.1 F0x004B3640 XB1.2.1 ? PC1.2 F0x004B2F50 PC1.1 F0x004AB360 PC1.0 F0x004AAF50 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B31D0 XB1.2.1 ? PC1.2 0x004B2EF0 PC1.1 0x004AAD20 PC1.0 0x004AAF10 XB1.0 ?.
TESBoundAnimObject::TESBoundAnimObject()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B2BD0 XB1.2.1 ? PC1.2 0x004B2930 PC1.1 - PC1.0 - XB1.0 ?.
TESTextureList* TESBoundObject::GetDistantModelTextureList()
{
    TESTextureList* entry = 0;
    return TESBoundObject::DistantModelTextureListsMap.GetAt(GetFormID(), entry) ? entry : 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B2C00 XB1.2.1 ? PC1.2 0x004B2960 PC1.1 - PC1.0 - XB1.0 ?.
void TESBoundObject::SaveDistantModelTextureList()
{
    char pfarModel[0x104];
    TESTextureList* ptextureList = 0;
    UInt32 id = iFormID;
    if (TESBoundObject::DistantModelTextureListsMap.GetAt(id, ptextureList) && ptextureList)
    {
        TESForm* entry = (TESForm*)ptextureList;
        TESModel::GetDistantModelName(pfarModel, this);
        entry->TESForm::InitLoadGame('LTMD', (UInt32)(uintptr_t)pfarModel);
    }
}

// INIT PC1.2.1 0x009E26C0 XB1.2.1 0x829E4140 PC1.2 0x009E23E0 PC1.1 0x009AB140 PC1.0 0x009A12A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B35ACC XB1.2.1 0x82AF1FC0 PC1.2 0x00B35ACC PC1.1 0x00AF2598 PC1.0 0x00ADA818 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(TESObjectExtraData, NiExtraData);

// FUNCTION PC1.2.1 0x004B2E00 XB1.2.1 0x821E5208 PC1.2 0x004B2B60 PC1.1 0x004AA5B0 PC1.0 0x004AA7A0 XB1.0 ?.
TESObjectExtraData::~TESObjectExtraData()
{
    pReference = 0;
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004B35B0 XB1.2.1 0x821E2D28 PC1.2 0x004B3330 PC1.1 0x004AADD0 PC1.0 0x004AAFE0 XB1.0 ?.
void TESObjectExtraData::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    pkStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    TESObjectREFR* attached = pReference;
    pkStrings->Add(NiGetViewerString("Attached Ref", attached));
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004B23A0 XB1.2.1 ? PC1.2 0x004B2110 PC1.1 0x004AA4F0 PC1.0 0x004AA6E0 XB1.0 ?.
TESObjectList::TESObjectList(bool modelload)
{
    lnk_dwCount = 0;
    lnk_lpRoot = 0;
    lnk_lpTail = 0;
    pOwner = 0;
}

// FUNCTION PC1.2.1 0x004B2470 XB1.2.1 ? PC1.2 0x004B21D0 PC1.1 0x004AA160 PC1.0 0x004AA350 XB1.0 ?.
TESObjectExtraData::TESObjectExtraData()
{
    SetName("REF");
    pReference = 0;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004D67C0 XB1.2.1 0x82224BE8 PC1.2 0x004D67D0 PC1.1 0x004CCF80 PC1.0 0x004CD140 XB1.0 ?.
TESObjectExtraData::TESObjectExtraData(TESObjectREFR* apRef)
{
    SetName("REF");
    pReference = apRef;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B2650 XB1.2.1 0x821E2DC8 PC1.2 0x004B23B0 PC1.1 0x004AA5F0 PC1.0 0x004AA7E0 XB1.0 ?.
NiObject* TESObjectExtraData::CreateClone(NiCloningProcess& arCloneData)
{
    TESObjectExtraData* pextra = new TESObjectExtraData;
    CopyMembers(pextra, arCloneData);
    return pextra;
}

// Shared with every class that only forwards slot 46.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B2970 XB1.2.1 0x821E3A88 PC1.2 0x004B26D0 PC1.1 F0x004AA2A0 PC1.0 F0x004AA490 XB1.0 ?.
bool TESBoundAnimObject::ReplaceModel(const char* pfilename)
{
    return TESBoundObject::ReplaceModel(pfilename);
}

// FUNCTION PC1.2.1 0x004B31F0 XB1.2.1 ? PC1.2 0x004B2F30 PC1.1 0x004AAD40 PC1.0 0x004AAF30 XB1.0 ?.
TESBoundTreeObject::TESBoundTreeObject()
{
}

// FUNCTION PC1.2.1 0x004B2D30 XB1.2.1 ? PC1.2 0x004B2A90 PC1.1 0x00701460 PC1.0 0x007016C0 XB1.0 ?.
template <>
inline NiTArray<NiPointer<NiAVObject> >::NiTArray(unsigned int maxSize, unsigned int blockSize)
{
    m_usMaxSize = maxSize;
    m_usGrowBy = blockSize;
    m_usSize = 0;
    m_usESize = 0;
    if (m_usMaxSize > 0)
        m_pBase = new NiPointer<NiAVObject>[m_usMaxSize];
    else
        m_pBase = 0;
}

// FUNCTION PC1.2.1 0x004B2B70 XB1.2.1 ? PC1.2 0x004B28D0 PC1.1 0x004AAA40 PC1.0 0x004AAC50 XB1.0 ?.
TESObjectList::~TESObjectList()
{
    lnk_Destroy();
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B2410 XB1.2.1 0x821E4260 PC1.2 0x004B2180 PC1.1 0x004AA560 PC1.0 0x004AA750 XB1.0 ?.
void TESObjectList::lnk_Destroy()
{
    while (lnk_lpTail)
    {
        TESObject* lpNode = this->lnk_lpTail->nod_lpPrev;
        delete lnk_lpTail;
        lnk_lpTail = lpNode;
    }
    lnk_dwCount = 0;
    lnk_lpRoot = 0;
    lnk_lpTail = 0;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B23C0 XB1.2.1 ? PC1.2 0x004B2130 PC1.1 0x004AA510 PC1.0 0x004AA700 XB1.0 ?.
void TESObjectList::lnk_Remove(TESObject* lpNode) throw()
{
    TESObject* pSelect = lnk_lpRoot;
    if (lpNode == pSelect)
        this->lnk_lpRoot = pSelect->nod_lpNext;
    pSelect = lnk_lpTail;
    if (lpNode == pSelect)
        this->lnk_lpTail = pSelect->nod_lpPrev;
    if (lpNode->nod_lpPrev)
        lpNode->nod_lpPrev->nod_lpNext = lpNode->nod_lpNext;
    if (lpNode->nod_lpNext)
        lpNode->nod_lpNext->nod_lpPrev = lpNode->nod_lpPrev;
    lpNode->SetParentList(0);
    --lnk_dwCount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESObject* TESObjectList::lnk_Place(TESObject* lpNode, TESObject* lpNew)
{
    lpNode->nod_lpPrev = lpNew;
    if (lpNew)
    {
        lpNode->nod_lpNext = lpNew->nod_lpNext;
        if (lpNew->nod_GetNext())
            lpNew->nod_lpNext->nod_lpPrev = lpNode;
        lpNew->nod_lpNext = lpNode;
    }
    else
    {
        lpNode->nod_lpNext = 0;
    }
    if (!lpNode->nod_GetNext())
        lnk_lpTail = lpNode;
    if (!lpNode->nod_GetPrev())
        lnk_lpRoot = lpNode;
    ++lnk_dwCount;
    lpNode->m_pParentList = this;
    return lpNode;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004B2B80 XB1.2.1 0x821E41E8 PC1.2 0x004B28E0 PC1.1 0x004AAA50 PC1.0 0x004AAC60 XB1.0 ?.
TESObject* TESObjectList::lnk_Append(TESObject* lpNew)
{
    return lnk_Place(lpNew, lnk_lpTail);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESObjectExtraData::CopyMembers(TESObjectExtraData* pkDest, NiCloningProcess& kCloning)
{
    NiExtraData::CopyMembers(pkDest, kCloning);
    pkDest->pReference = pReference;
}

// FUNCTION PC1.2.1 0x004027F0 XB1.2.1 0x82112A00 PC1.2 0x00402800 PC1.1 0x00401160 PC1.0 0x00401EE0 XB1.0 ?.
// FUNCTION PC1.2.1 0x004B2F60 XB1.2.1 0x821E4F10 PC1.2 0x004B2CA0 PC1.1 0x00701A10 PC1.0 0x00701C70 XB1.0 ?.
template class NiTArray<NiPointer<NiAVObject> >;

// Writes the model path of a form that has a model into buffer.

// Empties the global node array.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B26D0 XB1.2.1 ? PC1.2 0x004B2430 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESBoundObject::CleanUp()
{
    TESBoundObject::spNodeA.RemoveAll();
}


// A distant object and how many times it is placed in a cell. Name src: EXE
// Type location src: inferred.
struct BASE_DISTANT_DATA
{
    TESBoundObject* pBaseObject;        // 00. Name src: OR PDB
    UInt32 iCount;                 // 04. Name src: OR PDB
};

template <>
NiTPointerMap<unsigned int, BSSimpleList<BASE_DISTANT_DATA*>*>::~NiTPointerMap();

// Distant objects placed per cell key.
// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 0x004AAD60 PC1.0 0x004AAF70 XB1.0 ?.
// INIT PC1.2.1 0x009E26F0 XB1.2.1 ? PC1.2 0x009E2410 PC1.1 0x009AB160 PC1.0 0x009A12C0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B670 XB1.2.1 ? PC1.2 0x00A1B390 PC1.1 0x009F1B50 PC1.0 0x009E04D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08300 XB1.2.1 0x82A71044 PC1.2 0x00B08300 PC1.1 0x00AF2588 PC1.0 0x00ADA808 XB1.0 ?. Name src: OR PDB
NiTPointerMap<unsigned int, BSSimpleList<BASE_DISTANT_DATA*>*> TESBoundObject::DistantDataMap;

// Adds placements of a distant object to a cell's list.
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B2730 XB1.2.1 0x821E3708 PC1.2 0x004B2490 PC1.1 0x004AA6A0 PC1.0 0x004AA890 XB1.0 ?.
void TESBoundObject::AddBaseDistantData(TESBoundObject* object, UInt32 count, UInt32 aiCellKey)
{
    if (!object || !count)
        return;
    BSSimpleList<BASE_DISTANT_DATA*>* plist = 0;
    if (!TESBoundObject::DistantDataMap.GetAt(aiCellKey, plist) || !plist)
    {
        plist = new BSSimpleList<BASE_DISTANT_DATA*>;
        TESBoundObject::DistantDataMap.SetAt(aiCellKey, plist);
    }
    BASE_DISTANT_DATA* pbasedata = 0;
    BSSimpleList<BASE_DISTANT_DATA*>* pcelllist = plist;
    while (pcelllist)
    {
        if (pcelllist->IsEmpty())
            break;
        if (pcelllist->m_item->pBaseObject == object)
        {
            pbasedata = pcelllist->m_item;
            break;
        }
        pcelllist = pcelllist->m_pkNext;
    }
    if (!pbasedata)
    {
        pbasedata = new BASE_DISTANT_DATA;
        pbasedata->pBaseObject = object;
        pbasedata->iCount = 0;
        plist->AddHead(pbasedata);
    }
    pbasedata->iCount += count;
}

// Releases the distant object models of a cell and drops its list.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B27F0 XB1.2.1 0x821E3890 PC1.2 0x004B2550 PC1.1 0x004AA770 PC1.0 0x004AA960 XB1.0 ?.
void TESBoundObject::ReleaseBaseDistantData(UInt32 aiCellKey)
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    pModelLoader->LoadQueuedPriority(0x1E, false);
#endif
    BSSimpleList<BASE_DISTANT_DATA*>* pcelllist = 0;
    if (!TESBoundObject::DistantDataMap.GetAt(aiCellKey, pcelllist))
        return;
    if (!pcelllist)
        return;
    while (!pcelllist->IsEmpty())
    {
        BASE_DISTANT_DATA* pbasedata = pcelllist->m_item;
        if (pbasedata->pBaseObject && pbasedata->iCount)
        {
            char pfarModel[0x104];
            TESModel::GetDistantModelName(pfarModel, pbasedata->pBaseObject);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            pModelLoader->ReleaseModelCount(pfarModel, pbasedata->iCount);
#else
            pModelLoader->ReleaseModel(pfarModel, 1, pbasedata->iCount);
#endif
        }
        delete pbasedata;
        pcelllist->RemoveHead();
    }
    delete pcelllist;
    TESBoundObject::DistantDataMap.RemoveAt(aiCellKey);
}

// Name src: inferred.
// FUNCTION PC1.2.1 F0x00629260 XB1.2.1 ? PC1.2 F0x004B20D0 PC1.1 F0x006E5BC0 PC1.0 F0x0061BB30 XB1.0 ?.
void TESObject::SetObjectList(TESObjectList* owner)
{
    m_pParentList = owner;
}

// Nodes held by TESBoundObject::Clone3D.
// INIT PC1.2.1 0x009E26E0 XB1.2.1 ? PC1.2 0x009E2400 PC1.1 ? PC1.0 ? XB1.0 ?.
// DEST PC1.2.1 0x00A1B630 XB1.2.1 ? PC1.2 0x00A1B350 PC1.1 ? PC1.0 ? XB1.0 ?.
// GLOBAL PC1.2.1 0x00B082F0 XB1.2.1 ? PC1.2 0x00B082F0 PC1.1 ? PC1.0 ? XB1.0 ?. Name src: OR PDB
NiTArray<NiPointer<NiAVObject> > TESBoundObject::spNodeA;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
// INIT PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x009AB180 PC1.0 0x009A12E0 XB1.0 ?.
// DEST PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x009F1B40 PC1.0 0x009E04C0 XB1.0 ?.
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AF2600 PC1.0 0x00ADA880 XB1.0 ?. Name src: inferred
NiNode g_kClonedNodeRoot(0);
#endif

// Name & args & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x004B24F0 XB1.2.1 ? PC1.2 0x004B2250 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void TESBoundTreeObject::UnClone3D(TESObjectREFR* apRequester)
{
}
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
bool TESBoundTreeObject::ReplaceModel()
{
    return true;
}
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004943A0 XB1.2.1 ? PC1.2 F0x0060CE30 PC1.1 F0x007C4820 PC1.0 F0x007B5DF0 XB1.0 ?.
NiAVObject* TESBoundTreeObject::LoadGraphics(TESObjectREFR* apRef)
{
    return 0;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006FE080 XB1.2.1 ? PC1.2 F0x00401230 PC1.1 F0x006D2060 PC1.0 F0x00401500 XB1.0 ?.
bool TESObject::ReplaceModel(BipedAnim* biped)
{
    return false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void TESObject::Set3D(class NiAVObject * pNode)
{
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
void TESBoundTreeObject::RefreshBound(class BSTreeNode * apTree)
{
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004B2360 XB1.2.1 ? PC1.2 F0x004A6BB0 PC1.1 F0x00771C90 PC1.0 F0x0049F7A0 XB1.0 ?.
TESObject* TESObject::GetNext()
{
    return nod_lpNext;
}

// Name src: inferred.
// FUNCTION PC1.2.1 0x004B2460 XB1.2.1 ? PC1.2 F0x0046C940 PC1.1 F0x0077DD90 PC1.0 F0x007FF000 XB1.0 ?.
TESObject* TESObjectList::GetFirst()
{
    return lnk_lpRoot;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004B2C80 XB1.2.1 0x821E43B0 PC1.2 0x004B29E0 PC1.1 - PC1.0 - XB1.0 ?.
void TESBoundObject::DeleteDistantModelTextureLists()
{
    NiTMapIterator kPos = TESBoundObject::DistantModelTextureListsMap.GetFirstPos();
    while (kPos)
    {
        unsigned int uiKey;
        TESTextureList* pList;
        TESBoundObject::DistantModelTextureListsMap.GetNext(kPos, uiKey, pList);
        if (pList)
            delete pList;
    }
    TESBoundObject::DistantModelTextureListsMap.RemoveAll();
}

// INIT PC1.2.1 0x009E2740 XB1.2.1 ? PC1.2 0x009E2460 PC1.1 0x009AB760 PC1.0 0x009A14A0 XB1.0 ?.
// DEST PC1.2.1 0x00A1B680 XB1.2.1 ? PC1.2 0x00A1B3A0 PC1.1 0x009F1B80 PC1.0 0x009E0500 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08310 XB1.2.1 ? PC1.2 0x00B08310 PC1.1 0x00AF29D8 PC1.0 0x00ADAB90 XB1.0 ?. Name src: OR PDB
NiTPointerMap<unsigned int, TESTextureList*> TESBoundObject::DistantModelTextureListsMap;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
TESObject* TESObject::nod_GetNext()
{
    return nod_lpNext;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
TESObject* TESObject::nod_GetPrev()
{
    return nod_lpPrev;
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x004B3680 XB1.2.1 0x821E45C8 PC1.2 0x004B33C0 PC1.1 0x00701840 PC1.0 0x00701AA0 XB1.0 ?.
template <>
unsigned int NiTArray<NiPointer<NiNode> >::AddFirstEmpty(const NiPointer<NiNode>& element)
{
    if (element == NiPointer<NiNode>(0))
        return (unsigned int)~0;

    for (unsigned short i = 0; i < m_usSize; i++)
    {
        if (m_pBase[i] == NiPointer<NiNode>(0))
        {
            m_pBase[i] = element;
            m_usESize++;
            return i;
        }
    }

    return Add(element);
}
