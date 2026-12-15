// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESTerrainLODManager.cpp).
#include "BSShared/BSAssert.h"
#include "BSHavok/bhkBlendController.h"
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCollisionObject.h"
#include "BSHavok/bhkEntityListener.h"
#include "BSHavok/bhkNiCollisionObject.h"
#include "BSHavok/bhkRigidBody.h"
#include "BSHavok/bhkShape.h"
#include "BSHavok/bhkWindListener.h"
#include "BSHavok/bhkWorld.h"
#include "BSHavok/bhkWorldM.h"
#include "BSHavok/bhkWorldObject.h"
#include "BSHavok/bhkConvert.h"
#include "TESShared/Havok/HavokStreambufFactory.h"
#include "BSShader/BSRenderedTexture.h"
#include "BSShader/BSShaderProperty.h"
#include "BSShader/TallGrassGroup.h"
#include "BSShader/DistantLODGroup.h"
#include "BSShader/BSTextureManager.h"
#include "BSShader/BSBatchRenderer.h"
#include "BSShader/BSShaderManager.h"
#include "BSShader/ShaderBuffer.h"
#include "BSShader/ShadowSceneNode.h"
#include "BSShader/BSShader.h"
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
#include "BSShared/BSUtilities.h"
#include "BSShared/BSWindModifier.h"
#include <ctype.h>
#include "RHI/D3DXMath.h"
#include <float.h>
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerManager.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiControllerSequence.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiInterpolator.h"
#include "Gamebryo2.0/CORELIBS/NiAnimation/NiQuatTransform.h"
#include "Gamebryo2.0/CORELIBS/NiCollision/NiPick.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DUtils.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9Renderer.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiDX9TextureData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAdditionalGeometryData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaAccumulator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiAlphaProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCamera.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiCloningProcess.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiGeometry.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMaterialProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMath.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObject.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTLargeArray.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiViewerStrings.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiWireframeProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiZBufferProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiProcessor.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "Havok/sdk/include/common/hkvisualize/type/hkColor.h"
#include <hkbase/memory/hkThreadMemory.h>
#include <hkcollide/castutil/hkLinearCastInput.h>
#include <hkcollide/collector/pointcollector/hkAllCdPointCollector.h>
#include <hkdynamics/Phantom/hkShapePhantom.h>
#include <hkmath/linear/hkVector4.h>
#include <hkvisualize/hkDebugDisplay.h>
#include <intrin.h>
#include <malloc.h>
#include <math.h>
#include <mbstring.h>
#include <new>
#include "Oblivion/AI/Actor.h"
#include "Oblivion/AI/ArrowProjectile.h"
#include "Oblivion/AI/BaseProcess.h"
#include "Oblivion/AI/Character.h"
#include "Oblivion/AI/CombatController.h"
#include "Oblivion/AI/DialoguePackage.h"
#include "Oblivion/AI/HighProcess.h"
#include "Oblivion/AI/MiddleHighProcess.h"
#include "Oblivion/AI/MobileObject.h"
#include "BSHavok/bhkRefObject.h"
#include "Oblivion/AI/PlayerCharacter.h"
#include "Oblivion/Interface/DebugText.h"
#include "Oblivion/Interface/Font.h"
#include "Oblivion/Interface/InterfaceManager.h"
#include "Oblivion/Interface/LockPickMenu.h"
#include "Oblivion/Interface/Menus/AlchemyMenu.h"
#include "Oblivion/Interface/Menus/ContainerMenu.h"
#include "Oblivion/Interface/Menus/CreditsMenu.h"
#include "Oblivion/Interface/Menus/EffectsSettingsMenu.h"
#include "Oblivion/Interface/Menus/HudReticle.h"
#include "Oblivion/Interface/Menus/MapMenu.h"
#include "Oblivion/Interface/MenuConsole.h"
#include "Oblivion/Interface/Menus/RaceSexMenu.h"
#include "Oblivion/Interface/Menus/RepairMenu.h"
#include "Oblivion/Interface/Menus/TrainingMenu.h"
#include "Oblivion/Interface/Tile.h"
#include "Oblivion/Interface/Tile3D.h"
#include "Oblivion/Interface/TileMenu.h"
#include "Oblivion/Magic/ActiveEffect.h"
#include "Oblivion/Magic/MagicCaster.h"
#include "Oblivion/Magic/MagicProjectile.h"
#include "Oblivion/Magic/MagicTarget.h"
#include "Oblivion/Misc/SceneGraph.h"
#include "Oblivion/Misc/SeenData.h"
#include "Oblivion/Pathfinding/AStarNode.h"
#include "Oblivion/Pathfinding/AStarWorldNode.h"
#include "Oblivion/Pathfinding/PathMiddleHigh.h"
#include "Oblivion/AI/ProcessLists.h"
#include "TESShared/MessageHandler.h"
#include "SDK/BSMemory/CriticalSection.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdexcept>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include "TESShared/ActorValue.h"
#include "TESShared/Animation.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTempNodeManager.h"
#include "TESShared/BSTexturePalette.h"
#include "TESShared/DistantLODLoader.h"
#include "TESShared/ExteriorCellLoader.h"
#include "TESShared/ExtraDataList.h"
#include "TESShared/FaceGen/BSFaceGenAnimationData.h"
#include "TESShared/FaceGen/BSFaceGenManager.h"
#include "TESShared/FaceGen/BSFaceGenModel.h"
#include "TESShared/FileIO/BSFile.h"
#include "TESShared/FileIO/FileFinder.h"
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/IOManager.h"
#include "TESShared/BSTaskManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/Package.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionData.h"
#include "TESShared/RegionSystem/TESRegionDataGrass.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionDataManager.h"
#include "TESShared/RegionSystem/TESRegionDataMap.h"
#include "TESShared/RegionSystem/TESRegionGrassObject.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Havok/XBlendSettings.h"
#include "TESShared/Settings/XRegSetting.h"
#include "TESShared/Settings/XINISetting.h"
#include "TESShared/Settings/Setting.h"
#include "TESShared/Sky/Atmosphere.h"
#include "TESShared/Sky/Clouds.h"
#include "TESShared/Sky/Moon.h"
#include "TESShared/Sky/Precipitation.h"
#include "TESShared/Sky/Sky.h"
#include "TESShared/Sky/Stars.h"
#include "TESShared/Sky/Sun.h"
#include "TESShared/SpeedTree/BSTreeManager.h"
#include "TESShared/SpeedTree/BSTreeModel.h"
#include "TESShared/SpeedTree/BSTreeNode.h"
#include "TESShared/TempEffects/BSTempEffectGeometryDecal.h"
#include "TESShared/TES.h"
#include "TESShared/TESActorBase.h"
#include "TESShared/TESAIForm.h"
#include "TESShared/TESAnimGroup.h"
#include "TESShared/TESBipedModelForm.h"
#include "TESShared/TESChildCell.h"
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESGrass.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRoad.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include <time.h>
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>
#include "TESShared/GlobalFunc.h"
#ifdef VIBLIVION
#include "FarDetail.h"
#include <algorithm>
#endif

// GLOBAL PC1.2.1 0x00B09AE4 XB1.2.1 ? PC1.2 0x00B09AE4 PC1.1 0x00ACAC42 PC1.0 0x00AB5642 XB1.0 ?. Name src: OR PDB
bool bUpdateShaderGrass = true;

// GLOBAL PC1.2.1 0x00B09AF8 XB1.2.1 ? PC1.2 0x00B09AF8 PC1.1 0x00AF39B0 PC1.0 0x00ADB628 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fLODQuadMinLoadDistance;
// GLOBAL PC1.2.1 0x00B09B48 XB1.2.1 ? PC1.2 0x00B09B48 PC1.1 0x00AF397C PC1.0 0x00ADB5F4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bForceHideLODLand;
// GLOBAL PC1.2.1 0x00B02D70 XB1.2.1 ? PC1.2 0x00B02D70 PC1.1 0x00AEAB18 PC1.0 0x00AD5208 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDisplayLODLandINI;
// GLOBAL PC1.2.1 0x00B06AB8 XB1.2.1 ? PC1.2 0x00B06AB8 PC1.1 0x00AEF27C PC1.0 0x00AD854C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bUseLODLandData;
// GLOBAL PC1.2.1 0x00B46064 XB1.2.1 ? PC1.2 0x00BA1BE4 PC1.1 0x00B6C050 PC1.0 0x00B52970 XB1.0 ?. Name src: inferred
extern float g_afGrassWindMagnitude[2];

typedef NiTPointerMap<int, TESTerrainLODQuadRoot*> TerrainLODMap;

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESTerrainLODQuadRoot::ClearData()
{
    delete pLODRoot;
    pLODRoot = 0;
}

// Name src: OR PDB
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline TESTerrainLODQuadRoot::~TESTerrainLODQuadRoot()
{
    ClearData();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESTerrainLODQuadRoot::GetLODCoordInfo(const NiPoint3& arCoord, float& arOutHeight, NiPoint3& arOutNormal)
{
    bool bFalse = false;
    if (pLODRoot)
        bFalse = pLODRoot->GetLODCoordInfo(arCoord, arOutHeight, arOutNormal);
    return bFalse;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E9F40 XB1.2.1 ? PC1.2 0x004E9EA0 PC1.1 0x004DFD90 PC1.0 0x004DFFB0 XB1.0 ?.
bool TESTerrainLODManager::IsLandLODEnabled()
{
    return TESTerrainLODManager::bLODDisplayed;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004E9F50 XB1.2.1 0x8222DDE0 PC1.2 0x004E9EB0 PC1.1 0x004DFDA0 PC1.0 0x004DFFC0 XB1.0 ?.
void TESTerrainLODQuadRoot::InitializeData()
{
    pLODRoot = new TESTerrainLODQuad(this);
    sXcoord = 0;
    sYcoord = 0;
}

// GLOBAL PC1.2.1 0x00B3608D XB1.2.1 ? PC1.2 0x00B3608D PC1.1 0x00AF393D PC1.0 0x00ADB5B5 XB1.0 ?. Name src: OR PDB
bool TESTerrainLODManager::bGrassInitialized;

// GLOBAL PC1.2.1 0x00B3608F XB1.2.1 ? PC1.2 0x00B3608F PC1.1 0x00AF3948 PC1.0 0x00ADB5C0 XB1.0 ?. Name src: OR PDB
bool TESTerrainLODManager::bLODDisplayed;

// GLOBAL PC1.2.1 0x00B36090 XB1.2.1 ? PC1.2 0x00B36090 PC1.1 0x00AF3940 PC1.0 0x00ADB5B8 XB1.0 ?. Name src: OR PDB
float TESTerrainLODManager::fGrassRadius;

// GLOBAL PC1.2.1 0x00B36094 XB1.2.1 ? PC1.2 0x00B36094 PC1.1 0x00AF3944 PC1.0 0x00ADB5BC XB1.0 ?. Name src: OR PDB
NiNode* TESTerrainLODManager::pGrassNode;

// Shared buffers of all TESTerrainLODManager objects.
// GLOBAL PC1.2.1 0x00B36098 XB1.2.1 ? PC1.2 0x00B36098 PC1.1 0x00AF394C PC1.0 0x00ADB5C4 XB1.0 ?. Name src: OR PDB
NiPoint3* TESTerrainLODManager::pLowpositions;

// GLOBAL PC1.2.1 0x00B3609C XB1.2.1 ? PC1.2 0x00B3609C PC1.1 0x00AF3950 PC1.0 0x00ADB5C8 XB1.0 ?. Name src: OR PDB
float* TESTerrainLODManager::pLowcolors;

// GLOBAL PC1.2.1 0x00B360A0 XB1.2.1 ? PC1.2 0x00B360A0 PC1.1 0x00AF3954 PC1.0 0x00ADB5CC XB1.0 ?. Name src: OR PDB
SInt32 TESTerrainLODManager::iManagerCount;

// Shows the land LOD (refreshing the land root) or unselects the meshes of every LOD quad from it.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EA080 XB1.2.1 0x8222BF78 PC1.2 0x004EA050 PC1.1 0x004DFE00 PC1.0 0x004E0020 XB1.0 ?.
void TESTerrainLODManager::DisplayLOD(bool abShow)
{
    if (abShow)
    {
        tes->GetLandRoot()->UpdateProperties();
        tes->GetLandRoot()->UpdateEffects();
        tes->GetLandRoot()->Update(0.0f, false);
        return;
    }
    void* it = LODmap.GetFirstPos();
    while (it)
    {
        SInt32 key;
        TESTerrainLODQuadRoot* pLOD = 0;
        LODmap.GetNext(it, key, pLOD);
        if (pLOD)
        {
            pLOD->pLODRoot->UnSelectMeshes(tes->GetLandRoot());
            pLOD->pLODRoot->UnSelectMeshes(tes->GetLandRoot());
            pLOD->pLODRoot->UnSelectMeshes(tes->GetLandRoot());
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x006A9030 XB1.2.1 ? PC1.2 F0x004BC8B0 PC1.1 F0x0072F660 PC1.0 F0x0072F910 XB1.0 ?.
// FUNCTION PC1.2.1 0x004EA160 XB1.2.1 0x8222C390 PC1.2 0x004EA130 PC1.1 0x004DFEE0 PC1.0 0x004E0100 XB1.0 ?.
void TESTerrainLODManager::UpdateLODTerrainManager(NiPoint3 pCameraPosition, TESTerrainLODManager* pManager, bool abLoadTime)
{
    if (bForceHideLODLand.uValue.b || tes->GetInterior())
        return;
    TESWorldSpace* pLODworld = tes->GetWorldSpace();
    TESWorldSpace* pChildLODworld = pLODworld;
    if (pLODworld)
    {
        while (pLODworld->GetParent())
            pLODworld = pLODworld->GetParent();
        if (!pChildLODworld->GetDistantLODFlag(DLOD_HAS_LAND) && TESTerrainLODManager::bLODDisplayed)
        {
            SetLandLODEnabled(false);
            DistantLODLoader::Release();
            DistantLODLoader::Initialize();
        }
        else if (pChildLODworld->GetDistantLODFlag(DLOD_HAS_LAND) && !TESTerrainLODManager::bLODDisplayed)
        {
            if (!bDisplayLODLandINI.uValue.b)
                return;
            SetLandLODEnabled(true);
        }
    }
    if (!TESTerrainLODManager::bLODDisplayed)
        return;
    if (!abLoadTime)
    {
        tagRECT kloadedrect;
        tes->GetLoadedAreaRect(kloadedrect, 0.0f);
        BSShaderManager::SetLoadedRange(&kloadedrect);
    }
    NiPointer<NiAVObject> spLODMesh;
    NiPoint2 cameraPos;
    cameraPos.x = pCameraPosition.x;
    cameraPos.y = pCameraPosition.y;
    float fsq2 = sqrt(2.0f);
    float fdistToUse = (float)GridDistantArray::GetCurrentGridCount() * 4096.0f * fsq2;
    float fdist = (fLODQuadMinLoadDistance.uValue.f > fdistToUse) ? fLODQuadMinLoadDistance.uValue.f : fdistToUse;
    TerrainLODMap* pMap = &pManager->LODmap;
    NiTMapIterator it = pMap->GetFirstPos();
    while (it)
    {
        int ugridcount;
        TESTerrainLODQuadRoot* pLOD = 0;
        pMap->GetNext(it, ugridcount, pLOD);
        TESTerrainLODQuad* pquad = pLOD->pLODRoot;
        if (TESTerrainLODManager::bLODDisplayed && !tes->GetInterior() && pLODworld == pManager->pWorldSpace)
            pquad->SelectMeshes(tes->GetLandRoot(), fdist, cameraPos, abLoadTime);
        else
            pquad->UnSelectMeshes(tes->GetLandRoot());
    }
    tes->GetLandRoot()->UpdateProperties();
    tes->GetLandRoot()->UpdateEffects();
    tes->GetLandRoot()->Update(0.0f, true);
}

// GLOBAL PC1.2.1 0x00B09B28 XB1.2.1 ? PC1.2 0x00B09B28 PC1.1 0x00AF39A4 PC1.0 0x00ADB61C XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fGrassWindMagnitudeMin;
// GLOBAL PC1.2.1 0x00B09B30 XB1.2.1 ? PC1.2 0x00B09B30 PC1.1 0x00AF39F8 PC1.0 0x00ADB670 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fGrassWindMagnitudeMax;
// GLOBAL PC1.2.1 0x00B09B20 XB1.2.1 ? PC1.2 0x00B09B20 PC1.1 0x00AF39C8 PC1.0 0x00ADB640 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iMinGrassSize;
// FUNCTION PC1.2.1 0x004EA3A0 XB1.2.1 ? PC1.2 0x004EA370 PC1.1 0x004E0960 PC1.0 0x004E0B80 XB1.0 ?.
inline TESTerrainLODQuadRoot::TESTerrainLODQuadRoot(TESTerrainLODManager* apManager)
{
    pManager = apManager;
    InitializeData();
}

// FUNCTION PC1.2.1 0x004EA450 XB1.2.1 0x8222BA40 PC1.2 0x004EA420 PC1.1 0x004E1540 PC1.0 0x004E1770 XB1.0 ?.
TESTerrainLODManager::TESTerrainLODManager()
{
    if (TESTerrainLODManager::iManagerCount == 0)
    {
        SInt32 isizecap = 0x800 / iMinGrassSize.uValue.i;
        if (!TESTerrainLODManager::pLowpositions)
            TESTerrainLODManager::pLowpositions = new NiPoint3[isizecap * isizecap];
        if (!TESTerrainLODManager::pLowcolors)
            TESTerrainLODManager::pLowcolors = new float[isizecap * isizecap];
    }
    TESTerrainLODManager::iManagerCount++;
    g_afGrassWindMagnitude[0] = fGrassWindMagnitudeMin.uValue.f;
    g_afGrassWindMagnitude[1] = fGrassWindMagnitudeMax.uValue.f;
}

#ifdef VIBLIVION
extern SettingT<INISettingCollection> fGrassEndDistance;
// Far grass: every loaded cell in range gets grass (retail did the camera's 3x3), thinner with distance, on a budget.
// It runs only with the far detail ring on or the grass distance past retail's top; otherwise grass is as shipped.
// [Grass] fGrassFullDensityDistance: full density up to here, then halved every 1.41x down to 1/8 (0 = never thins).
SettingT<INISettingCollection> fGrassFullDensityDistance("fGrassFullDensityDistance:Grass", 3000.0f);
// [Grass] fGrassBuildBudgetMS: main-thread milliseconds a frame may spend placing grass (loading screens: no limit).
SettingT<INISettingCollection> fGrassBuildBudgetMS("fGrassBuildBudgetMS:Grass", 1.5f);
static float s_fGrassDensityScale = 1.0f;   // CreateGrass: blade density factor of the block being built
static bool s_bGrassBuildIncomplete;        // CreateGrass: a grass type of the block could not be built yet
static bool s_bGrassPending;                // UpdateGrass left blocks for a later frame
static LONGLONG s_iGrassBudgetEnd;          // QPC deadline of this update; 0 = no limit
static bool s_bFarGrass;                    // far grass is on for this update
static float s_fGrassCapDist = FLT_MAX;     // far grass stops here once the block cap is reached
static const SInt32 kiGrassMaxLevel = 6;
static const float kfRetailGrassEnd = 8000.0f;   // top of the retail grass distance slider

// Whether far grass runs: the far detail ring is on or the grass reaches past what retail allowed.
static bool FarGrassWanted()
{
    return FarDetail::QCells() > 0 || fGrassEndDistance.uValue.f > kfRetailGrassEnd + 1.0f;
}

// Density level of a block at a distance: 0 = full, each level halves the density per two levels.
static SInt32 GrassDensityLevel(float afDist)
{
    float fFull = fGrassFullDensityDistance.uValue.f;
    if (fFull <= 0.0f || afDist <= fFull)
        return 0;
    SInt32 iLevel = 1 + (SInt32)(2.0f * log2f(afDist / fFull));
    return iLevel > kiGrassMaxLevel ? kiGrassMaxLevel : iLevel;
}

static float GrassLevelScale(SInt32 aiLevel)
{
    return powf(2.0f, -0.5f * (float)aiLevel);
}

static bool GrassBudgetSpent()
{
    if (!s_iGrassBudgetEnd)
        return false;
    LARGE_INTEGER inow;
    QueryPerformanceCounter(&inow);
    return inow.QuadPart > s_iGrassBudgetEnd;
}

// Placement noise fixed per block, type and sample, so a block rebuilt at another density keeps a subset of blades.
static inline UInt32 GrassHash(UInt32 a, UInt32 b, UInt32 c)
{
    UInt32 h = a * 0x9E3779B1u ^ (b + 0x7F4A7C15u) * 0x85EBCA77u ^ (c + 0x165667B1u) * 0xC2B2AE3Du;
    h ^= h >> 15;
    h *= 0x2C1B3C6Du;
    h ^= h >> 12;
    h *= 0x297A2D39u;
    h ^= h >> 15;
    return h;
}

static inline float GrassHashNeg1To1(UInt32 a, UInt32 b, UInt32 c)
{
    return (float)(GrassHash(a, b, c) & 0xFFFFFF) * (2.0f / 16777215.0f) - 1.0f;
}

bool TESTerrainLODManager::QGrassPending()
{
    return s_bGrassPending;
}

// Far grass, one block: false when it is out of range, built at a density that fits, or left for a later frame.
static bool FarGrassBlockWanted(long alSeed, const NiPoint3& arVertex, const NiPoint3& arCamera, SInt32 aiEvalUnits,
    float afMaxRange, SInt32& arLevel)
{
    float fbx = arVertex.x - arCamera.x;
    float fby = arVertex.y - arCamera.y;
    float fBlockDist = sqrtf(fbx * fbx + fby * fby) - (float)aiEvalUnits * 1.4142f;
    if (fBlockDist > afMaxRange || fBlockDist > s_fGrassCapDist)
    {
        TallGrassShaderProperty::RemoveFromTerrainChunk(alSeed);
        return false;
    }
    arLevel = GrassDensityLevel(fBlockDist < 0.0f ? 0.0f : fBlockDist);
    SInt32 iHave = TallGrassShaderProperty::QChunkLevel(alSeed);
    if (iHave >= 0 && iHave <= arLevel && iHave >= arLevel - 1)
        return false;   // built at a density that still fits
    if (iHave < 0 && TallGrassShaderProperty::QIndexFull())
    {
        // The cap keeps the nearest blocks: the ones past this one go on the next update.
        if (fBlockDist < s_fGrassCapDist)
        {
            s_fGrassCapDist = fBlockDist;
            s_bGrassPending = true;
        }
        return false;
    }
    if (GrassBudgetSpent())
    {
        s_bGrassPending = true;
        return false;
    }
    if (iHave >= 0)
        TallGrassShaderProperty::RemoveFromTerrainChunk(alSeed);
    s_fGrassDensityScale = GrassLevelScale(arLevel);
    s_bGrassBuildIncomplete = false;
    return true;
}

// The farthest grass distance: the loaded grid's half width less one block, so grass never ends at a grid edge.
float TESTerrainLODManager::QGrassMaxDistance()
{
    extern SettingT<INISettingCollection> uGridsToLoad;
    return (float)((uGridsToLoad.uValue.u >> 1) << 12) - 256.0f;
}
#endif

// Grass placement helpers of TESTerrainLODManager::UpdateGrassForCell.
extern SettingT<INISettingCollection> iGrassDensityEvalSize;

int RandomInt(int aiMax);
// ---- settings this TU defines (OR PDB; initializer order) ----
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EBC00 XB1.2.1 0x8222BC18 PC1.2 0x004EBBD0 PC1.1 0x004E21F0 PC1.0 0x004E2420 XB1.0 ?.
SInt32 TESTerrainLODManager::InitLODLand()
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214 // 1.2 addition
    if (LODmap.GetCount())
        return 0;
#endif
    TESTerrainLODManager::bLODDisplayed = BSShaderManager::bDisplayLODLand != 0;
    ScanForLOD();
    SInt16 scount = 0;
    void* it = LODmap.GetFirstPos();
    while (it)
    {
        SInt32 key;
        TESTerrainLODQuadRoot* pLOD = 0;
        LODmap.GetNext(it, key, pLOD);
        TESTerrainLODQuadRoot* pHolder = pLOD;
        if (pHolder && pHolder->pLODRoot && pHolder->pLODRoot->lFileMeshOffset)
        {
            TESTerrainLODQuad* pQuad = pHolder->pLODRoot;
            NiPoint3 location;
            location.x = (float)(pHolder->GetXCoord() << 17);
            location.y = (float)(pHolder->GetYCoord() << 17);
            pQuad->fXoffset = location.x;
            pQuad->fYoffset = location.y;
            pQuad->fWidth = 131072.0f;
            pQuad->eLoadStatus = TESTerrainLODQuad::TQLS_FREE;
            scount++;
        }
    }
    return scount;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EBD00 XB1.2.1 0x8222C058 PC1.2 0x004EBCD0 PC1.1 0x004E22E0 PC1.0 0x004E2510 XB1.0 ?.
void TESTerrainLODManager::ClearTerrainLODMap()
{
    {
        void* pos = LODmap.GetFirstPos();
        while (pos)
        {
            SInt32 key;
            TESTerrainLODQuadRoot* pValue = 0;
            LODmap.GetNext(pos, key, pValue);
            TESTerrainLODQuadRoot* pHolder = pValue;
            if (pHolder)
                delete pHolder;
        }
    }
    LODmap.RemoveAll();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EA570 XB1.2.1 ? PC1.2 0x004EA540 PC1.1 0x004E0A50 PC1.0 0x004E0C70 XB1.0 ?.
void TESTerrainLODManager::UnloadAllLOD()
{
    DisplayLOD(false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EA580 XB1.2.1 0x8222C290 PC1.2 0x004EA550 PC1.1 0x004E0A60 PC1.0 0x004E0C80 XB1.0 ?.
TESTerrainLODQuadRoot* TESTerrainLODManager::GetLODObjectByLODCoord(SInt32 aiX, SInt32 aiY, bool abCreate)
{
    if (aiX > 32767 || aiX < -32768 || aiY > 32767 || aiY < -32768)
    {
        BS_ASSERT_FAIL("C:\\Projects\\tes4\\TES Shared\\TESTerrainLODManager.cpp", 498);
        Warning("Trying to get LOD for invalid world coordinate.");
        return 0;
    }
    SInt32 iKey = GetKeyForLODCoord((SInt16)aiX, (SInt16)aiY);
    TESTerrainLODQuadRoot* pHolder = 0;
    LODmap.GetAt(iKey, pHolder);
    if (!pHolder && abCreate)
    {
        pHolder = new TESTerrainLODQuadRoot(this);
        pHolder->SetXCoord((SInt16)aiX);
        pHolder->SetYCoord((SInt16)aiY);
        LODmap.SetAt(iKey, pHolder);
    }
    return pHolder;
}

// LOD block holding a world point, both coordinates rounded down.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EA670 XB1.2.1 ? PC1.2 0x004EA640 PC1.1 - PC1.0 - XB1.0 ?.
TESTerrainLODQuadRoot* TESTerrainLODManager::GetLODObjectContainingWorldPointFloor(const NiPoint3& arPoint, bool abCreate)
{
    float fX = arPoint.x * 7.62939453125e-06;
    float fY = 7.62939453125e-06 * arPoint.y;
    return GetLODObjectByLODCoord((SInt32)(float)floor((double)fX), (SInt32)(float)floor((double)fY), abCreate);
}

// Loads the terrain LOD spaces of the worldspace; warns on a duplicate LOD space.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EB1A0 XB1.2.1 0x8222C148 PC1.2 0x004EB170 PC1.1 0x004E1720 PC1.0 0x004E1950 XB1.0 ?.
void TESTerrainLODManager::ScanForLOD()
{
    BSStringT<char> sfileName;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    const SInt32 iRange = 32;
#else
    // 1.2 change: the scan for terrain LOD files covers 64x64 quads instead of 6x6.
    const SInt32 iRange = 3;
#endif
    for (SInt32 x = -iRange; x < iRange; x++)
    {
        for (SInt32 y = -iRange; y < iRange; y++)
        {
            sfileName.SPrintF(".\\Data\\Meshes\\Landscape\\LOD\\%i.%02i.%02i.%i.NIF", pWorldSpace->GetFormID(), x << 5, y << 5, 32);
            FileFinder::FILE_LOCATION location = FileFinder::pFinder ? FileFinder::pFinder->Exist(sfileName.m_data, 0, 0, 0xFFFFFFFF) : FileFinder::NOTFOUND;
            if (location == FileFinder::NOTFOUND)
                continue;
            TESTerrainLODQuadRoot* pnewQuadRoot = new TESTerrainLODQuadRoot(this);
            pnewQuadRoot->SetXCoord((SInt16)x);
            pnewQuadRoot->SetYCoord((SInt16)y);
            AddLOD(pnewQuadRoot);
            SendProgramFlowMessage("Found terrain LOD file for %i, %i in worldspace '%s'", x, y, pWorldSpace->GetFormEditorID());
        }
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EB370 XB1.2.1 0x8222E0F8 PC1.2 0x004EB340 PC1.1 0x004E18D0 PC1.0 0x004E1B00 XB1.0 ?.
bool TESTerrainLODManager::GetLODCoordInfo(const NiPoint3& aCoord, float& afOutHeight, NiPoint3& aOutNormal)
{
    bool bResult = false;
    if (bUseLODLandData.uValue.b)
    {
        TESTerrainLODQuadRoot* pquad = GetLODObjectContainingWorldPoint(aCoord, false);
        if (pquad)
            bResult = pquad->GetLODCoordInfo(aCoord, afOutHeight, aOutNormal);
    }
    return bResult;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004EA6E0 XB1.2.1 0x8222C308 PC1.2 0x004EA6B0 PC1.1 0x004E0B60 PC1.0 0x004E0D90 XB1.0 ?.
void TESTerrainLODManager::UpdateLODTerrain(NiPoint3 pCameraPosition, bool abLoadTime)
{
    TESWorldSpace* pworld = tes->GetWorldSpace();
    if (pworld)
    {
        while (pworld->GetParent())
            pworld = pworld->GetParent();
        UpdateLODTerrainManager(pCameraPosition, pworld->GetTerrainLODManager(), abLoadTime);
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline SInt32 TESTerrainLODManager::GetKeyForLODCoord(SInt16 asX, SInt16 asY)
{
    SInt32 iKey = (SInt32)asX << 16;
    return iKey | (UInt16)asY;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline bool TESTerrainLODManager::AddLOD(TESTerrainLODQuadRoot* apSpace)
{
    if (!apSpace)
        return false;
    UInt32 uiKey = GetKeyForLODCoord(apSpace->GetXCoord(), apSpace->GetYCoord());
    TESTerrainLODQuadRoot* pExisting;
    if (LODmap.GetAt(uiKey, pExisting))
    {
        Warning("Unable to add LOD for LOD space (%i, %i) because LOD already exists.", apSpace->GetXCoord(), apSpace->GetYCoord());
        return false;
    }
    LODmap.SetAt(uiKey, apSpace);
    apSpace->SetManager(this);
    return true;
}

// Updates the grass of a cell around a point: quads beyond the fade end lose their grass, the sampled vertices of
// near quads get the grass of their land entries unless they lie outside the radius and the view cone.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EB3F0 XB1.2.1 0x8222CF68 PC1.2 0x004EB3C0 PC1.1 0x004E0D00 PC1.0 0x004E0F30 XB1.0 ?.
void TESTerrainLODManager::UpdateGrassForCell(TESObjectCELL* apCell, NiNode* apGrassNode, NiPoint3 apCameraPosition, NiPoint3 apCameraDirection, float fFadeRange,
    float fMaxRange, float afUpdateAngle)
{
    // GLOBAL PC1.2.1 0x00B360A4 XB1.2.1 ? PC1.2 0x00B360A4 PC1.1 0x00AF3A18 PC1.0 0x00ADB690 XB1.0 ?. Name src: inferred
    static UInt8 g_ucDisableGrassUpdate;
    if (g_ucDisableGrassUpdate)
        return;
    UInt32 uiWaterDistance = 0;
    BSSimpleList<TESGrass*> kList;
    UInt8 iminSlope = 0;
    UInt8 imaxSlope = 0;
    SInt32 igrassEvalSize = TESObjectLAND::GetGrassEvalSize();
    SInt32 igrassEvalUnits = igrassEvalSize << 7;
    TESGrass::GRASS_WATER_STATE iwaterState = (TESGrass::GRASS_WATER_STATE)8;
    if (!apCell)
        return;
    if (!apCell->GetWorldSpace() || !apCell->GetLand())
        return;
    float fCellWaterHeight = apCell->GetWaterHeight();
    TESObjectLAND* pland = apCell->GetLand();
    SInt32 iCellX = apCell->GetDataX();
    SInt32 iCellY = apCell->GetDataY();
    NiPoint3 blockstart;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.2 change: the view cone uses a 2D camera direction.
    apCameraDirection.z = 0;
    apCameraDirection.Unitize();
#else
    NiPoint2 camdir;
    camdir.x = apCameraDirection.x;
    camdir.y = apCameraDirection.y;
    camdir.Unitize();
#endif
    afUpdateAngle = afUpdateAngle + afUpdateAngle;
    for (SInt32 igrassEvalSquared = 0; igrassEvalSquared < 4; igrassEvalSquared++)
    {
        NiNode* plandquad = (NiNode*)apCell->QuadNodeChild(igrassEvalSquared, TESObjectCELL::QNC_LAND);
        if (plandquad)
        {
            NiPoint3 centcoord = pland->GetVertexLocation(0, 0, 0, 0);
            NiBound kbound = plandquad->GetWorldBound();
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            // 1.2 change: the quad distance ignores height.
            NiPoint3 kDiff = apCameraPosition - kbound.m_kCenter;
#else
            NiPoint2 kDiff;
            kDiff.x = apCameraPosition.x - kbound.m_kCenter.x;
            kDiff.y = apCameraPosition.y - kbound.m_kCenter.y;
#endif
            float dist = kDiff.Length() - kbound.m_fRadius;
            if (dist < fMaxRange)
            {
                for (SInt32 ixvert = igrassEvalSize; ixvert < 16; ixvert += igrassEvalSize * 2)
                    for (SInt32 iyvert = igrassEvalSize; iyvert < 16; iyvert += igrassEvalSize * 2)
                    {
                        SInt32 vertIndex = iyvert * 17 + ixvert;
                        NiPoint3 kOut;
                        kOut = pland->GetVertexLocation(igrassEvalSquared, vertIndex, 0, 0);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        // 1.2 change: the corner angles are only taken beyond 512 units; the grass is still placed at
                        // the block corner (vertex - 256), stored in blockstart.
                        float fE = igrassEvalUnits;
                        float fX1 = fE + kOut.x - apCameraPosition.x;
                        float fY1 = fE + kOut.y - apCameraPosition.y;
                        NiPoint3 kDir;
                        kDir.x = fX1;
                        kDir.y = fY1;
                        kDir.Unitize();
                        float fang1 = acos(apCameraDirection.y * kDir.y + kDir.z * apCameraDirection.z + apCameraDirection.x * kDir.x);
                        float fX2 = kOut.x - fE - apCameraPosition.x;
                        kDir.x = fX2;
                        kDir.y = fY1;
                        kDir.Unitize();
                        float fang2 = acos(apCameraDirection.y * kDir.y + kDir.z * apCameraDirection.z + apCameraDirection.x * kDir.x);
                        float fY2 = kOut.y - fE - apCameraPosition.y;
                        kDir.x = fX1;
                        kDir.y = fY2;
                        kDir.Unitize();
                        float fang3 = acos(apCameraDirection.y * kDir.y + kDir.z * apCameraDirection.z + apCameraDirection.x * kDir.x);
                        kDir.x = fX2;
                        kDir.y = fY2;
                        kDir.Unitize();
                        kOut.z = apCameraPosition.z;
                        NiPoint2 dst;
                        dst.x = apCameraPosition.x - kOut.x;
                        dst.y = apCameraPosition.y - kOut.y;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        if (dst.Length() > 512.0f && fang1 > afUpdateAngle && fang2 > afUpdateAngle && fang3 > afUpdateAngle
#else
                        if (dst.Length() > 512.0 && fang1 > afUpdateAngle && fang2 > afUpdateAngle && fang3 > afUpdateAngle
#endif
                            && acos(apCameraDirection.y * kDir.y + kDir.z * apCameraDirection.z + apCameraDirection.x * kDir.x) > afUpdateAngle)
                        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                            kOut.x = kOut.x - 256.0f;
                            kOut.y = kOut.y - 256.0f;
#else
                            kOut.x = kOut.x - 256.0;
                            kOut.y = kOut.y - 256.0;
#endif
                            TallGrassShaderProperty::RemoveFromTerrainChunk(TallGrassShaderProperty::Hash_2DPosition(kOut));
                            continue;
                        }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        kOut.x = kOut.x - 256.0f;
                        kOut.y = kOut.y - 256.0f;
#else
                        kOut.x = kOut.x - 256.0;
                        kOut.y = kOut.y - 256.0;
#endif
                        long l = TallGrassShaderProperty::Hash_2DPosition(kOut);
#else
                        float fx = apCameraPosition.x - kOut.x;
                        float fy = apCameraPosition.y - kOut.y;
#ifdef VIBLIVION
                        if (!s_bFarGrass && fx * fx + fy * fy > 262144.0)   // far grass keeps blocks out of view
#else
                        if (fx * fx + fy * fy > 262144.0)
#endif
                        {
                            float fE = igrassEvalUnits;
                            float fRight = fE - apCameraPosition.x;
                            float fTop = fE - apCameraPosition.y;
                            float fX1 = kOut.x + fRight;
                            float fY1 = kOut.y + fTop;
                            NiPoint2 kDir;
                            kDir.x = fX1;
                            kDir.y = fY1;
                            kDir.Unitize();
                            float fang1 = acos(kDir.y * camdir.y + kDir.x * camdir.x);
                            if (fang1 > afUpdateAngle)
                            {
                                float fX2 = kOut.x - fE - apCameraPosition.x;
                                kDir.x = fX2;
                                kDir.y = fY1;
                                kDir.Unitize();
                                float fang2 = acos(kDir.y * camdir.y + kDir.x * camdir.x);
                                if (fang2 > afUpdateAngle)
                                {
                                    float fY2 = kOut.y - fE - apCameraPosition.y;
                                    kDir.x = fX1;
                                    kDir.y = fY2;
                                    kDir.Unitize();
                                    float fang3 = acos(kDir.y * camdir.y + kDir.x * camdir.x);
                                    if (fang3 > afUpdateAngle)
                                    {
                                        kDir.x = fX2;
                                        kDir.y = fY2;
                                        kDir.Unitize();
                                        float fang4 = acos(kDir.y * camdir.y + kDir.x * camdir.x);
                                        if (fang4 > afUpdateAngle)
                                        {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                                            blockstart.x = kOut.x - 256.0f;
                                            blockstart.y = kOut.y - 256.0f;
#else
                                            blockstart.x = kOut.x - 256.0;
                                            blockstart.y = kOut.y - 256.0;
#endif
                                            blockstart.z = apCameraPosition.z;
                                            TallGrassShaderProperty::RemoveFromTerrainChunk(TallGrassShaderProperty::Hash_2DPosition(blockstart));
                                            continue;
                                        }
                                    }
                                }
                            }
                        }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        blockstart.x = kOut.x - 256.0f;
                        blockstart.y = kOut.y - 256.0f;
#else
                        blockstart.x = kOut.x - 256.0;
                        blockstart.y = kOut.y - 256.0;
#endif
                        blockstart.z = kOut.z;
                        long l = TallGrassShaderProperty::Hash_2DPosition(blockstart);
#ifdef VIBLIVION
                        SInt32 iLevel = 0;
                        if (s_bFarGrass && !FarGrassBlockWanted(l, kOut, apCameraPosition, igrassEvalUnits, fMaxRange, iLevel))
                            continue;
#endif
#endif
                        TESGrassAreaParam** pparam = pland->GetGrassParameters(igrassEvalSquared, vertIndex);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        // 1.2 change: the slot bound is tested before the slot is read.
                        for (SInt32 k = 0; pparam && pparam[k] && k < 16 && pparam[k]->kGrassParam.pcGeomFilename; k++)
#else
                        for (SInt32 k = 0; pparam && k < 16 && pparam[k] && pparam[k]->kGrassParam.pcGeomFilename; k++)
#endif
                        {
                            if (TallGrassShaderProperty::ContainsChunk(pparam[k]->kGrassParam.iGrassID, l))
                                continue;
                            TESGrass* pgrass = (TESGrass*)pDataHandler->LookupForm(pparam[k]->kGrassParam.iGrassID);
                            if (pgrass)
                            {
                                uiWaterDistance = pgrass->GetDistanceFromWaterLevel();
                                iwaterState = (TESGrass::GRASS_WATER_STATE)pgrass->GetUnderwaterState();
                                imaxSlope = pgrass->GetMaxSlopeDegrees();
                                iminSlope = pgrass->GetMinSlopeDegrees();
                            }
                            TESTerrainLODManager::CreateGrass(iCellX, iCellY, igrassEvalSquared, pland, l,
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                                kOut,
#else
                                blockstart,
#endif
                                apGrassNode, apCameraPosition, &pparam[k]->kGrassParam,
                                pparam[k]->pfDensity, fFadeRange, fMaxRange, uiWaterDistance, iwaterState, fCellWaterHeight,
                                iminSlope, imaxSlope);
                        }
#ifdef VIBLIVION
                        if (s_bFarGrass)
                        {
                            s_fGrassDensityScale = 1.0f;
                            if (s_bGrassBuildIncomplete)
                                s_bGrassPending = true;   // retried once the grass models are loaded
                            else
                                TallGrassShaderProperty::SetChunkLevel(l, iCellX, iCellY, iLevel);
                        }
#endif
                    }
            }
            else
            {
                for (SInt32 ixvert = igrassEvalSize; ixvert < 16; ixvert += igrassEvalSize * 2)
                    for (SInt32 iyvert = igrassEvalSize; iyvert < 16; iyvert += igrassEvalSize * 2)
                    {
                        NiPoint3 kOut;
                        kOut = pland->GetVertexLocation(igrassEvalSquared, iyvert * 17 + ixvert, 0, 0);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                        blockstart.x = kOut.x - 256.0f;
                        blockstart.y = kOut.y - 256.0f;
#else
                        blockstart.x = kOut.x - 256.0;
                        blockstart.y = kOut.y - 256.0;
#endif
                        blockstart.z = kOut.z;
                        TallGrassShaderProperty::RemoveFromTerrainChunk(TallGrassShaderProperty::Hash_2DPosition(blockstart));
                    }
            }
        }
        kList.RemoveAll();
    }
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EBAE0 XB1.2.1 ? PC1.2 0x004EBAB0 PC1.1 0x004E20B0 PC1.0 0x004E22E0 XB1.0 ?.
void TESTerrainLODManager::SetLandLODEnableWithForceLoad(bool abEnable)
{
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
    tes->GetWorldSpace()->GetTerrainLODManager();
#endif
    if (abEnable)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        tes->GetWorldSpace()->GetTerrainLODManager();
#endif
        SetLandLODEnabled(true);
        GridDistantArray* pGrid = tes->GetGridDistantArray();
        if (pGrid)
            pGrid->UpdateDistant3DForWorld(tes->GetWorldSpace());
        UpdateLODTerrain(pPlayer->GetLocationOnReference(), true);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        // 1.0/1.1 flush twice.
        pModelLoader->LoadQueuedPriority(0xFF, false);
        pModelLoader->LoadQueuedPriority(0xFF, false);
#else
        pIOManager->LoadQueuedPriority(IO_TASK_PRIORITY_VERY_LOW);
#endif
        UpdateLODTerrain(pPlayer->GetLocationOnReference(), false);
        return;
    }
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 make the dead manager lookup only on the disable path.
    tes->GetWorldSpace()->GetTerrainLODManager();
#endif
    if (TESTerrainLODManager::bLODDisplayed)
    {
        TESTerrainLODManager::bLODDisplayed = false;
        tes->GetWorldSpace()->GetTerrainLODManager()->DisplayLOD(false);
        if (GridDistantArray::spDistant3DNode)
            GridDistantArray::spDistant3DNode->SetAppCulled(true);
        TESWaterSystem* pWater = (TESWaterSystem*)tes->GetWaterSystem();
        if (pWater)
            pWater->DisableLODWater();
    }
    if (pDistantLODLoader)
        pDistantLODLoader->CancelAllCellLoads();
    GridDistantArray* pGridEnd = tes->GetGridDistantArray();
    if (pGridEnd)
        pGridEnd->DetachAll();
}

// INIT PC1.2.1 0x009E33A0 XB1.2.1 ? PC1.2 0x009E30C0 PC1.1 0x009ADFF0 PC1.0 0x009A29F0 XB1.0 ?.
// DEST PC1.2.1 0x00A1BD60 XB1.2.1 ? PC1.2 0x00A1BA80 PC1.1 0x009F1F90 PC1.0 0x009E0910 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09AE8 XB1.2.1 ? PC1.2 0x00B09AE8 PC1.1 0x00AF39D8 PC1.0 0x00ADB650 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDisplayLODBuildings("bDisplayLODBuildings:LOD", true);
// INIT PC1.2.1 0x009E3400 XB1.2.1 ? PC1.2 0x009E3120 PC1.1 0x009AE010 PC1.0 0x009A2A10 XB1.0 ?.
// DEST PC1.2.1 0x00A1BD90 XB1.2.1 ? PC1.2 0x00A1BAB0 PC1.1 0x009F1FA0 PC1.0 0x009E0920 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09AF0 XB1.2.1 ? PC1.2 0x00B09AF0 PC1.1 0x00AF3A08 PC1.0 0x00ADB680 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDisplayLODTrees("bDisplayLODTrees:LOD", true);
// INIT PC1.2.1 0x009E3460 XB1.2.1 ? PC1.2 0x009E3180 PC1.1 0x009AE030 PC1.0 0x009A2A30 XB1.0 ?.
// DEST PC1.2.1 0x00A1BDC0 XB1.2.1 ? PC1.2 0x00A1BAE0 PC1.1 0x009F1FB0 PC1.0 0x009E0930 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09AF8 XB1.2.1 ? PC1.2 0x00B09AF8 PC1.1 0x00AF39B0 PC1.0 0x00ADB628 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fLODQuadMinLoadDistance("fLODQuadMinLoadDistance:LOD", 65536.0f);
// INIT PC1.2.1 0x009E34C0 XB1.2.1 ? PC1.2 0x009E31E0 PC1.1 0x009AE050 PC1.0 0x009A2A50 XB1.0 ?.
// DEST PC1.2.1 0x00A1BDF0 XB1.2.1 ? PC1.2 0x00A1BB10 PC1.1 0x009F1FC0 PC1.0 0x009E0940 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09B00 XB1.2.1 ? PC1.2 0x00B09B00 PC1.1 0x00AF3960 PC1.0 0x00ADB5D8 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bDrawShaderGrass("bDrawShaderGrass:Grass", true);
// INIT PC1.2.1 0x009E3520 XB1.2.1 ? PC1.2 0x009E3240 PC1.1 0x009AE070 PC1.0 0x009A2A70 XB1.0 ?.
// DEST PC1.2.1 0x00A1BE20 XB1.2.1 ? PC1.2 0x00A1BB40 PC1.1 0x009F1FD0 PC1.0 0x009E0950 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09B08 XB1.2.1 ? PC1.2 0x00B09B08 PC1.1 0x00AF399C PC1.0 0x00ADB614 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bGrassPointLighting("bGrassPointLighting:Grass", false);
// INIT PC1.2.1 0x009E3580 XB1.2.1 ? PC1.2 0x009E32A0 PC1.1 0x009AE090 PC1.0 0x009A2A90 XB1.0 ?.
// DEST PC1.2.1 0x00A1BE50 XB1.2.1 ? PC1.2 0x00A1BB70 PC1.1 0x009F1FE0 PC1.0 0x009E0960 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09B10 XB1.2.1 ? PC1.2 0x00B09B10 PC1.1 0x00AF39B8 PC1.0 0x00ADB630 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fGrassStartFadeDistance("fGrassStartFadeDistance:Grass", 2e+03f);
// INIT PC1.2.1 0x009E35E0 XB1.2.1 ? PC1.2 0x009E3300 PC1.1 0x009AE0B0 PC1.0 0x009A2AB0 XB1.0 ?.
// DEST PC1.2.1 0x00A1BE80 XB1.2.1 ? PC1.2 0x00A1BBA0 PC1.1 0x009F1FF0 PC1.0 0x009E0970 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09B18 XB1.2.1 ? PC1.2 0x00B09B18 PC1.1 0x00AF396C PC1.0 0x00ADB5E4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fGrassEndDistance("fGrassEndDistance:Grass", 3e+03f);
// INIT PC1.2.1 0x009E3640 XB1.2.1 ? PC1.2 0x009E3360 PC1.1 0x009AE0D0 PC1.0 0x009A2AD0 XB1.0 ?.
// DEST PC1.2.1 0x00A1BEB0 XB1.2.1 ? PC1.2 0x00A1BBD0 PC1.1 0x009F2000 PC1.0 0x009E0980 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09B20 XB1.2.1 ? PC1.2 0x00B09B20 PC1.1 0x00AF39C8 PC1.0 0x00ADB640 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> iMinGrassSize("iMinGrassSize:Grass", 80);
// INIT PC1.2.1 0x009E36A0 XB1.2.1 ? PC1.2 0x009E33C0 PC1.1 0x009AE0F0 PC1.0 0x009A2AF0 XB1.0 ?.
// DEST PC1.2.1 0x00A1BEE0 XB1.2.1 ? PC1.2 0x00A1BC00 PC1.1 0x009F2010 PC1.0 0x009E0990 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09B28 XB1.2.1 ? PC1.2 0x00B09B28 PC1.1 0x00AF39A4 PC1.0 0x00ADB61C XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fGrassWindMagnitudeMin("fGrassWindMagnitudeMin:Grass", 5.0f);
// INIT PC1.2.1 0x009E3700 XB1.2.1 ? PC1.2 0x009E3420 PC1.1 0x009AE110 PC1.0 0x009A2B10 XB1.0 ?.
// DEST PC1.2.1 0x00A1BF10 XB1.2.1 ? PC1.2 0x00A1BC30 PC1.1 0x009F2020 PC1.0 0x009E09A0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09B30 XB1.2.1 ? PC1.2 0x00B09B30 PC1.1 0x00AF39F8 PC1.0 0x00ADB670 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> fGrassWindMagnitudeMax("fGrassWindMagnitudeMax:Grass", 125.0f);
// INIT PC1.2.1 0x009E3760 XB1.2.1 ? PC1.2 0x009E3480 PC1.1 0x009AE130 PC1.0 0x009A2B30 XB1.0 ?.
// DEST PC1.2.1 0x00A1BF40 XB1.2.1 ? PC1.2 0x00A1BC60 PC1.1 0x009F2030 PC1.0 0x009E09B0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09B38 XB1.2.1 ? PC1.2 0x00B09B38 PC1.1 0x00AF3958 PC1.0 0x00ADB5D0 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESTerrainLODManager::iLODTextureSizePow2("iLODTextureSizePow2:LOD", 8);
// INIT PC1.2.1 0x009E37C0 XB1.2.1 ? PC1.2 0x009E34E0 PC1.1 0x009AE150 PC1.0 0x009A2B50 XB1.0 ?.
// DEST PC1.2.1 0x00A1BF70 XB1.2.1 ? PC1.2 0x00A1BC90 PC1.1 0x009F2040 PC1.0 0x009E09C0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09B40 XB1.2.1 ? PC1.2 0x00B09B40 PC1.1 0x00AF39E0 PC1.0 0x00ADB658 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> TESTerrainLODManager::iLODTextureTiling("iLODTextureTiling:LOD", 2);
// INIT PC1.2.1 0x009E3820 XB1.2.1 ? PC1.2 0x009E3540 PC1.1 0x009AE170 PC1.0 0x009A2B70 XB1.0 ?.
// DEST PC1.2.1 0x00A1BFA0 XB1.2.1 ? PC1.2 0x00A1BCC0 PC1.1 0x009F2050 PC1.0 0x009E09D0 XB1.0 ?.
// GLOBAL PC1.2.1 0x00B09B48 XB1.2.1 ? PC1.2 0x00B09B48 PC1.1 0x00AF397C PC1.0 0x00ADB5F4 XB1.0 ?. Name src: OR PDB
SettingT<INISettingCollection> bForceHideLODLand("bForceHideLODLand:LOD", false);

// Declarations of code that stayed in its original file.
int RandomInt(int aiMax);

// Name src: Gamebryo 2.0.
// FUNCTION PC1.2.1 0x0043F2E0 XB1.2.1 0x821991C8 PC1.2 0x0043F580 PC1.1 0x0042F520 PC1.0 0x0042F5F0 XB1.0 ?.
// Name src: Gamebryo 2.0.
// FUNCTION PC1.2.1 0x0043F300 XB1.2.1 ? PC1.2 0x0043F5A0 PC1.1 0x0042F540 PC1.0 0x0042F610 XB1.0 ?.

// Drops the grass of a cell.
// Registers the lights of a subtree with a shadow scene node.

// GLOBAL PC1.2.1 0x00B09B48 XB1.2.1 ? PC1.2 0x00B09B48 PC1.1 0x00AF397C PC1.0 0x00ADB5F4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bForceHideLODLand;

// GLOBAL PC1.2.1 0x00B09B18 XB1.2.1 ? PC1.2 0x00B09B18 PC1.1 0x00AF396C PC1.0 0x00ADB5E4 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fGrassEndDistance;

// Loaded land root flags of the distant grid.

// GLOBAL PC1.2.1 0x00B09B00 XB1.2.1 ? PC1.2 0x00B09B00 PC1.1 0x00AF3960 PC1.0 0x00ADB5D8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bDrawShaderGrass;
// GLOBAL PC1.2.1 0x00B09B08 XB1.2.1 ? PC1.2 0x00B09B08 PC1.1 0x00AF399C PC1.0 0x00ADB614 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bGrassPointLighting;
// GLOBAL PC1.2.1 0x00B09B10 XB1.2.1 ? PC1.2 0x00B09B10 PC1.1 0x00AF39B8 PC1.0 0x00ADB630 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> fGrassStartFadeDistance;

// FUNCTION PC1.2.1 0x004EC590 XB1.2.1 0x8222BB90 PC1.2 0x004EC560 PC1.1 0x004E2390 PC1.0 0x004E25C0 XB1.0 ?.
TESTerrainLODManager::~TESTerrainLODManager()
{
    if (--TESTerrainLODManager::iManagerCount == 0)
    {
        if (TESTerrainLODManager::pLowpositions)
        {
            ::operator delete(TESTerrainLODManager::pLowpositions);
            TESTerrainLODManager::pLowpositions = 0;
        }
        if (TESTerrainLODManager::pLowcolors)
        {
            ::operator delete(TESTerrainLODManager::pLowcolors);
            TESTerrainLODManager::pLowcolors = 0;
        }
    }
    ClearTerrainLODMap();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EB0E0 XB1.2.1 0x8222BE30 PC1.2 0x004EB0B0 PC1.1 0x004E1660 PC1.0 0x004E1890 XB1.0 ?.
void TESTerrainLODManager::SetLandLODEnabled(bool abEnable)
{
    if (TESTerrainLODManager::bLODDisplayed == abEnable)
        return;
    TESTerrainLODManager::bLODDisplayed = abEnable;
    if (!abEnable)
    {
        tes->GetWorldSpace()->GetTerrainLODManager()->DisplayLOD(false);
        if (GridDistantArray::spDistant3DNode)
            GridDistantArray::spDistant3DNode->SetAppCulled(true);
        TESWaterSystem* pWater = (TESWaterSystem*)tes->GetWaterSystem();
        if (pWater)
            pWater->DisableLODWater();
        return;
    }
    TESTerrainLODManager::bLODDisplayed = abEnable;
    if (GridDistantArray::spDistant3DNode)
        GridDistantArray::spDistant3DNode->SetAppCulled(false);
    GridDistantArray* pGrid = tes->GetGridDistantArray();
    pGrid->UpdateDistant3DForWorld(tes->GetWorldSpace());
    ((TESWaterSystem*)tes->GetWaterSystem())->CreateWadingWaterGeometry();
    UpdateLODTerrain(pPlayer->GetLocationOnReference(), false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004EA750 XB1.2.1 0x8222C638 PC1.2 0x004EA720 PC1.1 0x004E0BD0 PC1.0 0x004E0E00 XB1.0 ?.
void TESTerrainLODManager::InitGrass()
{
    if (fGrassEndDistance.uValue.f < 400.5f)
        fGrassEndDistance.uValue.f = 0.0f;
    float fEnd = fGrassEndDistance.uValue.f;
    float fMax = (float)(uGridsToLoad.uValue.u << 12);
    fEnd = (fEnd > fMax) ? fMax : fEnd;
    TESTerrainLODManager::fGrassRadius = fEnd;
    ShadowSceneNode* pShadowScene = BSShaderManager::GetShadowSceneNode(0);
    TESTerrainLODManager::pGrassNode = new NiNode(0);
    TESTerrainLODManager::pGrassNode->SetName("Grass");
    pShadowScene->AttachChild(TESTerrainLODManager::pGrassNode, false);
    if (tes)
    {
        if (tes->GetSky())
        {
            Atmosphere* pAtmosphere = tes->GetSky()->GetAtmosphere();
            if (pAtmosphere && pAtmosphere->GetFog())
                TESTerrainLODManager::pGrassNode->AttachProperty((NiProperty*)tes->GetSky()->GetAtmosphere()->GetFog());
        }
    }
    TESTerrainLODManager::pGrassNode->UpdateProperties();
    TESTerrainLODManager::bGrassInitialized = true;
}

#ifdef VIBLIVION
// Cells that hold far grass, as (x << 32 | y): those that leave the range or the loaded grid lose it.
static std::vector<unsigned long long> s_kGrassCells;

static inline unsigned long long GrassCellKey(SInt32 aiX, SInt32 aiY)
{
    return ((unsigned long long)(UInt32)aiX << 32) | (UInt32)aiY;
}

// Drops all grass and the far grass bookkeeping: UpdateGrass rebuilds it.
void TESTerrainLODManager::ResetFarGrass()
{
    TallGrassShaderProperty::RemoveAllGrass();
    s_kGrassCells.clear();
    s_fGrassCapDist = FLT_MAX;
    s_bGrassPending = false;
}

// UpdateGrass for far grass: loaded cells in range nearest first, for the frame budget; cells left behind are cleared.
void TESTerrainLODManager::UpdateFarGrass(NiPoint3 apCameraPosition, NiPoint3 apCameraDirection, float afStart, float afEnd,
    float afUpdateAngle)
{
    float fMax = QGrassMaxDistance();
    if (afEnd > fMax)
        afEnd = fMax;
    if (afStart > afEnd - 256.0f)
        afStart = afEnd - 256.0f > 0.0f ? afEnd - 256.0f : 0.0f;
    TallGrassShaderProperty::SetFadeParameters(0.0f, 0.0f, afStart, afEnd);
    s_iGrassBudgetEnd = 0;
    if (s_fGrassCapDist < afEnd && !TallGrassShaderProperty::QIndexFull(0.75f))
        s_fGrassCapDist += 1024.0f;   // room again (the player moved on): let the cap distance grow back
    if (TallGrassShaderProperty::bUseBackgroundLoading && fGrassBuildBudgetMS.uValue.f > 0.0f)
    {
        LARGE_INTEGER inow, ifreq;
        QueryPerformanceCounter(&inow);
        QueryPerformanceFrequency(&ifreq);
        s_iGrassBudgetEnd = inow.QuadPart + (LONGLONG)((double)ifreq.QuadPart * fGrassBuildBudgetMS.uValue.f / 1000.0);
        if (!s_iGrassBudgetEnd)
            s_iGrassBudgetEnd = 1;
    }
    SInt32 iX = (SInt32)floorf(apCameraPosition.x * (1.0f / 4096.0f));
    SInt32 iY = (SInt32)floorf(apCameraPosition.y * (1.0f / 4096.0f));
    SInt32 iRange = (SInt32)(afEnd / 4096.0f) + 1;
    struct CellDist
    {
        float fDist;
        TESObjectCELL* pCell;
    };
    std::vector<CellDist> kCells;
    for (SInt32 dx = -iRange; dx <= iRange; dx++)
    {
        for (SInt32 dy = -iRange; dy <= iRange; dy++)
        {
            TESObjectCELL* pcell = tes->GetGridCellCell(iX + dx, iY + dy);
            if (!pcell)
                continue;
            // distance from the camera to the cell's square
            float fx0 = (float)((iX + dx) << 12);
            float fy0 = (float)((iY + dy) << 12);
            float fdx = fx0 - apCameraPosition.x;
            if (apCameraPosition.x - (fx0 + 4096.0f) > fdx)
                fdx = apCameraPosition.x - (fx0 + 4096.0f);
            float fdy = fy0 - apCameraPosition.y;
            if (apCameraPosition.y - (fy0 + 4096.0f) > fdy)
                fdy = apCameraPosition.y - (fy0 + 4096.0f);
            fdx = fdx > 0.0f ? fdx : 0.0f;
            fdy = fdy > 0.0f ? fdy : 0.0f;
            float fDist = sqrtf(fdx * fdx + fdy * fdy);
            if (fDist >= afEnd)
                continue;
            CellDist kEntry = {fDist, pcell};
            kCells.push_back(kEntry);
        }
    }
    std::sort(kCells.begin(), kCells.end(), [](const CellDist& a, const CellDist& b) { return a.fDist < b.fDist; });
    std::vector<unsigned long long> kNow;
    kNow.reserve(kCells.size());
    for (size_t i = 0; i < kCells.size(); i++)
    {
        TESObjectCELL* pcell = kCells[i].pCell;
        UpdateGrassForCell(pcell, pGrassNode, apCameraPosition, apCameraDirection, afStart, afEnd, afUpdateAngle);
        kNow.push_back(GrassCellKey(pcell->GetDataX(), pcell->GetDataY()));
    }
    for (size_t i = 0; i < s_kGrassCells.size(); i++)
    {
        if (std::find(kNow.begin(), kNow.end(), s_kGrassCells[i]) == kNow.end())
            TallGrassShaderProperty::RemoveFromCell((SInt32)(s_kGrassCells[i] >> 32), (SInt32)(UInt32)s_kGrassCells[i]);
    }
    s_kGrassCells.swap(kNow);
}
#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004EBDA0 XB1.2.1 0x8222C780 PC1.2 0x004EBD70 PC1.1 0x004E1950 PC1.0 0x004E1B80 XB1.0 ?.
void TESTerrainLODManager::UpdateGrass(NiPoint3 apCameraPosition, NiPoint3 apCameraDirection, float afUpdateAngle)
{
    TESObjectCELL* pInterior = tes->GetInterior();
    if (!pInterior && bDrawShaderGrass.uValue.b && bUpdateShaderGrass)
    {
        if (!TESTerrainLODManager::bGrassInitialized)
            InitGrass();
        float fEnd = fGrassEndDistance.uValue.f;
        TallGrassShaderProperty::bPointLighting = bGrassPointLighting.uValue.b;
        float fStart = fGrassStartFadeDistance.uValue.f;
        if (!(fEnd <= 0.0f))
        {
            if (!TESTerrainLODManager::pGrassNode)
            {
                ShadowSceneNode* pbasenode = BSShaderManager::GetShadowSceneNode(0);
                TESTerrainLODManager::pGrassNode = (NiNode*)pbasenode->GetObjectByName("Grass");
                if (!TESTerrainLODManager::pGrassNode)
                {
                    TESTerrainLODManager::pGrassNode = new NiNode(0);
                    TESTerrainLODManager::pGrassNode->SetName("Grass");
                    pbasenode->AttachChild(TESTerrainLODManager::pGrassNode, false);
                }
            }
#ifdef VIBLIVION
            bool bFarGrass = FarGrassWanted();
            if (bFarGrass != s_bFarGrass)
                ResetFarGrass();   // grass is rebuilt by the other placement
            s_bFarGrass = bFarGrass;
            s_bGrassPending = false;
            if (bFarGrass)
                UpdateFarGrass(apCameraPosition, apCameraDirection, fStart, fEnd, afUpdateAngle);
            else
            {
#endif
            TallGrassShaderProperty::SetFadeParameters(0.0f, 0.0f, fStart, fEnd);
            SInt32 iY;
            SInt32 iX;
            SInt32 iXMinus;
            SInt32 iYMinus;
            SInt32 iXPlus;
            float fX;
            float fY;
#if OBLIVION_VERSION < OBLIVION_1_2_0214
            iX = (SInt32)(apCameraPosition.x * 0.000244140625f);
            iY = (SInt32)(apCameraPosition.y * 0.000244140625f);
#else
            iX = (SInt32)(apCameraPosition.x * 0.000244140625);
            iY = (SInt32)(apCameraPosition.y * 0.000244140625);
#endif
            if (apCameraPosition.x < 0.0f)
                iX--;
            if (apCameraPosition.y < 0.0f)
                iY--;
            TESObjectCELL* pcell = tes->GetGridCellCell(iX, iY);
            TESTerrainLODManager::UpdateGrassForCell(pcell, TESTerrainLODManager::pGrassNode, apCameraPosition, apCameraDirection, fStart, fEnd, afUpdateAngle);
            fX = apCameraPosition.x - (iX << 12);
            fY = apCameraPosition.y - (iY << 12);
            iXMinus = iX - 1;
            pcell = tes->GetGridCellCell(iXMinus, iY);
            if (pcell)
            {
                if (fX - fEnd < 0.0)
                    TESTerrainLODManager::UpdateGrassForCell(pcell, TESTerrainLODManager::pGrassNode, apCameraPosition, apCameraDirection, fStart, fEnd, afUpdateAngle);
                else
                    TallGrassShaderProperty::RemoveFromCell(pcell->GetDataX(), pcell->GetDataY());
            }
            iXPlus = iX + 1;
            pcell = tes->GetGridCellCell(iXPlus, iY);
            if (pcell)
            {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                if (fX + fEnd > 4096.0f)
#else
                if (fX + fEnd > 4096.0)
#endif
                    TESTerrainLODManager::UpdateGrassForCell(pcell, TESTerrainLODManager::pGrassNode, apCameraPosition, apCameraDirection, fStart, fEnd, afUpdateAngle);
                else
                    TallGrassShaderProperty::RemoveFromCell(pcell->GetDataX(), pcell->GetDataY());
            }
            iYMinus = iY - 1;
            pcell = tes->GetGridCellCell(iX, iYMinus);
            if (pcell)
            {
                if (fY - fEnd < 0.0)
                    TESTerrainLODManager::UpdateGrassForCell(pcell, TESTerrainLODManager::pGrassNode, apCameraPosition, apCameraDirection, fStart, fEnd, afUpdateAngle);
                else
                    TallGrassShaderProperty::RemoveFromCell(pcell->GetDataX(), pcell->GetDataY());
            }
            iY++;
            pcell = tes->GetGridCellCell(iX, iY);
            if (pcell)
            {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                if (fY + fEnd > 4096.0f)
#else
                if (fY + fEnd > 4096.0)
#endif
                    TESTerrainLODManager::UpdateGrassForCell(pcell, TESTerrainLODManager::pGrassNode, apCameraPosition, apCameraDirection, fStart, fEnd, afUpdateAngle);
                else
                    TallGrassShaderProperty::RemoveFromCell(pcell->GetDataX(), pcell->GetDataY());
            }
            pcell = tes->GetGridCellCell(iXMinus, iYMinus);
            if (pcell)
            {
                if (fX - fEnd < 0.0 && fY - fEnd < 0.0)
                    TESTerrainLODManager::UpdateGrassForCell(pcell, TESTerrainLODManager::pGrassNode, apCameraPosition, apCameraDirection, fStart, fEnd, afUpdateAngle);
                else
                    TallGrassShaderProperty::RemoveFromCell(pcell->GetDataX(), pcell->GetDataY());
            }
            pcell = tes->GetGridCellCell(iXMinus, iY);
            if (pcell)
            {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                if (fX - fEnd < 0.0 && fY + fEnd > 4096.0f)
#else
                if (fX - fEnd < 0.0 && fY + fEnd > 4096.0)
#endif
                    TESTerrainLODManager::UpdateGrassForCell(pcell, TESTerrainLODManager::pGrassNode, apCameraPosition, apCameraDirection, fStart, fEnd, afUpdateAngle);
                else
                    TallGrassShaderProperty::RemoveFromCell(pcell->GetDataX(), pcell->GetDataY());
            }
            pcell = tes->GetGridCellCell(iXPlus, iYMinus);
            if (pcell)
            {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                if (fX + fEnd > 4096.0f && fY - fEnd < 0.0)
#else
                if (fX + fEnd > 4096.0 && fY - fEnd < 0.0)
#endif
                    TESTerrainLODManager::UpdateGrassForCell(pcell, TESTerrainLODManager::pGrassNode, apCameraPosition, apCameraDirection, fStart, fEnd, afUpdateAngle);
                else
                    TallGrassShaderProperty::RemoveFromCell(pcell->GetDataX(), pcell->GetDataY());
            }
            pcell = tes->GetGridCellCell(iXPlus, iY);
            if (pcell)
            {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
                if (fX + fEnd > 4096.0f && fY + fEnd > 4096.0f)
#else
                if (fX + fEnd > 4096.0 && fY + fEnd > 4096.0)
#endif
                    TESTerrainLODManager::UpdateGrassForCell(pcell, TESTerrainLODManager::pGrassNode, apCameraPosition, apCameraDirection, fStart, fEnd, afUpdateAngle);
                else
                    TallGrassShaderProperty::RemoveFromCell(pcell->GetDataX(), pcell->GetDataY());
            }
#ifdef VIBLIVION
            }
#endif
            if (bGrassPointLighting.uValue.b)
            {
                bool bdidLock = false;
                if (ShadowSceneNode::bEnableSSNCrit)
                {
                    ShadowSceneNode::SSNCrit.Lock();
                    bdidLock = true;
                }
                BSShaderManager::GetShadowSceneNode(0)->UpdateQueuedObjectLightingList(TESTerrainLODManager::pGrassNode, 0);
                if (bdidLock)
                    ShadowSceneNode::SSNCrit.Unlock();
            }
            if (TESTerrainLODManager::pGrassNode)
            {
                TESTerrainLODManager::pGrassNode->Update(0.0f, false);
                TESTerrainLODManager::pGrassNode->UpdateProperties();
            }
        }
    }
}

// Places the grass of one land entry around a vertex: the density grid of the entry is sampled over the
// evaluation area, and each sample that passes the random density test, the water test and the slope test is
// snapped to the ground and added with its ground shade; the placed blades are handed to the grass pool.
// Name src: EXE. Args src: OR PDB.
// FUNCTION PC1.2.1 0x004EA8A0 XB1.2.1 0x8222D5A8 PC1.2 0x004EA870 PC1.1 0x004E0120 PC1.0 0x004E0340 XB1.0 ?.
void TESTerrainLODManager::CreateGrass(SInt32 aiCellx, SInt32 aiCelly, SInt32 aiBlock, TESObjectLAND* apLand, long aiSeed, const NiPoint3& aCoord,
    NiNode* apGrassNode, NiPoint3 apPosition, TallGrassShaderProperty::GrassParam* apGrassParam, float* apfDensity, float fFadeRange, float fMaxRange,
    UInt16 iHeightLimit, TESGrass::GRASS_WATER_STATE iWaterState, float afCellWaterHeight, UInt8 aiMinSlope, UInt8 aiMaxSlope)
{
    NiPointer<NiNode> block;
    float fminSlope = cos((float)(aiMinSlope * 0.01745329238474369f));
    float fmaxSlope = cos((float)(aiMaxSlope * 0.01745329238474369f));
#if OBLIVION_VERSION < OBLIVION_1_1_425
    BS_ASSERT_MSG(apLand, "TESTerrainLODManager::CreateGrass - NULL land", "C:\\Projects\\tes4\\TES Shared\\TESTerrainLODManager.cpp", 1263);
#else
    if (!apLand)
        BSShaderManagerAssert("TESTerrainLODManager::CreateGrass - NULL land", "..\\TES Shared\\TESTerrainLODManager.cpp",
            0x523);
#endif
    if (!apLand->IsLoaded())
    {
#ifdef VIBLIVION
        s_bGrassBuildIncomplete = true;
#endif
        return;
    }
    SInt32 iEval = TESObjectLAND::GetGrassEvalSize() << 8;
    float fEval = (float)iEval;
    UInt16 usCount = (UInt16)(SInt32)(fEval / apGrassParam->fPositionRange);
    SInt32 iMax = iEval / iMinGrassSize.uValue.i;
    if (usCount > iMax)
    {
        float fScale = (float)iMax / usCount;
        for (SInt32 i = 0; 9 > i; i++)
            apfDensity[i] /= fScale;
        usCount = (UInt16)iMax;
    }
    UInt32 uiPlaced = 0;
    float fDensityStep = 3.0 / usCount;
    float fStep = fEval / usCount;
    NiPoint3 pnewpos;
    pnewpos.z = aCoord.z;
    for (SInt32 i = 0; i < usCount; i++)
    {
        float fI = (float)i;
        for (SInt32 j = 0; j < usCount; j++)
        {
            pnewpos.x = aCoord.x + fI * fStep;
            float fJ = (float)j;
            pnewpos.y = fJ * fStep + aCoord.y;
            float fdensy = fJ * fDensityStep;
            float fdensx = fI * fDensityStep;
            SInt32 idensx = FastFloatToInt(fdensx);
            SInt32 idensy = FastFloatToInt(fdensy);
            fdensx = fdensx - idensx;
            fdensy = fdensy - idensy;
            float fW00 = apfDensity[idensx + idensy * 3];
            float fW10;
            float fW11;
            if (fdensx > 0.01)
            {
                fW10 = idensx < 2 ? apfDensity[(idensx + idensy * 3) + 1] : apfDensity[(idensx + idensy * 3)];
                fW11 = fdensy > 0.01 ? (idensy < 2 ? (idensx < 2 ? apfDensity[(idensx + idensy * 3) + 4] : apfDensity[(idensx + idensy * 3) + 3])
                                                : (idensx < 2 ? apfDensity[(idensx + idensy * 3) + 1] : apfDensity[(idensx + idensy * 3)]))
                                 : 0.0f;
            }
            else
                fW11 = fW10 = 0.0f;
            float fW01 = fdensy > 0.01 ? (idensy < 2 ? apfDensity[(idensx + idensy * 3) + 3] : apfDensity[(idensx + idensy * 3)]) : 0.0f;
            float fdens = (fW10 * fdensx + fW00 * (1.0f - fdensx)) * (1.0f - fdensy) + ((1.0f - fdensx) * fW01 + fdensx * fW11) * fdensy;
#ifdef VIBLIVION
            UInt32 uiChance = fdens * s_fGrassDensityScale * 32768.0f;   // the scale stays 1 unless far grass is on
            float fheight = 0.0f;
            if (s_bFarGrass)
            {
                // Hashed, not random: a block rebuilt at another density keeps a subset of its blades.
                UInt32 uiSample = ((UInt32)i << 16) | (UInt32)j;
                if (!uiChance || (SInt32)(GrassHash((UInt32)aiSeed, apGrassParam->iGrassID, uiSample) & 0x7FFF) >= (SInt32)uiChance)
                    continue;
                pnewpos.x += GrassHashNeg1To1((UInt32)aiSeed, apGrassParam->iGrassID ^ 0x5bd1e995u, uiSample) * apGrassParam->fPositionRange;
                pnewpos.y += GrassHashNeg1To1((UInt32)aiSeed, apGrassParam->iGrassID ^ 0x1b873593u, uiSample) * apGrassParam->fPositionRange;
            }
            else
            {
                if (!uiChance || RandomInt(0x7FFF) >= (SInt32)uiChance)
                    continue;
                pnewpos.x += RandomFloatNeg1To1() * apGrassParam->fPositionRange;
                pnewpos.y += RandomFloatNeg1To1() * apGrassParam->fPositionRange;
            }
#else
            UInt32 uiChance = fdens * 32768.0f;
            if (!uiChance || RandomInt(0x7FFF) >= (SInt32)uiChance)
                continue;
            float fheight = 0.0f;
            pnewpos.x += RandomFloatNeg1To1() * apGrassParam->fPositionRange;
            pnewpos.y += RandomFloatNeg1To1() * apGrassParam->fPositionRange;
#endif
            pnewpos.x = FloatFloor(pnewpos.x);
            pnewpos.y = FloatFloor(pnewpos.y);
            pnewpos.z = 0.0f;
            COORD_DATA aCoordData;
            bool bthisCell = apLand->GetCoordData(&aCoordData, pnewpos, false);
            tes->GetLandHeight(pnewpos, fheight);
            switch (iWaterState)
            {
            case TESGrass::GWS_ABOVE_ONLY_ATLEAST:
                if (afCellWaterHeight - iHeightLimit > fheight)
                    continue;
                break;
            case TESGrass::GWS_ABOVE_ONLY_ATMOST:
                if (afCellWaterHeight > fheight || afCellWaterHeight + iHeightLimit < fheight)
                    continue;
                break;
            case TESGrass::GWS_BELOW_ONLY_ATLEAST:
                if (afCellWaterHeight - iHeightLimit < fheight)
                    continue;
                break;
            case TESGrass::GWS_BELOW_ONLY_ATMOST:
                if (afCellWaterHeight < fheight || afCellWaterHeight - iHeightLimit > fheight)
                    continue;
                break;
            case TESGrass::GWS_BOTH_ATLEAST:
                if (afCellWaterHeight + iHeightLimit > fheight && afCellWaterHeight - iHeightLimit < fheight)
                    continue;
                break;
            case TESGrass::GWS_BOTH_ATMOST:
                if (afCellWaterHeight + iHeightLimit < fheight || afCellWaterHeight - iHeightLimit > fheight)
                    continue;
                break;
            }
            pnewpos.z = FloatFloor(fheight);
            NiPoint3 plandnormal;
            NiPoint3 pfacenormal;
            if (bthisCell)
                apLand->GetLandNormal(aCoordData, plandnormal, pfacenormal);
            else
                tes->GetLandNormal(pnewpos, plandnormal, pfacenormal);
            if (apGrassParam->bFitToSlope && apGrassParam->bVertexLighting)
                plandnormal = pfacenormal;
            else if (apGrassParam->bFitToSlope && !apGrassParam->bVertexLighting)
            {
                plandnormal = pfacenormal + plandnormal;
                plandnormal.Unitize();
            }
            if (plandnormal.z < fmaxSlope || fminSlope < plandnormal.z)
                continue;
            plandnormal.x = plandnormal.x * 0.5f + 0.5f;
            if (plandnormal.x >= 0.97f)
                plandnormal.x = 0.97f;
            plandnormal.y = plandnormal.y * 0.5f + 0.5f;
            if (plandnormal.y >= 0.97f)
                plandnormal.y = 0.97f;
            plandnormal.z = plandnormal.z * 0.5f + 0.5f;
            if (plandnormal.z >= 0.97f)
                plandnormal.z = 0.97f;
            pnewpos.x += plandnormal.x;
            pnewpos.y += plandnormal.y;
            pnewpos.z += plandnormal.z;
            NiColorA kcol;
            kcol.r = kcol.g = kcol.b = kcol.a = 0.0f;
            if (bthisCell)
                apLand->GetLandColor(aCoordData, kcol);
            else
                tes->GetLandColor(pnewpos, kcol);
            float flum = kcol.r * 0.31 + kcol.g * 0.37 + kcol.b * 0.32;
            UInt16 usIndex = (UInt16)uiPlaced;
            TESTerrainLODManager::pLowpositions[usIndex] = pnewpos;
            TESTerrainLODManager::pLowcolors[usIndex] = flum;
            uiPlaced++;
        }
    }
    if ((UInt16)uiPlaced > 0)
    {
        TallGrassShaderProperty::AddGrass(aiSeed, aiCellx, aiCelly, apGrassNode, apGrassParam, TESTerrainLODManager::pLowpositions,
            TESTerrainLODManager::pLowcolors, (UInt16)uiPlaced);
#ifdef VIBLIVION
        if (!TallGrassShaderProperty::ContainsChunk(apGrassParam->iGrassID, aiSeed))
            s_bGrassBuildIncomplete = true;   // its model is still loading
#endif
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
SInt32 TESObjectLAND::GetGrassEvalSize()
{
    return iGrassEvalSize;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESTerrainLODQuadRoot::SetXCoord(SInt16 aXCoord)
{
    sXcoord = aXCoord;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void TESTerrainLODQuadRoot::SetYCoord(SInt16 aYCoord)
{
    sYcoord = aYCoord;
}
