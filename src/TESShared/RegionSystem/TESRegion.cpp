// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegion.cpp).
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include <malloc.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataList.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionDataWeather.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESWorldSpace.h"

// FUNCTION PC1.2.1 0x004A31A0 XB1.2.1 0x821D1320 PC1.2 0x004A2FD0 PC1.1 0x0049C140 PC1.0 0x0049C250 XB1.0 ?.

// FUNCTION PC1.2.1 0x004A2C30 XB1.2.1 0x821D1260 PC1.2 0x004A2A60 PC1.1 0x0049B9E0 PC1.0 0x0049BAF0 XB1.0 ?.
TESRegion::TESRegion()
{
    pDataList = new TESRegionDataList(true);
    pPointLists = new BSSimpleList<TESRegionPointList*>;
    SetFormType(REGN_ID);
    fLastWeatherUpdate = -1.0f;
    pWorldSpace = 0;
    pCurrentWeather = 0;
}

// FUNCTION PC1.2.1 0x004A2CE0 XB1.2.1 0x821D1380 PC1.2 0x004A2B10 PC1.1 0x0049BA80 PC1.0 0x0049BB90 XB1.0 ?.
TESRegion::~TESRegion()
{
    delete pDataList;
    if (pPointLists)
    {
        TESRegionPointList* area;
        for (BSSimpleList<TESRegionPointList*>* list = this->pPointLists; (area = list->m_item) != 0; list = this->pPointLists)
        {
            list->RemoveHead();
            delete area;
        }
        delete pPointLists;
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A2DB0 XB1.2.1 0x821D1460 PC1.2 0x004A2BE0 PC1.1 0x0049BB40 PC1.0 0x0049BC50 XB1.0 ?.
void TESRegion::Save()
{
    StartForm();
    if (pWorldSpace)
        AddChunk(WNAM_ID, this->pWorldSpace->GetFormID());
    for (BSSimpleList<TESRegionPointList*>* pPList = GetRegionPointLists(); pPList; pPList = pPList->m_pkNext)
    {
        if (pPList->IsEmpty())
            break;
        pPList->m_item->Save();
    }
    for (BSSimpleList<TESRegionData*>* pPList = pDataList; pPList; pPList = pPList->m_pkNext)
    {
        if (pPList->IsEmpty())
            break;
        pPList->m_item->Save();
    }
    CloseForm();
}

// Inlined; no PC body.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESRegion::SetWorldSpace(TESWorldSpace* apWorldSpace)
{
    pWorldSpace = apWorldSpace;
    if (apWorldSpace && GetBorderRegion() && !pDataHandler->GetLoadingFiles())
        apWorldSpace->SetHasBorderRegion(true);
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004A31C0 XB1.2.1 0x821D1578 PC1.2 0x004A2FF0 PC1.1 0x0049BBC0 PC1.0 0x0049BCD0 XB1.0 ?.
bool TESRegion::Load(TESFile* apFile)
{
    TESRegionPointList* plastPtList;
    UInt8 formType = apFile->GetTESForm();
    plastPtList = 0;
    if (formType != 0x2F)
        return false;
    LoadForm(apFile);
    SetInitialized(0);
    for (SInt32 echunkID = apFile->GetTESChunk(); echunkID; echunkID = apFile->GetTESChunk())
    {
        switch (echunkID)
        {
        case 'MANW':
            {
                UInt32 itempint = 0;
                apFile->GetChunkData(itempint);
                SetWorldSpace((TESWorldSpace*)(uintptr_t)itempint);
            }
            break;
        case 'DLPR':
            if (plastPtList)
                plastPtList->LoadPoints(apFile);
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        case 'ILPR':
            {
                UInt32 itemp = 0;
                apFile->GetChunkData(itemp);
                plastPtList = new TESRegionPointList(true);
                plastPtList->SetDistanceInsideAtMax(itemp);
                pPointLists->Append(plastPtList);
            }
            break;
        case 'BODR':
        case 'DMDR':
        case 'JODR':
        case 'DSDR':
        case 'NLDR':
        case 'NOCI':
        case 'PMDR':
        case 'SGDR':
        case 'TADR':
        case 'TODR':
        case 'TWDR':
            pDataHandler->GetRegionDataManager()->LoadRegionData(apFile, this);
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    for (BSSimpleList<TESRegionPointList*>* pcurrent = GetRegionPointLists(); pcurrent && pcurrent->m_item; )
    {
        if (!pcurrent->m_item->Validate(true))
        {
            TESRegionPointList* pdelete = pcurrent->m_item;
            this->pPointLists->Remove(pdelete);
            delete pdelete;
            pcurrent = pPointLists;
        }
        else
            pcurrent = pcurrent->m_pkNext;
    }
    return true;
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A2E20 XB1.2.1 0x821D1A60 PC1.2 0x004A2C50 PC1.1 0x0049BE20 PC1.0 0x0049BF30 XB1.0 ?.
void TESRegion::ClearData()
{
    if (pDataList)
        this->pDataList->Clear();
    if (pPointLists)
    {
        TESRegionPointList* pcurrentPointList;
        while (pcurrentPointList = this->pPointLists->m_item)
        {
            pPointLists->RemoveHead();
            delete pcurrentPointList;
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A3430 XB1.2.1 0x821D1B08 PC1.2 0x004A3260 PC1.1 0x0049BE90 PC1.0 0x0049BFA0 XB1.0 ?.
void TESRegion::InitItem()
{
    if (!GetInitialized())
    {
        UInt32 itempint = (UInt32)(uintptr_t)pWorldSpace;
        AddCompileIndex(itempint, GetFile(-1));
        TESWorldSpace* pworld = dynamic_cast<TESWorldSpace*>(TESForm::GetFormByNumericID(itempint));
        if (pworld)
        {
            SetWorldSpace(pworld);
        }
        SetInitialized(1);
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A2E90 XB1.2.1 ? PC1.2 0x004A2CC0 PC1.1 0x0049B900 PC1.0 0x0049BA10 XB1.0 ?.
void TESRegion::UpdateWeather()
{
    pCurrentWeather = 0;
    if (pDataList)
    {
        TESRegionDataWeather* pRDW = dynamic_cast<TESRegionDataWeather*>(this->pDataList->Find(REGION_DATA_WEATHER_ID));
        if (pRDW)
            this->pCurrentWeather = pRDW->GetRandomWeather();
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool TESDataHandler::GetLoadingFiles()
{
    return bLoadingFiles ? true : false;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004A2ED0 XB1.2.1 0x821D1BE0 PC1.2 0x004A2D00 PC1.1 0x0049BF20 PC1.0 0x0049C030 XB1.0 ?.
TESRegion* TESRegion::Copy(TESRegion* apCopyInto)
{
    TESRegion* pcopy = apCopyInto ? apCopyInto : new TESRegion;
    BSSimpleList<TESRegionPointList*>* pcurrent = GetRegionPointLists();
    TESForm::Copy(pcopy);
    GetRegionDataList()->Copy(pcopy->GetRegionDataList());
    for (; pcurrent && pcurrent->GetItem(); pcurrent = pcurrent->m_pkNext)
    {
        BSSimpleList<TESRegionPointList*>* list = pcopy->GetRegionPointLists();
        list->AddHead(pcurrent->m_item->Copy(0));
    }
    return pcopy;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A2FB0 XB1.2.1 0x821D1CD8 PC1.2 0x004A2DE0 PC1.1 0x0049C000 PC1.0 0x0049C110 XB1.0 ?.
bool TESRegion::Validate()
{
    BSSimpleList<TESRegionPointList*>* pcheck = GetRegionPointLists();
    if (!pcheck || !GetRegionDataList() || !pDataList->Validate())
        return false;
    do
    {
        if (!pcheck->GetItem())
            break;
        TESRegionPointList* area = pcheck->m_item;
        if (!area->Validate(true))
            return false;
        pcheck = pcheck->m_pkNext;
    } while (pcheck);
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004A2FF0 XB1.2.1 ? PC1.2 0x004A2E20 PC1.1 0x0049C040 PC1.0 0x0049C150 XB1.0 ?.
UInt32 TESRegion::GetSaveSize(UInt16 count)
{
    return sizeof(UInt16) + count * sizeof(SavedWeather);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A3020 XB1.2.1 0x821D1DB8 PC1.2 0x004A2E50 PC1.1 0x0049C070 PC1.0 0x0049C180 XB1.0 ?.
void TESRegion::SaveGame(SavedWeather* regions, UInt16 count)
{
    UInt16 diskCount = count;
#ifdef XENON  // saves are little-endian
    NiEndian::Swap16((char*)&diskCount, 1);
#endif
    pSaveLoadGame->SaveGameData(&diskCount, sizeof(diskCount));
    for (UInt32 i = 0; i < count; ++i)
    {
        pSaveLoadGame->SaveNumericID(&regions[i].regionID, sizeof(regions[i].regionID));
        pSaveLoadGame->SaveGameData(&regions[i].lastUpdate, sizeof(regions[i].lastUpdate));
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004A3100 XB1.2.1 0x821D1EC8 PC1.2 0x004A2F30 PC1.1 0x0049B940 PC1.0 0x0049BA50 XB1.0 ?.
void TESRegion::LoadGame()
{
    UInt16 icount;
    pSaveLoadGame->LoadGameData(&icount, 2);
    for (UInt32 i = 0; i < icount; i++)
    {
        UInt32 iregionID = 0;
        float flastWeatherUpdate = 0.0f;
        pSaveLoadGame->LoadNumericID(&iregionID, 4);
        pSaveLoadGame->LoadGameData(&flastWeatherUpdate, 4);
        RestoreWeather({iregionID, flastWeatherUpdate});
    }
}

void TESRegion::RestoreWeather(const SavedWeather& weather)
{
    TESRegion* region = dynamic_cast<TESRegion*>(TESForm::GetFormByNumericID(weather.regionID));
    if (region)
        region->fLastWeatherUpdate = weather.lastUpdate;
}
