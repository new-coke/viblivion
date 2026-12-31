// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiSystem/Win32/NiSemaphore.inl).
// Inline functions of NiSemaphore.h; included at its end, like Gamebryo's NiSemaphore.inl.

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiSemaphore::NiSemaphore()
    : m_iCount(0), m_iMaxCount(1)
{
    m_hSemaphore = CreateSemaphoreA(0, 0, 1, 0);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiSemaphore::NiSemaphore(LONG aiCount)
    : m_iCount(aiCount), m_iMaxCount(1)
{
    m_hSemaphore = CreateSemaphoreA(0, m_iCount, m_iMaxCount, 0);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiSemaphore::NiSemaphore(LONG aiCount, LONG aiMaxCount)
    : m_iCount(aiCount), m_iMaxCount(aiMaxCount)
{
    m_hSemaphore = CreateSemaphoreA(0, m_iCount, m_iMaxCount, 0);
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiSemaphore::~NiSemaphore()
{
    CloseHandle(m_hSemaphore);
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LONG NiSemaphore::GetCount()
{
    return m_iCount;
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 0x8211B1F0 PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline LONG NiSemaphore::Signal()
{
    // Gamebryo 2.3 NiSemaphore.inl: NiAtomicIncrement((int)m_iCount)
#ifdef VIBLIVION
    // (Original Oblivion Bug) Roll back m_iCount when ReleaseSemaphore fails (ERROR_TOO_MANY_POSTS).
    LONG iCount = NiAtomicIncrement((int&)m_iCount);
    if (!ReleaseSemaphore(m_hSemaphore, 1, 0))
        iCount = NiAtomicDecrement((int&)m_iCount);
    return iCount;
#else
    NiAtomicIncrement((int&)m_iCount);
    ReleaseSemaphore(m_hSemaphore, 1, 0);
    return m_iCount;
#endif
}

// Name src: Gamebryo 2.3.0.1. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiSemaphore::Wait(DWORD aiTime)
{
    DWORD ires = WaitForSingleObject(m_hSemaphore, aiTime);
#ifdef VIBLIVION
    // (Original Oblivion Bug) Only decrement when a token was acquired.
    if (ires == WAIT_OBJECT_0)
#else
    if (ires != WAIT_TIMEOUT)
#endif
        NiAtomicDecrement((int&)m_iCount);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool NiSemaphore::Test()
{
#ifdef VIBLIVION
    // (Original Oblivion Bug) Decrement m_iCount on non-blocking acquisition.
    if (WaitForSingleObject(m_hSemaphore, 0) == WAIT_OBJECT_0)
    {
        NiAtomicDecrement((int&)m_iCount);
        return true;
    }
    return false;
#else
    return WaitForSingleObject(m_hSemaphore, 0) != WAIT_TIMEOUT;
#endif
}
