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
#include <atomic>
#include <stdint.h>
namespace
{
struct PSysLeadEntry
{
    NiParticleSystem* pSystem;  // a reference held until the list retires
    float fTickTime;            // the system time the tick updated it to
    float fStep;                // clamped simulation step from that tick
};

struct PSysNoteSlot
{
    const void* pKey;
    UInt32 uiIndex;
    UInt32 uiStamp;
};

struct PSysRenderBuffers
{
    PSysFrameLead::RenderView view;
    std::vector<NiPoint3> vertices;
    std::vector<float> ages;
    std::vector<float> rotAngles;
    std::vector<float> sizes;
    std::vector<float> radii;
    std::vector<NiColorA> colors;
    std::vector<float> origSizes;
    std::vector<NiColorA> origColors;
};

struct PSysMeshRestoreEntry
{
    NiParticleSystem* pSystem;
    UInt16 usCount;
};

std::thread::id g_kPSysNoteThread;
bool g_bPSysNoting = false;
std::atomic<bool> g_bPSysLeadActive{false};
float g_fPSysMaxBaseTickStep = 1.0f / 60.0f;
std::vector<PSysLeadEntry> g_kPSysNoted;
std::vector<PSysNoteSlot> g_kPSysNoteSlots;
UInt32 g_uiPSysNoteMask = 0;
UInt32 g_uiPSysNoteStamp = 0;
std::vector<NiParticleSystem*> g_kPSysRetired;  // released on main when worker tasks & render thread are idle
std::vector<PSysRenderBuffers> g_kPSysPool;
size_t g_uPSysPoolUsed = 0;
std::vector<PSysNoteSlot> g_kPSysViewSlots;
UInt32 g_uiPSysViewMask = 0;
UInt32 g_uiPSysViewStamp = 0;
std::vector<PSysMeshRestoreEntry> g_kPSysMeshRestores;

inline UInt32 HashPSysPtr(const void* apPtr)
{
    uint64_t u = static_cast<uint64_t>(reinterpret_cast<uintptr_t>(apPtr));
    u ^= u >> 33;
    u *= 0xff51afd7ed558ccdULL;
    u ^= u >> 33;
    return static_cast<UInt32>(u);
}

void EnsurePSysSlotTable(
    std::vector<PSysNoteSlot>& arSlots, UInt32& aruiMask, UInt32& aruiStamp, size_t auiNeedEntries)
{
    const size_t uiCur = arSlots.size();
    if (uiCur >= 128u && auiNeedEntries * 2u <= uiCur)
        return;
    size_t uiNew = uiCur >= 128u ? uiCur : 128u;
    while (auiNeedEntries * 2u > uiNew)
        uiNew <<= 1;
    arSlots.assign(uiNew, PSysNoteSlot{0, 0u, 0u});
    aruiMask = static_cast<UInt32>(uiNew - 1u);
    aruiStamp = 1u;
}

void BumpPSysSlotStamp(std::vector<PSysNoteSlot>& arSlots, UInt32& aruiStamp)
{
    UInt32 uiNext = aruiStamp + 1u;
    if (uiNext == 0u)
    {
        if (!arSlots.empty())
            memset(arSlots.data(), 0, arSlots.size() * sizeof(PSysNoteSlot));
        uiNext = 1u;
    }
    aruiStamp = uiNext;
}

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

    const size_t uiNeed = g_kPSysNoted.size() + 1u;
    if (uiNeed * 2u > g_kPSysNoteSlots.size())
    {
        EnsurePSysSlotTable(g_kPSysNoteSlots, g_uiPSysNoteMask, g_uiPSysNoteStamp, uiNeed);
        PSysNoteSlot* const pRehash = g_kPSysNoteSlots.data();
        for (UInt32 i = 0; i < static_cast<UInt32>(g_kPSysNoted.size()); ++i)
        {
            UInt32 rs = HashPSysPtr(g_kPSysNoted[i].pSystem) & g_uiPSysNoteMask;
            while (pRehash[rs].uiStamp == g_uiPSysNoteStamp)
                rs = (rs + 1u) & g_uiPSysNoteMask;
            pRehash[rs].pKey = g_kPSysNoted[i].pSystem;
            pRehash[rs].uiIndex = i;
            pRehash[rs].uiStamp = g_uiPSysNoteStamp;
        }
    }

    PSysNoteSlot* const pSlots = g_kPSysNoteSlots.data();
    UInt32 s = HashPSysPtr(apSystem) & g_uiPSysNoteMask;
    while (pSlots[s].uiStamp == g_uiPSysNoteStamp)
    {
        if (pSlots[s].pKey == apSystem)
        {
            PSysLeadEntry& rExisting = g_kPSysNoted[pSlots[s].uiIndex];
            rExisting.fTickTime = afTime;
            rExisting.fStep = fClampedStep;
            return;
        }
        s = (s + 1u) & g_uiPSysNoteMask;
    }

    pSlots[s].pKey = apSystem;
    pSlots[s].uiIndex = static_cast<UInt32>(g_kPSysNoted.size());
    pSlots[s].uiStamp = g_uiPSysNoteStamp;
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

void PSysApplyMeshTransformsFromArrays(NiPSysData* apData, UInt16 ausCount, const NiPoint3* apkVerts,
    const float* apfRotationAngles, const float* apfSizes, const float* apfRadii)
{
    NiMeshPSysData* pkMeshData = (NiMeshPSysData*)apData;
    NiNode* pkContainer = pkMeshData->GetContainerNode();
    const NiPoint3* pkRotationAxes = apData->GetRotationAxes();
    for (UInt16 us = 0; us < ausCount; ++us)
    {
        NiAVObject* pkParticleMesh = pkContainer->GetAt(us);
        pkParticleMesh->SetTranslate(apkVerts[us]);
        if (apfRotationAngles && pkRotationAxes)
        {
            NiMatrix3 kRotate;
            kRotate.MakeRotation(
                apfRotationAngles[us], pkRotationAxes[us].x, pkRotationAxes[us].y, pkRotationAxes[us].z);
            pkParticleMesh->SetRotate(kRotate);
        }
        pkParticleMesh->SetScale(apfSizes[us] * apfRadii[us]);
        pkParticleMesh->UpdateDownwardPass(0.0f, false);
    }
}
}  // namespace

void PSysFrameLead::BeginTicks(float afMaxBaseTickStep)
{
    for (const PSysLeadEntry& rEntry : g_kPSysNoted)
        g_kPSysRetired.push_back(rEntry.pSystem);
    g_kPSysNoted.clear();
    EnsurePSysSlotTable(g_kPSysNoteSlots, g_uiPSysNoteMask, g_uiPSysNoteStamp, 64u);
    BumpPSysSlotStamp(g_kPSysNoteSlots, g_uiPSysNoteStamp);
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
    g_bPSysNoting = false;
    g_bPSysLeadActive.store(false, std::memory_order_release);
    for (const PSysLeadEntry& rEntry : g_kPSysNoted)
        g_kPSysRetired.push_back(rEntry.pSystem);
    g_kPSysNoted.clear();
    g_kPSysNoteSlots.clear();
    g_uiPSysNoteMask = 0;
    g_uiPSysNoteStamp = 0;
    for (const PSysMeshRestoreEntry& rMesh : g_kPSysMeshRestores)
    {
        if (rMesh.pSystem)
            g_kPSysRetired.push_back(rMesh.pSystem);
    }
    g_kPSysMeshRestores.clear();
    g_uPSysPoolUsed = 0;
    g_kPSysPool.clear();
    g_kPSysViewSlots.clear();
    g_uiPSysViewMask = 0;
    g_uiPSysViewStamp = 0;
}

const PSysFrameLead::RenderView* PSysFrameLead::FindRenderView(const NiParticles* apParticles)
{
    if (!g_bPSysLeadActive.load(std::memory_order_acquire) || !apParticles || g_uPSysPoolUsed == 0
        || g_kPSysViewSlots.empty())
        return 0;
    const PSysNoteSlot* const pSlots = g_kPSysViewSlots.data();
    UInt32 s = HashPSysPtr(apParticles) & g_uiPSysViewMask;
    while (pSlots[s].uiStamp == g_uiPSysViewStamp)
    {
        if (pSlots[s].pKey == apParticles)
        {
            const UInt32 uiIdx = pSlots[s].uiIndex;
            return uiIdx < g_uPSysPoolUsed ? &g_kPSysPool[uiIdx].view : 0;
        }
        s = (s + 1u) & g_uiPSysViewMask;
    }
    return 0;
}

PSysFrameLead::ScopedLead::ScopedLead(
    bool abEnable, float afAlpha, bool abAllowRetire, bool abSnapshotForRenderThread)
    : m_bActive(false)
    , m_bMeshesRestored(true)
{
    if (abAllowRetire)
        Retire();
    if (!abEnable || g_bPSysLeadActive.load(std::memory_order_acquire) || g_kPSysNoted.empty())
        return;
    if (afAlpha < 0.0f)
        afAlpha = 0.0f;
    else if (afAlpha > 1.0f)
        afAlpha = 1.0f;

    // On the causal timeline t_render = T_{n-1} + alpha * dT = T_n - (1 - alpha) * dT, alpha == 1.0 is already T_n
    // (zero back-step). When drawing on the render thread at <= 60 FPS (alpha == 1.0), still snapshot active particle
    // streams into pooled RenderViews before RenderThreadRelease() so Do_RenderPoints never races Main's next tick.
    const float fBackFrac = 1.0f - afAlpha;
    const bool bBackStep = fBackFrac > 1e-5f;
    if (!bBackStep && !abSnapshotForRenderThread)
        return;

    m_bActive = true;
    g_uPSysPoolUsed = 0;
    g_kPSysMeshRestores.clear();
    EnsurePSysSlotTable(g_kPSysViewSlots, g_uiPSysViewMask, g_uiPSysViewStamp, g_kPSysNoted.size() + 1u);
    BumpPSysSlotStamp(g_kPSysViewSlots, g_uiPSysViewStamp);

    for (const PSysLeadEntry& rEntry : g_kPSysNoted)
    {
        NiParticleSystem* pSystem = rEntry.pSystem;
        if (!pSystem || pSystem->GetAppCulled() || pSystem->GetRefCount() <= 1
            || pSystem->GetLastUpdateTime() != rEntry.fTickTime)
            continue;

        const float fBack = bBackStep ? (rEntry.fStep * fBackFrac) : 0.0f;
        const bool bDoBack = fBack > 1e-6f;
        if (!bDoBack && !abSnapshotForRenderThread)
            continue;

        NiPSysData* pkData = NiSmartPointerCast(NiPSysData, pSystem->GetModelData());
        if (!pkData)
            continue;
        const UInt16 usNum = pkData->GetNumParticles();
        const NiPoint3* pkVerts = pkData->GetVertices();
        NiParticleInfo* pkInfo = pkData->GetParticleInfo();
        if (usNum == 0 || !pkVerts || !pkInfo)
            continue;

        float* const pfLiveRotAngles = pkData->GetRotationAngles();
        const float* const pfRotSpeeds = pkData->GetRotationSpeeds();
        float* const pfLiveSizes = pkData->GetSizes();
        float* const pfLiveRadii = pkData->GetRadii();
        NiColorA* const pkLiveColors = pkData->GetColors();

        bool bNeedPositions = false;
        bool bNeedRotAngles = false;
        bool bCanMeshUpdate = false;
        NiPSysMeshUpdateModifier* pMeshMod = 0;
        NiPSysModifier* apGrowMods[8];
        unsigned int uiGrowCount = 0;
        NiPSysModifier* apColorMods[8];
        unsigned int uiColorCount = 0;
        bool bHasUnbornSubTick = false;

        if (bDoBack)
        {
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
                    if (pfLiveRotAngles && pfRotSpeeds)
                        bNeedRotAngles = true;
                }
                else if (NiObject::IsKindOf(&NiPSysGrowFadeModifier::ms_RTTI, pkMod))
                {
                    if (pfLiveSizes && uiGrowCount < 8u)
                        apGrowMods[uiGrowCount++] = pkMod;
                }
                else if (NiObject::IsKindOf(&NiPSysColorModifier::ms_RTTI, pkMod))
                {
                    NiPSysColorModifier* pkColorMod = (NiPSysColorModifier*)pkMod;
                    if (pkColorMod->GetColorData() && pkLiveColors && uiColorCount < 8u)
                        apColorMods[uiColorCount++] = pkMod;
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

            for (UInt16 us = 0; us < usNum; ++us)
            {
                if (pkInfo[us].m_fAge < fBack)
                {
                    bHasUnbornSubTick = true;
                    break;
                }
            }
        }
        else if (NiObject::IsKindOf(&NiMeshPSysData::ms_RTTI, pkData))
        {
            // Mesh particles draw via snapped NiGeometry child nodes rather than Do_RenderPoints.
            continue;
        }

        const bool bNeedGrow = uiGrowCount > 0;
        const bool bNeedColors = uiColorCount > 0;
        const bool bNeedUnbornHide = bHasUnbornSubTick && (pfLiveSizes != 0 || pfLiveRadii != 0);
        if (!abSnapshotForRenderThread && !bNeedPositions && !bNeedRotAngles && !bNeedGrow && !bNeedColors
            && !bNeedUnbornHide && !bCanMeshUpdate)
            continue;

        if (g_uPSysPoolUsed == g_kPSysPool.size())
            g_kPSysPool.push_back(PSysRenderBuffers());
        const UInt32 uiPoolIdx = static_cast<UInt32>(g_uPSysPoolUsed++);
        PSysRenderBuffers& kBuf = g_kPSysPool[uiPoolIdx];

        // Snapshot all active pkData streams into render-owned pooled buffers so Do_RenderPoints never mixes tick N
        // positions with tick N+1 particle swap-removals while Main runs parallel simulation ticks.
        kBuf.vertices.resize(usNum);
        if (bNeedPositions)
        {
            for (UInt16 us = 0; us < usNum; ++us)
            {
                const float fCurrAge = pkInfo[us].m_fAge;
                const float fMoveBack = fCurrAge < fBack ? fCurrAge : fBack;
                kBuf.vertices[us] = pkVerts[us] - pkInfo[us].m_kVelocity * fMoveBack;
            }
        }
        else
        {
            memcpy(kBuf.vertices.data(), pkVerts, sizeof(NiPoint3) * usNum);
        }

        if (pfLiveRotAngles)
        {
            kBuf.rotAngles.resize(usNum);
            if (bNeedRotAngles)
            {
                for (UInt16 us = 0; us < usNum; ++us)
                {
                    const float fCurrAge = pkInfo[us].m_fAge;
                    const float fMoveBack = fCurrAge < fBack ? fCurrAge : fBack;
                    float fAngle = pfLiveRotAngles[us] - fMoveBack * pfRotSpeeds[us];
                    while (fAngle < 0.0f)
                        fAngle += NI_TWO_PI;
                    while (fAngle > NI_TWO_PI)
                        fAngle -= NI_TWO_PI;
                    kBuf.rotAngles[us] = fAngle;
                }
            }
            else
            {
                memcpy(kBuf.rotAngles.data(), pfLiveRotAngles, sizeof(float) * usNum);
            }
        }

        if (pfLiveRadii)
        {
            kBuf.radii.resize(usNum);
            memcpy(kBuf.radii.data(), pfLiveRadii, sizeof(float) * usNum);
        }

        if (bNeedGrow || bNeedColors)
        {
            kBuf.ages.resize(usNum);
            for (UInt16 us = 0; us < usNum; ++us)
            {
                const float fCurrAge = pkInfo[us].m_fAge;
                kBuf.ages[us] = fCurrAge;
                float fRenderAge = fCurrAge - fBack;
                if (fRenderAge < 0.0f)
                    fRenderAge = 0.0f;
                pkInfo[us].m_fAge = fRenderAge;
            }
            if (bNeedGrow)
            {
                kBuf.origSizes.resize(usNum);
                memcpy(kBuf.origSizes.data(), pfLiveSizes, sizeof(float) * usNum);
            }
            if (bNeedColors)
            {
                kBuf.origColors.resize(usNum);
                memcpy(kBuf.origColors.data(), pkLiveColors, sizeof(NiColorA) * usNum);
            }

            const float fRenderTime = rEntry.fTickTime - fBack;
            for (unsigned int ui = 0; ui < uiGrowCount; ++ui)
                apGrowMods[ui]->Update(fRenderTime, pkData);
            for (unsigned int ui = 0; ui < uiColorCount; ++ui)
                apColorMods[ui]->Update(fRenderTime, pkData);

            if (pfLiveSizes)
            {
                kBuf.sizes.resize(usNum);
                memcpy(kBuf.sizes.data(), pfLiveSizes, sizeof(float) * usNum);
            }
            if (pkLiveColors)
            {
                kBuf.colors.resize(usNum);
                memcpy(kBuf.colors.data(), pkLiveColors, sizeof(NiColorA) * usNum);
            }

            // Restore exact T_n simulation ages/sizes/colors immediately before RenderThreadRelease() wakes Main.
            for (UInt16 us = 0; us < usNum; ++us)
                pkInfo[us].m_fAge = kBuf.ages[us];
            if (bNeedGrow)
                memcpy(pfLiveSizes, kBuf.origSizes.data(), sizeof(float) * usNum);
            if (bNeedColors)
                memcpy(pkLiveColors, kBuf.origColors.data(), sizeof(NiColorA) * usNum);
        }
        else
        {
            if (pfLiveSizes)
            {
                kBuf.sizes.resize(usNum);
                memcpy(kBuf.sizes.data(), pfLiveSizes, sizeof(float) * usNum);
            }
            if (pkLiveColors)
            {
                kBuf.colors.resize(usNum);
                memcpy(kBuf.colors.data(), pkLiveColors, sizeof(NiColorA) * usNum);
            }
        }

        // Hide particles emitted during (t_render, T_n] until t_render reaches their exact sub-tick birth timestamp.
        if (bNeedUnbornHide)
        {
            for (UInt16 us = 0; us < usNum; ++us)
            {
                if (pkInfo[us].m_fAge < fBack)
                {
                    if (pfLiveSizes)
                        kBuf.sizes[us] = 0.0f;
                    else if (pfLiveRadii)
                        kBuf.radii[us] = 0.0f;
                }
            }
        }

        kBuf.view.usCount = usNum;
        kBuf.view.pkVertices = kBuf.vertices.data();
        kBuf.view.pfRotAngles = pfLiveRotAngles ? kBuf.rotAngles.data() : 0;
        kBuf.view.pfSizes = pfLiveSizes ? kBuf.sizes.data() : 0;
        kBuf.view.pfRadii = pfLiveRadii ? kBuf.radii.data() : 0;
        kBuf.view.pkColors = pkLiveColors ? kBuf.colors.data() : 0;

        PSysNoteSlot* const pViewSlots = g_kPSysViewSlots.data();
        UInt32 vs = HashPSysPtr(pSystem) & g_uiPSysViewMask;
        while (pViewSlots[vs].uiStamp == g_uiPSysViewStamp)
            vs = (vs + 1u) & g_uiPSysViewMask;
        pViewSlots[vs].pKey = pSystem;
        pViewSlots[vs].uiIndex = uiPoolIdx;
        pViewSlots[vs].uiStamp = g_uiPSysViewStamp;

        if (bCanMeshUpdate && pMeshMod)
        {
            PSysApplyMeshTransformsFromArrays(
                pkData, usNum, kBuf.view.pkVertices, kBuf.view.pfRotAngles, kBuf.view.pfSizes, kBuf.view.pfRadii);
            pSystem->IncRefCount();
            g_kPSysMeshRestores.push_back({pSystem, usNum});
            m_bMeshesRestored = false;
        }
    }
    g_bPSysLeadActive.store(true, std::memory_order_release);
}

void PSysFrameLead::ScopedLead::RestoreMeshes()
{
    if (m_bMeshesRestored)
        return;
    m_bMeshesRestored = true;
    for (size_t uIdx = g_kPSysMeshRestores.size(); uIdx > 0; --uIdx)
    {
        const PSysMeshRestoreEntry& rMesh = g_kPSysMeshRestores[uIdx - 1];
        NiParticleSystem* pSystem = rMesh.pSystem;
        if (!pSystem)
            continue;
        NiPSysData* pkData = NiSmartPointerCast(NiPSysData, pSystem->GetModelData());
        if (pkData && pkData->GetNumParticles() >= rMesh.usCount && PSysCanUpdateMeshes(pkData, rMesh.usCount))
        {
            PSysApplyMeshTransformsFromArrays(pkData, rMesh.usCount, pkData->GetVertices(),
                pkData->GetRotationAngles(), pkData->GetSizes(), pkData->GetRadii());
        }
        // Defer DecRefCount to Main's PSysFrameLead::Retire() so the render thread never deletes scene objects.
        g_kPSysRetired.push_back(pSystem);
    }
    g_kPSysMeshRestores.clear();
}

PSysFrameLead::ScopedLead::~ScopedLead()
{
    if (!m_bActive)
        return;
    RestoreMeshes();
    g_bPSysLeadActive.store(false, std::memory_order_release);
    g_uPSysPoolUsed = 0;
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
