// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/ParticleShader.h).
#ifndef GAMEBRYO_PARTICLESHADER_H
#define GAMEBRYO_PARTICLESHADER_H

#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Types.h"

// CLASS ParticleShader. Name src: EXE
class NiTriShape;

// Type location src: FNV PDB.
class ParticleShader : public BSShader
{
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E33A0 XB1.2.1 0x826FEA58 PC1.2 0x007F23D0 PC1.1 0x00887640 PC1.0 0x00889180 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Per-particle instance data. Name src: FNV PDB
    // fRotationStart/fRotationSpeed/fSpeedMult/fTexCoords, Oblivion has the first 8 fields, 0x20 bytes)
    // Type location src: inferred.
    struct ParticleData
    {
        float fXPos;        // 00. Name src: FNV PDB
        float fYPos;        // 04. Name src: FNV PDB
        float fZPos;        // 08. Name src: FNV PDB
        float fBirthTime;   // 0C. Name src: FNV PDB
        float fXVel;        // 10. Name src: FNV PDB
        float fYVel;        // 14. Name src: FNV PDB
        float fZVel;        // 18. Name src: FNV PDB
        float fLifeAdjust;  // 1C. Name src: FNV PDB
    };

    // Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E2D90 XB1.2.1 0x826FE370 PC1.2 0x007F1DC0 PC1.1 0x00887000 PC1.0 0x00888B40 XB1.0 ?.
    ParticleShader(NiD3DShaderDeclaration* apDecl = 0);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007E30B0 XB1.2.1 ? PC1.2 0x007F20E0 PC1.1 0x00887330 PC1.0 0x00888E70 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007E44E0 XB1.2.1 0x826FF948 PC1.2 0x007F3510 PC1.1 0x008887B0 PC1.0 0x0088A2F0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E30D0 XB1.2.1 0x826FE5E0 PC1.2 0x007F2100 PC1.1 F0x00896FE0 PC1.0 F0x00896D80 XB1.0 ?.
    virtual void SetCurrentPass(UInt32 value, UInt8 flag);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E3160 XB1.2.1 0x826FE740 PC1.2 0x007F2190 PC1.1 0x008873C0 PC1.0 0x00888F00 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F35F0 XB1.2.1 0x8270CE10 PC1.2 0x007F1D60 PC1.1 F0x00886FA0 PC1.0 0x00896860 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E3AC0 XB1.2.1 ? PC1.2 0x007F2AF0 PC1.1 0x00887D30 PC1.0 0x00889870 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007E30C0 XB1.2.1 ? PC1.2 0x007F20F0 PC1.1 0x00887340 PC1.0 0x00888E80 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E3590 XB1.2.1 0x826FE1E8 PC1.2 0x007F25C0 PC1.1 0x00887810 PC1.0 0x00889350 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E3D50 XB1.2.1 0x826FF1D0 PC1.2 0x007F2D80 PC1.1 0x00887F90 PC1.0 0x00889AD0 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007E3E00 XB1.2.1 0x826FF260 PC1.2 0x007F2E30 PC1.1 0x00888040 PC1.0 0x00889B80 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E3730 XB1.2.1 0x826FEC68 PC1.2 0x007F2760 PC1.1 0x008879B0 PC1.0 0x008894F0 XB1.0 ?.
    void PresetStages();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007E2D50 XB1.2.1 0x826FE148 PC1.2 0x007F1D80 PC1.1 0x00886FD0 PC1.0 0x00888B10 XB1.0 ?.
    virtual UInt32 SetupTransformations(NiGeometry* geometry,
        const NiSkinInstance* skin,
        const NiSkinPartition::Partition* partition,
        NiGeometryData::RendererData* rendererData,
        const NiPropertyState* state, const NiDynamicEffectState* effects,
        const NiTransform& world, const NiBound& worldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007E3130 XB1.2.1 0x826FE180 PC1.2 0x007F2160 PC1.1 0x00887390 PC1.0 0x00888ED0 XB1.0 ?.
    virtual void RecreateRendererData();
    // FUNCTION PC1.2.1 0x007E3BD0 XB1.2.1 0x826FE5F0 PC1.2 0x007F2C00 PC1.1 0x00887E30 PC1.0 0x00889970 XB1.0 ?.
    virtual ~ParticleShader();

    UInt32 ePass;                       // 7C. Name src: FNV PDB
    void* pParticleData;                 // 80. Name src: FNV PDB
    NiD3DPassPtr spParticlePass;                 // 84. Name src: FNV PDB
    NiPointer<NiD3DVertexShader> spParticleVertexShader;    // 88. Name src: FNV PDB
    NiPointer<NiD3DPixelShader> spParticlePixelShader;      // 8C. Name src: FNV PDB
    UInt8 aucPad90[0xB0 - 0x90];          // 90. Name src: inferred
    float fPadB0;                         // B0. Name src: inferred
    float fVars[16];                     // B4. Name src: FNV PDB
    float Velocity[3];                  // F4. Name src: FNV PDB
    float Acceleration[3];              // 100. Name src: FNV PDB
    float Wind[3];                    // 10C. Name src: FNV PDB
    NiColorA Color1;                    // 118. Name src: FNV PDB
    NiColorA Color2;                    // 128. Name src: FNV PDB
    NiColorA Color3;                    // 138. Name src: FNV PDB
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007DF570 XB1.2.1 ? PC1.2 F0x00808DE0 PC1.1 0x00886FC0 PC1.0 F0x00888B00 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007E2D40 XB1.2.1 ? PC1.2 F0x007EE570 PC1.1 F0x00886F90 PC1.0 F0x00888AF0 XB1.0 ?.
    virtual bool Initialize();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E4120 XB1.2.1 0x826FF570 PC1.2 0x007F3150 PC1.1 0x00888370 PC1.0 0x00889EB0 XB1.0 ?.
    static NiGeometry* GetParticleGeometry();
public:
    // GLOBAL PC1.2.1 0x00B4600C XB1.2.1 0x82A8A7CC PC1.2 0x00BA1B8C PC1.1 0x00B6BFFC PC1.0 0x00B5291C XB1.0 ?. Name src: FNV PDB
    static UInt32 iNumParticles;
public:
    // GLOBAL PC1.2.1 0x00B2D80C XB1.2.1 0x82A50C78 PC1.2 0x00B286BC PC1.1 0x00AE7B38 PC1.0 0x00AD2528 XB1.0 ?. Name src: FNV PDB
    static float fFOVAdjust;
#ifdef VIBLIVION
    // Causal sub-tick presentation state set by ScopedVisualClock: fTimerOffset <= 0 back-steps shader particle
    // timers from T_n to T_{n-1} + alpha * dT so GPU shader particles align with interpolated meshes, and
    // fInterpAlpha in [0, 1] drives causal lerp(prev, curr, alpha) on effect membranes and lightning bolts.
    static float fTimerOffset;
    static float fInterpAlpha;
    static float ComputeFOVAdjust(float afFOV);
    static void MarkCurrentThreadAsRenderThread(bool abIsRenderThread);
    static void SnapshotRenderThreadFOV();
    static void SetPresentationFOV(float afFOV);
    static void ClearPresentationFOV();
    static float GetEffectiveFOVAdjust();
    static void SnapshotRenderThreadSky(float afPrecip, float afCloud0, float afCloud1);
    static void SetPresentationSky(float afPrecip, float afCloud0, float afCloud1);
    static void ClearPresentationSky();
    static float GetEffectivePrecipTimer(float afLive);
    static float GetEffectiveCloudScroll(UInt32 auiLayer, float afLive);
    static void SetPresentationParticleState(float afTimerOffset, float afInterpAlpha);
    static void ClearPresentationParticleState();
    static float GetEffectiveTimerOffset();
    static float GetEffectiveInterpAlpha();
#endif
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007E2D60 XB1.2.1 0x826FE328 PC1.2 0x007F1D90 PC1.1 0x00886FE0 PC1.0 0x00888B20 XB1.0 ?.
    static UInt32 GetNumParticles();
};

// Name src: inferred.
// FUNCTION PC1.2.1 0x007E30F0 XB1.2.1 ? PC1.2 0x007F2120 PC1.1 0x00887350 PC1.0 0x00888E90 XB1.0 ?.
void FreeParticleGeometry();

#endif
