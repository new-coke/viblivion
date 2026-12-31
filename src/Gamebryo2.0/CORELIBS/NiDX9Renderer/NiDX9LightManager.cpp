// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9LightManager.cpp).
#include <assert.h>
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9LightManager.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9RenderState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDirectionalLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiDynamicEffectState.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSpotLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include <string.h>

extern const float g_unkB3F9A4;
// INIT PC1.2.1 0x00A10B60 XB1.2.1 ? PC1.2 0x00A05860 PC1.1 0x009D9790 PC1.0 0x009C8140 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B42844 XB1.2.1 ? PC1.2 0x00BA3C7C PC1.1 0x00B00E64 PC1.0 0x00AE71E4 XB1.0 ?. Name src: Gamebryo 1.2.2.6
const float NiDX9LightManager::LightEntry::ms_fRangeMax = NiSqrt(FLT_MAX);

// Name src: inferred.
// FUNCTION PC1.2.1 0x00775FA0 XB1.2.1 ? PC1.2 0x008B7180 PC1.1 0x006DAE10 PC1.0 0x006DAE60 XB1.0 ?.
UInt32 NiDX9LightManager::GetFreeLightIndex()
{
#ifdef VIBLIVION
    UInt32 scanned = 0;
    UInt32 result = 0;
    bool found = false;
    do
    {
        UInt32 index = m_uiNextAvailableIndex;
        UInt32 word = index >> 5;
        UInt32 bit = 1u << (index & 0x1F);
        UInt32 bits = m_auiValidIndices[word];
        if (!(bit & bits))
        {
            m_auiValidIndices[word] = bits | bit;
            result = index;
            found = true;
        }
        m_uiNextAvailableIndex++;
        if (m_uiNextAvailableIndex == 4096)
            m_uiNextAvailableIndex = 0;
    }
    while (!found && ++scanned < 4096);
    return result;
#else
    UInt32 result = m_uiNextAvailableIndex;
    bool found = false;
    do
    {
        UInt32 index = m_uiNextAvailableIndex;
        UInt32 word = index >> 5;
        UInt32 bit = 1 << (index & 0x1F);
        UInt32 bits = m_auiValidIndices[word];
        if (!(bit & bits))
        {
            m_auiValidIndices[word] = bits | bit;
            found = true;
        }
        m_uiNextAvailableIndex++;
        if (m_uiNextAvailableIndex == 4096)
            m_uiNextAvailableIndex = 0;
    }
    while (!found);
    return result;
#endif
}

// Name & args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00775FF0 XB1.2.1 ? PC1.2 0x008B71D0 PC1.1 0x006DAE70 PC1.0 0x006DAEC0 XB1.0 ?.
bool NiDX9LightManager::LightEntry::Update(NiLight& kLight)
{
    unsigned int uiRevID = kLight.GetRevisionID();

    bool bAttenuation = false;

    if (m_uiRevID != uiRevID)
    {
        m_uiRevID = uiRevID;

        memset(&m_kD3DLight, 0, sizeof(D3DLIGHT9));

        NiDynamicEffect::EffectType eType = kLight.GetEffectType();

        assert(eType != NiDynamicEffect::AMBIENT_LIGHT);

        switch (eType)
        {
        case NiDynamicEffect::DIR_LIGHT :
            {
                m_kD3DLight.Type = D3DLIGHT_DIRECTIONAL;            

                const NiPoint3& kDir 
                    = ((NiDirectionalLight*)(&kLight))->GetWorldDirection();

                m_kD3DLight.Direction.x = kDir.x;        
                m_kD3DLight.Direction.y = kDir.y;        
                m_kD3DLight.Direction.z = kDir.z;        
            }
            break;
        case NiDynamicEffect::POINT_LIGHT :
            {
                m_kD3DLight.Type = D3DLIGHT_POINT;            

                const NiPoint3& kPos 
                    = ((NiPointLight*)(&kLight))->GetWorldLocation();

                m_kD3DLight.Position.x = kPos.x;         
                m_kD3DLight.Position.y = kPos.y;         
                m_kD3DLight.Position.z = kPos.z;         

                bAttenuation = true;
            }
            break;
        case NiDynamicEffect::SPOT_LIGHT :
            {
                m_kD3DLight.Type = D3DLIGHT_SPOT;            

                NiSpotLight* pkSpot = (NiSpotLight*)&kLight;
                const NiPoint3& kPos = pkSpot->GetWorldLocation();
                const NiPoint3& kDir = pkSpot->GetWorldDirection();

                m_kD3DLight.Position.x = kPos.x;         
                m_kD3DLight.Position.y = kPos.y;         
                m_kD3DLight.Position.z = kPos.z;         

                m_kD3DLight.Direction.x = kDir.x;        
                m_kD3DLight.Direction.y = kDir.y;        
                m_kD3DLight.Direction.z = kDir.z;        

                // We use the half-angle in NI, D3D uses the full angle,
                // so we multiply by 2 in the conversion to radians
                m_kD3DLight.Theta = 0.0f;
                m_kD3DLight.Phi = pkSpot->GetSpotAngle()*NI_PI/90.0f;
                
                m_kD3DLight.Falloff = pkSpot->GetSpotExponent();          

                bAttenuation = true;
            }
            break;
        };

        if (bAttenuation)
        {
            // we assume that bAttenuation is only set if the kLight is a
            // point kLight or a spot kLight
            NiPointLight* pkPoint = (NiPointLight*)&kLight;

            m_kD3DLight.Attenuation0 = pkPoint->GetConstantAttenuation();     
            m_kD3DLight.Attenuation1 = pkPoint->GetLinearAttenuation();     
            m_kD3DLight.Attenuation2 = pkPoint->GetQuadraticAttenuation();     

            m_kD3DLight.Range = ms_fRangeMax;    
        }

        float fDimmer = kLight.GetDimmer();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        NiColor kAmbient = kLight.GetAmbientColor() * fDimmer;
        NiColor kDiffuse = kLight.GetDiffuseColor() * fDimmer;
        NiColor kSpecular = kLight.GetSpecularColor() * fDimmer;
#else
        NiColor kAmbient = kLight.GetAmbientColor();
        NiColor kDiffuse = kLight.GetDiffuseColor();
        NiColor kSpecular = kLight.GetSpecularColor();
        kAmbient *= fDimmer;
        kDiffuse *= fDimmer;
        kSpecular *= fDimmer;
#endif

        m_kD3DLight.Ambient.r = kAmbient.r;
        m_kD3DLight.Ambient.g = kAmbient.g;
        m_kD3DLight.Ambient.b = kAmbient.b;
        m_kD3DLight.Ambient.a = 1.0f;

        m_kD3DLight.Diffuse.r = kDiffuse.r;
        m_kD3DLight.Diffuse.g = kDiffuse.g;
        m_kD3DLight.Diffuse.b = kDiffuse.b;
        m_kD3DLight.Diffuse.a = 1.0f;

        m_kD3DLight.Specular.r = kSpecular.r;
        m_kD3DLight.Specular.g = kSpecular.g;
        m_kD3DLight.Specular.b = kSpecular.b;
        m_kD3DLight.Specular.a = 1.0f;

        return true;
    }
    else
    {
        return false;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00776240 XB1.2.1 ? PC1.2 0x008B7420 PC1.1 0x006DB030 PC1.0 0x006DB080 XB1.0 ?.
void NiDX9LightManager::InitRenderModes()
{
    m_pkRenderState->SetRenderState(D3DRS_AMBIENT, 0, false);
    m_pkRenderState->SetRenderState(D3DRS_LIGHTING, 0, false);
    m_eApply = 0;
    m_bAmbientDiffuse = false;
    m_eSourceMode = 0;
    m_pkRenderState->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, 0, false);
    m_pkRenderState->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, 0, false);
    m_pkRenderState->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 0, false);
    m_bLastAmbientDiffuse = false;
    m_pkLastState = m_pkInvalidState;
}

// Name & locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x007762D0 XB1.2.1 ? PC1.2 0x008B74B0 PC1.1 0x006DB0C0 PC1.0 0x006DB110 XB1.0 ?.
void NiDX9LightManager::NextFrame()
{
    // Disable all active lights
    while (m_kDeviceLights.GetSize())
    {
        NiLight* pkActive = m_kDeviceLights.RemoveHead();
        LightEntry* pkLightEntry = reinterpret_cast<LightEntry*>(
            pkActive->GetRendererData());
        m_pkD3DDevice9->LightEnable(pkLightEntry->m_iIndex, 0);
        pkLightEntry->m_bActive = false;
    }

    m_pkLastState = m_pkInvalidState;
}

// FUNCTION PC1.2.1 0x007766E0 XB1.2.1 ? PC1.2 0x008B7870 PC1.1 0x006DB5C0 PC1.0 0x006DB610 XB1.0 ?.
NiDX9LightManager::NiDX9LightManager(NiDX9RenderState* pkRenderState,
    void* device) throw()
    : m_kLights(37)
{
    assert(pkRenderState);
    assert(pkD3DDevice9);

    m_pkRenderState = pkRenderState;
    m_pkInvalidState = reinterpret_cast<const NiDynamicEffectState*>(-1);
    m_pkD3DDevice9 = static_cast<D3DDevicePtr>(device);
    m_pkD3DDevice9->AddRef();  // was a raw COM vtable call (slot 1 = IUnknown::AddRef); the RHI vtable differs
    m_uiNextAvailableIndex = 0;
    memset((void*)m_auiValidIndices, 0, 
        LIGHTINDEXARRAYSIZE * sizeof(unsigned int));

    InitRenderModes();
}

// FUNCTION PC1.2.1 0x00776780 XB1.2.1 ? PC1.2 0x008B7910 PC1.1 0x006DB1A0 PC1.0 0x006DB1F0 XB1.0 ?.
NiDX9LightManager::~NiDX9LightManager() throw()
{
    while (m_kLights.GetCount())
    {
        NiLight* pkLight;
        LightEntry* pkLightEntry;

        NiTMapIterator kIter = m_kLights.GetFirstPos();
        NiLight* light;
        LightEntry* entry;
        m_kLights.GetNext(kIter, light, entry);
        m_kLights.RemoveAt(light);
        light->m_pvRendererData = 0;
        UInt32 index = entry->m_iIndex;
#ifdef VIBLIVION
        UInt32 bit = 1u << (index & 0x1F);
#else
        UInt32 bit = 1 << (index & 0x1F);
#endif
        UInt32 word = index >> 5;
        m_auiValidIndices[word] = m_auiValidIndices[word] & ~bit;
        delete entry;
    }

    while (m_kDeviceLights.GetSize())
        m_kDeviceLights.RemoveHead();

    if (m_pkD3DDevice9)
    {
        D3D_POINTER_RELEASE(m_pkD3DDevice9);
        m_pkD3DDevice9 = 0;
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007763A0 XB1.2.1 ? PC1.2 0x008B7580 PC1.1 0x006DB2D0 PC1.0 0x006DB320 XB1.0 ?.
void NiDX9LightManager::SetLights(const NiDynamicEffectState* effects)
{
    NiColorA ambient;
    ambient.r = 0.0f;
    ambient.g = 0.0f;
    ambient.b = 0.0f;

    NiTListItem<NiLight*>* position = m_kDeviceLights.GetHeadPos();
    while (position)
    {
        NiLight*& deviceLight = position->m_element;
        position = position->m_pkNext;
        static_cast<LightEntry*>(
            (void*)deviceLight->GetRendererData())->m_bNeedsRemoval = true;
    }

    if (m_bAmbientDiffuse)
    {
        NiDynEffectStateIter effectPosition = 0;
        if (effects)
            effectPosition = effects->GetLightHeadPos();
        UInt32 count = 0;
        while (effectPosition && count < 8)
        {
            NiLight* light = !effectPosition ? 0 : effects->GetNextLight(effectPosition);
            if (light->GetSwitch() && !(light->GetDimmer() < 0.01f))
            {
                if (light->GetEffectType() == NiDynamicEffect::AMBIENT_LIGHT)
                {
                    float dimmer = light->GetDimmer();
                    ambient.r += light->GetAmbientColor().r * dimmer;
                    ambient.g += light->GetAmbientColor().g * dimmer;
                    ambient.b += light->GetAmbientColor().b * dimmer;
                }
                else
                {
                    LightEntry* entry = reinterpret_cast<LightEntry*>(
                        light->GetRendererData());
                    // a new entry is updated by its constructor, so it is always sent to the device
                    bool bUpdate;
                    if (entry)
                    {
                        bUpdate = entry->Update(*light);
                    }
                    else
                    {
                        int index = GetFreeLightIndex();
                        entry = new LightEntry(*light, index);
                        m_kLights.SetAt(light, entry);
                        light->m_pvRendererData = entry;
                        bUpdate = true;
                    }
                    if (bUpdate)
                        m_pkD3DDevice9->SetLight(entry->m_iIndex, entry->GetD3DLight());
                    if (!entry->m_bActive)
                    {
                        m_pkD3DDevice9->LightEnable(entry->m_iIndex, 1);
                        entry->m_bActive = true;
                        m_kDeviceLights.AddHead(light);
                    }
                    count++;
                    entry->m_bNeedsRemoval = false;
                }
            }
        }
    }

    NiTListIterator node = m_kDeviceLights.GetHeadPos();
    while (node)
    {
        NiTListIterator current = node;
        LightEntry* entry = reinterpret_cast<LightEntry*>(
            m_kDeviceLights.GetNext(node)->GetRendererData());
        if (entry->m_bNeedsRemoval)
        {
            m_pkD3DDevice9->LightEnable(entry->m_iIndex, 0);
            entry->m_bActive = false;
            m_kDeviceLights.RemovePos(current);
        }
    }

#if OBLIVION_VERSION < OBLIVION_1_2_0214
    UInt32 red = (UInt32)(ambient.r * 255.0f);
#else
    UInt32 red = (UInt32)(ambient.r * 255.0);
#endif
    if (red > 255)
        red = 255;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    UInt32 green = (UInt32)(ambient.g * 255.0f);
#else
    UInt32 green = (UInt32)(ambient.g * 255.0);
#endif
    if (green > 255)
        green = 255;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    UInt32 blue = (UInt32)(ambient.b * 255.0f);
#else
    UInt32 blue = (UInt32)(ambient.b * 255.0);
#endif
    if (blue > 255)
        blue = 255;
    m_pkRenderState->SetRenderState(D3DRS_AMBIENT,
        D3DCOLOR_XRGB(red, green, blue), false);
}

// Name src: EXE. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x00776690 XB1.2.1 ? PC1.2 F0x007FD640 PC1.1 F0x006FEBC0 PC1.0 F0x005B2CB0 XB1.0 ?.
template <>
NiLight* NiTPointerListBase<NiTPointerAllocator<UInt32>, NiLight*>::Remove(
    NiLight* const& element)
{
    NiTListIterator pos = FindPos(element);
    if (pos)
        return RemovePos(pos);
    return element;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 2.3.0.1 (UpdateLights -> SetLights).
// FUNCTION PC1.2.1 0x00776880 XB1.2.1 ? PC1.2 0x008B7A10 PC1.1 0x006DB650 PC1.0 0x006DB6A0 XB1.0 ?.
void NiDX9LightManager::SetState(const NiDynamicEffectState* pkState, const NiTexturingProperty* pkTex, const NiVertexColorProperty* pkColor)
{
    m_eApply = pkTex->GetApplyMode();

    // If the apply mode is replace, and we have a texture, then we just
    // want to disable vertex colors and lighting and return to ensure that
    // we don't have a chance of computing expensive and unused vertex colors
    const NiTexturingProperty::Map* pkBase = pkTex->GetBaseMap();
    if (pkBase && pkBase->GetTexture() && 
        (m_eApply == NiTexturingProperty::APPLY_REPLACE))
    {
        m_pkRenderState->SetRenderState(D3DRS_LIGHTING, false);

        return;
    }

    NiVertexColorProperty::SourceVertexMode eSource = 
        pkColor->GetSourceMode();
    NiVertexColorProperty::LightingMode eLighting = 
        pkColor->GetLightingMode();

    bool bLighting = false;

    if (eLighting == NiVertexColorProperty::LIGHTING_E)
    {
        switch (eSource)
        {
        case NiVertexColorProperty::SOURCE_IGNORE:
        case NiVertexColorProperty::SOURCE_AMB_DIFF:
            bLighting = true;
            m_bAmbientDiffuse = false;
            if (m_eSourceMode == NiVertexColorProperty::SOURCE_EMISSIVE)
            {
                m_pkRenderState->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                m_pkRenderState->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                m_pkRenderState->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                m_eSourceMode = NiVertexColorProperty::SOURCE_IGNORE;
            }
            break;

        case NiVertexColorProperty::SOURCE_EMISSIVE:
            bLighting = false;
            break;
        }
    }
    else
    {
        if (eSource != m_eSourceMode)
        {
            switch (eSource)
            {
            case NiVertexColorProperty::SOURCE_IGNORE:
                m_pkRenderState->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                m_pkRenderState->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                m_pkRenderState->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                break;
            
            case NiVertexColorProperty::SOURCE_AMB_DIFF:
                m_pkRenderState->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                m_pkRenderState->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, 
                    D3DMCS_COLOR1);
                m_pkRenderState->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 
                    D3DMCS_COLOR1);
                break;
            
            case NiVertexColorProperty::SOURCE_EMISSIVE:
                m_pkRenderState->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, 
                    D3DMCS_COLOR1);
                m_pkRenderState->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                m_pkRenderState->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 
                    D3DMCS_MATERIAL);
                break;
            }
            m_eSourceMode = eSource;
        }
        bLighting = true;
        m_bAmbientDiffuse = true;
    }

    if (bLighting)
    {
        m_pkRenderState->SetRenderState(D3DRS_LIGHTING, true);

        if (m_pkLastState == m_pkInvalidState ||
            (pkState != m_pkLastState) || 
            (m_bAmbientDiffuse != m_bLastAmbientDiffuse))
        {
            SetLights(pkState);
            m_pkLastState = pkState;
            m_bLastAmbientDiffuse = m_bAmbientDiffuse; 
        }
    }
    else
    {
        m_pkRenderState->SetRenderState(D3DRS_LIGHTING, false);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00776A30 XB1.2.1 ? PC1.2 0x008B7BC0 PC1.1 0x006DB830 PC1.0 0x006DB880 XB1.0 ?.
void NiDX9LightManager::RemoveLight(NiLight& light)
{
    LightEntry* entry = reinterpret_cast<LightEntry*>(light.GetRendererData());
    LightEntry* found = entry;
    if (entry)
    {
        m_kLights.GetAt(&light, found);
        m_pkD3DDevice9->LightEnable(entry->m_iIndex, 0);
        entry->m_bActive = false;
        m_kLights.RemoveAt(&light);
        NiLight* lightPointer = &light;
        m_kDeviceLights.Remove(lightPointer);
        light.m_pvRendererData = 0;
        UInt32 index = entry->m_iIndex;
#ifdef VIBLIVION
        UInt32 bit = 1u << (index & 0x1F);
#else
        UInt32 bit = 1 << (index & 0x1F);
#endif
        UInt32 word = index >> 5;
        m_auiValidIndices[word] = m_auiValidIndices[word] & ~bit;
        delete entry;
    }
    else if (m_kLights.GetAt(&light, found))
    {
        m_kLights.RemoveAt(&light);
        NiLight* lightPointer = &light;
        m_kDeviceLights.Remove(lightPointer);
        light.m_pvRendererData = 0;
        UInt32 index = found->m_iIndex;
#ifdef VIBLIVION
        UInt32 bit = 1u << (index & 0x1F);
#else
        UInt32 bit = 1 << (index & 0x1F);
#endif
        UInt32 word = index >> 5;
        m_auiValidIndices[word] = m_auiValidIndices[word] & ~bit;
    }
}

// Name src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00776B10 XB1.2.1 ? PC1.2 0x008B7CA0 PC1.1 0x006DB910 PC1.0 0x006DB960 XB1.0 ?.
void NiDX9LightManager::ReleaseLights()
{
    NiTMapIterator position = m_kLights.GetFirstPos();
    while (position)
    {
        NiLight* light;
        LightEntry* entry = 0;
        m_kLights.GetNext(position, light, entry);
        if (!entry)
            continue;
        m_pkD3DDevice9->LightEnable(entry->m_iIndex, 0);
        entry->m_bActive = false;
        m_kLights.RemoveAt(light);
        m_kDeviceLights.Remove(light);
        light->m_pvRendererData = 0;
        delete entry;
    }
#ifdef VIBLIVION
    m_uiNextAvailableIndex = 0;
    memset(m_auiValidIndices, 0, sizeof(m_auiValidIndices));
#endif
}

