// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterStateProjectile.cpp).
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCharacterStateProjectile.h"
#ifdef TES4_FPS_UNLOCK
#include <math.h>
#endif
#include <hkdynamics/world/hkWorld.h>
#include <hkutilities/charactercontrol/statemachine/util/hkCharacterMovementUtil.h>
#include "Types.h"

// FUNCTION PC1.2.1 F0x008CFA50 XB1.2.1 ? PC1.2 F0x007279A0 PC1.1 F0x007A35A0 PC1.0 F0x0071AB30 XB1.0 ?.
// FUNCTION PC1.2.1 0x008CF3A0 XB1.2.1 ? PC1.2 0x00727670 PC1.1 0x007A32A0 PC1.0 0x007A3400 XB1.0 ?.
bhkCharacterStateProjectile::bhkCharacterStateProjectile()
{
}

// Components of a vector read through the SSE register, as the retail code does.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float VecX(const hkVector4& arVector)
{
    float fValue;
    _mm_store_ss(&fValue, arVector.getQuad());
    return fValue;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float VecY(const hkVector4& arVector)
{
    float fValue;
    _mm_store_ss(&fValue, _mm_shuffle_ps(arVector.getQuad(), arVector.getQuad(), _MM_SHUFFLE(1, 1, 1, 1)));
    return fValue;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline float VecZ(const hkVector4& arVector)
{
    float fValue;
    _mm_store_ss(&fValue, _mm_shuffle_ps(arVector.getQuad(), arVector.getQuad(), _MM_SHUFFLE(2, 2, 2, 2)));
    return fValue;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x007AFE90 XB1.2.1 ? PC1.2 F0x007BEA10 PC1.1 F0x00417FB0 PC1.0 F0x00803500 XB1.0 ?.
hkCharacterStateType bhkCharacterStateProjectile::getType() const
{
    return HK_CHARACTER_USER_STATE_1;
}

// Projectile: steers the character velocity toward the requested one (reset from rest when the velocity is the
// "unset" marker). Otherwise it then keeps the velocity along the up axis as it was before steering, scales the
// velocity and adds the scaled gravity while above the target height.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008CF3B0 XB1.2.1 0x827E52E8 PC1.2 0x00727680 PC1.1 0x007A32B0 PC1.0 0x007A3410 XB1.0 ?.
void bhkCharacterStateProjectile::Update(bhkCharacterController& arInput)
{
    hkCharacterMovementUtil::hkMovementUtilInput muInput;
    hkVector4& rVelocity = arInput.OutVelocity;
    float fVelocityX = VecX(rVelocity);
    muInput.m_forward = arInput.ForwardVec;
    muInput.m_up = arInput.UpVec;
    muInput.m_surfaceNormal = arInput.UpVec;
    if (fVelocityX < -100000000.0f)
    {
        rVelocity(0) = 0.0f;
        muInput.m_currentVelocity = rVelocity;
        muInput.m_gain = 1.0f;
        muInput.m_desiredVelocity.set(VecY(arInput.Direction), VecX(arInput.Direction), VecZ(arInput.Direction), 0.0f);
        muInput.m_maxVelocityDelta = 100000.0f;
        muInput.m_surfaceVelocity = arInput.m_surfaceVelocity;
        hkCharacterMovementUtil::calculateMovement(muInput, rVelocity);
    }
    else
    {
        muInput.m_currentVelocity = arInput.OutVelocity;
#ifdef TES4_FPS_UNLOCK
        float fGain = arInput.fAcrobatics;
        const float fRefStep = 1.0f / 60.0f;
        if (arInput.StepInfo.m_deltaTime > 0.0f && fRefStep - arInput.StepInfo.m_deltaTime > 1e-3f
            && fGain > 0.0f && fGain < 1.0f)
        {
            fGain = 1.0f - powf(1.0f - fGain, arInput.StepInfo.m_deltaTime / fRefStep);
        }
        muInput.m_gain = fGain;
#else
        muInput.m_gain = arInput.fAcrobatics;
#endif
        muInput.m_desiredVelocity.set(VecY(arInput.Direction), VecX(arInput.Direction), VecZ(arInput.Direction), 0.0f);
        muInput.m_maxVelocityDelta = 100000.0f;
        muInput.m_surfaceVelocity = arInput.m_surfaceVelocity;
        hkCharacterMovementUtil::calculateMovement(muInput, arInput.OutVelocity);
        const hkVector4& rUp = arInput.UpVec;
        hkVector4 kRemove;
        hkReal fDot;
        _mm_store_ss(&fDot, rUp.dot3(arInput.OutVelocity).getQuad());
        kRemove.setMul4(-fDot, rUp);
        arInput.OutVelocity.add4(kRemove);
        const hkVector4& rUp2 = arInput.UpVec;
        kRemove.setMul4(rUp2.dot3(muInput.m_currentVelocity), rUp2);
        arInput.OutVelocity.add4(kRemove);
        arInput.OutVelocity.mul4(arInput.fFallTime);
        hkVector4 position;
        arInput.GetPosition(position);
        if (VecZ(position) > arInput.fWaterHeight)
        {
            arInput.GethkWorld()->markForRead();
            hkVector4 gravity = arInput.GethkWorld()->getGravity();
            arInput.GethkWorld()->unmarkForRead();
            gravity.mul4(arInput.fGravity);
            gravity.mul4(arInput.StepInfo.m_deltaTime);
            arInput.OutVelocity.add4(gravity);
        }
    }
    if (arInput.eWantState != HK_CHARACTER_MAX_STATE_ID)
        arInput.UpdateState();
}
