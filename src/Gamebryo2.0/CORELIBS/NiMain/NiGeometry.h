// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h).
#ifndef GAMEBRYO_NIGEOMETRY_H
#define GAMEBRYO_NIGEOMETRY_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAVObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPropertyState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShader.h"

class NiRenderer;

// Type location src: OR PDB.
// CLASS NiGeometry. Name src: EXE
class NiGeometry : public NiAVObject
{
    friend class BSShaderManager;
    friend class BSImageSpaceRenderer;
    friend class DebugShader;
    friend class HairShader;
    friend class Lighting30Shader;
    friend class NiD3DShaderFactory;
    friend class ParallaxShader;
    friend class ShadowLightShader;
    friend class SkinShader;
    friend class TES;
    friend class TallGrassGroup;
protected:
    // Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00722810 XB1.2.1 0x82618348 PC1.2 0x008EE130 PC1.1 0x007414B0 PC1.0 0x00741640 XB1.0 ?.
    NiGeometry();
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x007227B0 XB1.2.1 0x826182B0 PC1.2 0x008EE0D0 PC1.1 0x00741450 PC1.0 0x007415E0 XB1.0 ?.
    NiGeometry(NiGeometryData* pkModelData);
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00722800 XB1.2.1 0x82618338 PC1.2 0x008EE120 PC1.1 0x007414A0 PC1.0 0x00741630 XB1.0 ?.
    NiDeclareRTTI;
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007616D0 XB1.2.1 ? PC1.2 0x008FB380 PC1.1 0x00499B30 PC1.0 0x004CD130 XB1.0 ?.
    virtual NiGeometry* IsGeometry();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007234B0 XB1.2.1 0x82618BE0 PC1.2 0x008EEDF0 PC1.1 0x007420F0 PC1.0 0x00742280 XB1.0 ?.
    virtual void LoadBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00723350 XB1.2.1 0x82618B80 PC1.2 0x008EEC70 PC1.1 0x00741F80 PC1.0 0x00742110 XB1.0 ?.
    virtual void LinkObject(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00723400 XB1.2.1 0x82618110 PC1.2 0x008EED20 PC1.1 0x00742030 PC1.0 0x007421C0 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& kStream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00723590 XB1.2.1 0x82618CB0 PC1.2 0x008EEED0 PC1.1 0x007421C0 PC1.0 0x00742350 XB1.0 ?.
    virtual void SaveBinary(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 1.2.2.6 (pGeom -> pkGeom; pGeom -> pkGeom; pGeom -> pkGeom; pGeom -> pkGeom).
    // FUNCTION PC1.2.1 0x00723440 XB1.2.1 0x826181A8 PC1.2 0x008EED60 PC1.1 0x00742070 PC1.0 0x00742200 XB1.0 ?.
    virtual bool IsEqual(NiObject* pkObject);
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00723620 XB1.2.1 0x82618D48 PC1.2 0x008EEF60 PC1.1 0x00742250 PC1.0 0x007423E0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* pkStrings);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00723050 XB1.2.1 0x826188B8 PC1.2 0x008EE970 PC1.1 0x00741CA0 PC1.0 0x00741E30 XB1.0 ?.
    virtual void ProcessClone(NiCloningProcess& kCloning);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007232B0 XB1.2.1 0x82618AD8 PC1.2 0x008EEBD0 PC1.1 0x00741EE0 PC1.0 0x00742070 XB1.0 ?.
    virtual void PostLinkObject(NiStream& kStream);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00722F00 XB1.2.1 0x826186F8 PC1.2 0x008EE820 PC1.1 0x00741B60 PC1.0 0x00741CF0 XB1.0 ?.
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate,
        bool bSelectiveUpdateTransforms, bool& bRigid);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00722B30 XB1.2.1 0x82618658 PC1.2 0x008EE450 PC1.1 0x00741790 PC1.0 0x00741920 XB1.0 ?.
    virtual void UpdatePropertiesDownward(NiPropertyState* pkParentState);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00722C00 XB1.2.1 0x82617D58 PC1.2 0x008EE520 PC1.1 0x00741850 PC1.0 0x007419E0 XB1.0 ?.
    virtual void UpdateEffectsDownward(NiDynamicEffectState* pkParentState);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00722C60 XB1.2.1 0x82617D70 PC1.2 0x008EE580 PC1.1 0x007418D0 PC1.0 0x00741A60 XB1.0 ?.
    virtual void ApplyTransform(const NiMatrix3& kMat,
        const NiPoint3& kTrn, bool bOnLeft);
    // Name & args src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x007227A0 XB1.2.1 0x82617C58 PC1.2 0x008EE0C0 PC1.1 0x00741440 PC1.0 0x007415D0 XB1.0 ?.
    virtual void OnVisible(NiCullingProcess& kCuller);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00722FC0 XB1.2.1 0x82618828 PC1.2 0x008EE8E0 PC1.1 0x00741C20 PC1.0 0x00741DB0 XB1.0 ?.
    virtual void PurgeRendererData(NiRenderer* pkRenderer);
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00722A10 XB1.2.1 0x826185C8 PC1.2 0x008EE330 PC1.1 0x00741630 PC1.0 0x007417C0 XB1.0 ?.
    virtual void RenderImmediate(NiRenderer* pkRenderer);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00722A10 XB1.2.1 ? PC1.2 F0x008EE330 PC1.1 F0x00741630 PC1.0 F0x007417C0 XB1.0 ?.
    virtual void OnlyRenderImmediate(NiRenderer* renderer);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00722A50 XB1.2.1 0x826185E0 PC1.2 0x008EE370 PC1.1 0x00741670 PC1.0 0x00741800 XB1.0 ?.
    virtual void SetModelData(NiGeometryData* pkModelData);
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00722A90 XB1.2.1 0x82617C68 PC1.2 0x008EE3B0 PC1.1 0x007416E0 PC1.0 0x00741870 XB1.0 ?.
    virtual void CalculateNormals();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (+pkRenderer&&; NiRenderer::CAPS_HARDWARESKINNING -> 2).
    // FUNCTION PC1.2.1 0x00722F40 XB1.2.1 0x82618750 PC1.2 0x008EE860 PC1.1 0x00741BA0 PC1.0 0x00741D30 XB1.0 ?.
    virtual void CalculateConsistency(bool bTool = false);
protected:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00722AA0 XB1.2.1 0x82617C80 PC1.2 0x008EE3C0 PC1.1 0x007416F0 PC1.0 0x00741880 XB1.0 ?.
    virtual void UpdateWorldBound();

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometryData* GetModelData() const { return m_spModelData; }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiAdditionalGeometryData* GetAdditionalGeometryData() { return m_spModelData->GetAdditionalGeometryData(); }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSortObject(bool bSort) { SetBit(!bSort, DISABLE_SORTING); }
    // Name src: Gamebryo 2.3.0.1.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetSortObject() const { return !GetBit(DISABLE_SORTING); }
#ifdef VIBLIVION
    // Return raw pointers without temporary NiPointer refcount churn: while the render thread draws,
    // main parks replaced states in g_kRtParked (rc == 0) until RenderThreadSync(), and a temporary
    // NiPointer on the render thread would resurrect rc 0 -> 1 -> 0 and delete the parked state mid-draw.
    NiPropertyState* GetPropertyState() const { return m_spPropertyState; }
    NiDynamicEffectState* GetEffectState() const { return m_spEffectState; }
#else
    // Both accessors return an owning reference to the cached state.
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00405760 XB1.2.1 ? PC1.2 0x00405720 PC1.1 0x00405010 PC1.0 0x00405060 XB1.0 ?.
    NiPointer<NiPropertyState> GetPropertyState() const;
    // Name src: Gamebryo 2.0. Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007016D0 XB1.2.1 0x8254F470 PC1.2 0x00805B20 PC1.1 0x006F2F30 PC1.0 0x006F3110 XB1.0 ?.
    NiPointer<NiDynamicEffectState> GetEffectState() const { return m_spEffectState; }
#endif
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPropertyState* GetPropertyStateP() const { return m_spPropertyState; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiSkinInstance* GetSkinInstance() const { return m_spSkinInstance; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiShader* GetShader() const { return m_spShader; }
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x004EC910 XB1.2.1 ? PC1.2 0x004EC8E0 PC1.1 0x004E2560 PC1.0 0x004E2790 XB1.0 ?.
    void SetShader(NiShader* pkShader) { m_spShader = pkShader; }
    // FUNCTION PC1.2.1 0x00722850 XB1.2.1 0x826183A0 PC1.2 0x008EE170 PC1.1 0x007414F0 PC1.0 0x00741680 XB1.0 ?.
    virtual ~NiGeometry();

protected:
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00723020 XB1.2.1 0x826180C8 PC1.2 0x008EE940 PC1.1 0x00741C70 PC1.0 0x00741E00 XB1.0 ?.
    void CopyMembers(NiGeometry* destination, NiCloningProcess& cloning);

    NiPointer<NiPropertyState> m_spPropertyState; // AC. Name src: Gamebryo 1.2.2.6
    NiPointer<NiDynamicEffectState> m_spEffectState; // B0. Name src: Gamebryo 1.2.2.6
    NiPointer<NiGeometryData> m_spModelData; // B4. Name src: Gamebryo 1.2.2.6
    NiPointer<NiSkinInstance> m_spSkinInstance; // B8. Name src: Gamebryo 1.2.2.6
    NiPointer<NiShader> m_spShader;      // BC. Name src: Gamebryo 1.2.2.6

public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned short GetVertexCount() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3* GetVertices() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetActiveVertexCount(unsigned short usActive);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned short GetActiveVertexCount() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CreateNormals(bool bInitialize);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint3* GetNormals() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometryData::DataFlags GetNormalBinormalTangentMethod() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetModelBound(const NiBound& kBound);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiBound& GetModelBound() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CreateColors(bool bInitialize);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiColorA* GetColors() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    unsigned short GetTextureSets() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint2* GetTextures() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPoint2* GetTextureSet(unsigned short usSet) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetSkinInstance(NiSkinInstance* pkSkinInstance);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPropertyState(NiPropertyState* pkState);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetEffectState(NiDynamicEffectState* pkState);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiGeometryData::Consistency GetConsistency() const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetConsistency(NiGeometryData::Consistency eConsistency);
public:
    enum
    {
        WORLD_BOUND_CHANGE = 128,
    };

    // Name src: OR PDB. Body: Gamebryo 2.3 donor.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetAdditionalGeometryData(NiAdditionalGeometryData* pkData);
};

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned short NiGeometry::GetVertexCount() const
{
    return m_spModelData->GetVertexCount();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint3* NiGeometry::GetVertices() const
{
    return m_spModelData->GetVertices();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeometry::SetActiveVertexCount(unsigned short usActive)
{
    m_spModelData->SetActiveVertexCount(usActive);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned short NiGeometry::GetActiveVertexCount() const
{
    return m_spModelData->GetActiveVertexCount();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeometry::CreateNormals(bool bInitialize)
{
    m_spModelData->CreateNormals(bInitialize);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint3* NiGeometry::GetNormals() const
{
    return m_spModelData->GetNormals();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiGeometryData::DataFlags NiGeometry::GetNormalBinormalTangentMethod()
    const
{
    return m_spModelData->GetNormalBinormalTangentMethod();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeometry::SetModelBound(const NiBound& kBound)
{
    m_spModelData->SetBound(kBound);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiBound& NiGeometry::GetModelBound() const
{
    return m_spModelData->GetBound();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeometry::CreateColors(bool bInitialize)
{
    m_spModelData->CreateColors(bInitialize);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiColorA* NiGeometry::GetColors() const
{
    return m_spModelData->GetColors();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned short NiGeometry::GetTextureSets() const
{
    return m_spModelData->GetTextureSets();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint2* NiGeometry::GetTextures() const
{
    return m_spModelData->GetTextures();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiPoint2* NiGeometry::GetTextureSet(unsigned short usSet) const
{
    return m_spModelData->GetTextureSet(usSet);
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeometry::SetSkinInstance(NiSkinInstance* pSkinInstance)
{
    m_spSkinInstance = pSkinInstance;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeometry::SetPropertyState(NiPropertyState* pkState)
{
    m_spPropertyState = pkState;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeometry::SetEffectState(NiDynamicEffectState* pkState)
{
    m_spEffectState = pkState;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline NiGeometryData::Consistency NiGeometry::GetConsistency() const
{
    return m_spModelData->GetConsistency();
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiGeometry::SetConsistency(
    NiGeometryData::Consistency eConsistency)
{
    m_spModelData->SetConsistency(eConsistency);
}

class NiPSysModifier;

template <>
class NiTListBase<NiTPointerAllocator<unsigned int>,
    NiPointer<NiPSysModifier> >
{
public:
    // Type location src: inferred.
    // CLASS Node. Name src: Gamebryo 1.2.2.6
    struct Node
    {
        Node* m_pkNext;  // Name src: inferred
        Node* m_pkPrev;  // Name src: inferred
        NiPointer<NiPSysModifier> m_pkData;  // Name src: inferred
    };

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiTListBase()
    {
        m_uiCount = 0;
        m_pkHead = 0;
        m_pkTail = 0;
    }
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiTListBase() {}
    virtual void* NewItem() = 0;
    virtual void DeleteItem(void* item) = 0;
    void FreeAllNodes();

    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer<NiPSysModifier>& GetNext(Node*& position) const
    {
        NiPointer<NiPSysModifier>* result = &position->m_pkData;
        position = position->m_pkNext;
        return *result;
    }

    Node* m_pkHead;  // Name src: Gamebryo 1.2.2.6
    Node* m_pkTail;  // Name src: Gamebryo 1.2.2.6
    UInt32 m_uiCount;  // Name src: Gamebryo 1.2.2.6

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetSize() const { return m_uiCount; }

    // Donor iteration API (Gamebryo 2.3 NiTListBase).
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsEmpty() const { return m_uiCount == 0; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetHeadPos() const { return m_pkHead; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetTailPos() const { return m_pkTail; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer<NiPSysModifier>& GetNext(void*& position) const
    {
        return GetNext(reinterpret_cast<Node*&>(position));
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer<NiPSysModifier>& GetPrev(void*& position) const
    {
        Node* node = static_cast<Node*>(position);
        position = node->m_pkPrev;
        return node->m_pkData;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* GetNextPos(void* position) const
    {
        return position ? static_cast<Node*>(position)->m_pkNext : 0;
    }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer<NiPSysModifier>& Get(void* position) const
    {
        return static_cast<Node*>(position)->m_pkData;
    }
};

template <>
class NiTPointerListBase<NiTPointerAllocator<unsigned int>,
    NiPointer<NiPSysModifier> > : public NiTListBase<
        NiTPointerAllocator<unsigned int>, NiPointer<NiPSysModifier> >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiTPointerListBase() { FreeAllNodes(); }
    virtual void* NewItem();
    virtual void DeleteItem(void* item);
    void AddHead(const NiPointer<NiPSysModifier>& modifier);
    void AddTail(const NiPointer<NiPSysModifier>& modifier);
    Node* InsertBefore(Node* node, const NiPointer<NiPSysModifier>& modifier);
};

// CLASS NiTPointerList. Name src: EXE
template <>
class NiTPointerList<NiPointer<NiPSysModifier> > : public
    NiTPointerListBase<NiTPointerAllocator<unsigned int>,
        NiPointer<NiPSysModifier> >
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    virtual ~NiTPointerList() {}
};

typedef NiTPointerList<NiPointer<NiPSysModifier> > NiPSysModifierList;

typedef NiTStringPointerMap<NiPSysModifier*> NiPSysModifierMap;

#ifdef XENON
// Xbox: 16-byte NiMatrix3 rows make each NiTransform 0xC bytes larger.
#else
#endif

#endif
