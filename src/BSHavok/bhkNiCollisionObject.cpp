// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkNiCollisionObject.cpp).
#include "BSHavok/bhkAabbPhantom.h"
#include "BSHavok/bhkAngularDashpotAction.h"
#include "BSHavok/bhkBallAndSocketConstraint.h"
#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkBoxShape.h"
#include "BSHavok/bhkBreakableConstraint.h"
#include "BSHavok/bhkBvTreeShape.h"
#include "BSHavok/bhkCachingShapePhantom.h"
#include "BSHavok/bhkCapsuleShape.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkConvexSweepShape.h"
#include "BSHavok/bhkConvexTransformShape.h"
#include "BSHavok/bhkConvexVerticesShape.h"
#include "BSHavok/bhkCylinderShape.h"
#include "BSHavok/bhkDashpotAction.h"
#include "BSHavok/bhkExtraData.h"
#include "BSHavok/bhkFixedConstraint.h"
#include "BSHavok/bhkHingeConstraint.h"
#include "BSHavok/bhkLimitedHingeConstraint.h"
#include "BSHavok/bhkListShape.h"
#include "BSHavok/bhkMalleableConstraint.h"
#include "BSHavok/bhkMemory.h"
#include "BSHavok/bhkMoppBvTreeShape.h"
#include "BSHavok/bhkMotorAction.h"
#include "BSHavok/bhkMouseSpringAction.h"
#include "BSHavok/bhkMultiSphereShape.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkNiTriStripsShape.h"
#include "BSHavok/bhkPackedNiTriStripsShape.h"
#include "BSHavok/bhkPCollisionObject.h"
#include "BSHavok/bhkPlaneShape.h"
#include "BSHavok/bhkPrismaticConstraint.h"
#include "BSHavok/bhkRagdollConstraint.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkRigidBodyT.h"
#include "BSHavok/bhkSimpleShapePhantom.h"
#include "BSHavok/bhkSPCollisionObject.h"
#include "BSHavok/bhkSphereShape.h"
#include "BSHavok/bhkSpringAction.h"
#include "BSHavok/bhkStiffSpringConstraint.h"
#include "BSHavok/bhkTransformShape.h"
#include "BSHavok/bhkTriangleShape.h"
#include "BSHavok/bhkTriSampledHeightFieldBvTreeShape.h"
#include "BSHavok/bhkWheelConstraint.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/hkPackedNiTriStripsShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCollisionObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStream.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiCriticalSection.h"
#include <hkbase/basesystem/hkbaseSystem.h>
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/agent/hkCdBody.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/shape/hkShape.h>
#include <hkdynamics/common/hkProperty.h>
#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/hkMotion.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <intrin.h>
#include <math.h>
#include <stdio.h>
#include "BSHavok/bhkShape.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShared/BSWindModifier.h"
#include "BSShared/BSXFlags.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include <hkbase/memory/hkMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <malloc.h>
#include <mbstring.h>
#include <new>
#include "BSHavok/bhkRefObject.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdarg.h>
#include <stdexcept>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

// GLOBAL PC1.2.1 0x00BA7A84 XB1.2.1 ? PC1.2 0x00B9C484 PC1.1 0x00B62404 PC1.0 0x00B48784 XB1.0 ?. Name src: OR PDB
void (*bhkNiCollisionObject::pDebugDispFunc)(NiAVObject*);

// GLOBAL PC1.2.1 0x00BA7A88 XB1.2.1 ? PC1.2 0x00B9C488 PC1.1 0x00B62408 PC1.0 0x00B48788 XB1.0 ?. Name src: OR PDB
void (*bhkNiCollisionObject::pTransChangeFunc)(bhkNiCollisionObject* apObject, UInt32 auiChanges);

// Update mode of the Havok scene sync.
// GLOBAL PC1.2.1 0x00BA7A8C XB1.2.1 0x82AEBF8C PC1.2 0x00B9C48C PC1.1 0x00B6240C PC1.0 0x00B4878C XB1.0 ?. Name src: OR PDB
bhkNiCollisionObject::SYNCMODE bhkNiCollisionObject::eSyncMode;


// GLOBAL PC1.2.1 0x00BA7A80 XB1.2.1 ? PC1.2 0x00B9C480 PC1.1 0x00B62400 PC1.0 0x00B48780 XB1.0 ?. Name src: OR PDB
SInt32 bhkNiCollisionObject::iCount;

// FUNCTION PC1.2.1 0x00897600 XB1.2.1 0x827A05E0 PC1.2 0x006EFA50 PC1.1 0x00720130 PC1.0 0x00719080 XB1.0 ?.
bhkNiCollisionObject::bhkNiCollisionObject()
{
    ++iCount;
    m_uFlags = 0x41;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x00897640 XB1.2.1 0x827A0650 PC1.2 0x006EFA90 PC1.1 0x00720170 PC1.0 0x007190C0 XB1.0 ?.
bhkNiCollisionObject::bhkNiCollisionObject(NiAVObject* apObject)
    : NiCollisionObject(apObject)
{
    ++iCount;
    m_uFlags = 0x41;
}

// INIT PC1.2.1 0x00A12100 XB1.2.1 ? PC1.2 0x00A00280 PC1.1 0x009DC0F0 PC1.0 0x009CAA90 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7B80 XB1.2.1 0x82AEBF94 PC1.2 0x00B9C580 PC1.1 0x00B62500 PC1.0 0x00B48880 XB1.0 ?. Name src: Gamebryo 1.2.2.6
NiImplementRTTI(bhkNiCollisionObject, NiCollisionObject);

// GLOBAL PC1.2.1 0x00BA7A90 XB1.2.1 ? PC1.2 0x00B9C490 PC1.1 0x00B62410 PC1.0 0x00B48790 XB1.0 ?. Name src: OR PDB
bool bhkNiCollisionObject::bAlwaysReportTransform;

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00897B90 XB1.2.1 0x827A0C20 PC1.2 0x006EFFE0 PC1.1 0x00720700 PC1.0 0x00719650 XB1.0 ?.
void bhkNiCollisionObject::LoadBinary(NiStream& arStream)
{
    NiCollisionObject::LoadBinary(arStream);
    NiStreamLoadBinary(arStream, m_uFlags);
    arStream.ReadLinkID();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00563A00 XB1.2.1 0x8239E7F8 PC1.2 0x006CEA60 PC1.1 0x006B43A0 PC1.0 0x006B4210 XB1.0 ?.
NiPoint3 bhkNiCollisionObject::GetVelocity()
{
    return NiPoint3::ZERO;
}

// INIT PC1.2.1 0x00A12120 XB1.2.1 ? PC1.2 0x00A002A0 PC1.1 0x009DC110 PC1.0 0x009CAAB0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00BA7B00 XB1.2.1 0x82AEC000 PC1.2 0x00B9C500 PC1.1 0x00B62480 PC1.0 0x00B48800 XB1.0 ?. Name src: OR PDB
NiCriticalSection bhkNiCollisionObject::KeyframeCrit;

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00898210 XB1.2.1 0x827A0D00 PC1.2 0x006F0660 PC1.1 0x00720D60 PC1.0 0x00719CB0 XB1.0 ?.
void bhkNiCollisionObject::AddViewerStrings(NiViewerStringsArray* apStrings)
{
    NiCollisionObject::AddViewerStrings(apStrings);
    apStrings->Add(NiGetViewerString(ms_RTTI.GetName()));
    char pstr[32];
    sprintf(pstr, "0x%8X", spWorldObject);
    apStrings->Add(NiGetViewerString("bhkWorldObject", pstr));
    apStrings->Add(NiGetViewerString("bActive", GetBit(ACTIVE_POS)));
    apStrings->Add(NiGetViewerString("bReset", GetBit(RESET_POS)));
    apStrings->Add(NiGetViewerString("bNotify", GetBit(NOTIFY_POS)));
    apStrings->Add(NiGetViewerString("bSetLocal", GetBit(SETLOCAL_POS)));
    apStrings->Add(NiGetViewerString("bKeyframe", QKeyframe()));
    apStrings->Add(NiGetViewerString("bFaceDown", IsFaceDown()));
}

// Flags the collision objects of a tree (bit 0x40), recursing into children when asked.
// Likely bhkNiCollisionObject::SynchronizeRec.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00897A20 XB1.2.1 0x827A09B0 PC1.2 0x006EFE70 PC1.1 0x00720590 PC1.0 0x007194E0 XB1.0 ?.
void bhkNiCollisionObject::ResetSim(NiAVObject* apObject, bool abRecurse)
{
    if (!apObject)
        return;
    bhkNiCollisionObject* pcon = bhkNiCollisionObject::GetbhkNiCollisionObject(apObject);
    if (pcon)
        pcon->m_uFlags |= 0x40;
    if ((UInt8)abRecurse)
    {
        NiNode* pnode = apObject->IsNode();
        if (pnode)
        {
            for (UInt32 i = pnode->GetArrayCount(); i; )
            {
                --i;
                bhkNiCollisionObject::ResetSim((NiNode*)pnode->GetAt(i), 1);
            }
        }
    }
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool bhkNiCollisionObject::IsFaceDown()
{
    bool bfaceDown = false;
    NiAVObject* pav = GetTargetObject();
    if (pav)
    {
        bfaceDown = pav->GetWorldTransform().m_Rotate.m_pEntry[2][0] < 0.0f;
    }
    return bfaceDown;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00897A90 XB1.2.1 0x827A0A78 PC1.2 0x006EFEE0 PC1.1 0x00720600 PC1.0 0x00719550 XB1.0 ?.
void bhkNiCollisionObject::EnableCollision(NiAVObject* apObject, bool abEnable)
{
    bhkNiCollisionObject* pco = GetbhkNiCollisionObject(apObject);
    bhkWorldObject* prb = pco ? pco->GetWorldObject() : 0;
    if (prb)
        prb->EnableCollision(abEnable);
}

// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00897AC0 XB1.2.1 0x827A0AE8 PC1.2 0x006EFF10 PC1.1 0x00720630 PC1.0 0x00719580 XB1.0 ?.
bool bhkNiCollisionObject::QKeyframe()
{
    bool bres = true;
    bhkWorldObject* pwo = spWorldObject;
    hkRigidBody* pbody = pwo ? hkGetRigidBody(pwo->GetCollidable()) : 0;
    if (pbody)
        bres = pbody->m_motion->getType() >= 6;
    return bres;
}

// Update mode of the Havok scene sync.

// FUNCTION PC1.2.1 0x00897B00 XB1.2.1 0x827A0B78 PC1.2 0x006EFF50 PC1.1 0x00720670 PC1.0 0x007195C0 XB1.0 ?.
bhkNiCollisionObject::~bhkNiCollisionObject()
{
    --iCount;
    SetWorldObject(0);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00897670 XB1.2.1 0x827A06B0 PC1.2 0x006EFAC0 PC1.1 0x007201A0 PC1.0 0x007190F0 XB1.0 ?.
void bhkNiCollisionObject::SetWorldObject(bhkWorldObject* apWorldObject)
{
    if (spWorldObject.m_pObject == apWorldObject)
        return;
    if (spWorldObject.m_pObject)
        spWorldObject.m_pObject->RemoveProperty((unsigned int)(uintptr_t)&ms_RTTI);
    spWorldObject = apWorldObject;
    if (spWorldObject.m_pObject)
    {
        hkPropertyValue kValue((void*)this);
        spWorldObject.m_pObject->AddProperty((unsigned int)(uintptr_t)&ms_RTTI, kValue);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00897510 XB1.2.1 0x827A02C0 PC1.2 0x006EF960 PC1.1 0x00720040 PC1.0 0x00718F90 XB1.0 ?.
void bhkNiCollisionObject::UpdateWorldData()
{
    if (bhkNiCollisionObject::eSyncMode == bhkNiCollisionObject::SYNC_NONE)
        return;
    bool bPending = (m_uFlags >> 6) & 1;
    if (bPending)
    {
        if (bhkNiCollisionObject::eSyncMode == bhkNiCollisionObject::SYNC_FROMHAVOK)
            return;
        ClearVelocities();
        NitohkTransform();
        m_uFlags &= 0xFFBF;
    }
    else if (QActive())
    {
        if (QKeyframe())
        {
            if (bhkNiCollisionObject::eSyncMode == bhkNiCollisionObject::SYNC_FROMHAVOK)
                return;
            NitohkTransform();
        }
        else
        {
            if (bhkNiCollisionObject::eSyncMode == bhkNiCollisionObject::SYNC_TOHAVOK)
                return;
            hktoNiTransform();
        }
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008976D0 XB1.2.1 0x827A0740 PC1.2 0x006EFB20 PC1.1 0x00720230 PC1.0 0x00719180 XB1.0 ?.
void bhkNiCollisionObject::CopyMembers(bhkNiCollisionObject* apDest, NiCloningProcess& arCloneData)
{
    NiCollisionObject::CopyMembers(apDest, arCloneData);
    apDest->m_uFlags = m_uFlags;
#ifdef VIBLIVION
    bhkSerializable::CloneCrit.Lock();
#endif
    NiPointer<bhkWorldObject> spmyObject = spWorldObject;
    if (spmyObject)
    {
        NiPointer<bhkWorldObject> spcopyObject;
        NiObject* pc;
        if (arCloneData.m_pkCloneMap->GetAt(spmyObject, pc))
            spcopyObject = (bhkWorldObject*)pc;
        else
            spcopyObject = (bhkWorldObject*)spmyObject->CreateClone(arCloneData);
        apDest->SetWorldObject(spcopyObject);
        spcopyObject = 0;
        spmyObject = 0;
    }
#ifdef VIBLIVION
    bhkSerializable::CloneCrit.Unlock();
#endif
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00897810 XB1.2.1 0x827A08A8 PC1.2 0x006EFC60 PC1.1 0x00720360 PC1.0 0x007192B0 XB1.0 ?.
void bhkNiCollisionObject::LinkObject(NiStream& arStream)
{
    NiCollisionObject::LinkObject(arStream);
    NiAVObject* apObject = GetTargetObject();
    if (apObject)
    {
        apObject->SetSelectiveUpdate(true);
        apObject->SetSelectiveUpdateTransforms(true);
        apObject->SetSelectiveUpdateRigid(false);
    }
    bhkWorldObject* pbody = (bhkWorldObject*)arStream.GetObjectFromLinkID();
    SetWorldObject(pbody);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00897850 XB1.2.1 0x827A03B0 PC1.2 0x006EFCA0 PC1.1 0x007203B0 PC1.0 0x00719300 XB1.0 ?.
bool bhkNiCollisionObject::RegisterStreamables(NiStream& arStream)
{
    if (spWorldObject)
        spWorldObject->RegisterStreamables(arStream);
    return NiCollisionObject::RegisterStreamables(arStream);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00897BD0 XB1.2.1 0x827A0C88 PC1.2 0x006F0020 PC1.1 0x00720740 PC1.0 0x00719690 XB1.0 ?.
void bhkNiCollisionObject::SaveBinary(NiStream& arStream)
{
    NiCollisionObject::SaveBinary(arStream);
    NiStreamSaveBinary(arStream, m_uFlags);
    arStream.SaveLinkID(spWorldObject);
}

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x00897880 XB1.2.1 0x827A0918 PC1.2 0x006EFCD0 PC1.1 0x007203E0 PC1.0 0x00719330 XB1.0 ?.
bool bhkNiCollisionObject::IsEqual(NiObject* apObject)
{
    bool bres = NiCollisionObject::IsEqual(apObject);
    if (bres)
    {
        bhkNiCollisionObject* pOther = (bhkNiCollisionObject*)apObject;
        bres = spWorldObject ? spWorldObject->IsEqual(pOther->spWorldObject) : pOther->spWorldObject == 0;
        bres &= pOther->m_uFlags == m_uFlags;
    }
    return bres;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008978D0 XB1.2.1 0x827A0FB8 PC1.2 0x006EFD20 PC1.1 0x00720430 PC1.0 0x00719380 XB1.0 ?.
void bhkNiCollisionObject::SetTransform(NiTransform& arTrans)
{
    NiAVObject* pobj = GetTargetObject();
    if (!pobj)
        return;
    NiNode* pparent = pobj->GetParent();
    if (((m_uFlags & 0x8) ? true : false))
    {
        NiTransform lt;
        if (pparent)
        {
            NiTransform ptrans;
            pparent->GetWorldTransform().Invert(ptrans);
            lt = ptrans * arTrans;
        }
        else
            lt = arTrans;
        pobj->SetRotate(lt.m_Rotate);
        pobj->SetTranslate(lt.m_Translate);
    }
    UInt32 etf = 0;
    if (bhkNiCollisionObject::bAlwaysReportTransform)
        etf = 3;
    else
    {
        if (!CloseTo(pobj->GetWorldTransform().m_Rotate, arTrans.m_Rotate, 0.001f))
            etf = 2;
        if (!CloseTo(pobj->GetWorldTransform().m_Translate, arTrans.m_Translate, 0.01f))
            etf |= 1;
    }
    if (etf)
    {
        pobj->SetWorldRotate(arTrans.m_Rotate);
        pobj->SetWorldTranslate(arTrans.m_Translate);
        if (bhkNiCollisionObject::pTransChangeFunc && (((m_uFlags & 0x4) ? true : false)))
            bhkNiCollisionObject::pTransChangeFunc(this, etf);
    }
}

// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 F0x00532DD0 XB1.2.1 ? PC1.2 F0x00563990 PC1.1 F0x00720D40 PC1.0 0x00719C90 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x00897C20 XB1.2.1 0x827A1150 PC1.2 0x006F0070 PC1.1 0x00720780 PC1.0 0x007196D0 XB1.0 ?.
void bhkNiCollisionObject::SetDebugDisplay(bool abTF)
{
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A27B10 XB1.2.1 ? PC1.2 0x00A265E0 PC1.1 0x009FA7F0 PC1.0 0x009E9150 XB1.0 ?.
    // GLOBAL PC1.2.1 0x00BA7B94 XB1.2.1 ? PC1.2 0x00B9C594 PC1.1 0x00B62514 PC1.0 0x00B48894 XB1.0 ? `bhkNiCollisionObject::SetDebugDisplay'::`2'::spVertPropS. Name src: OR PDB
    static NiPointer<NiVertexColorProperty> spVertPropS;
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A27AE0 XB1.2.1 ? PC1.2 0x00A265B0 PC1.1 0x009FA7C0 PC1.0 0x009E9120 XB1.0 ?.
    // GLOBAL PC1.2.1 0x00BA7B90 XB1.2.1 ? PC1.2 0x00B9C590 PC1.1 0x00B62510 PC1.0 0x00B48890 XB1.0 ? `bhkNiCollisionObject::SetDebugDisplay'::`2'::spZPropS. Name src: OR PDB
    static NiPointer<NiZBufferProperty> spZPropS;
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A27AB0 XB1.2.1 ? PC1.2 0x00A26580 PC1.1 0x009FA790 PC1.0 0x009E90F0 XB1.0 ?.
    // GLOBAL PC1.2.1 0x00BA7B8C XB1.2.1 ? PC1.2 0x00B9C58C PC1.1 0x00B6250C PC1.0 0x00B4888C XB1.0 ? `bhkNiCollisionObject::SetDebugDisplay'::`2'::spMatPropS. Name src: OR PDB
    static NiPointer<NiMaterialProperty> spMatPropS;
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A27A80 XB1.2.1 ? PC1.2 0x00A26550 PC1.1 0x009FA760 PC1.0 0x009E90C0 XB1.0 ?.
    // GLOBAL PC1.2.1 0x00BA7B88 XB1.2.1 ? PC1.2 0x00B9C588 PC1.1 0x00B62508 PC1.0 0x00B48888 XB1.0 ? `bhkNiCollisionObject::SetDebugDisplay'::`2'::spWireframePropS. Name src: OR PDB
    static NiPointer<NiWireframeProperty> spWireframePropS;
    if (abTF)
    {
        if (QDebugDisplay())
            return;
        bhkWorldObject* pb = GetWorldObject();
        if (!pb)
            return;
        if (pb->GetCollisionFilter().GetLayer() == L_GROUND)
            return;
        NiAVObject* ptarget = GetTargetObject();
        NiNode* pparent = ptarget ? ptarget->IsNode() : 0;
        if (!pparent)
            pparent = ptarget->GetParent();
        NiNode* proot = new NiNode(0);
        proot->SetName("bhkColDisp");
        if (pparent)
        {
            proot->SetScale(1.0f / pparent->GetWorldScale());
            pparent->AttachChild(proot, true);
            proot->Update(0.0f, true);
        }
        NiNode* pShape = (NiNode*)pb->CreateDisplayGeometry(proot);
        NiPointer<NiNode> spShape = pShape;
        if (spShape)
        {
            if (pparent)
            {
                if (spVertPropS == 0)
                {
                    spVertPropS = new NiVertexColorProperty;
                    spVertPropS->SetSourceMode(NiVertexColorProperty::SOURCE_IGNORE);
                    spVertPropS->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
                }
                if (spZPropS == 0)
                {
                    spZPropS = new NiZBufferProperty;
                    spZPropS->SetZBufferTest(true);
                    spZPropS->SetZBufferWrite(true);
                }
                if (!spShape->GetProperty(NiProperty::MATERIAL))
                {
                    if (spMatPropS == 0)
                    {
                        spMatPropS = new NiMaterialProperty;
                        spMatPropS->SetAmbientColor(NiColor::WHITE);
                        spMatPropS->SetDiffuseColor(NiColor::WHITE);
                        spMatPropS->SetEmissiveColor(NiColor::WHITE);
                    }
                    spShape->AttachProperty(spMatPropS);
                }
                if (spWireframePropS == 0)
                {
                    spWireframePropS = new NiWireframeProperty;
                    spWireframePropS->SetWireframe(true);
                }
                spShape->AttachProperty(spVertPropS);
                spShape->AttachProperty(spZPropS);
                spShape->AttachProperty(spWireframePropS);
                spShape->UpdateProperties();
                spShape->UpdateEffects();
                spShape->Update(0.0f, false);
            }
            if (bhkNiCollisionObject::pDebugDispFunc)
                bhkNiCollisionObject::pDebugDispFunc(spShape);
        }
        else
        {
            if (pparent && proot)
                pparent->DetachChild(proot);
        }
        m_uFlags |= 0x10;
    }
    else if (QDebugDisplay())
    {
        // A non-node target removes the displays from its parent.
        NiAVObject* ptarget = GetTargetObject();
        NiNode* pparent = ptarget ? ptarget->IsNode() : 0;
        if (!pparent)
            pparent = ptarget->GetParent();
        if (pparent)
        {
            UInt32 ichildren = pparent->GetArrayCount();
            UInt32 I = 0;
            while (I < ichildren)
            {
                NiAVObject* pav = pparent->GetAt(I);
                // Only the child itself is compared (no recursion into nodes).
                NiAVObject* pDisplay = pav ? pav->NiAVObject::GetObjectByName("bhkColDisp") : 0;
                if (pDisplay)
                {
                    pparent->DetachChild(pDisplay);
                    // The shared display properties are dropped once no other display uses them.
                    if (spVertPropS && spVertPropS->GetRefCount() == 1)
                        spVertPropS = 0;
                    if (spZPropS && spZPropS->GetRefCount() == 1)
                        spZPropS = 0;
                    if (spMatPropS && spMatPropS->GetRefCount() == 1)
                        spMatPropS = 0;
                    if (spWireframePropS && spWireframePropS->GetRefCount() == 1)
                        spWireframePropS = 0;
                }
                I++;
            }
        }
        m_uFlags &= 0xFFEF;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00A27A70 XB1.2.1 ? PC1.2 0x00A26540 PC1.1 0x009FA750 PC1.0 0x009E90B0 XB1.0 ?.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00897490 XB1.2.1 ? PC1.2 0x006EF8E0 PC1.1 0x0071FFB0 PC1.0 0x00718F00 XB1.0 ?.
bool CloseTo(const NiMatrix3& arA, const NiMatrix3& arB, float afTolerance)
{
    for (UInt32 i = 0; i < 3; i++)
    {
        NiPoint3 kA;
        NiPoint3 kB;
        arA.GetRow(i, kA);
        arB.GetRow(i, kB);
        if (!CloseTo(kA, kB, afTolerance))
            return false;
    }
    return true;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
void bhkNiCollisionObject::RecreateWorldData()
{
}

// Bone orientation tests used by the facing conditions. Names unknown.
// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00897580 XB1.2.1 0x827A0410 PC1.2 0x006EF9D0 PC1.1 0x007200B0 PC1.0 0x00719000 XB1.0 ?.
bool bhkNiCollisionObject::GetFaceUp(NiAVObject* apRoot, const char* apName)
{
    bool bfaceUp = false;
    if (apRoot)
    {
        NiAVObject* pav = 0;
        if (apName)
            pav = apRoot->GetObjectByName((const char*)apName);
        if (!pav)
            pav = apRoot;
        bfaceUp = pav->GetWorldTransform().m_Rotate.GetEntry(2, 1) > 0.0f;
    }
    return bfaceUp;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x008975C0 XB1.2.1 0x827A0490 PC1.2 0x006EFA10 PC1.1 0x007200F0 PC1.0 0x00719040 XB1.0 ?.
bool bhkNiCollisionObject::GetLeftUp(NiAVObject* apRoot, const char* apName)
{
    bool bleftUp = false;
    if (apRoot)
    {
        NiAVObject* pav = 0;
        if (apName)
            pav = apRoot->GetObjectByName((const char*)apName);
        if (!pav)
            pav = apRoot;
        bleftUp = pav->GetWorldTransform().m_Rotate.GetEntry(2, 2) > 0.0f;
    }
    return bleftUp;
}
