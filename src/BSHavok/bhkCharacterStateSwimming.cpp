// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterStateSwimming.cpp).
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCharacterStateSwimming.h"
#include "BSHavok/bhkWorld.h"
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkutilities/charactercontrol/statemachine/util/hkCharacterMovementUtil.h>
#include <math.h>
#include "Types.h"

// FUNCTION PC1.2.1 F0x008CFA50 XB1.2.1 ? PC1.2 F0x007279A0 PC1.1 F0x007A35A0 PC1.0 F0x0071AB30 XB1.0 ?.
// FUNCTION PC1.2.1 0x008CFC60 XB1.2.1 ? PC1.2 0x00727F20 PC1.1 0x007A3AE0 PC1.0 0x007A3C20 XB1.0 ?.
bhkCharacterStateSwimming::bhkCharacterStateSwimming()
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00924E30 XB1.2.1 ? PC1.2 F0x006C07F0 PC1.1 F0x00686C40 PC1.0 F0x007A3C10 XB1.0 ?.
hkCharacterStateType bhkCharacterStateSwimming::getType() const
{
    return HK_CHARACTER_USER_STATE_0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
bool bhkCharacterController::QSupported2() const
{
    return GetFlag(SUPPORT2);
}

// Swimming: steers the velocity in water and applies buoyancy against the world vector.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008CFC70 XB1.2.1 0x827E5BA0 PC1.2 0x00727F30 PC1.1 0x007A3AF0 PC1.0 0x007A3C30 XB1.0 ?.
void bhkCharacterStateSwimming::Update(bhkCharacterController& arInput)
{
    bhkCharacterController* C = &arInput;
    hkCharacterMovementUtil::hkMovementUtilInput muInput;
    hkVector4& rVelocity = C->OutVelocity;
    muInput.m_gain = 1.0f;
    muInput.m_forward = C->ForwardVec;
    muInput.m_up = C->UpVec;
    muInput.m_currentVelocity = rVelocity;
    muInput.m_desiredVelocity.set(C->Direction.getSimdAt(1), C->Direction.getSimdAt(0), C->Direction.getSimdAt(2), 0.0f);
#ifdef TES4_FPS_UNLOCK
    const float fRefSwimStep = 1.0f / 60.0f;
    muInput.m_maxVelocityDelta = (C->StepInfo.m_deltaTime > 0.0f && fRefSwimStep - C->StepInfo.m_deltaTime > 1e-3f)
        ? (100.0f * (C->StepInfo.m_deltaTime / fRefSwimStep))
        : 100.0f;
#else
    muInput.m_maxVelocityDelta = 100.0f;
#endif
    muInput.m_surfaceVelocity = C->m_surfaceVelocity;
    if (C->QSupported())
        muInput.m_surfaceNormal = C->hkSupportNorm;
    else
        muInput.m_surfaceNormal = muInput.m_up;
    hkCharacterMovementUtil::calculateMovement(muInput, rVelocity);

    hkCharacterProxy* pProxy = (hkCharacterProxy*)C->GethkObject();
    const hkVector4& rPosition = pProxy ? pProxy->getPosition() : hkVector4::getZero();
    float fswimFloatPos = (float)rPosition.getSimdAt(2) - C->RotCenter(2);
    if (C->fSwimFloatHeight >= 0.5f)
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        fswimFloatPos = C->fActorHeight * C->fSwimFloatHeight * 0.5f + fswimFloatPos;
#else
        fswimFloatPos = C->fActorHeight * 0.5 * C->fSwimFloatHeight + fswimFloatPos;
#endif
    C->GethkWorld()->markForRead();
    hkVector4 kGravity = C->GethkWorld()->getGravity();
    C->GethkWorld()->unmarkForRead();

    hkSimdReal fFactor;
    bool bApply = true;
    if (fswimFloatPos > C->fWaterHeight)
    {
        C->SetCanJump(true);
        if (C->eWantState == HK_CHARACTER_JUMPING)
        {
            C->UpdateState();
            bApply = false;
        }
        else
        {
            if ((float)rVelocity.getSimdAt(2) > 0.0f)
                C->OutVelocity(2) = 0.0f;
#ifdef TES4_FPS_UNLOCK
            // calculateMovement (m_gain=1) and the >0 surface clamp reset OutVelocity(2) each frame;
            // scaling gravity by dt above fWaterHeight slows surface settle/swim clamp speed by FPS/60.
            fFactor = (C->StepInfo.m_deltaTime > 0.0f && fRefSwimStep - C->StepInfo.m_deltaTime > 1e-3f)
                ? fRefSwimStep
                : C->StepInfo.m_deltaTime;
#else
            fFactor = C->StepInfo.m_deltaTime;
#endif
        }
    }
    else if (C->fSwimFloatHeight < 0.5f)
    {
        bApply = false;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        if (C->fWaterHeight - 5.0f < fswimFloatPos)
#else
        if (C->fWaterHeight - 5.0 < fswimFloatPos)
#endif
            C->SetCanJump(true);
        bool bSurfaced = C->QCanJump();
        if (C->eWantState == HK_CHARACTER_JUMPING && bSurfaced)
        {
            C->UpdateState();
        }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        else if (C->fWaterHeight - 1.4287673234939575f > fswimFloatPos)
#else
        else if (C->fWaterHeight - 1.4287673234939575 > fswimFloatPos)
#endif
        {
            hkReal fAlong;
            _mm_store_ss(&fAlong, C->UpVec.dot3(rVelocity).getQuad());
            C->OutVelocity.addMul4(-fAlong, C->UpVec);
            C->OutVelocity.addMul4(C->UpVec.dot3(muInput.m_currentVelocity), C->UpVec);
            rVelocity.addMul4(-C->StepInfo.m_deltaTime, C->GethkWorld()->getGravity());
        }
    }
    else
    {
        bApply = false;
        if (C->fGravity != 1.0f)
        {
            bool bSupport = C->QSupported();
            bool bSupport2 = C->QSupported2();
            if (!bSupport && !bSupport2)
            {
                bApply = true;
                fFactor = 0.0166f;
            }
        }
    }
    if (bApply)
    {
        hkVector4 gravity = kGravity;
        gravity.mul4(C->fGravity);
        gravity.mul4(fFactor);
        rVelocity.add4(gravity);
    }
    C->ApplyVelocityMod();
    if (C->eWantState == HK_CHARACTER_ON_GROUND)
        C->UpdateState();
}
