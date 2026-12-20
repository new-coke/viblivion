// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/BSTimer.cpp).
#include "TESShared/BSTimer.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include <windows.h>
#include "TESShared/FaceGen/BSFaceGenNiNode.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009DC2D0 XB1.2.1 ? PC1.2 0x009DBFF0 PC1.1 0x009A2450 PC1.0 0x0099C6B0 XB1.0 ?.
// DEST PC1.2.1 0x00A18690 XB1.2.1 ? PC1.2 0x00A183B0 PC1.1 0x009F01A0 PC1.0 0x009DEB50 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B06704 XB1.2.1 ? PC1.2 0x00B06704 PC1.1 0x00AEEAB0 PC1.0 0x00AD7ED0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fGlobalTimeMultiplier("fGlobalTimeMultiplier:General", 1.0f);

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047D0F0 XB1.2.1 0x821A8DF0 PC1.2 0x0047CF20 PC1.1 0x00475EF0 PC1.0 0x00475F80 XB1.0 ?.
void BSTimer::Enable()
{
    if (cDisableCounter && --cDisableCounter == 0)
    {
        UInt32 itickCount = GetTickCount();
#ifdef VIBLIVION
        // Advance only iFirstTime and the QPC baseline by the paused span so GetTime() stays strictly monotonic during
        // ReplaceModel() and resuming after Alt-Tab neither adds paused time nor drops active intra-frame time.
        iFirstTime += itickCount - iDisableTickStart;
        if (bHiResLastValid)
        {
            LARGE_INTEGER know;
            QueryPerformanceCounter(&know);
            if (know.QuadPart > iHiResDisableStart)
                iHiResLast += know.QuadPart - iHiResDisableStart;
            if (iHiResLast > know.QuadPart)
                iHiResLast = know.QuadPart;
        }
#else
        iLastTime = itickCount - iLastTime;
        iFirstTime = itickCount - iFirstTime;
#endif
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x0047D120 XB1.2.1 0x821A8E58 PC1.2 0x0047CF50 PC1.1 0x00475F20 PC1.0 0x00475FB0 XB1.0 ?.
void BSTimer::Disable()
{
    if (cDisableCounter++ == 0)
    {
        UInt32 itickCount = GetTickCount();
#ifdef VIBLIVION
        iDisableTickStart = itickCount;
        LARGE_INTEGER know;
        QueryPerformanceCounter(&know);
        iHiResDisableStart = know.QuadPart;
#else
        iLastTime = itickCount - iLastTime;
        iFirstTime = itickCount - iFirstTime;
#endif
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047D150 XB1.2.1 ? PC1.2 0x0047CF80 PC1.1 0x00475F50 PC1.0 0x00475FE0 XB1.0 ?.
void BSTimer::Init(UInt32 aiTime)
{
    cDisableCounter = 0;
    fClamp = 0.0f;
    fClampRemainder = 0.0f;
    fDelta = 0.0f;
    iLastTime = 0;
    iFirstTime = aiTime;
#ifdef VIBLIVION
    fDisplayDelta = 0.0f;
    iDisplayLastTime = 0;
    uiSimTickCount = 0;
    fSimTickStepMs = 1000.0f / 60.0f;
    bInSimTicks = false;
    iDisableTickStart = aiTime;
    iHiResLast = 0;
    iHiResDisableStart = 0;
    bHiResLastValid = false;
#endif
}

#ifdef VIBLIVION
static UInt32 s_uiMonotonicSimTimeMs = 0;

// Update() with frame delta and monotonic millisecond clock driven by QueryPerformanceCounter. GetTickCount() steps
// every ~15.6 ms, causing stair-stepped timestamps above 64 FPS; accumulating QPC milliseconds keeps GetTime() smooth
// at any refresh rate and lets BeginSimTicks/SetSimTickIndex distribute multi-tick catch-up steps evenly in time.
void BSTimer::UpdateHiRes()
{
    static LARGE_INTEGER s_kFreq;
    static UInt32 s_uiHiResClockMs;
    static double s_dHiResClockRemMs;
    static bool s_bHiResClockInit;
    static UInt32 s_uiHiResFaceGenMs;
    static float s_fHiResFaceGenRem;
    static bool s_bHiResFaceGenInit;

    LARGE_INTEGER know;
    QueryPerformanceCounter(&know);
    if (!s_kFreq.QuadPart)
        QueryPerformanceFrequency(&s_kFreq);
    if (!bHiResLastValid)
    {
        if (!QEnabled())
        {
            if (!iHiResDisableStart)
                iHiResDisableStart = know.QuadPart;
            iHiResLast = iHiResDisableStart;
        }
        else
            iHiResLast = know.QuadPart;
        bHiResLastValid = true;
    }
    double dseconds = 0.0;
    if (QEnabled())
    {
        dseconds = (double)(know.QuadPart - iHiResLast) / (double)s_kFreq.QuadPart;
        iHiResLast = know.QuadPart;
    }

    UInt32 iscaleTime = GetTickCount() - iFirstTime;
    if (!s_bHiResClockInit)
    {
        s_uiHiResClockMs = iscaleTime;
        s_dHiResClockRemMs = 0.0;
        s_uiMonotonicSimTimeMs = iscaleTime;
        s_bHiResClockInit = true;
    }
    if (!s_bHiResFaceGenInit)
    {
        s_uiHiResFaceGenMs = iscaleTime;
        iLastFaceGenTime = iscaleTime;
        iCurrentFaceGenTime = iscaleTime;
        s_bHiResFaceGenInit = true;
    }
    if (QEnabled())
    {
        if (fClamp != 0.0f)
        {
            float fTotal = fClampRemainder + fClamp;
            UInt32 iclampTicks = (UInt32)fTotal;
            fClampRemainder = fTotal - (float)iclampTicks;
            s_uiHiResClockMs = iLastTime + iclampTicks;
            iscaleTime = s_uiHiResClockMs;
            fDelta = fClamp * 0.001f;
        }
        else
        {
            if (dseconds < 0.0)
                dseconds = 0.0;
            else if (dseconds > 0.166)
                dseconds = 0.166;
            fDelta = (float)dseconds;
            s_dHiResClockRemMs += dseconds * 1000.0;
            const UInt32 uiElapsedMs = (UInt32)s_dHiResClockRemMs;
            s_dHiResClockRemMs -= (double)uiElapsedMs;
            s_uiHiResClockMs += uiElapsedMs;
            iscaleTime = s_uiHiResClockMs;
        }
        if (iscaleTime < s_uiMonotonicSimTimeMs)
            iscaleTime = s_uiMonotonicSimTimeMs;
        iLastTime = iscaleTime;
        fDelta = fDelta * fGlobalTimeMultiplier.uValue.f;
    }
    else
        fDelta = 0.0f;
    fDisplayDelta = fDelta;
    iDisplayLastTime = iLastTime;
    s_fHiResFaceGenRem += fDelta * 1000.0f;
    UInt32 uiFaceStep = (UInt32)s_fHiResFaceGenRem;
    s_fHiResFaceGenRem -= (float)uiFaceStep;
    iLastFaceGenTime = s_uiHiResFaceGenMs;
    s_uiHiResFaceGenMs += uiFaceStep;
    iCurrentFaceGenTime = s_uiHiResFaceGenMs;
}

void BSTimer::BeginSimTicks(UInt32 auiTickCount, float afFixedStep)
{
    iDisplayLastTime = iLastTime;
    uiSimTickCount = auiTickCount;
    fSimTickStepMs = (afFixedStep > 0.0f ? afFixedStep : (1.0f / 60.0f)) * 1000.0f;
    bInSimTicks = auiTickCount > 0;
}

void BSTimer::SetSimTickIndex(UInt32 auiTickIndex)
{
    if (!bInSimTicks || uiSimTickCount == 0)
        return;
    const UInt32 uiRemainingAfter = (auiTickIndex + 1u < uiSimTickCount) ? (uiSimTickCount - 1u - auiTickIndex) : 0u;
    const UInt32 uiBackMs = (UInt32)((double)uiRemainingAfter * (double)fSimTickStepMs + 0.5);
    UInt32 uiTickMs = (iDisplayLastTime > uiBackMs) ? (iDisplayLastTime - uiBackMs) : 0u;
    if (uiTickMs < s_uiMonotonicSimTimeMs)
        uiTickMs = s_uiMonotonicSimTimeMs;
    s_uiMonotonicSimTimeMs = uiTickMs;
    iLastTime = uiTickMs;
}

void BSTimer::EndSimTicks()
{
    if (!bInSimTicks)
        return;
    bInSimTicks = false;
    uiSimTickCount = 0;
    if (iDisplayLastTime < s_uiMonotonicSimTimeMs)
        iDisplayLastTime = s_uiMonotonicSimTimeMs;
    else
        s_uiMonotonicSimTimeMs = iDisplayLastTime;
    iLastTime = iDisplayLastTime;
}
#endif

class INISettingCollection;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x0047D170 XB1.2.1 ? PC1.2 0x0047CFA0 PC1.1 0x00475E10 PC1.0 0x00475EA0 XB1.0 ?.
void BSTimer::Update(UInt32 aiTime)
{
    UInt32 iscaleTime = aiTime - iFirstTime;
    iLastFaceGenTime = iCurrentFaceGenTime;
    iCurrentFaceGenTime = iscaleTime;
    if (QEnabled())
    {
        if (fClamp != 0.0f)
        {
            float fTotal = fClampRemainder + fClamp;
            UInt32 iclampTicks = (UInt32)fTotal;
            fClampRemainder = fTotal - (float)iclampTicks;
            iscaleTime = iLastTime + iclampTicks;
            fDelta = fClamp * 0.001f;
        }
        else
        {
            UInt32 idelta = iscaleTime - iLastTime;
            if (!idelta)
                idelta = 1;
            else if ((float)idelta > 166.66667f)
                idelta = 166;
            fDelta = (float)idelta * 0.001f;
        }
        iLastTime = iscaleTime;
        fDelta = fDelta * fGlobalTimeMultiplier.uValue.f;
    }
    else
        fDelta = 0.0f;
#ifdef VIBLIVION
    fDisplayDelta = fDelta;
    iDisplayLastTime = iLastTime;
#endif
}

// Main game timer.
// INIT PC1.2.1 0x009DC2A0 XB1.2.1 ? PC1.2 0x009DBFC0 PC1.1 0x009A2420 PC1.0 0x0099C680 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B33E90 XB1.2.1 ? PC1.2 0x00B33E90 PC1.1 0x00AEEAB8 PC1.0 0x00AD7ED8 XB1.0 ?. Name src: OR PDB
BSTimer appTimer(GetTickCount());

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool BSTimer::QEnabled()
{
    return cDisableCounter == 0;
}
