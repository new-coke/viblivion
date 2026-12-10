// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESTerrainLODQuad.cpp).
#include "BSShader/BSShaderManager.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShared/BSArchive.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/FileIO/BSFileLoader.h"
#include "BSShared/BSStream.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include <math.h>
#include <new>
#include "TESShared/MessageHandler.h"
#include "TESShared/Renderer.h"
#include <stdio.h>
#include "TESShared/BSTexturePalette.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/TES.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/PluginAssetID.h"
#include "TESShared/TerrainLODFallback.h"
#include "TESShared/TESWorldSpace.h"

// ---- settings this TU defines (OR PDB; initializer order) ----
// INIT PC1.2.1 0x009E3880 XB1.2.1 ? PC1.2 0x009E35A0 PC1.1 0x009AE2F0 PC1.0 0x009A2B90 XB1.0 ?.
// DEST PC1.2.1 0x00A1BFD0 XB1.2.1 ? PC1.2 0x00A1BCF0 PC1.1 0x009F2060 PC1.0 0x009E09E0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09C08 XB1.2.1 ? PC1.2 0x00B09C08 PC1.1 0x00AF3A60 PC1.0 0x00ADB698 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bLODUseCombinedLandNormalMaps("bLODUseCombinedLandNormalMaps:LOD", true);

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// FUNCTION PC1.2.1 0x004ED560 XB1.2.1 0x8222E7F0 PC1.2 0x004ED530 PC1.1 0x004E2AE0 PC1.0 0x004E2D10 XB1.0 -.

// FUNCTION PC1.2.1 0x004ECC60 XB1.2.1 0x8222E6F0 PC1.2 0x004ECC30 PC1.1 - PC1.0 - XB1.0 -.
TerrainLODQuadLoadTask::TerrainLODQuadLoadTask(TESTerrainLODQuad* apQuad, SInt32 aiWorldSpace, SInt32 aiX, SInt32 aiY)
    : QueuedFileEntry(IO_TASK_PRIORITY_MID), bFinishedQueuing(false), iWorldSpaceNumber(aiWorldSpace), iLODX(aiX), iLODY(aiY), iDiffuseID(aiWorldSpace), iNormalID(aiWorldSpace),
      pLODQuad(apQuad)
{
    if (aiWorldSpace == -1) return; // In-memory terrain has no archive entry.
    char acFileName[260];
    sprintf(acFileName, "Meshes\\Landscape\\LOD\\%i.%02i.%02i.%i.NIF", iWorldSpaceNumber, iLODX, iLODY, 32);
    SetFileName(acFileName);
    LookupFileEntry(ARCHIVE_TYPE_INDEX_MESHES, true);
}

#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004ECD60 XB1.2.1 0x8222E850 PC1.2 0x004ECD30 PC1.1 0x004E2920 PC1.0 0x004E2B50 XB1.0 ?.
TerrainLODQuadLoadTask::~TerrainLODQuadLoadTask()
{
    spMesh = 0;
    spDiffuse = 0;
    spNormals = 0;
}

// Args src: OR PDB.
// FUNCTION PC1.2.1 0x004EC650 XB1.2.1 ? PC1.2 0x004EC620 PC1.1 0x004E25E0 PC1.0 0x004E2810 XB1.0 ?.
TESTerrainLODQuad::TESTerrainLODQuad(TESTerrainLODQuadRoot* apQuadRoot)
{
    pQuadRoot = apQuadRoot;
    fMaxerror = 0.0f;
    pChild[0] = 0;
    pChild[1] = 0;
    pChild[2] = 0;
    pChild[3] = 0;
    lFileMeshOffset = 0;
    iNumconn = 0;
    iNumvert = 0;
    fScale = 0.0f;
    fWidth = 0.0f;
    pParent = 0;
    pConn = 0;
    pNormalMap = 0;
    pVertices = 0;
    pTexuv = 0;
    iMinx = 0;
    iMaxx = 0;
    iMiny = 0;
    iMaxy = 0;
    eLoadStatus = TQLS_FREE;
    pQuadMesh = 0;
    spLoadTask = 0;
}

// FUNCTION PC1.2.1 0x004EC740 XB1.2.1 0x8222E000 PC1.2 0x004EC710 PC1.1 0x004E2690 PC1.0 0x004E28C0 XB1.0 ?.
TESTerrainLODQuad::~TESTerrainLODQuad()
{
    for (UInt32 i = 0; i < 4; i++)
    {
        if (pChild[i])
            delete pChild[i];
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EC960 XB1.2.1 ? PC1.2 0x004EC930 PC1.1 0x004E25B0 PC1.0 0x004E27E0 XB1.0 ?.
NiPointer<NiTriStrips> TerrainLODQuadLoadTask::GetMesh()
{
    return spMesh;
}

// Starts the load task of the quad mesh.

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESWorldSpace* TESTerrainLODQuad::GetWorldSpace()
{
    TESTerrainLODQuadRoot* pOwner = pQuadRoot;
    return pOwner ? (pOwner->GetManager() ? pOwner->GetManager()->GetWorldSpace() : 0) : 0;
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004E28C0 PC1.0 0x004E2AF0 XB1.0 ?.
TerrainLODQuadLoadTask::TerrainLODQuadLoadTask(SInt32 aiWorldSpace, SInt32 aiX, SInt32 aiY)
    : iWorldSpaceNumber(aiWorldSpace), iLODX(aiX), iLODY(aiY), iDiffuseID(aiWorldSpace), iNormalID(aiWorldSpace)
{
}

// Name src: EXE.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004E2C30 PC1.0 F0x004E2E60 XB1.0 ?.
bool TESTerrainLODQuad::BuildMesh()
{
    if (eLoadStatus != TQLS_FREE && eLoadStatus != TQLS_LOADING)
    {
        Warning("TESTerrainLODQuad::BuildMesh called on LOD chunk that isn't free.");
        return false;
    }
    if (!pQuadRoot)
    {
        SendProgramFlowMessage("TESTerrainLODQuad::BuildMesh(): pQuadRoot = NULL");
        return false;
    }
    const int x = pQuadRoot->GetXCoord() * 32, y = pQuadRoot->GetYCoord() * 32;
    const UInt32 meshID = PluginAssetID::ForTerrainTile(*GetWorldSpace(), x, y);
    if (meshID == UINT32_MAX && !PluginAssetID::HasTerrainLand(GetWorldSpace()->GetFormID(), x, y)) return false;
    if (!g_bLoadTerrainLODSync)
    {
        // 1.0/1.1 load the quad on the background task thread and poll it from here
        eLoadStatus = TQLS_LOADING;
        if (!spLoadTask)
        {
            spLoadTask = new TerrainLODQuadLoadTask(meshID, x, y);
            spLoadTask->iDiffuseID = PluginAssetID::ForTerrainTile(*GetWorldSpace(),x,y,PluginAssetID::Diffuse);
            spLoadTask->iNormalID = PluginAssetID::ForTerrainTile(*GetWorldSpace(),x,y,PluginAssetID::Normal);
            if (meshID == UINT32_MAX || spLoadTask->iDiffuseID == -1 || spLoadTask->iNormalID == -1)
                spLoadTask->fallback = PluginAssetID::GetTerrainFallback(GetWorldSpace()->GetFormID(), x, y);
            BackgroundTaskManager::Get()->AddTask(spLoadTask);
        }
        else if (!spLoadTask->PollFinished())
        {
            spLoadTask->WaitFinished();
            pQuadMesh = (NiAVObject*)(NiTriStrips*)spLoadTask->GetMesh();
            eLoadStatus = TQLS_LOADED;
            delete spLoadTask;
            spLoadTask = 0;
        }
        return true;
    }
    if (eLoadStatus == TQLS_FREE)
    {
        // the model loader flush builds the quad in place
        SInt32 iWorldSpace = PluginAssetID::ForTerrainTile(*GetWorldSpace(), pQuadRoot->GetXCoord() * 32, pQuadRoot->GetYCoord() * 32);
        SInt32 iX = pQuadRoot->GetXCoord() * 32;
        SInt32 iY = pQuadRoot->GetYCoord() * 32;
        NiPointer<NiTexture> spDiffuse;
        NiPointer<NiTexture> spNormals;
        NiPointer<NiTriStrips> spMesh;
        BSStringT<char> sMeshFileName;
        BSStringT<char> sDiffuseFileName;
        BSStringT<char> sNormalFileName;
        sMeshFileName.SPrintF("Meshes\\Landscape\\LOD\\%i.%02i.%02i.%i.NIF", iWorldSpace, iX, iY, 32);
        sDiffuseFileName.SPrintF("Textures\\LandscapeLOD\\Generated\\%i.%02i.%02i.%i.dds", PluginAssetID::ForTerrainTile(*GetWorldSpace(), iX, iY, PluginAssetID::Diffuse), iX, iY, 32);
        sNormalFileName.SPrintF("Textures\\LandscapeLOD\\Generated\\%i.%02i.%02i.%i_FN.dds", PluginAssetID::ForTerrainTile(*GetWorldSpace(), iX, iY, PluginAssetID::Normal), iX, iY, 32);
        spDiffuse = tes->CreateTextureImage(sDiffuseFileName.String(), false, false);
        spNormals = tes->CreateTextureImage(sNormalFileName.String(), false, false);
        StreamHandle kStream;
        if (meshID != UINT32_MAX && kStream.Load(sMeshFileName.String(), 0))
            spMesh = (NiTriStrips*)kStream.pStream->GetObjectAt(0);
        if (!spMesh || !spDiffuse || !spNormals)
            if (auto tile = PluginAssetID::GetTerrainFallback(GetWorldSpace()->GetFormID(), x, y))
                tile->Fill(x, y, spMesh, spDiffuse, spNormals);
        if (!spMesh) return false;
        BSShaderPPLightingProperty* pProperty = 0;
        NiPointer<NiTexture> spDiffuseTexture;
        NiPointer<NiTexture> spNormalTexture;
        BSShaderManager::SDInfo* pShaderInfo = BSShaderManager::GetSDInfo(1);
        if (pShaderInfo)
        {
            if (pShaderInfo->spShader)
            {
                pProperty = new BSShaderPPLightingProperty;
                pProperty->ulFlags |= 0x3000;
                pProperty->iLastRenderPassState = 0;
                ((NiAVObject*)(NiTriStrips*)spMesh)->AttachProperty(pProperty);
                NiGeometry* pGeometry = (NiGeometry*)(NiTriStrips*)spMesh;
                NiAdditionalGeometryData* pAddData = pProperty->CreateRendererSpecificProperty(pGeometry);
                pGeometry->GetModelData()->SetAdditionalGeometryData(pAddData);
            }
            if (pShaderInfo->spShader)
            {
                if (pProperty)
                {
                    pProperty->SetDiffuseTexture(0, spDiffuse);
                    pProperty->SetDiffuseTexture(1, 0);
                    pProperty->SetNormalTexture(0, spNormals);
                    pProperty->SetNormalTexture(1, 0);
                }
                NiGeometry* pGeometry = (NiGeometry*)(NiTriStrips*)spMesh;
                pGeometry->SetShader((NiShader*)(NiD3DShader*)pShaderInfo->spShader);
                ((NiShader*)(NiD3DShader*)pShaderInfo->spShader)->SetupGeometry(pGeometry);
                if (pProperty)
                    pProperty->SetClampNI(NiTexturingProperty::CLAMP_S_CLAMP_T);
            }
        }
        pQuadMesh = (NiAVObject*)(NiTriStrips*)spMesh;
        eLoadStatus = TQLS_LOADED;
    }
    return true;
}
#else
// Name src: EXE.
// FUNCTION PC1.2.1 0x004ED320 XB1.2.1 0x8222E210 PC1.2 0x004ED2F0 PC1.1 0x004E2C30 PC1.0 0x004E2E60 XB1.0 -.
bool TESTerrainLODQuad::BuildMesh()
{
    if (eLoadStatus != TQLS_FREE && eLoadStatus != TQLS_LOADING)
    {
        Warning("TESTerrainLODQuad::BuildMesh called on LOD chunk that isn't free.");
        return false;
    }
    if (!pQuadRoot)
    {
        SendProgramFlowMessage("TESTerrainLODQuad::BuildMesh(): pQuadRoot = NULL");
        return false;
    }
    const int x = pQuadRoot->GetXCoord() * 32, y = pQuadRoot->GetYCoord() * 32;
    const UInt32 meshID = PluginAssetID::ForTerrainTile(*GetWorldSpace(), x, y);
    if (meshID == UINT32_MAX && !PluginAssetID::HasTerrainLand(GetWorldSpace()->GetFormID(), x, y)) return false;
    if (!spLoadTask)
    {
        eLoadStatus = TQLS_LOADING;
        TerrainLODQuadLoadTask* pTask = new TerrainLODQuadLoadTask(this, meshID, x, y);
        pTask->iDiffuseID = PluginAssetID::ForTerrainTile(*GetWorldSpace(),x,y,PluginAssetID::Diffuse);
        pTask->iNormalID = PluginAssetID::ForTerrainTile(*GetWorldSpace(),x,y,PluginAssetID::Normal);
        if (meshID == UINT32_MAX || pTask->iDiffuseID == -1 || pTask->iNormalID == -1)
            pTask->fallback = PluginAssetID::GetTerrainFallback(GetWorldSpace()->GetFormID(), x, y);
        spLoadTask = pTask;
        spLoadTask->QueueMe();
    }
    return true;
}
#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004ECB70 XB1.2.1 ? PC1.2 0x004ECB40 PC1.1 - PC1.0 - XB1.0 ?.
void TESTerrainLODQuad::FinishedLoading()
{
    pQuadMesh = (NiAVObject*)(NiTriStrips*)spLoadTask->GetMesh();
    eLoadStatus = pQuadMesh ? TQLS_LOADED : TQLS_EMPTY;
    spLoadTask = 0;
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static inline NiPoint3 MakePoint(float afX, float afY, float afZ)
{
    NiPoint3 kPoint;
    kPoint.x = afX;
    kPoint.y = afY;
    kPoint.z = afZ;
    return kPoint;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004EC990 XB1.2.1 ? PC1.2 0x004EC960 PC1.1 0x004E2720 PC1.0 0x004E2950 XB1.0 ?.
bool TESTerrainLODQuad::GetLODCoordInfo(const NiPoint3& aCoord, float& afOutHeight, NiPoint3& aOutNormal)
{
    bool bretval = false;
    if (pQuadMesh)
    {
        NiPoint3 origin = aCoord;
        origin.z = origin.z + 1000000.0f;
        NiPoint3 dir;
        dir = MakePoint(0.0f, 0.0f, -1.0f);
        NiPick pick;
        pick.m_spRoot = (NiAVObject*)(NiRefObject*)pQuadMesh;
        pick.SetReturnNormal(true);
        pick.SetReturnSmoothNormal(true);
        pick.SetIntersectType(NiPick::TRIANGLE_INTERSECT);
        if (pick.PickObjects(origin, dir, false))
        {
            NiPick::Record* prec = pick.GetResults().GetAt(0);
            if (prec)
            {
                afOutHeight = prec->GetIntersection().z;
                bretval = true;
                aOutNormal = prec->GetNormal();
            }
        }
    }
    return bretval;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004ECAE0 XB1.2.1 0x8222E310 PC1.2 0x004ECAB0 PC1.1 0x004E2A50 PC1.0 0x004E2C80 XB1.0 ?.
void TESTerrainLODQuad::UnSelectMeshes(NiNode* apParentNode)
{
    switch (eLoadStatus)
    {
    case TQLS_LOADED:
        eLoadStatus = TQLS_TOBEFREED;
        break;
    case TQLS_INUSE:
        apParentNode->DetachChild((NiAVObject*)(NiRefObject*)pQuadMesh);
        eLoadStatus = TQLS_LOADED;
        break;
    case TQLS_TOBEFREED:
        UnloadMeshAndTexture();
        break;
    }
    TESTerrainLODQuad** ppChild = pChild;
    if (*ppChild)
    {
        for (UInt32 i = 4; i; --i)
        {
            (*ppChild)->UnSelectMeshes(apParentNode);
            ++ppChild;
        }
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EC810 XB1.2.1 0x8222E3C0 PC1.2 0x004EC7E0 PC1.1 0x004E2860 PC1.0 0x004E2A90 XB1.0 ?.
void TESTerrainLODQuad::UnloadMeshAndTexture()
{
    if (eLoadStatus == TQLS_FREE)
        return;
    if (eLoadStatus != TQLS_TOBEFREED)
        eLoadStatus = TQLS_TOBEFREED;
    SetDeviceThreadMode(3);
    pQuadMesh = 0;
    SetDeviceThreadMode(2);
    eLoadStatus = TQLS_FREE;
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004ECEA0 XB1.2.1 0x8222E928 PC1.2 0x004ECE70 PC1.1 - PC1.0 - XB1.0 -.
void TerrainLODQuadLoadTask::QueueMe()
{
    char pdiffuseTextureFileName[260];
    char pstandardizedDiffuseTextureFileName[260];
    char pstandardizedNormalTextureFileName[260];
    char pnormalTextureFileName[260];
    sprintf(pdiffuseTextureFileName, "Textures\\LandscapeLOD\\Generated\\%i.%02i.%02i.%i.dds", iDiffuseID, iLODX, iLODY, 32);
    sprintf(pnormalTextureFileName, "Textures\\LandscapeLOD\\Generated\\%i.%02i.%02i.%i_FN.dds", iNormalID, iLODX, iLODY, 32);
    StandardizeTexturePath(pdiffuseTextureFileName, pstandardizedDiffuseTextureFileName);
    StandardizeTexturePath(pnormalTextureFileName, pstandardizedNormalTextureFileName);
    if (iDiffuseID != -1) pModelLoader->QueueTexture(pstandardizedDiffuseTextureFileName, (IO_TASK_PRIORITY)GetPriority(), this);
    if (iNormalID != -1) pModelLoader->QueueTexture(pstandardizedNormalTextureFileName, (IO_TASK_PRIORITY)GetPriority(), this);
    bFinishedQueuing = true;
    CheckFinished();
}

// pIOManager is declared with a placeholder type.
// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
static inline IOManager* GetIOManager()
{
    return (IOManager*)pIOManager;
}

// Name src: EXE. Locals src: OR PDB.
// FUNCTION PC1.2.1 0x004ECF90 XB1.2.1 0x8222EA08 PC1.2 0x004ECF60 PC1.1 - PC1.0 - XB1.0 -.
void TerrainLODQuadLoadTask::CheckFinished()
{
    char pdiffuseTextureFileName[260];
    char pstandardizedDiffuseTextureFileName[260];
    char pstandardizedNormalTextureFileName[260];
    char pnormalTextureFileName[260];
    if ((bool)GetAllChildrenFinished() && bFinishedQueuing)
    {
        if (GetTaskPending())
        {
            sprintf(pdiffuseTextureFileName, "Textures\\LandscapeLOD\\Generated\\%i.%02i.%02i.%i.dds", iDiffuseID, iLODX, iLODY, 32);
            sprintf(pnormalTextureFileName, "Textures\\LandscapeLOD\\Generated\\%i.%02i.%02i.%i_FN.dds", iNormalID, iLODX, iLODY, 32);
            StandardizeTexturePath(pdiffuseTextureFileName, pstandardizedDiffuseTextureFileName);
            StandardizeTexturePath(pnormalTextureFileName, pstandardizedNormalTextureFileName);
            if (iDiffuseID != -1) spDiffuse = spTexturePalette->GetTexture(pstandardizedDiffuseTextureFileName, 0);
            if (iNormalID != -1) spNormals = spTexturePalette->GetTexture(pstandardizedNormalTextureFileName, 0);
            GetIOManager()->AddTask(this);
        }
        else
        {
            QueuedFile::CheckFinished();
        }
    }
}

#endif

// 1.0/1.1 load the generated textures here as well and open the mesh stream themselves.
// Name src: EXE.
// FUNCTION PC1.2.1 0x004ED0D0 XB1.2.1 0x8222EB68 PC1.2 0x004ED0A0 PC1.1 0x004E3310 PC1.0 0x004E3540 XB1.0 ?.
void TerrainLODQuadLoadTask::Run()
{
    if (iWorldSpaceNumber == -1) return;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    BSStringT<char> sMeshFileName;
    BSStringT<char> sDiffuseFileName;
    BSStringT<char> sNormalFileName;
    sMeshFileName.SPrintF("Meshes\\Landscape\\LOD\\%i.%02i.%02i.%i.NIF", iWorldSpaceNumber, iLODX, iLODY, 32);
    sDiffuseFileName.SPrintF("Textures\\LandscapeLOD\\Generated\\%i.%02i.%02i.%i.dds", iDiffuseID, iLODX, iLODY, 32);
    sNormalFileName.SPrintF("Textures\\LandscapeLOD\\Generated\\%i.%02i.%02i.%i_FN.dds", iNormalID, iLODX, iLODY, 32);
    spDiffuse = tes->CreateTextureImage(sDiffuseFileName.String(), false, false);
    spNormals = tes->CreateTextureImage(sNormalFileName.String(), false, false);
    BSStream stream;
    if (stream.Load(sMeshFileName.String()))
        spMesh = (NiTriStrips*)stream.GetObjectAt(0);
    else
        spMesh = 0;
#else
    BSFile* pfile = GetFile(ARCHIVE_TYPE_INDEX_MESHES, ARCHIVE_TYPE_MESHES);
    BSStream stream;
    if (stream.Load(GetFileName(), pfile) && stream.GetObjectCount())
        spMesh = dynamic_cast<NiTriStrips*>(stream.GetObjectAt(0));
#endif
}

// 1.0/1.1 only attach the property and shader; the quad polls the task for the mesh.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004ED1B0 XB1.2.1 0x8222EC20 PC1.2 0x004ED180 PC1.1 0x004E2B00 PC1.0 0x004E2D30 XB1.0 ?.
void TerrainLODQuadLoadTask::Finish()
{
    if (fallback) fallback->Fill(iLODX, iLODY, spMesh, spDiffuse, spNormals);
    if (spMesh)
    {
        BSShaderPPLightingProperty* pProperty = 0;
        NiPointer<NiTexture> spDiffuseTexture;
        NiPointer<NiTexture> spNormalTexture;
        BSShaderManager::SDInfo* pShaderInfo = BSShaderManager::GetSDInfo(1);
        if (pShaderInfo)
        {
            if (pShaderInfo->spShader)
            {
                pProperty = new BSShaderPPLightingProperty;
                pProperty->ulFlags |= 0x3000;
                pProperty->iLastRenderPassState = 0;
                ((NiAVObject*)(NiTriStrips*)spMesh)->AttachProperty(pProperty);
                NiGeometry* pGeometry = (NiGeometry*)(NiTriStrips*)spMesh;
                NiAdditionalGeometryData* pData = pProperty->CreateRendererSpecificProperty(pGeometry);
                pGeometry->GetModelData()->SetAdditionalGeometryData(pData);
            }
            if (pShaderInfo->spShader)
            {
                if (pProperty)
                {
                    pProperty->SetDiffuseTexture(0, spDiffuse);
                    pProperty->SetDiffuseTexture(1, 0);
                    pProperty->SetNormalTexture(0, spNormals);
                    pProperty->SetNormalTexture(1, 0);
                }
                ((NiGeometry*)(NiTriStrips*)spMesh)->SetShader((NiShader*)(NiD3DShader*)pShaderInfo->spShader);
                ((NiShader*)(NiD3DShader*)pShaderInfo->spShader)->SetupGeometry((NiGeometry*)(NiTriStrips*)spMesh);
                if (pProperty)
                    pProperty->SetClampNI(NiTexturingProperty::CLAMP_S_CLAMP_T);
            }
        }
    }
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    if (spMesh)
    {
        ((NiAVObject*)(NiTriStrips*)spMesh)->UpdateProperties();
        ((NiAVObject*)(NiTriStrips*)spMesh)->Update(0.0f, true);
    }
    pLODQuad->FinishedLoading();
#endif
}

#if OBLIVION_VERSION >= OBLIVION_1_2_0214

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EC630 XB1.2.1 0x8222EE30 PC1.2 0x004EC600 PC1.1 - PC1.0 - XB1.0 -.
bool TerrainLODQuadLoadTask::GetDescription(char* apDescription)
{
    sprintf(apDescription, "Terrain LOD Task for LOD quad ( %i, %i ) ", iLODX, iLODY);
    return true;
}

#endif

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EC870 XB1.2.1 ? PC1.2 0x004EC840 PC1.1 0x004E24B0 PC1.0 0x004E26E0 XB1.0 ?.
float TESTerrainLODQuad::DistToSquare(NiPoint2 kMin, float afSize, NiPoint2 kPoint)
{
    float fDX = 0.0f;
    if (kPoint.x > kMin.x)
    {
        if (kPoint.x > kMin.x + afSize)
            fDX = kPoint.x - (kMin.x + afSize);
    }
    else
        fDX = kMin.x - kPoint.x;
    float fDY = 0.0f;
    if (kPoint.y > kMin.y)
    {
        if (kPoint.y > kMin.y + afSize)
            fDY = kPoint.y - (kMin.y + afSize);
    }
    else
        fDY = kMin.y - kPoint.y;
    return sqrtf(fDX * fDX + fDY * fDY);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004ED430 XB1.2.1 0x8222E4D0 PC1.2 0x004ED400 PC1.1 0x004E30E0 PC1.0 0x004E3310 XB1.0 ?.
SInt32 TESTerrainLODQuad::SelectMeshes(NiNode* apParentNode, float afDistance, NiPoint2 aCamera, bool abLoadTime)
{
    if (!apParentNode)
        return 0;
    TESTerrainLODQuadRoot* pOwner = pQuadRoot;
    fXoffset = (float)(pOwner->GetXCoord() << 17);
    fYoffset = (float)(pOwner->GetYCoord() << 17);
    NiPoint2 kQuadPos;
    kQuadPos.x = this->fXoffset;
    kQuadPos.y = this->fYoffset;
    if (DistToSquare(kQuadPos, 131072.0f, aCamera) > afDistance)
    {
        UnSelectMeshes(apParentNode);
        return 0;
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    if (!abLoadTime)
    {
#endif
    if (eLoadStatus == TQLS_INUSE)
        return 0;
    if ((eLoadStatus == TQLS_FREE || eLoadStatus == TQLS_LOADING) && !pQuadMesh)
    {
        if (!BuildMesh())
            Warning("TESTerrainLODQuad::BuildMesh() failed for %i,%i.", (SInt32)pQuadRoot->GetXCoord(), (SInt32)pQuadRoot->GetYCoord());
        if (!pQuadMesh)
            return 0;
    }
    if (eLoadStatus == TQLS_LOADED || eLoadStatus == TQLS_TOBEFREED)
    {
        apParentNode->AttachChild((NiAVObject*)(NiRefObject*)pQuadMesh, true);
        eLoadStatus = TQLS_INUSE;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
        tes->UpdateCellLOD();
#endif
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        return iNumconn - 2;
    }
    // 1.0/1.1 queue the quad's mesh and generated textures while the game loads
    BSStringT<char> sMeshFileName;
    BSStringT<char> sDiffuseFileName;
    BSStringT<char> sNormalFileName;
    SInt32 iWorldSpace = PluginAssetID::ForTerrainTile(*GetWorldSpace(), pQuadRoot->GetXCoord() * 32, pQuadRoot->GetYCoord() * 32);
    SInt32 iX = pQuadRoot->GetXCoord() * 32;
    SInt32 iY = pQuadRoot->GetYCoord() * 32;
    sMeshFileName.SPrintF("Meshes\\Landscape\\LOD\\%i.%02i.%02i.%i.NIF", iWorldSpace, iX, iY, 32);
    sDiffuseFileName.SPrintF("Textures\\LandscapeLOD\\Generated\\%i.%02i.%02i.%i.dds", PluginAssetID::ForTerrainTile(*GetWorldSpace(), iX, iY, PluginAssetID::Diffuse), iX, iY, 32);
    sNormalFileName.SPrintF("Textures\\LandscapeLOD\\Generated\\%i.%02i.%02i.%i_FN.dds", PluginAssetID::ForTerrainTile(*GetWorldSpace(), iX, iY, PluginAssetID::Normal), iX, iY, 32);
    PreloadFile(sMeshFileName.String(), ARCHIVE_TYPE_INDEX_MESHES);
    PreloadFile(sDiffuseFileName.String(), ARCHIVE_TYPE_INDEX_TEXTURES);
    PreloadFile(sNormalFileName.String(), ARCHIVE_TYPE_INDEX_TEXTURES);
    return 0;
#else
    return iNumconn - 2;
#endif
}

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004E2420 PC1.0 0x004E2650 XB1.0 ?.
void TESTerrainLODQuad::PreloadFile(const char* apFileName, ARCHIVE_TYPE_INDEX aeArchiveType)
{
    if (!FileFinder::pFinder)
        return;
    BSFileLoader* pLoader = FileFinder::pFinder->GetFileLoader();
    if (pLoader && pLoader->bRequestsEnabled)
    {
        BSHash dirHash(apFileName, BSHash::HASH_DIRECTORY);
        BSHash fileHash(apFileName, BSHash::HASH_FILENAME);
        BSFileEntry* pEntry = ArchiveManager::GetFileEntryForFile(aeArchiveType, dirHash, fileHash, 0);
        if (aeArchiveType == ARCHIVE_TYPE_INDEX_TEXTURES)
        {
            if (pEntry)
                tes->PreloadTextureEntry(pEntry);
        }
        else
            pLoader->RequestEntry(aeArchiveType, pEntry);
    }
}
#endif

#if OBLIVION_VERSION >= OBLIVION_1_2_0214
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 - PC1.0 - XB1.0 -.
UInt8 TerrainLODQuadLoadTask::GetFileIndex()
{
    return 1;
}
#endif
