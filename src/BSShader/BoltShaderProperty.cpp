// File src: FNV PDB (d:/_fallout3/platforms/common/code/bsshader/boltshaderproperty.cpp).
#include "BSShader/BoltShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "BSShader/BoltShader.h"
#ifdef VIBLIVION
#include "BSHavok/bhkWorld.h"
#endif

// FUNCTION PC1.2.1 0x007F3090 XB1.2.1 ? PC1.2 0x00802320 PC1.1 0x00898AA0 PC1.0 0x00898840 XB1.0 ?.

// INIT PC1.2.1 0x00A11B60 XB1.2.1 ? PC1.2 0x00A05130 PC1.1 0x009EE790 PC1.0 0x009DD140 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B468EC XB1.2.1 0x82A8B07C PC1.2 0x00BA246C PC1.1 0x00B6C8BC PC1.0 0x00B52C34 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(BoltShaderProperty, BSShaderProperty);

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F3530 XB1.2.1 0x8270E8B8 PC1.2 0x008027C0 PC1.1 0x00898EF0 PC1.0 0x00898C90 XB1.0 ?.
void BoltShaderProperty::UpdateBolt(float afTimeDelta, float afDesiredBoltDistance, float afSpeed, bool abCleanup)
{
#ifdef VIBLIVION
    const UInt32 uiTickSeq = bhkWorld::QWorldSimTickSeq();
    if (afTimeDelta > 0.0f && uiTickSeq != 0 && uiLastUpdateTickSeq != uiTickSeq)
    {
        fPrevTimer = fTimer;
        fPrevDistanceShort = fDistanceShort;
        fPrevDistanceLong = fDistanceLong;
        fLastSegmentMoveDelta = 0.0f;
        uiLastUpdateTickSeq = uiTickSeq;
        bHasPrevBoltTick = true;
    }
    else if (afTimeDelta <= 0.0f)
    {
        fLastSegmentMoveDelta = 0.0f;
        bHasPrevBoltTick = false;
    }
#endif
    if (!abCleanup)
    {
        ExtendBolt(afTimeDelta, afDesiredBoltDistance);
        return;
    }
    float fStep = afTimeDelta * afSpeed;
    SInt32 iCount = (SInt32)(afTimeDelta * ((float)iTotalAddedSegments / fTimer));
    if (iCount <= 0)
        iCount = 1;
    CleanupSegments(iCount);
    fDistanceShort += fStep;
}

// Name src: EXE. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F35A0 XB1.2.1 0x8270F3E8 PC1.2 0x00802830 PC1.1 0x00898F50 PC1.0 0x00898CF0 XB1.0 ?.
void BoltShaderProperty::GetViewerStrings(NiViewerStringsArray* apStrings)
{
    BSShaderProperty::GetViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F2AA0 XB1.2.1 0x8270E700 PC1.2 0x00801D30 PC1.1 0x00898520 PC1.0 0x008982C0 XB1.0 ?.
bool BoltShaderProperty::SetupGeometry(NiGeometry* apGeometry)
{
    pMyGeometry = apGeometry;
    return true;
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F3470 XB1.2.1 0x8270F008 PC1.2 0x00802700 PC1.1 0x00898E30 PC1.0 0x00898BD0 XB1.0 ?.
BSShaderProperty::RenderPassList* BoltShaderProperty::GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* asCount, bool abUpdateList)
{
    UInt32 uiCount = pRenderPassList.m_uiCount;
    if (!uiCount)
    {
        RenderPass* pPass = new RenderPass(apGeom, BSSM_BOLT, 1, 0, 0);
        pRenderPassList.AddHead(pPass);
    }
    return &pRenderPassList;
}

// GLOBAL PC1.2.1 0x00B468E8 XB1.2.1 ? PC1.2 0x00BA2468 PC1.1 0x00B6C8B8 PC1.0 0x00B52C30 XB1.0 ?. Name src: inferred
SInt32 g_uiBoltPropertyCount;
struct D3DXVECTOR4;

// FUNCTION PC1.2.1 0x007F27E0 XB1.2.1 0x8270E938 PC1.2 0x00801A70 PC1.1 0x00898260 PC1.0 0x00898000 XB1.0 ?.
BoltShaderProperty::BoltShaderProperty()
{
    fDistanceLong = 0.0f;
    fDistanceShort = 0.0f;
    iTotalSegmentCount = 0;
    iBoltCurrentSegmentCount = 0;
    iBoltStartSegment = 0;
    iBoltEndSegment = 0;
    fTimer = 0.0f;
    bWrapped = 0;
    bGuided = 1;
    bStartFromPoint = 1;
    NiPoint3 kPos;
    kPos.x = 0.0f;
    kPos.y = fBoltLength;
    kPos.z = 0.0f;
    TargetLocation = kPos;
    iLookBack = 4;
    iSegmentsPerBolt = BoltShader::GetMaxSegments();
    fSegmentLength = 1.0f;
    fSegmentVariance = 1.0f;
    iSubSegments = BoltShader::iSubSegments;
    fSubSegmentVariance = 1.0f;
    iNumBolts = 1;
    fBoltLength = 2048.0f;
    fBoltsRadius = 100.0f;
    fBoltsRadiusStrength = 3.0f;
    fBoltSmallWidth = 3.0f;
    fBoltGrowWidth = 1.0f;
    iTotalAddedSegments = 0;
    CoreColor = NiColorA::WHITE;
    GlowColor = NiColorA::WHITE;
    bMoving = 1;
    BoltShader::GetSegmentIndices();
    pMyGeometry = 0;
    UInt32 uiCount = BoltShader::GetMaxSegments();
    pSegmentData = new BoltShader::SegmentData[uiCount];
    memset(pSegmentData, 0, uiCount * 16);
    for (UInt32 i = 0; i < 40; ++i)
        fTortuosity[i] = (float)rand() / 32767.0f;
    ++g_uiBoltPropertyCount;
    iTotalAddedSegments = 0;
    fAlpha = 1.0f;
#ifdef VIBLIVION
    fPrevTimer = 0.0f;
    fPrevDistanceShort = 0.0f;
    fPrevDistanceLong = 0.0f;
    fLastSegmentMoveDelta = 0.0f;
    uiLastUpdateTickSeq = 0;
    bHasPrevBoltTick = false;
#endif
}

// FUNCTION PC1.2.1 0x007F2A30 XB1.2.1 0x8270EB18 PC1.2 0x00801CC0 PC1.1 0x008984B0 PC1.0 0x00898250 XB1.0 ?.
BoltShaderProperty::~BoltShaderProperty()
{
    delete pSegmentData;
    if (!--g_uiBoltPropertyCount)
        BoltShader::ClearSegmentIndexArray();
}

// Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F30B0 XB1.2.1 0x8270EBA0 PC1.2 0x00802340 PC1.1 0x00898AC0 PC1.0 0x00898860 XB1.0 ?.
NiObject* BoltShaderProperty::CreateClone(NiCloningProcess& arCloneData)
{
    BoltShaderProperty* pClone = new BoltShaderProperty;
    BSShaderProperty::CopyMembers(pClone, arCloneData);
    return pClone;
}

// GLOBAL PC1.2.1 0x00A2FC68 XB1.2.1 ? PC1.2 0x00A2FC68 PC1.1 0x009FC870 PC1.0 0x00A60F94 XB1.0 ?. Name src: inferred
double g_dBoltZero;

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F2AB0 XB1.2.1 ? PC1.2 0x00801D40 PC1.1 0x00898530 PC1.0 0x008982D0 XB1.0 ?.
void BoltShaderProperty::MoveAllSegments(float afMoveDelta)
{
#ifdef VIBLIVION
    fLastSegmentMoveDelta += afMoveDelta;
#endif
    UInt8 ucWrap = bWrapped;
    SInt32 iIndex = iBoltStartSegment;
    while ((ucWrap && iIndex < iSegmentsPerBolt) || iIndex <= iBoltEndSegment)
    {
        for (SInt32 iLane = 0; iLane < iNumBolts; iLane++)
            pSegmentData[iSegmentsPerBolt * iLane + iIndex].fYPos += afMoveDelta;
        iIndex++;
        if (iIndex >= iSegmentsPerBolt && ucWrap)
        {
            iIndex = 0;
            ucWrap = 0;
        }
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F2B30 XB1.2.1 ? PC1.2 0x00801DC0 PC1.1 0x008985B0 PC1.0 0x00898350 XB1.0 ?.
void BoltShaderProperty::RemoveSegments(SInt32 aiRemoveSegments)
{
    SInt32 iCount = iSegmentsPerBolt;
    SInt32 iStep = aiRemoveSegments % iCount;
    iBoltEndSegment -= iStep;
    SInt32 iTail = iBoltEndSegment;
    if (bWrapped)
    {
        if (iTail < 0)
        {
            iBoltStartSegment += iCount;
            bWrapped = 0;
        }
    }
    if (!bWrapped)
    {
        SInt32 iHead = iBoltStartSegment;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        iBoltCurrentSegmentCount -= iStep;
#endif
        if (iTail <= iHead)
            iBoltEndSegment = iHead;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        iBoltCurrentSegmentCount -= iStep;
#endif
    }
    else
    {
        iBoltCurrentSegmentCount -= iStep;
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F2BA0 XB1.2.1 ? PC1.2 0x00801E30 PC1.1 0x00898620 PC1.0 0x008983C0 XB1.0 ?.
void BoltShaderProperty::CleanupSegments(SInt32 aiRemoveSegments)
{
    SInt32 iCount = iSegmentsPerBolt;
    SInt32 iStep = aiRemoveSegments % iCount;
    iBoltStartSegment += iStep;
    if (bWrapped && iBoltStartSegment >= iCount)
    {
        iBoltStartSegment -= iCount;
        bWrapped = 0;
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    iBoltCurrentSegmentCount -= iStep;
#endif
    if (!bWrapped)
    {
        if (iBoltStartSegment >= iBoltEndSegment)
            iBoltStartSegment = iBoltEndSegment;
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    iBoltCurrentSegmentCount -= iStep; // 1.0/1.1: after the clamp
#endif
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F3130 XB1.2.1 0x8270F090 PC1.2 0x008023C0 PC1.1 0x00898B30 PC1.0 0x008988D0 XB1.0 ?.
void BoltShaderProperty::ExtendSegments(SInt32 aiNewSegments)
{
    if (aiNewSegments > 0)
    {
        SInt32 iOne = 1;
        UInt32 uiRemaining = aiNewSegments;
        do
        {
            iBoltEndSegment += iOne;
            if (iBoltEndSegment >= iSegmentsPerBolt)
                iBoltEndSegment = 0;
            SInt32 iIndex = iBoltEndSegment;
            if (iIndex == iBoltStartSegment)
            {
                iBoltStartSegment += 1;
                if (iBoltStartSegment >= iSegmentsPerBolt)
                    iBoltStartSegment -= iSegmentsPerBolt;
            }
            bWrapped = iBoltStartSegment > iIndex;
            for (SInt32 iLane = 0; iLane < iNumBolts; iLane += iOne)
            {
                SInt32 iPrevious;
                if (iIndex == 0)
                {
                    if (bWrapped)
                        iPrevious = iSegmentsPerBolt - iOne;
                    else
                        iPrevious = 0;
                }
                else
                {
                    iPrevious = iIndex - 1;
                }
                SInt32 iNext;
                if (iIndex < iLookBack)
                {
                    if (bWrapped)
                        iNext = iSegmentsPerBolt - iLookBack + iIndex;
                    else
                        iNext = 0;
                }
                else
                {
                    iNext = iIndex - iLookBack;
                }
                CreateSegment(iLane, iIndex, iPrevious, iNext);
            }
            uiRemaining -= iOne;
        }
        while (uiRemaining);
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F2C00 XB1.2.1 0x8270EBF0 PC1.2 0x00801E90 PC1.1 0x00898690 PC1.0 0x00898430 XB1.0 ?.
void BoltShaderProperty::CreateSegment(SInt32 aiBolt, SInt32 aiSegment, SInt32 aiLastSegment, SInt32 aiLookBackSegment)
{
    SInt32 iIndex = aiBolt * iSegmentsPerBolt + aiSegment;
    BoltShader::SegmentData kLast = pSegmentData[aiBolt * iSegmentsPerBolt + aiLastSegment];
    BoltShader::SegmentData kLookBack = pSegmentData[aiBolt * iSegmentsPerBolt + aiLookBackSegment];
    NiPoint3 direction(kLast.fXPos - kLookBack.fXPos, kLast.fYPos - kLookBack.fYPos, kLast.fZPos - kLookBack.fZPos);
    if (direction.y < 0.0f)
        direction = NiPoint3::ZERO;
    direction.y += 1.0f;
    direction.Unitize();
    direction *= fSegmentLength;
    float fPercent = (float)aiSegment / (float)iSegmentsPerBolt;
    pSegmentData[iIndex].fXPos = kLast.fXPos + direction.x + fSegmentVariance * NiUnitRandom() - fSegmentVariance / 2.0f;
    pSegmentData[iIndex].fYPos = kLast.fYPos + direction.y;
    pSegmentData[iIndex].fZPos = kLast.fZPos + direction.z + fSegmentVariance * NiUnitRandom() - fSegmentVariance / 2.0f;
    NiPoint2 kOffset(fPercent * TargetLocation.x - pSegmentData[iIndex].fXPos, fPercent * TargetLocation.z - pSegmentData[iIndex].fZPos);
    float fDistance = kOffset.Length();
    if (fDistance > fBoltsRadius)
    {
        float fScale = fBoltsRadiusStrength * (fDistance - fBoltsRadius) / fDistance;
        if (fabs(fDistance * fScale) > fBoltsRadius)
            fScale = (fDistance - fBoltsRadius) / fDistance;
        kOffset *= fScale;
        pSegmentData[iIndex].fXPos += kOffset.x;
        pSegmentData[iIndex].fZPos += kOffset.y;
    }
}

// Name & args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F3220 XB1.2.1 0x8270F1B0 PC1.2 0x008024B0 PC1.1 0x00898C20 PC1.0 0x008989C0 XB1.0 ?.
void BoltShaderProperty::ExtendBolt(float afTimeDelta, float afDesiredBoltDistance)
{
    fTimer = afTimeDelta + fTimer;
    float fOffset = afDesiredBoltDistance - fDistanceLong;
    fOffset = fOffset / fSegmentLength;
    SInt32 iSteps = (SInt32)(float)ceil((double)fOffset);
    fDistanceLong = iSteps * fSegmentLength + fDistanceLong;
    ExtendSegments(iSteps);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    float fLimit = iSegmentsPerBolt * fSegmentLength;
    float fCurrent = fDistanceLong;
#else
    float fCurrent = fDistanceLong;
    float fLimit = iSegmentsPerBolt * fSegmentLength;
#endif
    float fClamped = (fCurrent < fLimit) ? fCurrent : fLimit;
    float fRemainder = fDistanceLong - fClamped;
    float fResult = (0.0f > fRemainder) ? 0.0f : fRemainder;
    fRemainder = fResult;
    iTotalAddedSegments += iSteps;
    fDistanceShort = fRemainder;
}

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x007F3300 XB1.2.1 0x8270F2A0 PC1.2 0x00802590 PC1.1 0x00898CE0 PC1.0 0x00898A80 XB1.0 ?.
void BoltShaderProperty::UpdateAndMoveBolt(float afTimeDelta, float afDesiredBoltDistance, float afSpeed, bool abCleanup)
{
#ifdef VIBLIVION
    const UInt32 uiTickSeq = bhkWorld::QWorldSimTickSeq();
    if (afTimeDelta > 0.0f && uiTickSeq != 0 && uiLastUpdateTickSeq != uiTickSeq)
    {
        fPrevTimer = fTimer;
        fPrevDistanceShort = fDistanceShort;
        fPrevDistanceLong = fDistanceLong;
        fLastSegmentMoveDelta = 0.0f;
        uiLastUpdateTickSeq = uiTickSeq;
        bHasPrevBoltTick = true;
    }
    else if (afTimeDelta <= 0.0f)
    {
        fLastSegmentMoveDelta = 0.0f;
        bHasPrevBoltTick = false;
    }
#endif
    float fDelta = (0.1f < afTimeDelta) ? 0.1f : afTimeDelta;
    fDelta = fDelta * afSpeed;
    MoveAllSegments(fDelta);
    float fSegment = fSegmentLength;
    if (fSegment > afDesiredBoltDistance)
        afDesiredBoltDistance = fSegment;
    float fValue = afDesiredBoltDistance;
    fDistanceLong = pSegmentData[iBoltEndSegment].fYPos;
    float fHead = pSegmentData[iBoltStartSegment].fYPos;
    fDistanceShort = fHead;
    if (fHead <= -fSegmentLength)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214 || defined(XENON)
        CleanupSegments((SInt32)(fHead * (-1.0f / fSegmentLength)));
#else
        CleanupSegments((SInt32)(-fHead / fSegmentLength));
#endif
        fDistanceShort = pSegmentData[iBoltStartSegment].fYPos;
    }
    if (fDistanceLong < fValue)
    {
        ExtendSegments((SInt32)((fValue - fDistanceLong) / fSegmentLength));
        fDistanceLong = pSegmentData[iBoltEndSegment].fYPos;
        return;
    }
    if (fDistanceLong >= fValue + fSegmentLength)
    {
        RemoveSegments((SInt32)((fDistanceLong - (fValue + fSegmentLength)) / fSegmentLength));
        fDistanceLong = pSegmentData[iBoltEndSegment].fYPos;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x007F2EC0 XB1.2.1 0x8270EE70 PC1.2 0x00802150 PC1.1 0x00898900 PC1.0 0x008986A0 XB1.0 ?.
void BoltShaderProperty::InitSegmentData()
{
    SInt32 iMax = BoltShader::GetMaxSegments();
    fTimer = 0.0f;
    bWrapped = 0;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    SInt32 iCount = iSegmentsPerBolt;
    if (iMax < iNumBolts * iCount)
        iNumBolts -= ceil(((float)(iNumBolts * iCount - iMax) / iCount));
#else
    SInt32 iCount = iSegmentsPerBolt;
    if (iMax < iNumBolts * iCount)
    {
        float fLanes = ceil(((float)(iNumBolts * iCount - iMax) / iCount));
        iNumBolts = iNumBolts - fLanes;
    }
#endif
    iLookBack = iSegmentsPerBolt > 4 ? 4 : iSegmentsPerBolt;
    iTotalSegmentCount = (float)(iNumBolts * iSegmentsPerBolt);
    for (SInt32 i = 0; i < iNumBolts; i++)
    {
        if (bStartFromPoint)
        {
            pSegmentData[i].fXPos = 0.0f;
            pSegmentData[i].fYPos = 0.0f;
            pSegmentData[i].fZPos = 0.0f;
        }
        else
        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            // 1.0/1.1: radius multiplied before the 1/32767 scale.
            pSegmentData[i].fXPos = (float)rand() * fBoltsRadius / 32767.0f - fBoltsRadius * 0.5f;
            pSegmentData[i].fYPos = (float)rand() * fBoltsRadius / 32767.0f - fBoltsRadius * 0.5f;
            pSegmentData[i].fZPos = (float)rand() * fBoltsRadius / 32767.0f - fBoltsRadius * 0.5f;
#else
            pSegmentData[i].fXPos = (float)((float)rand() / 32767.0f) * fBoltsRadius - fBoltsRadius * 0.5f;
            pSegmentData[i].fYPos = (float)((float)rand() / 32767.0f) * fBoltsRadius - fBoltsRadius * 0.5f;
            pSegmentData[i].fZPos = (float)((float)rand() / 32767.0f) * fBoltsRadius - fBoltsRadius * 0.5f;
#endif
        }
    }
    iBoltStartSegment = 0;
    iBoltEndSegment = 0;
#ifdef VIBLIVION
    fPrevTimer = 0.0f;
    fPrevDistanceShort = fDistanceShort;
    fPrevDistanceLong = fDistanceLong;
    fLastSegmentMoveDelta = 0.0f;
    uiLastUpdateTickSeq = 0;
    bHasPrevBoltTick = false;
#endif
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00955880 XB1.2.1 ? PC1.2 F0x007ADBE0 PC1.1 F0x00848840 PC1.0 F0x008022D0 XB1.0 ?.
SInt32 BoltShaderProperty::GetShaderPropertyType()
{
    return 13;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
bool BoltShaderProperty::IsAtMaxLength()
{
    return false;
}
