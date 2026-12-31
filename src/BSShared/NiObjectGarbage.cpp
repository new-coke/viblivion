// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/NiObjectGarbage.cpp).
#include "BSShared/NiObjectGarbage.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTArray.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"

// Guards the parked-object list.
// Objects waiting for deferred deletion.
// FUNCTION PC1.2.1 0x006F9590 XB1.2.1 ? PC1.2 0x007B2220 PC1.1 F0x00701A10 PC1.0 0x0070E1C0 XB1.0 ?.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 || defined(XENON) // 1.2 addition: 1.0/1.1 free released objects right away
// INIT PC1.2.1 0x00A09780 XB1.2.1 ? PC1.2 0x00A04150 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A26900 XB1.2.1 ? PC1.2 0x00A266C0 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B252E8 XB1.2.1 ? PC1.2 0x00B264B4 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
NiTArray<NiPointer<NiRefObject> > NiObjectGarbage::ObjectGarbageA;

// INIT PC1.2.1 0x00A09790 XB1.2.1 ? PC1.2 0x00A04160 PC1.1 - PC1.0 - XB1.0 ?.
// DEST PC1.2.1 0x00A268C0 XB1.2.1 ? PC1.2 0x00A26680 PC1.1 - PC1.0 - XB1.0 ?.
// GLOBAL PC1.2.1 0x00B3F400 XB1.2.1 ? PC1.2 0x00B9E680 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
NiCriticalSection NiObjectGarbage::CritSec;

// GLOBAL PC1.2.1 0x00B3F388 XB1.2.1 ? PC1.2 0x00B9E678 PC1.1 - PC1.0 - XB1.0 ? `NiTArray<NiPointer<NiRefObject> >::SetAt'::`2'::$S1. Name src: inferred
// GLOBAL PC1.2.1 0x00B3F384 XB1.2.1 ? PC1.2 0x00B9E674 PC1.1 - PC1.0 - XB1.0 ? `NiTArray<NiPointer<NiRefObject> >::SetAt'::`2'::null. Name src: inferred

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006F95E0 XB1.2.1 ? PC1.2 0x007B2270 PC1.1 - PC1.0 - XB1.0 ?.
template <>
void NiTArray<NiPointer<NiRefObject> >::SetAt(
    unsigned int index, const NiPointer<NiRefObject>& element)
{
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A268D0 XB1.2.1 ? PC1.2 0x00A26690 PC1.1 - PC1.0 - XB1.0 ?.
    static NiPointer<NiRefObject> null;
    if (index >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(index + 1);
        if (element != null)
            ++m_usESize;
    }
    else if (element != null)
    {
        if (m_pBase[index] == null)
            ++m_usESize;
    }
    else
    {
        if (m_pBase[index] != null)
            --m_usESize;
    }
    m_pBase[index] = element;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x006F9710 XB1.2.1 0x825A3FB8 PC1.2 0x007B23A0 PC1.1 - PC1.0 - XB1.0 ?.
void NiObjectGarbage::Add(NiRefObject* apObject)
{
#ifdef VIBLIVION
    static const unsigned int kGarbageCap = 512;
    static const unsigned int kGarbageBatch = 256;
    NiPointer<NiRefObject> akRetired[kGarbageBatch];
#endif
    NiObjectGarbage::CritSec.Lock();
    {
#ifdef VIBLIVION
        if (ObjectGarbageA.GetAllocatedSize() < kGarbageCap)
        {
            ObjectGarbageA.SetGrowBy(kGarbageBatch);
            ObjectGarbageA.SetSize(kGarbageCap);
        }
        unsigned int uiSize = ObjectGarbageA.GetSize();
        if (uiSize >= kGarbageCap)
        {
            NiPointer<NiRefObject> kNull;
            for (unsigned int i = 0; i < kGarbageBatch; ++i)
                akRetired[i] = ObjectGarbageA.GetAt(i);
            for (unsigned int i = kGarbageBatch; i < uiSize; ++i)
                ObjectGarbageA.SetAt(i - kGarbageBatch, ObjectGarbageA.GetAt(i));
            for (unsigned int i = uiSize - kGarbageBatch; i < uiSize; ++i)
                ObjectGarbageA.SetAt(i, kNull);
            ObjectGarbageA.UpdateSize();
        }
#endif
        NiPointer<NiRefObject> tcmp = apObject;
        ObjectGarbageA.Add(tcmp);
    }
    NiObjectGarbage::CritSec.Unlock();
}

#ifdef XENON
int NiObjectGarbage::iMaxTime = 4;

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 0x825A3DF8 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
void NiObjectGarbage::Update()
{
    NiObjectGarbage::CritSec.Lock();
    unsigned int uiEndTime = GetTickCount() + iMaxTime;
    unsigned int uiTime = 0;
    unsigned int i = ObjectGarbageA.GetEffectiveSize();
    if (i > 200)
        uiEndTime += 1000;
    while (i-- && uiTime < uiEndTime)
    {
        ObjectGarbageA.RemoveAt(i);
        uiTime = GetTickCount();
    }
    if (i == 0)
        NiObjectGarbage::ResetSize();
    NiObjectGarbage::CritSec.Unlock();
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x006F96B0 XB1.2.1 0x825A3F20 PC1.2 0x007B2340 PC1.1 - PC1.0 - XB1.0 ?.
void NiObjectGarbage::ClearAll()
{
    NiObjectGarbage::CritSec.Lock();
    ObjectGarbageA.RemoveAll();
    NiObjectGarbage::ResetSize();
    NiObjectGarbage::CritSec.Unlock();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 ?.
inline void NiObjectGarbage::ResetSize()
{
    if (ObjectGarbageA.GetSize() > 100)
        ObjectGarbageA.SetSize(100);
}
#endif
