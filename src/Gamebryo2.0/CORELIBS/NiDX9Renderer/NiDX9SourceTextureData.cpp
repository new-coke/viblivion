// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9SourceTextureData.cpp).
#include <assert.h>
#include "RHI/D3DXMath.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9PixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9SourceTextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiImageConverter.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRenderer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceCubeMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSearchPath.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFilename.h"
#include <new>
#include "SDK/DirectX9/D3D9Device.h"
#include <string.h>

// GLOBAL PC1.2.1 0x00B42054 XB1.2.1 ? PC1.2 0x00BA3454 PC1.1 0x00B006A4 PC1.0 0x00AE69EC XB1.0 ?. Name src: inferred
UInt32 g_sourceTextureMemory;
// GLOBAL PC1.2.1 0x00B42058 XB1.2.1 ? PC1.2 0x00BA3458 PC1.1 0x00B006A8 PC1.0 0x00AE69F0 XB1.0 ?. Name src: inferred
UInt32 g_sourceTexturePageWaste;
// GLOBAL PC1.2.1 0x00B4283C XB1.2.1 ? PC1.2 0x00BA3C74 PC1.1 0x00B00E5C PC1.0 0x00AE71DC XB1.0 ?. Name src: inferred
UInt32 g_sourceCubeMapMemory;
// GLOBAL PC1.2.1 0x00B42840 XB1.2.1 ? PC1.2 0x00BA3C78 PC1.1 0x00B00E60 PC1.0 0x00AE71E0 XB1.0 ?. Name src: inferred
UInt32 g_sourceCubeMapPageWaste;

extern void NiDX9Warning(const char* format, ...);
extern const char* NiDX9ErrorString(unsigned int result);

// FUNCTION PC1.2.1 0x00760C60 XB1.2.1 0x825D0EA8 PC1.2 0x00899B30 PC1.1 0x006C56D0 PC1.0 0x006C55B0 XB1.0 ?.
__declspec(nothrow) NiDX9SourceTextureData::~NiDX9SourceTextureData()
{
    g_sourceTextureMemory -= m_uiMemorySize;
    UInt32 waste = 0;
    UInt32 rounded = m_uiMemorySize & 0xFFFFF000;
    if (rounded != m_uiMemorySize)
        waste = rounded - m_uiMemorySize + 0x1000;
    g_sourceTexturePageWaste -= waste;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00760C50 XB1.2.1 ? PC1.2 0x00899B20 PC1.1 0x006C56C0 PC1.0 0x006C55A0 XB1.0 ?.
NiPalette* NiDX9SourceTextureData::GetPalette() const
{
    return m_spPalette;
}

// Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (restructured).
// FUNCTION PC1.2.1 0x00760D70 XB1.2.1 ? PC1.2 0x00899C40 PC1.1 0x006C57E0 PC1.0 0x006C56C0 XB1.0 ?.
bool NiDX9SourceTextureData::UpdatePalette(NiPalette* pkNewPalette)
{
    bool bPaletteExpand = false;

    // If the Pixel Data has a Palette, We need to check for:
    // 1) New palette attached to data
    // 2) Palette elements changed
    if (pkNewPalette)
    {
        UInt32 revision = pkNewPalette->GetRevisionID();
        if (m_uiPalRevID != revision)
            bPaletteExpand = true;
        m_uiPalRevID = revision;
        if (m_spPalette.GetPointer() != pkNewPalette)
        {
            m_spPalette = pkNewPalette;
            bPaletteExpand = true;
        }
    }

    return bPaletteExpand;
}

// Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00760BF0 XB1.2.1 ? PC1.2 0x00899AB0 PC1.1 0x006C5670 PC1.0 0x006C5550 XB1.0 ?.
NiDX9SourceTextureData::NiDX9SourceTextureData(NiTexture* pkTexture, NiDX9Renderer* pkRenderer) : 
    NiDX9TextureData(pkTexture, pkRenderer),
    m_uiPalRevID(0),
    m_uiSourceRevID(0),
    m_bReplacementData(false),
    m_bMipmap(false),
    m_uiFormattedSize(0),
    m_uiLevelsSkipped(0)
{
    m_uiMemorySize = 0;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x007609C0 XB1.2.1 ? PC1.2 0x00899880 PC1.1 0x006C5410 PC1.0 0x006C52F0 XB1.0 ?.
bool NiDX9SourceTextureData::InitializeFromD3DTexture(D3DBaseTexturePtr pkD3DTexture)
{
    m_uiLevels = pkD3DTexture->GetLevelCount();
    m_bMipmap = (m_uiLevels != 1);

    m_uiFormattedSize = 0;
    UInt32 i;
    D3DRESOURCETYPE eType = pkD3DTexture->GetType();
    if (eType == D3DRTYPE_TEXTURE)
    {
        D3DTexturePtr pkTex = (D3DTexturePtr)pkD3DTexture;

        D3DSURFACE_DESC kDesc;
        for (i = 0; i < m_uiLevels; i++)
        {
            HRESULT hr = pkTex->GetLevelDesc(i, &kDesc);
            if (FAILED(hr))
                return false;

            if (i == 0)
            {
                m_uiWidth = kDesc.Width;
                m_uiHeight = kDesc.Height;

                if (kDesc.Format == D3DFMT_A8P8 ||
                    kDesc.Format == D3DFMT_P8)
                {
                    return false;
                }

                m_kPixelFormat = NiPixelFormat();
                NiDX9PixelFormat::InitFromD3DFormat(
                    kDesc.Format, m_kPixelFormat);
            }

            m_uiFormattedSize += m_kPixelFormat.GetBitsPerPixel()
                * kDesc.Width * kDesc.Height >> 3;
        }
    }
    else if (eType == D3DRTYPE_CUBETEXTURE)
    {
        rhi::CubeTexture* pkTex = (rhi::CubeTexture*)pkD3DTexture;

        D3DSURFACE_DESC kDesc;
        for (i = 0; i < m_uiLevels; i++)
        {
            HRESULT hr = pkTex->GetLevelDesc(i, &kDesc);
            if (FAILED(hr))
                return false;

            if (i == 0)
            {
                m_uiWidth = kDesc.Width;
                m_uiHeight = kDesc.Height;

                if (kDesc.Format == D3DFMT_A8P8 ||
                    kDesc.Format == D3DFMT_P8)
                {
                    return false;
                }

                m_kPixelFormat = NiPixelFormat();
                NiDX9PixelFormat::InitFromD3DFormat(
                    kDesc.Format, m_kPixelFormat);
            }

            m_uiFormattedSize += m_kPixelFormat.GetBitsPerPixel()
                * kDesc.Width * kDesc.Height >> 3;
        }

        m_uiFormattedSize *= 6;
    }
    else if (eType == D3DRTYPE_VOLUMETEXTURE)
    {
        rhi::VolumeTexture* pkTex = (rhi::VolumeTexture*)pkD3DTexture;

        D3DVOLUME_DESC kDesc;
        for (i = 0; i < m_uiLevels; i++)
        {
            HRESULT hr = pkTex->GetLevelDesc(i, &kDesc);
            if (FAILED(hr))
                return false;

            if (i == 0)
            {
                m_uiWidth = kDesc.Width;
                m_uiHeight = kDesc.Height;

                if (kDesc.Format == D3DFMT_A8P8 ||
                    kDesc.Format == D3DFMT_P8)
                {
                    return false;
                }

                m_kPixelFormat = NiPixelFormat();
                NiDX9PixelFormat::InitFromD3DFormat(
                    kDesc.Format, m_kPixelFormat);
            }

            m_uiFormattedSize += m_kPixelFormat.GetBitsPerPixel()
                * kDesc.Width * kDesc.Height * kDesc.Depth >> 3;
        }
    }

    m_pkD3DTexture = pkD3DTexture;

    return true;
}

// Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (restructured).
// FUNCTION PC1.2.1 0x00760860 XB1.2.1 ? PC1.2 0x00899720 PC1.1 0x006C5290 PC1.0 0x006C5170 XB1.0 ?.
void NiDX9SourceTextureData::CopyDataToSurfaceLevel(const NiPixelData& kPixels, UInt32 uiLevel, D3DSurfacePtr pkMipLevel, UInt32 uiFace)
{
    D3DLOCKED_RECT kLockRect;
    D3DSURFACE_DESC kSurfDesc;

    HRESULT eD3DRet = pkMipLevel->GetDesc(&kSurfDesc);
    if (FAILED(eD3DRet))
    {
        NiDX9Renderer::Error("NiDX9SourceTextureData::CopyDataToSurface>"
            " Failed GetDesc - %s", 
            NiDX9ErrorString((unsigned int)eD3DRet));
        return;
    }

    eD3DRet = pkMipLevel->LockRect(&kLockRect, NULL, 0);
    if (FAILED(eD3DRet))
    {
        NiDX9Renderer::Error("NiDX9SourceTextureData::CopyDataToSurface>"
            " Failed GetSurfaceLevel - %s", 
            NiDX9ErrorString((unsigned int)eD3DRet));
        return;
    }

    unsigned int uiSrcRowSize = kPixels.GetWidth(uiLevel, uiFace) * 
        kPixels.GetPixelStride();
    unsigned int uiDestRowSize = (unsigned int)kLockRect.Pitch;
    unsigned int uiMinNumRows = 
        (kPixels.GetHeight(uiLevel) > kSurfDesc.Height ? 
        kSurfDesc.Height : kPixels.GetHeight(uiLevel, uiFace));

    if (kPixels.GetPixelFormat().GetCompressed())
    {
        assert(kSurfDesc.Format == D3DFMT_DXT1 ||
            kSurfDesc.Format == D3DFMT_DXT2 ||
            kSurfDesc.Format == D3DFMT_DXT3 ||
            kSurfDesc.Format == D3DFMT_DXT4 ||
            kSurfDesc.Format == D3DFMT_DXT5);
        uiDestRowSize /= 4;

        // kPixels.GetPixelStride = 0 for compressed formats; need to
        // recalculate and account for non-divisible-by-four pixel counts
        if (kSurfDesc.Format == D3DFMT_DXT1)
            uiSrcRowSize = ((kPixels.GetWidth(uiLevel) + 3) & 0xFFFFFFC) / 2;
        else
            uiSrcRowSize = (kPixels.GetWidth(uiLevel) + 3) & 0xFFFFFFC;

        // Account for non-divisible-by-four pixel counts;
        uiMinNumRows = (uiMinNumRows + 3) & 0xFFFFFFC;
    }

    if (uiDestRowSize != uiSrcRowSize)
    {
        unsigned int uiMinRowSize = (uiSrcRowSize > uiDestRowSize ? 
            uiDestRowSize : uiSrcRowSize); 

        const unsigned char* pucSrc = kPixels.GetPixels(uiLevel, uiFace);
        unsigned char* pucDest = (unsigned char*)(kLockRect.pBits);
        for (unsigned int y = 0; y < uiMinNumRows; y++)
        {
            NiMemcpy(pucDest, uiMinRowSize, pucSrc, uiMinRowSize);

            pucSrc += uiSrcRowSize;
            pucDest += kLockRect.Pitch;
        }
    }
    else
    {
        unsigned int uiUsedSize = kPixels.GetSizeInBytes(uiLevel);
        unsigned int uiDataSize = uiSrcRowSize * uiMinNumRows;
        assert(uiUsedSize >= uiDataSize);
        NiMemcpy((unsigned char*)(kLockRect.pBits), uiDataSize,
            kPixels.GetPixels(uiLevel, uiFace), uiDataSize);
    }

    pkMipLevel->UnlockRect();
}

// Name src: EXE. Args src: Gamebryo 1.2.2.6. Locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (m_usLevels -> m_uiLevels; -(unsigned short); NIASSERT -> assert; m_usLevels -> m_uiLevels).
// FUNCTION PC1.2.1 0x00760CC0 XB1.2.1 0x825D0F78 PC1.2 0x00899B90 PC1.1 0x006C5730 PC1.0 0x006C5610 XB1.0 ?.
void NiDX9SourceTextureData::CopyDataToSurface(const NiPixelData& kPixels)
{
    if (m_pkD3DTexture == NULL ||
        m_pkD3DTexture->GetType() == D3DRTYPE_CUBETEXTURE ||
        m_pkD3DTexture->GetType() == D3DRTYPE_VOLUMETEXTURE)
    {
        return;
    }

    const unsigned char* pucPixels = kPixels.GetPixels();
    m_uiLevels = kPixels.GetNumMipmapLevels();

    assert(m_pkD3DTexture);

    D3DTexturePtr pkD3DTexture = (D3DTexturePtr)m_pkD3DTexture;
    D3DSurfacePtr pkMipLevel;
    for (unsigned int i = 0; i < m_uiLevels - m_uiLevelsSkipped; i++)
    {
        HRESULT eD3DRet = pkD3DTexture->GetSurfaceLevel(i, &pkMipLevel);
        if (FAILED(eD3DRet))
        {
            NiDX9Renderer::Error("NiDX9SourceTextureData::CopyDataToSurface>"
                " Failed GetSurfaceLevel (%d)- %s", i,
                NiDX9ErrorString((unsigned int)eD3DRet));
            return;
        }

        CopyDataToSurfaceLevel(kPixels, i + m_uiLevelsSkipped, pkMipLevel);

        NiD3DRenderer::ReleaseResource(pkMipLevel);
    }
}

// Name & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (NiPixelDataPtr -> NiPointer<NiPixelData>).
// FUNCTION PC1.2.1 0x007615F0 XB1.2.1 0x825D1058 PC1.2 0x0089A4C0 PC1.1 0x006C60A0 PC1.0 0x006C5F80 XB1.0 ?.
void NiDX9SourceTextureData::Update()
{
    // Textures using pixel replacement data needs not be updated
    if (m_bReplacementData)
        return;

    NiPixelData* pkSrcPixels = 
        ((NiSourceTexture*)m_pkTexture)->GetSourcePixelData();

    if (pkSrcPixels)
    {
        bool bPaletteExpand = UpdatePalette(pkSrcPixels->GetPalette());

        // The most common reason for this case below is a change to the
        // pixels in the pixel data object.  We may also have to enter this 
        // case when a palette changes and the destination format has no
        // palette (in which case the palette must be re-expanded into the
        // RGB(A) texture data, and expensive operation)
        if ((pkSrcPixels->GetRevisionID() != m_uiSourceRevID) 
            || bPaletteExpand)
        {
            // Convert data format
            NiPixelData* pkFormatted = 
                NiImageConverter::GetImageConverter()->ConvertPixelData(
                    *pkSrcPixels, m_kPixelFormat, pkSrcPixels, m_bMipmap);

            assert(pkFormatted);

            m_uiSourceRevID = pkSrcPixels->GetRevisionID();

            // Copy to DirectDraw Surface
            if (m_pkTexture)
                CopyDataToSurface(*pkFormatted);

            // Some of the objects used locally may have zero refcounts.  
            // We have avoided using smart pointers in the function for speed.
            // Here, at the end of the function, we assign them to smart 
            // pointers to force destruction as needed
            NiPointer<NiPixelData> spDestructor = pkFormatted;
        }
    }
}

// FUNCTION PC1.2.1 0x00761250 XB1.2.1 0x825D13E8 PC1.2 0x0089A120 PC1.1 0x006C5CF0 PC1.0 0x006C5BD0 XB1.0 ?.

// Mip-skip limits set from the video options.
// GLOBAL PC1.2.1 0x00B4205C XB1.2.1 ? PC1.2 0x00BA345C PC1.1 0x00B006AC PC1.0 0x00AE69F4 XB1.0 ?. Name src: inferred
SInt32 g_iTexMipMapSkip;
// GLOBAL PC1.2.1 0x00B42060 XB1.2.1 ? PC1.2 0x00BA3460 PC1.1 0x00B006B0 PC1.0 0x00AE69F8 XB1.0 ?. Name src: inferred
SInt32 g_iTexMipMapMinimum;

namespace
{
    const UInt32 DDS_HEADER_SIZE = 0x80;
    const UInt32 FOURCC_DXT1 = 0x31545844;
    const UInt32 FOURCC_DXT5 = 0x35545844;
    const UInt32 D3DERR_INVALIDCALL_CODE = 0x8876086C;
}

// Loads a .dds/.tga/.bmp file through D3DX and hands the texture to this
// object.
// Name src: inferred.
// FUNCTION PC1.2.1 0x00760DA0 XB1.2.1 0x825D1D08 PC1.2 0x00899C70 PC1.1 0x006C5810 PC1.0 0x006C56F0 XB1.0 ?.
bool NiDX9SourceTextureData::LoadTextureFile(const char* path,
    NiDX9Renderer* renderer, const UInt32* formatPrefs)
{
    if (!renderer)
        return false;
    void* device = renderer->m_pkD3DDevice;
    if (!device)
        return false;

    char fileName[260];
    NiStrcpy(fileName, sizeof(fileName), path);
    NiStandardizeFilePath(fileName);
    NiFilename parts(fileName);
    if (_stricmp(parts.GetExt(), ".bmp") && _stricmp(parts.GetExt(), ".tga") &&
        _stricmp(parts.GetExt(), ".dds"))
        return false;

    NiFile* file = NiFile::GetFile(fileName, NiFile::READ_ONLY, 0x8000);
    if (file)
    {
        if (file->operator bool())
        {
            UInt32 size = file->GetFileSize();
            if (!size)
            {
                delete file;
                return false;
            }
            UInt8* image = static_cast<UInt8*>(operator new(size));
            file->NiBinaryStream::Read(image, size);
            delete file;

            rhi::ImageInfo info;
            if (((rhi::Device*)(device))->GetImageInfoFromFileInMemory(image, size, &info) < 0)
            {
                operator delete(image);
                return false;
            }
            // Only a handful of image formats are supported for the default layout.
            if (*formatPrefs == 4 && info.Format != 0x3C && info.Format != 0x3F &&
                info.Format != 0x40 && info.Format != 0x6E &&
                info.Format != 0x75 && info.Format != 0x3D &&
                info.Format != 0x3E && info.Format != 0x43)
            {
                operator delete(image);
                return false;
            }

            UInt32 width = info.Width;
            UInt32 height = info.Height;
            D3DBaseTexturePtr texture = NULL;
            HRESULT result;
            UInt32 dataSize = size;
            if (info.ResourceType == D3DRTYPE_TEXTURE)
            {
                rhi::Texture* pkTexture = NULL;
                if (info.ImageFileFormat == 4 /* D3DXIFF_DDS */)
                {
                    UInt32 lower = g_iTexMipMapSkip > 0 ? static_cast<UInt32>(g_iTexMipMapSkip) : 0;
                    UInt32 upper = g_iTexMipMapMinimum > 0 ? static_cast<UInt32>(g_iTexMipMapMinimum) : 0;
                    if (lower && (image[0x50] & 4))
                    {
                    UInt32 divisor;
                    UInt32 fourCC = *reinterpret_cast<UInt32*>(image + 0x54);
                    if (fourCC == D3DFMT_DXT1)
                        divisor = 2;
                    else if (fourCC == D3DFMT_DXT2 || fourCC == D3DFMT_DXT3 ||
                        fourCC == D3DFMT_DXT4 || fourCC == D3DFMT_DXT5)
                        divisor = 1;
                    else
                        divisor = 0;

                    if (divisor)
                    {
                        UInt8* data = image + DDS_HEADER_SIZE;
                        UInt32 newSize = size;
                        UInt32 levels = *reinterpret_cast<UInt32*>(image + 0x1C);
                        // Keep at least 1 mip level: glyphs/single-mip DDS with iTexMipMapMinimum=0
                        // otherwise drop to levels=0 (128B header-only) and read past buffer on Vulkan.
                        UInt32 minKeep = upper > 0 ? upper : 1;
                        UInt32 keep = (levels > lower + minKeep)
                            ? (levels - lower)
                            : (levels < minKeep ? levels : minKeep);
                        while (levels > keep)
                        {
                            UInt32 blocksWide = (info.Width >> 2 < 1) ? 1 : info.Width >> 2;
                            UInt32 blocksHigh = (info.Height >> 2 < 1) ? 1 : info.Height >> 2;
                            UInt32 bytes = blocksWide * blocksHigh * 16 / divisor;
                            data += bytes;
                            newSize -= bytes;
                            info.Width = (info.Width >> 1 < 1) ? 1 : info.Width >> 1;
                            info.Height = (info.Height >> 1 < 1) ? 1 : info.Height >> 1;
                            --levels;
                        }
                        if (levels != *reinterpret_cast<UInt32*>(image + 0x1C))
                        {
                            UInt8* skipped = static_cast<UInt8*>(operator new(newSize));
                            NiMemcpy(skipped, image, DDS_HEADER_SIZE);
                            UInt32* header = reinterpret_cast<UInt32*>(skipped);
                            header[0x10 / 4] = info.Width;
                            header[0x0C / 4] = info.Height;
                            header[0x1C / 4] = levels;
                            header[0x14 / 4] = info.Height * info.Width;
                            NiMemcpy(skipped + DDS_HEADER_SIZE, data,
                                newSize - DDS_HEADER_SIZE);
                            operator delete(image);
                            image = skipped;
                            dataSize = newSize;
                        }
                    }
                    }
                }
                result = ((rhi::Device*)(device))->CreateTextureFromFileInMemory(
                    image, dataSize, &pkTexture);
                texture = pkTexture;
            }
            else if (info.ResourceType == D3DRTYPE_CUBETEXTURE)
            {
                rhi::CubeTexture* pkCubeTexture = NULL;
                result = ((rhi::Device*)(device))->CreateCubeTextureFromFileInMemory(
                    image, dataSize, &pkCubeTexture);
                texture = pkCubeTexture;
            }
            else if (info.ResourceType == D3DRTYPE_VOLUMETEXTURE)
            {
                rhi::VolumeTexture* pkVolumeTexture = NULL;
                result = ((rhi::Device*)(device))->CreateVolumeTextureFromFileInMemory(
                    image, dataSize, &pkVolumeTexture);
                texture = pkVolumeTexture;
            }
            else
                result = D3DERR_INVALIDCALL_CODE;
            operator delete(image);
            if (FAILED(result) || !texture)
                return false;

            bool initialized = InitializeFromD3DTexture(texture);
            m_uiWidth = width;
            m_uiHeight = height;
            if (!initialized)
            {
                texture->Release();
            }
            else
            {
                UInt32 bytesPerPixel;
                switch (info.Format)
                {
                case D3DFMT_DXT1:
                case D3DFMT_DXT2:
                case D3DFMT_DXT3:
                case D3DFMT_DXT4:
                case D3DFMT_DXT5:
                    bytesPerPixel = 1;
                    break;
                default:
                    {
                        NiPixelFormat format;
                        NiDX9PixelFormat::InitFromD3DFormat(info.Format, format);
                        bytesPerPixel = format.GetBitsPerPixel() >> 3;
                    }
                    break;
                }
                UInt32 memory = bytesPerPixel * info.Depth * info.Height * info.Width;
                g_sourceTextureMemory += memory;
                m_uiMemorySize = memory;
                UInt32 rounded = memory & 0xFFFFF000;
                UInt32 waste = 0;
                if (rounded != memory)
                    waste = rounded - memory + 0x1000;
                g_sourceTexturePageWaste += waste;
            }
            return initialized;
        }
        delete file;
    }
    return false;
}


// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline bool IsPowerOf2(UInt32 value)
{
    return value && !(value & (value - 1));
}

// GLOBAL PC1.2.1 0x00B42050 XB1.2.1 0x82A847B4 PC1.2 0x00BA3450 PC1.1 0x00B006A0 PC1.0 0x00AE69E8 XB1.0 ?. Name src: Gamebryo 1.2.2.6
unsigned int NiDX9SourceTextureData::ms_uiSkipLevels = 0;

// Name src: EXE. Args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00760700 XB1.2.1 0x825D06F0 PC1.2 0x008995C0 PC1.1 0x006C5120 PC1.0 0x006C5000 XB1.0 ?.
bool NiDX9SourceTextureData::CreateSurf(const NiPixelData& kPixels)
{
    D3DFORMAT eD3DFmt =
        (D3DFORMAT)NiDX9PixelFormat::DetermineD3DFormat(m_kPixelFormat);

    m_uiWidth = kPixels.GetWidth();
    m_uiHeight = kPixels.GetHeight();

    if (!(IsPowerOf2(m_uiWidth) && IsPowerOf2(m_uiHeight)) &&
        !(m_pkRenderer->GetFlags() & 8))
        m_uiLevels = 1;
    else
        m_uiLevels = kPixels.GetNumMipmapLevels();

    unsigned int uiSkipLevels = ms_uiSkipLevels;
    if (uiSkipLevels > m_uiLevels - 1)
        uiSkipLevels = m_uiLevels - 1;

    if (uiSkipLevels > 0)
    {
        UInt32 uiWidth = m_uiWidth;
        UInt32 uiHeight = m_uiHeight;
        for (unsigned int i = uiSkipLevels; i; i--)
        {
            if (uiWidth & 1)
                uiWidth++;
            uiWidth >>= 1;
            if (uiHeight & 1)
                uiHeight++;
            uiHeight >>= 1;
        }
        m_uiWidth = uiWidth;
        m_uiHeight = uiHeight;
    }
    m_uiLevelsSkipped = uiSkipLevels;

    rhi::Device* pD3DDevice9 = m_pkRenderer->m_pkD3DDevice9;
    rhi::Texture* pkD3DTexture = NULL;
    HRESULT eD3DRet = pD3DDevice9->CreateTexture(m_uiWidth,
        m_uiHeight, m_uiLevels - m_uiLevelsSkipped, 0, eD3DFmt,
        D3DPOOL_MANAGED, &pkD3DTexture, NULL);
    if (FAILED(eD3DRet) || pkD3DTexture == NULL)
    {
        NiDX9Renderer::Warning("NiDX9SourceTextureData::CreateSurf> Failed"
            " CreateImageSurface - %s\n", 
            NiDX9ErrorString((unsigned int)eD3DRet));
        m_pkD3DTexture = NULL;
        return false;
    }

    m_pkD3DTexture = pkD3DTexture;

    UInt32 uiSize = kPixels.GetTotalSizeInBytes();
    g_sourceTextureMemory += uiSize;
    m_uiMemorySize = uiSize;
    UInt32 uiRounded = uiSize & 0xFFFFF000;
    UInt32 uiWaste = 0;
    if (uiRounded != uiSize)
        uiWaste = uiRounded - uiSize + 0x1000;
    g_sourceTexturePageWaste += uiWaste;

    return true;
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00761270 XB1.2.1 0x825D1EC8 PC1.2 0x0089A140 PC1.1 0x006C5D10 PC1.0 0x006C5BF0 XB1.0 ?.
NiDX9SourceTextureData* NiDX9SourceTextureData::Create(NiSourceTexture* pkTexture, NiDX9Renderer* pkRenderer)
{
    if (NiSourceCubeMap::IsKindOf(&NiSourceCubeMap::ms_RTTI, pkTexture))
    {
        return (NiDX9SourceTextureData*)NiDX9SourceCubeMapData_Create(
            pkTexture, pkRenderer);
    }

    NiDX9SourceTextureData* pkThis = new NiDX9SourceTextureData(
        pkTexture, pkRenderer);

    NiPixelData* pkSrcPixels = pkTexture->GetSourcePixelData();

    const NiTexture::FormatPrefs& kPrefs = pkTexture->GetFormatPreferences();

    if (pkSrcPixels == NULL)
    {
        const char* pcFilename = pkTexture->GetPlatformSpecificFilename();
        if (!pcFilename)
        {
            delete pkThis;
            return 0;
        }

        if (NiTexture::bLoadDirectToRenderer &&
            pkTexture->GetLoadDirectToRendererHint() && pkRenderer)
        {
            bool bSuccess = pkThis->LoadTextureFile(pcFilename, pkRenderer,
                (const UInt32*)&kPrefs);

            if (bSuccess)
            {
                    pkThis->m_pkTexture->SetRendererData(pkThis);
                return pkThis;
            }
        }

        pkSrcPixels = NiImageConverter::GetImageConverter()->ReadImageFile(pcFilename, NULL);
    }

    D3DFORMAT eD3DFmt;
    const NiPixelFormat* pkDestFmt = NULL;

    // This smart pointer exists to allow pkSrcPixels to be deleted if it needs

    NiPointer<NiPixelData> spSrcPixels = pkSrcPixels;

    NiPixelFormat** ppkPixFmts = pkRenderer->m_aapkTextureFormats[0];
    if (!pkSrcPixels)
    {
        pkSrcPixels = GetReplacementData(pkTexture, FILENOTFOUND, true);
        pkDestFmt = ppkPixFmts[pkRenderer->m_eReplacementDataFormat];
        NiD3DRenderer::Error("Failed to find texture %s\n",
            pkTexture->GetPlatformSpecificFilename());

        pkThis->m_bReplacementData = true;
    }
    else if (!(IsPowerOf2(*pkSrcPixels->m_puiWidth) &&
        IsPowerOf2(*pkSrcPixels->m_puiHeight)) &&
        !(pkRenderer->GetFlags() & 8))
    {
        if (pkRenderer->GetFlags() & 4)
        {
            if (kPrefs.m_ePixelLayout == NiTexture::FormatPrefs::COMPRESSED)
            {
                NiTexture::FormatPrefs kPrefsUncompressed = kPrefs;
                kPrefsUncompressed.m_ePixelLayout =
                    NiTexture::FormatPrefs::TRUE_COLOR_32;
                pkDestFmt = pkThis->FindMatchingPixelFormat(
                    pkSrcPixels->GetPixelFormat(), kPrefsUncompressed, ppkPixFmts);
            }
            else
            {
                pkDestFmt = pkThis->FindMatchingPixelFormat(
                    pkSrcPixels->GetPixelFormat(), kPrefs, ppkPixFmts);
            }

            if (pkDestFmt == NULL)
            {
                pkSrcPixels = GetReplacementData(pkTexture, FAILEDCONVERT,
                    true);
                pkDestFmt = ppkPixFmts[pkRenderer->m_eReplacementDataFormat];
                pkThis->m_bReplacementData = true;
            }
        }
        else
        {
            pkSrcPixels = GetReplacementData(pkTexture, BADDIMENSIONS, true);
            pkDestFmt = ppkPixFmts[pkRenderer->m_eReplacementDataFormat];
            pkThis->m_bReplacementData = true;
        }
    }
    else
    {
        pkDestFmt = pkThis->FindMatchingPixelFormat(
            pkSrcPixels->GetPixelFormat(), kPrefs, ppkPixFmts);

        if (pkDestFmt == NULL)
        {
            pkSrcPixels = GetReplacementData(pkTexture, FAILEDCONVERT, true);
            pkDestFmt = ppkPixFmts[pkRenderer->m_eReplacementDataFormat];
            pkThis->m_bReplacementData = true;
        }
    }

    pkThis->m_uiSourceRevID = pkSrcPixels->GetRevisionID();
    pkThis->m_kPixelFormat = *pkDestFmt;
        pkThis->m_uiWidth = pkSrcPixels->GetWidth();
        pkThis->m_uiHeight = pkSrcPixels->GetHeight();

    pkThis->m_bMipmap = (!pkThis->m_bReplacementData &&
        ((kPrefs.m_eMipMapped == NiTexture::FormatPrefs::YES) ||
        ((kPrefs.m_eMipMapped == NiTexture::FormatPrefs::MIP_DEFAULT) &&
            NiTexture::GetMipmapByDefault()))) ? true : false;

        NiPixelData* pkFormatted = NULL;
    if (pkThis->m_bReplacementData)
        pkFormatted = pkSrcPixels;
    else
        {
            // Convert data format
            pkFormatted = 
                NiImageConverter::GetImageConverter()->ConvertPixelData(
                *pkSrcPixels, *pkDestFmt, pkSrcPixels, pkThis->m_bMipmap);
        }

        assert(pkFormatted);

    if (!pkThis->m_pkD3DTexture)
        pkThis->CreateSurf(*pkFormatted);

        // Copy to texture
    if (pkThis->m_pkD3DTexture)
        pkThis->CopyDataToSurface(*pkFormatted);

    NiPalette* pkPalette = pkSrcPixels->GetPalette();
    if (pkPalette)
    {
        pkThis->m_uiPalRevID = pkPalette->GetRevisionID();
        if ((NiPalette*)pkThis->m_spPalette != pkPalette)
            pkThis->m_spPalette = pkPalette;
    }

    pkThis->m_uiFormattedSize = pkFormatted->GetTotalSizeInBytes();

        // Some of the objects used locally may have zero refcounts.  Smart
        // pointers have been avoided in the function for speed.  Here, at the
        // end of the function, the pkFormatted pointer is assigned to a smart
        // pointer to force destruction, as needed.
    NiPointer<NiPixelData> spDestructor = pkFormatted;

    pkThis->m_pkTexture->SetRendererData(pkThis);

    return pkThis;
}
