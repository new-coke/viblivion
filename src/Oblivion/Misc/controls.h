// File src: OR PDB (W:/Altar/Oblivion/Sources/Oblivion/Misc/controls.h).
#ifndef OBLIVION_MISC_CONTROLS_H
#define OBLIVION_MISC_CONTROLS_H

// Enum src: OR PDB.
// Type location src: inferred.
enum DEVICE
{
    DEVICE_NONE = 255,
    DEVICE_KEYBOARD = 0,
    DEVICE_MOUSE = 1,
    DEVICE_JOYSTICK = 2,
    DEVICE_COUNT = 3,
};

// Steps to the next input device, wrapping after the joystick.
// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline DEVICE& operator++(DEVICE& aeDevice)
{
    aeDevice = (DEVICE)(aeDevice + 1);
    if (aeDevice >= DEVICE_COUNT)
        aeDevice = DEVICE_KEYBOARD;
    return aeDevice;
}

// Steps to the previous input device, wrapping before the keyboard.
// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline DEVICE& operator--(DEVICE& aeDevice)
{
    if (aeDevice == DEVICE_KEYBOARD)
        aeDevice = (DEVICE)(DEVICE_COUNT - 1);
    else
        aeDevice = (DEVICE)(aeDevice - 1);
    return aeDevice;
}

extern const char* userActionKeys[0x1D];

#ifdef VIBLIVION
#include "Types.h"
struct PhysicsActivateAim
{
    float baseMobileHeading;
    float baseTotalHeading;
    float basePitch;
    float lookYaw;
    float lookPitch;
};
// Sub-tick edge latching, zero-loss axis splitting across multi-tick frames, and pending live look deltas.
void CapturePhysicsInput(bool abEnabled);
void BeginPhysicsInput(UInt32 auiTickIndex, UInt32 auiTotalTicks);
void EndPhysicsInput();
void ResetPhysicsInput();
void GetPendingPhysicsLook(float& afYaw, float& afPitch, float& afVanityYaw, float& afVanityPitch);
bool GetPendingActivateAim(PhysicsActivateAim& arOut);
bool IsPhysicsManualVanityExitPending();
SInt32 GetPostVanityExitMouseAxis(SInt32 axisFlag);
#endif

#endif
