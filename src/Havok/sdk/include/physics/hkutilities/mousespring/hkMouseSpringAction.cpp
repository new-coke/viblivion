// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkMouseSpringAction.obj).

#include <hkdynamics/entity/hkRigidBody.h>
#include <hkdynamics/motion/rigid/hkRigidMotion.h>
#include <hkmath/basetypes/hkStepInfo.h>
#include <hkmath/linear/hkMatrix3.h>
#include <hkmath/linear/hkRotation.h>
#include <hkutilities/mousespring/hkMouseSpringAction.h>
#ifdef TES4_FPS_UNLOCK
#include <math.h>
#endif

// FUNCTION PC1.2.1 0x008B8970 XB1.2.1 0x827C8178 PC1.2 0x00710D20 PC1.1 0x0076DE40 PC1.0 0x0076E140 XB1.0 ?.
hkMouseSpringAction::hkMouseSpringAction(hkRigidBody* rb)
	: hkUnaryAction(reinterpret_cast<hkEntity*>(rb), 0)
{
	m_springDamping = 0.5f;
	m_springElasticity = 0.3f;
	m_maxRelativeForce = 250.0f;
	m_objectDamping = 0.95f;
	m_positionInRbLocal.setZero4();
	m_mousePositionInWorld.setZero4();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B89C0 XB1.2.1 0x827C8208 PC1.2 0x00710D70 PC1.1 0x0076DE90 PC1.0 0x0076E190 XB1.0 ?.
hkMouseSpringAction::hkMouseSpringAction(const hkVector4& positionInRbLocal, const hkVector4& mousePositionInWorld, hkReal springDamping,
	hkReal springElasticity, hkReal objectDamping, hkRigidBody* rb)
	: hkUnaryAction(reinterpret_cast<hkEntity*>(rb), 0),
	  m_positionInRbLocal(positionInRbLocal), m_mousePositionInWorld(mousePositionInWorld),
	  m_springDamping(springDamping), m_springElasticity(springElasticity), m_objectDamping(objectDamping)
{
	m_maxRelativeForce = 250.0f;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B8A10 XB1.2.1 ? PC1.2 0x00710DC0 PC1.1 0x0076DEE0 PC1.0 0x0076E1E0 XB1.0 ?.
void hkMouseSpringAction::setMousePosition(const hkVector4& mousePositionInWorld)
{
	if (!mousePositionInWorld.equals3(m_mousePositionInWorld))
	{
		hkRigidBody* rb = reinterpret_cast<hkRigidBody*>(m_entity);
		if (rb && rb->getWorld())
		{
			rb->activate();
		}
	}
	m_mousePositionInWorld = mousePositionInWorld;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B8A80 XB1.2.1 0x827C83E8 PC1.2 0x00710E30 PC1.1 0x0076DF50 PC1.0 0x0061BD20 XB1.0 ?.
void hkMouseSpringAction::setMaxRelativeForce(hkReal newMax)
{
	m_maxRelativeForce = newMax;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B8A90 XB1.2.1 0x827C83F0 PC1.2 0x00710E40 PC1.1 0x0076DF60 PC1.0 0x0076E250 XB1.0 ?.
void hkMouseSpringAction::entityRemovedCallback(hkEntity* entity)
{
	hkUnaryAction::entityRemovedCallback(entity);
	m_entity = HK_NULL;
}

// FUNCTION PC1.2.1 0x008B8AB0 XB1.2.1 ? PC1.2 0x0077F1B0 PC1.1 0x00813A40 PC1.0 0x0076E270 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B8AE0 XB1.2.1 0x827C8428 PC1.2 0x00710E60 PC1.1 0x0076DF80 PC1.0 0x0076E2A0 XB1.0 ?.
hkAction* hkMouseSpringAction::clone(const hkArray<hkEntity*>& newEntities, const hkArray<hkPhantom*>& newPhantoms)
{
	if (newEntities.getSize() != 1) return HK_NULL;
	if (newPhantoms.getSize() != 0) return HK_NULL;

	hkMouseSpringAction* ms = new hkMouseSpringAction(reinterpret_cast<hkRigidBody*>(newEntities[0]));
	ms->m_positionInRbLocal = m_positionInRbLocal;
	ms->m_mousePositionInWorld = m_mousePositionInWorld;
	ms->m_springDamping = m_springDamping;
	ms->m_springElasticity = m_springElasticity;
	ms->m_maxRelativeForce = m_maxRelativeForce;
	ms->m_objectDamping = m_objectDamping;
	ms->m_userData = m_userData;
	return ms;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x008B8B60 XB1.2.1 0x827C84F8 PC1.2 0x00710EE0 PC1.1 0x0076E000 PC1.0 0x0076E320 XB1.0 ?.
void hkMouseSpringAction::applyAction(const hkStepInfo& stepInfo)
{
	hkRigidBody* rb = reinterpret_cast<hkRigidBody*>(m_entity);

	hkVector4 positionInWorld;
	positionInWorld.setTransformedPos(rb->getTransform(), m_positionInRbLocal);
	hkVector4 ptDiff;
	ptDiff.setSub4(positionInWorld, m_mousePositionInWorld);

	hkMatrix3 mass;
	{
		hkReal massInv = rb->getRigidMotion()->getMassInv();
		hkVector4 relPos;
		relPos.setSub4(positionInWorld, rb->getCenterOfMassInWorld());
		hkMatrix3 rr;
		rr.setCrossSkewSymmetric(relPos);
		hkMatrix3 invInertia;
		rb->getRigidMotion()->getInertiaInvWorld(invInertia);
		mass.setZero();
		mass(0, 0) = massInv;
		mass(1, 1) = massInv;
		mass(2, 2) = massInv;
		hkMatrix3 tmp;
		tmp.setMul(rr, invInertia);
		hkMatrix3 tmp2;
		tmp2.setMul(tmp, rr);
		mass.sub(tmp2);
	}
	if (mass.invert(1e-7f) != HK_SUCCESS)
	{
		return;
	}

#ifdef TES4_FPS_UNLOCK
	hkReal fObjDamping = m_objectDamping;
	hkReal fSpringElasticity = m_springElasticity;
	hkReal fSpringDamping = m_springDamping;
	const hkReal fRefSpringStep = 1.0f / 60.0f;
	if (stepInfo.m_deltaTime > 0.0f && fRefSpringStep - stepInfo.m_deltaTime > 1e-3f)
	{
		const hkReal fStepRatio = stepInfo.m_deltaTime / fRefSpringStep;
		if (fObjDamping > 0.0f && fObjDamping < 1.0f)
			fObjDamping = powf(fObjDamping, fStepRatio);
		fSpringElasticity *= fStepRatio * fStepRatio;
		if (fSpringDamping > 0.0f && fSpringDamping < 1.0f)
			fSpringDamping = 1.0f - powf(1.0f - fSpringDamping, fStepRatio);
		else
			fSpringDamping *= fStepRatio;
	}
	hkVector4 lv;
	lv.setMul4(fObjDamping, rb->getLinearVelocity());
	rb->activate();
	rb->getRigidMotion()->setLinearVelocity(lv);
	hkVector4 av;
	av.setMul4(fObjDamping, rb->getAngularVelocity());
	rb->activate();
	rb->getRigidMotion()->setAngularVelocity(av);

	hkVector4 ptVel;
	rb->getPointVelocity(positionInWorld, ptVel);

	hkVector4 deltaVelocity;
	deltaVelocity.setMul4(fSpringElasticity * stepInfo.m_invDeltaTime, ptDiff);
	deltaVelocity.addMul4(fSpringDamping, ptVel);
#else
	hkVector4 lv;
	lv.setMul4(m_objectDamping, rb->getLinearVelocity());
	rb->activate();
	rb->getRigidMotion()->setLinearVelocity(lv);
	hkVector4 av;
	av.setMul4(m_objectDamping, rb->getAngularVelocity());
	rb->activate();
	rb->getRigidMotion()->setAngularVelocity(av);

	hkVector4 ptVel;
	rb->getPointVelocity(positionInWorld, ptVel);

	hkVector4 deltaVelocity;
	deltaVelocity.setMul4(m_springElasticity * stepInfo.m_invDeltaTime, ptDiff);
	deltaVelocity.addMul4(m_springDamping, ptVel);
#endif

	hkVector4 impulse;
	impulse.setRotatedDir(reinterpret_cast<const hkRotation&>(mass), deltaVelocity);
	impulse.setNeg4(impulse);

	{
		const hkReal impulseLen2 = impulse.lengthSquared3();
		const hkReal maxImpulse = rb->getRigidMotion()->getMass() * m_maxRelativeForce * stepInfo.m_deltaTime;
		if (impulseLen2 > maxImpulse * maxImpulse)
		{
			impulse.mul4(maxImpulse / hkMath::sqrt(impulseLen2));
		}
	}
	rb->activate();
	rb->getRigidMotion()->applyPointImpulse(impulse, positionInWorld);
}
