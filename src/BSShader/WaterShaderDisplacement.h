// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/WaterShaderDisplacement.h).
#ifndef GAMEBRYO_WATERSHADERDISPLACEMENT_H
#define GAMEBRYO_WATERSHADERDISPLACEMENT_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "BSShader/BSShader.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgram.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Types.h"
class NiD3DPass;
class BSRenderedTexture;
class NiTriShape;

// Type location src: OR PDB.
// CLASS WaterShaderDisplacement. Name src: EXE
class WaterShaderDisplacement : public BSImageSpaceShader
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007DE710 XB1.2.1 0x826FA5F0 PC1.2 0x007ED710 PC1.1 0x00885670 PC1.0 0x008871E0 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // GLOBAL PC1.2.1 0x00B45FB8 XB1.2.1 ? PC1.2 0x00BA1B38 PC1.1 0x00B6BFE4 PC1.0 0x00B52904 XB1.0 ?. Name src: OR PDB
    static NiPoint2 fDisplaceOffset;
    // GLOBAL PC1.2.1 0x00B45F88 XB1.2.1 ? PC1.2 0x00BA1B08 PC1.1 0x00B6BFBC PC1.0 0x00B528DC XB1.0 ?. Name src: OR PDB
    static NiColorA TransMatrixRowTwo;
    // GLOBAL PC1.2.1 0x00B45F78 XB1.2.1 ? PC1.2 0x00BA1AF8 PC1.1 0x00B6BFAC PC1.0 0x00B528CC XB1.0 ?. Name src: OR PDB
    static NiColorA TransMatrixRowOne;
    // GLOBAL PC1.2.1 0x00B45F68 XB1.2.1 ? PC1.2 0x00BA1AE8 PC1.1 0x00B6BFEC PC1.0 0x00B5290C XB1.0 ?. Name src: OR PDB
    static NiColorA WadingVariables;
    // GLOBAL PC1.2.1 0x00B45F58 XB1.2.1 ? PC1.2 0x00BA1AD8 PC1.1 0x00B6BF7C PC1.0 0x00B5289C XB1.0 ?. Name src: OR PDB
    static NiColorA RainVariables;
    // GLOBAL PC1.2.1 0x00B45FAC XB1.2.1 ? PC1.2 0x00BA1B2C PC1.1 0x00B6BFEC PC1.0 0x00B5290C XB1.0 ?. Name src: OR PDB
    static NiPoint2 fTextureOffset;
    // GLOBAL PC1.2.1 0x00B45FA8 XB1.2.1 ? PC1.2 0x00BA1B28 PC1.1 0x00B6BFD0 PC1.0 0x00B528F0 XB1.0 ?. Name src: OR PDB
    static NiPointer<BSRenderedTexture> pSource;
    // GLOBAL PC1.2.1 0x00B45FB4 XB1.2.1 ? PC1.2 0x00BA1B34 PC1.1 0x00B6BFCC PC1.0 0x00B528EC XB1.0 ?. Name src: OR PDB
    static NiPointer<BSRenderedTexture> spRenderToNormalMap;
    // GLOBAL PC1.2.1 0x00B45F44 XB1.2.1 ? PC1.2 0x00BA1AC4 PC1.1 0x00B6BF7C PC1.0 0x00B5289C XB1.0 ?. Name src: OR PDB
    static float fBlendAmount;
    // GLOBAL PC1.2.1 0x00B45F40 XB1.2.1 ? PC1.2 0x00BA1AC0 PC1.1 0x00B6BF78 PC1.0 0x00B52898 XB1.0 ?. Name src: OR PDB
    static float fDamp;
    // GLOBAL PC1.2.1 0x00B45F4D XB1.2.1 ? PC1.2 0x00BA1ACD PC1.1 0x00B6BF85 PC1.0 0x00B528A5 XB1.0 ?. Name src: OR PDB
    static bool bWadingWater;
    // GLOBAL PC1.2.1 0x00B45F48 XB1.2.1 ? PC1.2 0x00BA1AC8 PC1.1 0x00B6BF80 PC1.0 0x00B528A0 XB1.0 ?. Name src: OR PDB
    static SInt32 iNumRipplesPerSecond;
    // GLOBAL PC1.2.1 0x00B45F4C XB1.2.1 ? PC1.2 0x00BA1ACC PC1.1 0x00B6BF84 PC1.0 0x00B528A4 XB1.0 ?. Name src: OR PDB
    static bool bIsMoving;
    // GLOBAL PC1.2.1 0x00B45F98 XB1.2.1 ? PC1.2 0x00BA1B18 PC1.1 0x00B6BFD4 PC1.0 0x00B528F4 XB1.0 ?. Name src: OR PDB
    static NiPoint2 fLastDisplaceOffset;
#ifdef VIBLIVION
    // Per-wake handoff state from TESWaterSystem::UpdateWadingWaterGeometry for 30 Hz step-gated wake scrolling and
    // per-frame GPU heightmap interpolation.
    static NiPointer<BSRenderedTexture> spWadingPrevHeightMap;
    static float fActiveWadingTimer;
    static bool bForceWadingStep;
    static bool bWadingSteppedThisPass;
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool IsActive() const;
    // FUNCTION PC1.2.1 0x007DE240 XB1.2.1 0x826F9018 PC1.2 0x007ED240 PC1.1 0x008851E0 PC1.0 0x00886D50 XB1.0 ?.
    WaterShaderDisplacement();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007DD6A0 XB1.2.1 0x826F9148 PC1.2 0x007EC6A0 PC1.1 0x00884640 PC1.0 0x008861B0 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007EFA70 XB1.2.1 0x82709EA0 PC1.2 0x007FECC0 PC1.1 0x00809690 PC1.0 0x00809560 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007DF560 XB1.2.1 0x826F8750 PC1.2 0x007EE560 PC1.1 0x00884450 PC1.0 0x00885FC0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007DD6B0 XB1.2.1 0x826F8780 PC1.2 0x007EC6B0 PC1.1 0x00884650 PC1.0 0x008861C0 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007DE090 XB1.2.1 0x826F8F18 PC1.2 0x007ED090 PC1.1 0x00885050 PC1.0 0x00886BC0 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007DE080 XB1.2.1 0x826FA278 PC1.2 0x007ED080 PC1.1 0x00885040 PC1.0 0x00886BB0 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007DE3B0 XB1.2.1 0x826FA300 PC1.2 0x007ED3B0 PC1.1 0x00885340 PC1.0 0x00886EB0 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007DE0B0 XB1.2.1 0x826F8F30 PC1.2 0x007ED0B0 PC1.1 0x00885060 PC1.0 0x00886BD0 XB1.0 ?.
    void FreeUpTextureMemory();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007DD920 XB1.2.1 0x826F8B00 PC1.2 0x007EC920 PC1.1 0x00884900 PC1.0 0x00886470 XB1.0 ?.
    void LoadShaders();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007DDD90 XB1.2.1 0x826FA018 PC1.2 0x007ECD90 PC1.1 0x00884D50 PC1.0 0x008868C0 XB1.0 ?.
    bool LoadStagesAndPasses();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x0055E2A0 XB1.2.1 ? PC1.2 F0x007D7640 PC1.1 F0x00711910 PC1.0 F0x006FD120 XB1.0 ?.
    void Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect);
    // FUNCTION PC1.2.1 0x007DD4A0 XB1.2.1 0x826F9158 PC1.2 0x007EC4A0 PC1.1 0x00884460 PC1.0 0x00885FD0 XB1.0 ?.
    virtual ~WaterShaderDisplacement();

    NiTriShape* pImpulseQuad;                  // 90. Name src: inferred
    float afTexRatio0[4];                 // 94. Name src: inferred
    float afTexRatio1[4];                 // A4. Name src: inferred
    NiPointer<NiD3DVertexShader> aspVertexShaders[8]; // B4. Name src: inferred
    NiPointer<NiD3DPixelShader> aspPixelShaders[8]; // D4. Name src: inferred
    UInt32 uiMode;                       // F4. Name src: inferred
    NiD3DPassPtr spPassF8;                // F8. Name src: inferred
    NiPointer<BSRenderedTexture> spTextureFC;  // FC. Name src: inferred
    NiPointer<BSRenderedTexture> spTexture100; // 100. Name src: inferred
    NiPointer<BSRenderedTexture> spTexture104; // 104. Name src: inferred
    NiPointer<BSRenderedTexture> spTexture108; // 108. Name src: inferred
    NiPointer<BSRenderedTexture> spTexture10C; // 10C. Name src: inferred
    float afTime[4];                      // 110. Name src: inferred
    float afUpdateTimer[2];                    // 120. Name src: inferred
#ifdef VIBLIVION
    // Fixed-rate rain (40 Hz) wave simulation with temporal GPU heightmap blending: spRainPrevHeightMap holds H_{n-1},
    // *appSource holds H_n, and WATERDISPLACE006.pso (BLEND_HEIGHTMAPS with fDamp = 0.8, fBlendAmount = alpha) blends
    // them into spInterpHeightMap in 16-bit UNORM before normal-map generation so ripples propagate smoothly at every
    // display refresh rate without variable-dt PDE damping drift or sub-LSB deadbands.
    NiPointer<BSRenderedTexture> spRainPrevHeightMap;
    NiPointer<BSRenderedTexture> spInterpHeightMap;
    float fRainDropTime;
    float fRainUpdateTimer;
    float fWadingUpdateTimer;
    void BlendHeightMaps(NiGeometry* apGeometry, const NiRect<float>& arRect, UInt32 auiClear,
        BSRenderedTexture* apPrev, BSRenderedTexture* apCurr, float afAlpha, BSRenderedTexture* apOut);
#endif
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007DF570 XB1.2.1 ? PC1.2 F0x00808DE0 PC1.1 F0x00886FC0 PC1.0 F0x00888B00 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x007E2D40 XB1.2.1 ? PC1.2 F0x007EE570 PC1.1 F0x00886F90 PC1.0 F0x00888AF0 XB1.0 ?.
    virtual bool Initialize();
};

extern WaterShaderDisplacement* g_pkWaterDisplacementShader;

#endif
