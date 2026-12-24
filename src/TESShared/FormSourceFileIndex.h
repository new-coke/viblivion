#ifndef TESSHARED_FORMSOURCEFILEINDEX_H
#define TESSHARED_FORMSOURCEFILEINDEX_H

#include <unordered_map>
#include "TESShared/BSSimpleList.h"

class TESFile;
class TESForm;

// The file compiler assigns all slots before loading its first record. A slot
// above every slot in a form's history therefore belongs to a new provider.
class FormSourceFileIndex
{
public:
    explicit FormSourceFileIndex(bool initialLoad);
    ~FormSourceFileIndex();
    FormSourceFileIndex(const FormSourceFileIndex&) = delete;
    FormSourceFileIndex& operator=(const FormSourceFileIndex&) = delete;

    static thread_local FormSourceFileIndex* current;
    static void Forget(TESForm* form);
    bool TryAppend(TESForm* form, BSSimpleList<TESFile*>& head, TESFile* file);
    TESFile* LastFile(TESForm* form) const;

private:
    struct History
    {
        BSSimpleList<TESFile*>* tail;
        UInt32 highestSlot;
    };
    std::unordered_map<TESForm*, History> histories;
    FormSourceFileIndex* previous;
};

#endif
