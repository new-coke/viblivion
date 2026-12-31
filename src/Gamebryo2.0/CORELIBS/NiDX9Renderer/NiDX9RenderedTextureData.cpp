// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9RenderedTextureData.cpp).
#include <assert.h>
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX92DBufferData.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"

extern void NiDX9Warning(const char* format, ...);
extern const char* NiDX9ErrorString(unsigned int result);

// FUNCTION PC1.2.1 0x007616E0 XB1.2.1 ? PC1.2 0x0089A5A0 PC1.1 0x006C6180 PC1.0 0x006C6060 XB1.0 ?.
__declspec(nothrow) NiDX9RenderedTextureData::~NiDX9RenderedTextureData()
{
    g_renderedTextureMemory -= m_uiMemorySize;
    UInt32 rounded = m_uiMemorySize & 0xFFFFF000;
    UInt32 waste = 0;
    if (rounded != m_uiMemorySize)
        waste = rounded - m_uiMemorySize + 0x1000;
    g_renderedTexturePageWaste -= waste;

    m_pkRenderer->RemoveRenderedTextureData((NiRenderedTexture*)m_pkTexture);
}

// The ctor below emits the vtable.
// FUNCTION PC1.2.1 0x00761A30 XB1.2.1 0x824DE8E0 PC1.2 0x0089A8F0 PC1.1 0x006C64F0 PC1.0 0x006C63D0 XB1.0 ?.

// Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007616A0 XB1.2.1 ? PC1.2 0x0089A570 PC1.1 0x006C6150 PC1.0 0x006C6030 XB1.0 ?.
NiDX9RenderedTextureData::NiDX9RenderedTextureData(
    NiRenderedTexture* pkTexture, NiDX9Renderer* pkRenderer)
    : NiDX9TextureData(pkTexture, pkRenderer), m_uiMemorySize(0)
{
}

// Name src: EXE.
// FUNCTION PC1.2.1 0x00761730 XB1.2.1 ? PC1.2 0x0089A5F0 PC1.1 0x006C61D0 PC1.0 0x006C60B0 XB1.0 ?.
const NiPixelFormat* NiDX9RenderedTextureData::CreateSurf(
    NiRenderedTexture* texture)
{
    if (!texture)
        return NULL;

    m_uiWidth = texture->GetWidth();
    m_uiHeight = texture->GetHeight();
    m_uiLevels = 1;

    const NiTexture::FormatPrefs kPrefs = texture->GetFormatPreferences();
    const NiPixelFormat* format = FindClosestPixelFormat(kPrefs,
        GetRenderer()->m_aapkTextureFormats[1]);

    m_kPixelFormat = *format;

    UInt32 d3dFormat = format->GetRendererHint();
    UInt32 usage = 0;
    UInt32 pool = D3DPOOL_DEFAULT;
    if (texture->m_ucUnrecovered3C)
        usage = D3DUSAGE_RENDERTARGET;
    else
        pool = D3DPOOL_MANAGED;
    if (texture->m_ucUnrecovered34)
        d3dFormat = texture->m_uiUnrecovered38;

    UInt32 uiLevels = 1;
#ifdef VIBLIVION
    if (kPrefs.m_eMipMapped == NiTexture::FormatPrefs::YES && (usage & D3DUSAGE_RENDERTARGET))
    {
        usage |= D3DUSAGE_AUTOGENMIPMAP;
        uiLevels = 0;
    }
#endif

    rhi::Device* pkD3DDevice9 = GetRenderer()->m_pkD3DDevice9;
    rhi::Texture* pkD3DTexture = NULL;
    HRESULT eD3DRet = pkD3DDevice9->CreateTexture(m_uiWidth, m_uiHeight, uiLevels,
        usage, (D3DFORMAT)d3dFormat, (D3DPOOL)pool, &pkD3DTexture, NULL);
    if (FAILED(eD3DRet))
    {
       NiDX9Renderer::Warning("NiDX9RenderedTextureData::CreateSurf> "
           "Failed CreateImageSurface - %s", 
            NiDX9ErrorString((unsigned int)eD3DRet));
        m_pkD3DTexture = NULL;
        return NULL;
    }
    m_pkD3DTexture = pkD3DTexture;
#ifdef VIBLIVION
    m_uiLevels = pkD3DTexture->GetLevelCount();
    UInt32 uiPixels = 0;
    UInt32 uiLW = m_uiWidth;
    UInt32 uiLH = m_uiHeight;
    for (UInt32 l = 0; l < m_uiLevels; ++l)
    {
        uiPixels += uiLW * uiLH;
        if (uiLW > 1)
            uiLW >>= 1;
        if (uiLH > 1)
            uiLH >>= 1;
    }
    m_uiMemorySize = uiPixels;
#else
    m_uiMemorySize = m_uiHeight * m_uiWidth;
#endif
    switch (d3dFormat)
    {
    case D3DFMT_R5G6B5:
    case D3DFMT_X1R5G5B5:
    case D3DFMT_A1R5G5B5:
    case D3DFMT_A4R4G4B4:
    case D3DFMT_L16:
        m_uiMemorySize *= 2;
        break;
    case D3DFMT_R8G8B8:
        m_uiMemorySize *= 3;
        break;
    case D3DFMT_A8R8G8B8:
    case D3DFMT_X8R8G8B8:
    case D3DFMT_R32F:
        m_uiMemorySize *= 4;
        break;
    case D3DFMT_A16B16G16R16:
    case D3DFMT_A16B16G16R16F:
        m_uiMemorySize *= 8;
        break;
    case D3DFMT_A32B32G32R32F:
        m_uiMemorySize *= 16;
        break;
    }

    g_renderedTextureMemory += m_uiMemorySize;
    UInt32 rounded = m_uiMemorySize & 0xFFFFF000;
    UInt32 waste = 0;
    if (rounded != m_uiMemorySize)
        waste = rounded - m_uiMemorySize + 0x1000;
    g_renderedTexturePageWaste += waste;
    return format;
}

// Name src: EXE. Args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1.
// FUNCTION PC1.2.1 0x00761920 XB1.2.1 0x825D8738 PC1.2 0x0089A7E0 PC1.1 0x006C63E0 PC1.0 0x006C62C0 XB1.0 ?.
NiDX9RenderedTextureData* NiDX9RenderedTextureData::Create(NiRenderedTexture* pkTexture, NiDX9Renderer* pkRenderer)
{
    NiDX9RenderedTextureData* pkThis = new NiDX9RenderedTextureData(
        pkTexture, pkRenderer);

    const NiPixelFormat* pkFmt = pkThis->CreateSurf(pkTexture);
    if (!pkFmt)
    {
        delete pkThis;
        return NULL;
    }

    pkThis->m_pkTexture->SetRendererData(pkThis);

    D3DBaseTexturePtr pkD3DBaseTex = pkThis->GetD3DTexture();
    assert(pkD3DBaseTex != NULL);
    rhi::Surface* pkSurf = NULL;
    
    // Grab the Ni2DBuffer from the NiRenderedTexture. This will
    // hold the DX9 Surface that we are rendering to.
    Ni2DBuffer* pkBuffer = pkTexture->GetBuffer();
    assert(pkBuffer != NULL);
    
    D3DTexturePtr pkD3DTex = NULL;
    // To get the 1st mip surface of the texture, we must have a 
    // Direct3DTexture9. Note that the QueryInterface method bumps the 
    // refcount up one.
    // RHI: QueryInterface(IID_IDirect3DTexture9) becomes a resource type check.
    HRESULT hr = D3DERR_INVALIDCALL;
    if (pkD3DBaseTex->GetType() == D3DRTYPE_TEXTURE)
    {
        pkD3DTex = static_cast<D3DTexturePtr>(pkD3DBaseTex);
        pkD3DTex->AddRef();
        hr = D3D_OK;
    }

    if (FAILED(hr))
    {
        NiDX9Renderer::Warning("NiDX9RenderedTextureData::Create> "
           "Failed QueryInterface IID_IDirect3DTexture9 - %s", 
            NiDX9ErrorString((unsigned int)hr));
        delete pkThis;
        return NULL;
    }
    
    // Create the 2D buffer data. This will manage the DX9 surface
    // and automatically fills in the Ni2DBuffer::RendererData for us
    // as a side effect.
    NiDX92DBufferData* pkBuffData = NiDX9TextureBufferData::Create(pkD3DTex, 
        pkBuffer);
    
    // Decrement the refcount from the QueryInterface call or else we leak.
    NiDX9Renderer::ReleaseResource(pkD3DTex);

    if (!pkBuffData)
    {
        NiDX9Renderer::Warning("NiDX9RenderedTextureData::Create> "
           "Failed NiDX92DBufferData::Create - %s", "");
        delete pkThis;
        return NULL;
    }

    return pkThis;
}
