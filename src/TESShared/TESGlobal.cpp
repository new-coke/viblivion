// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESGlobal.cpp).
#include <malloc.h>
#include "TESShared/TESFile.h"
#include "TESShared/TESGlobal.h"

#ifdef VIBLIVION
const TESGlobal* TESGlobal::s_pTrackedGlobal = 0;
UInt32 TESGlobal::s_uiTrackedWriteGen = 0;
#endif

// FUNCTION PC1.2.1 0x004F9640 XB1.2.1 ? PC1.2 0x004F96D0 PC1.1 0x004EF280 PC1.0 0x004EF740 XB1.0 ?.
TESGlobal::~TESGlobal()
{
    TESForm::ClearData();
}

// FUNCTION PC1.2.1 0x004F96C0 XB1.2.1 0x8223F990 PC1.2 0x004F9750 PC1.1 0x004EF2F0 PC1.0 0x004EF7B0 XB1.0 ?.

// FUNCTION PC1.2.1 0x004F95E0 XB1.2.1 0x8223F928 PC1.2 0x004F9670 PC1.1 0x004EF220 PC1.0 0x004EF6E0 XB1.0 ?.
TESGlobal::TESGlobal()
{
    fValue = 0.0f;
    cType = 's';
    SetFormType(GLOB_ID);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x004F9430 XB1.2.1 0x8223FA10 PC1.2 0x004F94C0 PC1.1 0x004EF080 PC1.0 0x004EF540 XB1.0 ?.
void TESGlobal::Save()
{
    StartForm();
    TESForm::AddChunk(FNAM_ID, (const char*)&cType, 1);
    TESForm::AddChunk(FLTV_ID, &fValue, 4);
    CloseForm();
}

// Name src: EXE. Args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F9470 XB1.2.1 0x8223FA70 PC1.2 0x004F9500 PC1.1 0x004EF0C0 PC1.0 0x004EF580 XB1.0 ?.
bool TESGlobal::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != GLOB_ID)
        return false;
    LoadForm(apFile);
    for (UInt32 chunkid = apFile->GetTESChunk(); chunkid; chunkid = apFile->GetTESChunk())
    {
        switch (chunkid)
        {
        case 'VTLF':
            apFile->GetChunkData(fValue);
#ifdef VIBLIVION
            NoteTrackedWrite();
#endif
            break;
        case 'MANF':
            apFile->GetChunkData(&this->cType, 1);
            break;
        case 'DIDE':
            {
                char* pMessage = (char*)_alloca(apFile->GetChunkSize());
                apFile->GetChunkData(pMessage, 0x200);
                SetFormEditorID(pMessage);
            }
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F9540 XB1.2.1 0x8223FBA8 PC1.2 0x004F95D0 PC1.1 0x004EF180 PC1.0 0x004EF640 XB1.0 ?.
void TESGlobal::Copy(TESForm* apCopy)
{
    TESGlobal* pCopy = dynamic_cast<TESGlobal*>(apCopy);
    if (pCopy)
    {
        CopyAllComponents(apCopy);
        cType = pCopy->cType;
        fValue = pCopy->fValue;
#ifdef VIBLIVION
        NoteTrackedWrite();
#endif
    }
}

// Name & args & locals src: OR PDB.
// FUNCTION PC1.2.1 0x004F9580 XB1.2.1 0x8223FC10 PC1.2 0x004F9610 PC1.1 0x004EF1C0 PC1.0 0x004EF680 XB1.0 ?.
bool TESGlobal::Compare(TESForm* apCompare)
{
    TESGlobal* pComp = dynamic_cast<TESGlobal*>(apCompare);
    if (!pComp)
        return true;
    if (CompareAllComponents(pComp))
        return true;
    if (cType != pComp->cType)
        return true;
    if (fValue != pComp->fValue)
        return true;
    return false;
}
