// Shows a ring of exterior cells past the loaded grid at full detail, render only (no Havok, AI, lights or sounds).
#ifndef TESSHARED_FARDETAIL_H
#define TESSHARED_FARDETAIL_H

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
// Whether the ring shows the cell at full detail (its distant LOD stays culled).
bool IsCellShown(SInt32 aiX, SInt32 aiY);
// [LOD] iFarDetailCells: ring width in cells past the loaded grid, 0 off.
SInt32 QCells();
void SetCells(SInt32 aiCells);
SInt32 QMaxCells();
}
#endif

#endif
