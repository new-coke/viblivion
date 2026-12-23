// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/ThreadSafeStructures.inl).

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 LockFreeMap<__int64, NiPointer<BSTask<__int64 > > >::GetMaxThreads()
{
    return ((const ThreadSpecificInterfaceManager*)pInterfaceManager)->uiMaxThreads;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<__int64, NiPointer<BSTask<__int64 > > >::Bucket* LockFreeMap<__int64, NiPointer<BSTask<__int64 > > >::GetBucket(UInt32 auiBucket) const
{
    return (Bucket*)pBuckets + auiBucket;
}

// Not virtual in the x86 build (no destructor slot).
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<__int64, NiPointer<BSTask<__int64 > > >::~LockFreeMap()
{
    RemoveAll(true);
    operator delete((void*)pBuckets);
    delete pReferencedNodes;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 LockFreeMap<char const *, KFModel * >::GetMaxThreads()
{
    return ((const ThreadSpecificInterfaceManager*)pInterfaceManager)->uiMaxThreads;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<char const *, KFModel * >::Bucket* LockFreeMap<char const *, KFModel * >::GetBucket(UInt32 auiBucket) const
{
    return (Bucket*)pBuckets + auiBucket;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<char const *, KFModel * >::~LockFreeMap()
{
    RemoveAll(true);
    operator delete(pBuckets);
    delete pReferencedNodes;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 LockFreeMap<unsigned int, NiPointer<ExteriorCellLoaderTask > >::GetMaxThreads()
{
    return ((const ThreadSpecificInterfaceManager*)pInterfaceManager)->uiMaxThreads;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<unsigned int, NiPointer<ExteriorCellLoaderTask > >::Bucket* LockFreeMap<unsigned int, NiPointer<ExteriorCellLoaderTask > >::GetBucket(UInt32 auiBucket) const
{
    return (Bucket*)pBuckets + auiBucket;
}

// Not virtual in the x86 build (no destructor slot).
// FUNCTION PC1.2.1 0x004BE7E0 XB1.2.1 0x821F2748 PC1.2 0x004BE750 PC1.1 - PC1.0 - XB1.0 ?.
inline LockFreeMap<unsigned int, NiPointer<ExteriorCellLoaderTask > >::~LockFreeMap()
{
    RemoveAll(true);
    operator delete(pBuckets);
    delete pReferencedNodes;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 LockFreeMap<unsigned int, NiPointer<DistantLODLoaderTask > >::GetMaxThreads()
{
    return ((const ThreadSpecificInterfaceManager*)pInterfaceManager)->uiMaxThreads;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<unsigned int, NiPointer<DistantLODLoaderTask > >::Bucket* LockFreeMap<unsigned int, NiPointer<DistantLODLoaderTask > >::GetBucket(UInt32 auiBucket) const
{
    return (Bucket*)pBuckets + auiBucket;
}

// Not virtual in the x86 build (no destructor slot).
// FUNCTION PC1.2.1 0x004BDC10 XB1.2.1 ? PC1.2 0x004BD910 PC1.1 - PC1.0 - XB1.0 ?.
inline LockFreeMap<unsigned int, NiPointer<DistantLODLoaderTask > >::~LockFreeMap()
{
    RemoveAll(true);
    operator delete(pBuckets);
    delete pReferencedNodes;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 LockFreeMap<TESObjectREFR *, NiPointer<QueuedReference > >::GetMaxThreads()
{
    return ((const ThreadSpecificInterfaceManager*)pInterfaceManager)->uiMaxThreads;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<TESObjectREFR *, NiPointer<QueuedReference > >::Bucket* LockFreeMap<TESObjectREFR *, NiPointer<QueuedReference > >::GetBucket(UInt32 auiBucket) const
{
    return (Bucket*)pBuckets + auiBucket;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 LockFreeMap<TESObjectREFR *, NiPointer<QueuedHelmet > >::GetMaxThreads()
{
    return ((const ThreadSpecificInterfaceManager*)pInterfaceManager)->uiMaxThreads;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<TESObjectREFR *, NiPointer<QueuedHelmet > >::Bucket* LockFreeMap<TESObjectREFR *, NiPointer<QueuedHelmet > >::GetBucket(UInt32 auiBucket) const
{
    return (Bucket*)pBuckets + auiBucket;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 LockFreeMap<TESObjectREFR *, BSTreeNode * >::GetMaxThreads()
{
    return ((const ThreadSpecificInterfaceManager*)pInterfaceManager)->uiMaxThreads;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<TESObjectREFR *, BSTreeNode * >::Bucket* LockFreeMap<TESObjectREFR *, BSTreeNode * >::GetBucket(UInt32 auiBucket) const
{
    return (Bucket*)pBuckets + auiBucket;
}

// Not virtual in the x86 build (no destructor slot).
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<TESObjectREFR *, BSTreeNode * >::~LockFreeMap()
{
    RemoveAll(true);
    delete[] pBuckets;
    delete pReferencedNodes;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 LockFreeMap<AnimIdle *, NiPointer<QueuedAnimIdle > >::GetMaxThreads()
{
    return ((const ThreadSpecificInterfaceManager*)pInterfaceManager)->uiMaxThreads;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<AnimIdle *, NiPointer<QueuedAnimIdle > >::Bucket* LockFreeMap<AnimIdle *, NiPointer<QueuedAnimIdle > >::GetBucket(UInt32 auiBucket) const
{
    return (Bucket*)pBuckets + auiBucket;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 LockFreeMap<Actor *, NiPointer<LipTask > >::GetMaxThreads()
{
    return ((const ThreadSpecificInterfaceManager*)pInterfaceManager)->uiMaxThreads;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<Actor *, NiPointer<LipTask > >::Bucket* LockFreeMap<Actor *, NiPointer<LipTask > >::GetBucket(UInt32 auiBucket) const
{
    return (Bucket*)pBuckets + auiBucket;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline UInt32 LockFreeMap<char const *, Model * >::GetMaxThreads()
{
    return ((const ThreadSpecificInterfaceManager*)pInterfaceManager)->uiMaxThreads;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<char const *, Model * >::Bucket* LockFreeMap<char const *, Model * >::GetBucket(UInt32 auiBucket) const
{
    return (Bucket*)pBuckets + auiBucket;
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x0043D6F0 XB1.2.1 ? PC1.2 0x0043D850 PC1.1 - PC1.0 - XB1.0 ?.
inline LockFreeMap<char const *, Model * >::~LockFreeMap()
{
    RemoveAll(true);
    operator delete((void*)pBuckets);
    delete pReferencedNodes;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeStringMap<KFModel * >::LockFreeStringMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize)
    : LockFreeMap<char const *, KFModel * >(auiMaxThreads, auiNumBuckets, auiDeleteBatchSize)
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeStringMap<Model * >::LockFreeStringMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize)
    : LockFreeMap<char const *, Model * >(auiMaxThreads, auiNumBuckets, auiDeleteBatchSize)
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeCaseInsensitiveStringMap<KFModel * >::LockFreeCaseInsensitiveStringMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize)
    : LockFreeStringMap<KFModel * >(auiMaxThreads, auiNumBuckets, auiDeleteBatchSize)
{
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeCaseInsensitiveStringMap<Model * >::LockFreeCaseInsensitiveStringMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets, UInt32 auiDeleteBatchSize)
    : LockFreeStringMap<Model * >(auiMaxThreads, auiNumBuckets, auiDeleteBatchSize)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
LockFreeQueue<T>::LockFreeQueueNode::LockFreeQueueNode() : pNext(0)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
LockFreeQueue<T>::LockFreeQueueInterface::~LockFreeQueueInterface()
{
    while (uiDeletedCount)
        ScanForDeletedNodes();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
UInt32 LockFreeQueue<T>::GetMaxThreads()
{
    return ((const ThreadSpecificInterfaceManager*)pInterfaceManager)->uiMaxThreads;
}

// FUNCTION PC1.2.1 0x00432400 XB1.2.1 ? PC1.2 0x00432100 PC1.1 - PC1.0 - XB1.0 ?.
// FUNCTION PC1.2.1 0x00438870 XB1.2.1 0x821576A0 PC1.2 0x00438610 PC1.1 - PC1.0 - XB1.0 ?.
// Name src: EXE.
// FUNCTION PC1.2.1 0x00438CF0 XB1.2.1 ? PC1.2 0x00438AB0 PC1.1 - PC1.0 - XB1.0 ?.
template <class T>
LockFreeQueue<T>::LockFreeQueue(UInt32 auiMaxThreads, UInt32 auiDeleteBatchSize)
{
    iCount = 0;
    LockFreeQueueNode* pNode = new LockFreeQueueNode;
    pHead = pNode;
    pTail = pNode;
    iDeleteBatchSize = auiDeleteBatchSize;
#ifdef VIBLIVION
    pReferencedNodes = new LockFreeQueueNode*[auiMaxThreads * 2]();
#else
    pReferencedNodes = new LockFreeQueueNode*[auiMaxThreads * 2];
#endif
    pInterfaceManager = new ThreadSpecificInterfaceManager(auiMaxThreads);
}

// Not virtual in the x86 build (no destructor slot).
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
LockFreeQueue<T>::~LockFreeQueue()
{
    RemoveAll(true);
    delete[] pReferencedNodes;
}

// This thread's interface, created on first use.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
template <class T> inline
typename LockFreeQueue<T>::LockFreeQueueInterface* LockFreeQueue<T>::GetInterface()
{
    ThreadSpecificInterfaceManager* pManager = (ThreadSpecificInterfaceManager*)pInterfaceManager;
    LockFreeQueueInterface* pInterface = (LockFreeQueueInterface*)TlsGetValue(pManager->dwTlsIndex);
    if (!pInterface)
        pInterface = (LockFreeQueueInterface*)pManager->AddInterface(this);
    return pInterface;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<char const *, Model * >::LockFreeMapInterface* LockFreeMap<char const *, Model * >::GetInterface()
{
    ThreadSpecificInterfaceManager* pManager = (ThreadSpecificInterfaceManager*)pInterfaceManager;
    LockFreeMapInterface* pInterface = (LockFreeMapInterface*)TlsGetValue(pManager->dwTlsIndex);
    if (pInterface)
        return pInterface;
    return (LockFreeMapInterface*)pManager->AddInterface(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<TESObjectREFR *, NiPointer<QueuedReference > >::LockFreeMapInterface* LockFreeMap<TESObjectREFR *, NiPointer<QueuedReference > >::GetInterface()
{
    ThreadSpecificInterfaceManager* pManager = (ThreadSpecificInterfaceManager*)pInterfaceManager;
    LockFreeMapInterface* pInterface = (LockFreeMapInterface*)TlsGetValue(pManager->dwTlsIndex);
    if (pInterface)
        return pInterface;
    return (LockFreeMapInterface*)pManager->AddInterface(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<unsigned int, NiPointer<ExteriorCellLoaderTask > >::LockFreeMapInterface* LockFreeMap<unsigned int, NiPointer<ExteriorCellLoaderTask > >::GetInterface()
{
    ThreadSpecificInterfaceManager* pManager = (ThreadSpecificInterfaceManager*)pInterfaceManager;
    LockFreeMapInterface* pInterface = (LockFreeMapInterface*)TlsGetValue(pManager->dwTlsIndex);
    if (pInterface)
        return pInterface;
    return (LockFreeMapInterface*)pManager->AddInterface(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<unsigned int, NiPointer<DistantLODLoaderTask > >::LockFreeMapInterface* LockFreeMap<unsigned int, NiPointer<DistantLODLoaderTask > >::GetInterface()
{
    ThreadSpecificInterfaceManager* pManager = (ThreadSpecificInterfaceManager*)pInterfaceManager;
    LockFreeMapInterface* pInterface = (LockFreeMapInterface*)TlsGetValue(pManager->dwTlsIndex);
    if (pInterface)
        return pInterface;
    return (LockFreeMapInterface*)pManager->AddInterface(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<__int64, NiPointer<BSTask<__int64 > > >::LockFreeMapInterface* LockFreeMap<__int64, NiPointer<BSTask<__int64 > > >::GetInterface()
{
    ThreadSpecificInterfaceManager* pManager = (ThreadSpecificInterfaceManager*)pInterfaceManager;
    LockFreeMapInterface* pInterface = (LockFreeMapInterface*)TlsGetValue(pManager->dwTlsIndex);
    if (pInterface)
        return pInterface;
    return (LockFreeMapInterface*)pManager->AddInterface(this);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LockFreeMap<TESObjectREFR *, NiPointer<QueuedReference > >::~LockFreeMap()
{
    RemoveAll(true);
    operator delete((void*)pBuckets);
    delete pReferencedNodes;
}
