// Shows a ring of exterior cells past the loaded grid at full detail, render only (no Havok, AI, lights or sounds).
#ifndef FARDETAIL_H
#define FARDETAIL_H

#ifdef VIBLIVION
#include "Types.h"

class TESObjectCELL;

namespace FarDetail
{
// Once a frame, after the grid update: loads, attaches and drops the ring cells.
void Update();
// Before the grid attaches a cell: hands the cell back as it was.
void ReleaseCell(TESObjectCELL* apCell);
// Drops every ring cell.
void ReleaseAll();
// From TES::~TES: drops the ring and its root before Gamebryo shuts down (statics die after it).
void Shutdown();
// Whether the ring shows the cell at full detail (its distant LOD objects and trees stay culled).
bool IsCellShown(SInt32 aiX, SInt32 aiY);
// Whether the ring shows the cell past the range of its real trees (LOD objects culled, LOD trees kept).
bool IsCellObjectsShown(SInt32 aiX, SInt32 aiY);
// [LOD] iFarDetailCells: ring width in cells past the loaded grid, 0 off.
SInt32 QCells();
void SetCells(SInt32 aiCells);
SInt32 QMaxCells();
}  // namespace FarDetail
#endif

#endif
