// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/DistantLODLoader.cpp).
#include "BSHavok/bhkBlendController.h"
#include "TESShared/PluginAssetID.h"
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
#include "BSShared/BSArchive.h"
#include "BSShared/BSCullingProcess.h"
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
#include "Gamebryo2.0/CORELIBS/NiMain/NiObjectNET.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPixelFormat.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPointLight.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinData.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSkinInstance.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiSourceTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiStencilProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexture.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTexturingProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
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
#include "TESShared/BirthSigns.h"
#include "TESShared/BSAnimGroupSequence.h"
#include "TESShared/BSFadeNode.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/BSTaskManager.h"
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
#include "TESShared/FileIO/BSFileLoader.h"
#include "TESShared/GridCell.h"
#include "TESShared/GridDistant.h"
#include "TESShared/Havok/CellMopp.h"
#include "TESShared/Havok/HavokError.h"
#include "TESShared/Havok/SpecificItemCollector.h"
#include "TESShared/Havok/TESArrowTargetListener.h"
#include "TESShared/Havok/TESTrapListener.h"
#include "TESShared/Havok/TESWaterListener.h"
#include "TESShared/IOManager.h"
#include "TESShared/Magic/AlchemyItem.h"
#include "TESShared/Magic/EffectItem.h"
#include "TESShared/Magic/EffectItemList.h"
#include "TESShared/Magic/EffectSetting.h"
#include "TESShared/Magic/EnchantmentItem.h"
#include "TESShared/Magic/MagicItem.h"
#include "TESShared/Magic/SpellItem.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/NiTreeCtrl.h"
#include "TESShared/RegionSystem/TESRegion.h"
#include "TESShared/RegionSystem/TESRegionDataLandscape.h"
#include "TESShared/RegionSystem/TESRegionList.h"
#include "TESShared/TESScriptCompiler.h"
#include "TESShared/Settings/Setting.h"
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
#include "TESShared/TESClass.h"
#include "TESShared/TESClimate.h"
#include "TESShared/TESCombatStyle.h"
#include "TESShared/TESConnectedPoint.h"
#include "TESShared/TESContainer.h"
#include "TESShared/TESDataHandler.h"
#include "TESShared/TESEffectShader.h"
#include "TESShared/TESEyes.h"
#include "TESShared/TESFaction.h"
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"
#include "TESShared/TESHair.h"
#include "TESShared/TESIcon.h"
#include "TESShared/TESIdleForm.h"
#include "TESShared/TESLand.h"
#include "TESShared/TESLandTexture.h"
#include "TESShared/TESLeveledList.h"
#include "TESShared/TESLight.h"
#include "TESShared/TESLoadScreen.h"
#include "TESShared/TESModel.h"
#include "TESShared/TESNPC.h"
#include "TESShared/TESObject.h"
#include "TESShared/TESObjectANIO.h"
#include "TESShared/TESObjectAPPA.h"
#include "TESShared/TESObjectARMO.h"
#include "TESShared/TESObjectCELL.h"
#include "TESShared/TESObjectCLOT.h"
#include "TESShared/TESObjectREFR.h"
#include "TESShared/TESObjectSTAT.h"
#include "TESShared/TESObjectTREE.h"
#include "TESShared/TESObjectWEAP.h"
#include "TESShared/TESPathGrid.h"
#include "TESShared/TESQuest.h"
#include "TESShared/TESQuestTarget.h"
#include "TESShared/TESRace.h"
#include "TESShared/TESSaveLoadGame.h"
#include "TESShared/TESScript.h"
#include "TESShared/TESSound.h"
#include "TESShared/TESTerrainLODQuad.h"
#include "TESShared/TESTopic.h"
#include "TESShared/TESTopicInfo.h"
#include "TESShared/TESWater.h"
#include "TESShared/TESWaterForm.h"
#include "TESShared/TESWeather.h"
#include "TESShared/TESWorldSpace.h"
#include "TESShared/ThreadSafeStructures.h"
#include "Types.h"
#include <vector>
#include <windows.h>
#include <xmmintrin.h>

// GLOBAL PC1.2.1 0x00A430CC XB1.2.1 0x820BD5DC PC1.2 0x00A431DC PC1.1 0x00A326C0 PC1.0 0x00A21998 XB1.0 ?. Name src: inferred
extern const float g_fShadowLightAngle = 90.0f;
extern SettingT<INISettingCollection> bExternalLODDataFiles;

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// ---- 1.0/1.1: single-task IOInterface loader (pre-1.2 IO system) ----
// Sleeps (abReal) or advances the fake clock by the time. Name src: inferred
void SleepOrAdvanceClock(UInt32 auiMilliseconds, bool abReal);
// Updates the loading menu. Name src: inferred
void UpdateLoadingMenu(UInt32 auiFlags);

// 1.0/1.1 thread singleton. Declared so the pre-1.2 caller compiles; not linked. Name src: inferred
// Type location src: inferred.
class FaceGenTaskManager
{
public:
    static FaceGenTaskManager* Get();
    // Whether the thread is busy.
    UInt32 IsBusy(bool abLock);
};

// Left edge of the debug text.
// GLOBAL PC1.2.1 0x00B02E24 XB1.2.1 ? PC1.2 0x00B02E24 PC1.1 0x00AEACF8 PC1.0 0x00AD53E8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;

// Guards the queued cell maps and the current cell.
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AF2F00 PC1.0 0x00ADAE00 XB1.0 ?. Name src: inferred
static IOLock kDistantLODLoaderLock;

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B3990 PC1.0 0x004B3AD0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B39B0 PC1.0 0x004B3AF0 XB1.0 ?.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B39E0 PC1.0 0x004B3B20 XB1.0 ?.
// FUNCTION PC1.2.1 F0x004BCC00 XB1.2.1 F0x821F1CE0 PC1.2 F0x004BC920 PC1.1 0x004B3A00 PC1.0 0x004B3B40 XB1.0 ?.

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B3A30 PC1.0 0x004B3B70 XB1.0 ?.
DistantLODLoaderTask::DistantLODLoaderTask(IOInterface<DISTANT_LOD_DATA*>* apOwner)
{
    pOwner = apOwner;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B3A80 PC1.0 0x004B3BC0 XB1.0 ? DistantLODLoaderTask::`scalar deleting destructor'.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004B3AA0 PC1.0 F0x004B3BE0 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void DistantLODLoader::LoadCellLODData(DISTANT_LOD_DATA* apData)
{
    apData->pWorld->LoadDistant3DForCell(apData->iX, apData->iY, &apData->DataMap, apData->iWhatToLoad);
    apData->bDone = true;
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004B3AF0 PC1.0 F0x004B3C30 XB1.0 ?.
void DistantLODLoaderTask::Run()
{
    if (pOwner)
    {
        DISTANT_LOD_DATA* pCellData = pData;
        if (pCellData)
            ((DistantLODLoader*)pOwner)->LoadCellLODData(pCellData);
    }
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B3B20 PC1.0 0x004B3C60 XB1.0 ?.

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004B3B60 PC1.0 F0x004B3CA0 XB1.0 ?.
bool DistantLODLoader::CellIsQueued(SInt32 aiX, SInt32 aiY)
{
    bool bFound = false;
    UInt32 uiKey = TESWorldSpace::GetKeyForCellCoord(aiX, aiY);
    DISTANT_LOD_DATA* pData = 0;
    kDistantLODLoaderLock.Lock();
    for (SInt32 i = 0; i < 3; i++)
    {
        if (QueuedCellMap[i].GetAt(uiKey, pData) && pData)
        {
            bFound = true;
            break;
        }
    }
    kDistantLODLoaderLock.Unlock();
    return bFound;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B3BE0 PC1.0 0x004B3D20 XB1.0 ?.
void DistantLODLoader::RemoveCell(DISTANT_LOD_DATA* apCellData)
{
    if (!apCellData)
        return;
    UInt32 uiKey = TESWorldSpace::GetKeyForCellCoord(apCellData->iX, apCellData->iY);
    for (SInt32 i = 0; i < 3; i++)
        QueuedCellMap[i].RemoveAt(uiKey);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004B3C30 PC1.0 F0x004B3D70 XB1.0 ?.
void DistantLODLoader::DisplayBackgroundDistantLODLoadDebugText(SInt32 aiLineHeight, SInt32* apX, SInt32* apY)
{
    kDistantLODLoaderLock.Lock();
    SInt32 iX = *apX;
    SInt32 iY = *apY;
    char acBuffer[400];
    sprintf(acBuffer, "High LOD to load: %d", QueuedCellMap[0].GetCount());
    Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
    iY += aiLineHeight;
    sprintf(acBuffer, "Mid LOD to load: %d", QueuedCellMap[1].GetCount());
    Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
    iY += aiLineHeight;
    sprintf(acBuffer, "Low LOD to load: %d", QueuedCellMap[2].GetCount());
    Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
    iY += aiLineHeight;
    *apX = iX;
    *apY = iY;
    kDistantLODLoaderLock.Unlock();
}

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B3E20 PC1.0 0x004B3F60 XB1.0 ?.
template class NiTMapBase<NiTPointerAllocator<unsigned int>,unsigned int,DISTANT_LOD_DATA *>;

// Name & args src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B3E40 PC1.0 0x004B3F80 XB1.0 ?.
template class NiTPointerMap<unsigned int,DISTANT_LOD_DATA *>;

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B4080 PC1.0 0x004B41C0 XB1.0 ?.
void DistantLODLoader::StartNextTask()
{
    kDistantLODLoaderLock.Lock();
    if (!pCurrentCellData)
    {
        for (SInt32 i = 0; i < 3; i++)
        {
            NiTMapIterator kPos = QueuedCellMap[i].GetFirstPos();
            while (kPos && !pCurrentCellData)
            {
                UInt32 uiKey;
                QueuedCellMap[i].GetNext(kPos, uiKey, pCurrentCellData);
                if (!pCurrentCellData || !pCurrentCellData->spFullNode || !pCurrentCellData->spInstanceNode)
                {
                    QueuedCellMap[i].RemoveAt(uiKey);
                    kPos = QueuedCellMap[i].GetFirstPos();
                    pCurrentCellData = 0;
                }
            }
            if (pCurrentCellData)
                break;
        }
        if (pCurrentCellData)
        {
            Task* ptask = pTask;
            if (ptask)
            {
                ptask->pData = pCurrentCellData;
                BackgroundTaskManager::Get()->AddTask(ptask);
            }
        }
    }
    kDistantLODLoaderLock.Unlock();
}

template class NiTMap<unsigned int,DISTANT_LOD_DATA *>;
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B4240 PC1.0 F0x004B4380 XB1.0 ? NiTPointerMap<unsigned int,DISTANT_LOD_DATA *>::`scalar deleting destructor'.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B4490 PC1.0 0x004B45D0 XB1.0 ?.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004B44A0 PC1.0 F0x004B45E0 XB1.0 ?.
void DistantLODLoader::QueueCellLoad(TESWorldSpace* apWorld, SInt32 aiCellX, SInt32 aiCellY, NiNode* apInstanceNode, NiNode* apFullNode,
    DistantLODLoader::DISTANT_LOD_PRIORITY aePriority, GridDistant::LoadType aiWhatToLoad)
{
    if (!apWorld)
        return;
    if (CellIsQueued(aiCellX, aiCellY))
        return;
    kDistantLODLoaderLock.Lock();
    DISTANT_LOD_DATA* pcelldata = new DISTANT_LOD_DATA;
    pcelldata->pWorld = apWorld;
    pcelldata->iX = aiCellX;
    pcelldata->iY = aiCellY;
    pcelldata->spFullNode = apFullNode;
    pcelldata->spInstanceNode = apInstanceNode;
    pcelldata->bDone = false;
    pcelldata->iWhatToLoad = aiWhatToLoad;
    UInt32 ikey = TESWorldSpace::GetKeyForCellCoord(aiCellX, aiCellY);
    QueuedCellMap[aePriority].SetAt(ikey, pcelldata);
    FileFinder* pFinder = FileFinder::pFinder;
    if (!(pFinder && pFinder->pFileLoader && pFinder->pFileLoader->bRequestsEnabled) && !pCurrentCellData)
    {
        pCurrentCellData = pcelldata;
        Task* sptask = pTask;
        if (sptask)
        {
            sptask->pData = pcelldata;
            BackgroundTaskManager::Get()->AddTask(sptask);
        }
    }
    kDistantLODLoaderLock.Unlock();
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004B45C0 PC1.0 F0x004B4700 XB1.0 ?.
void DistantLODLoader::CancelCellLoad(SInt32 aiCellX, SInt32 aiCellY)
{
    kDistantLODLoaderLock.Lock();
    DISTANT_LOD_DATA* pData = 0;
    UInt32 ikey = TESWorldSpace::GetKeyForCellCoord(aiCellX, aiCellY);
    for (SInt32 i = 0; i < 3; i++)
    {
        if (QueuedCellMap[i].GetAt(ikey, pData) && pData)
        {
            if (pData == pCurrentCellData)
            {
                pCurrentCellData->spFullNode = 0;
                pCurrentCellData->spInstanceNode = 0;
            }
            else
            {
                QueuedCellMap[i].RemoveAt(ikey);
                delete pData;
            }
            break;
        }
    }
    kDistantLODLoaderLock.Unlock();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B46D0 PC1.0 0x004B4810 XB1.0 ?.
void DistantLODLoader::PostProcessFinishedTasks()
{
    kDistantLODLoaderLock.Lock();
    if (!pCurrentCellData)
        StartNextTask();
    if (pCurrentCellData)
    {
        SleepOrAdvanceClock(1, false);
        if ((!pTask || !pTask->PollFinished()) && !FaceGenTaskManager::Get()->IsBusy(false))
        {
            DISTANT_LOD_DATA* pData = pCurrentCellData;
            pCurrentCellData = 0;
            if (pTask)
                pTask->WaitAndComplete();
            RemoveCell(pData);
            if (pData->bDone)
                AttachLoadedCell(pData);
            delete pData;
            StartNextTask();
        }
    }
    kDistantLODLoaderLock.Unlock();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B4770 PC1.0 0x004B48B0 XB1.0 ?.
void DistantLODLoader::CancelCurrentTask()
{
    kDistantLODLoaderLock.Lock();
    if (pCurrentCellData)
    {
        while (pTask ? pTask->PollFinished() : false)
            SleepOrAdvanceClock(1, true);
        DISTANT_LOD_DATA* pData = pCurrentCellData;
        pCurrentCellData = 0;
        if (pTask)
            pTask->WaitAndComplete();
        RemoveCell(pData);
        if (pData->bDone)
            AttachLoadedCell(pData);
        delete pData;
    }
    kDistantLODLoaderLock.Unlock();
}

// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B47F0 PC1.0 0x004B4930 XB1.0 ?.
void DistantLODLoader::LoadAllQueuedCells()
{
    CancelCurrentTask();
    kDistantLODLoaderLock.Lock();
    for (SInt32 i = 0; i < 3; i++)
    {
        NiTMapIterator kPos = QueuedCellMap[i].GetFirstPos();
        while (kPos)
        {
            UpdateLoadingMenu(0);
            UInt32 uiKey;
            QueuedCellMap[i].GetNext(kPos, uiKey, pCurrentCellData);
            DISTANT_LOD_DATA* pData = pCurrentCellData;
            if (pData && pData->spFullNode && pData->spInstanceNode)
            {
                LoadCellLODData(pData);
                AttachLoadedCell(pCurrentCellData);
            }
            delete pCurrentCellData;
            pCurrentCellData = 0;
        }
        QueuedCellMap[i].RemoveAll();
    }
    kDistantLODLoaderLock.Unlock();
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004B4920 PC1.0 0x004B4A60 XB1.0 ?.
DistantLODLoader::DistantLODLoader() : pCurrentCellData(0)
{
    pTask = new DistantLODLoaderTask(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004B4A30 PC1.0 F0x004B4B70 XB1.0 ?.
void DistantLODLoader::ClearData()
{
    if (pCurrentCellData)
    {
        CancelCurrentTask();
        pCurrentCellData = 0;
    }
    for (SInt32 i = 0; i < 3; i++)
    {
        NiTMapIterator kPos = QueuedCellMap[i].GetFirstPos();
        while (kPos)
        {
            UInt32 uiKey;
            DISTANT_LOD_DATA* pData;
            QueuedCellMap[i].GetNext(kPos, uiKey, pData);
            delete pData;
        }
        QueuedCellMap[i].RemoveAll();
    }
}

// FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 F0x004B4B80 PC1.0 F0x004B4CC0 XB1.0 ?.
#endif
#if OBLIVION_VERSION >= OBLIVION_1_2_0214

// Name src: EXE.
// FUNCTION PC1.2.1 0x004BCC60 XB1.2.1 0x821F0DF0 PC1.2 0x004BC980 PC1.1 0x004B3AF0 PC1.0 0x004B3C30 XB1.0 -.
void DistantLODLoaderTask::Run()
{
    BSFile* pfile = nullptr;
    if (GetFileName() && *GetFileName())
    {
        pfile = GetFile(ARCHIVE_TYPE_INDEX_MESHES, ARCHIVE_TYPE_MESHES);
        if (!pfile) pfile = FileFinder::GetBSFile(GetFileName(), NiFile::READ_ONLY, 0x800);
    }
    DISTANT_LOD_DATA* pData = pDistantLODData;
    if (pData)
        pLoader->LoadCellLODData(pData, pfile);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
inline void DistantLODLoader::RemoveCell(SInt32 aiX, SInt32 aiY)
{
    UInt32 uiKey = TESWorldSpace::GetKeyForCellCoord(aiX, aiY);
    QueuedCellMap.RemoveAt(uiKey);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BCCB0 XB1.2.1 0x821F0F08 PC1.2 0x004BC9D0 PC1.1 - PC1.0 - XB1.0 -.
void DistantLODLoaderTask::Cancel(bool abFinished)
{
    QueuedFile::Cancel(abFinished);
    if (!abFinished)
    {
        pDistantLODData->spFullNode = 0;
        pDistantLODData->spInstanceNode = 0;
    }
    pLoader->RemoveCell(pDistantLODData->iX, pDistantLODData->iY);
}

#endif
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BCEF0 XB1.2.1 0x821F1770 PC1.2 0x004BCC10 PC1.1 0x004B3F30 PC1.0 0x004B4070 XB1.0 ?.
void DistantLODLoader::AttachLoadedCell(DISTANT_LOD_DATA* apCellData)
{
    if (!apCellData || !apCellData->bDone || !apCellData->spFullNode || !apCellData->spInstanceNode)
        return;
    UInt32 uiKey7B = DistantLODShaderProperty::CalcCellChunk((SInt16)apCellData->iX, (SInt16)apCellData->iY);
    UInt32 icellkey = TESWorldSpace::GetKeyForCellCoord((UInt16)apCellData->iX, (UInt16)apCellData->iY);
    NiTMapIterator iter = apCellData->DataMap.GetFirstPos();
    while (iter)
    {
        TESBoundObject* pbaseobj = 0;
        DISTANT_3D_DATA* pdata = 0;
        apCellData->DataMap.GetNext(iter, pbaseobj, pdata);
        if (pbaseobj && pdata && pdata->iCount)
            pbaseobj->CreateDistant3D((NiPoint3*)pdata->Locations.m_pBase, (NiPoint3*)pdata->Rotations.m_pBase,
                pdata->Colors.m_pBase, pdata->iCount, uiKey7B, icellkey,
                apCellData->spInstanceNode, apCellData->spFullNode);
        delete pdata;
    }
    apCellData->DataMap.RemoveAll();
    NiNode* pNode = apCellData->spFullNode;
    NiNode* pLODroot = GridDistantArray::spDistant3DNode;
    if (pNode->GetRefCount() > 2)
        pLODroot->AttachChild(pNode, true);
    pLODroot->Update(0.0f, true);
    pLODroot->UpdateProperties();
}
#if OBLIVION_VERSION >= OBLIVION_1_2_0214

typedef LockFreeMap<unsigned int, NiPointer<DistantLODLoaderTask > > LODMap;

// Loads the first live node of a bucket.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00435D50 XB1.2.1 ? PC1.2 F0x00642A00 PC1.1 - PC1.0 - XB1.0 -.
bool LODMap::LockFreeMapInterface::GetFirst(UInt32 aiBucket, unsigned int& arKey, NiPointer<DistantLODLoaderTask>& arData)
{
    bool bResult;
    for (;;)
    {
        pPrev = &pOwner->pBuckets[aiBucket];
        Current = *pPrev;
        *pReferencedNodes[1] = Current.GetPointer();
        MarkedPointer<HashListNode> UnmarkedCurrentTemp;
        UnmarkedCurrentTemp.pPointer = Current.GetPointer();
        UnmarkedCurrentTemp.SetMark(false);
        if (*pPrev != UnmarkedCurrentTemp)
            continue;
        if (!Current.GetPointer())
        {
            bResult = false;
            break;
        }
        pOwner->DeleteKey(arKey);
        arKey = pOwner->CopyKey(Current.GetPointer()->Key);
        arData = Current.GetPointer()->Data;
        bResult = true;
        if (!Current.GetPointer()->GetMark())
            break;
    }
    ClearReferencedNodes();
    return bResult;
}

// Loads the first live node after arKey in the bucket.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00642BF0 XB1.2.1 ? PC1.2 F0x0043C380 PC1.1 - PC1.0 - XB1.0 -.
bool LODMap::LockFreeMapInterface::GetNext(UInt32 aiBucket, unsigned int& arKey, NiPointer<DistantLODLoaderTask>& arData)
{
    bool bResult;
    for (;;)
    {
        if (Find(aiBucket, arKey))
        {
            if (!Next.GetPointer())
            {
                bResult = false;
                break;
            }
            if (Next.GetPointer()->pNext.GetMark())
                continue;
            pOwner->DeleteKey(arKey);
            arKey = pOwner->CopyKey(Next.GetPointer()->Key);
            arData = Next.GetPointer()->Data;
            bResult = true;
            if (!Next.GetPointer()->pNext.GetMark())
                break;
            arData = 0;
        }
        else
        {
            if (!Current.GetPointer())
            {
                bResult = false;
                break;
            }
            if (Current.GetPointer()->GetMark())
                continue;
            pOwner->DeleteKey(arKey);
            arKey = pOwner->CopyKey(Current.GetPointer()->Key);
            arData = Current.GetPointer()->Data;
            bResult = true;
            if (!Current.GetPointer()->pNext.GetMark())
                break;
            arData = 0;
        }
    }
    ClearReferencedNodes();
    return bResult;
}

// Steps the iterator to the next node, moving on to later buckets when abFirst is set.
// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00642D90 XB1.2.1 ? PC1.2 F0x0043D6D0 PC1.1 - PC1.0 - XB1.0 -.
bool LODMap::GetNext(LockFreeMapIterator& arIterator, unsigned int& arKey, NiPointer<DistantLODLoaderTask>& arData, bool abFirst)
{
    bool bResult;
    if (arIterator.cFlags & 2)
        return false;
    do
    {
        if (!(arIterator.cFlags & 1))
        {
            bResult = GetInterface()->GetFirst(arIterator.iBucket, arIterator.LastKey, arData);
            arIterator.cFlags |= 1;
        }
        else
        {
            bResult = GetInterface()->GetNext(arIterator.iBucket, arIterator.LastKey, arData);
        }
        if (!bResult)
        {
            if (++arIterator.iBucket >= iNumBuckets)
            {
                arIterator.cFlags |= 2;
                break;
            }
            if (abFirst == bResult)
                break;
            arIterator.cFlags &= ~1;
        }
    } while (!bResult);
    if (bResult)
        arKey = arIterator.LastKey;
    return bResult;
}


// FUNCTION PC1.2.1 0x004BD050 XB1.2.1 ? PC1.2 0x004BCD70 PC1.1 - PC1.0 - XB1.0 -.
LockFreeMap<unsigned int, NiPointer<DistantLODLoaderTask> >::LockFreeMap(UInt32 auiMaxThreads, UInt32 auiNumBuckets,
    UInt32 auiDeleteBatchSize)
{
    iCount = 0;
    iNumBuckets = auiNumBuckets;
    pBuckets = (MarkedPointer<HashListNode>*)new Bucket[auiNumBuckets];
    pReferencedNodes = (void**)new void*[auiMaxThreads * 3];
    iDeleteBatchSize = auiDeleteBatchSize;
    pInterfaceManager = new ThreadSpecificInterfaceManager(auiMaxThreads);
}

// FUNCTION PC1.2.1 0x004BCA90 XB1.2.1 ? PC1.2 0x004BC7D0 PC1.1 - PC1.0 - XB1.0 -.
DistantLODLoaderTask::DistantLODLoaderTask(IO_TASK_PRIORITY aePriority, DistantLODLoader* apLoader, DISTANT_LOD_DATA* apData)
    : QueuedFileEntry(aePriority)
{
    pLoader = apLoader;
    pDistantLODData = apData;
}

// FUNCTION PC1.2.1 0x004BCAC0 XB1.2.1 ? PC1.2 0x004BC800 PC1.1 - PC1.0 - XB1.0 -.
DistantLODLoaderTask::DistantLODLoaderTask(char* apFileName, IO_TASK_PRIORITY aePriority, DistantLODLoader* apLoader,
    DISTANT_LOD_DATA* apData)
    : QueuedFileEntry(aePriority)
{
    pLoader = apLoader;
    pDistantLODData = apData;
    SetFileName(apFileName);
    LookupFileEntry(ARCHIVE_TYPE_INDEX_MESHES, false);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
inline void DistantLODLoader::LoadCellLODData(DISTANT_LOD_DATA* apData, BSFile* apFile)
{
    SInt32 iY = apData->iY;
    SInt32 iX = apData->iX;
    apData->pWorld->LoadDistant3DForCell(iX, iY, &apData->DataMap, apData->iWhatToLoad, apFile);
    apData->bDone = true;
}

// FUNCTION PC1.2.1 0x004BD8A0 XB1.2.1 0x821F0D58 PC1.2 0x004BD5E0 PC1.1 0x004B5440 PC1.0 0x004B5580 XB1.0 -.

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BCB40 XB1.2.1 0x821F0F98 PC1.2 0x004BC880 PC1.1 - PC1.0 - XB1.0 -.
bool DistantLODLoaderTask::GetDescription(char* apDescription)
{
    sprintf(apDescription, "DistantLODLoaderTask for cell ( %i, %i )", pDistantLODData->iX, pDistantLODData->iY);
    return true;
}

// Whether the distant LOD files are loose files.
// GLOBAL PC1.2.1 0x00B09DB0 XB1.2.1 0x82A7123C PC1.2 0x00B09DB0 PC1.1 0x00AF3D10 PC1.0 0x00ADB800 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> bExternalLODDataFiles;

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BCD50 XB1.2.1 0x821F0FD8 PC1.2 0x004BCA70 PC1.1 - PC1.0 - XB1.0 -.
UInt8 DistantLODLoaderTask::GetFileIndex()
{
    return bExternalLODDataFiles.uValue.b ? 1 : 2;
}

#endif
// GLOBAL PC1.2.1 0x00B35B8C XB1.2.1 0x82AF13FC PC1.2 0x00B35B8C PC1.1 0x00AF2E80 PC1.0 0x00ADAD80 XB1.0 ?. Name src: OR PDB
DistantLODLoader* pDistantLODLoader;
#if OBLIVION_VERSION >= OBLIVION_1_2_0214

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BD1F0 XB1.2.1 0x821F0E88 PC1.2 0x004BCE90 PC1.1 - PC1.0 - XB1.0 -.
void DistantLODLoaderTask::PostProcess()
{
    if (!GetTaskCanceled())
    {
        pLoader->AttachLoadedCell(pDistantLODData);
        pLoader->RemoveCell(pDistantLODData->iX, pDistantLODData->iY);
    }
}

#endif
// FUNCTION PC1.2.1 0x004BCD70 XB1.2.1 ? PC1.2 0x004BCA90 PC1.1 0x004B3DB0 PC1.0 0x004B3EF0 XB1.0 ?.
template <>
NiTPointerMap<TESBoundObject*, DISTANT_3D_DATA*>::~NiTPointerMap()
{
    this->RemoveAll();
}
#if OBLIVION_VERSION >= OBLIVION_1_2_0214

// FUNCTION PC1.2.1 0x004BD6E0 XB1.2.1 ? PC1.2 0x004BD4D0 PC1.1 0x004B3AA0 PC1.0 0x004B3BE0 XB1.0 -.
DistantLODLoaderTask::~DistantLODLoaderTask()
{
    delete pDistantLODData;
}

#endif
// FUNCTION PC1.2.1 0x004BCE00 XB1.2.1 ? PC1.2 0x004BCB20 PC1.1 0x004B4260 PC1.0 0x004B43A0 XB1.0 ?.
DISTANT_LOD_DATA::DISTANT_LOD_DATA()
{
    bDone = false;
    iX = 0;
    iY = 0;
    pWorld = 0;
    spFullNode = 0;
    spInstanceNode = 0;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
DISTANT_3D_DATA::~DISTANT_3D_DATA()
{
}

// FUNCTION PC1.2.1 0x004BD230 XB1.2.1 0x821F0FF8 PC1.2 0x004BCED0 PC1.1 0x004B4340 PC1.0 0x004B4480 XB1.0 ?.
DISTANT_LOD_DATA::~DISTANT_LOD_DATA()
{
    NiTMapIterator iter = DataMap.GetFirstPos();
    while (iter)
    {
        TESBoundObject* pKey;
        DISTANT_3D_DATA* pdata = 0;
        DataMap.GetNext(iter, pKey, pdata);
        delete pdata;
    }
    DataMap.RemoveAll();
}

// FUNCTION PC1.2.1 0x004CC7C0 XB1.2.1 0x8220FEE0 PC1.2 0x004CC7E0 PC1.1 0x004C5070 PC1.0 0x004C5110 XB1.0 ?.
DISTANT_3D_DATA::DISTANT_3D_DATA()
{
}

// Creates pDistantLODLoader on first use.
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BDCD0 XB1.2.1 0x821F1160 PC1.2 0x004BD9D0 PC1.1 0x004B49C0 PC1.0 0x004B4B00 XB1.0 ?.
void DistantLODLoader::Initialize()
{
    if (!pDistantLODLoader)
        pDistantLODLoader = new DistantLODLoader;
}

// FUNCTION PC1.2.1 0x004BDC50 XB1.2.1 0x821F1B98 PC1.2 0x004BD950 PC1.1 0x004B4B00 PC1.0 0x004B4C40 XB1.0 ?.
DistantLODLoader::~DistantLODLoader()
{
    ClearData();
}
#if OBLIVION_VERSION >= OBLIVION_1_2_0214

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BD8C0 XB1.2.1 0x821F1248 PC1.2 0x004BD600 PC1.1 0x004B4A30 PC1.0 0x004B4B70 XB1.0 -.
void DistantLODLoader::ClearData()
{
    LockFreeMap<unsigned int, NiPointer<DistantLODLoaderTask> >::LockFreeMapIterator iterator;
    do
    {
        unsigned int uiKey = 0;
        NiPointer<DistantLODLoaderTask> sptask = 0;
        if (QueuedCellMap.GetNext(iterator, uiKey, sptask, true))
            ((IOManager*)pIOManager)->CancelTask(sptask);
    } while (!(iterator.cFlags & 2));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BDE80 XB1.2.1 ? PC1.2 0x004BDB80 PC1.1 0x004B3B60 PC1.0 0x004B3CA0 XB1.0 -.
bool DistantLODLoader::CellIsQueued(SInt32 aiX, SInt32 aiY)
{
    UInt32 uiKey = TESWorldSpace::GetKeyForCellCoord(aiX, aiY);
    NiPointer<DistantLODLoaderTask> spTask;
    bool bFound = QueuedCellMap.GetAt(uiKey, spTask);
    return bFound;
}

#endif
// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BD980 XB1.2.1 ? PC1.2 0x004BD6C0 PC1.1 0x004B4AF0 PC1.0 0x004B4C30 XB1.0 ?.
void DistantLODLoader::CancelAllCellLoads()
{
    ClearData();
}
#if OBLIVION_VERSION >= OBLIVION_1_2_0214

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BD380 XB1.2.1 0x821F1248 PC1.2 0x004BD020 PC1.1 0x004B45C0 PC1.0 0x004B4700 XB1.0 -.
void DistantLODLoader::CancelCellLoad(SInt32 aiCellX, SInt32 aiCellY)
{
    UInt32 ikey = TESWorldSpace::GetKeyForCellCoord(aiCellX, aiCellY);
    NiPointer<DistantLODLoaderTask> sptask;
    if (QueuedCellMap.GetAt(ikey, sptask))
        ((IOManager*)pIOManager)->CancelTask(sptask);
}

// Left edge of the debug text.
// GLOBAL PC1.2.1 0x00B02E24 XB1.2.1 ? PC1.2 0x00B02E24 PC1.1 0x00AEACF8 PC1.0 0x00AD53E8 XB1.0 ?. Name src: OR PDB
extern SettingT<INISettingCollection> iDebugTextLeftRightOffset;

// LOD levels counted by the debug text.
// GLOBAL PC1.2.1 0x00A45A58 XB1.2.1 ? PC1.2 0x00A45B68 PC1.1 - PC1.0 - XB1.0 ?. Name src: OR PDB
static const UInt32 DistantLODDataPriorityMap[3] = { 2, 3, 4 };

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004BD430 XB1.2.1 0x821F1318 PC1.2 0x004BD1C0 PC1.1 0x004B44A0 PC1.0 0x004B45E0 XB1.0 -.
void DistantLODLoader::QueueCellLoad(TESWorldSpace* apWorld, SInt32 aiCellX, SInt32 aiCellY, NiNode* apInstanceNode, NiNode* apFullNode,
    DistantLODLoader::DISTANT_LOD_PRIORITY aePriority, GridDistant::LoadType aiWhatToLoad)
{
    if (!apWorld)
        return;
    if (CellIsQueued(aiCellX, aiCellY))
        return;
    TESWorldSpace* lodWorld = apWorld->GetParent() ? apWorld->GetParent() : apWorld;
    if (aiWhatToLoad == GridDistant::LOAD_OBJECTS && !lodWorld->GetCellHasLODObjects((SInt16)aiCellX, (SInt16)aiCellY)
        && !PluginAssetID::HasDistantReferences(*apWorld, aiCellX, aiCellY))
        return;
    DISTANT_LOD_DATA* pcelldata = new DISTANT_LOD_DATA;
    pcelldata->pWorld = bExternalLODDataFiles.uValue.b ? apWorld : lodWorld;
    pcelldata->iX = aiCellX;
    pcelldata->iY = aiCellY;
    pcelldata->spFullNode = apFullNode;
    pcelldata->spInstanceNode = apInstanceNode;
    pcelldata->bDone = false;
    pcelldata->iWhatToLoad = aiWhatToLoad;
    UInt32 ikey = TESWorldSpace::GetKeyForCellCoord(aiCellX, aiCellY);
    NiPointer<DistantLODLoaderTask> sptask;
    if (bExternalLODDataFiles.uValue.b)
    {
        char pfileName[0x104];
        sprintf(pfileName, "DistantLOD\\%s_%i_%i.lod", lodWorld->GetFormEditorID(), aiCellX, aiCellY);
        if (FileFinder::pFinder && FileFinder::pFinder->Exist(pfileName, 0, 0, 1))
            sptask = new DistantLODLoaderTask(pfileName, (IO_TASK_PRIORITY)DistantLODDataPriorityMap[aePriority], this, pcelldata);
        else if (PluginAssetID::HasDistantReferences(*apWorld, aiCellX, aiCellY))
            sptask = new DistantLODLoaderTask((IO_TASK_PRIORITY)DistantLODDataPriorityMap[aePriority], this, pcelldata);
    }
    else
        sptask = new DistantLODLoaderTask((IO_TASK_PRIORITY)DistantLODDataPriorityMap[aePriority], this, pcelldata);
    if (sptask)
    {
        QueuedCellMap.SetAt(ikey, sptask, false);
        ((IOManager*)pIOManager)->AddTask(sptask);
    }
    else
        delete pcelldata;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BD990 XB1.2.1 ? PC1.2 0x004BD6D0 PC1.1 0x004B3C30 PC1.0 0x004B3D70 XB1.0 -.
void DistantLODLoader::DisplayBackgroundDistantLODLoadDebugText(SInt32 aiLineHeight, SInt32* apX, SInt32* apY)
{
    SInt32 iX = *apX;
    SInt32 iY = *apY;
    SInt32 aiCounts[3] = { };
    LockFreeMap<unsigned int, NiPointer<DistantLODLoaderTask> >::LockFreeMapIterator kIter;
    do
    {
        NiPointer<DistantLODLoaderTask> spTask;
        unsigned int uiKey;
        if (QueuedCellMap.GetNext(kIter, uiKey, spTask, true))
        {
            UInt32 ucLevel = (UInt8)(spTask->Key >> 16);
            for (int i = 0; i < 3; i++)
            {
                if (DistantLODDataPriorityMap[i] == ucLevel)
                {
                    aiCounts[i]++;
                    break;
                }
            }
        }
    } while (!(kIter.cFlags & 2));
    char acBuffer[400];
    sprintf(acBuffer, "High LOD to load: %d", aiCounts[0]);
    Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
    iY += aiLineHeight;
    sprintf(acBuffer, "Mid LOD to load: %d", aiCounts[1]);
    Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
    iY += aiLineHeight;
    sprintf(acBuffer, "Low LOD to load: %d", aiCounts[2]);
    Interface::Print(acBuffer, (float)(0x500 - iDebugTextLeftRightOffset.uValue.i), (float)iY, 3, -1);
    iY += aiLineHeight;
    *apX = iX;
    *apY = iY;
}


typedef LockFreeMap<TESObjectREFR *, NiPointer<QueuedReference > > RefMap;

typedef LockFreeMap<unsigned int, NiPointer<DistantLODLoaderTask> > LODMap;
typedef LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> > RefMap;

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
static inline RefMap* AsRefMap(LODMap* apMap)
{
    return reinterpret_cast<RefMap*>(apMap);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
static inline TESObjectREFR* AsRefKey(unsigned int auiKey)
{
    return reinterpret_cast<TESObjectREFR*>(auiKey);
}

// Name src: inferred.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
static inline NiPointer<QueuedReference>& AsRefValue(NiPointer<DistantLODLoaderTask>& arValue)
{
    return reinterpret_cast<NiPointer<QueuedReference>&>(arValue);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E3E0 XB1.2.1 0x821584C0 PC1.2 F0x0043E730 PC1.1 - PC1.0 - XB1.0 -.
bool LODMap::GetAt(unsigned int aKey, NiPointer<DistantLODLoaderTask>& arData)
{
    return AsRefMap(this)->RefMap::GetAt(AsRefKey(aKey), AsRefValue(arData));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00643180 XB1.2.1 0x823E5150 PC1.2 F0x00642D90 PC1.1 - PC1.0 - XB1.0 -.
bool LODMap::SetAt(unsigned int aKey, NiPointer<DistantLODLoaderTask> aValue, bool abReplace)
{
    return AsRefMap(this)->RefMap::SetAt(AsRefKey(aKey), AsRefValue(aValue), abReplace);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0043E430 XB1.2.1 0x82158428 PC1.2 F0x0043E680 PC1.1 - PC1.0 - XB1.0 -.
bool LODMap::SetAt(UInt32 auiThread, unsigned int aKey, NiPointer<DistantLODLoaderTask> aValue, bool abReplace)
{
    return AsRefMap(this)->RefMap::SetAt(auiThread, AsRefKey(aKey), AsRefValue(aValue), abReplace);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004BDBD0 XB1.2.1 ? PC1.2 0x004BE710 PC1.1 - PC1.0 - XB1.0 -.
bool LODMap::RemoveAt(unsigned int aKey)
{
    return AsRefMap(this)->RefMap::RemoveAt(AsRefKey(aKey));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0043D630 XB1.2.1 0x82157EA0 PC1.2 F0x0043D790 PC1.1 - PC1.0 - XB1.0 -.
bool LODMap::Remove(NiPointer<DistantLODLoaderTask> aValue)
{
    return AsRefMap(this)->RefMap::Remove(AsRefValue(aValue));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438C20 XB1.2.1 0x82158160 PC1.2 F0x00432330 PC1.1 - PC1.0 - XB1.0 -.
bool LODMap::Remove(UInt32 aiBucket, NiPointer<DistantLODLoaderTask> aValue)
{
    return AsRefMap(this)->RefMap::Remove(aiBucket, AsRefValue(aValue));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438C10 XB1.2.1 0x82158A68 PC1.2 F0x00438C60 PC1.1 - PC1.0 - XB1.0 -.
UInt32 LODMap::GetBucketForKey(unsigned int aKey)
{
    return AsRefMap(this)->RefMap::GetBucketForKey(AsRefKey(aKey));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 - PC1.0 - XB1.0 -.
void LODMap::DeleteKey(unsigned int aKey)
{
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004BD140 XB1.2.1 0x8214C200 PC1.2 F0x004BCE60 PC1.1 - PC1.0 - XB1.0 -.
unsigned int LODMap::CopyKey(unsigned int aKey)
{
    return aKey;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00642FF0 XB1.2.1 0x82158148 PC1.2 F0x00438AA0 PC1.1 - PC1.0 - XB1.0 -.
bool LODMap::IsKeyGreaterOrEqual(unsigned int aKey1, unsigned int aKey2)
{
    return AsRefMap(this)->RefMap::IsKeyGreaterOrEqual(AsRefKey(aKey1), AsRefKey(aKey2));
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00763E80 XB1.2.1 0x825E2850 PC1.2 F0x008F8640 PC1.1 - PC1.0 - XB1.0 -.
bool LODMap::IsKeyEqual(unsigned int aKey1, unsigned int aKey2)
{
    return aKey1 == aKey2;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x004324C0 XB1.2.1 0x82157F08 PC1.2 F0x004BCE70 PC1.1 - PC1.0 - XB1.0 -.
void LODMap::IncrementCount()
{
    InterlockedIncrement(&iCount);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438A20 XB1.2.1 0x822B7F30 PC1.2 F0x00438810 PC1.1 - PC1.0 - XB1.0 -.
void LODMap::DecrementCount()
{
    InterlockedDecrement(&iCount);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x00438DB0 XB1.2.1 0x82627998 PC1.2 F0x004BCE80 PC1.1 - PC1.0 - XB1.0 -.
UInt32 LODMap::GetCount()
{
    return iCount;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x0068F970 XB1.2.1 0x822E32F0 PC1.2 F0x0060CEB0 PC1.1 - PC1.0 - XB1.0 -.
void LockFreeMap<unsigned int,NiPointer<DistantLODLoaderTask> >::LockFreeMapIterator::DeleteKey(unsigned int aKey)
{
}


// Name src: EXE.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
template <>
inline NiPointer<QueuedReference>& NiPointer<QueuedReference>::operator=(const NiPointer<QueuedReference>& arOther)
{
    if (m_pObject != arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->DecRefCount();
        m_pObject = arOther.m_pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    return *this;
}

// Folded with the reference map's copy.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
bool LODMap::LockFreeMapInterface::Find(UInt32 aiBucket, unsigned int aKey)
{
    return ((RefMap::LockFreeMapInterface*)this)->Find(aiBucket, (TESObjectREFR*)aKey);
}

// Folded with the reference map's copy.
// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
void LODMap::LockFreeMapInterface::ScanForDeletedNodes()
{
    ((RefMap::LockFreeMapInterface*)this)->ScanForDeletedNodes();
}

// Name src: OR PDB
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 - PC1.0 - XB1.0 -.
inline LODMap::LockFreeMapInterface::~LockFreeMapInterface()
{
    while (iDeleteCount)
        ScanForDeletedNodes();
}

// Drains and frees every thread interface of the map.
// FUNCTION PC1.2.1 F0x0043C4C0 XB1.2.1 ? PC1.2 F0x004BD570 PC1.1 - PC1.0 - XB1.0 -.
void __fastcall LODMap_DestroyInterfaces(ThreadSpecificInterfaceManager* apManager)
{
    for (UInt32 i = 0; i < apManager->uiMaxThreads; i++)
    {
        LODMap::LockFreeMapInterface* pInterface = (LODMap::LockFreeMapInterface*)apManager->pEntries[i].pInterface;
        if (pInterface)
            delete pInterface;
    }
    operator delete(apManager->pEntries);
    TlsFree(apManager->dwTlsIndex);
}

typedef LockFreeMap<char const *, Model * > ModelMap;
typedef ModelMap::HashListNode ModelMapNode;

typedef LockFreeMap<TESObjectREFR *, NiPointer<QueuedReference > > RefMap;
typedef RefMap::HashListNode RefMapNode;

// The reference-map destructor has the same body, but a different vtable.

typedef LockFreeMap<__int64, NiPointer<BSTask<__int64 > > > TaskMap;
typedef TaskMap::HashListNode TaskMapNode;

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x004BDBD0 XB1.2.1 0x82157F30 PC1.2 F0x004BE710 PC1.1 - PC1.0 - XB1.0 -.
bool RefMap::RemoveAt(TESObjectREFR* aKey)
{
    LockFreeMapInterface* pInterface = GetInterface();
    return pInterface->RemoveAt(pInterface->pOwner->GetBucketForKey(aKey), aKey);
}

// Pointer without the deletion mark.
// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 0x004BD780 XB1.2.1 0x82157F98 PC1.2 0x004BE230 PC1.1 - PC1.0 - XB1.0 -.
bool RefMap::LockFreeMapInterface::RemoveAt(UInt32 aiBucket, TESObjectREFR* aKey)
{
    bool bResult;
    MarkedPointer<HashListNode> UnmarkedNext;
    MarkedPointer<HashListNode> MarkedNext;
    MarkedPointer<HashListNode> UnmarkedCurrent;
    for (;;)
    {
        if (!Find(aiBucket, aKey))
        {
            bResult = false;
            break;
        }
        UnmarkedNext.pPointer = Next.GetPointer();
        UnmarkedNext.SetMark(false);
        MarkedNext.pPointer = Next.GetPointer();
        MarkedNext.SetMark(true);
        if (!CompareAndSwapPtrEx((void* volatile*)&Current.GetPointer()->pNext, (void*)(intptr_t)MarkedNext, (void*)(intptr_t)UnmarkedNext))
            continue;
        Current.GetPointer()->Data = 0;
        UnmarkedCurrent.pPointer = Current.GetPointer();
        UnmarkedCurrent.SetMark(false);
        if (CompareAndSwapPtrEx((void* volatile*)pPrev, (void*)(intptr_t)UnmarkedNext, (void*)(intptr_t)UnmarkedCurrent))
            DeleteNode(Current.GetPointer());
        else
            Find(aiBucket, aKey);
        pOwner->DecrementCount();
        bResult = true;
        break;
    }
    ClearReferencedNodes();
    return bResult;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004BD750 XB1.2.1 ? PC1.2 F0x004BD540 PC1.1 - PC1.0 - XB1.0 -.
void DistantLODLoaderTask::Finish()
{
    AddToPostProcessQueue();
}

#endif

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004BD140 XB1.2.1 0x8214C200 PC1.2 F0x004BCE60 PC1.1 - PC1.0 - XB1.0 ?.
AnimIdle* LockFreeMap<AnimIdle*,NiPointer<QueuedAnimIdle> >::CopyKey(AnimIdle* aKey)
{
    return aKey;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004BD140 XB1.2.1 0x8214C200 PC1.2 F0x004BCE60 PC1.1 - PC1.0 - XB1.0 ?.
TESObjectREFR* LockFreeMap<TESObjectREFR*,BSTreeNode*>::CopyKey(TESObjectREFR* aKey)
{
    return aKey;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004BD140 XB1.2.1 0x8214C200 PC1.2 F0x004BCE60 PC1.1 - PC1.0 - XB1.0 ?.
TESObjectREFR* LockFreeMap<TESObjectREFR*,NiPointer<QueuedHelmet> >::CopyKey(TESObjectREFR* aKey)
{
    return aKey;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004BD140 XB1.2.1 0x8214C200 PC1.2 F0x004BCE60 PC1.1 - PC1.0 - XB1.0 ?.
const char* LockFreeMap<const char*,KFModel*>::CopyKey(const char* aKey)
{
    return aKey;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004BD140 XB1.2.1 0x8214C200 PC1.2 F0x004BCE60 PC1.1 - PC1.0 - XB1.0 ?.
const char* LockFreeMap<const char*,Model*>::CopyKey(const char* aKey)
{
    return aKey;
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004BDBD0 XB1.2.1 0x82157F30 PC1.2 0x004BE710 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<AnimIdle*,NiPointer<QueuedAnimIdle> >::RemoveAt(AnimIdle* aKey)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::RemoveAt(reinterpret_cast<TESObjectREFR*>(aKey));
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 F0x004BDBD0 XB1.2.1 0x82157F30 PC1.2 0x004BE710 PC1.1 - PC1.0 - XB1.0 ?.
bool LockFreeMap<TESObjectREFR*,NiPointer<QueuedHelmet> >::RemoveAt(TESObjectREFR* aKey)
{
    return reinterpret_cast<LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >*>(this)->LockFreeMap<TESObjectREFR*, NiPointer<QueuedReference> >::RemoveAt(reinterpret_cast<TESObjectREFR*>(aKey));
}
