// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/AI/MobileObject.h).
#ifndef TESSHARED_MOBILEOBJECT_H
#define TESSHARED_MOBILEOBJECT_H

#include "BSHavok/bhkCollisionFilter.h"
#include "TESShared/TESObjectREFR.h"

class BaseProcess;
class bhkCharacterController;
class TESGameSoundHandle;

// A reference that can move and has an AI process.
// CLASS MobileObject. Name src: EXE
// windows.h maps PlaySound to PlaySoundA; keep the source name.
#undef PlaySound

// Type location src: OR PDB.
class MobileObject : public TESObjectREFR
{
    friend int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd);
    friend void SpeakCombatTopic(TESGameSoundHandle** appHandle, Actor* apActor, Actor* apTarget, UInt32 aiDialogueTopic, bool abInterrupt);
    friend class InventoryChanges;
    friend class TESSaveLoadGame;
    friend class ContainerMenu;
    friend class MiddleHighProcess;
    friend class PathBuilder;
    friend class ProcessLists;
    friend class TESNPC;
    friend class TESObjectDOOR;
    friend class TESObjectREFR;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetRotation(const NiPoint3& aRotation) { SetAngleOnReference(aRotation); }
    // FUNCTION PC1.2.1 0x00659990 XB1.2.1 ? PC1.2 0x006594C0 PC1.1 0x00645150 PC1.0 0x00645390 XB1.0 ?.
    MobileObject();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065B750 XB1.2.1 0x82406658 PC1.2 0x0065B280 PC1.1 0x00646E20 PC1.0 0x00647030 XB1.0 ?.
    void InitHavok();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00659BC0 XB1.2.1 0x82407140 PC1.2 0x006596F0 PC1.1 0x006456C0 PC1.0 0x00645900 XB1.0 ?.
    void DeleteCurrentProcess();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006599D0 XB1.2.1 0x82405948 PC1.2 0x00659500 PC1.1 0x00645240 PC1.0 0x00645480 XB1.0 ?.
    float GetLastDateProcessed();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00659C90 XB1.2.1 0x82407410 PC1.2 0x006597C0 PC1.1 0x00645770 PC1.0 0x006459B0 XB1.0 ?.
    virtual void LoadGame(UInt32 mask, UInt32 unk);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065A780 XB1.2.1 0x82407808 PC1.2 0x0065A2B0 PC1.1 0x006459F0 PC1.0 0x00645C30 XB1.0 ?.
    virtual void InitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065BA90 XB1.2.1 0x824078A8 PC1.2 0x0065B5C0 PC1.1 0x00647130 PC1.0 0x00647340 XB1.0 ?.
    virtual void FinishInitLoadGame(UInt32 aiFlags, UInt32 aiOldFlags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065A7F0 XB1.2.1 0x82407B28 PC1.2 0x0065A320 PC1.1 0x00645A50 PC1.0 0x00645C90 XB1.0 ?.
    virtual void Revert(UInt32 arg);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00659BE0 XB1.2.1 0x824072F8 PC1.2 0x00659710 PC1.1 0x006456E0 PC1.0 0x00645920 XB1.0 ?.
    virtual UInt16 GetSaveSize(UInt32 mask);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00659C30 XB1.2.1 0x82407368 PC1.2 0x00659760 PC1.1 0x00645720 PC1.0 0x00645960 XB1.0 ?.
    virtual void SaveGame(UInt32 mask);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065AA60 XB1.2.1 0x82407F88 PC1.2 0x0065A590 PC1.1 0x006462B0 PC1.0 0x006464C0 XB1.0 ?.
    virtual void SetDelete(bool set);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065AB80 XB1.2.1 0x82406428 PC1.2 0x0065A6B0 PC1.1 0x00645FF0 PC1.0 0x00646220 XB1.0 ?.
    virtual bool DetachHavok();                                   // 51
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00659F30 XB1.2.1 0x82408228 PC1.2 0x00659A60 PC1.1 0x00645C40 PC1.0 0x00645E80 XB1.0 ?.
    virtual NiAVObject* Load3D();                                     // 53
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsMobileObject() { return true; }                    // 62
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065A330 XB1.2.1 0x82406360 PC1.2 0x00659E60 PC1.1 0x00645F70 PC1.0 0x006461A0 XB1.0 ?.
    virtual void SetParentCell(TESObjectCELL* cell);                  // 65
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065ADD0 XB1.2.1 0x824082D8 PC1.2 0x0065A900 PC1.1 0x006463F0 PC1.0 0x00646600 XB1.0 ?.
    virtual NiPoint3 GetBoundMin();                               // 56
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065B5C0 XB1.2.1 0x824064A0 PC1.2 0x0065B0F0 PC1.1 0x00646C90 PC1.0 0x00646EA0 XB1.0 ?.
    virtual void MoveHavok(bool arg);                               // 5E
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065AE80 XB1.2.1 0x824083D0 PC1.2 0x0065A9B0 PC1.1 0x006464A0 PC1.0 0x006466B0 XB1.0 ?.
    virtual NiPoint3 GetBoundMax();                               // 57

    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065A050 XB1.2.1 0x82405608 PC1.2 0x00659B80 PC1.1 0x00645CC0 PC1.0 0x00645F00 XB1.0 ?.
    void CleanUpOtherMobileObjects(bool abMagicCaster);
#ifdef VIBLIVION
    void ClearSharedCreatedPackageExtra();
#endif
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065AD00 XB1.2.1 0x82408080 PC1.2 0x0065A830 PC1.1 0x00646320 PC1.0 0x00646530 XB1.0 ?.
    PROCESS_TYPE GetDesiredProcessLevel();
    // Creates a sound at this object.
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x0065A8B0 XB1.2.1 0x82407C78 PC1.2 0x0065A3E0 PC1.1 0x00645B00 PC1.0 0x00645D40 XB1.0 ?.
    TESGameSoundHandle* PlaySound(char* apPath, bool abLoop, UInt32 flags);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065AC50 XB1.2.1 0x82407D70 PC1.2 0x0065A780 PC1.1 0x00646230 PC1.0 0x00646440 XB1.0 ?.
    TESGameSoundHandle* PlaySoundA(UInt32 formID, bool abLoop, UInt32 flags, bool abAllowCopy);
    // FUNCTION PC1.2.1 0x00659F90 XB1.2.1 0x82405510 PC1.2 0x00659AC0 PC1.1 0x00645170 PC1.0 0x006453B0 XB1.0 ?.
    virtual ~MobileObject();
    // Replaces the process with a new high process. Slot 69.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00659A60 XB1.2.1 0x82406B28 PC1.2 0x00659590 PC1.1 0x006452C0 PC1.0 0x00645500 XB1.0 ?.
    virtual bool MovetoHigh();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool MovetoLow() { return false; } // 6A
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool MovetoMiddleLow() { return false; } // 6B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool MovetoMiddleHigh() { return false; } // 6C
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065AF30 XB1.2.1 0x824059E0 PC1.2 0x0065AA60 PC1.1 0x006465A0 PC1.0 0x006467B0 XB1.0 ?.
    virtual bhkCharacterController* Move(float afDeltaTime, NiPoint3& arDeltaMove, UInt32 aiMoveDir); // 6D
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065AB40 XB1.2.1 0x82406240 PC1.2 0x0065A670 PC1.1 0x00646C50 PC1.0 0x00646E60 XB1.0 ?.
    virtual bhkCharacterController* Jump();                         // 6E
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065A310 XB1.2.1 0x82406318 PC1.2 0x00659E40 PC1.1 0x00645F50 PC1.0 0x00646180 XB1.0 ?.
    virtual void SetAvoidanceDisabled(bool arg);                    // 6F
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00659A40 XB1.2.1 0x824059B0 PC1.2 0x00659570 PC1.1 0x006452A0 PC1.0 0x006454E0 XB1.0 ?.
    virtual void Process(float delta);                              // 70
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00659B30 XB1.2.1 0x82406C20 PC1.2 0x00659660 PC1.1 0x00645380 PC1.0 0x006455C0 XB1.0 ?.
    virtual bool ChangeProcessLevel();                              // 71
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065A380 XB1.2.1 0x824063C8 PC1.2 0x00659EB0 PC1.1 0x00645FC0 PC1.0 0x006461F0 XB1.0 ?.
    virtual bool DetachCharController();                            // 72
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065A3E0 XB1.2.1 0x82406A60 PC1.2 0x00659F10 PC1.1 0x00646050 PC1.0 0x00646280 XB1.0 ?.
    virtual void SetPosition(const NiPoint3& arPos);                       // 73
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065A710 XB1.2.1 0x824071F0 PC1.2 0x0065A240 PC1.1 0x00646180 PC1.0 0x00646390 XB1.0 ?.
    virtual void GetLinearVelocity(NiPoint3& out);             // 74
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 ? PC1.2 F0x0060CEB0 PC1.1 F0x004C06E0 PC1.0 F0x00465800 XB1.0 ?.
    virtual void EvaluateDetection(float ftime) // 75
    {
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006BF3D0 XB1.2.1 ? PC1.2 F0x0060CEF0 PC1.1 F0x006EFB20 PC1.0 F0x008155C0 XB1.0 ?.
    virtual float GetDetectionTimer() { return 0.0f; } // 76
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ReduceDetectionTimer() // 77
    {
    }
    // Shared with other one-field getters.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065ABB0 XB1.2.1 ? PC1.2 F0x00629080 PC1.1 F0x00646100 PC1.0 F0x0061BB90 XB1.0 ?.
    virtual float GetHeading();                                  // 78
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065A450 XB1.2.1 0x82406CD8 PC1.2 0x00659F80 PC1.1 0x006453E0 PC1.0 0x00645620 XB1.0 ?.
    virtual void SetHeading(float value);                           // 7A
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065A560 XB1.2.1 0x82406E60 PC1.2 0x0065A090 PC1.1 0x006454E0 PC1.0 0x00645720 XB1.0 ?.
    virtual void SetHeading(TESObjectREFR* apTargetObject);                            // 79
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00659B90 XB1.2.1 0x82406FB8 PC1.2 0x006596C0 PC1.1 0x006455D0 PC1.0 0x00645810 XB1.0 ?.
    void ModHeading(float afDelta);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065A760 XB1.2.1 0x82407260 PC1.2 0x0065A290 PC1.1 0x006461D0 PC1.0 0x006463E0 XB1.0 ?.
    virtual void SetSize(float value);                              // 7B
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool GetRunsInLow();                                   // 7C
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00607990 XB1.2.1 ? PC1.2 F0x006077C0 PC1.1 F0x005FCAA0 PC1.0 F0x005FCB70 XB1.0 ?.
    virtual float GetAcrobatics() { return 1.0f; } // 7D
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsDying() { return false; } // 7E
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    virtual bool IsTransient() { return false; } // 7F
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065A3B0 XB1.2.1 0x824069F0 PC1.2 0x00659EE0 PC1.1 0x00646020 PC1.0 0x00646250 XB1.0 ?.
    virtual void SetDisplayGeometry(bool arg);                      // 80

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00659A00 XB1.2.1 ? PC1.2 0x00659530 PC1.1 0x00645270 PC1.0 0x006454B0 XB1.0 ?.
    PROCESS_TYPE GetCurrentProccesType();
    // Character controller of the process, if any.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065A2C0 XB1.2.1 0x82406298 PC1.2 0x00659DF0 PC1.1 0x00645F00 PC1.0 0x00646130 XB1.0 ?.
    bhkCharacterController* GetCharController();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065AAD0 XB1.2.1 0x824084B8 PC1.2 0x0065A600 PC1.1 0x00646550 PC1.0 0x00646760 XB1.0 ?.
    bool IsInAir();
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0065AC20 XB1.2.1 0x824072A0 PC1.2 0x0065A750 PC1.1 0x006461F0 PC1.0 0x00646400 XB1.0 ?.
    void SetChaseBip(bool abTF);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065A650 XB1.2.1 0x82407018 PC1.2 0x0065A180 PC1.1 0x00645600 PC1.0 0x00645840 XB1.0 ?.
    void SetLooking(float afAngle);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0065ABC0 XB1.2.1 ? PC1.2 0x0065A6F0 PC1.1 0x00646120 PC1.0 0x00646330 XB1.0 ?.
    void ModLooking(float afModAngle);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0065ABE0 XB1.2.1 0x82407190 PC1.2 0x0065A710 PC1.1 0x00646140 PC1.0 0x00646350 XB1.0 ?.
    CFilter GetCollisionFilter();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00659A20 XB1.2.1 ? PC1.2 0x00659550 PC1.1 0x00645290 PC1.0 0x006454D0 XB1.0 ?.
    void InitLastTimeProcessed();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x006599B0 XB1.2.1 ? PC1.2 0x006594E0 PC1.1 0x00645220 PC1.0 0x00645460 XB1.0 ?.
    float GetLastTimeProcessed();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BaseProcess* GetCurrentAIProcess() { return pCurrentProcess; }

protected:
    BaseProcess* pCurrentProcess;           // 58. Name src: OR PDB
};

extern bool bSkipHavokThisFrame;

#endif
