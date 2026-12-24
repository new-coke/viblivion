#pragma once
#include <stdint.h>
#include <functional>
#include <memory>

class TerrainLODFallback;

class TESForm;
class TESDataHandler;
class TESWorldSpace;
class BSFile;
struct DISTANT_LOD_DATA;
namespace PluginAssetID
{
    void IndexAssets(TESDataHandler& data);
    void Clear();
    uint32_t ForFace(TESForm& form, int part, const std::function<bool(uint32_t)>& exists);
    enum TerrainFile { Mesh, Diffuse, Normal };
    uint32_t ForTerrainTile(TESForm& world, int x, int y, TerrainFile kind = Mesh);
    bool HasTerrainLand(uint32_t world, int x, int y);
    std::shared_ptr<const TerrainLODFallback> GetTerrainFallback(uint32_t world, int x, int y);
    bool HasDistantReferences(TESWorldSpace& world, int x, int y);
    bool ReadDistantCell(BSFile* file, DISTANT_LOD_DATA& cell);
}
