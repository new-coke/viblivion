#pragma once

#include "Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h"
#include <array>
#include <cstdint>
#include <map>
#include <vector>

class TESFile;
class NiTexture;
class NiTriStrips;

struct TerrainLODCell
{
    using RGB = std::array<uint8_t, 3>;
    std::array<float, 9> heights{};
    std::array<RGB, 4> tint{};
    std::array<uint32_t, 4> base{};
    struct Layer { uint32_t texture; unsigned quadrant; float coverage; };
    std::vector<Layer> layers;
    bool Read(TESFile& file);
};

// CPU data only. Each scene gets its own mutable mesh and shader resources.
class TerrainLODFallback
{
public:
    void AddCell(int x, int y, const TerrainLODCell& land, std::map<uint32_t, TerrainLODCell::RGB>& materials);
    void Fill(int originCellX, int originCellY, NiPointer<NiTriStrips>& mesh,
              NiPointer<NiTexture>& diffuse, NiPointer<NiTexture>& normal) const;

private:
    struct Patch
    {
        int x, y;
        std::array<float, 9> heights;
        std::array<TerrainLODCell::RGB, 4> colors;
    };
    std::vector<Patch> patches;
};
