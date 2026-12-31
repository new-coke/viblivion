// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSTPersistentList.h).
#ifndef BSSHADER_BSTPERSISTENTLIST_H
#define BSSHADER_BSTPERSISTENTLIST_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"

// Pointer list used by the shader accumulator queues that keeps released
// nodes in a per-list cache before returning them to the shared pool.
// Type location src: inferred.
// CLASS BSTPersistentList. Name src: EXE
template <class TAllocator, class T>
class BSTPersistentList
{
public:
    // Name src: FNV PDB
    // Type location src: inferred.
    struct ListItem
    {
        ListItem* pNext;                    // 00. Name src: FNV PDB
        ListItem* pPrev;                    // 04. Name src: FNV PDB
        T tElement;                         // 08. Name src: FNV PDB
    };

    // NiTPointerAllocator<unsigned int>::m_uiCount). Name src: FNV PDB
    // Type location src: inferred.
    struct AntiBloatAllocator : public TAllocator
    {
    };

#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSTPersistentList()
    {
        Allocator.m_uiCount = 0;  // 1.0/1.1 zero the item count first
        pHead = 0;
        pTail = 0;
    }
#else
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
    BSTPersistentList()
        : pHead(0), pTail(0), pNextFreeItem(0)
    {
    }
#endif
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: the Gamebryo pointer-list destructor returns every item to the pool.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~BSTPersistentList() { RemoveAll(); }
#elif defined(VIBLIVION)
    virtual ~BSTPersistentList()
    {
        if (NiTPointerAllocator<unsigned int>::ms_pkBlockHeader)
        {
            RemoveAll();
            CleanUnusedNodes();
        }
        else
        {
            pHead = 0;
            pTail = 0;
            pNextFreeItem = 0;
            Allocator.m_uiCount = 0;
        }
    }
#else
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 ?.
    virtual ~BSTPersistentList() {}
#endif

    // Returns the free items to the shared pointer pool. Name src: FNV PDB
    void CleanUnusedNodes();
    // Moves every item onto the free list and empties the list. Name src: FNV PDB
    void RemoveAll();
    // Appends an item, reusing a free item when one exists. Name src: FNV PDB
    void AddTail(T const& tElement);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Name src: Gamebryo 1.2.2.6.
    ListItem* InsertBefore(ListItem* pkPos, T const& tElement);
#endif
    // Returns the item at a position and advances it.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T const& GetNext(ListItem*& pPos)
    {
        T* pElement = &pPos->tElement;
        pPos = pPos->pNext;
        return *pElement;
    }
    // Sorts the items with a qsort-style comparator. Name src: FNV PDB
    void Sort(int (*pfnCompare)(const void*, const void*));
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 (Gamebryo pointer-list layout): unlinks the head item and returns it to the pool.
    // Name src: Gamebryo 1.2.2.6 (NiTPointerListBase::RemoveHead).
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T RemoveHead()
    {
        ListItem* pkNode = pHead;
        pHead = pHead->pNext;
        if (pHead)
            pHead->pPrev = 0;
        else
            pTail = 0;
        T element = pkNode->tElement;
        DeleteItem(pkNode);
        Allocator.m_uiCount--;
        return element;
    }

protected:
    // 1.0/1.1 (Gamebryo pointer-list vtable): items come from and go back to the pool.
    // Name src: Gamebryo 1.2.2.6 (NiTPointerListBase::NewItem).
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ListItem* NewItem() { return (ListItem*)Allocator.Allocate(); }
    // Name src: Gamebryo 1.2.2.6 (NiTPointerListBase::DeleteItem).
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual void DeleteItem(ListItem* pkItem)
    {
        pkItem->tElement = 0;
        Allocator.Deallocate(pkItem);
    }

public:
#endif

    ListItem* pHead;                        // 04. Name src: inferred
    ListItem* pTail;                        // 08. Name src: inferred
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.0/1.1: no free-item cache (0x10-byte list, Gamebryo pointer-list layout)
    ListItem* pNextFreeItem;                // 0C. Name src: inferred
#endif
    AntiBloatAllocator Allocator;           // 10 (0C in 1.0/1.1). Name src: inferred
};

// Name src: FNV PDB.
// FUNCTION PC1.2.1 0x007AA6C0 XB1.2.1 ? PC1.2 0x007B9110 PC1.1 - PC1.0 - XB1.0 ?.
template <class TAllocator, class T>
void BSTPersistentList<TAllocator, T>::RemoveAll()
{
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1: no cache, the items go straight back to the pool.
    while (pHead)
    {
        ListItem* pkCur = pHead;
        pHead = pHead->pNext;
        NiTPointerAllocator<unsigned int>::ms_kCriticalSection.Lock();
        pkCur->pPrev = 0;
        pkCur->pNext = (ListItem*)NiTPointerAllocator<unsigned int>::ms_pkFreeMem;
        NiTPointerAllocator<unsigned int>::ms_pkFreeMem = (NiTAbstractPoolAllocator<unsigned int>::AllocNode*)pkCur;
        NiTPointerAllocator<unsigned int>::ms_kCriticalSection.Unlock();
    }
#else
    CleanUnusedNodes();
    pNextFreeItem = pHead;
#endif
    pHead = 0;
    pTail = 0;
    Allocator.m_uiCount = 0;
}

#endif
