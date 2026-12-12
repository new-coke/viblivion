// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterController.h).
#ifndef BSHAVOK_BHKCHARACTERCONTROLLER_H
#define BSHAVOK_BHKCHARACTERCONTROLLER_H

#include "BSHavok/bhkAvoidBox.h"
#include "BSHavok/bhkCharacterListener.h"
#include "BSHavok/bhkCharacterState.h"
#include "BSHavok/bhkCharacterProxy.h"
#include "BSHavok/bhkCollisionFilter.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkShapePhantom.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkConvert.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include <hkcollide/collector/pointcollector/hkRootCdPoint.h>
#include <hkconstraintsolver/simplex/hkSimplexSolver.h>
#include <hkmath/basetypes/hkContactPoint.h>
#include <hkmath/hkMath.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxyCinfo.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxyListener.h>
#include <hkutilities/charactercontrol/hkCharacterControl.h>
#include <hkutilities/charactercontrol/statemachine/hkCharacterContext.h>
#include <hkutilities/charactercontrol/statemachine/hkCharacterState.h>
#include <hkutilities/charactercontrol/statemachine/hkCharacterStateManager.h>
#include "SDK/BSMemory/MemoryHeap.h"
#include "Types.h"

// Enum src: OR PDB
// Type location src: inferred.
enum SHAPE_TYPES
{
    ST_CAPSULE = 0,
    ST_CUSTOM = 0,
    ST_CONVEX = 1,
    ST_NUMTYPES = 2,
    ST_INVALID = 2,
};

// Enum src: OR PDB
// Type location src: inferred.
enum MOVE_RESULTS
{
    MOVE_OK = 0,
    MOVE_ERROR = 1,
    MOVE_HIT = 2,
};

class hkVector4;
class hkWorldObject;

// Construction info of a character controller (QCinfoSize 0xB0): the Havok proxy cinfo plus the phantom filter and the shared state
// manager. Members after the proxy part are unnamed.
// CLASS bhkCharacterControllerCinfo. Name src: OR PDB
class hkCharacterState;
// Type location src: OR PDB.
class bhkCharacterControllerCinfo : public bhkCharacterProxyCinfo  // Name src: OR PDB
{
	friend void bhkRegisterCharacterState(hkCharacterState* apState, hkCharacterStateType aeType);
	friend class bhkCharacterController;
protected:
    // GLOBAL PC1.2.1 0x00BA7A54 XB1.2.1 ? PC1.2 0x00B9C454 PC1.1 0x00B623D4 PC1.0 0x00B488A0 XB1.0 ?. Name src: OR PDB
    static hkCharacterStateManager* pDefaultManager;

public:
    // Drops the reference the cinfo class holds on the shared state manager.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008905B0 XB1.2.1 ? PC1.2 0x006E89A0 PC1.1 0x007192E0 PC1.0 0x0071A540 XB1.0 ?.
    static void ReleaseDefaultManager();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00890C00 XB1.2.1 0x82799560 PC1.2 0x006E9010 PC1.1 0x00719890 PC1.0 0x0071AB60 XB1.0 ?.
    bhkCharacterControllerCinfo(bool abDefaultStates);
    // Stores the state manager.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00890560 XB1.2.1 0x82798F38 PC1.2 0x006E8950 PC1.1 0x00719290 PC1.0 0x0071A4F0 XB1.0 ?.
    void SetManager(hkCharacterStateManager* apManager);
    // Releases the state manager; the shape reference goes with the member.
    // FUNCTION PC1.2.1 0x00890F70 XB1.2.1 0x82799990 PC1.2 0x006E9380 PC1.1 0x00719BC0 PC1.0 0x0071AE90 XB1.0 ?.
    ~bhkCharacterControllerCinfo();
    // Replaces the referenced shape at +8C with reference counting.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00608AE0 XB1.2.1 ? PC1.2 0x00608910 PC1.1 0x005F85C0 PC1.0 0x005F8690 XB1.0 ?.
    void SetShape(bhkShape* apShape);
    // Sets the start position, converted to Havok units.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPosition(const NiPoint3& arPos)
    {
        m_position(0) = NI2HK(arPos.x);
        m_position(1) = NI2HK(arPos.y);
        m_position(2) = NI2HK(arPos.z);
    }

    NiAVObject* pObject;            // 70. Name src: OR PDB
    CFilter iColFilter;             // 74. Name src: OR PDB
    class bhkWorld* pWorld;         // 78
    float fAcrobatics;              // 7C. Name src: OR PDB
    float fGravity;                 // 80. Name src: OR PDB
    bool bAvoidBox;                 // 84. Name src: OR PDB
    bool bUseDefaultShape;          // 85. Name src: OR PDB
protected:
    hkCharacterStateType eStartState;             // 88. Name src: OR PDB
    NiPointer<bhkShape> spShape;    // 8C. Name src: OR PDB
    hkCharacterStateManager* pManager; // 90. Name src: OR PDB
    float fStepHeight;              // 94. Name src: OR PDB
    float fScale;                   // 98. Name src: OR PDB
    SHAPE_TYPES eShapeType;         // 9C. Name src: OR PDB
    UInt32 iPriority;               // A0. Name src: OR PDB

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float QScaledStepHeight();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    SHAPE_TYPES QShapeType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetColFilter(COL_LAYER aeLayer, SInt32 aiGroup) { iColFilter.Init(aeLayer, aiGroup, P_OTHER); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetObject(NiAVObject* apObject) { pObject = apObject; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAvoidBox(bool abAvoidBox) { bAvoidBox = abAvoidBox; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QAvoidBox() { return bAvoidBox; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAcrobatics(float afAcrobatics) { fAcrobatics = afAcrobatics; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float QAcrobatics() { return fAcrobatics; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetGravity(float afGravity) { fGravity = afGravity; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float QGravity() { return fGravity; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStartState(hkCharacterStateType aeState) { eStartState = aeState; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkCharacterStateType GetStartState() { return (hkCharacterStateType)eStartState; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkShape* QShape();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetShapeType(SHAPE_TYPES aeType) { eShapeType = aeType; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkCharacterStateManager* QManager() { return pManager; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetStepHeight(float afHeight) { fStepHeight = afHeight; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float QStepHeight() { return fStepHeight; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetScale(float afScale) { fScale = afScale; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float QScale();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPriority(UInt32 aiPriority) { iPriority = aiPriority; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 QPriority() { return iPriority; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkWorld* QWorld() { return pWorld; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QUseDefaultShape() const { return bUseDefaultShape; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 QColFilter() const { return iColFilter.iFilter; }
};

// Parameters of bhkCharacterController::Move.
// Type location src: FNV PDB.
// CLASS MoveData. Name src: OR PDB
struct MoveData
{
    float fTime;                    // 00. Name src: OR PDB
    NiPoint3 Angle;                 // 04. Name src: OR PDB
    NiPoint3 Displacement;          // 10. Name src: OR PDB
    UInt32 iMoveDirection;          // 1C. Name src: OR PDB
};

// CLASS bhkCharacterController. Name src: EXE
class MobileObject;
struct AVOID_HIT_DATA;
class NiNode;
// Type location src: OR PDB.
class bhkCharacterController : public bhkCharacterProxy, public hkCharacterContext, public bhkCharacterListener, public hkSurfaceInfo
{
	friend void DrawHitData(class Actor* apObject, AVOID_HIT_DATA* apHitData, NiNode* apParent);
	friend void InitHavokSystem();
	friend class Actor;
	friend class PathAvoider;
	friend class PathHigh;
	friend class PlayerCharacter;
	friend class Script;
	friend class TES;
	friend class bhkCharacterStateFlying;
	friend class bhkCharacterStateSwimming;
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum REFERENCE_SLOTS
    {
        MOBOBJECT = 1000,
        NiOBJECT = 1001,
    };
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum CHARACTER_SIZE
    {
        CS_NORMAL = 0,
        CS_SIZED = 1,
        CS_SIZING = 2,
    };
protected:
    // GLOBAL PC1.2.1 0x00B2E780 XB1.2.1 ? PC1.2 0x00B24598 PC1.1 0x00AE615C PC1.0 0x00AD0B4C XB1.0 ?. Name src: OR PDB
    static float fCalculatePitchTimeOut;
    // GLOBAL PC1.2.1 0x00B2E77C XB1.2.1 ? PC1.2 0x00B24594 PC1.1 0x00AE6158 PC1.0 0x00AD0B48 XB1.0 ?. Name src: OR PDB
    static float fMaxSlopeDefault;
    // GLOBAL PC1.2.1 0x00B2E784 XB1.2.1 ? PC1.2 0x00B2459C PC1.1 0x00AE6160 PC1.0 0x00AD0B50 XB1.0 ?. Name src: OR PDB
    static float fMultipleStepSpeedSquared;
    // Jump settings in Havok units, set by InitHavokSystem.
    // GLOBAL PC1.2.1 0x00BA7A60 XB1.2.1 ? PC1.2 0x00B9C460 PC1.1 0x00B623E0 PC1.0 0x00B488AC XB1.0 ?. Name src: OR PDB
    static float fJumpMoveBase;
    // GLOBAL PC1.2.1 0x00B2E76C XB1.2.1 ? PC1.2 0x00B24584 PC1.1 0x00AE6148 PC1.0 0x00AD0B38 XB1.0 ?. Name src: OR PDB
    static float fJumpMoveMult;
    // GLOBAL PC1.2.1 0x00B2E770 XB1.2.1 ? PC1.2 0x00B24588 PC1.1 0x00AE6150 PC1.0 0x00AD0B40 XB1.0 ?. Name src: OR PDB
    static float fJumpDoubleMult;
    // GLOBAL PC1.2.1 0x00B2E774 XB1.2.1 ? PC1.2 0x00B2458C PC1.1 0x00AE6150 PC1.0 0x00AD0B40 XB1.0 ?. Name src: OR PDB
    static float fJumpDoubleSkill;
    // GLOBAL PC1.2.1 0x00B2E778 XB1.2.1 ? PC1.2 0x00B24590 PC1.1 0x00AE6154 PC1.0 0x00AD0B44 XB1.0 ?. Name src: OR PDB
    static float fJumpFallVelocityMin;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void SetJumpFallVelocityMin(float afVelocity);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static float QJumpFallVelocityMin();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetJumpMoveGain();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00893200 XB1.2.1 0x8279C150 PC1.2 0x006EB610 PC1.1 0x0071BE80 PC1.0 0x0071D160 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);

protected:
    // GLOBAL PC1.2.1 0x00BA7A64 XB1.2.1 ? PC1.2 0x00B9C464 PC1.1 0x00B623E4 PC1.0 0x00B488B0 XB1.0 ?. Name src: OR PDB
    static NiPointer<bhkShape> spDefaultConvexShape;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00891010 XB1.2.1 ? PC1.2 0x006E9420 PC1.1 0x00719C50 PC1.0 0x0071AF30 XB1.0 ?.
    static void ReleaseDefaultShape();
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum CHARACTER_FLAGS
    {
        HITVERTICAL = 0x20,
        HITSTEPS = 0x40,
        HITDAMAGE = 0x80,
        HITFLAGS = 0xe0,
        SUPPORT = 0x100,
        SUPPORT2 = 0x200,
        CANJUMP = 0x400,
        CHASEBIP = 0x800,
        FOLLOWRAGDOLL = 0x1000,
        JUMPING = 0x2000,
        NOTPUSHABLE = 0x4000,
        DEBUGDISP = 0x8000,
        CHECKSUPPORT = 0x10000,
        ON_ELEVATOR = 0x20000,
        FAR_AWAY = 0x40000,
        PROJECTILE = 0x80000,
        QUICK_SIMULATE = 0x100000,
    };
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkCharacterStateType GetState() const { return getState(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkCharacterState* GetCurrentState() { return static_cast<bhkCharacterState*>(m_stateManager->getState(m_currentState)); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008903D0 XB1.2.1 0x82798E08 PC1.2 0x006E87D0 PC1.1 0x00719140 PC1.0 0x0071A3C0 XB1.0 ?.
    bool QUseZ() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QNoAcrobatics() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ResetCalculatePitchTimer() { fCalculatePitchTimer = 0.0f; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QShouldCalulatePitch() { return !(0.0f < fCalculatePitchTimer); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float QPitch() { return fPitchAngle; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPitchMult(float afMult) { fPitchMult = afMult; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearPush()
    {
        if (iPushCount)
        {
            PushDelta.setZero4();
            iPushCount = 0;
        }
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddPushDelta(hkVector4& arDelta)
    {
        PushDelta.add4(arDelta);
        iPushCount++;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QIsSwimming() const { return getState() == HK_CHARACTER_USER_STATE_0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QIsFlying() const { return getState() == HK_CHARACTER_FLYING; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWaterHeight(float afHeight) { fWaterHeight = afHeight; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float QDamageTime() { return fDamageTime; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QHitDamage();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetHitDamage(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QSupported() const { return GetFlag(SUPPORT); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSupported(bool abSet) { if (abSet) SetFlag(SUPPORT, true); else ClearFlag(SUPPORT); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QSupported2() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSupported2(bool abSet);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QCanJump() const { return GetFlag(CANJUMP); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCanJump(bool abSet) { if (abSet) SetFlag(CANJUMP, true); else ClearFlag(CANJUMP); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QChaseBip() const { return GetFlag(CHASEBIP); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QCheckSupport() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCheckSupport(bool abSet) { if (abSet) SetFlag(CHECKSUPPORT, true); else ClearFlag(CHECKSUPPORT); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QOnElevator() const { return GetFlag(ON_ELEVATOR); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QFarAway() const { return GetFlag(FAR_AWAY); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFarAway(bool abSet) { if (abSet) SetFlag(FAR_AWAY, true); else ClearFlag(FAR_AWAY); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QProjectile() const { return GetFlag(PROJECTILE); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetProjectile(bool abSet) { if (abSet) SetFlag(PROJECTILE, true); else ClearFlag(PROJECTILE); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool QQuickSimulate() const;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetQuickSimulate(bool abSet) { if (abSet) SetFlag(QUICK_SIMULATE, true); else ClearFlag(QUICK_SIMULATE); }

    // Allocated 16-byte aligned with the pad byte stored in front of the object.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void* operator new(size_t uiSize)
    {
        char* pRaw = (char*)g_formHeap.AllocateMemory(uiSize + 0x10, 1);
        UInt8 ucPad = 0x10 - ((UInt8)(uintptr_t)pRaw & 0xF);
        pRaw += ucPad;
        pRaw[-1] = ucPad;
        return pRaw;
    }
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    static void operator delete(void* Ptr)
    {
        if (Ptr)
            g_formHeap.FreeIfNotNull((UInt8*)Ptr - ((UInt8*)Ptr)[-1]);
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0060D910 XB1.2.1 0x8239EC38 PC1.2 0x0060D750 PC1.1 0x005FD4D0 PC1.0 0x005FD5A0 XB1.0 ?.
    virtual UInt32 QCinfoSize();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00891050 XB1.2.1 0x82799C90 PC1.2 0x006E9460 PC1.1 0x00719C90 PC1.0 0x0071AF70 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Builds the phantom from the cinfo, adds it to the world and hooks the character listener into the Havok proxy.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00897040 XB1.2.1 0x8279FED0 PC1.2 0x006EF490 PC1.1 0x0071FB70 PC1.0 0x00720E50 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // Per-frame character update: moves the proxy by the requested velocity through the character states.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00896000 XB1.2.1 0x8279EAE8 PC1.2 0x006EE450 PC1.1 0x0071EA50 PC1.0 0x0071FD30 XB1.0 ?.
    virtual MOVE_RESULTS Move(MoveData& arData);
    // Passes the Havok position of the controller, with the value in w, and an argument to the object at 368.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00891230 XB1.2.1 0x8279A230 PC1.2 0x006E9640 PC1.1 0x00719E70 PC1.0 0x0071B150 XB1.0 ?.
    virtual void MoveAvoidBox(UInt32 aiMoveDirection, float afAngle);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008935D0 XB1.2.1 0x8279C1B0 PC1.2 0x006EB9E0 PC1.1 0x0071C210 PC1.0 0x0071D4F0 XB1.0 ?.
    virtual void BuildDisplayGeometry(NiNode* apNode);
    // FUNCTION PC1.2.1 0x00893040 XB1.2.1 0x82799A58 PC1.2 0x006EB450 PC1.1 0x0071BCE0 PC1.0 0x0071CFC0 XB1.0 ?.
    virtual ~bhkCharacterController();

    // Current position in world units.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x005E1500 XB1.2.1 0x823956E8 PC1.2 0x005E1390 PC1.1 0x005D1B20 PC1.0 0x005D1CB0 XB1.0 ?.
    void GetPosition(NiPoint3& arPos);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008913C0 XB1.2.1 0x8279A3D0 PC1.2 0x006E97D0 PC1.1 0x00719FB0 PC1.0 0x0071B290 XB1.0 ?.
    float GetRadius();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x005EA350 XB1.2.1 0x82395770 PC1.2 0x005EA190 PC1.1 0x005D5FE0 PC1.0 0x005D6130 XB1.0 ?.
    void SetCollisionGroup(UInt32 aiGroup);
    // Called by MobileObject.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00894BD0 XB1.2.1 0x8279DA98 PC1.2 0x006ED020 PC1.1 0x0071D870 PC1.0 0x0071EB50 XB1.0 ?.
    void SetRadius(float afRadius);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008927E0 XB1.2.1 0x827992A8 PC1.2 0x006EABF0 PC1.1 0x0071B430 PC1.0 0x0071C710 XB1.0 ?.
    void SetAvoidBoxEnabled(bool abTF);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00893950 XB1.2.1 0x8279C568 PC1.2 0x006EBD60 PC1.1 0x0071C550 PC1.0 0x0071D830 XB1.0 ?.
    void KillDisplayGeometry();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00895060 XB1.2.1 0x8279DEC0 PC1.2 0x006ED4B0 PC1.1 0x0071DCA0 PC1.0 0x0071EF80 XB1.0 ?.
    void SetWorld(bhkWorld* apWorld);
    // Commits a pending state request into the character state.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00890720 XB1.2.1 ? PC1.2 0x006E8B10 PC1.1 0x00719430 PC1.0 0x0071A690 XB1.0 ?.
    void UpdateState();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00890700 XB1.2.1 ? PC1.2 0x006E8AF0 PC1.1 0x00719410 PC1.0 0x0071A670 XB1.0 ?.
    void Jump(float afHeight);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00452A10 XB1.2.1 0x8218CCE0 PC1.2 0x004529F0 PC1.1 0x0044CBD0 PC1.0 0x0044CD30 XB1.0 ?.
    void SetPosition(const NiPoint3& arPos);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00892D90 XB1.2.1 0x8279BDC0 PC1.2 0x006EB1A0 PC1.1 0x0071BA10 PC1.0 0x0071CCF0 XB1.0 ?.
    bool CheckInsideOfObject();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008949C0 XB1.2.1 0x8279D630 PC1.2 0x006ECE10 PC1.1 0x0071D670 PC1.0 0x0071E950 XB1.0 ?.
    bool CheckGoodPos(const NiPoint3& arPosition, bool abCheckDangerous, bool abCheckActors, bool abCheckGround);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkShapePhantom* GetShapePhantom() { return spShapePhantom; }
    // Defined in InterfaceManager.cpp.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0057E270 XB1.2.1 0x822E0DA0 PC1.2 0x0057E1A0 PC1.1 0x00570F70 PC1.0 0x00571200 XB1.0 ?.
    CFilter GetCollisionFilter();
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00694FC0 XB1.2.1 ? PC1.2 0x00694BB0 PC1.1 0x0067DEB0 PC1.0 0x0067E1D0 XB1.0 ?.
    void SetCollisionFilter(CFilter aiFilter)
    {
        bhkWorldObject* pObject = (bhkWorldObject*)(bhkShapePhantom*)spShapePhantom;
        if (pObject)
        {
            pObject->SetCollisionFilter(aiFilter);
            pObject->UpdateCFilter();
        }
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00608B30 XB1.2.1 ? PC1.2 0x00608960 PC1.1 0x005F8610 PC1.0 0x005F86E0 XB1.0 ?.
    UInt32 GetCollisionGroup()
    {
        if (spShapePhantom)
        {
            hkWorldObject* pHk = (hkWorldObject*)spShapePhantom->GethkObject();
            hkCollidable* pCollidable = pHk ? pHk->getCollidable() : 0;
            return (pCollidable ? pCollidable->getCollisionFilterInfo() : 0) >> 16;
        }
        return 0;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x004D9A50 XB1.2.1 ? PC1.2 0x004D9A50 PC1.1 0x004CF5E0 PC1.0 0x004CF800 XB1.0 ?.
    void SetPhantomObject(UInt32 auiNode);
    // Whether the state machine is in state 5.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x005E1550 XB1.2.1 ? PC1.2 0x005E13E0 PC1.1 - PC1.0 - XB1.0 ?.
    bool IsSwimming();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x005EA2F0 XB1.2.1 ? PC1.2 0x005EA130 PC1.1 0x005D5F80 PC1.0 0x005D60D0 XB1.0 ?.
    void SetFarAwayFlag(bool abFarAway);

    // Folds the velocity modifier into the accumulated velocity, or clears it when the modifier is zero.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00890970 XB1.2.1 ? PC1.2 0x006E8D60 PC1.1 0x00719640 PC1.0 0x0071A8A0 XB1.0 ?.
    void ApplyVelocityMod();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x005EA320 XB1.2.1 ? PC1.2 0x005EA160 PC1.1 0x005D5FB0 PC1.0 0x005D6100 XB1.0 ?.
    void SetQuickSimulateFlag(UInt8 aucQuickSimulate);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00531E00 XB1.2.1 ? PC1.2 0x00531A50 PC1.1 0x005267A0 PC1.0 0x00526CD0 XB1.0 ?.
    NiPoint3* GetProxyPosition();
    // Applies a force.
    // Takes up to afMax of the pending amount at 308, adds the matching share of the rate at 304 to afValue and decays the rate.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008908E0 XB1.2.1 ? PC1.2 0x006E8CD0 PC1.1 0x007195C0 PC1.0 0x0071A820 XB1.0 ?.
    float ApplyRotationModifier(float afOldRotation, float afDeltaTime);
    // Advances the airborne timers by the step time; the second restarts unless a fall is in progress.
    // Wakes the controller towards a direction.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0064B3A0 XB1.2.1 0x82403D20 PC1.2 0x0064B010 PC1.1 0x00637130 PC1.0 0x006373A0 XB1.0 ?.
    void SetLinearVelocity(const NiPoint3* apDirection);
    // Zeroes the proxy velocity.
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearVelocity() { SetLinearVelocity(&NiPoint3::ZERO); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00890740 XB1.2.1 ? PC1.2 0x006E8B30 PC1.1 0x00719450 PC1.0 0x0071A6B0 XB1.0 ?.
    void UpdateDamage();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008907A0 XB1.2.1 0x827991A0 PC1.2 0x006E8B90 PC1.1 0x007194B0 PC1.0 0x0071A710 XB1.0 ?.
    void SetVelocityModifier(const NiPoint3& arVelocity, float afTime);
    // Position of the controller as a Havok vector.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00891440 XB1.2.1 0x8279A450 PC1.2 0x006E9850 PC1.1 0x0071A010 PC1.0 0x0071B2F0 XB1.0 ?.
    void GetPosition(hkVector4& arPos);
    // Adds an integer property to the attached world object unless it already has the key.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008910F0 XB1.2.1 0x82799D20 PC1.2 0x006E9500 PC1.1 0x00719D30 PC1.0 0x0071B010 XB1.0 ?.
    void SetBSReference(UInt32 auiKey, void* apObject);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMOBObject(void* apObject) { SetBSReference(0x3E8, apObject); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearManifold();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class bhkWorld* GetWorld()
    {
        hkShapePhantom* pPhantom = (this && phkObject) ? static_cast<ahkCharacterProxy*>(phkObject)->getShapePhantom() : 0;
        ahkWorld* pHkWorld = (ahkWorld*)pPhantom->getWorld();
        return pHkWorld ? pHkWorld->GetbhkWorld() : 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline NiAVObject* GetNiObject()
    {
        bhkWorldObject* pHolder = (bhkWorldObject*)(bhkShapePhantom*)spShapePhantom;
        return pHolder ? pHolder->GetAVObject(0) : 0;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void SetNiObject(NiAVObject* apObject)
    {
        if (spShapePhantom)
            spShapePhantom->SetAVObject(apObject, 0);
    }

    hkVector4 Direction;            // 290 Name src: OR PDB
    hkCharacterStateType eWantState;                  // 2A0. Name src: OR PDB
    UInt8 pad2A4[0x2B0 - 0x2A4];    // 2A4. Name src: inferred
    hkVector4 UpVec;                // 2B0 Name src: OR PDB
    hkVector4 ForwardVec;           // 2C0 Name src: OR PDB
    hkStepInfo StepInfo;            // 2D0 Name src: OR PDB
    hkVector4 OutVelocity;          // 2E0 Name src: OR PDB
    hkVector4 VelocityMod;          // 2F0 Name src: OR PDB
    float fVelocityTime;  // 300. Name src: OR PDB
    float fRotMod;  // 304. Name src: OR PDB
    float fRotModTime;  // 308. Name src: OR PDB
    float fCalculatePitchTimer;  // 30C. Name src: OR PDB
    float fAcrobatics;  // 310. Name src: OR PDB
    float fCenter;  // 314. Name src: OR PDB
    float fWaterHeight;  // 318. Name src: OR PDB
    float fJumpHeight;  // 31C. Name src: OR PDB
    float fDamageTime;  // 320. Name src: OR PDB
    float fFallTime;  // 324. Name src: OR PDB
    float fGravity;  // 328. Name src: OR PDB
    float fPitchAngle;  // 32C. Name src: OR PDB
    float fPitchMult;  // 330. Name src: OR PDB
    float fScale;  // 334. Name src: OR PDB
    float fSwimFloatHeight;  // 338. Name src: OR PDB
    float fActorHeight;  // 33C. Name src: OR PDB
protected:
    hkVector4 RotCenter;  // 340. Name src: OR PDB
    hkVector4 PushDelta;           // 350 push from other characters, summed. Name src: OR PDB
    UInt32 iPushCount;             // 360. Name src: OR PDB
    NiPointer<bhkShapePhantom> spShapePhantom;  // 364. Name src: OR PDB
    NiPointer<bhkAvoidBox> spAvoidBox;  // 368. Name src: OR PDB
    SHAPE_TYPES eShapeType;         // 36C index of the current shape; SetShapeType compares and indexes spShapes by it. Name src: OR PDB
    SHAPE_TYPES eSizedShapeType;    // 370 shape saved while ChangeSize runs. Name src: OR PDB
    NiPointer<bhkShape> spShapes[2]; // 374. Name src: OR PDB
public:
    UInt8 pad37C[0x380 - 0x37C];    // 37C. Name src: inferred
protected:
    hkVector4 FrontBack[2];             // 380 world ends of the touched capsule axis (flag mode), raised by the radius. Name src: OR PDB
    float fRadius;                   // 3A0 size the shape change settles at. Name src: OR PDB
    float fHeight;                   // 3A4. Name src: OR PDB
    float fDestRadius;                   // 3A8 target capsule radius. Name src: OR PDB
    CHARACTER_SIZE eSize;          // 3AC size change state (2 = growing/shrinking). Name src: OR PDB
    UInt32 iPriority;                  // 3B0. Name src: OR PDB
    SInt32 iSupportCount;                  // 3B4. Name src: OR PDB
    bhkRigidBody* pSupportBody;                 // 3B8. Name src: OR PDB
    hkArray<hkRootCdPoint> LastManifold; // 3BC contact cache, preallocated for 5 points. Name src: OR PDB
#ifdef TES4_FPS_UNLOCK
    float fHighFpsLandingTime;
    float fHighFpsLandingVelZ;
#endif

public:
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00897230 XB1.2.1 0x827A0098 PC1.2 0x006EF680 PC1.1 0x0071FD80 PC1.0 0x00721060 XB1.0 ?.
    bhkCharacterController(bhkCharacterControllerCinfo* arInfo);
protected:
    // Swaps the shape of the wrapped phantom, removing and re-adding it to its world.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00890660 XB1.2.1 0x82799040 PC1.2 0x006E8A50 PC1.1 0x00719380 PC1.0 0x0071A5E0 XB1.0 ?.
    bool SetShape(bhkShape* apShape, const hkVector4& apPos);
    // Updates the two world ends of the touched capsule axis (flag mode).
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00891780 XB1.2.1 0x8279A7B0 PC1.2 0x006E9B90 PC1.1 0x0071A340 PC1.0 0x0071B620 XB1.0 ?.
    void InitFrontBack();
public:
    // Sets the capsule radius, moving both end points so the outer extent stays put.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008912A0 XB1.2.1 0x8279A2B0 PC1.2 0x006E96B0 PC1.1 0x00719ED0 PC1.0 0x0071B1B0 XB1.0 ?.
    void SetSize(float afRadius);
protected:
    // Records the supporting material, filter group and position of the touched body.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00891850 XB1.2.1 0x8279A8A0 PC1.2 0x006E9C60 PC1.1 0x0071A3F0 PC1.0 0x0071B6D0 XB1.0 ?.
    void SetSupportMaterial(const struct hkRootCdPoint& apPoint);

public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00890BA0 XB1.2.1 0x827994A8 PC1.2 0x006E8FB0 PC1.1 0x00719830 PC1.0 0x0071AAD0 XB1.0 ?.
    bhkShape* GetShape();
    // Controller reference point for the contact tests.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008914C0 XB1.2.1 0x8279A4D0 PC1.2 0x006E98D0 PC1.1 0x0071A0B0 PC1.0 0x0071B390 XB1.0 ?.
    void GetPositionNoMark(hkVector4& arPos);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008919A0 XB1.2.1 0x8279AA58 PC1.2 0x006E9DB0 PC1.1 0x0071A530 PC1.0 0x0071B810 XB1.0 ?.
    bool NotConvexStep(const struct hkRootCdPoint& arPoint);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00891CC0 XB1.2.1 0x8279ADA8 PC1.2 0x006EA0D0 PC1.1 0x0071A820 PC1.0 0x0071BB00 XB1.0 ?.
    bool NotStep(const struct hkRootCdPoint& arPoint);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00895190 XB1.2.1 0x8279E078 PC1.2 0x006ED5E0 PC1.1 0x0071DDC0 PC1.0 0x0071F0A0 XB1.0 ?.
    void InitShapes(bhkCharacterControllerCinfo* arInfo);
    // Name src: OR PDB
    void InitShapes(NiPoint3&, float, float);
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00894940 XB1.2.1 0x8279D578 PC1.2 0x006ECD90 PC1.1 0x0071D5F0 PC1.0 0x0071E8D0 XB1.0 ?.
    void SetShapeType(SHAPE_TYPES aeType);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00894C70 XB1.2.1 0x8279DB48 PC1.2 0x006ED0C0 PC1.1 0x0071D910 PC1.0 0x0071EBF0 XB1.0 ?.
    void ChangeSize(float afTime);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00891160 XB1.2.1 0x8279A118 PC1.2 0x006E9570 PC1.1 0x00719DA0 PC1.0 0x0071B080 XB1.0 ?.
    class NiAVObject* FindDisplayGeometry();
    // Moves the proxy so that the controller lands on the given position.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00891560 XB1.2.1 0x8279A590 PC1.2 0x006E9970 PC1.1 0x0071A130 PC1.0 0x0071B410 XB1.0 ?.
    void SetPosition(const hkVector4& arPosition);
    // Keeps the larger-magnitude rate at 304 together with its amount at 308.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00890890 XB1.2.1 ? PC1.2 0x006E8C80 PC1.1 0x00719580 PC1.0 0x0071A7E0 XB1.0 ?.
    void SetRotationModifier(float afRotationMod, float afTime);
protected:
    // Drops a stored contact point by 25 units and raises it back by the unobstructed share of a downward ray cast.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008915F0 XB1.2.1 0x8279A608 PC1.2 0x006E9A00 PC1.1 0x0071A1E0 PC1.0 0x0071B4C0 XB1.0 ?.
    bool FindSupportPoint(UInt32 aiIndex, hkVector4& apOut);
    // Smooths the slope angle between the two foot ray heights (+240, +244) into +32C.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008939B0 XB1.2.1 0x8279C5D8 PC1.2 0x006EBDC0 PC1.1 0x0071C5B0 PC1.0 0x0071D890 XB1.0 ?.
    void CalculatePitch();
public:
    // Advances the phantom by its velocity over the step, sweeping it through the world and reporting the touched contacts to the
    // listener when the sweep flag (bit 13h of +1F4) is set.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00894E80 XB1.2.1 0x8279DD28 PC1.2 0x006ED2D0 PC1.1 0x0071DAD0 PC1.0 0x0071EDB0 XB1.0 ?.
    void MoveAsProjectile(float afDelta);
    // True when the phantom overlaps a body of a layer outside the ignored set.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00895F00 XB1.2.1 0x8279D928 PC1.2 0x006EE350 PC1.1 0x0071E960 PC1.0 0x0071FC40 XB1.0 ?.
    bool CheckPenetration();
    // Reads the pointer property stored under a key on a Havok world object.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00891130 XB1.2.1 0x82799D78 PC1.2 0x006E9540 PC1.1 0x00719D70 PC1.0 0x0071B050 XB1.0 ?.
    static void* FindBSReference(unsigned int aiKey, hkPhantom* apPhantom);
    // Overrides of the bhkCharacterListener virtuals;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00893B90 XB1.2.1 0x8279C770 PC1.2 F0x006EBFA0 PC1.1 0x0071C760 PC1.0 0x0071DA40 XB1.0 ?.
    virtual void processConstraintsCallback(const hkArray<hkRootCdPoint>& arManifold, hkSimplexSolverInput& arInput);
protected:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00892870 XB1.2.1 0x8279B910 PC1.2 0x006EAC80 PC1.1 0x0071B4B0 PC1.0 0x0071C790 XB1.0 ?.
    virtual void characterInteractionCallback(hkCharacterProxy* apProxy, hkCharacterProxy* apOtherProxy, const hkContactPoint& arContact);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00892570 XB1.2.1 0x8279B6D8 PC1.2 0x006EA980 PC1.1 0x0071B1B0 PC1.0 0x0071C490 XB1.0 ?.
    virtual void objectInteractionCallback(hkCharacterProxy* apProxy, const hkCharacterObjectInteractionEvent& arInput, hkCharacterObjectInteractionResult& arOutput);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float QFallTime() { return fFallTime; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float QSwimFloatHeight() const { return fSwimFloatHeight; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkVector4& QRotCenter();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 QWantState() const { return eWantState; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float QJumpHeight() const { return fJumpHeight; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float QPitchAngle() const { return fPitchAngle; }
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float QWaterHeight() const { return fWaterHeight; }
};

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x00452A10 XB1.2.1 0x8218CCE0 PC1.2 0x004529F0 PC1.1 0x0044CBD0 PC1.0 0x0044CD30 XB1.0 ?.
inline void bhkCharacterController::SetPosition(const NiPoint3& arPos)
{
    hkVector4 hkp;
    hkp(0) = NI2HK(arPos.x);
    hkp(1) = NI2HK(arPos.y);
    hkp(2) = NI2HK(arPos.z);
    SetPosition(hkp);
}


// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x005EA350 XB1.2.1 0x82395770 PC1.2 0x005EA190 PC1.1 0x005D5FE0 PC1.0 0x005D6130 XB1.0 ?.
inline void bhkCharacterController::SetCollisionGroup(UInt32 aiGroup)
{
    if (spShapePhantom)
        ((bhkWorldObject*)(bhkShapePhantom*)spShapePhantom)->SetCollisionGroup(aiGroup);
    if (spAvoidBox)
        ((bhkWorldObject*)(bhkAvoidBox*)spAvoidBox)->SetCollisionGroup(aiGroup);
}


#endif
