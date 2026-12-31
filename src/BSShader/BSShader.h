// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/BSShader.h).
#ifndef BSSHADER_BSSHADER_H
#define BSSHADER_BSSHADER_H

#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"

#include "RHI/D3DXMath.h"
#include "Types.h"

// CLASS ID3DXInclude. Name src: FNV PDB
// The real D3DX interface (Open, Close) from the Oct 2005 SDK.

#include "Types.h"

// Type location src: FNV PDB.
// CLASS ShaderIncludes. Name src: EXE
class ShaderIncludes : public ID3DXInclude
{
public:
    // The Xenon D3DX interface adds the resolved-path out-parameters (unused here).
#ifdef XENON
    virtual HRESULT __stdcall Open(D3DXINCLUDE_TYPE eIncludeType, LPCSTR pFileName, LPCVOID pParentData, LPCVOID* ppData, UINT* pBytes,
        LPSTR pFullPath, DWORD cbFullPath);
#else
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00802460 XB1.2.1 - PC1.2 0x00811950 PC1.1 - PC1.0 - XB1.0 -.
    virtual HRESULT __stdcall Open(D3DXINCLUDE_TYPE IncludeType, LPCSTR pFileName, LPCVOID pParentData, LPCVOID* ppData, UINT* pBytes);
#endif
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008012C0 XB1.2.1 ? PC1.2 0x008107B0 PC1.1 0x008B1330 PC1.0 0x008B07E0 XB1.0 ?.
    virtual HRESULT __stdcall Close(LPCVOID pData);

    const char* pcBasePath;           // 04. Name src: inferred
};

// The Xbox 360 build renders with reversed depth: every pass that compares LESSEQUAL / LESS on PC
// compares GREATEREQUAL / GREATER there (all Xbox D3DRS_ZFUNC sets are 6). Macro names are ours.
#ifdef XENON
#define BS_ZFUNC_LESSEQUAL D3DCMP_GREATEREQUAL
#define BS_ZFUNC_LESS D3DCMP_GREATER
#else
#define BS_ZFUNC_LESSEQUAL D3DCMP_LESSEQUAL
#define BS_ZFUNC_LESS D3DCMP_LESS
#endif

// CLASS BSShader. Name src: EXE
// The pass array's SetAt is visible in every shader translation unit (the compiler then knows the
// call leaves the caller's temporary NiPointer untouched); the annotated copy lives in NiD3DShader.cpp.
template <>
// GLOBAL PC1.2.1 0x00B42574 XB1.2.1 ? PC1.2 0x00B9E880 PC1.1 0x00B00BD4 PC1.0 0x00AE6F1C XB1.0 ? `NiTArray<NiPointer<NiD3DPass> >::SetAt'::`2'::null. Name src: inferred
// GLOBAL PC1.2.1 0x00B42578 XB1.2.1 ? PC1.2 0x00B9E884 PC1.1 0x00B00BD8 PC1.0 0x00AE6F20 XB1.0 ? `NiTArray<NiPointer<NiD3DPass> >::SetAt'::`2'::`local static guard'. Name src: inferred
// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x0076CE40 XB1.2.1 0x825C34A0 PC1.2 0x007BE2E0 PC1.1 0x006D1A00 PC1.0 0x006D1A00 XB1.0 ?.
inline void NiTArray<NiD3DPassPtr>::SetAt(unsigned int index, const NiD3DPassPtr& element)
{
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x00A26DC0 XB1.2.1 ? PC1.2 0x00A26750 PC1.1 0x009FA4B0 PC1.0 0x009E8E40 XB1.0 ?.
    static NiD3DPassPtr null;
    if (index >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(index + 1);
        if (element != null)
            ++m_usESize;
    }
    else if (element != null)
    {
        if (m_pBase[index] == null)
            ++m_usESize;
    }
    else
    {
        if (m_pBase[index] != null)
            --m_usESize;
    }
    m_pBase[index] = element;
}

// Type location src: OR PDB.
class BSShader : public NiD3DDefaultShader
{
public:
    // Shader file plus up to nine preprocessor macros. Name src: FNV PDB
    // Type location src: inferred.
    struct tshader
    {
        const char* pFilename;          // 00. Name src: FNV PDB
        D3DXMACRO pMacros[9];           // 04. Name src: FNV PDB
    };

    // Bytes from pMacros[i].Field to the end of a tshader; an integer constant, the exe's literal on x86.
    #define BSSHADER_MACRO_TAIL(i, Field) (sizeof(BSShader::tshader) - offsetof(BSShader::tshader, pMacros) - (i) * sizeof(D3DXMACRO) - offsetof(D3DXMACRO, Field))

    // FUNCTION PC1.2.1 0x00802540 XB1.2.1 0x826DDDB0 PC1.2 0x00811A30 PC1.1 0x008B2530 PC1.0 0x008B19E0 XB1.0 ?.
    BSShader();
    // Not written yet. Name src: FNV PDB.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00801C90 XB1.2.1 0x826DEA58 PC1.2 0x00811180 PC1.1 0x008B1CD0 PC1.0 0x008B1180 XB1.0 ?.
    NiD3DPixelShader* CompilePixelShaderHLSL(const char* apPath, const D3DXMACRO* apMacro, const char* apPrefix, const char* apName, UInt32 auiA, UInt32 auiB);
    // Not written yet. Name src: FNV PDB.
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x008014E0 XB1.2.1 0x826DE148 PC1.2 0x008109D0 PC1.1 0x008B1540 PC1.0 0x008B09F0 XB1.0 ?.
    NiD3DVertexShader* CompileVertexShaderHLSL(const char* apPath, const D3DXMACRO* apMacro, const char* apPrefix, const char* apName, UInt32 auiA, UInt32 auiB);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00801020 XB1.2.1 0x826DDA20 PC1.2 0x00810510 PC1.1 0x008B10A0 PC1.0 0x008B0550 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry*, const NiSkinInstance*, NiGeometryData::RendererData*, const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00802640 XB1.2.1 0x826DDED0 PC1.2 0x00811B30 PC1.1 0x008B25D0 PC1.0 0x008B1A80 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* geometry);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00800FE0 XB1.2.1 0x829D74C8 PC1.2 0x008104D0 PC1.1 0x008B1060 PC1.0 0x008B0510 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry*, const NiSkinInstance*, NiGeometryData::RendererData*, const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x008025F0 XB1.2.1 0x826DF4C0 PC1.2 0x00811AE0 PC1.1 0x008B08F0 PC1.0 0x008AFD80 XB1.0 ?.
    virtual bool Initialize();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void CreateConstantMaps();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
    virtual void ReloadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00801420 XB1.2.1 0x826DDB00 PC1.2 0x00810910 PC1.1 0x008B1470 PC1.0 0x008B0920 XB1.0 ?.
    virtual void ClearPassStages();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00801430 XB1.2.1 0x826DE008 PC1.2 0x00810920 PC1.1 0x008B1480 PC1.0 0x008B0930 XB1.0 ?.
    virtual void ClearPass(NiD3DPass* apPass);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool CreateShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00801380 XB1.2.1 0x826DDF48 PC1.2 0x00810870 PC1.1 0x008B13E0 PC1.0 0x008B0890 XB1.0 ?.
    virtual bool CreateStagesAndPasses();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 F0x004A0610 PC1.0 F0x00775F20 XB1.0 ?.
    virtual bool CreateTextures();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007AEF60 XB1.2.1 0x826C7790 PC1.2 0x007BDA40 PC1.1 0x00854EB0 PC1.0 0x00852BD0 XB1.0 ?.
    virtual void SetCurrentPass(UInt32 value, UInt8 flag);
    // Slots 0x2A+ are introduced separately by each direct subclass.
    // FUNCTION PC1.2.1 0x008012E0 XB1.2.1 0x826DDE28 PC1.2 0x008107D0 PC1.1 0x008B1350 PC1.0 0x008B0800 XB1.0 ?.
    virtual ~BSShader();

    // One-element pass array: the destructor releases it through the vector destructor iterator.
    NiD3DPassPtr spPass[1];                 // 70. Name src: FNV PDB
    UInt32 ePass;                           // 74 BSShaderManager::eBSSMPassEnum. Name src: FNV PDB
    UInt8 bFirstPass;                       // 78. Name src: FNV PDB
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x00800FD0 XB1.2.1 ? PC1.2 F0x008104C0 PC1.1 F0x008B1050 PC1.0 F0x008B0500 XB1.0 ?.
    virtual void RecreateRendererData();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // Name & args & locals src: FNV PDB.
    // FUNCTION PC1.2.1 0x00801030 XB1.2.1 0x826DDA50 PC1.2 0x00810520 PC1.1 0x008B10B0 PC1.0 0x008B0560 XB1.0 ?.
    static void MakePath(const char* apSourcePath, char* apOutPath);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00801110 XB1.2.1 0x826DDB18 PC1.2 0x00810600 PC1.1 0x008B1190 PC1.0 0x008B0640 XB1.0 ?.
    static void SetupDefaultStage(NiD3DTextureStage* apStage, UInt32 auiTexCoordIndex, UInt32 auiAddressMode, UInt32 auiFilterMode);
#ifdef VIBLIVION
    static void ConfigureImageSpaceUpscale(BSRenderedTexture* apSource, BSRenderedTexture* apTarget,
        NiD3DTextureStage* apStage, float afRatioX, float afRatioY, float& arHalfX, float& arHalfY,
        bool abAllowLinear = true);
#endif
};

// Type location src: inferred.
// CLASS BSImageSpaceShader. Name src: EXE
class BSImageSpaceShader : public BSShader
{
public:
    // FUNCTION PC1.2.1 0x008026C0 XB1.2.1 0x8271DAC8 PC1.2 0x00811BB0 PC1.1 0x008BC690 PC1.0 0x008BC480 XB1.0 ?.
    BSImageSpaceShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00800FD0 XB1.2.1 0x826DDA18 PC1.2 0x008104C0 PC1.1 0x008B1050 PC1.0 0x008B0500 XB1.0 ?.
    virtual void RecreateRendererData();
    // FUNCTION PC1.2.1 0x00802760 XB1.2.1 0x8271D9A8 PC1.2 0x00811C50 PC1.1 0x008BC720 PC1.0 0x008BC510 XB1.0 ?.
    virtual ~BSImageSpaceShader();

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00802830 XB1.2.1 0x8271DA60 PC1.2 0x00811D20 PC1.1 0x008BC7D0 PC1.0 0x008BC5C0 XB1.0 ?.
    virtual UInt32 PostProcessPipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x00802890 XB1.2.1 0x826CF1E8 PC1.2 0x00811D80 PC1.1 0x008BC830 PC1.0 0x008BC620 XB1.0 ?.
    void SetRenderedTexture(BSRenderedTexture* apTexture);
    // Image-space pass: the class introduces slots 0x2A and 0x2B (IsActive, pure).
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x008028E0 XB1.2.1 0x8271DB80 PC1.2 0x00811DD0 PC1.1 0x008BC880 PC1.0 0x008BC670 XB1.0 ?.
    virtual void Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abNoTarget);
    virtual bool IsActive() const = 0;

    NiPointer<BSRenderedTexture> spRenderedTexture7C; // 7C. Name src: inferred
    float afTimingData[4];                    // 80. Name src: inferred
};

// Type location src: inferred.
// CLASS NighteyeShader. Name src: EXE
class NighteyeShader : public BSImageSpaceShader
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007F4DE0 XB1.2.1 0x8270F478 PC1.2 0x00804050 PC1.1 0x00898FA0 PC1.0 0x00898D60 XB1.0 ?.
    static void SetSpellInputs(float afAmount, float afB, float afC, float afD);
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F59C0 XB1.2.1 0x8270FB30 PC1.2 0x00804C20 PC1.1 0x00899B20 PC1.0 0x008998E0 XB1.0 ?.
    static BSShaderManager::SDInfo* CreateShader();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 F0x008052A0 XB1.2.1 ? PC1.2 F0x00813390 PC1.1 F0x00891490 PC1.0 F0x008600C0 XB1.0 ?.
    virtual UInt32 PreProcessPipeline(NiGeometry* pkGeometry, const NiSkinInstance* pkSkin, NiGeometryData::RendererData* pkRendererData, const NiPropertyState* pkState, const NiDynamicEffectState* pkEffects, const NiTransform& kWorld, const NiBound& kWorldBound);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 F0x008000F0 XB1.2.1 ? PC1.2 F0x007BD5F0 PC1.1 F0x0085FF90 PC1.0 F0x00898D40 XB1.0 ?.
    virtual void ReloadShaders();
    // FUNCTION PC1.2.1 0x007F5780 XB1.2.1 0x8270F810 PC1.2 0x008049E0 PC1.1 0x008998C0 PC1.0 0x00899680 XB1.0 ?.
    NighteyeShader();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007F4F90 XB1.2.1 0x8276D440 PC1.2 F0x008728B0 PC1.1 0x008427D0 PC1.0 0x00803DE0 XB1.0 ?.
    virtual SInt32 GetShaderType();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007F4FA0 XB1.2.1 0x8270F4F8 PC1.2 0x00804200 PC1.1 0x00899150 PC1.0 0x00898F10 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F5350 XB1.2.1 0x8270F6D8 PC1.2 0x008045B0 PC1.1 0x00899550 PC1.0 0x00899310 XB1.0 ?.
    virtual void LoadShaders();
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F54F0 XB1.2.1 0x8270FF88 PC1.2 0x00804750 PC1.1 0x008996E0 PC1.0 0x008994A0 XB1.0 ?.
    virtual bool LoadStagesAndPasses();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F56E0 XB1.2.1 0x8271D7E8 PC1.2 0x00804940 PC1.1 F0x008A2370 PC1.0 F0x008A1800 XB1.0 ?.
    virtual void SetPassShaders();
    // Name src: inferred.
    // FUNCTION PC1.2.1 0x007F5120 XB1.2.1 0x8270FC98 PC1.2 0x00804380 PC1.1 0x00899320 PC1.0 0x008990E0 XB1.0 ?.
    void Render(NiGeometry* apGeometry, BSRenderedTexture** appSource, BSRenderedTexture** appTarget, bool abFullRect);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007F4F70 XB1.2.1 0x8270F940 PC1.2 0x008041E0 PC1.1 0x00899130 PC1.0 0x00898EF0 XB1.0 ?.
    virtual bool IsActive() const;
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 0x00800B10 XB1.2.1 0x8271CBD8 PC1.2 0x0080FD70 PC1.1 0x008A2410 PC1.0 0x008A18A0 XB1.0 ?.
    virtual void ClearPassStages();
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007F58D0 XB1.2.1 0x827101E0 PC1.2 0x00804B30 PC1.1 0x00899A00 PC1.0 0x008997C0 XB1.0 ?.
    UInt32 UpdatePipeline(NiGeometry* apGeometry, const NiSkinInstance* apSkin, NiGeometryData::RendererData* apRendererData, const NiPropertyState* apState, const NiDynamicEffectState* apEffects, const NiTransform& arWorld, const NiBound& arWorldBound);
    // FUNCTION PC1.2.1 0x007F4E50 XB1.2.1 0x8270F968 PC1.2 0x008040C0 PC1.1 0x00899020 PC1.0 0x00898DE0 XB1.0 ?.
    virtual ~NighteyeShader();

    NiPointer<NiD3DVertexShader> spVertexShader90[1]; // 90. Name src: inferred
    NiPointer<NiD3DPixelShader> spPixelShader94[1]; // 94. Name src: inferred
    UInt32 uiMode;                       // 98. Name src: inferred
    NiD3DPassPtr spPass9C[1];             // 9C. Name src: inferred
    float afTexRatio0[4];                 // A0. Name src: inferred
    float afTexRatio1[4];                 // B0. Name src: inferred
};

class NiD3DTextureStage;
// Name src: inferred.
// FUNCTION PC1.2.1 0x007B47E0 XB1.2.1 0x826C8750 PC1.2 0x007C32E0 PC1.1 0x0084F2D0 PC1.0 0x0084D0D0 XB1.0 ?.
const char* GetVertexShaderProfile();
// Name src: inferred.
// FUNCTION PC1.2.1 0x007B4780 XB1.2.1 0x826C86A8 PC1.2 0x007C3280 PC1.1 0x0084F270 PC1.0 0x0084D070 XB1.0 ?.
const char* GetPixelShaderProfile(UInt8 aucAlternate);
// Name src: inferred.
// FUNCTION PC1.2.1 0x008011E0 XB1.2.1 0x826DDC48 PC1.2 0x008106D0 PC1.1 0x008B1260 PC1.0 0x008B0710 XB1.0 ?.
void SetStageAddressMode(NiD3DTextureStage* apStage, UInt32 auiValue);
// Name src: inferred.
// FUNCTION PC1.2.1 0x007B45F0 XB1.2.1 ? PC1.2 0x007C30F0 PC1.1 0x0084F0E0 PC1.0 0x0084CED0 XB1.0 ?.
void SelectShaderLevel(UInt32 auiPixelVersion, UInt32 auiVertexVersion, bool abForceLow, SInt32 aiExtended, const char* apcVendor, SInt32 aiMemory);

// The shipped build compiles the shader manager's assert out to a shared "return 0" body.
// Name src: inferred.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
UInt32 BSShaderManagerAssert(const char* apExpr, const char* apFile, UInt32 auiLine);

extern bool g_bBlurP20Flag;

extern UInt32 g_uiShaderModelAlternate;

extern SInt32 g_iDecalMax;

extern char g_acShaderDirectory[260];

extern float g_fBlurP20Radius;

extern UInt32 g_uiBlurP20PassCount;

extern char g_acShaderNameBuffer[256];

extern UInt32 g_uiBlurTexSize;

extern float g_fGethitHitIntensity;

extern float g_fBlurAlphaAddInterior;

extern float g_fBlurAlphaAddExterior;

extern float g_fGethitValue30;

extern float g_fGethitBlockIntensity;

extern bool g_bShaderCacheFallback;

class BSImageSpaceRenderer;
extern BSImageSpaceRenderer* g_pkShutdownCubeMapCameraData;

#endif
