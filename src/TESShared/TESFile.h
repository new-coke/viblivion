// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/TESFile.h).
#ifndef GAME_TESFILE_H
#define GAME_TESFILE_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiEndian.h"
#include "Gamebryo2.0/CORELIBS/NiSystem/NiFile.h"
#include "TESShared/BSSimpleList.h"
#include "TESShared/BSString.h"
#include "TESShared/TESForm.h"
#include "Types.h"

// Enum src: OR PDB
// Type location src: inferred.
enum TES_RETURN_CODE
{
    TES_ERROR_NONE = 0,
    TES_ERROR_NOT_FOUND = 1,
    TES_ERROR_NO_FILE = 2,
    TES_ERROR_NO_FORM = 3,
    TES_ERROR_NO_CHUNK = 4,
    TES_ERROR_NO_ID = 5,
    TES_ERROR_BAD_FILE = 6,
    TES_ERROR_BAD_ID = 7,
    TES_ERROR_FORM_OPEN = 8,
    TES_ERROR_FILE_OPEN = 9,
    TES_ERROR_WRITE_FAILURE = 10,
    TES_ERROR_INVALID_FILE = 11,
    TES_ERROR_FILE_IN_USE = 12,
    TES_ERROR_CREATE_FAILURE = 13,
};

class TESObjectCELL;
template <class TKEY, class TVAL> class NiTPointerMap;

// HEDR subrecord of the file header.
// Type location src: FNV PDB.
// CLASS FILE_HEADER. Name src: OR PDB
struct FILE_HEADER
{
    float fVersion;         // 00. Name src: OR PDB
    UInt32 iFormCount;      // 04. Name src: OR PDB
    UInt32 iNextFormID;     // 08. Name src: OR PDB
};

class TESForm;
class BSFile;
struct FORM;

// GLOBAL PC1.2.1 0x00B055CC XB1.2.1 ? PC1.2 0x00B055CC PC1.1 0x00AC71B4 PC1.0 0x00AB1BBC XB1.0 ?. Name src: OR PDB
extern UInt32 uiTESBufferSize;

// A plugin file (ESM/ESP) being read or written. Only the members used so far are
// declared.
// Name src: OR PDB
// Type location src: inferred.
enum LANGUAGE
{
    LANGUAGE_ENGLISH = 0,
    LANGUAGE_GERMAN = 1,
    LANGUAGE_FRENCH = 2,
    LANGUAGE_SPANISH = 3,
    LANGUAGE_ITALIAN = 4,
    LANGUAGE_COUNT = 5,
};

// Type location src: OR PDB.
// CLASS TESFile. Name src: EXE
class TESFile
{
    friend NiTPointerMap<unsigned int, TESFile*>*& GetThreadSafeFiles(TESFile* apFile);
    friend class TESDataHandler;
    friend class TES;
    friend class TESObjectCELL;
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetChunkSize() { return m_actualChunkSize; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFileSize() { return m_filesize; }
    // Resets the read buffer size.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FBB0 XB1.2.1 0x82172A80 PC1.2 0x0044FD90 PC1.1 0x0044A790 PC1.0 0x0044A910 XB1.0 ?.
    void ChangeBufferSize(SInt32 aiNewSize);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00451100 XB1.2.1 ? PC1.2 0x004512C0 PC1.1 0x0044BDE0 PC1.0 0x0044BEF0 XB1.0 ?.
    static void DeleteFileList(BSSimpleList<TESFile*>* apFileList);
    // Args src: OR PDB.
    // FUNCTION PC1.2.1 0x00451DA0 XB1.2.1 0x821703D0 PC1.2 0x00451F60 PC1.1 0x0044C810 PC1.0 0x0044C950 XB1.0 ?.
    TESFile(const char* ppath, const char* pfilename, NiFile::OpenMode accessmode);
    // FUNCTION PC1.2.1 0x00450AE0 XB1.2.1 0x82170610 PC1.2 0x00450CA0 PC1.1 0x0044BAA0 PC1.0 0x0044BBB0 XB1.0 ?.
    ~TESFile();
    // Opens the file.
    // Opens the file, falling back to the .tes extension to report the error.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004515B0 XB1.2.1 0x82170840 PC1.2 0x00451770 PC1.1 0x0044C100 PC1.0 0x0044C240 XB1.0 ?.
    bool OpenTES(const char* ppath, const char* pfilename, NiFile::OpenMode accessmode, bool lock);
    // Validates the header.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00451A60 XB1.2.1 0x82170C60 PC1.2 0x00451C20 PC1.1 0x0044C510 PC1.0 0x0044C650 XB1.0 ?.
    TES_RETURN_CODE LoadTESInfo();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FA50 XB1.2.1 ? PC1.2 0x0044FC30 PC1.1 0x0044A590 PC1.0 0x0044A700 XB1.0 ?.
    void SetDeletedFormTimeAtLoad(const _FILETIME& apTime);
    // Closes the file; a file written under a temporary name replaces the original.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004507D0 XB1.2.1 0x82170AA0 PC1.2 0x00450990 PC1.1 0x0044B420 PC1.0 0x0044B530 XB1.0 ?.
    bool CloseTES();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00450430 XB1.2.1 0x821720B0 PC1.2 0x004505F0 PC1.1 0x0044B270 PC1.0 0x0044B3D0 XB1.0 ?.
    void CloseAllOpenGroups();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00451000 XB1.2.1 0x82172748 PC1.2 0x004511C0 PC1.1 0x0044BC00 PC1.0 0x0044BD10 XB1.0 ?.
    void ClearThreadSafeFiles();
    // Copy of the file for the given thread, opened on first use.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 F0x0055E000 XB1.2.1 ? PC1.2 F0x004E8670 PC1.1 F0x00469F90 PC1.0 F0x006E0F60 XB1.0 ?.
    TESFile* GetThreadSafeFileForThread(UInt32 aiThreadID);
public:
    // Returns the type of the current subrecord.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004510B0 XB1.2.1 0x821716A0 PC1.2 0x00451270 PC1.1 0x0044BBB0 PC1.0 0x0044BCC0 XB1.0 ?.
    CHUNK_ID GetTESChunk();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FAA0 XB1.2.1 ? PC1.2 0x0044FC80 PC1.1 0x0044A620 PC1.0 0x0044A7A0 XB1.0 ?.
    bool GetMaster();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetMaster(bool abMaster);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetThreadSafeParent(TESFile* apFile);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FAF0 XB1.2.1 ? PC1.2 0x0044FCD0 PC1.1 0x0044A680 PC1.0 0x0044A800 XB1.0 ?.
    bool GetActive();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FAB0 XB1.2.1 ? PC1.2 0x0044FC90 PC1.1 0x0044A630 PC1.0 0x0044A7B0 XB1.0 ?.
    bool GetOptimizedFile();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FAC0 XB1.2.1 ? PC1.2 0x0044FCA0 PC1.1 0x0044A640 PC1.0 0x0044A7C0 XB1.0 ?.
    bool GetChecked();
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FAD0 XB1.2.1 0x8263DA48 PC1.2 0x0044FCB0 PC1.1 0x0044A650 PC1.0 0x0044A7D0 XB1.0 ?.
    void SetChecked(bool checked);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FB00 XB1.2.1 ? PC1.2 0x0044FCE0 PC1.1 0x0044A690 PC1.0 0x0044A810 XB1.0 ?.
    void SetActive(bool active);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FDD0 XB1.2.1 ? PC1.2 0x0044FFB0 PC1.1 0x0044A610 PC1.0 0x0044A790 XB1.0 ?.
    UInt32 GetMasterCount();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<char*>* GetMasterList();
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<_ULARGE_INTEGER*>* GetMasterDataList();
public:
    // Converts the last write time to local system time.
    void GetLastWriteTime(struct _SYSTEMTIME* apTime);
    // Name src: OR PDB
    void GetLastWriteTime(_FILETIME*);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FB20 XB1.2.1 ? PC1.2 0x0044FD00 PC1.1 0x0044A6C0 PC1.0 0x0044A840 XB1.0 ?.
    void SetCompileIndex(UInt32 aiIndex);
protected:
    // Frees the buffer at 414.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FB60 XB1.2.1 0x82172478 PC1.2 0x0044FD40 PC1.1 0x0044A700 PC1.0 0x0044A880 XB1.0 ?.
    void FreeDecompressedBuffer();
public:
    // Entry of the list at 3E0 at a 1-based index.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FD90 XB1.2.1 ? PC1.2 0x0044FF70 PC1.1 0x0044A940 PC1.0 0x0044AAB0 XB1.0 ?.
    char* GetIndexName(UInt32 index);
    // Master file at a 1-based index, null when out of range.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FD60 XB1.2.1 ? PC1.2 0x0044FF40 PC1.1 0x0044A5E0 PC1.0 0x0044A750 XB1.0 ?.
    TESFile* GetIndexFile(UInt32 index);
    UInt32 ResolveFileFormID(UInt32 id);
    bool GetFileFormID(UInt32 runtimeID, UInt32& fileID);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004504B0 XB1.2.1 0x82172418 PC1.2 0x00450670 PC1.1 0x0044AD20 PC1.0 0x0044AE90 XB1.0 ?.
    bool IsFileVersionTooHigh();
protected:
    // Frees the master name and size lists.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FBC0 XB1.2.1 0x82170760 PC1.2 0x0044FDA0 PC1.1 0x0044A7B0 PC1.0 0x0044A920 XB1.0 ?.
    void ClearMasterLists();
public:
    // Resolves the master names against the loaded files. False when one is missing.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FC70 XB1.2.1 0x82171030 PC1.2 0x0044FE50 PC1.1 0x0044A860 PC1.0 0x0044A9D0 XB1.0 ?.
    bool GenIndexTable(BSSimpleList<TESFile*>* pFileList, bool showerror);
    // True when a master's size on disk differs from the recorded one.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FDE0 XB1.2.1 0x82171140 PC1.2 0x0044FFC0 PC1.1 0x0044A970 PC1.0 0x0044AAE0 XB1.0 ?.
    bool MastersChanged();
    // Load order index of the file.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FB50 XB1.2.1 ? PC1.2 0x0044FD30 PC1.1 0x0044A6F0 PC1.0 0x0044A870 XB1.0 ?.
    UInt32 GetCompileIndex() const;
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00451A40 XB1.2.1 ? PC1.2 0x00451C00 PC1.1 0x0044C4F0 PC1.0 0x0044C630 XB1.0 ?.
    bool OpenTES(NiFile::OpenMode accessmode, bool lock);
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00451460 XB1.2.1 0x82171540 PC1.2 0x00451620 PC1.1 0x0044BFD0 PC1.0 0x0044C110 XB1.0 ?.
    bool SetOffset(UInt32 newoffset);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x004511C0 XB1.2.1 0x82171628 PC1.2 0x00451380 PC1.1 0x0044BD00 PC1.0 0x0044BE10 XB1.0 ?.
    ENUM_FORM_ID GetTESForm();
    // Writes the record of a form to the file. Returns 0 on success.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00450A10 XB1.2.1 0x82171DB8 PC1.2 0x00450BD0 PC1.1 0x0044BA40 PC1.0 0x0044BB50 XB1.0 ?.
    TES_RETURN_CODE AddFormA(TESForm* apForm);
    // Starts a group record.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004501F0 XB1.2.1 0x82171ED0 PC1.2 0x004503B0 PC1.1 0x0044B020 PC1.0 0x0044B1C0 XB1.0 ?.
    void StartGroup(FORM* apNewGroupData);
    // An open group while reading.
    // Pushes a copy of a group header.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FF50 XB1.2.1 ? PC1.2 0x00450130 PC1.1 0x0044AC80 PC1.0 0x0044ADF0 XB1.0 ?.
    void OpenGroup(FORM* apGroupData);
private:
    // Writes raw bytes to the file. Returns the error state.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x00450190 XB1.2.1 0x82171E50 PC1.2 0x00450350 PC1.1 0x0044AC20 PC1.0 0x0044AD90 XB1.0 ?.
    TES_RETURN_CODE EasyWrite(void* data, UInt32 size);
public:
    // Finishes the innermost group being written.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00450250 XB1.2.1 ? PC1.2 0x00450410 PC1.1 0x0044B080 PC1.0 0x0044B240 XB1.0 ?.
    void EndGroup();
    // Closes the groups that do not hold a form and opens the ones it needs.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004502C0 XB1.2.1 0x821722E0 PC1.2 0x00450480 PC1.1 0x0044B0F0 PC1.0 0x0044B2D0 XB1.0 ?.
    void StartAndEndGroupsForForm(TESForm* apForm);
    // Rewinds to the start of the file and optionally reads the first record.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004512A0 XB1.2.1 0x82171210 PC1.2 0x00451460 PC1.1 0x0044BE30 PC1.0 0x0044BF40 XB1.0 ?.
    void TESRewind(bool getform);
    // Pops the innermost group.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FFA0 XB1.2.1 ? PC1.2 0x00450180 PC1.1 0x0044ACD0 PC1.0 0x0044AE40 XB1.0 ?.
    void CloseGroup();
    // Writes a deleted-record stub for the form.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00450980 XB1.2.1 ? PC1.2 0x00450B40 PC1.1 0x0044B9B0 PC1.0 0x0044BAC0 XB1.0 ?.
    TES_RETURN_CODE StartForm(TESForm* apForm);
    // Reads the data of the current subrecord.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00450C20 XB1.2.1 0x82171808 PC1.2 0x00450DE0 PC1.1 0x0044B5C0 PC1.0 0x0044B6D0 XB1.0 ?.
    bool GetChunkData(void* pdata, UInt32 maxSize);
    // Reads the current subrecord into one value of its size. Instantiated in TESFile.cpp.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x004510E0 XB1.2.1 ? PC1.2 0x004512A0 PC1.1 0x0044BBE0 PC1.0 0x0044BCF0 XB1.0 ?.
#ifdef XENON
    // Xbox: records are little-endian, so the typed read swaps the value in place.
    template <class T> bool GetChunkData(T& apData)
    {
        bool bResult = GetChunkData(&apData, sizeof(T));
        if (sizeof(T) == 4)
            NiEndian::Swap32((char*)&apData, 1);
        else if (sizeof(T) == 2)
            NiEndian::Swap16((char*)&apData, 1);
        return bResult;
    }
#else
    template <class T> bool GetChunkData(T& apData);
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char* GetFilename() { return m_Filename; }
    const char* GetDescription() const { return cSummary.c_str(); }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void ClearCurrentChunk();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00450A80 XB1.2.1 0x82171FF0 PC1.2 0x00450C40 PC1.1 0x0044AFD0 PC1.0 0x0044B170 XB1.0 ?.
    UInt32 CloseForm();
    // Starts reading the record of a form.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x00451210 XB1.2.1 0x82171D40 PC1.2 0x004513D0 PC1.1 0x0044BD50 PC1.0 0x0044BE60 XB1.0 ?.
    void LoadForm(TESForm* apForm);
    // Moves to the next subrecord.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FEA0 XB1.2.1 0x821716F0 PC1.2 0x00450080 PC1.1 0x0044AA80 PC1.0 0x0044ABF0 XB1.0 ?.
    bool NextChunk();
    // Outermost master of the parent chain, or 0 for a file with no parent.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FB90 XB1.2.1 ? PC1.2 0x0044FD70 PC1.1 0x0044A730 PC1.0 0x0044A8B0 XB1.0 ?.
    TESFile* GetThreadSafeParent();
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004520F0 XB1.2.1 0x821726A0 PC1.2 0x004522B0 PC1.1 0x0044CB40 PC1.0 0x0044CC80 XB1.0 ?.
    TESFile* GetThreadSafeFile();
    // Seeks the record of a form.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00451920 XB1.2.1 0x82172130 PC1.2 0x00451AE0 PC1.1 0x0044C3D0 PC1.0 0x0044C510 XB1.0 ?.
    bool FindForm(TESForm* apForm);
    // Moves to the next record.
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x004518B0 XB1.2.1 0x82171358 PC1.2 0x00451A70 PC1.1 0x0044C360 PC1.0 0x0044C4A0 XB1.0 ?.
    bool NextForm(bool abSkipIgnored);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00451580 XB1.2.1 ? PC1.2 0x00451740 PC1.1 0x0044C0D0 PC1.0 0x0044C210 XB1.0 ?.
    bool NextGroup();
    // Stops reading the subrecords of the current record.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00451160 XB1.2.1 0x821712A8 PC1.2 0x00451320 PC1.1 0x0044BCA0 PC1.0 0x0044BDB0 XB1.0 ?.
    void TESRewindChunk();
protected:
    // Reads the header of the next record and remaps its form ID to the load order.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00450080 XB1.2.1 0x82171A38 PC1.2 0x00450260 PC1.1 0x0044AB30 PC1.0 0x0044ACC0 XB1.0 ?.
    bool ReadFormHeader();
public:
    // Seeks past the current record and reads the header of the next one.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00451310 XB1.2.1 0x82171408 PC1.2 0x004514D0 PC1.1 0x0044BE90 PC1.0 0x0044BFA0 XB1.0 ?.
    bool GetNextForm();
protected:
    // Reads the header of the next subrecord, from the file or the decompressed record.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00450F10 XB1.2.1 0x82171BE0 PC1.2 0x004510D0 PC1.1 0x0044B8C0 PC1.0 0x0044B9D0 XB1.0 ?.
    bool ReadChunkHeader();
    // Decompresses the current record into the buffer at 414.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x00450550 XB1.2.1 0x821724C8 PC1.2 0x00450710 PC1.1 0x0044ADB0 PC1.0 0x0044AF20 XB1.0 ?.
    void DecompressCurrentForm();
public:
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0044FFF0 XB1.2.1 ? PC1.2 0x004501D0 PC1.1 0x0044A750 PC1.0 0x0044A8D0 XB1.0 ?.
    void SetFile(BSFile* apFile);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x00738500 XB1.2.1 ? PC1.2 F0x00694900 PC1.1 0x0044A7A0 PC1.0 F0x00772FC0 XB1.0 ?.
    bool AddAuxBuffer(UInt32 aiMinIndex, UInt32 aiMaxIndex);

protected:
    TES_RETURN_CODE m_lastError;                        // 000. Name src: OR PDB
    TESFile* pThreadSafeParent;                         // 004. Name src: OR PDB
    NiTPointerMap<UInt32, TESFile*>* pThreadSafeFileMap; // 008. Name src: OR PDB
private:
    void ReleaseFileStream();
    BSFile* m_pLockedFile;                              // 00C file being written under a temporary name. Name src: OR PDB
    BSFile* m_pFile;                                    // 010 open file. Name src: OR PDB
public:
    UInt32 pad014[2];  // 014. Name src: inferred
private:
    char m_Filename[0x104];                             // 01C. Name src: OR PDB
    char m_Path[0x104];                                 // 120. Name src: OR PDB
    char* m_pBuffer;                                    // 224. Name src: OR PDB
    UInt32 m_uiBufferAllocSize;                         // 228 initialized from uiTESBufferSize. Name src: OR PDB
    UInt32 m_firstCellOffset;                           // 22C. Name src: OR PDB
    UInt32 m_currCellOffset;                            // 230. Name src: OR PDB
    TESObjectCELL* m_pCurrCell;                         // 234. Name src: OR PDB
    UInt32 m_currRefOffset;                             // 238. Name src: OR PDB
protected:
    // Defined in TESFile.cpp. Name src: OR PDB
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool IsCurrentFormCompressed();
private:
    FORM m_currentform;                                 // 23C. Name src: OR PDB
    CHUNK_ID m_currentchunkID;                          // 250. Name src: OR PDB
    UInt32 m_actualChunkSize;                           // 254. Name src: OR PDB
    UInt32 m_filesize;                                  // 258. Name src: OR PDB
    UInt32 m_fileoffset;                                // 25C. Name src: OR PDB
    UInt32 m_formoffset;                                // 260. Name src: OR PDB
    UInt32 m_chunkoffset;                               // 264. Name src: OR PDB
    FORM m_saveform;                                    // 268. Name src: OR PDB
    UInt32 m_saveformoffset;                            // 27C. Name src: OR PDB
    UInt32 m_savechunkoffset;                           // 280. Name src: OR PDB
    BSSimpleList<FORM_GROUP*> m_grouplist;              // 284 open groups, innermost first. Name src: OR PDB
    bool bHasGroups;                                    // 28C. Name src: OR PDB
    _WIN32_FIND_DATAA m_FileInfo;                       // 290. Name src: OR PDB
    FILE_HEADER fileHeaderInfo;                         // 3D0. Name src: OR PDB
public:
private:
    UInt32 m_Flags;                                     // 3DC. Name src: OR PDB
    BSSimpleList<char*> listMasters;                    // 3E0. Name src: OR PDB
    BSSimpleList<_ULARGE_INTEGER*> listMastersData;              // 3E8 recorded size of each master, low and high. Name src: OR PDB
    UInt32 iMasterCount;                                // 3F0. Name src: OR PDB
    TESFile** m_pMasterPtrs;                            // 3F4. Name src: OR PDB
    _FILETIME DeletedFormTime;                          // 3F8. Name src: OR PDB
    UInt32 cCompileIndex;                               // 400. Name src: OR PDB
    BSStringT<char> cCreatedBy;                         // 404. Name src: OR PDB
    BSStringT<char> cSummary;                           // 40C. Name src: OR PDB
    char* pDecompressedFormBuffer;                      // 414. Name src: OR PDB
    UInt32 iDecompressedFormBufferSize;                 // 418. Name src: OR PDB
public:
#ifdef XENON
    bool bCached;                                       // 41C opened from the cache: partition. Name src: inferred
    bool bInFileCache;                                  // 41D listed in the file cache. Name src: inferred
    // Reopens a file read from the cache: partition from the disc before the cache rewrites it.
    // Name src: inferred.
    // FUNCTION PC1.2.1 - XB1.2.1 0x82172B70 PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    void ReopenFromDisc();
#endif
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    BSSimpleList<FORM_GROUP*>* GetGroupList();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool GetHasGroups() { return bHasGroups; }
private:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetFlags() { return m_Flags; }
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    LANGUAGE GetFileLanguage();
    // Name + args src: OR PDB
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetFileLanguage(LANGUAGE aeLanguage);
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    FORM* GetFormData() { return &m_currentform; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    char* GetPath() { return m_Path; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    _WIN32_FIND_DATAA* GetFileData() { return &m_FileInfo; }
public:
    // Name src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    UInt32 GetOffset() { return m_fileoffset; }
};

// Name src: OR PDB. Args src: FNV PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESForm::LoadForm(TESFile* apFile)
{
    apFile->LoadForm(this);
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void TESFile::SetMaster(bool abMaster)
{
    if (abMaster) m_Flags |= 1; else m_Flags &= ~1;
}

#endif
