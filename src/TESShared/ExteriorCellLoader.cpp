// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ExteriorCellLoader.cpp).
// GLOBAL PC1.2.1 0x00B35B94 XB1.2.1 ? PC1.2 0x00B35B94 PC1.1 0x00AF31CC PC1.0 0x00ADB01C XB1.0 ?. Name src: inferred
#ifdef _WIN32
volatile long g_iExteriorCellLoaderTaskCount;
#else
volatile LONG g_iExteriorCellLoaderTaskCount;   // LONG is 32-bit here (Win32Compat.h); long is 64
#endif
#define BSTASK_TOTAL_COUNT g_iExteriorCellLoaderTaskCount
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Interface.h"
#include <stdio.h>
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/Renderer.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESWorldSpace.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009E2A50 XB1.2.1 ? PC1.2 0x009E2770 PC1.1 0x009ACBE0 PC1.0 0x009A1F80 XB1.0 ?.
// DEST PC1.2.1 0x00A1B7E0 XB1.2.1 ? PC1.2 0x00A1B500 PC1.1 0x009F1CD0 PC1.0 0x009E0650 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B08960 XB1.2.1 ? PC1.2 0x00B08960 PC1.1 0x00AF302C PC1.0 0x00ADAF2C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bBackgroundCellLoads("bBackgroundCellLoads:BackgroundLoad", true);

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// ---- 1.0/1.1: single-task IOInterface loader (pre-1.2 IO system) ----
// Sleeps (abReal) or advances the fake clock by the time. Name src: inferred
void SleepOrAdvanceClock(UInt32 auiMilliseconds, bool abReal);

// Left edge of the debug text.
// GLOBAL PC1.2.1 0x00B02E24 XB1.2.1 ? PC1.2 0x00B02E24 PC1.1 0x00AEACF8 PC1.0 0x00AD53E8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;

// Guards the queued cell map and the current cell.
// INIT PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x009ACBC0 PC1.0 0x009A1F60 XB1.0 ?.
// DEST PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x009F1CC0 PC1.0 0x009E0640 XB1.0 ?.
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AF3080 PC1.0 0x00ADAF80 XB1.0 ?. Name src: inferred
static IOLock kExteriorCellLoaderLock;

// GLOBAL PC1.2.1 0x00B35B90 XB1.2.1 0x82AF1400 PC1.2 0x00B35B90 PC1.1 0x00AF3000 PC1.0 0x00ADAF00 XB1.0 ?. Name src: OR PDB
ExteriorCellLoader* pExteriorCellLoader;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B4CD0 PC1.0 0x004B4E10 XB1.0 ?.
void ExteriorCellLoader::AddCellToBuffer(TESObjectCELL* apCell)
{
    if (apCell && apCell->Get3D())
        tes->AddToBuffer(apCell);
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B4D00 PC1.0 0x004B4E40 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B4D20 PC1.0 0x004B4E60 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B4D50 PC1.0 0x004B4E90 XB1.0 ?.
// Name & args src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B4D70 PC1.0 0x004B4EB0 XB1.0 ?.

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004B4DC0 PC1.0 F0x004B4F00 XB1.0 ?.
void ExteriorCellLoaderTask::Run()
{
    if (pOwner)
        ((ExteriorCellLoader*)pOwner)->LoadCellData(pData);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B4DE0 PC1.0 0x004B4F20 XB1.0 ?.
EXTERIOR_CELL_DATA* ExteriorCellLoaderTask::GetCellData()
{
    kExteriorCellLoaderLock.Lock();
    EXTERIOR_CELL_DATA* pResult = pData;
    kExteriorCellLoaderLock.Unlock();
    return pResult;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B4E00 PC1.0 0x004B4F40 XB1.0 ?.
void ExteriorCellLoader::CancelCurrentTask()
{
    kExteriorCellLoaderLock.Lock();
    if (pCurrentCellData)
    {
        while (pTask ? pTask->PollFinished() : false)
            SleepOrAdvanceClock(1, true);
        EXTERIOR_CELL_DATA* pData = pCurrentCellData;
        pCurrentCellData = 0;
        if (pTask)
            pTask->WaitAndComplete();
        QueuedCellMap.RemoveAt(TESWorldSpace::GetKeyForCellCoord(pData->iX, pData->iY));
        if (pData->pCell && pData->bDone)
            AddCellToBuffer(pData->pCell);
        delete pData;
    }
    kExteriorCellLoaderLock.Unlock();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004B4EB0 PC1.0 F0x004B4FF0 XB1.0 ?.
void ExteriorCellLoader::DisplayBackgroundExteriorLoadDebugText(SInt32 aiLineHeight, SInt32* apY, SInt32* apX)
{
    kExteriorCellLoaderLock.Lock();
    SInt32 iY = *apY;
    SInt32 iX = *apX;
    char acBuffer[400];
    sprintf(acBuffer, "Exteriors to load: %d", QueuedCellMap.GetCount());
    Interface::Print(acBuffer, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
    iY += aiLineHeight;
    NiTMapIterator kPos = QueuedCellMap.GetFirstPos();
    while (kPos)
    {
        UInt32 uiKey;
        EXTERIOR_CELL_DATA* pData;
        QueuedCellMap.GetNext(kPos, uiKey, pData);
        if (pData)
        {
            TESWorldSpace* pWorld = pData->pWorld;
            const char* pName = pWorld ? pWorld->GetFormEditorID() : "NONE";
            sprintf(acBuffer, "%s - (%i, %i)", pName, pData->iX, pData->iY);
            Interface::Print(acBuffer, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
            iY += aiLineHeight;
            if (iY > Renderer::GetScreenHeight() - 10)
                break;
        }
    }
    if (pDistantLODLoader)
        pDistantLODLoader->DisplayBackgroundDistantLODLoadDebugText(aiLineHeight, apY, apX);
    *apY = iY;
    *apX = iX;
    kExteriorCellLoaderLock.Unlock();
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B5080 PC1.0 0x004B51C0 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,unsigned int,EXTERIOR_CELL_DATA *>;

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B5110 PC1.0 0x004B5250 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int >, unsigned int, EXTERIOR_CELL_DATA * >;

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B50A0 PC1.0 0x004B51E0 XB1.0 ?.
template class NiTPointerMap<unsigned int,EXTERIOR_CELL_DATA *>;

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004B5150 PC1.0 F0x004B5290 XB1.0 ?.
void ExteriorCellLoader::ClearData()
{
    if (pCurrentCellData)
    {
        CancelCurrentTask();
        pCurrentCellData = 0;
    }
    NiTMapIterator kPos = QueuedCellMap.GetFirstPos();
    while (kPos)
    {
        UInt32 uiKey;
        EXTERIOR_CELL_DATA* pData;
        QueuedCellMap.GetNext(kPos, uiKey, pData);
        delete pData;
    }
    QueuedCellMap.RemoveAll();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B51F0 PC1.0 0x004B5330 XB1.0 ?.
void ExteriorCellLoader::QueueCellLoad(TESWorldSpace* apWorld, SInt32 aiCellX, SInt32 aiCellY)
{
    if (!apWorld)
        return;
    TESObjectCELL* pcell = apWorld->GetCellFromCellCoord(aiCellX, aiCellY);
    if (pcell ? tes->IsBuffered(pcell) : false)
    {
        tes->AddToBuffer(pcell);
        return;
    }
    kExteriorCellLoaderLock.Lock();
    UInt32 uiKey = TESWorldSpace::GetKeyForCellCoord(aiCellX, aiCellY);
    EXTERIOR_CELL_DATA* pcelldata = 0;
    if (!QueuedCellMap.GetAt(uiKey, pcelldata) || !pcelldata)
    {
        pcelldata = (EXTERIOR_CELL_DATA*)FormHeap_Allocate(sizeof(EXTERIOR_CELL_DATA));
        pcelldata->pWorld = apWorld;
        pcelldata->iX = aiCellX;
        pcelldata->iY = aiCellY;
        pcelldata->bDone = false;
        pcelldata->pCell = 0;
        QueuedCellMap.SetAt(uiKey, pcelldata);
        if (!pCurrentCellData)
        {
            pCurrentCellData = pcelldata;
            Task* ptask = pTask;
            if (ptask)
            {
                ptask->pData = pcelldata;
                BackgroundTaskManager::Get()->AddTask(ptask);
            }
        }
    }
    kExteriorCellLoaderLock.Unlock();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B5310 PC1.0 0x004B5450 XB1.0 ?.
void ExteriorCellLoader::StartNextTask()
{
    kExteriorCellLoaderLock.Lock();
    if (!pCurrentCellData)
    {
        NiTMapIterator kPos = QueuedCellMap.GetFirstPos();
        while (kPos && !pCurrentCellData)
        {
            UInt32 uiKey = 0;
            QueuedCellMap.GetNext(kPos, uiKey, pCurrentCellData);
            if (!pCurrentCellData || (pCurrentCellData->bDone && pCurrentCellData->pCell && tes->IsBuffered(pCurrentCellData->pCell)))
            {
                QueuedCellMap.RemoveAt(uiKey);
                kPos = QueuedCellMap.GetFirstPos();
                pCurrentCellData = 0;
            }
        }
        if (pCurrentCellData)
        {
            Task* ptask = pTask;
            if (ptask)
            {
                ptask->pData = pCurrentCellData;
                BackgroundTaskManager::Get()->AddTask(ptask);
            }
        }
    }
    kExteriorCellLoaderLock.Unlock();
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004B5440 PC1.0 F0x004B5580 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B5460 PC1.0 0x004B55A0 XB1.0 ?.
ExteriorCellLoader::ExteriorCellLoader() : pCurrentCellData(0)
{
    pTask = new ExteriorCellLoaderTask(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B5630 PC1.0 0x004B5770 XB1.0 ?.
void ExteriorCellLoader::PostProcessFinishedTasks()
{
    kExteriorCellLoaderLock.Lock();
    if (!pCurrentCellData)
        StartNextTask();
    if (pCurrentCellData)
    {
        SleepOrAdvanceClock(1, false);
        if (!pTask || !pTask->PollFinished())
        {
            EXTERIOR_CELL_DATA* pData = pCurrentCellData;
            pCurrentCellData = 0;
            if (pTask)
                pTask->WaitAndComplete();
            QueuedCellMap.RemoveAt(TESWorldSpace::GetKeyForCellCoord(pData->iX, pData->iY));
            if (pData->pCell && pData->bDone)
                AddCellToBuffer(pData->pCell);
            delete pData;
            StartNextTask();
        }
    }
    kExteriorCellLoaderLock.Unlock();
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004B56E0 PC1.0 F0x004B5820 XB1.0 ?.
#else

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BE420 XB1.2.1 0x821F2010 PC1.2 0x004BE350 PC1.1 0x004B5150 PC1.0 0x004B5290 XB1.0 -.
void ExteriorCellLoader::ClearData()
{
    LockFreeMap<unsigned int, NiPointer<ExteriorCellLoaderTask> >::LockFreeMapIterator iterator;
    do
    {
        NiPointer<ExteriorCellLoaderTask> sptask;
        unsigned int uiKey;
        if (QueuedCellMap.GetNext(iterator, uiKey, sptask, true))
            ((IOManager*)pIOManager)->CancelTask(sptask);
    } while (!(iterator.cFlags & 2));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BE4E0 XB1.2.1 0x821F20E0 PC1.2 0x004BE410 PC1.1 - PC1.0 - XB1.0 -.
void ExteriorCellLoader::PostProcessFinishedTasks()
{
    LockFreeMap<unsigned int, NiPointer<ExteriorCellLoaderTask> >::LockFreeMapIterator iterator;
    do
    {
        NiPointer<ExteriorCellLoaderTask> sptask;
        unsigned int uiKey;
        if (QueuedCellMap.GetNext(iterator, uiKey, sptask, true) && sptask->GetState() >= BS_TASK_STATE_FINISHED)
            sptask->PostProcess();
    } while (!(iterator.cFlags & 2));
}

// FUNCTION PC1.2.1 0x004BE040 XB1.2.1 ? PC1.2 0x004BDDF0 PC1.1 - PC1.0 - XB1.0 -.
ExteriorCellLoaderTask::ExteriorCellLoaderTask(ExteriorCellLoader* apLoader, EXTERIOR_CELL_DATA* apCellData)
    : IOTask(IO_TASK_PRIORITY_CRITICAL)
{
    pLoader = apLoader;
    pCellData = apCellData;
}

typedef LockFreeMap<unsigned int, NiPointer<ExteriorCellLoaderTask > > CellMap;
typedef LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> > RefMap;

// Folded with the reference map's copy.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
bool CellMap::LockFreeMapInterface::Find(UInt32 aiBucket, unsigned int aKey)
{
    return ((RefMap::LockFreeMapInterface*)this)->Find(aiBucket, (TESObjectREFR*)(uintptr_t)aKey);
}

// Loads the first live node of a bucket.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00435D50 XB1.2.1 ? PC1.2 F0x00642A00 PC1.1 - PC1.0 - XB1.0 -.
bool CellMap::LockFreeMapInterface::GetFirst(UInt32 aiBucket, unsigned int& arKey, NiPointer<ExteriorCellLoaderTask>& arData)
{
    bool bResult;
    for (;;)
    {
        pPrev = &pOwner->pBuckets[aiBucket];
        Current = *pPrev;
        *pReferencedNodes[1] = Current.GetPointer();
        MarkedPointer<HashListNode> UnmarkedCurrentTemp;
        UnmarkedCurrentTemp.pPointer = Current.GetPointer();
        UnmarkedCurrentTemp.SetMark(false);
        if (*pPrev != UnmarkedCurrentTemp)
            continue;
        if (!Current.GetPointer())
        {
            bResult = false;
            break;
        }
        pOwner->DeleteKey(arKey);
        arKey = pOwner->CopyKey(Current.GetPointer()->Key);
        arData = Current.GetPointer()->Data;
        bResult = true;
        if (!Current.GetPointer()->GetMark())
            break;
    }
    ClearReferencedNodes();
    return bResult;
}

// Loads the first live node after arKey in the bucket.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00642BF0 XB1.2.1 ? PC1.2 F0x0043C380 PC1.1 - PC1.0 - XB1.0 -.
bool CellMap::LockFreeMapInterface::GetNext(UInt32 aiBucket, unsigned int& arKey, NiPointer<ExteriorCellLoaderTask>& arData)
{
    bool bResult;
    for (;;)
    {
        if (Find(aiBucket, arKey))
        {
            if (!Next.GetPointer())
            {
                bResult = false;
                break;
            }
            if (Next.GetPointer()->pNext.GetMark())
                continue;
            pOwner->DeleteKey(arKey);
            arKey = pOwner->CopyKey(Next.GetPointer()->Key);
            arData = Next.GetPointer()->Data;
            bResult = true;
            if (!Next.GetPointer()->pNext.GetMark())
                break;
            arData = 0;
        }
        else
        {
            if (!Current.GetPointer())
            {
                bResult = false;
                break;
            }
            if (Current.GetPointer()->GetMark())
                continue;
            pOwner->DeleteKey(arKey);
            arKey = pOwner->CopyKey(Current.GetPointer()->Key);
            arData = Current.GetPointer()->Data;
            bResult = true;
            if (!Current.GetPointer()->pNext.GetMark())
                break;
            arData = 0;
        }
    }
    ClearReferencedNodes();
    return bResult;
}

// Steps the iterator to the next node, moving on to later buckets when abFirst is set.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00642D90 XB1.2.1 ? PC1.2 F0x0043D6D0 PC1.1 - PC1.0 - XB1.0 -.
bool CellMap::GetNext(LockFreeMapIterator& arIterator, unsigned int& arKey, NiPointer<ExteriorCellLoaderTask>& arData, bool abFirst)
{
    bool bResult;
    if (arIterator.cFlags & 2)
        return false;
    do
    {
        if (!(arIterator.cFlags & 1))
        {
            bResult = GetInterface()->GetFirst(arIterator.iBucket, arIterator.LastKey, arData);
            arIterator.cFlags |= 1;
        }
        else
        {
            bResult = GetInterface()->GetNext(arIterator.iBucket, arIterator.LastKey, arData);
        }
        if (!bResult)
        {
            if (++arIterator.iBucket >= iNumBuckets)
            {
                arIterator.cFlags |= 2;
                break;
            }
            if (abFirst == bResult)
                break;
            arIterator.cFlags &= ~1;
        }
    } while (!bResult);
    if (bResult)
        arKey = arIterator.LastKey;
    return bResult;
}


// FUNCTION PC1.2.1 0x004BE200 XB1.2.1 ? PC1.2 0x004BDFB0 PC1.1 - PC1.0 - XB1.0 -.
LockFreeMap<unsigned int, NiPointer<ExteriorCellLoaderTask> >::LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets,
    UInt32 auiDeleteBatchSize)
{
    iCount = 0;
    iNumBuckets = auiNumBuckets;
    pBuckets = (MarkedPointer<HashListNode>*)new Bucket[auiNumBuckets];
#ifdef VIBLIVION
    pReferencedNodes = (void**)new void*[auiMaxThreads * 3]();
#else
    pReferencedNodes = (void**)new void*[auiMaxThreads * 3];
#endif
    iDeleteBatchSize = auiDeleteBatchSize;
    pInterfaceManager = new ThreadSpecificInterfaceManager(auiMaxThreads);
}

// GLOBAL PC1.2.1 0x00B35B90 XB1.2.1 0x82AF1400 PC1.2 0x00B35B90 PC1.1 0x00AF3000 PC1.0 0x00ADAF00 XB1.0 ?. Name src: OR PDB
ExteriorCellLoader* pExteriorCellLoader;

// Name src: EXE.
// FUNCTION PC1.2.1 0x004BE070 XB1.2.1 0x821F1E88 PC1.2 0x004BDE20 PC1.1 0x004B4DC0 PC1.0 0x004B4F00 XB1.0 -.
void ExteriorCellLoaderTask::Run()
{
    pLoader->LoadCellData(pCellData);
    pCellData->pCell->QueueReferences();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004BD750 XB1.2.1 0x821F1ED0 PC1.2 0x004BD540 PC1.1 - PC1.0 - XB1.0 -.
void ExteriorCellLoaderTask::Finish()
{
    AddToPostProcessQueue();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BDDF0 XB1.2.1 0x821F1ED8 PC1.2 0x004BDAF0 PC1.1 - PC1.0 - XB1.0 -.
void ExteriorCellLoaderTask::PostProcess()
{
    if (!GetTaskCanceled())
    {
        TESObjectCELL* pCell = pCellData->pCell;
        if (pCell && pCellData->bDone && pCell->Get3D())
            tes->AddToBuffer(pCell);
    }
    pCellData->bDone = false;
    EXTERIOR_CELL_DATA* pData = pCellData;
    SInt32 iY = pData->iY;
    SInt32 iX = pData->iX;
    ExteriorCellLoader* pLoadOwner = pLoader;
    UInt32 uiKey = TESWorldSpace::GetKeyForCellCoord(iX, iY);
    pLoadOwner->QueuedCellMap.RemoveAt(uiKey);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BDE50 XB1.2.1 0x821F1FA0 PC1.2 0x004BDB50 PC1.1 - PC1.0 - XB1.0 -.
void ExteriorCellLoaderTask::Cancel(bool abWait)
{
    EXTERIOR_CELL_DATA* pData = pCellData;
    SInt32 iY = pData->iY;
    SInt32 iX = pData->iX;
    ExteriorCellLoader* pLoadOwner = pLoader;
    UInt32 uiKey = TESWorldSpace::GetKeyForCellCoord(iX, iY);
    pLoadOwner->QueuedCellMap.RemoveAt(uiKey);
}

// FUNCTION PC1.2.1 0x004BE2F0 XB1.2.1 0x821F1DA8 PC1.2 0x004BE100 PC1.1 0x004B4D50 PC1.0 0x004B4E90 XB1.0 -.

// Grid size of the loaded exterior cells.
// GLOBAL PC1.2.1 0x00B06A2C XB1.2.1 0x82A704CC PC1.2 0x00B06A2C PC1.1 0x00AEF1F0 PC1.0 0x00AD84C0 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> uGridsToLoad;

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BE330 XB1.2.1 0x821F21E0 PC1.2 0x004BE140 PC1.1 - PC1.0 - XB1.0 -.
void ExteriorCellLoader::CancelGrid(SInt32 aiCenterX, SInt32 aiCenterY)
{
    for (SInt32 icellX = 0; icellX < uGridsToLoad.UInt(); icellX++)
    {
        for (SInt32 icellY = 0; icellY < uGridsToLoad.UInt(); icellY++)
        {
            SInt32 x = icellX - ((SInt32)uGridsToLoad.uValue.u >> 1) + aiCenterX;
            SInt32 y = icellY - ((SInt32)uGridsToLoad.uValue.u >> 1) + aiCenterY;
            UInt32 ikey = TESWorldSpace::GetKeyForCellCoord(x, y);
            NiPointer<ExteriorCellLoaderTask> sptask;
            if (QueuedCellMap.GetAt(ikey, sptask))
                ((IOManager*)pIOManager)->CancelTask(sptask);
        }
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004BDD70 XB1.2.1 0x821F1FD0 PC1.2 0x004BDA70 PC1.1 - PC1.0 - XB1.0 -.
bool ExteriorCellLoaderTask::GetDescription(char* apDescription)
{
    sprintf(apDescription, "ExteriorCellLoaderTask for cell ( %i, %i )", pCellData->iX, pCellData->iY);
    return true;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BE090 XB1.2.1 0x821F22F0 PC1.2 0x004BDE40 PC1.1 - PC1.0 - XB1.0 -.
void ExteriorCellLoader::QueueCellLoad(TESWorldSpace* apWorld, SInt32 aiCellX, SInt32 aiCellY)
{
    if (!apWorld)
        return;
    TESObjectCELL* pcell = apWorld->GetCellFromCellCoord(aiCellX, aiCellY);
    if (pcell ? tes->IsBuffered(pcell) : false)
    {
        tes->AddToBuffer(pcell);
        return;
    }
    if (CellIsQueued(aiCellX, aiCellY))
        return;
    EXTERIOR_CELL_DATA* pcelldata = (EXTERIOR_CELL_DATA*)FormHeap_Allocate(sizeof(EXTERIOR_CELL_DATA));
    pcelldata->pWorld = apWorld;
    pcelldata->iX = aiCellX;
    pcelldata->iY = aiCellY;
    pcelldata->bDone = false;
    pcelldata->pCell = 0;
    NiPointer<ExteriorCellLoaderTask> sptask = new ExteriorCellLoaderTask(this, pcelldata);
    UInt32 uiKey = TESWorldSpace::GetKeyForCellCoord(aiCellX, aiCellY);
    QueuedCellMap.SetAt(uiKey, sptask, true);
    ((IOManager*)pIOManager)->AddTask((BSTask<__int64 >*)(ExteriorCellLoaderTask*)sptask);
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
bool ExteriorCellLoader::CellIsQueued(SInt32 aiCellX, SInt32 aiCellY)
{
    UInt32 uiKey = TESWorldSpace::GetKeyForCellCoord(aiCellX, aiCellY);
    NiPointer<ExteriorCellLoaderTask> sptask;
    bool bFound = QueuedCellMap.GetAt(uiKey, sptask);
    return bFound;
}

// Left edge of the debug text.
// GLOBAL PC1.2.1 0x00B02E24 XB1.2.1 ? PC1.2 0x00B02E24 PC1.1 0x00AEACF8 PC1.0 0x00AD53E8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;
// Height of the screen.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BE5B0 XB1.2.1 ? PC1.2 0x004BE4E0 PC1.1 0x004B4EB0 PC1.0 0x004B4FF0 XB1.0 -.
void ExteriorCellLoader::DisplayBackgroundExteriorLoadDebugText(SInt32 aiLineHeight, SInt32* apY, SInt32* apX)
{
    SInt32 iY = *apY;
    SInt32 iX = *apX;
    char acBuffer[400];
    sprintf(acBuffer, "Exteriors to load: %d", QueuedCellMap.GetCount());
    Interface::Print(acBuffer, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
    iY += aiLineHeight;
    LockFreeMap<unsigned int, NiPointer<ExteriorCellLoaderTask> >::LockFreeMapIterator kIter;
    while (!(kIter.cFlags & 2))
    {
        NiPointer<ExteriorCellLoaderTask> spTask;
        unsigned int uiKey;
        if (QueuedCellMap.GetNext(kIter, uiKey, spTask, true))
        {
            EXTERIOR_CELL_DATA* pData = spTask->GetCellData();
            TESWorldSpace* pWorld = pData->pWorld;
            const char* pName = pWorld ? pWorld->GetFormEditorID() : "NONE";
            sprintf(acBuffer, "%s - (%i, %i)", pName, pData->iX, pData->iY);
            Interface::Print(acBuffer, (float)iDebugTextLeftRightOffset.uValue.i, (float)iY, 1, -1);
            iY += aiLineHeight;
            if (iY > Renderer::GetScreenHeight() - 10)
                break;
        }
    }
    if (pDistantLODLoader)
        pDistantLODLoader->DisplayBackgroundDistantLODLoadDebugText(aiLineHeight, apY, apX);
    *apY = iY;
    *apX = iX;
}


#endif

// Same in every version.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BE5A0 XB1.2.1 ? PC1.2 0x004BE4D0 PC1.1 0x004B5300 PC1.0 0x004B5440 XB1.0 ?.
void ExteriorCellLoader::CancelAllCellLoads()
{
    ClearData();
}

// FUNCTION PC1.2.1 0x004BE820 XB1.2.1 ? PC1.2 0x004BE790 PC1.1 0x004B5550 PC1.0 0x004B5690 XB1.0 ?.
ExteriorCellLoader::~ExteriorCellLoader()
{
    ClearData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BE8A0 XB1.2.1 ? PC1.2 0x004BE810 PC1.1 0x004B55C0 PC1.0 0x004B5700 XB1.0 ?.
void ExteriorCellLoader::Initialize()
{
    if (!pExteriorCellLoader)
        pExteriorCellLoader = new ExteriorCellLoader();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BE910 XB1.2.1 ? PC1.2 0x004BE880 PC1.1 0x004B4BA0 PC1.0 0x004B4CE0 XB1.0 ?.
void ExteriorCellLoader::Release()
{
    if (pExteriorCellLoader)
    {
        delete pExteriorCellLoader;
        pExteriorCellLoader = 0;
    }
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004BDF20 XB1.2.1 0x821F2528 PC1.2 0x004BDC20 PC1.1 0x004B4BC0 PC1.0 0x004B4D00 XB1.0 ?.
void ExteriorCellLoader::LoadCellData(EXTERIOR_CELL_DATA* apCellData)
{
    if (!apCellData)
        return;
    if (!apCellData->pCell)
    {
        apCellData->pCell = apCellData->pWorld->LoadCell(apCellData->iX, apCellData->iY);
        if (!apCellData->pCell)
        {
            apCellData->pCell = new TESObjectCELL;
            apCellData->pCell->SetHasTempData(true);
            apCellData->pCell->SetInterior(false);
            apCellData->pCell->CreateCellData();
            apCellData->pCell->SetDataCoord(apCellData->iX, apCellData->iY);
            apCellData->pWorld->AddCell(apCellData->pCell);
        }
    }
    apCellData->pCell->Load3D();
    TESObjectLAND* pLand = apCellData->pCell->GetLand();
    if (pLand)
    {
        pLand->LoadVertices(true);
        pLand->DrawLandBorder(tes->bShowLANDborders);
    }
    TESPathGrid* pPathGrid = apCellData->pCell->GetPathGrid();
    if (pPathGrid)
        pPathGrid->LoadGrid();
    apCellData->bDone = true;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004BD140 XB1.2.1 0x8214C200 PC1.2 F0x004BCE60 PC1.1 - PC1.0 - XB1.0 -.
unsigned int LockFreeMap<unsigned int,NiPointer<ExteriorCellLoaderTask> >::CopyKey(unsigned int aKey)
{
    return aKey;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438A20 XB1.2.1 0x822B7F30 PC1.2 F0x00438810 PC1.1 - PC1.0 - XB1.0 -.
void LockFreeMap<unsigned int,NiPointer<ExteriorCellLoaderTask> >::DecrementCount()
{
    InterlockedDecrement((volatile LONG*)&iCount);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E3E0 XB1.2.1 0x821584C0 PC1.2 F0x0043E730 PC1.1 - PC1.0 - XB1.0 -.
bool LockFreeMap<unsigned int,NiPointer<ExteriorCellLoaderTask> >::GetAt(unsigned int aKey, NiPointer<ExteriorCellLoaderTask>& arData)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::GetAt(reinterpret_cast<TESObjectREFR*>(aKey), reinterpret_cast<NiPointer<QueuedReference>&>(arData));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00438C10 XB1.2.1 0x82158A68 PC1.2 F0x00438C60 PC1.1 - PC1.0 - XB1.0 -.
unsigned int LockFreeMap<unsigned int,NiPointer<ExteriorCellLoaderTask> >::GetBucketForKey(unsigned int aKey)
{
    return (UInt32)aKey % iNumBuckets;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004324C0 XB1.2.1 0x82157F08 PC1.2 F0x004BCE70 PC1.1 - PC1.0 - XB1.0 -.
void LockFreeMap<unsigned int,NiPointer<ExteriorCellLoaderTask> >::IncrementCount()
{
    InterlockedIncrement((volatile LONG*)&iCount);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00642FF0 XB1.2.1 0x82158148 PC1.2 F0x00438AA0 PC1.1 - PC1.0 - XB1.0 -.
bool LockFreeMap<unsigned int,NiPointer<ExteriorCellLoaderTask> >::IsKeyGreaterOrEqual(unsigned int aKey1, unsigned int aKey2)
{
    return (UInt32)aKey1 >= (UInt32)aKey2;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0043D630 XB1.2.1 0x82157EA0 PC1.2 F0x0043D790 PC1.1 - PC1.0 - XB1.0 -.
bool LockFreeMap<unsigned int,NiPointer<ExteriorCellLoaderTask> >::Remove(unsigned int aiBucket, NiPointer<ExteriorCellLoaderTask> aValue)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::Remove(aiBucket, reinterpret_cast<NiPointer<QueuedReference>&>(aValue));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438C20 XB1.2.1 0x82158160 PC1.2 F0x00432330 PC1.1 - PC1.0 - XB1.0 -.
bool LockFreeMap<unsigned int,NiPointer<ExteriorCellLoaderTask> >::Remove(NiPointer<ExteriorCellLoaderTask> aValue)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::Remove(reinterpret_cast<NiPointer<QueuedReference>&>(aValue));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004BDBD0 XB1.2.1 ? PC1.2 0x004BE710 PC1.1 - PC1.0 - XB1.0 -.
bool LockFreeMap<unsigned int,NiPointer<ExteriorCellLoaderTask> >::RemoveAt(unsigned int aKey)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::RemoveAt(reinterpret_cast<TESObjectREFR*>(aKey));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00643180 XB1.2.1 0x823E5150 PC1.2 F0x00642D90 PC1.1 - PC1.0 - XB1.0 -.
bool LockFreeMap<unsigned int,NiPointer<ExteriorCellLoaderTask> >::SetAt(unsigned int auiThread, unsigned int aKey, NiPointer<ExteriorCellLoaderTask> aValue, bool abReplace)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::SetAt(auiThread, reinterpret_cast<TESObjectREFR*>(aKey), reinterpret_cast<NiPointer<QueuedReference>&>(aValue), abReplace);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E430 XB1.2.1 0x82158428 PC1.2 F0x0043E680 PC1.1 - PC1.0 - XB1.0 -.
bool LockFreeMap<unsigned int,NiPointer<ExteriorCellLoaderTask> >::SetAt(unsigned int aKey, NiPointer<ExteriorCellLoaderTask> aValue, bool abReplace)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::SetAt(reinterpret_cast<TESObjectREFR*>(aKey), reinterpret_cast<NiPointer<QueuedReference>&>(aValue), abReplace);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x00763E80 XB1.2.1 0x825E2850 PC1.2 F0x008F8640 PC1.1 - PC1.0 - XB1.0 -.
bool LockFreeMap<unsigned int,NiPointer<ExteriorCellLoaderTask> >::IsKeyEqual(unsigned int aKey1, unsigned int aKey2)
{
    return aKey1 == aKey2;
}


// Number of queued loads, through the map's GetCount.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004BDDA0 XB1.2.1 ? PC1.2 F0x00437A00 PC1.1 - PC1.0 - XB1.0 -.
UInt32 ExteriorCellLoader::QueuedCellCount()
{
    return QueuedCellMap.GetCount();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
EXTERIOR_CELL_DATA* ExteriorCellLoaderTask::GetCellData()
{
    return pCellData;
}
#endif

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B56E0 PC1.0 0x004B5820 XB1.0 ?.
