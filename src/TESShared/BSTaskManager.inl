// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSTaskManager.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSTaskThread::Resume()
{
    SignalSemaphore();
    SignalPauseSemaphore();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSTaskThread::SignalPauseSemaphore()
{
    PauseSemaphore.Signal();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSTaskThread::WaitSemaphore()
{
    Semaphore.Wait();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSTaskThread::WaitPauseSemaphore()
{
    PauseSemaphore.Wait();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool BSTaskThread::TestPauseSemaphore()
{
    return PauseSemaphore.Test();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void BSTaskThread::SignalSemaphore()
{
#ifdef VIBLIVION
    // (Original Oblivion Bug) Non-atomic !GetCount() raced with Signal() and skipped future wakeups.
    Semaphore.Signal();
#else
    if (!Semaphore.GetCount())
        Semaphore.Signal();
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline LONG BSTaskManager<T >::GetBucketCount(UInt32 auiBucket) const
{
    return pBucketCounts[auiBucket];
}

// Tasks queued in the buckets up to and including auiLastBucket.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline UInt32 BSTaskManager<T >::GetCumulativeBucketCount(UInt32 auiLastBucket)
{
    UInt32 uiSum = 0;
    for (UInt32 i = 0; i <= auiLastBucket; i++)
        uiSum += pBucketCounts[i];
    return uiSum;
}

// Tasks queued at a priority or above (three buckets per priority).
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline UInt32 BSTaskManager<T >::GetQueuedCount(UInt32 aePriority)
{
    return GetCumulativeBucketCount(aePriority * 3 + 2);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T>
inline BSTaskManagerThread<T >::BSTaskManagerThread(BSTaskManager<T >* apOwner, UInt32 auiStackSize)
    : BSTaskThread(auiStackSize, "BSTaskManagerThread"), pOwner(apOwner)
{
}

