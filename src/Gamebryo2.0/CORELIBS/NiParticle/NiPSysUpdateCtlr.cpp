// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiParticle/NiPSysUpdateCtlr.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticlePCH.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitterCtlr.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysUpdateCtlr.h"
#include <new>
#include "SDK/BSMemory/MemoryHeap.h"
#ifdef VIBLIVION
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiMeshPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysColorModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysData.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysGrowFadeModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysMeshUpdateModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysPositionModifier.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysRotationModifier.h"
#include <math.h>
#include <string.h>
#include <thread>
#include <vector>
#endif

// INIT PC1.2.1 0x00A0C310 XB1.2.1 ? PC1.2 0x00A08330 PC1.1 0x009E4F20 PC1.0 0x009D38F0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B40DFC XB1.2.1 0x82A86298 PC1.2 0x00BA5780 PC1.1 0x00B65AB4 PC1.0 0x00B4BE34 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(NiPSysUpdateCtlr, NiTimeController);

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysUpdateCtlr::NiPSysUpdateCtlr()
{
    m_fLoKeyTime = m_fHiKeyTime = 0.0f;
}

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
NiPSysUpdateCtlr::~NiPSysUpdateCtlr() {}

#ifdef VIBLIVION
namespace
{
struct PSysLeadEntry
{
    NiParticleSystem* pSystem;  // a reference held until the list retires
    float fTickTime;            // the system time the tick updated it to
    float fStep;                // clamped simulation step from that tick
};

struct PSysSavedBuffers
{
    NiParticleSystem* pSystem;
    bool bRestoreMeshes;
    UInt16 usCount;
    UInt16 usDirtyMask;
    std::vector<NiPoint3> vertices;
    std::vector<float> ages;
    std::vector<float> rotAngles;
    std::vector<float> sizes;
    std::vector<float> radii;
    std::vector<NiColorA> colors;
};

std::thread::id g_kPSysNoteThread;
bool g_bPSysNoting = false;
bool g_bPSysLeadActive = false;
float g_fPSysMaxBaseTickStep = 1.0f / 60.0f;
std::vector<PSysLeadEntry> g_kPSysNoted;
std::vector<NiParticleSystem*> g_kPSysRetired;  // released when worker tasks are idle
std::vector<PSysSavedBuffers> g_kPSysSaved;

void PSysFrameLead_Note(NiParticleSystem* apSystem, float afTime, float afStep, float afFrequency)
{
    if (!g_bPSysNoting || !apSystem || !(afStep > 0.0f) || std::this_thread::get_id() != g_kPSysNoteThread)
        return;

    const float fFreq = afFrequency != 0.0f ? fabsf(afFrequency) : 1.0f;
    float fMaxStep = fFreq * g_fPSysMaxBaseTickStep;
    if (fMaxStep > 0.1f)
        fMaxStep = 0.1f;
    float fClampedStep = afStep;
    if (fMaxStep > 0.0f && fClampedStep > fMaxStep)
        fClampedStep = fMaxStep;

    for (PSysLeadEntry& rExisting : g_kPSysNoted)
    {
        if (rExisting.pSystem == apSystem)
        {
            rExisting.fTickTime = afTime;
            rExisting.fStep = fClampedStep;
            return;
        }
    }

    apSystem->IncRefCount();
    g_kPSysNoted.push_back({apSystem, afTime, fClampedStep});
}

bool PSysCanUpdateMeshes(NiPSysData* apData, UInt16 ausCount)
{
    if (!NiObject::IsKindOf(&NiMeshPSysData::ms_RTTI, apData))
        return false;
    if (!apData->GetSizes() || !apData->GetRadii())
        return false;
    NiMeshPSysData* pkMeshData = (NiMeshPSysData*)apData;
    NiNode* pkContainer = pkMeshData->GetContainerNode();
    if (!pkContainer || pkContainer->GetArrayCount() < ausCount)
        return false;
    for (UInt16 us = 0; us < ausCount; ++us)
    {
        if (!pkContainer->GetAt(us))
            return false;
    }
    return true;
}

void PSysApplyMeshTransforms(NiPSysData* apData, UInt16 ausCount)
{
    NiMeshPSysData* pkMeshData = (NiMeshPSysData*)apData;
    NiNode* pkContainer = pkMeshData->GetContainerNode();
    NiPoint3* pkVerts = apData->GetVertices();
    float* pfRotationAngles = apData->GetRotationAngles();
    NiPoint3* pkRotationAxes = apData->GetRotationAxes();
    float* pfSizes = apData->GetSizes();
    float* pfRadii = apData->GetRadii();
    for (UInt16 us = 0; us < ausCount; ++us)
    {
        NiAVObject* pkParticleMesh = pkContainer->GetAt(us);
        pkParticleMesh->SetTranslate(pkVerts[us]);
        if (pfRotationAngles && pkRotationAxes)
        {
            NiMatrix3 kRotate;
            kRotate.MakeRotation(
                pfRotationAngles[us], pkRotationAxes[us].x, pkRotationAxes[us].y, pkRotationAxes[us].z);
            pkParticleMesh->SetRotate(kRotate);
        }
        pkParticleMesh->SetScale(pfSizes[us] * pfRadii[us]);
        pkParticleMesh->UpdateDownwardPass(0.0f, false);
    }
}
}  // namespace

void PSysFrameLead::BeginTicks(float afMaxBaseTickStep)
{
    Reset();
    g_fPSysMaxBaseTickStep = afMaxBaseTickStep > 0.0f ? afMaxBaseTickStep : (1.0f / 60.0f);
    g_kPSysNoteThread = std::this_thread::get_id();
    g_bPSysNoting = true;
}

void PSysFrameLead::EndTicks() { g_bPSysNoting = false; }

void PSysFrameLead::Retire()
{
    if (g_kPSysRetired.empty())
        return;
    for (NiParticleSystem* pSystem : g_kPSysRetired)
        pSystem->DecRefCount();
    g_kPSysRetired.clear();
}

void PSysFrameLead::Reset()
{
    for (const PSysLeadEntry& rEntry : g_kPSysNoted)
        g_kPSysRetired.push_back(rEntry.pSystem);
    g_kPSysNoted.clear();
}

PSysFrameLead::ScopedLead::ScopedLead(bool abEnable, float afAlpha, bool abAllowRetire) : m_bActive(false)
{
    if (abAllowRetire)
        Retire();
    if (!abEnable || g_bPSysLeadActive)
        return;
    if (afAlpha < 0.0f)
        afAlpha = 0.0f;
    else if (afAlpha > 1.0f)
        afAlpha = 1.0f;

    // On the causal timeline t_render = T_{n-1} + alpha * dT = T_n - (1 - alpha) * dT, alpha == 1.0 is already T_n
    // (zero back-step), while alpha == 0.0 right after a tick renders T_{n-1} (full 1-step back-step).
    const float fBackFrac = 1.0f - afAlpha;
    if (!(fBackFrac > 1e-5f))
        return;

    g_bPSysLeadActive = true;
    m_bActive = true;

    for (const PSysLeadEntry& rEntry : g_kPSysNoted)
    {
        NiParticleSystem* pSystem = rEntry.pSystem;
        if (!pSystem || pSystem->GetRefCount() <= 1 || pSystem->GetLastUpdateTime() != rEntry.fTickTime)
            continue;

        const float fBack = rEntry.fStep * fBackFrac;
        if (!(fBack > 1e-6f))
            continue;

        NiPSysData* pkData = NiSmartPointerCast(NiPSysData, pSystem->GetModelData());
        if (!pkData)
            continue;
        const UInt16 usNum = pkData->GetNumParticles();
        NiPoint3* pkVerts = pkData->GetVertices();
        NiParticleInfo* pkInfo = pkData->GetParticleInfo();
        if (usNum == 0 || !pkVerts || !pkInfo)
            continue;

        bool bNeedPositions = false;
        bool bNeedAges = false;
        bool bNeedRotAngles = false;
        bool bNeedSizes = false;
        bool bNeedRadii = false;
        bool bNeedColors = false;
        bool bCanMeshUpdate = false;
        NiPSysMeshUpdateModifier* pMeshMod = 0;

        bool bHasUnbornSubTick = false;
        for (UInt16 us = 0; us < usNum; ++us)
        {
            if (pkInfo[us].m_fAge < fBack)
            {
                bHasUnbornSubTick = true;
                break;
            }
        }
        if (bHasUnbornSubTick)
        {
            if (pkData->GetSizes())
                bNeedSizes = true;
            else if (pkData->GetRadii())
                bNeedRadii = true;
        }

        const unsigned int uiModCount = pSystem->GetModifierCount();
        for (unsigned int ui = 0; ui < uiModCount; ++ui)
        {
            NiPSysModifier* pkMod = pSystem->GetModifierAt(ui);
            if (!pkMod || !pkMod->GetActive())
                continue;
            if (NiObject::IsKindOf(&NiPSysPositionModifier::ms_RTTI, pkMod))
            {
                bNeedPositions = true;
            }
            else if (NiObject::IsKindOf(&NiPSysRotationModifier::ms_RTTI, pkMod))
            {
                if (pkData->GetRotationAngles() && pkData->GetRotationSpeeds())
                    bNeedRotAngles = true;
            }
            else if (NiObject::IsKindOf(&NiPSysGrowFadeModifier::ms_RTTI, pkMod))
            {
                bNeedAges = true;
                if (pkData->GetSizes())
                    bNeedSizes = true;
            }
            else if (NiObject::IsKindOf(&NiPSysColorModifier::ms_RTTI, pkMod))
            {
                NiPSysColorModifier* pkColorMod = (NiPSysColorModifier*)pkMod;
                if (pkColorMod->GetColorData() && pkData->GetColors())
                {
                    bNeedAges = true;
                    bNeedColors = true;
                }
            }
            else if (NiObject::IsKindOf(&NiPSysMeshUpdateModifier::ms_RTTI, pkMod))
            {
                if (PSysCanUpdateMeshes(pkData, usNum))
                {
                    bCanMeshUpdate = true;
                    pMeshMod = (NiPSysMeshUpdateModifier*)pkMod;
                }
            }
        }

        if (!bNeedPositions && !bNeedRotAngles && !bNeedSizes && !bNeedRadii && !bNeedColors && !bCanMeshUpdate)
            continue;

        g_kPSysSaved.push_back({});
        PSysSavedBuffers& kSaved = g_kPSysSaved.back();
        pSystem->IncRefCount();
        kSaved.pSystem = pSystem;
        kSaved.bRestoreMeshes = false;
        kSaved.usCount = usNum;
        kSaved.usDirtyMask
            = (bNeedPositions || bNeedRotAngles || bNeedSizes || bNeedRadii) ? NiGeometryData::VERTEX_MASK : 0;

        if (bNeedPositions)
        {
            kSaved.vertices.resize(usNum);
            memcpy(kSaved.vertices.data(), pkVerts, sizeof(NiPoint3) * usNum);
        }

        if (bNeedAges)
        {
            kSaved.ages.resize(usNum);
            for (UInt16 us = 0; us < usNum; ++us)
                kSaved.ages[us] = pkInfo[us].m_fAge;
        }
        float* pfRotAngles = bNeedRotAngles ? pkData->GetRotationAngles() : 0;
        const float* pfRotSpeeds = bNeedRotAngles ? pkData->GetRotationSpeeds() : 0;
        if (bNeedRotAngles)
        {
            kSaved.rotAngles.resize(usNum);
            memcpy(kSaved.rotAngles.data(), pfRotAngles, sizeof(float) * usNum);
        }
        float* pfSizes = bNeedSizes ? pkData->GetSizes() : 0;
        if (bNeedSizes)
        {
            kSaved.sizes.resize(usNum);
            memcpy(kSaved.sizes.data(), pfSizes, sizeof(float) * usNum);
        }
        float* pfRadii = bNeedRadii ? pkData->GetRadii() : 0;
        if (bNeedRadii)
        {
            kSaved.radii.resize(usNum);
            memcpy(kSaved.radii.data(), pfRadii, sizeof(float) * usNum);
        }
        if (bNeedColors)
        {
            kSaved.colors.resize(usNum);
            memcpy(kSaved.colors.data(), pkData->GetColors(), sizeof(NiColorA) * usNum);
            kSaved.usDirtyMask |= NiGeometryData::COLOR_MASK;
        }

        const float fRenderTime = rEntry.fTickTime - fBack;
        if (bNeedPositions || bNeedAges)
        {
            for (UInt16 us = 0; us < usNum; ++us)
            {
                const float fCurrAge = pkInfo[us].m_fAge;
                // Because Gamebryo force modifiers (gravity, wind, turbulence) update m_kVelocity before
                // NiPSysPositionModifier integrates pos_n = pos_{n-1} + v_n * dt (Symplectic Euler), back-stepping by
                // m_kVelocity * fBack reconstructs the exact C^0 chord between pos_{n-1} (or birth pos) and pos_n.
                if (bNeedPositions)
                {
                    const float fMoveBack = fCurrAge < fBack ? fCurrAge : fBack;
                    pkVerts[us] -= pkInfo[us].m_kVelocity * fMoveBack;
                }
                if (bNeedAges)
                {
                    float fRenderAge = fCurrAge - fBack;
                    if (fRenderAge < 0.0f)
                        fRenderAge = 0.0f;
                    pkInfo[us].m_fAge = fRenderAge;
                }
            }
        }

        for (unsigned int ui = 0; ui < uiModCount; ++ui)
        {
            NiPSysModifier* pkMod = pSystem->GetModifierAt(ui);
            if (!pkMod || !pkMod->GetActive())
                continue;
            if (bNeedRotAngles && NiObject::IsKindOf(&NiPSysRotationModifier::ms_RTTI, pkMod))
            {
                for (UInt16 us = 0; us < usNum; ++us)
                {
                    const float fOrigAge = bNeedAges ? kSaved.ages[us] : pkInfo[us].m_fAge;
                    const float fMoveBack = fOrigAge < fBack ? fOrigAge : fBack;
                    float fAngle = pfRotAngles[us] - fMoveBack * pfRotSpeeds[us];
                    while (fAngle < 0.0f)
                        fAngle += NI_TWO_PI;
                    while (fAngle > NI_TWO_PI)
                        fAngle -= NI_TWO_PI;
                    pfRotAngles[us] = fAngle;
                }
            }
            else if (bNeedSizes && NiObject::IsKindOf(&NiPSysGrowFadeModifier::ms_RTTI, pkMod))
            {
                pkMod->Update(fRenderTime, pkData);
            }
            else if (bNeedColors && NiObject::IsKindOf(&NiPSysColorModifier::ms_RTTI, pkMod))
            {
                pkMod->Update(fRenderTime, pkData);
            }
        }

        // Hide particles emitted during (t_render, T_n] until t_render reaches their exact sub-tick birth timestamp.
        if (bHasUnbornSubTick)
        {
            for (UInt16 us = 0; us < usNum; ++us)
            {
                const float fOrigAge = bNeedAges ? kSaved.ages[us] : pkInfo[us].m_fAge;
                if (fOrigAge < fBack)
                {
                    if (pfSizes)
                        pfSizes[us] = 0.0f;
                    else if (pfRadii)
                        pfRadii[us] = 0.0f;
                }
            }
        }

        if (bCanMeshUpdate && pMeshMod)
        {
            PSysApplyMeshTransforms(pkData, usNum);
            kSaved.bRestoreMeshes = true;
        }

        if (kSaved.usDirtyMask)
            pkData->MarkAsChanged(kSaved.usDirtyMask);
    }
}

PSysFrameLead::ScopedLead::~ScopedLead()
{
    if (!m_bActive)
        return;

    for (size_t uIdx = g_kPSysSaved.size(); uIdx > 0; --uIdx)
    {
        const PSysSavedBuffers& kSaved = g_kPSysSaved[uIdx - 1];
        NiParticleSystem* pSystem = kSaved.pSystem;
        if (!pSystem)
            continue;

        NiPSysData* pkData = NiSmartPointerCast(NiPSysData, pSystem->GetModelData());
        if (pkData && pkData->GetNumParticles() >= kSaved.usCount)
        {
            const UInt16 usNum = kSaved.usCount;
            if (!kSaved.vertices.empty() && pkData->GetVertices())
                memcpy(pkData->GetVertices(), kSaved.vertices.data(), sizeof(NiPoint3) * usNum);
            if (!kSaved.ages.empty() && pkData->GetParticleInfo())
            {
                NiParticleInfo* pkInfo = pkData->GetParticleInfo();
                for (UInt16 us = 0; us < usNum; ++us)
                    pkInfo[us].m_fAge = kSaved.ages[us];
            }
            if (!kSaved.rotAngles.empty() && pkData->GetRotationAngles())
                memcpy(pkData->GetRotationAngles(), kSaved.rotAngles.data(), sizeof(float) * usNum);
            if (!kSaved.sizes.empty() && pkData->GetSizes())
                memcpy(pkData->GetSizes(), kSaved.sizes.data(), sizeof(float) * usNum);
            if (!kSaved.radii.empty() && pkData->GetRadii())
                memcpy(pkData->GetRadii(), kSaved.radii.data(), sizeof(float) * usNum);
            if (!kSaved.colors.empty() && pkData->GetColors())
                memcpy(pkData->GetColors(), kSaved.colors.data(), sizeof(NiColorA) * usNum);
            if (kSaved.bRestoreMeshes && PSysCanUpdateMeshes(pkData, usNum))
                PSysApplyMeshTransforms(pkData, usNum);
            if (kSaved.usDirtyMask)
                pkData->MarkAsChanged(kSaved.usDirtyMask);
        }
        pSystem->DecRefCount();
    }

    g_kPSysSaved.clear();
    g_bPSysLeadActive = false;
    m_bActive = false;
}
#endif

// Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x00753BE0 XB1.2.1 0x8264F360 PC1.2 0x00919180 PC1.1 0x007A7770 PC1.0 0x007A7890 XB1.0 ?.
void NiPSysUpdateCtlr::Update(float fTime)
{
    m_fLoKeyTime = -NI_INFINITY;
    m_fHiKeyTime = NI_INFINITY;
    SetCycleType(CLAMP);

    // 2.0: when more than an emitter lifespan has passed since the last
    // update, restart the clock at the current time instead of catching up.
    NiObjectNET* pparticleSystem = m_pTarget;
    NiPSysEmitterCtlr* pemitterCtlr = 0;
    NiPSysEmitter* pemitter = 0;
    NiTimeController* ptc = pparticleSystem->GetControllers();
    while (ptc)
    {
        if (NiObject::IsKindOf(&NiPSysEmitterCtlr::ms_RTTI, ptc))
        {
            pemitterCtlr = static_cast<NiPSysEmitterCtlr*>(ptc);
            pemitter = static_cast<NiPSysEmitter*>(pemitterCtlr->GetModifierPointer());
            break;
        }
        ptc = ptc->GetNext();
    }
    if (m_fLastTime != -NI_INFINITY && pemitterCtlr &&
        !(pemitterCtlr->m_uFlags & 6) &&
        fTime - m_fLastTime > pemitter->GetLifeSpan())
    {
        m_fLastTime = fTime;
    }

#ifdef VIBLIVION
    const float fPrevScaledTime = m_fScaledTime;
#endif
    bool bDontDoUpdate = DontDoUpdate(fTime);
    m_fLoKeyTime = m_fHiKeyTime = 0.0f;

    if (!m_pTarget || bDontDoUpdate)
    {
        return;
    }

    ((NiParticleSystem*) pparticleSystem)->UpdateSystem(m_fScaledTime);
#ifdef VIBLIVION
    PSysFrameLead_Note((NiParticleSystem*)pparticleSystem, m_fScaledTime, m_fScaledTime - fPrevScaledTime, m_fFrequency);
#endif
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753CC0 XB1.2.1 0x8264F498 PC1.2 0x00919260 PC1.1 0x007A7860 PC1.0 0x007A7980 XB1.0 ?.
void NiPSysUpdateCtlr::SetTarget(NiObjectNET* pkTarget)
{
    NiTimeController::SetTarget(pkTarget);

    if (m_pTarget)
    {
        // Ensure that this controller is the last one in m_pTarget's
        // controller list. NiTimeController::SetTarget ensures that this is
        // the first controller in the list.
        NiTimeController* pkCtlr = m_pTarget->GetControllers();
        assert(pkCtlr);
        while (pkCtlr->GetNext())
        {
            pkCtlr = pkCtlr->GetNext();
        }
        if (pkCtlr != this)
        {
            pkCtlr->SetNext(this);
            m_pTarget->SetControllers(m_spNext);
            m_spNext = NULL;
        }
    }
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753D60 XB1.2.1 0x8264F2F0 PC1.2 0x009192D0 PC1.1 0x007A78D0 PC1.0 0x007A7A20 XB1.0 ?.
NiObject* NiPSysUpdateCtlr::CreateClone(NiCloningProcess& kCloning)
{
    NiPSysUpdateCtlr* pkClone = new NiPSysUpdateCtlr;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00753BB0 XB1.2.1 0x8264F260 PC1.2 0x00919120 PC1.1 0x007A7710 PC1.0 0x007A7830 XB1.0 ?.
NiObject* NiPSysUpdateCtlr::CreateObject()
{
    return new NiPSysUpdateCtlr;
}

// Name src: EXE. Args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
// FUNCTION PC1.2.1 0x00753DC0 XB1.2.1 0x8264F548 PC1.2 0x00919330 PC1.1 0x007A7930 PC1.0 0x007A7A80 XB1.0 ?.
void NiPSysUpdateCtlr::GetViewerStrings(NiViewerStringsArray* pkStrings)
{
    NiTimeController::GetViewerStrings(pkStrings);

    pkStrings->Add(NiGetViewerString(NiPSysUpdateCtlr::ms_RTTI.GetName()));
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00753D30 XB1.2.1 ? PC1.2 F0x0091A4D0 PC1.1 F0x007A8990 PC1.0 0x007A79F0 XB1.0 ?.
bool NiPSysUpdateCtlr::TargetIsRequiredType() const
{
    return NiParticleSystem::IsKindOf(&NiParticleSystem::ms_RTTI, m_pTarget);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void NiPSysUpdateCtlr::CopyMembers(NiPSysUpdateCtlr* pkDest, NiCloningProcess& kCloning)
{
    NiTimeController::CopyMembers(pkDest, kCloning);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00754E80 XB1.2.1 ? PC1.2 F0x0091A440 PC1.1 F0x007A8900 PC1.0 F0x007A89C0 XB1.0 ?.
void NiPSysUpdateCtlr::LoadBinary(NiStream& kStream)
{
    NiTimeController::LoadBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00754EA0 XB1.2.1 ? PC1.2 F0x0097D400 PC1.1 F0x0072A020 PC1.0 F0x00780D70 XB1.0 ?.
bool NiPSysUpdateCtlr::RegisterStreamables(NiStream& kStream)
{
    return NiTimeController::RegisterStreamables(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x00754EB0 XB1.2.1 ? PC1.2 F0x0091A460 PC1.1 F0x007A8910 PC1.0 F0x0072A260 XB1.0 ?.
void NiPSysUpdateCtlr::SaveBinary(NiStream& kStream)
{
    NiTimeController::SaveBinary(kStream);
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 F0x006D0540 XB1.2.1 ? PC1.2 F0x00919150 PC1.1 F0x007A8920 PC1.0 F0x0072A270 XB1.0 ?.
bool NiPSysUpdateCtlr::IsEqual(NiObject* pkObject)
{
    return NiTimeController::IsEqual(pkObject);
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00754E90 XB1.2.1 ? PC1.2 F0x0091A450 PC1.1 F0x0072A010 PC1.0 F0x0072A250 XB1.0 ?.
void NiPSysUpdateCtlr::LinkObject(NiStream& kStream)
{
    NiTimeController::LinkObject(kStream);

    if (kStream.GetFileVersion() < NiStream::GetVersion(10, 1, 0, 104))
    {
        return;
    }
}
