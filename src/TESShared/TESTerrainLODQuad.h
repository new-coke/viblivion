// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESTerrainLODQuad.h).
#ifndef TESSHARED_TESTERRAINLODQUAD_H
#define TESSHARED_TESTERRAINLODQUAD_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint2.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiSemaphore.h"
#include "TESShared/ModelLoader.h"
#include "TESShared/BackgroundLoader.h"
#include "Types.h"
#include <memory>

class TerrainLODFallback;

class NiTriStrips;
class NiTexture;
class NiNode;

// Type location src: OR PDB.
// CLASS TESTerrainLODQuad. Name src: OR PDB
class TESTerrainLODQuad
{
public:
    // Enum src: OR PDB.
    // Type location src: OR PDB.
    enum TERRAIN_QUAD_LOAD_STATUS
    {
        TQLS_EMPTY = 0,
        TQLS_LOADING = 1,
        TQLS_LOADED = 2,
        TQLS_INUSE = 3,
        TQLS_TOBEFREED = 4,
        TQLS_FREE = 5,
    };
    // FUNCTION PC1.2.1 0x004EC740 XB1.2.1 0x8222E000 PC1.2 0x004EC710 PC1.1 0x004E2690 PC1.0 0x004E28C0 XB1.0 ?.
    ~TESTerrainLODQuad();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004ED430 XB1.2.1 0x8222E4D0 PC1.2 0x004ED400 PC1.1 0x004E30E0 PC1.0 0x004E3310 XB1.0 ?.
    SInt32 SelectMeshes(NiNode* apParentNode, float afDistance, NiPoint2 aCamera, bool abLoadTime);
    // Picks the quad mesh from above for the height and normal under a point.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004EC990 XB1.2.1 ? PC1.2 0x004EC960 PC1.1 0x004E2720 PC1.0 0x004E2950 XB1.0 ?.
    bool GetLODCoordInfo(const NiPoint3& arCoord, float& arOutHeight, NiPoint3& arOutNormal);
    // Resets the quad to the free state.
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EC650 XB1.2.1 ? PC1.2 0x004EC620 PC1.1 0x004E25E0 PC1.0 0x004E2810 XB1.0 ?.
    TESTerrainLODQuad(class TESTerrainLODQuadRoot* apQuadRoot);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004ECAE0 XB1.2.1 0x8222E310 PC1.2 0x004ECAB0 PC1.1 0x004E2A50 PC1.0 0x004E2C80 XB1.0 ?.
    void UnSelectMeshes(NiNode* apParentNode);
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // Requests one quad file from its archive while the game loads; textures go straight to the texture preload.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004E2420 PC1.0 0x004E2650 XB1.0 ?.
    void PreloadFile(const char* apFileName, ARCHIVE_TYPE_INDEX aeArchiveType);
#endif
    // Takes the mesh of the finished load task.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004ECB70 XB1.2.1 ? PC1.2 0x004ECB40 PC1.1 - PC1.0 - XB1.0 ?.
    void FinishedLoading();
    // Starts the load task of the quad mesh.
    bool BuildMesh();
    // Drops the loaded mesh data and marks the quad free.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EC810 XB1.2.1 0x8222E3C0 PC1.2 0x004EC7E0 PC1.1 0x004E2860 PC1.0 0x004E2A90 XB1.0 ?.
    void UnloadMeshAndTexture();
    // Distance from a point to a square area.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EC870 XB1.2.1 ? PC1.2 0x004EC840 PC1.1 0x004E24B0 PC1.0 0x004E26E0 XB1.0 ?.
    float DistToSquare(NiPoint2 kMin, float afSize, NiPoint2 kPoint);
    // The quad's loaded data.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004BFD90 XB1.2.1 ? PC1.2 0x004BFC70 PC1.1 - PC1.0 - XB1.0 ?.
    NiPointer<NiAVObject> GetQuadMesh();

private:
    class TESTerrainLODQuadRoot* pQuadRoot; // 00. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class TESWorldSpace* GetWorldSpace();
private:
#if OBLIVION_VERSION < OBLIVION_1_2_0214
    // 1.0/1.1 hold the task by raw pointer: the ctor stores 0 with no release.
    class TerrainLODQuadLoadTask* spLoadTask; // 04. Name src: OR PDB
#else
    NiPointer<class TerrainLODQuadLoadTask> spLoadTask; // 04. Name src: OR PDB
#endif
public:
    TESTerrainLODQuad::TERRAIN_QUAD_LOAD_STATUS eLoadStatus; // 08. Name src: OR PDB
    UInt16 iMinx;                 // 0C. Name src: OR PDB
    UInt16 iMaxx;                 // 0E. Name src: OR PDB
    UInt16 iMiny;                 // 10. Name src: OR PDB
    UInt16 iMaxy;                 // 12. Name src: OR PDB
    UInt32 lFileMeshOffset;                 // 14. Name src: OR PDB
    float fXoffset;                   // 18. Name src: OR PDB
    float fYoffset;                   // 1C. Name src: OR PDB
    UInt32 iNumvert;                 // 20. Name src: OR PDB
    UInt32 iNumconn;                 // 24. Name src: OR PDB
    UInt16 sNormalMapDimension;     // 28. Name src: OR PDB
    UInt16 pad2A;                   // 2A. Name src: inferred
    NiPointer<NiAVObject> pQuadMesh; // 2C. Name src: OR PDB
    TESTerrainLODQuad* pChild[4];   // 30. Name src: OR PDB
    TESTerrainLODQuad* pParent;     // 40. Name src: OR PDB
    float fWidth;                   // 44. Name src: OR PDB
    float fMaxerror;                   // 48. Name src: OR PDB
    float fScale;                   // 4C. Name src: OR PDB
    UInt16* pConn;                  // 50. Name src: OR PDB
    UInt8* pNormalMap;              // 54. Name src: OR PDB
    NiPoint3* pVertices;            // 58. Name src: OR PDB
    float* pTexuv;                  // 5C. Name src: OR PDB
};

#if OBLIVION_VERSION < OBLIVION_1_2_0214
// 1.0/1.1 background task base: state at 04, a pending count at 08, 1 at 0C and the completion event at 10. The
// quad's load task and GrassLoadTask derive from it. Declared so the pre-1.2 callers compile; not linked. Name
// src: inferred
// Type location src: inferred.
class BackgroundTask
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BackgroundTask() : uiState(0), kSemaphore(0)
    {
    }
    // Name src: inferred
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432630 PC1.0 0x004326E0 XB1.0 ? BackgroundTask::~BackgroundTask.
    virtual ~BackgroundTask()
    {
        WaitAndComplete();
    }
    // Pure in the 1.0 vtable (slot 01); declared non-pure so the derived skeletons instantiate.
    virtual void Run();
    // FOLDED 1.0 0x00463110. Name src: inferred
    virtual void Finish() {}
    // FOLDED 1.0 0x00463110. Name src: inferred
    virtual void Cleanup() {}
    // Waits for a running task, then calls slots 02 and 03 and resets the state.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004324E0 PC1.0 0x00432590 XB1.0 ?.
    void WaitAndComplete();
    // Returns the task state, finishing it first when its semaphore has been released.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432150 PC1.0 0x00432200 XB1.0 ?.
    UInt32 PollFinished();
    // Waits for the task and finishes it.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432470 PC1.0 0x00432520 XB1.0 ?.
    void WaitFinished();

    UInt32 uiState;                 // 04. Name src: inferred
    NiSemaphore kSemaphore;         // 08 (count, max 1, handle). Name src: inferred
};

// 1.0/1.1 background task queue singleton. Declared so the pre-1.2 callers compile; not linked. Name src: inferred
// Type location src: inferred.
class BackgroundTaskManager : public BackgroundLoader
{
public:
    // Name src: inferred
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004321B0 PC1.0 0x00432260 XB1.0 ?.
    BackgroundTaskManager();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432230 PC1.0 0x004322E0 XB1.0 ?.
    virtual ~BackgroundTaskManager();
    // Runs the next queued task on the loader thread.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432370 PC1.0 0x00432420 XB1.0 ?.
    void RunNextTask();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432410 PC1.0 0x004324C0 XB1.0 ?.
    static BackgroundTaskManager* Get();
    // Returns whether the caller runs on the queue thread.
    // Name src: inferred
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00432290 PC1.0 0x00432340 XB1.0 ?.
    bool IsQueueThread();
    // Queues a task.
    // Name src: inferred.
    // FUNCTION PC1.2.1 F0x007DB010 XB1.2.1 F0x8271DD10 PC1.2 F0x007EA010 PC1.1 0x004322B0 PC1.0 0x00432360 XB1.0 ?.
    void AddTask(BackgroundTask* apTask);
    // Pauses or resumes the queue: BackgroundLoader::SetPaused.

    BackgroundTask* pCurrentTask;      // 10. Name src: inferred
    BackgroundTask* apQueue[0x400];    // 14. Name src: inferred
    UInt32 uiHead;                             // 1014. Name src: inferred
    UInt32 uiTail;                             // 1018. Name src: inferred
    UInt8 aucPad101C[0x64];                    // 101C. Name src: inferred
    BSCriticalSection kQueueLock;              // 1080. Name src: inferred
};

// 1.0/1.1 terrain LOD load task: loads the quad mesh and its generated textures on the background thread.
// Type location src: OR PDB.
// CLASS TerrainLODQuadLoadTask. Name src: EXE
class TerrainLODQuadLoadTask : public BackgroundTask
{
public:
    // Name src: EXE.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x004E28C0 PC1.0 0x004E2AF0 XB1.0 ?.
    TerrainLODQuadLoadTask(SInt32 aiWorldSpace, SInt32 aiX, SInt32 aiY);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004ECD60 XB1.2.1 0x8222E850 PC1.2 0x004ECD30 PC1.1 0x004E2920 PC1.0 0x004E2B50 XB1.0 ?.
    virtual ~TerrainLODQuadLoadTask();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EC960 XB1.2.1 ? PC1.2 0x004EC930 PC1.1 0x004E25B0 PC1.0 0x004E27E0 XB1.0 ?.
    NiPointer<NiTriStrips> GetMesh();
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x004ED0D0 XB1.2.1 0x8222EB68 PC1.2 0x004ED0A0 PC1.1 0x004E3310 PC1.0 0x004E3540 XB1.0 ?.
    virtual void Run();
    // Attaches the lighting property and shader to the loaded mesh.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004ED1B0 XB1.2.1 0x8222EC20 PC1.2 0x004ED180 PC1.1 0x004E2B00 PC1.0 0x004E2D30 XB1.0 ?.
    virtual void Finish();

    SInt32 iWorldSpaceNumber;       // 14. Name src: inferred
    SInt32 iLODX;                   // 18. Name src: inferred
    SInt32 iLODY;                   // 1C. Name src: inferred
    SInt32 iDiffuseID, iNormalID;
    std::shared_ptr<const TerrainLODFallback> fallback;
    NiPointer<NiTriStrips> spMesh;  // 20. Name src: inferred
    NiPointer<NiTexture> spDiffuse; // 24. Name src: inferred
    NiPointer<NiTexture> spNormals; // 28. Name src: inferred
};

// 1.0/1.1 stack handle for a stream loaded through the background loader. Name src: inferred
// Type location src: inferred.
class StreamHandle
{
public:
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00439F70 PC1.0 0x00439FC0 XB1.0 ?.
    StreamHandle();
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00439FA0 PC1.0 0x00439FF0 XB1.0 ?.
    ~StreamHandle();
    // Loads the file into a new stream and returns whether it read.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x0043A290 PC1.0 0x0043A2E0 XB1.0 ?.
    bool Load(const char* apFileName, UInt32 auiFlags);

    bool bLoaded;                   // 00. Name src: inferred
    bool bMainThread;               // 01. Name src: inferred
    class BSStream* pStream;        // 04. Name src: inferred
};

// Set by the 1.0/1.1 model loader queue flush while it loads the terrain LOD synchronously.
// GLOBAL PC1.2.1 - XB1.2.1 - PC1.2 - PC1.1 0x00AF393C PC1.0 0x00ADB5B4 XB1.0 ?. Name src: inferred
extern bool g_bLoadTerrainLODSync;
#else
// Type location src: OR PDB.
// CLASS TerrainLODQuadLoadTask. Name src: EXE
class TerrainLODQuadLoadTask : public QueuedFileEntry
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00977C50 XB1.2.1 ? PC1.2 F0x004B20C0 PC1.1 - PC1.0 - XB1.0 -.
    virtual UInt8 GetFileIndex();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004ECD60 XB1.2.1 0x8222E850 PC1.2 0x004ECD30 PC1.1 0x004E2920 PC1.0 0x004E2B50 XB1.0 ?.
    virtual ~TerrainLODQuadLoadTask();
    // FUNCTION PC1.2.1 0x004ECC60 XB1.2.1 0x8222E6F0 PC1.2 0x004ECC30 PC1.1 - PC1.0 - XB1.0 -.
    TerrainLODQuadLoadTask(class TESTerrainLODQuad* apQuad, SInt32 aiWorldSpace, SInt32 aiX, SInt32 aiY);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004EC960 XB1.2.1 ? PC1.2 0x004EC930 PC1.1 0x004E25B0 PC1.0 0x004E27E0 XB1.0 ?.
    NiPointer<NiTriStrips> GetMesh();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004EC630 XB1.2.1 0x8222EE30 PC1.2 0x004EC600 PC1.1 - PC1.0 - XB1.0 -.
    virtual bool GetDescription(char* apDescription);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004ECEA0 XB1.2.1 0x8222E928 PC1.2 0x004ECE70 PC1.1 - PC1.0 - XB1.0 -.
    virtual void QueueMe();
    // Attaches the lighting property and shader to the loaded mesh.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004ED1B0 XB1.2.1 0x8222EC20 PC1.2 0x004ED180 PC1.1 0x004E2B00 PC1.0 0x004E2D30 XB1.0 ?.
    virtual void Finish();
    // Name src: EXE. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004ECF90 XB1.2.1 0x8222EA08 PC1.2 0x004ECF60 PC1.1 - PC1.0 - XB1.0 -.
    virtual void CheckFinished();
    // Name src: EXE.
    // FUNCTION PC1.2.1 0x004ED0D0 XB1.2.1 0x8222EB68 PC1.2 0x004ED0A0 PC1.1 0x004E3310 PC1.0 0x004E3540 XB1.0 ?.
    virtual void Run();

private:
    bool bFinishedQueuing;          // 28. Name src: OR PDB
public:
    UInt8 pad29[3];                 // 29. Name src: inferred
private:
    SInt32 iWorldSpaceNumber;       // 2C. Name src: OR PDB
    SInt32 iLODX;                   // 30. Name src: OR PDB
    SInt32 iLODY;                   // 34. Name src: OR PDB
    class TESTerrainLODQuad* pLODQuad; // 38. Name src: OR PDB
    NiPointer<NiTriStrips> spMesh;  // 3C NiTriStrips. Name src: OR PDB
    NiPointer<NiTexture> spDiffuse; // 40. Name src: OR PDB
    NiPointer<NiTexture> spNormals; // 44. Name src: OR PDB
public:
    SInt32 iDiffuseID, iNormalID;
    std::shared_ptr<const TerrainLODFallback> fallback;
};
#endif

#endif
