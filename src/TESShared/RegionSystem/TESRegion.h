// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Region System/TESRegion.h).
#ifndef TESSHARED_TESREGION_H
#define TESSHARED_TESREGION_H

#include "TESShared/BSSimpleList.h"
#include "TESShared/RegionSystem/TESRegionDataList.h"
#include "TESShared/RegionSystem/TESRegionPointList.h"
#include "TESShared/TESForm.h"

class TESRegionData;
class TESWorldSpace;
class TESRegionPoint;

// Region (REGN).
// Type location src: OR PDB.
// CLASS TESRegion. Name src: EXE
class TESRegion : public TESForm
{
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetCurrentWeather(TESWeather* a);
    // FUNCTION PC1.2.1 0x004A2CE0 XB1.2.1 0x821D1380 PC1.2 0x004A2B10 PC1.1 0x0049BA80 PC1.0 0x0049BB90 XB1.0 ?.
    virtual ~TESRegion();
    // FUNCTION PC1.2.1 0x004A2C30 XB1.2.1 0x821D1260 PC1.2 0x004A2A60 PC1.1 0x0049B9E0 PC1.0 0x0049BAF0 XB1.0 ?.
    TESRegion();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A2E20 XB1.2.1 0x821D1A60 PC1.2 0x004A2C50 PC1.1 0x0049BE20 PC1.0 0x0049BF30 XB1.0 ?.
    virtual void ClearData();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A2DB0 XB1.2.1 0x821D1460 PC1.2 0x004A2BE0 PC1.1 0x0049BB40 PC1.0 0x0049BC50 XB1.0 ?.
    virtual void Save();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A3430 XB1.2.1 0x821D1B08 PC1.2 0x004A3260 PC1.1 0x0049BE90 PC1.0 0x0049BFA0 XB1.0 ?.
    virtual void InitItem();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A2ED0 XB1.2.1 0x821D1BE0 PC1.2 0x004A2D00 PC1.1 0x0049BF20 PC1.0 0x0049C030 XB1.0 ?.
    virtual TESRegion* Copy(TESRegion* apCopyInto);             // 37
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A2FB0 XB1.2.1 0x821D1CD8 PC1.2 0x004A2DE0 PC1.1 0x0049C000 PC1.0 0x0049C110 XB1.0 ?.
    virtual bool Validate();                                // 38
    // Name src: EXE. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x004A31C0 XB1.2.1 0x821D1578 PC1.2 0x004A2FF0 PC1.1 0x0049BBC0 PC1.0 0x0049BCD0 XB1.0 ?.
    virtual bool Load(TESFile* file);
    // Saves and loads fLastWeatherUpdate of every region.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A3020 XB1.2.1 0x821D1DB8 PC1.2 0x004A2E50 PC1.1 0x0049C070 PC1.0 0x0049C180 XB1.0 ?.
    struct SavedWeather { UInt32 regionID; float lastUpdate; };
    static_assert(sizeof(SavedWeather) == 8, "A saved region has a 4-byte ID and timestamp");
    static constexpr UInt32 LegacyMaxSavedWeatherRegions = (0xFFFFu - sizeof(UInt16)) / sizeof(SavedWeather);
    // At the cap the serialized region entries occupy 8 MiB.
    static constexpr UInt32 MaxSavedWeatherRegions = (8u * 1024 * 1024) / sizeof(SavedWeather);
    static void RestoreWeather(const SavedWeather& weather);
    static void SaveGame(SavedWeather* regions, UInt16 count);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004A2FF0 XB1.2.1 ? PC1.2 0x004A2E20 PC1.1 0x0049C040 PC1.0 0x0049C150 XB1.0 ?.
    static UInt32 GetSaveSize(UInt16 count);
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A3100 XB1.2.1 0x821D1EC8 PC1.2 0x004A2F30 PC1.1 0x0049B940 PC1.0 0x0049BA50 XB1.0 ?.
    static void LoadGame();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004A2E90 XB1.2.1 ? PC1.2 0x004A2CC0 PC1.1 0x0049B900 PC1.0 0x0049BA10 XB1.0 ?.
    void UpdateWeather();

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetWorldSpace(TESWorldSpace* apWorldSpace);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESRegionDataList* GetRegionDataList() { return pDataList; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<TESRegionPointList*>* GetRegionPointLists() { return pPointLists; }

protected:
    TESRegionDataList* pDataList;                     // 18. Name src: OR PDB
    BSSimpleList<TESRegionPointList*>* pPointLists;           // 1C. Name src: OR PDB
    TESWorldSpace* pWorldSpace;                          // 20. Name src: OR PDB
    TESWeather* pCurrentWeather;                                       // 24. Name src: OR PDB
    float fLastWeatherUpdate;                                        // 28. Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetLastWeatherUpdate() { return fLastWeatherUpdate; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESWorldSpace* GetWorldSpace() { return this->pWorldSpace; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    TESWeather* GetCurrentWeather() { return pCurrentWeather; }
};

#endif
