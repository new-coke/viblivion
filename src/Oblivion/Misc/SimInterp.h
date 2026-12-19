#ifndef OBLIVION_MISC_SIMINTERP_H
#define OBLIVION_MISC_SIMINTERP_H

#ifdef VIBLIVION

#include "BSHavok/bhkBlendCollisionObject.h"
#include "BSHavok/bhkBlendCollisionObjectAddRotation.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkConvert.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkUtilFunctions.h"
#include "BSHavok/bhkWorld.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiMultiTargetTransformController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiBound.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiQuaternion.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTimeController.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTransform.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiParticleSystem.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/AI/ProcessLists.h"
#include "Oblivion/Interface/Interface.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Magic/MagicBoltProjectile.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicModelHitEffect.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicShaderHitEffect.h"
#include "Oblivion/Misc/Main.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/controls.h"
#include "TESShared/FaceGen/BSFaceGenNiNode.h"
#include "TESShared/GridCell.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/TES.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TempEffects/BSTempEffectParticle.h"
#include <float.h>
#include <hkcollide/agent/hkCollidable.h>
#include <hkcollide/agent/hkLinearCastCollisionInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkcollide/dispatch/hkCollisionDispatcher.h>
#include <hkcollide/filter/hkCollisionFilter.h>
#include <hkcollide/shape/Sphere/hkSphereShape.h>
#include <hkdynamics/world/hkWorldObject.h>
#include <hkinternal/collide/broadphase/hkBroadPhase.h>
#include <hkinternal/collide/broadphase/hkBroadPhaseHandlePair.h>
#include <hkmath/basetypes/hkAabb.h>
#include <hkmath/hkMath.h>
#include <math.h>
#include <string.h>
#include <utility>
#include <vector>

extern SettingT<GameSettingCollection> fVanityModeWheelMin;
extern SettingT<GameSettingCollection> fVanityModeWheelMax;
extern SettingT<GameSettingCollection> fChase3rdPersonXYMult;
extern SettingT<GameSettingCollection> fChase3rdPersonVanityXYMult;
extern SettingT<GameSettingCollection> fChase3rdPersonZUnitsPerSecond;
extern SettingT<GameSettingCollection> fMountedMaxLookingDown;
extern SettingT<GameSettingCollection> fSittingMaxLookingDown;
extern SettingT<INISettingCollection> fCameraCasterSize;

namespace SimInterp
{
    struct PlayerState
    {
        SceneGraph* worldRoot;
        NiAVObject* cameraRoot;
        NiCamera* worldCamera;
        NiAVObject* firstPerson3D;
        NiAVObject* thirdPerson3D;
        Creature* horse;
        bhkWorld* activeWorld;
        bool isUFOMode;
        bool is3rdPerson;
        bool isVanityMode;
        bool isAutoVanityMode;
        bool pendingManualVanityExit;
        bool isDead;
        bool isInDialogue;
        bool controlsDisabled;
        bool underAIControl;
        bool animBlockLook;
        bool fadeState;
        UInt32 sitSleepState;
        UInt32 chaseSnapSeq;
        UInt32 frameCount;
        float sitHeadingDelta;
        float firstPersonFollowPct;
        float renderDeltaSeconds;
    };

    namespace detail
    {
        const float kTwoPi = 6.2831854820251465f;
        const float kHalfPi = 1.5707963705062866f;
        const float kSnapDistSq = 512.0f * 512.0f;
        const float kCamSnapDistSq = 1024.0f * 1024.0f;
        const float kCameraCasterSphereRadius = 8.0f;
        const UInt32 kMaxNodesPerEntity = 4096u;

        struct NodePose
        {
            NiAVObject* ptr;
            NiPoint3 localT;
            NiQuaternion localQ;
            NiPoint3 colScale;
            float localS;
        };

        struct EntityPose
        {
            TESObjectREFR* ref;
            UInt32 formID;
            const void* effectOwner;
            float effectAge;
            NiAVObject* root;
            bool is1stPerson;
            NiPoint3 rootWorldT;
            std::vector<NodePose> nodes;
        };

        struct CameraPose
        {
            bool valid;
            bool is3rdPerson;
            bool isVanityMode;
            bool isInDialogue;
            bool isUFOMode;
            bool fadeState;
            bool has1stPersonCam;
            float heading;
            float mobileHeading;
            float sitHeadingDelta;
            float pitch;
            float eyeHeight;
            float scale;
            float fov;
            float headBobX;
            float headBobY;
            NiPoint3 vanityModePos;
            NiPoint3 autoVanityModePos;
            float chaseDistance;
            UInt32 chaseSnapSeq;
            NiPoint3 chaseCamPos;
            NiPoint3 worldCamLocalT;
            NiQuaternion worldCamLocalQ;
            NiPoint3 cam1stBlendOffset;
            NiPoint3 target3rdPos;
        };

        struct RenderThirdPersonState
        {
            bool valid;
            bool hasFrame;
            bool wasVanity;
            bool wasAutoVanity;
            bool hasPrevGoal;
            bool hasSnapSeq;
            bool preSnappedVanityExit;
            UInt32 lastSnapSeq;
            UInt32 lastFrameCount;
            TESObjectCELL* lastCell;
            bool lastInterior;
            UInt32 lastCellFormID;
            NiPoint3 prevTargetPos;
            NiPoint3 chasePos;
            NiPoint3 prevGoalPos;
            float chaseDist;
        };

        struct Snapshot
        {
            UInt32 tickSeq;
            TESObjectCELL* playerCell;
            bool cellIsInterior;
            UInt32 cellFormID;
            CameraPose cam;
            std::vector<EntityPose> entities;
        };

        struct SavedNode
        {
            NiPointer<NiAVObject> obj;
            NiTransform origLocal;
            NiTransform origWorld;
            NiBound origBound;
            bool restoreLocal;
        };

        struct State
        {
            Snapshot snapshots[2];
            UInt32 currIdx;
            bool hasCurr;
            bool hasPrev;
            UInt32 tickSeq;
            RenderThirdPersonState renderCam;
            std::vector<NiAVObject*> dfsStack;
            std::vector<EntityPose> entityPool;

            State() : currIdx(0), hasCurr(false), hasPrev(false), tickSeq(0) { renderCam = {}; }
        };

        inline State& GetState()
        {
            static State s_state;
            return s_state;
        }

        inline float Clamp01(float fVal)
        {
            if (fVal < 0.0f)
                return 0.0f;
            if (fVal > 1.0f)
                return 1.0f;
            return fVal;
        }

        inline float Wrap2Pi(float fAngle)
        {
            if (!_finite(fAngle))
                return 0.0f;
            fAngle = fmodf(fAngle, kTwoPi);
            if (fAngle < 0.0f)
                fAngle += kTwoPi;
            if (fAngle >= kTwoPi)
                fAngle -= kTwoPi;
            return fAngle;
        }

        inline float WrapSignedPi(float fAngle)
        {
            if (!_finite(fAngle))
                return 0.0f;
            fAngle = fmodf(fAngle, kTwoPi);
            if (fAngle > 3.1415927410125732f)
                fAngle -= kTwoPi;
            else if (fAngle < -3.1415927410125732f)
                fAngle += kTwoPi;
            return fAngle;
        }

        inline float LerpAngle(float fA, float fB, float fAlpha)
        {
            return Wrap2Pi(fA + WrapSignedPi(fB - fA) * fAlpha);
        }

        inline void NormalizeQuat(NiQuaternion& arQ)
        {
            const double dSq = (double)arQ.m_fW * arQ.m_fW + (double)arQ.m_fX * arQ.m_fX
                + (double)arQ.m_fY * arQ.m_fY + (double)arQ.m_fZ * arQ.m_fZ;
            if (dSq > 1e-24)
            {
                const double dInv = 1.0 / sqrt(dSq);
                arQ.m_fW = (float)((double)arQ.m_fW * dInv);
                arQ.m_fX = (float)((double)arQ.m_fX * dInv);
                arQ.m_fY = (float)((double)arQ.m_fY * dInv);
                arQ.m_fZ = (float)((double)arQ.m_fZ * dInv);
            }
            else
            {
                arQ = NiQuaternion::IDENTITY;
            }
        }

        inline void OrthonormalizePureRot(NiMatrix3& arRot)
        {
            NiPoint3 kC0;
            NiPoint3 kC1;
            arRot.GetCol(0, kC0);
            arRot.GetCol(1, kC1);

            double dX0 = kC0.x;
            double dY0 = kC0.y;
            double dZ0 = kC0.z;
            const double dLen0Sq = dX0 * dX0 + dY0 * dY0 + dZ0 * dZ0;
            if (!(dLen0Sq > 1e-24))
            {
                arRot = NiMatrix3::IDENTITY;
                return;
            }
            const double dInv0 = 1.0 / sqrt(dLen0Sq);
            dX0 *= dInv0;
            dY0 *= dInv0;
            dZ0 *= dInv0;

            double dX1 = kC1.x;
            double dY1 = kC1.y;
            double dZ1 = kC1.z;
            const double dDot = dX0 * dX1 + dY0 * dY1 + dZ0 * dZ1;
            dX1 -= dDot * dX0;
            dY1 -= dDot * dY0;
            dZ1 -= dDot * dZ0;
            const double dLen1Sq = dX1 * dX1 + dY1 * dY1 + dZ1 * dZ1;
            if (!(dLen1Sq > 1e-24))
            {
                arRot = NiMatrix3::IDENTITY;
                return;
            }
            const double dInv1 = 1.0 / sqrt(dLen1Sq);
            dX1 *= dInv1;
            dY1 *= dInv1;
            dZ1 *= dInv1;

            const double dX2 = dY0 * dZ1 - dZ0 * dY1;
            const double dY2 = dZ0 * dX1 - dX0 * dZ1;
            const double dZ2 = dX0 * dY1 - dY0 * dX1;

            arRot.SetCol(0, NiPoint3((float)dX0, (float)dY0, (float)dZ0));
            arRot.SetCol(1, NiPoint3((float)dX1, (float)dY1, (float)dZ1));
            arRot.SetCol(2, NiPoint3((float)dX2, (float)dY2, (float)dZ2));
        }

        inline void DecomposeRotate(const NiMatrix3& arRot, NiQuaternion& arOutQ, NiPoint3& arOutScale)
        {
            NiPoint3 kC0;
            NiPoint3 kC1;
            NiPoint3 kC2;
            arRot.GetCol(0, kC0);
            arRot.GetCol(1, kC1);
            arRot.GetCol(2, kC2);

            const double dSx = sqrt((double)kC0.x * kC0.x + (double)kC0.y * kC0.y + (double)kC0.z * kC0.z);
            const double dSy = sqrt((double)kC1.x * kC1.x + (double)kC1.y * kC1.y + (double)kC1.z * kC1.z);
            double dSz = sqrt((double)kC2.x * kC2.x + (double)kC2.y * kC2.y + (double)kC2.z * kC2.z);
            if (!(dSx >= 1e-6 && dSy >= 1e-6 && dSz >= 1e-6))
            {
                arOutScale = (_finite(dSx) && _finite(dSy) && _finite(dSz))
                    ? NiPoint3((float)dSx, (float)dSy, (float)dSz)
                    : NiPoint3(1.0f, 1.0f, 1.0f);
                arOutQ = NiQuaternion::IDENTITY;
                return;
            }

            NiPoint3 kP0((float)(kC0.x / dSx), (float)(kC0.y / dSx), (float)(kC0.z / dSx));
            NiPoint3 kP1((float)(kC1.x / dSy), (float)(kC1.y / dSy), (float)(kC1.z / dSy));
            NiPoint3 kP2((float)(kC2.x / dSz), (float)(kC2.y / dSz), (float)(kC2.z / dSz));
            if (kP0.Cross(kP1).Dot(kP2) < 0.0f)
            {
                kP2 = -kP2;
                dSz = -dSz;
            }

            arOutScale = NiPoint3((float)dSx, (float)dSy, (float)dSz);
            NiMatrix3 kPure(kP0, kP1, kP2);
            OrthonormalizePureRot(kPure);
            arOutQ.FromRotation(kPure);
            NormalizeQuat(arOutQ);
        }

        inline void ComposeRotate(const NiMatrix3& arPureRot, const NiPoint3& arScale, NiMatrix3& arOutRot)
        {
            NiPoint3 kC0;
            NiPoint3 kC1;
            NiPoint3 kC2;
            arPureRot.GetCol(0, kC0);
            arPureRot.GetCol(1, kC1);
            arPureRot.GetCol(2, kC2);
            arOutRot.SetCol(0, kC0 * arScale.x);
            arOutRot.SetCol(1, kC1 * arScale.y);
            arOutRot.SetCol(2, kC2 * arScale.z);
        }

        inline NiBound TransformWorldBound(const NiTransform& arOldWorld, const NiTransform& arNewWorld,
            const NiBound& arOldBound)
        {
            NiBound kNewBound = arOldBound;
            if (!(arOldBound.GetRadius() > 0.0f) || !_finite(arOldBound.GetRadius()))
            {
                kNewBound.m_kCenter = arNewWorld.m_Translate;
                return kNewBound;
            }
            if (!(arOldWorld.m_fScale > 1e-6f) || !_finite(arOldWorld.m_fScale) || !_finite(arNewWorld.m_fScale))
            {
                kNewBound.m_kCenter = arNewWorld.m_Translate;
                return kNewBound;
            }

            const double m00 = arOldWorld.m_Rotate.GetEntry(0, 0);
            const double m01 = arOldWorld.m_Rotate.GetEntry(0, 1);
            const double m02 = arOldWorld.m_Rotate.GetEntry(0, 2);
            const double m10 = arOldWorld.m_Rotate.GetEntry(1, 0);
            const double m11 = arOldWorld.m_Rotate.GetEntry(1, 1);
            const double m12 = arOldWorld.m_Rotate.GetEntry(1, 2);
            const double m20 = arOldWorld.m_Rotate.GetEntry(2, 0);
            const double m21 = arOldWorld.m_Rotate.GetEntry(2, 1);
            const double m22 = arOldWorld.m_Rotate.GetEntry(2, 2);

            const double c00 = m11 * m22 - m12 * m21;
            const double c01 = m12 * m20 - m10 * m22;
            const double c02 = m10 * m21 - m11 * m20;
            const double dDet = m00 * c00 + m01 * c01 + m02 * c02;
            if (!(fabs(dDet) > 1e-12) || !_finite(dDet))
            {
                kNewBound.m_kCenter = arNewWorld.m_Translate;
                return kNewBound;
            }

            const double c10 = m02 * m21 - m01 * m22;
            const double c11 = m00 * m22 - m02 * m20;
            const double c12 = m01 * m20 - m00 * m21;
            const double c20 = m01 * m12 - m02 * m11;
            const double c21 = m02 * m10 - m00 * m12;
            const double c22 = m00 * m11 - m01 * m10;

            const double dInvScaleDet = 1.0 / (dDet * (double)arOldWorld.m_fScale);
            const double dx = (double)arOldBound.m_kCenter.x - (double)arOldWorld.m_Translate.x;
            const double dy = (double)arOldBound.m_kCenter.y - (double)arOldWorld.m_Translate.y;
            const double dz = (double)arOldBound.m_kCenter.z - (double)arOldWorld.m_Translate.z;

            const double lx = (c00 * dx + c10 * dy + c20 * dz) * dInvScaleDet;
            const double ly = (c01 * dx + c11 * dy + c21 * dz) * dInvScaleDet;
            const double lz = (c02 * dx + c12 * dy + c22 * dz) * dInvScaleDet;

            const double sx = lx * (double)arNewWorld.m_fScale;
            const double sy = ly * (double)arNewWorld.m_fScale;
            const double sz = lz * (double)arNewWorld.m_fScale;

            const double nx = (double)arNewWorld.m_Translate.x + (double)arNewWorld.m_Rotate.GetEntry(0, 0) * sx
                + (double)arNewWorld.m_Rotate.GetEntry(0, 1) * sy + (double)arNewWorld.m_Rotate.GetEntry(0, 2) * sz;
            const double ny = (double)arNewWorld.m_Translate.y + (double)arNewWorld.m_Rotate.GetEntry(1, 0) * sx
                + (double)arNewWorld.m_Rotate.GetEntry(1, 1) * sy + (double)arNewWorld.m_Rotate.GetEntry(1, 2) * sz;
            const double nz = (double)arNewWorld.m_Translate.z + (double)arNewWorld.m_Rotate.GetEntry(2, 0) * sx
                + (double)arNewWorld.m_Rotate.GetEntry(2, 1) * sy + (double)arNewWorld.m_Rotate.GetEntry(2, 2) * sz;
            const double dRadius
                = (double)arOldBound.m_fRadius * ((double)arNewWorld.m_fScale / (double)arOldWorld.m_fScale);
            if (!_finite(nx) || !_finite(ny) || !_finite(nz) || !_finite(dRadius))
            {
                kNewBound.m_kCenter = arNewWorld.m_Translate;
                return kNewBound;
            }
            kNewBound.m_kCenter = NiPoint3((float)nx, (float)ny, (float)nz);
            kNewBound.m_fRadius = (float)dRadius;
            return kNewBound;
        }

        inline NiMatrix3 Compute1stPersonArmRotate(float afHeading, float afPitch, float afFollowPct)
        {
            NiMatrix3 kCameraRot;
            kCameraRot.MakeZRotation(afHeading);
            NiMatrix3 kXRot;
            kXRot.MakeXRotation(afPitch);
            kCameraRot = kCameraRot * kXRot;

            NiPoint3 kP1(0.0f, 1.0f, 0.0f);
            kP1 = kCameraRot * kP1;
            float fDot = (float)(kP1.y * kP1.y + kP1.x * kP1.x);
            if (fDot < -1.0f)
                fDot = -1.0f;
            else if (fDot > 1.0f)
                fDot = 1.0f;
            fDot = (float)acos(fDot);
            fDot = fDot * (1.0f - afFollowPct);
            if (kP1.z < 0.0f)
                fDot = -fDot;

            NiMatrix3 kRotMod;
            kRotMod.MakeXRotation(fDot);
            NiMatrix3 kRot = kCameraRot * kRotMod;
            OrthonormalizePureRot(kRot);
            return kRot;
        }

        inline NiQuaternion SlerpShortest(float fAlpha, const NiQuaternion& arP, const NiQuaternion& arQ)
        {
            NiQuaternion kP = arP;
            NiQuaternion kQ = arQ;
            NormalizeQuat(kP);
            NormalizeQuat(kQ);

            if (fAlpha <= 0.0f)
                return kP;
            if (fAlpha >= 1.0f)
                return kQ;

            const double dPw = kP.m_fW;
            const double dPx = kP.m_fX;
            const double dPy = kP.m_fY;
            const double dPz = kP.m_fZ;
            double dQw = kQ.m_fW;
            double dQx = kQ.m_fX;
            double dQy = kQ.m_fY;
            double dQz = kQ.m_fZ;

            double dCos = dPw * dQw + dPx * dQx + dPy * dQy + dPz * dQz;
            if (dCos < 0.0)
            {
                dCos = -dCos;
                dQw = -dQw;
                dQx = -dQx;
                dQy = -dQy;
                dQz = -dQz;
            }

            const double dT = (double)fAlpha;
            double dW0;
            double dW1;
            if (dCos > 0.99995)
            {
                dW0 = 1.0 - dT;
                dW1 = dT;
            }
            else
            {
                if (dCos > 1.0)
                    dCos = 1.0;
                const double dTheta = acos(dCos);
                const double dSin = sin(dTheta);
                if (dSin > 1e-12)
                {
                    dW0 = sin((1.0 - dT) * dTheta) / dSin;
                    dW1 = sin(dT * dTheta) / dSin;
                }
                else
                {
                    dW0 = 1.0 - dT;
                    dW1 = dT;
                }
            }

            NiQuaternion kRes((float)(dW0 * dPw + dW1 * dQw), (float)(dW0 * dPx + dW1 * dQx),
                (float)(dW0 * dPy + dW1 * dQy), (float)(dW0 * dPz + dW1 * dQz));
            NormalizeQuat(kRes);
            return kRes;
        }

        inline float ClampPitch(float fAngle, const PlayerState& arState)
        {
            float fMaxDown = 1.5533431f;
            if (arState.horse)
                fMaxDown = fMountedMaxLookingDown.uValue.f * 0.01745329238474369f;
            else if (arState.sitSleepState > 0 && arState.sitSleepState <= 5)
                fMaxDown = fSittingMaxLookingDown.uValue.f * 0.01745329238474369f;
            if (fAngle < -1.5533431f)
                return -1.5533431f;
            if (fAngle > fMaxDown)
                return fMaxDown;
            return fAngle;
        }

        inline float ClampPitch90(float fAngle)
        {
            if (fAngle > kHalfPi)
                return 1.5707964f;
            if (fAngle < -kHalfPi)
                return -1.5707964f;
            return fAngle;
        }

        inline float DistSq(const NiPoint3& arA, const NiPoint3& arB)
        {
            const float fDx = arB.x - arA.x;
            const float fDy = arB.y - arA.y;
            const float fDz = arB.z - arA.z;
            return fDx * fDx + fDy * fDy + fDz * fDz;
        }

        inline bool IsDynamicRagdollNode(NiAVObject* apObj)
        {
            if (!apObj)
                return false;
            bhkNiCollisionObject* pCol = bhkNiCollisionObject::GetbhkNiCollisionObject(apObj);
            if (!pCol || !pCol->QActive() || pCol->QKeyframe() || pCol->QReset())
                return false;
            if (NiIsKindOf(bhkBlendCollisionObject, pCol))
            {
                bhkBlendCollisionObject* pBlend = static_cast<bhkBlendCollisionObject*>(pCol);
                return pBlend->QHeirGain() == 0.0f && (pBlend->QVelGain() == 0.0f || pBlend->QBlendPos());
            }
            if (NiIsKindOf(bhkCollisionObject, pCol))
            {
                bhkRigidBody* pBody = NiDynamicCast(bhkRigidBody, pCol->GetWorldObject());
                return pBody && **pBody && pBody->QOkToMove() && pBody->GetMotionType() < hkMotion::MOTION_KEYFRAMED;
            }
            return false;
        }

        inline bool IsWorldSpaceParticleNode(NiAVObject* apObj)
        {
            return apObj && NiIsKindOf(NiParticleSystem, apObj)
                && static_cast<NiParticleSystem*>(apObj)->GetWorldSpace();
        }

        inline bool HasParentRotatingFaceGenChild(NiAVObject* apObj)
        {
            NiNode* pNode = apObj ? apObj->IsNode() : 0;
            if (!pNode)
                return false;
            const UInt32 uiCount = pNode->GetArrayCount();
            for (UInt32 i = 0; i < uiCount; ++i)
            {
                NiAVObject* pChild = pNode->GetAt(i);
                if (!pChild || pChild->GetAppCulled())
                    continue;
                if (NiIsKindOf(BSFaceGenNiNode, pChild)
                    && static_cast<BSFaceGenNiNode*>(pChild)->GetApplyRotToParent())
                    return true;
            }
            return false;
        }

        // Preserve world-space rotations added after local transforms (head tracking/FaceGen modifiers on Bip01 Head,
        // and AdditionalRotation torso tracking on Bip01 Spine bones).
        inline NiMatrix3 GetEffectiveLocalRotate(NiAVObject* apObj, NiAVObject* apRoot)
        {
            if (!apObj)
                return NiMatrix3::IDENTITY;
            const NiMatrix3& kLocalRot = apObj->GetLocalTransform().m_Rotate;
            if (apObj == apRoot)
                return kLocalRot;
            if (HasParentRotatingFaceGenChild(apObj))
            {
                NiNode* pParent = apObj->GetParent();
                NiMatrix3 kInvParent;
                if (pParent && pParent->GetWorldRotate().Inverse(kInvParent))
                    return kInvParent * apObj->GetWorldRotate();
            }
            NiCollisionObject* pColObj = apObj->GetCollisionObject();
            if (pColObj && NiIsKindOf(bhkBlendCollisionObjectAddRotation, pColObj))
                return kLocalRot * static_cast<bhkBlendCollisionObjectAddRotation*>(pColObj)->GetAdditionalRotation();
            return kLocalRot;
        }

        inline void FlattenTree(NiAVObject* apRoot, std::vector<NodePose>& arOut)
        {
            State& kState = GetState();
            arOut.clear();
            if (!apRoot)
                return;
            kState.dfsStack.clear();
            kState.dfsStack.push_back(apRoot);
            while (!kState.dfsStack.empty() && arOut.size() < kMaxNodesPerEntity)
            {
                NiAVObject* pObj = kState.dfsStack.back();
                kState.dfsStack.pop_back();
                if (!pObj)
                    continue;

                NodePose kPose;
                kPose.ptr = pObj;
                const NiTransform& kLocal = pObj->GetLocalTransform();
                kPose.localT = kLocal.m_Translate;
                const NiMatrix3 kEffRotate = GetEffectiveLocalRotate(pObj, apRoot);
                DecomposeRotate(kEffRotate, kPose.localQ, kPose.colScale);
                kPose.localS = kLocal.m_fScale;
                arOut.push_back(kPose);

                NiNode* pNode = pObj->IsNode();
                if (pNode)
                {
                    const UInt32 uiCount = pNode->GetArrayCount();
                    for (UInt32 i = uiCount; i > 0; --i)
                    {
                        NiAVObject* pChild = pNode->GetAt(i - 1);
                        if (pChild)
                            kState.dfsStack.push_back(pChild);
                    }
                }
            }
        }

        inline bool HasCapturedRef(const Snapshot& arSnap, TESObjectREFR* apRef, bool ab1stPerson)
        {
            for (size_t i = 0; i < arSnap.entities.size(); ++i)
            {
                if (arSnap.entities[i].ref == apRef && arSnap.entities[i].is1stPerson == ab1stPerson)
                    return true;
            }
            return false;
        }

        inline bool HasCapturedTempEffect(const Snapshot& arSnap, NiAVObject* apRoot)
        {
            for (size_t i = 0; i < arSnap.entities.size(); ++i)
            {
                if (!arSnap.entities[i].ref && arSnap.entities[i].root == apRoot)
                    return true;
            }
            return false;
        }

        inline bool IsDescendantOfCapturedEntity(const Snapshot& arSnap, NiAVObject* apRoot)
        {
            for (NiNode* pParent = apRoot ? apRoot->GetParent() : 0; pParent; pParent = pParent->GetParent())
            {
                for (size_t i = 0; i < arSnap.entities.size(); ++i)
                {
                    if (arSnap.entities[i].root == pParent)
                        return true;
                }
            }
            return false;
        }

        inline void CaptureTempEffect(Snapshot& arSnap, BSTempEffect* apEffect, NiAVObject* apRoot)
        {
            if (!apEffect || !apRoot || apRoot->GetAppCulled())
                return;
            if (HasCapturedTempEffect(arSnap, apRoot) || IsDescendantOfCapturedEntity(arSnap, apRoot))
                return;

            State& kState = GetState();
            EntityPose kPose;
            if (!kState.entityPool.empty())
            {
                kPose = std::move(kState.entityPool.back());
                kState.entityPool.pop_back();
            }
            kPose.ref = 0;
            kPose.formID = 0;
            kPose.effectOwner = apEffect;
            kPose.effectAge = apEffect->GetAge();
            kPose.root = apRoot;
            kPose.is1stPerson = false;
            kPose.rootWorldT = apRoot->GetWorldTransform().m_Translate;
            FlattenTree(apRoot, kPose.nodes);
            if (!kPose.nodes.empty())
                arSnap.entities.push_back(std::move(kPose));
            else
                kState.entityPool.push_back(std::move(kPose));
        }

        template <class Fn> inline void ForEachActiveTempEffect3D(Fn arFn)
        {
            const BSSimpleList<NiPointer<BSTempEffect> >& rMagicList = g_processManager.GetMagicEffectList();
            if (!rMagicList.IsEmpty())
            {
                for (const BSSimpleList<NiPointer<BSTempEffect> >* pNode = &rMagicList; pNode; pNode = pNode->m_pkNext)
                {
                    BSTempEffect* pEff = pNode->m_item;
                    if (!pEff)
                        continue;
                    NiAVObject* pObj = 0;
                    const TEMP_EFFECT_TYPE eType = pEff->GetType();
                    if (eType == MAGIC_HIT_EFFECT_MODEL)
                        pObj = static_cast<MagicModelHitEffect*>(pEff)->GetObject();
                    else if (eType == MAGIC_HIT_EFFECT_SHADER)
                        pObj = static_cast<MagicShaderHitEffect*>(pEff)->GetParticleNode();
                    if (pObj && !pObj->GetAppCulled())
                        arFn(pEff, pObj);
                }
            }
            const BSSimpleList<NiPointer<BSTempEffect> >& rTempList = g_processManager.GetGlobalTempEffectList();
            if (!rTempList.IsEmpty())
            {
                for (const BSSimpleList<NiPointer<BSTempEffect> >* pNode = &rTempList; pNode; pNode = pNode->m_pkNext)
                {
                    BSTempEffect* pEff = pNode->m_item;
                    if (!pEff || pEff->GetType() != TEMP_EFFECT_PARTICLE)
                        continue;
                    NiAVObject* pObj = static_cast<BSTempEffectParticle*>(pEff)->GetParticleObject();
                    if (pObj && !pObj->GetAppCulled())
                        arFn(pEff, pObj);
                }
            }
        }

        inline const EntityPose* FindEntityPose(const Snapshot& arSnap, TESObjectREFR* apRef, UInt32 uiFormID,
            NiAVObject* apRoot, bool ab1stPerson)
        {
            for (size_t i = 0; i < arSnap.entities.size(); ++i)
            {
                const EntityPose& kEntry = arSnap.entities[i];
                if (kEntry.ref == apRef && kEntry.formID == uiFormID && kEntry.root == apRoot
                    && kEntry.is1stPerson == ab1stPerson)
                    return &kEntry;
            }
            return 0;
        }

        inline void CaptureEntity(Snapshot& arSnap, TESObjectREFR* apRef, NiAVObject* apRoot, bool ab1stPerson)
        {
            if (!apRef || !apRoot || apRef->GetDeleted() || apRef->GetDisabled())
                return;
            if (HasCapturedRef(arSnap, apRef, ab1stPerson))
                return;

            State& kState = GetState();
            EntityPose kPose;
            if (!kState.entityPool.empty())
            {
                kPose = std::move(kState.entityPool.back());
                kState.entityPool.pop_back();
            }
            kPose.ref = apRef;
            kPose.formID = apRef->GetFormID();
            kPose.effectOwner = 0;
            kPose.effectAge = 0.0f;
            kPose.root = apRoot;
            kPose.is1stPerson = ab1stPerson;
            kPose.rootWorldT = apRoot->GetWorldTransform().m_Translate;
            FlattenTree(apRoot, kPose.nodes);
            if (!kPose.nodes.empty())
                arSnap.entities.push_back(std::move(kPose));
            else
                kState.entityPool.push_back(std::move(kPose));
        }

        // Detects any active scene-graph transform animation in a NIF hierarchy without restricting by form-type IDs
        // or requiring NiControllerManager to sit specifically on GetAt(0). Covers doors, chests, activators, animated
        // statics (windmills, waterwheels, banners, Oblivion gates), swinging lights, furniture, Sigil Stones, and
        // standalone NiTransformController/NiKeyframeController/NiPathController hierarchies while skipping idle closed
        // doors/containers whose NiControllerManager is inactive and particle-only controllers handled by PSysFrameLead.
        inline bool HasActiveTransformAnimation(NiAVObject* apRoot)
        {
            if (!apRoot || apRoot->GetAppCulled())
                return false;
            NiAVObject* apStack[64];
            UInt32 uiTop = 0;
            apStack[uiTop++] = apRoot;
            UInt32 uiVisited = 0;
            while (uiTop > 0 && uiVisited < 128u)
            {
                NiAVObject* pCur = apStack[--uiTop];
                if (!pCur || pCur->GetAppCulled())
                    continue;
                ++uiVisited;
                if (!NiIsKindOf(NiParticleSystem, pCur))
                {
                    bool bHasMgr = false;
                    for (NiTimeController* pCtlr = pCur->GetControllers(); pCtlr; pCtlr = pCtlr->GetNext())
                    {
                        if (NiIsKindOf(NiControllerManager, pCtlr))
                        {
                            bHasMgr = true;
                            if (pCtlr->GetActive())
                                return true;
                        }
                    }
                    if (!bHasMgr)
                    {
                        for (NiTimeController* pCtlr = pCur->GetControllers(); pCtlr; pCtlr = pCtlr->GetNext())
                        {
                            if (!pCtlr->GetActive())
                                continue;
                            if (NiIsKindOf(NiMultiTargetTransformController, pCtlr))
                                continue;
                            return true;
                        }
                    }
                }
                NiNode* pNode = pCur->IsNode();
                if (pNode)
                {
                    const UInt32 uiCount = pNode->GetArrayCount();
                    for (UInt32 i = 0; i < uiCount && uiTop < 64u; ++i)
                    {
                        NiAVObject* pChild = pNode->GetAt(i);
                        if (pChild && !pChild->GetAppCulled())
                            apStack[uiTop++] = pChild;
                    }
                }
            }
            return false;
        }

        template <class Fn> inline void ForEachActiveAnimatedCellCell(TESObjectCELL* apCell, Fn& arFn)
        {
            if (!apCell || !apCell->GetAttached())
                return;
            for (UInt32 uiQuad = 0; uiQuad < 4u; ++uiQuad)
            {
                NiNode* pActiveQuad = apCell->QuadNodeChild(uiQuad, TESObjectCELL::QNC_ACTIVE);
                if (!pActiveQuad || pActiveQuad->GetAppCulled())
                    continue;
                const UInt32 uiCount = pActiveQuad->GetArrayCount();
                for (UInt32 i = 0; i < uiCount; ++i)
                {
                    NiAVObject* pRefRoot = pActiveQuad->GetAt(i);
                    if (!pRefRoot || pRefRoot->GetAppCulled())
                        continue;
                    TESObjectREFR* pRef = TESObjectREFR::FindReferenceFor3D(pRefRoot);
                    if (!pRef || pRef->IsActor() || pRef->IsMobileObject() || pRef->GetDeleted() || pRef->GetDisabled())
                        continue;
                    if (pRef->Get3D() != pRefRoot)
                        continue;
                    TESBoundObject* pBase = pRef->GetObjectReference();
                    if (!pBase || (ENUM_FORM_ID)pBase->GetFormType() == TREE_ID)
                        continue;
                    if (!HasActiveTransformAnimation(pRefRoot))
                        continue;
                    arFn(pRef, pRefRoot);
                }
            }
        }

        template <class Fn> inline void ForEachActiveTempManagedNode(Fn arFn)
        {
            if (!tes)
                return;
            NiNode* pTempMgr = tes->GetTempNodeManager();
            if (!pTempMgr || pTempMgr->GetAppCulled())
                return;
            const UInt32 uiCount = pTempMgr->GetArrayCount();
            for (UInt32 i = 0; i < uiCount; ++i)
            {
                NiAVObject* pChild = pTempMgr->GetAt(i);
                if (!pChild || pChild->GetAppCulled())
                    continue;
                if (HasActiveTransformAnimation(pChild))
                    arFn(pChild);
            }
        }

        template <class Fn> inline void ForEachActiveAnimatedCellRef(Fn arFn)
        {
            if (!tes)
                return;
            TESObjectCELL* pIntCell = tes->GetInterior();
            if (pIntCell)
            {
                ForEachActiveAnimatedCellCell(pIntCell, arFn);
                return;
            }
            GridCellArray* pGrid = tes->GetGridCellA();
            if (!pGrid)
                return;
            const UInt32 uiDim = pGrid->GetDimension();
            const UInt32 uiBegin = uiDim > 2u ? 1u : 0u;
            const UInt32 uiEnd = uiDim > 2u ? (uiDim - 1u) : uiDim;
            for (UInt32 x = uiBegin; x < uiEnd; ++x)
            {
                for (UInt32 y = uiBegin; y < uiEnd; ++y)
                {
                    GridCell* pSlot = pGrid->Get(x, y);
                    if (pSlot && pSlot->pCell)
                        ForEachActiveAnimatedCellCell(pSlot->pCell, arFn);
                }
            }
        }

        inline bool SameCellContext(const Snapshot& arA, const Snapshot& arB)
        {
            if (arA.cellIsInterior != arB.cellIsInterior)
                return false;
            if (arA.cellIsInterior)
                return arA.cellFormID == arB.cellFormID && arA.playerCell == arB.playerCell;
            return true;
        }

        inline bool CanInterpolateCamera(const Snapshot& arPrev, const Snapshot& arCurr)
        {
            if (!arPrev.cam.valid || !arCurr.cam.valid)
                return false;
            if (!SameCellContext(arPrev, arCurr))
                return false;
            if (arPrev.cam.is3rdPerson != arCurr.cam.is3rdPerson)
                return false;
            if (arPrev.cam.isVanityMode != arCurr.cam.isVanityMode)
                return false;
            if (arPrev.cam.isUFOMode != arCurr.cam.isUFOMode)
                return false;
            if (arPrev.cam.chaseSnapSeq != arCurr.cam.chaseSnapSeq)
                return false;
            if (arCurr.cam.is3rdPerson && DistSq(arPrev.cam.target3rdPos, arCurr.cam.target3rdPos) > kSnapDistSq)
                return false;
            if (DistSq(arPrev.cam.worldCamLocalT, arCurr.cam.worldCamLocalT) > kCamSnapDistSq)
                return false;
            return true;
        }

        inline bool AimCameraLookAt(const NiPoint3& arCamPos, const NiPoint3& arTargetPos, NiMatrix3& arOutRot)
        {
            NiCamera kLookAt;
            kLookAt.SetTranslate(arCamPos);
            kLookAt.Update(0.0f, true);
            if (!kLookAt.LookAtWorldPoint(arTargetPos, NiPoint3::UNIT_Z))
                return false;
            const NiMatrix3& kRotMod = kLookAt.GetLocalTransform().m_Rotate;
            arOutRot.SetEntry(0, 0, kRotMod.GetEntry(0, 2));
            arOutRot.SetEntry(0, 1, kRotMod.GetEntry(0, 0));
            arOutRot.SetEntry(0, 2, kRotMod.GetEntry(0, 1));
            arOutRot.SetEntry(1, 0, kRotMod.GetEntry(1, 2));
            arOutRot.SetEntry(1, 1, kRotMod.GetEntry(1, 0));
            arOutRot.SetEntry(1, 2, kRotMod.GetEntry(1, 1));
            arOutRot.SetEntry(2, 0, kRotMod.GetEntry(2, 2));
            arOutRot.SetEntry(2, 1, kRotMod.GetEntry(2, 0));
            arOutRot.SetEntry(2, 2, kRotMod.GetEntry(2, 1));
            return true;
        }

        inline float SphereClipDistance(const PlayerState& arState, const NiPoint3& arTarget, const NiPoint3& arDesired,
            float fMaxDist)
        {
            if (fMaxDist <= 1e-4f || !arState.activeWorld || !pPlayer)
                return fMaxDist;
            hkWorld* pHkWorld = arState.activeWorld->GethkWorld();
            if (!pHkWorld)
                return fMaxDist;
            const hkBroadPhase* pBroadPhase = pHkWorld->getBroadPhase();
            const hkCollisionDispatcher* pDispatcher = pHkWorld->getCollisionDispatcher();
            const hkProcessCollisionInput* pProcessInput = pHkWorld->getCollisionInput();
            const hkCollisionFilter* pFilter = pHkWorld->getCollisionFilter();
            if (!pBroadPhase || !pDispatcher || !pProcessInput || !pFilter)
                return fMaxDist;

            // Match CameraCaster::Init (8.0f sphere on layer L_CAMERA) with read-only broadphase query.
            hkSphereShape kSphere(NI2HK(kCameraCasterSphereRadius));
            hkTransform kStartXf;
            kStartXf.setIdentity();
            kStartXf.getTranslation().set(NI2HK(arTarget.x), NI2HK(arTarget.y), NI2HK(arTarget.z), 0.0f);

            hkQuaternion kIdentity;
            kIdentity.setIdentity();
            hkMotionState kMotionState;
            memset(&kMotionState, 0, sizeof(kMotionState));
            kMotionState.initMotionState(kStartXf.getTranslation(), kIdentity);
            hkCollidable kCastCollidable(&kSphere, &kMotionState, hkWorldObject::BROAD_PHASE_PHANTOM);
            kCastCollidable.setAllowedPenetrationDepth(FLT_MAX);
            const UInt32 uiGroup = pPlayer->GetCollisionFilter().iFilter >> 16;
            kCastCollidable.setCollisionFilterInfo((uiGroup << 16) | L_CAMERA);

            hkVector4 kTo;
            kTo.set(NI2HK(arDesired.x), NI2HK(arDesired.y), NI2HK(arDesired.z), 0.0f);
            hkVector4 kPath;
            kPath.setSub4(kTo, kStartXf.getTranslation());

            hkAabb kSweepAabb;
            const hkReal fHalfTol = 0.5f * pProcessInput->m_tolerance;
            kSphere.getAabb(kStartXf, fHalfTol + FLT_EPSILON, kSweepAabb);
            hkVector4 kZero;
            kZero.setZero4();
            hkVector4 kPathMin;
            hkVector4 kPathMax;
            kPathMin.setMin4(kZero, kPath);
            kPathMax.setMax4(kZero, kPath);
            kSweepAabb.m_min.add4(kPathMin);
            kSweepAabb.m_max.add4(kPathMax);

            hkArray<hkBroadPhaseHandlePair> kPairs;
            pBroadPhase->querySingleAabb(kSweepAabb, kPairs);
            if (kPairs.getSize() <= 0)
                return fMaxDist;

            hkLinearCastCollisionInput kLcInput;
            kLcInput.set(*pProcessInput);
            kLcInput.setPathAndTolerance(kPath, FLT_EPSILON);
            kLcInput.m_maxExtraPenetration = FLT_EPSILON;

            hkAllCdPointCollector kCol;
            const hkShapeType eSphereType = kSphere.getType();
            for (int i = 0; i < kPairs.getSize(); ++i)
            {
                hkTypedBroadPhaseHandle* pTyped = static_cast<hkTypedBroadPhaseHandle*>(kPairs[i].m_b);
                if (!pTyped)
                    continue;
                const int iType = pTyped->getType();
                if (iType != hkWorldObject::BROAD_PHASE_ENTITY && iType != hkWorldObject::BROAD_PHASE_PHANTOM)
                    continue;
                const hkCollidable* pOther = static_cast<const hkCollidable*>(pTyped->getOwner());
                if (!pOther || !pOther->getShape())
                    continue;
                if (!pFilter->isCollisionEnabled(kCastCollidable, *pOther))
                    continue;
                hkShapeType eTypeB = pOther->getShape()->getType();
                if (eTypeB == HK_SHAPE_MOPP && (pOther->getCollisionFilterInfo() & 0x2000))
                    eTypeB = HK_SHAPE_BV_TREE;
                hkCollisionDispatcher::LinearCastFunc pLinearCast = pDispatcher->getLinearCastFunc(eSphereType, eTypeB);
                if (pLinearCast)
                    pLinearCast(kCastCollidable, *pOther, kLcInput, kCol, 0);
            }

            if (!kCol.hasHit())
                return fMaxDist;

            kCol.sortHits();
            for (int i = 0; i < kCol.getHits().getSize(); ++i)
            {
                const hkRootCdPoint& kHit = kCol.getHits()[i];
                const hkCollidable* pCollide = kHit.m_rootCollidableB;
                if (!pCollide)
                    continue;
                const UInt32 uiLayer = pCollide->getCollisionFilterInfo() & 0x3Fu;
                NiAVObject* pObj = bhkUtilFunctions::GetNiAVObject(pCollide);
                if (pObj)
                {
                    TESObjectREFR* pRef = TESObjectREFR::FindReferenceFor3D(pObj);
                    if (pRef == pPlayer || (arState.horse && pRef == arState.horse))
                        continue;
                    if (uiLayer == L_CHARCONTROLLER && pRef && pRef->IsMobileObject())
                    {
                        bhkCharacterController* pCon = ((MobileObject*)pRef)->GetCharController();
                        if (pCon && pCon->QChaseBip())
                            continue;
                    }
                }
                NiPoint3 kContactNi;
                HK2NI(&kContactNi, &kHit.m_contact.getPosition());
                const float fHitDist = (kContactNi - arTarget).Length();
                return (fHitDist < fMaxDist) ? fHitDist : fMaxDist;
            }
            return fMaxDist;
        }
    }

    inline void Reset()
    {
        detail::State& kState = detail::GetState();
        for (UInt32 s = 0; s < 2; ++s)
        {
            for (size_t i = 0; i < kState.snapshots[s].entities.size(); ++i)
                kState.entityPool.push_back(std::move(kState.snapshots[s].entities[i]));
            kState.snapshots[s].entities.clear();
            kState.snapshots[s].cam.valid = false;
            kState.snapshots[s].tickSeq = 0;
            kState.snapshots[s].playerCell = 0;
            kState.snapshots[s].cellIsInterior = false;
            kState.snapshots[s].cellFormID = 0;
        }
        kState.currIdx = 0;
        kState.hasCurr = false;
        kState.hasPrev = false;
        kState.tickSeq = 0;
        kState.renderCam = {};
    }

    inline void CaptureTick(const PlayerState& arState)
    {
        if (!tes || !pPlayer || pPlayer->GetLoadingFromMainMenu() || !arState.cameraRoot)
        {
            Reset();
            return;
        }

        TESObjectCELL* pCell = pPlayer->GetParentCell();
        if (!pCell)
        {
            Reset();
            return;
        }

        detail::State& kState = detail::GetState();
        const UInt32 uiNextIdx = kState.hasCurr ? (kState.currIdx ^ 1u) : 0u;
        detail::Snapshot& kSnap = kState.snapshots[uiNextIdx];
        for (size_t i = 0; i < kSnap.entities.size(); ++i)
            kState.entityPool.push_back(std::move(kSnap.entities[i]));
        kSnap.entities.clear();

        kSnap.tickSeq = ++kState.tickSeq;
        kSnap.playerCell = pCell;
        kSnap.cellIsInterior = pCell->GetInterior();
        kSnap.cellFormID = pCell->GetFormID();

        // Capture camera snapshot.
        detail::CameraPose& kCam = kSnap.cam;
        kCam.valid = true;
        kCam.is3rdPerson = arState.is3rdPerson;
        kCam.isVanityMode = arState.isVanityMode;
        kCam.isInDialogue = arState.isInDialogue;
        kCam.isUFOMode = arState.isUFOMode;
        kCam.fadeState = arState.fadeState;
        kCam.heading = pPlayer->GetHeading();
        kCam.mobileHeading = pPlayer->MobileObject::GetHeading();
        kCam.sitHeadingDelta = arState.sitHeadingDelta;
        kCam.pitch = pPlayer->GetAngleX();
        kCam.eyeHeight = pPlayer->GetEyeHeight();
        kCam.scale = pPlayer->GetScale();
        kCam.fov = arState.worldRoot ? arState.worldRoot->QCurrentFOV() : 75.0f;
        kCam.vanityModePos = vanityModePos;
        kCam.autoVanityModePos = autoVanityModePos;
        kCam.chaseDistance = fChaseDistance;
        kCam.chaseSnapSeq = arState.chaseSnapSeq;
        kCam.chaseCamPos = chaseCameraPos;
        const NiTransform& kCamLocal = arState.cameraRoot->GetLocalTransform();
        kCam.worldCamLocalT = kCamLocal.m_Translate;
        kCam.worldCamLocalQ.FromRotation(kCamLocal.m_Rotate);
        detail::NormalizeQuat(kCam.worldCamLocalQ);
        if (p1stPersonCamera)
        {
            kCam.has1stPersonCam = true;
            kCam.cam1stBlendOffset = kCamLocal.m_Translate - p1stPersonCamera->GetWorldTranslate();
            kCam.headBobX = p1stPersonCamera->GetRotate().GetEntry(1, 0);
            kCam.headBobY = p1stPersonCamera->GetRotate().GetEntry(1, 1);
        }
        else
        {
            kCam.has1stPersonCam = false;
            kCam.cam1stBlendOffset = NiPoint3::ZERO;
            kCam.headBobX = 0.0f;
            kCam.headBobY = 0.0f;
        }
        if (arState.thirdPerson3D)
        {
            NiPoint3 kTarget = arState.thirdPerson3D->GetWorldTranslate();
            kTarget.z += kCam.scale * (arState.isVanityMode ? 100.0f : kCam.eyeHeight);
            kCam.target3rdPos = kTarget;
        }
        else
            kCam.target3rdPos = kCamLocal.m_Translate;

        // Capture player mount before player so rider hierarchies can read interpolated mount saddles cleanly.
        if (arState.horse && arState.horse->Get3D())
            detail::CaptureEntity(kSnap, arState.horse, arState.horse->Get3D(), false);
        if (arState.thirdPerson3D)
            detail::CaptureEntity(kSnap, pPlayer, arState.thirdPerson3D, false);
        if (arState.firstPerson3D)
            detail::CaptureEntity(kSnap, pPlayer, arState.firstPerson3D, true);

        // Capture active high-process NPCs, creatures, and projectiles.
        ReferenceProcessList* pHigh = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH);
        if (pHigh)
        {
            for (BSSimpleList<MobileObject*>* pNode = pHigh->GetHead(); pNode; pNode = pNode->m_pkNext)
            {
                if (pNode->IsEmpty())
                    break;
                MobileObject* pMob = pNode->m_item;
                if (!pMob || pMob == pPlayer || pMob == arState.horse)
                    continue;
                if (!pMob->IsActor() && !pMob->IsProjectile())
                    continue;
                if (pMob->IsProjectile())
                {
                    ArrowProjectile* pArrow = dynamic_cast<ArrowProjectile*>(pMob);
                    if (pArrow && pArrow->GetAttachedRef())
                        continue;
                }
                NiAVObject* p3D = pMob->Get3D();
                if (p3D)
                    detail::CaptureEntity(kSnap, pMob, p3D, false);
                if (pMob->IsProjectile())
                {
                    MagicBoltProjectile* pBolt = dynamic_cast<MagicBoltProjectile*>(pMob);
                    if (pBolt && pBolt->GetBoltState() == MagicBoltProjectile::BRANCH)
                    {
                        for (MagicBoltProjectile::AreaBolt* pBranch = pBolt->GetAreaBolts(); pBranch;
                             pBranch = pBranch->pNext)
                        {
                            if (pBranch->spBoltNode && !pBranch->spBoltNode->GetAppCulled())
                                detail::CaptureEntity(kSnap, pBolt, pBranch->spBoltNode, false);
                        }
                    }
                }
            }
        }

        // Capture flying/attached arrows in middle-high process list.
        ReferenceProcessList* pMidHigh = g_processManager.GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH);
        if (pMidHigh)
        {
            for (BSSimpleList<MobileObject*>* pNode = pMidHigh->GetHead(); pNode; pNode = pNode->m_pkNext)
            {
                if (pNode->IsEmpty())
                    break;
                MobileObject* pMob = pNode->m_item;
                if (!pMob || !pMob->IsProjectile())
                    continue;
                ArrowProjectile* pArrow = dynamic_cast<ArrowProjectile*>(pMob);
                if (pArrow && pArrow->GetAttachedRef())
                    continue;
                NiAVObject* p3D = pMob->Get3D();
                if (p3D)
                    detail::CaptureEntity(kSnap, pMob, p3D, false);
                if (pMob->IsProjectile())
                {
                    MagicBoltProjectile* pBolt = dynamic_cast<MagicBoltProjectile*>(pMob);
                    if (pBolt && pBolt->GetBoltState() == MagicBoltProjectile::BRANCH)
                    {
                        for (MagicBoltProjectile::AreaBolt* pBranch = pBolt->GetAreaBolts(); pBranch;
                             pBranch = pBranch->pNext)
                        {
                            if (pBranch->spBoltNode && !pBranch->spBoltNode->GetAppCulled())
                                detail::CaptureEntity(kSnap, pBolt, pBranch->spBoltNode, false);
                        }
                    }
                }
            }
        }

        // Capture actively animating world NIFs under QNC_ACTIVE and BSTempNodeManager, plus active spell hit/aura
        // effects and sky celestial nodes (sun, moons, stars).
        detail::ForEachActiveAnimatedCellRef([&kSnap](TESObjectREFR* pRef, NiAVObject* pRefRoot) {
            detail::CaptureEntity(kSnap, pRef, pRefRoot, false);
        });
        detail::ForEachActiveTempManagedNode([&kSnap](NiAVObject* pTempRoot) {
            if (!detail::HasCapturedTempEffect(kSnap, pTempRoot)
                && !detail::IsDescendantOfCapturedEntity(kSnap, pTempRoot))
            {
                detail::State& kSt = detail::GetState();
                detail::EntityPose kPose;
                if (!kSt.entityPool.empty())
                {
                    kPose = std::move(kSt.entityPool.back());
                    kSt.entityPool.pop_back();
                }
                kPose.ref = 0;
                kPose.formID = 0;
                kPose.effectOwner = pTempRoot;
                kPose.effectAge = 0.0f;
                kPose.root = pTempRoot;
                kPose.is1stPerson = false;
                kPose.rootWorldT = pTempRoot->GetWorldTransform().m_Translate;
                detail::FlattenTree(pTempRoot, kPose.nodes);
                if (!kPose.nodes.empty())
                    kSnap.entities.push_back(std::move(kPose));
                else
                    kSt.entityPool.push_back(std::move(kPose));
            }
        });
        detail::ForEachActiveTempEffect3D([&kSnap](BSTempEffect* pEff, NiAVObject* pEffectRoot) {
            detail::CaptureTempEffect(kSnap, pEff, pEffectRoot);
        });
        NiNode* pSkyRoot = Main::GetSkyRoot();
        if (pSkyRoot && !pSkyRoot->GetAppCulled())
        {
            const UInt32 uiSkyCount = pSkyRoot->GetArrayCount();
            for (UInt32 i = 0; i < uiSkyCount; ++i)
            {
                NiAVObject* pSkyChild = pSkyRoot->GetAt(i);
                if (!pSkyChild || pSkyChild->GetAppCulled())
                    continue;
                if (detail::HasCapturedTempEffect(kSnap, pSkyChild))
                    continue;
                detail::State& kSt = detail::GetState();
                detail::EntityPose kPose;
                if (!kSt.entityPool.empty())
                {
                    kPose = std::move(kSt.entityPool.back());
                    kSt.entityPool.pop_back();
                }
                kPose.ref = 0;
                kPose.formID = 0;
                kPose.effectOwner = pSkyChild;
                kPose.effectAge = 0.0f;
                kPose.root = pSkyChild;
                kPose.is1stPerson = false;
                kPose.rootWorldT = pSkyChild->GetLocalTransform().m_Translate;
                detail::FlattenTree(pSkyChild, kPose.nodes);
                if (!kPose.nodes.empty())
                    kSnap.entities.push_back(std::move(kPose));
                else
                    kSt.entityPool.push_back(std::move(kPose));
            }
        }

        if (kState.hasCurr)
            kState.hasPrev = true;
        kState.currIdx = uiNextIdx;
        kState.hasCurr = true;
    }

    class ScopedPresentation
    {
    public:
        ScopedPresentation(bool abEnable, const PlayerState& arState, bool abFrozenMenuPresentation = false,
            float afOverrideAlpha = -1.0f)
            : m_bActive(false), m_bMutatedCamera(false), m_bMutatedFOV(false), m_fOrigFOV(75.0f)
        {
            if (!abEnable || !tes || !pPlayer || pPlayer->GetLoadingFromMainMenu() || !arState.cameraRoot)
                return;

            m_bActive = true;
            m_kState = arState;
            const detail::State& kSim = detail::GetState();
            const bool bInterpEnabled = bhkWorld::bFixedStepInterp;
            const float fAlpha = bInterpEnabled
                ? detail::Clamp01(afOverrideAlpha >= 0.0f ? afOverrideAlpha : bhkWorld::fInterpAlpha)
                : 1.0f;

            float fPendingYaw = 0.0f;
            float fPendingPitch = 0.0f;
            float fPendingVanityYaw = 0.0f;
            float fPendingVanityPitch = 0.0f;
            const bool bMenuOpen = Interface::GetMenuMode() != 0;
            const bool bPresentScene = !bMenuOpen || abFrozenMenuPresentation;
            const bool bLiveLookAllowed = !bMenuOpen && !abFrozenMenuPresentation && !arState.isUFOMode
                && !arState.controlsDisabled && !arState.underAIControl && !arState.animBlockLook;
            if (!bMenuOpen && !abFrozenMenuPresentation && !arState.isUFOMode)
                GetPendingPhysicsLook(fPendingYaw, fPendingPitch, fPendingVanityYaw, fPendingVanityPitch);

            const bool bApplyNormalLook = bLiveLookAllowed && !arState.isVanityMode && !arState.isDead;
            const bool bApplyVanityLook = !bMenuOpen && !abFrozenMenuPresentation && arState.isVanityMode
                && !arState.fadeState && !arState.isUFOMode;
            const bool bHasNormalLook = bApplyNormalLook && (fPendingYaw != 0.0f || fPendingPitch != 0.0f);
            const bool bHasVanityLook = bApplyVanityLook && (fPendingVanityYaw != 0.0f || fPendingVanityPitch != 0.0f);

            const bool bHavePair = kSim.hasCurr && kSim.hasPrev;
            const detail::Snapshot& kCurrSnap = kSim.snapshots[kSim.currIdx];
            const detail::Snapshot& kPrevSnap = kSim.snapshots[kSim.currIdx ^ 1u];
            const bool bSameCell = bHavePair && detail::SameCellContext(kPrevSnap, kCurrSnap);
            const bool bInterpEntities = bInterpEnabled && bPresentScene && bHavePair && bSameCell && fAlpha < 1.0f;
            const bool bCamInterp = bInterpEnabled && bPresentScene && bHavePair
                && detail::CanInterpolateCamera(kPrevSnap, kCurrSnap) && fAlpha < 1.0f;

            // Present interpolated Havok rigid bodies and ragdolls inside ScopedPresentation, saving every touched
            // scene-graph node and ancestor bound before hktoNiTransform() so ~ScopedPresentation restores exact T_n
            // simulation transforms and bounds before any gameplay/AI/picking runs.
            if (bInterpEnabled && bPresentScene && arState.activeWorld)
            {
                const float fSavedWorldAlpha = bhkWorld::fInterpAlpha;
                bhkWorld::fInterpAlpha = fAlpha;
                bhkWorld::SyncInterpolatedBodies(arState.activeWorld, &ScopedPresentation::SaveNodeCallback, this);
                bhkWorld::fInterpAlpha = fSavedWorldAlpha;
            }

            float fLiveHeading = pPlayer->GetHeading();
            float fLiveSitHeading = arState.sitHeadingDelta;
            float fLivePitch = pPlayer->GetAngleX();
            if (bApplyNormalLook)
            {
                if (arState.sitSleepState == 4)
                {
                    const float fMobHead = bCamInterp
                        ? detail::LerpAngle(kPrevSnap.cam.mobileHeading, kCurrSnap.cam.mobileHeading, fAlpha)
                        : pPlayer->MobileObject::GetHeading();
                    fLiveSitHeading = arState.sitHeadingDelta + fPendingYaw;
                    if (fLiveSitHeading < -detail::kHalfPi)
                        fLiveSitHeading = -detail::kHalfPi;
                    else if (fLiveSitHeading > detail::kHalfPi)
                        fLiveSitHeading = detail::kHalfPi;
                    fLiveHeading = detail::Wrap2Pi(fMobHead + fLiveSitHeading);
                }
                else if (arState.sitSleepState == 0)
                    fLiveHeading = detail::Wrap2Pi(fLiveHeading + fPendingYaw);
                fLivePitch = detail::ClampPitch(fLivePitch + fPendingPitch, arState);
            }

            // Interpolate live entities (only pointers validated in current live lists).
            if (bInterpEntities || bApplyNormalLook)
            {
                if (arState.horse && !arState.horse->GetDeleted() && !arState.horse->GetDisabled())
                {
                    NiAVObject* pHorse3D = arState.horse->Get3D();
                    if (pHorse3D)
                        PresentEntity(arState.horse, pHorse3D, false, false, 0, bInterpEntities ? fAlpha : 1.0f,
                            bHavePair, kPrevSnap, kCurrSnap, 0.0f, 0.0f);
                }

                if (arState.thirdPerson3D && !pPlayer->GetDeleted() && !pPlayer->GetDisabled())
                {
                    PresentEntity(pPlayer, arState.thirdPerson3D, false, false, 0,
                        bInterpEntities ? fAlpha : 1.0f, bHavePair, kPrevSnap, kCurrSnap, 0.0f, 0.0f);
                }

                if (arState.firstPerson3D && !pPlayer->GetDeleted() && !pPlayer->GetDisabled())
                {
                    const bool bLock1stRoot = bApplyNormalLook && !arState.is3rdPerson;
                    const bool bMounted1stSit = arState.horse && arState.sitSleepState == 4;
                    const float fArmHeading = bMounted1stSit ? fLiveSitHeading : fLiveHeading;
                    const float fBaseArmHeading = bMounted1stSit ? arState.sitHeadingDelta : pPlayer->GetHeading();
                    const NiMatrix3 kArmRot = bLock1stRoot
                        ? detail::Compute1stPersonArmRotate(fArmHeading, fLivePitch, arState.firstPersonFollowPct)
                        : NiMatrix3::IDENTITY;
                    const float fHandYaw = bLock1stRoot ? detail::WrapSignedPi(fArmHeading - fBaseArmHeading) : 0.0f;
                    const float fHandPitch = bLock1stRoot ? (fLivePitch - pPlayer->GetAngleX()) : 0.0f;
                    PresentEntity(pPlayer, arState.firstPerson3D, true, bLock1stRoot, bLock1stRoot ? &kArmRot : 0,
                        bInterpEntities ? fAlpha : 1.0f, bHavePair, kPrevSnap, kCurrSnap, fHandYaw, fHandPitch);
                }

                if (bInterpEntities)
                {
                    ReferenceProcessList* pHigh = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH);
                    if (pHigh)
                    {
                        for (BSSimpleList<MobileObject*>* pNode = pHigh->GetHead(); pNode; pNode = pNode->m_pkNext)
                        {
                            if (pNode->IsEmpty())
                                break;
                            MobileObject* pMob = pNode->m_item;
                            if (!pMob || pMob == pPlayer || pMob == arState.horse)
                                continue;
                            if (pMob->GetDeleted() || pMob->GetDisabled())
                                continue;
                            if (!pMob->IsActor() && !pMob->IsProjectile())
                                continue;
                            if (pMob->IsProjectile())
                            {
                                ArrowProjectile* pArrow = dynamic_cast<ArrowProjectile*>(pMob);
                                if (pArrow && pArrow->GetAttachedRef())
                                    continue;
                            }
                            NiAVObject* p3D = pMob->Get3D();
                            if (p3D)
                                PresentEntity(pMob, p3D, false, false, 0, fAlpha, bHavePair, kPrevSnap, kCurrSnap, 0.0f,
                                    0.0f);
                            if (pMob->IsProjectile())
                            {
                                MagicBoltProjectile* pBolt = dynamic_cast<MagicBoltProjectile*>(pMob);
                                if (pBolt)
                                    PresentBoltBranches(pBolt, fAlpha, bHavePair, kPrevSnap, kCurrSnap);
                            }
                        }
                    }

                    ReferenceProcessList* pMidHigh = g_processManager.GetReferenceProcessList(PROCESS_TYPE_MIDDLE_HIGH);
                    if (pMidHigh)
                    {
                        for (BSSimpleList<MobileObject*>* pNode = pMidHigh->GetHead(); pNode; pNode = pNode->m_pkNext)
                        {
                            if (pNode->IsEmpty())
                                break;
                            MobileObject* pMob = pNode->m_item;
                            if (!pMob || !pMob->IsProjectile() || pMob->GetDeleted() || pMob->GetDisabled())
                                continue;
                            ArrowProjectile* pArrow = dynamic_cast<ArrowProjectile*>(pMob);
                            if (pArrow && pArrow->GetAttachedRef())
                                continue;
                            NiAVObject* p3D = pMob->Get3D();
                            if (p3D)
                                PresentEntity(pMob, p3D, false, false, 0, fAlpha, bHavePair, kPrevSnap, kCurrSnap, 0.0f,
                                    0.0f);
                            if (pMob->IsProjectile())
                            {
                                MagicBoltProjectile* pBolt = dynamic_cast<MagicBoltProjectile*>(pMob);
                                if (pBolt)
                                    PresentBoltBranches(pBolt, fAlpha, bHavePair, kPrevSnap, kCurrSnap);
                            }
                        }
                    }

                    detail::ForEachActiveAnimatedCellRef([this, fAlpha, bHavePair, &kPrevSnap, &kCurrSnap](
                                                             TESObjectREFR* pRef, NiAVObject* pRefRoot) {
                        PresentEntity(pRef, pRefRoot, false, false, 0, fAlpha, bHavePair, kPrevSnap, kCurrSnap, 0.0f,
                            0.0f);
                    });

                    detail::ForEachActiveTempManagedNode([this, fAlpha, bHavePair, &kPrevSnap, &kCurrSnap](
                                                             NiAVObject* pTempRoot) {
                        PresentEntity(0, pTempRoot, false, false, 0, fAlpha, bHavePair, kPrevSnap, kCurrSnap, 0.0f,
                            0.0f);
                    });

                    detail::ForEachActiveTempEffect3D([this, fAlpha, bHavePair, &kPrevSnap, &kCurrSnap](
                                                          BSTempEffect*, NiAVObject* pEffectRoot) {
                        PresentEntity(0, pEffectRoot, false, false, 0, fAlpha, bHavePair, kPrevSnap, kCurrSnap, 0.0f,
                            0.0f);
                    });

                    // Interpolate sky celestial children (stars, sun disc/glare, moons) in local space as well so
                    // Main::DrawWorld's subsequent spSkyRoot->Update(0.0f, false) preserves smooth sub-tick motion.
                    NiNode* pSkyRoot = Main::GetSkyRoot();
                    if (pSkyRoot && !pSkyRoot->GetAppCulled())
                    {
                        const UInt32 uiSkyCount = pSkyRoot->GetArrayCount();
                        for (UInt32 i = 0; i < uiSkyCount; ++i)
                        {
                            NiAVObject* pSkyChild = pSkyRoot->GetAt(i);
                            if (pSkyChild && !pSkyChild->GetAppCulled())
                                PresentEntity(0, pSkyChild, false, false, 0, fAlpha, bHavePair, kPrevSnap, kCurrSnap,
                                    0.0f, 0.0f, true);
                        }
                    }
                }

                // Keep active 1st-person player shock bolts anchored to the presented 1st-person MagicNode even on
                // pure live-look frames when fAlpha == 1.0f.
                if (!arState.is3rdPerson)
                {
                    ReferenceProcessList* pHighBolts = g_processManager.GetReferenceProcessList(PROCESS_TYPE_HIGH);
                    if (pHighBolts)
                    {
                        for (BSSimpleList<MobileObject*>* pNode = pHighBolts->GetHead(); pNode; pNode = pNode->m_pkNext)
                        {
                            if (pNode->IsEmpty())
                                break;
                            MobileObject* pMob = pNode->m_item;
                            if (!pMob || !pMob->IsProjectile() || pMob->GetDeleted() || pMob->GetDisabled())
                                continue;
                            MagicBoltProjectile* pBolt = dynamic_cast<MagicBoltProjectile*>(pMob);
                            if (pBolt)
                                PresentFirstPersonPlayerBolt(pBolt);
                        }
                    }
                }
            }

            // Interpolate + apply 0ms look to world camera.
            if (!arState.isUFOMode && bPresentScene)
                PresentCamera(fAlpha, bInterpEnabled, kSim.hasCurr, bHavePair, kPrevSnap, kCurrSnap,
                    bApplyNormalLook, bApplyVanityLook, fPendingVanityYaw, fPendingVanityPitch, bHasNormalLook,
                    bHasVanityLook, fLiveHeading, fLivePitch);
            else
            {
                detail::RenderThirdPersonState& kRenderCam = detail::GetState().renderCam;
                kRenderCam.valid = false;
                kRenderCam.hasFrame = false;
                kRenderCam.hasPrevGoal = false;
            }
        }

        void Restore()
        {
            if (!m_bActive)
                return;
            m_bActive = false;
            if (m_bMutatedFOV && m_kState.worldRoot)
            {
                m_kState.worldRoot->SetCameraFOV(m_fOrigFOV, false);
                BSShaderManager::SetFOV(m_fOrigFOV);
            }
            for (size_t i = m_savedNodes.size(); i > 0; --i)
            {
                const detail::SavedNode& kSaved = m_savedNodes[i - 1];
                if (!kSaved.obj)
                    continue;
                if (kSaved.restoreLocal)
                {
                    kSaved.obj->SetTranslate(kSaved.origLocal.m_Translate);
                    kSaved.obj->SetRotate(kSaved.origLocal.m_Rotate);
                    kSaved.obj->SetScale(kSaved.origLocal.m_fScale);
                }
                kSaved.obj->SetWorldRotate(kSaved.origWorld.m_Rotate);
                kSaved.obj->SetWorldTranslate(kSaved.origWorld.m_Translate);
                kSaved.obj->SetWorldScale(kSaved.origWorld.m_fScale);
                kSaved.obj->SetWorldBound(kSaved.origBound);
            }
            if (m_bMutatedCamera && m_kState.worldCamera)
            {
                m_kState.worldCamera->Update(0.0f, false);
                BSTreeManager::SyncCamera(m_kState.worldCamera);
            }
            m_savedNodes.clear();
        }

        ~ScopedPresentation() { Restore(); }

    private:
        ScopedPresentation(const ScopedPresentation&);
        ScopedPresentation& operator=(const ScopedPresentation&);

        static void SaveNodeCallback(NiAVObject* apObj, void* apCtx)
        {
            if (apCtx)
                static_cast<ScopedPresentation*>(apCtx)->SaveNode(apObj, false);
        }

        void PresentBoltBranches(MagicBoltProjectile* apBolt, float fAlpha, bool abHavePair,
            const detail::Snapshot& arPrevSnap, const detail::Snapshot& arCurrSnap)
        {
            if (!apBolt || apBolt->GetBoltState() != MagicBoltProjectile::BRANCH)
                return;
            for (MagicBoltProjectile::AreaBolt* pBranch = apBolt->GetAreaBolts(); pBranch; pBranch = pBranch->pNext)
            {
                NiNode* pBoltNode = pBranch->spBoltNode;
                if (!pBoltNode || pBoltNode->GetAppCulled())
                    continue;
                PresentEntity(apBolt, pBoltNode, false, false, 0, fAlpha, abHavePair, arPrevSnap, arCurrSnap, 0.0f,
                    0.0f);
                if (pBranch->spSource && pBranch->spTarget)
                {
                    const NiPoint3 kSrc = pBranch->spSource->GetWorldTransform().m_Translate;
                    const NiPoint3 kDst = pBranch->spTarget->GetWorldTransform().m_Translate;
                    const NiPoint3 kTo = kDst - kSrc;
                    const NiPoint3 kHoriz(kTo.x, kTo.y, 0.0f);
                    const float fHorizLen = kHoriz.Length();
                    if (fHorizLen > 1e-4f || fabsf(kTo.z) > 1e-4f)
                    {
                        SaveSubtree(pBoltNode, true);
                        NiMatrix3 kRot;
                        kRot.FromEulerAnglesZYX(atan2f(kTo.x, kTo.y), 0.0f, -atan2f(kTo.z, fHorizLen));
                        pBoltNode->SetTranslate(kSrc);
                        pBoltNode->SetRotate(kRot);
                        pBoltNode->Update(0.0f, false);
                    }
                }
            }
        }

        void PresentFirstPersonPlayerBolt(MagicBoltProjectile* apBolt)
        {
            if (!apBolt || apBolt->GetAge() >= 0.5f || !pPlayer)
                return;
            MagicCaster* pCaster = apBolt->GetCaster();
            if (!pCaster || (TESObjectREFR*)pCaster->GetCasterStatsObject() != pPlayer)
                return;
            NiNode* pMagicNode = static_cast<MagicCaster*>(pPlayer)->GetMagicNode();
            NiNode* pBoltNode = apBolt->GetBoltNode();
            bhkCharacterController* pChar = apBolt->GetCharController();
            if (!pMagicNode || !pBoltNode || !pChar)
                return;

            const NiPoint3 kStart = pMagicNode->GetWorldTransform().m_Translate;
            NiPoint3 kEnd;
            if (apBolt->GetBoltTargetNode())
                kEnd = apBolt->GetBoltTargetNode()->GetWorldTransform().m_Translate;
            else if (apBolt->GetAge() > 0.0f)
                pChar->GetPosition(kEnd);
            else
                kEnd = kStart + pBoltNode->GetWorldRotate() * NiPoint3::UNIT_Y;

            SaveSubtree(pBoltNode, true);
            pBoltNode->SetTranslate(kStart);
            if (apBolt->GetAge() > 0.0f)
            {
                const NiPoint3 kHoriz(kEnd.x - kStart.x, kEnd.y - kStart.y, 0.0f);
                const float fDz = kEnd.z - kStart.z;
                const float fHorizLen = kHoriz.Length();
                if (fHorizLen > 1e-4f || fabsf(fDz) > 1e-4f)
                {
                    NiMatrix3 kRot;
                    kRot.FromEulerAnglesZYX(atan2f(kHoriz.x, kHoriz.y), 0.0f, -atan2f(fDz, fHorizLen));
                    pBoltNode->SetRotate(kRot);
                }
            }
            pBoltNode->Update(0.0f, false);
        }

        void SaveNode(NiAVObject* apObj, bool abRestoreLocal)
        {
            if (!apObj)
                return;
            for (size_t i = 0; i < m_savedNodes.size(); ++i)
            {
                if (m_savedNodes[i].obj == apObj)
                {
                    if (abRestoreLocal)
                        m_savedNodes[i].restoreLocal = true;
                    return;
                }
            }
            detail::SavedNode kSaved;
            kSaved.obj = apObj;
            kSaved.origLocal = apObj->GetLocalTransform();
            kSaved.origWorld = apObj->GetWorldTransform();
            kSaved.origBound = apObj->GetWorldBound();
            kSaved.restoreLocal = abRestoreLocal;
            m_savedNodes.push_back(kSaved);
        }

        void SaveSubtree(NiAVObject* apObj, bool abRestoreLocal)
        {
            if (!apObj)
                return;
            m_walkStack.clear();
            m_walkStack.push_back(apObj);
            while (!m_walkStack.empty())
            {
                NiAVObject* pCur = m_walkStack.back();
                m_walkStack.pop_back();
                if (!pCur)
                    continue;
                SaveNode(pCur, abRestoreLocal);
                NiNode* pNode = pCur->IsNode();
                if (pNode)
                {
                    for (UInt32 i = pNode->GetArrayCount(); i > 0; --i)
                    {
                        NiAVObject* pChild = pNode->GetAt(i - 1);
                        if (pChild)
                            m_walkStack.push_back(pChild);
                    }
                }
            }
        }

        void PresentEntity(TESObjectREFR* apRef, NiAVObject* apRoot, bool ab1stPerson, bool abLockRootRotToCurr,
            const NiMatrix3* apOverrideRootRot, float fAlpha, bool abHavePair, const detail::Snapshot& arPrevSnap,
            const detail::Snapshot& arCurrSnap, float fYawDelta, float fPitchDelta, bool abWriteLocal = false)
        {
            const UInt32 uiFormID = apRef ? apRef->GetFormID() : 0u;
            const detail::EntityPose* pCurrPose = abHavePair
                ? detail::FindEntityPose(arCurrSnap, apRef, uiFormID, apRoot, ab1stPerson)
                : 0;
            const detail::EntityPose* pPrevPose = (pCurrPose && abHavePair)
                ? detail::FindEntityPose(arPrevSnap, apRef, uiFormID, apRoot, ab1stPerson)
                : 0;

            float fUseAlpha = fAlpha;
            if (!pPrevPose || !pCurrPose)
                fUseAlpha = 1.0f;
            else if (!apRef && (pPrevPose->effectOwner != pCurrPose->effectOwner
                                   || pCurrPose->effectAge < pPrevPose->effectAge))
                fUseAlpha = 1.0f;
            else if (detail::DistSq(pPrevPose->rootWorldT, pCurrPose->rootWorldT) > detail::kSnapDistSq)
                fUseAlpha = 1.0f;

            const bool bNeedPoseBlend = fUseAlpha < 1.0f;
            const bool bHasRootDelta = fYawDelta != 0.0f || fPitchDelta != 0.0f;
            if (!bNeedPoseBlend && !bHasRootDelta)
                return;

            const bool bFullTreeMatch = bNeedPoseBlend && pPrevPose && pCurrPose
                && pPrevPose->nodes.size() == pCurrPose->nodes.size();

            m_entityStack.clear();

            NiTransform kRootParentWorld;
            if (apRoot->GetParent())
                kRootParentWorld = apRoot->GetParent()->GetWorldTransform();
            else
                kRootParentWorld.MakeIdentity();

            EntityWalkItem kFirstItem;
            kFirstItem.obj = apRoot;
            kFirstItem.parentWorld = kRootParentWorld;
            m_entityStack.push_back(kFirstItem);
            UInt32 uiNodeIndex = 0;

            while (!m_entityStack.empty() && uiNodeIndex < detail::kMaxNodesPerEntity)
            {
                const EntityWalkItem kItem = m_entityStack.back();
                m_entityStack.pop_back();
                NiAVObject* pObj = kItem.obj;
                if (!pObj)
                    continue;

                const UInt32 uiCurIdx = uiNodeIndex++;
                NiTransform kNewWorld;

                if (detail::IsDynamicRagdollNode(pObj) || detail::IsWorldSpaceParticleNode(pObj))
                {
                    kNewWorld = pObj->GetWorldTransform();
                }
                else
                {
                    NiTransform kLocal = pObj->GetLocalTransform();
                    NiQuaternion kPureQ;
                    NiPoint3 kColScale(1.0f, 1.0f, 1.0f);
                    const bool bNodeMatch = bFullTreeMatch && uiCurIdx < pCurrPose->nodes.size()
                        && pCurrPose->nodes[uiCurIdx].ptr == pObj && pPrevPose->nodes[uiCurIdx].ptr == pObj;
                    if (bNodeMatch)
                    {
                        const detail::NodePose& kN0 = pPrevPose->nodes[uiCurIdx];
                        const detail::NodePose& kN1 = pCurrPose->nodes[uiCurIdx];
                        kLocal.m_Translate = kN0.localT + (kN1.localT - kN0.localT) * fUseAlpha;
                        kLocal.m_fScale = kN0.localS + (kN1.localS - kN0.localS) * fUseAlpha;
                        if (pObj == apRoot && abLockRootRotToCurr)
                        {
                            kPureQ = kN1.localQ;
                            detail::NormalizeQuat(kPureQ);
                            kColScale = kN1.colScale;
                        }
                        else
                        {
                            kPureQ = detail::SlerpShortest(fUseAlpha, kN0.localQ, kN1.localQ);
                            kColScale = kN0.colScale + (kN1.colScale - kN0.colScale) * fUseAlpha;
                        }
                    }
                    else
                    {
                        kLocal.m_Rotate = detail::GetEffectiveLocalRotate(pObj, apRoot);
                        if (pObj == apRoot && bHasRootDelta && !apOverrideRootRot)
                            detail::DecomposeRotate(kLocal.m_Rotate, kPureQ, kColScale);
                    }

                    if (pObj == apRoot && apOverrideRootRot)
                    {
                        kLocal.m_Rotate = *apOverrideRootRot;
                    }
                    else if (bNodeMatch || (pObj == apRoot && bHasRootDelta))
                    {
                        NiMatrix3 kPureRot;
                        kPureQ.ToRotation(kPureRot);
                        if (pObj == apRoot && bHasRootDelta)
                        {
                            NiMatrix3 kRotZ;
                            NiMatrix3 kRotX;
                            kRotZ.MakeZRotation(fYawDelta);
                            kRotX.MakeXRotation(fPitchDelta);
                            kPureRot = kRotZ * kPureRot * kRotX;
                        }
                        detail::OrthonormalizePureRot(kPureRot);
                        detail::ComposeRotate(kPureRot, kColScale, kLocal.m_Rotate);
                    }

                    kNewWorld = kItem.parentWorld * kLocal;
                    SaveNode(pObj, abWriteLocal);

                    const NiTransform kOrigWorld = pObj->GetWorldTransform();
                    const NiBound kOrigBound = pObj->GetWorldBound();
                    const NiBound kNewBound = detail::TransformWorldBound(kOrigWorld, kNewWorld, kOrigBound);

                    if (abWriteLocal)
                    {
                        pObj->SetTranslate(kLocal.m_Translate);
                        pObj->SetRotate(kLocal.m_Rotate);
                        pObj->SetScale(kLocal.m_fScale);
                    }
                    pObj->SetWorldRotate(kNewWorld.m_Rotate);
                    pObj->SetWorldTranslate(kNewWorld.m_Translate);
                    pObj->SetWorldScale(kNewWorld.m_fScale);
                    pObj->SetWorldBound(kNewBound);
                }

                NiNode* pNode = pObj->IsNode();
                if (pNode)
                {
                    const UInt32 uiChildCount = pNode->GetArrayCount();
                    for (UInt32 i = uiChildCount; i > 0; --i)
                    {
                        NiAVObject* pChild = pNode->GetAt(i - 1);
                        if (pChild)
                        {
                            EntityWalkItem kChildItem;
                            kChildItem.obj = pChild;
                            kChildItem.parentWorld = kNewWorld;
                            m_entityStack.push_back(kChildItem);
                        }
                    }
                }
            }

            // Recompute bounds on the entity tree and expand ancestor bounds so interpolated poses never frustum-cull.
            if (NiNode* pRootNode = apRoot->IsNode())
            {
                UpdateTreeBoundsBottomUp(pRootNode);
                const NiBound& kEntityBound = apRoot->GetWorldBound();
                for (NiNode* pAnc = apRoot->GetParent(); pAnc; pAnc = pAnc->GetParent())
                {
                    if (kEntityBound.GetRadius() <= 0.0f)
                        break;
                    SaveNode(pAnc, false);
                    NiBound kAncBound = pAnc->GetWorldBound();
                    if (kAncBound.GetRadius() <= 0.0f)
                        kAncBound = kEntityBound;
                    else
                        kAncBound.Merge(&kEntityBound);
                    pAnc->SetWorldBound(kAncBound);
                }
            }
        }

        void UpdateTreeBoundsBottomUp(NiNode* apRoot)
        {
            m_boundStack.clear();
            BoundWalkFrame kRootFrame;
            kRootFrame.node = apRoot;
            kRootFrame.expanded = false;
            m_boundStack.push_back(kRootFrame);

            while (!m_boundStack.empty())
            {
                BoundWalkFrame& kTop = m_boundStack.back();
                if (!kTop.expanded)
                {
                    kTop.expanded = true;
                    // push_back below can reallocate m_boundStack and invalidate kTop.
                    NiNode* const pNode = kTop.node;
                    const UInt32 uiCount = pNode->GetArrayCount();
                    for (UInt32 i = 0; i < uiCount; ++i)
                    {
                        NiAVObject* pChild = pNode->GetAt(i);
                        if (pChild && pChild->IsNode())
                        {
                            BoundWalkFrame kChildFrame;
                            kChildFrame.node = static_cast<NiNode*>(pChild);
                            kChildFrame.expanded = false;
                            m_boundStack.push_back(kChildFrame);
                        }
                    }
                }
                else
                {
                    NiNode* pCur = kTop.node;
                    m_boundStack.pop_back();
                    SaveNode(pCur, false);
                    pCur->UpdateWorldBound();
                }
            }
        }

        void PresentCamera(float fAlpha, bool abInterpEnabled, bool abHasCurr, bool abHavePair,
            const detail::Snapshot& arPrevSnap, const detail::Snapshot& arCurrSnap, bool abApplyNormalLook,
            bool abApplyVanityLook, float fPendingVanityYaw, float fPendingVanityPitch, bool abHasNormalLook,
            bool abHasVanityLook, float afLiveHeading, float afLivePitch)
        {
            const bool bCamInterp = abInterpEnabled && abHavePair
                && detail::CanInterpolateCamera(arPrevSnap, arCurrSnap) && fAlpha < 1.0f;
            const float fCamAlpha = bCamInterp ? fAlpha : 1.0f;

            const detail::CameraPose& kCurr = arCurrSnap.cam;
            const detail::CameraPose& kPrev = arPrevSnap.cam;
            const bool bCurrValid = abHasCurr && kCurr.valid;

            NiPoint3 kCamPos = m_kState.cameraRoot->GetLocalTransform().m_Translate;
            NiMatrix3 kCamRot = m_kState.cameraRoot->GetLocalTransform().m_Rotate;

            if (!m_kState.is3rdPerson && !m_kState.isVanityMode)
            {
                detail::RenderThirdPersonState& kRenderCam = detail::GetState().renderCam;
                kRenderCam.valid = false;
                kRenderCam.hasFrame = false;
                kRenderCam.hasPrevGoal = false;
                kRenderCam.preSnappedVanityExit = false;
                kRenderCam.hasSnapSeq = true;
                kRenderCam.lastSnapSeq = m_kState.chaseSnapSeq;
                if (!bCamInterp && !abHasNormalLook && !abHasVanityLook)
                    return;

                float fLiveHeading = afLiveHeading;
                float fLivePitch = afLivePitch;
                if (!abApplyNormalLook)
                {
                    fLiveHeading = bCamInterp ? detail::LerpAngle(kPrev.heading, kCurr.heading, fCamAlpha)
                                              : pPlayer->GetHeading();
                    fLivePitch = bCamInterp ? (kPrev.pitch + (kCurr.pitch - kPrev.pitch) * fCamAlpha)
                                            : pPlayer->GetAngleX();
                }

                NiMatrix3 kRotMod;
                kCamRot.MakeZRotation(fLiveHeading);
                kRotMod.MakeXRotation(fLivePitch);
                kCamRot = kCamRot * kRotMod;

                if (!m_kState.isInDialogue && p1stPersonCamera)
                {
                    float fBobX = 0.0f;
                    float fBobY = 0.0f;
                    if (bCamInterp && kPrev.has1stPersonCam && kCurr.has1stPersonCam)
                    {
                        fBobX = kPrev.headBobX + (kCurr.headBobX - kPrev.headBobX) * fCamAlpha;
                        fBobY = kPrev.headBobY + (kCurr.headBobY - kPrev.headBobY) * fCamAlpha;
                    }
                    else if (bCurrValid && kCurr.has1stPersonCam)
                    {
                        fBobX = kCurr.headBobX;
                        fBobY = kCurr.headBobY;
                    }
                    else
                    {
                        fBobX = p1stPersonCamera->GetRotate().GetEntry(1, 0);
                        fBobY = p1stPersonCamera->GetRotate().GetEntry(1, 1);
                    }
                    kRotMod.MakeZRotation(-fBobX * 3.1415927410125732f * 0.5f);
                    kCamRot = kCamRot * kRotMod;
                    kRotMod.MakeXRotation(fBobY * 3.1415927410125732f * 0.5f);
                    kCamRot = kCamRot * kRotMod;
                }

                if (p1stPersonCamera && bCurrValid && kCurr.has1stPersonCam)
                {
                    const NiPoint3 kBlendOff = (bCamInterp && kPrev.has1stPersonCam)
                        ? (kPrev.cam1stBlendOffset + (kCurr.cam1stBlendOffset - kPrev.cam1stBlendOffset) * fCamAlpha)
                        : kCurr.cam1stBlendOffset;
                    kCamPos = p1stPersonCamera->GetWorldTranslate() + kBlendOff;
                }
                else if (bCamInterp)
                    kCamPos = kPrev.worldCamLocalT + (kCurr.worldCamLocalT - kPrev.worldCamLocalT) * fCamAlpha;

                if (bCamInterp && m_kState.worldRoot && fabsf(kCurr.fov - kPrev.fov) > 1e-4f
                    && !Tile::GetMenuByClass(Interface::eDialogMenu))
                {
                    m_fOrigFOV = m_kState.worldRoot->QCurrentFOV();
                    m_bMutatedFOV = true;
                    const float fInterpFOV = kPrev.fov + (kCurr.fov - kPrev.fov) * fCamAlpha;
                    m_kState.worldRoot->SetCameraFOV(fInterpFOV, false);
                    BSShaderManager::SetFOV(fInterpFOV);
                }
            }
            else
            {
                detail::RenderThirdPersonState& kRenderCam = detail::GetState().renderCam;
                if (!abInterpEnabled)
                {
                    kRenderCam.valid = false;
                    kRenderCam.preSnappedVanityExit = false;
                    return;
                }

                float fStepDt = 0.0f;
                const bool bSequentialFrame = kRenderCam.hasFrame
                    && (m_kState.frameCount - kRenderCam.lastFrameCount == 1u);
                if (!kRenderCam.hasFrame || m_kState.frameCount != kRenderCam.lastFrameCount)
                {
                    fStepDt = m_kState.renderDeltaSeconds;
                    if (fStepDt < 0.0f || !_finite(fStepDt))
                        fStepDt = 0.0f;
                    else if (fStepDt > 0.25f)
                        fStepDt = 0.25f;
                }

                NiPoint3 kTargetPos;
                if (m_kState.thirdPerson3D)
                {
                    const float fScale = bCamInterp ? (kPrev.scale + (kCurr.scale - kPrev.scale) * fCamAlpha)
                                                    : (bCurrValid ? kCurr.scale : pPlayer->GetScale());
                    const float fEye = bCamInterp ? (kPrev.eyeHeight + (kCurr.eyeHeight - kPrev.eyeHeight) * fCamAlpha)
                                                  : (bCurrValid ? kCurr.eyeHeight : pPlayer->GetEyeHeight());
                    kTargetPos = m_kState.thirdPerson3D->GetWorldTranslate();
                    kTargetPos.z += fScale * (m_kState.isVanityMode ? 100.0f : fEye);
                }
                else if (bCamInterp)
                    kTargetPos = kPrev.target3rdPos + (kCurr.target3rdPos - kPrev.target3rdPos) * fCamAlpha;
                else if (bCurrValid)
                    kTargetPos = kCurr.target3rdPos;
                else
                    kTargetPos = kCamPos;

                const bool bManualVanity = m_kState.isVanityMode && !m_kState.isAutoVanityMode;
                float fAimYaw = 0.0f;
                float fAimPitch = 0.0f;
                if (bManualVanity)
                {
                    const float fBaseHead = bCamInterp ? detail::LerpAngle(kPrev.heading, kCurr.heading, fCamAlpha)
                                                       : (bCurrValid ? kCurr.heading : pPlayer->GetHeading());
                    fAimYaw = detail::Wrap2Pi(
                        fBaseHead + vanityModePos.z + (abApplyVanityLook ? fPendingVanityYaw : 0.0f));
                    fAimPitch = detail::ClampPitch90(
                        vanityModePos.x + (abApplyVanityLook ? fPendingVanityPitch : 0.0f));
                }
                else if (m_kState.isVanityMode && m_kState.isAutoVanityMode)
                {
                    const float fBaseHead = bCamInterp ? detail::LerpAngle(kPrev.heading, kCurr.heading, fCamAlpha)
                                                       : (bCurrValid ? kCurr.heading : pPlayer->GetHeading());
                    const float fAutoZ = bCamInterp
                        ? detail::LerpAngle(kPrev.autoVanityModePos.z, kCurr.autoVanityModePos.z, fCamAlpha)
                        : (bCurrValid ? kCurr.autoVanityModePos.z : autoVanityModePos.z);
                    const float fAutoX = bCamInterp
                        ? (kPrev.autoVanityModePos.x
                              + (kCurr.autoVanityModePos.x - kPrev.autoVanityModePos.x) * fCamAlpha)
                        : (bCurrValid ? kCurr.autoVanityModePos.x : autoVanityModePos.x);
                    fAimYaw = detail::Wrap2Pi(fBaseHead + fAutoZ);
                    fAimPitch = fAutoX;
                }
                else if (abApplyNormalLook)
                {
                    fAimYaw = afLiveHeading;
                    fAimPitch = afLivePitch;
                }
                else
                {
                    fAimYaw = bCamInterp ? detail::LerpAngle(kPrev.heading, kCurr.heading, fCamAlpha)
                                         : (bCurrValid ? kCurr.heading : pPlayer->GetHeading());
                    fAimPitch = bCamInterp ? (kPrev.pitch + (kCurr.pitch - kPrev.pitch) * fCamAlpha)
                                           : (bCurrValid ? kCurr.pitch : pPlayer->GetAngleX());
                }

                NiMatrix3 kBoomRot;
                NiMatrix3 kPitchRot;
                kBoomRot.MakeZRotation(fAimYaw);
                kPitchRot.MakeXRotation(fAimPitch);
                kBoomRot = kBoomRot * kPitchRot;
                const NiPoint3 kBoomDir = kBoomRot * NiPoint3(0.0f, -1.0f, 0.0f);
                const NiPoint3 kGoalPos = kTargetPos + kBoomDir * vanityModePos.y;

                TESObjectCELL* pCurCell = pPlayer->GetParentCell();
                const bool bCurInterior = pCurCell ? pCurCell->GetInterior() : false;
                const UInt32 uiCurCellID = pCurCell ? pCurCell->GetFormID() : 0u;
                const bool bCellChanged = kRenderCam.valid
                    && (kRenderCam.lastInterior != bCurInterior
                        || (bCurInterior
                            && (kRenderCam.lastCell != pCurCell || kRenderCam.lastCellFormID != uiCurCellID)));

                if (kRenderCam.preSnappedVanityExit && !m_kState.pendingManualVanityExit)
                {
                    if (kRenderCam.hasSnapSeq && m_kState.chaseSnapSeq == kRenderCam.lastSnapSeq + 1u)
                        kRenderCam.lastSnapSeq = m_kState.chaseSnapSeq;
                    kRenderCam.preSnappedVanityExit = false;
                }

                const bool bSeqChanged = kRenderCam.hasSnapSeq && (kRenderCam.lastSnapSeq != m_kState.chaseSnapSeq);
                const bool bModeChanged = kRenderCam.valid
                    && (kRenderCam.wasVanity != m_kState.isVanityMode
                        || kRenderCam.wasAutoVanity != m_kState.isAutoVanityMode);
                const bool bHardSnap = bSnapChaseCamera || bSeqChanged || bCellChanged || bModeChanged;
                const bool bSeedFromSim = !kRenderCam.valid && !bHardSnap;

                const bool bHadPrevGoal = kRenderCam.hasPrevGoal && !bHardSnap && !bSeedFromSim && bSequentialFrame;

                if (bHardSnap)
                {
                    kRenderCam.preSnappedVanityExit = m_kState.pendingManualVanityExit;
                    kRenderCam.chasePos = kGoalPos;
                    float fInitDist = bCurrValid ? kCurr.chaseDistance : vanityModePos.y;
                    if (fInitDist < fVanityModeWheelMin.uValue.f)
                        fInitDist = fVanityModeWheelMin.uValue.f;
                    if (fInitDist > fVanityModeWheelMax.uValue.f)
                        fInitDist = fVanityModeWheelMax.uValue.f;
                    kRenderCam.chaseDist = fInitDist;
                }
                else if (bSeedFromSim)
                {
                    if (bManualVanity)
                        kRenderCam.chasePos = kGoalPos;
                    else if (bCamInterp)
                        kRenderCam.chasePos = kPrev.chaseCamPos + (kCurr.chaseCamPos - kPrev.chaseCamPos) * fCamAlpha;
                    else if (bCurrValid)
                        kRenderCam.chasePos = kCurr.chaseCamPos;
                    else
                        kRenderCam.chasePos = chaseCameraPos;

                    float fInitDist = bCamInterp
                        ? (kPrev.chaseDistance + (kCurr.chaseDistance - kPrev.chaseDistance) * fCamAlpha)
                        : (bCurrValid ? kCurr.chaseDistance : fChaseDistance);
                    if (fInitDist < fVanityModeWheelMin.uValue.f)
                        fInitDist = fVanityModeWheelMin.uValue.f;
                    if (fInitDist > fVanityModeWheelMax.uValue.f)
                        fInitDist = fVanityModeWheelMax.uValue.f;
                    kRenderCam.chaseDist = fInitDist;
                }
                else if (bManualVanity)
                {
                    kRenderCam.chasePos = kGoalPos;
                }
                else if ((double)fStepDt > 1e-6)
                {
                    const float fRate = m_kState.isVanityMode ? fChase3rdPersonVanityXYMult.uValue.f
                                                              : fChase3rdPersonXYMult.uValue.f;
                    const double dRate = (double)fRate;
                    const double dRefStep = (double)bhkWorld::QFixedStep();
                    const double dGain60 = dRate * dRefStep;
                    if (dRate > 0.0 && dRefStep > 0.0)
                    {
                        if (dGain60 >= 1.0 || dRate * (double)fStepDt >= 16.0)
                        {
                            kRenderCam.chasePos = kGoalPos;
                        }
                        else
                        {
                            const double dGain = -expm1(log1p(-dGain60) * ((double)fStepDt / dRefStep));
                            const NiPoint3 kMotion = bHadPrevGoal ? (kGoalPos - kRenderCam.prevGoalPos)
                                                                  : NiPoint3::ZERO;
                            const double dTracking = bHadPrevGoal
                                ? (1.0 - dGain - dGain * (1.0 - dGain60) / (dRate * (double)fStepDt))
                                : 0.0;
                            kRenderCam.chasePos = kRenderCam.chasePos
                                + (kGoalPos - kRenderCam.chasePos) * (float)dGain
                                + kMotion * (float)dTracking;
                        }
                    }
                }

                NiPoint3 kDir = kRenderCam.chasePos - kTargetPos;
                float fDesiredDist = kDir.Unitize();
                if (fDesiredDist <= 1e-4f)
                {
                    kDir = kBoomDir;
                    fDesiredDist = vanityModePos.y;
                }
                const NiPoint3 kDesiredCam = kTargetPos + kDir * fDesiredDist;
                const float fHitDist = detail::SphereClipDistance(m_kState, kTargetPos, kDesiredCam, fDesiredDist);
                const float fZoom = fChase3rdPersonZUnitsPerSecond.uValue.f * ((bHardSnap || bSeedFromSim) ? 0.0f : fStepDt);
                if (fHitDist <= kRenderCam.chaseDist)
                    kRenderCam.chaseDist = fHitDist;
                else if (kRenderCam.chaseDist + fZoom > fHitDist)
                    kRenderCam.chaseDist = fHitDist;
                else
                    kRenderCam.chaseDist = kRenderCam.chaseDist + fZoom;
                if (kRenderCam.chaseDist < fVanityModeWheelMin.uValue.f)
                    kRenderCam.chaseDist = fVanityModeWheelMin.uValue.f;
                if (kRenderCam.chaseDist > fVanityModeWheelMax.uValue.f)
                    kRenderCam.chaseDist = fVanityModeWheelMax.uValue.f;

                kCamPos = kTargetPos + kDir * kRenderCam.chaseDist;
                kCamRot = kBoomRot;
                detail::OrthonormalizePureRot(kCamRot);
                const double dHorizDx = (double)kTargetPos.x - (double)kCamPos.x;
                const double dHorizDy = (double)kTargetPos.y - (double)kCamPos.y;
                if (!bManualVanity && (dHorizDx * dHorizDx + dHorizDy * dHorizDy) > 1e-4)
                {
                    detail::AimCameraLookAt(kCamPos, kTargetPos, kCamRot);
                    detail::OrthonormalizePureRot(kCamRot);
                }

                kRenderCam.valid = true;
                kRenderCam.hasFrame = true;
                kRenderCam.wasVanity = m_kState.isVanityMode;
                kRenderCam.wasAutoVanity = m_kState.isAutoVanityMode;
                kRenderCam.hasPrevGoal = true;
                kRenderCam.hasSnapSeq = true;
                kRenderCam.lastSnapSeq = m_kState.chaseSnapSeq;
                kRenderCam.lastFrameCount = m_kState.frameCount;
                kRenderCam.lastCell = pCurCell;
                kRenderCam.lastInterior = bCurInterior;
                kRenderCam.lastCellFormID = uiCurCellID;
                kRenderCam.prevTargetPos = kTargetPos;
                kRenderCam.prevGoalPos = kGoalPos;
            }

            SaveSubtree(m_kState.cameraRoot, true);

            m_kState.cameraRoot->SetTranslate(kCamPos);
            m_kState.cameraRoot->SetRotate(kCamRot);
            m_kState.cameraRoot->Update(0.0f, false);
            if (m_kState.worldCamera)
            {
                m_kState.worldCamera->Update(0.0f, false);
                BSTreeManager::SyncCamera(m_kState.worldCamera);
            }
            m_bMutatedCamera = true;
        }

        struct EntityWalkItem
        {
            NiAVObject* obj;
            NiTransform parentWorld;
        };

        struct BoundWalkFrame
        {
            NiNode* node;
            bool expanded;
        };

        bool m_bActive;
        bool m_bMutatedCamera;
        bool m_bMutatedFOV;
        float m_fOrigFOV;
        PlayerState m_kState;
        std::vector<detail::SavedNode> m_savedNodes;
        std::vector<NiAVObject*> m_walkStack;
        std::vector<EntityWalkItem> m_entityStack;
        std::vector<BoundWalkFrame> m_boundStack;
    };
}

#endif // VIBLIVION

#endif // OBLIVION_MISC_SIMINTERP_H
