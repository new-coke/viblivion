// File src: OR PDB (W:/Altar/Oblivion/Sources/VtsNullRenderer/BoltShaderProperty.h).
#ifndef BSSHADER_BOLTSHADERPROPERTY_H
#define BSSHADER_BOLTSHADERPROPERTY_H

#include "BSShader/BoltShader.h"
#include "BSShader/BSShaderProperty.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiColor.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS BoltShaderProperty. Name src: EXE
class BoltShaderProperty : public BSShaderProperty
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007F2A20 XB1.2.1 0x8270E928 PC1.2 0x00801CB0 PC1.1 0x008984A0 PC1.0 0x00898240 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x007F27E0 XB1.2.1 0x8270E938 PC1.2 0x00801A70 PC1.1 0x00898260 PC1.0 0x00898000 XB1.0 ?.
    BoltShaderProperty();
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F30B0 XB1.2.1 0x8270EBA0 PC1.2 0x00802340 PC1.1 0x00898AC0 PC1.0 0x00898860 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloning);
    // Name src: Gamebryo 1.2.2.6. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F2AA0 XB1.2.1 0x8270E700 PC1.2 0x00801D30 PC1.1 0x00898520 PC1.0 0x008982C0 XB1.0 ?.
    virtual bool SetupGeometry(NiGeometry* apGeometry);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F3470 XB1.2.1 0x8270F008 PC1.2 0x00802700 PC1.1 0x00898E30 PC1.0 0x00898BD0 XB1.0 ?.
    virtual RenderPassList* GetRenderPasses(NiGeometry* apGeom, SInt32 aiEnabledPasses, UInt32* apuiPassCount, bool abUpdateList);
    // Name src: EXE. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F35A0 XB1.2.1 0x8270F3E8 PC1.2 0x00802830 PC1.1 0x00898F50 PC1.0 0x00898CF0 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);
    // Adds a value to the second component of every segment of the lanes.
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F2AB0 XB1.2.1 ? PC1.2 0x00801D40 PC1.1 0x00898530 PC1.0 0x008982D0 XB1.0 ?.
    void MoveAllSegments(float afValue);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F2B30 XB1.2.1 ? PC1.2 0x00801DC0 PC1.1 0x008985B0 PC1.0 0x00898350 XB1.0 ?.
    void RemoveSegments(SInt32 aiCount);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F2BA0 XB1.2.1 ? PC1.2 0x00801E30 PC1.1 0x00898620 PC1.0 0x008983C0 XB1.0 ?.
    void CleanupSegments(SInt32 aiCount);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F2C00 XB1.2.1 0x8270EBF0 PC1.2 0x00801E90 PC1.1 0x00898690 PC1.0 0x00898430 XB1.0 ?.
    void CreateSegment(SInt32 aiLane, SInt32 aiCurrent, SInt32 aiPrevious, SInt32 aiNext);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x007F2EC0 XB1.2.1 0x8270EE70 PC1.2 0x00802150 PC1.1 0x00898900 PC1.0 0x008986A0 XB1.0 ?.
    void InitSegmentData();
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F3130 XB1.2.1 0x8270F090 PC1.2 0x008023C0 PC1.1 0x00898B30 PC1.0 0x008988D0 XB1.0 ?.
    void ExtendSegments(SInt32 aiCount);
    // Name & args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F3220 XB1.2.1 0x8270F1B0 PC1.2 0x008024B0 PC1.1 0x00898C20 PC1.0 0x008989C0 XB1.0 ?.
    void ExtendBolt(float afDelta, float afTarget);
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F3300 XB1.2.1 0x8270F2A0 PC1.2 0x00802590 PC1.1 0x00898CE0 PC1.0 0x00898A80 XB1.0 ?.
    void UpdateAndMoveBolt(float afTimeDelta, float afDesiredBoltDistance, float afSpeed, bool abCleanup);
    // Grows the lightning towards its target.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x007F3530 XB1.2.1 0x8270E8B8 PC1.2 0x008027C0 PC1.1 0x00898EF0 PC1.0 0x00898C90 XB1.0 ?.
    void UpdateBolt(float afTimeDelta, float afDesiredBoltDistance, float afSpeed, bool abCleanup);
    // Whether the lightning reached its full length; calls the shared return-false stub.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0069D990 XB1.2.1 ? PC1.2 F0x004D9B30 PC1.1 F0x0055F310 PC1.0 F0x006E2710 XB1.0 ?.
    bool IsAtMaxLength();
    // FUNCTION PC1.2.1 0x007F2A30 XB1.2.1 0x8270EB18 PC1.2 0x00801CC0 PC1.1 0x008984B0 PC1.0 0x00898250 XB1.0 ?.
    virtual ~BoltShaderProperty();

    BoltShader::SegmentData* pSegmentData;             // 6C. Name src: FNV PDB
    NiPoint3 TargetLocation;                  // 70. Name src: FNV PDB
    float fTimer;                     // 7C. Name src: FNV PDB
    SInt32 iLookBack;                   // 80. Name src: FNV PDB
    SInt32 iBoltStartSegment;                   // 84. Name src: FNV PDB
    SInt32 iBoltEndSegment;                   // 88. Name src: FNV PDB
    SInt32 iTotalSegmentCount;                   // 8C. Name src: FNV PDB
    float fDistanceLong;                     // 90. Name src: FNV PDB
    float fTortuosity[40];               // 94. Name src: FNV PDB
    SInt32 iNumBolts;                  // 134. Name src: FNV PDB
    float fBoltLength;                    // 138. Name src: FNV PDB
    float fBoltsRadius;                    // 13C. Name src: FNV PDB
    float fBoltsRadiusStrength;                    // 140. Name src: FNV PDB
    float fBoltSmallWidth;                    // 144. Name src: FNV PDB
    float fBoltGrowWidth;                    // 148. Name src: FNV PDB
    SInt32 iSegmentsPerBolt;            // 14C. Name src: FNV PDB
    float fSegmentLength;                    // 150. Name src: FNV PDB
    float fSegmentVariance;                    // 154. Name src: FNV PDB
    UInt32 iSubSegments;          // 158. Name src: FNV PDB
    float fSubSegmentVariance;                    // 15C. Name src: FNV PDB
    NiColorA CoreColor;              // 160. Name src: FNV PDB
    NiColorA GlowColor;              // 170. Name src: FNV PDB
    UInt8 bWrapped;                   // 180. Name src: FNV PDB
    UInt8 bMoving;                   // 181. Name src: FNV PDB
    UInt8 bGuided;                   // 182. Name src: FNV PDB
    UInt8 bStartFromPoint;                   // 183. Name src: FNV PDB
    NiGeometry* pMyGeometry;             // 184. Name src: FNV PDB
    UInt32 iBoltMidSegment;                  // 188. Name src: FNV PDB
    float fDistanceShort;                    // 18C. Name src: FNV PDB
    SInt32 iBoltCurrentSegmentCount;                  // 190. Name src: FNV PDB
    SInt32 iTotalAddedSegments;                  // 194. Name src: FNV PDB
    float fAlpha;                    // 198. Name src: FNV PDB
#ifdef VIBLIVION
    // Previous 60 Hz tick state for causal T_{n-1} + alpha * dT interpolation of bolt extension and segment travel.
    float fPrevTimer;
    float fPrevDistanceShort;
    float fPrevDistanceLong;
    float fLastSegmentMoveDelta;
    UInt32 uiLastUpdateTickSeq;
    bool bHasPrevBoltTick;
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x00955880 XB1.2.1 ? PC1.2 F0x007ADBE0 PC1.1 F0x00848840 PC1.0 F0x008022D0 XB1.0 ?.
    virtual SInt32 GetShaderPropertyType();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetSegmentLength() { return fSegmentLength; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetTimer() { return fTimer; }
};

#endif
