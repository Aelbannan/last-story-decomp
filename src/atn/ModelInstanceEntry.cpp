#include "atn/ModelInstance.h"

#include <stdio.h>
#include <string.h>

#include "atn/Crc.h"
#include "atn/Csv.h"
#include "atn/File.h"
#include "atn/MemoryManager.h"
#include "atn/StringUtil.h"
#include "std/basic_string.h"
#include "std/vector.h"

namespace atn {

namespace {

typedef std::vector<ModelInstanceEntry*> EntryList;

// The name is descriptive.
inline EntryList& GetEntryList() {
    static EntryList list;
    return list;
}

}  // namespace

inline ModelInstanceEntry::ModelInstanceEntry(const char* name) : mUnk008(0), mUnk00C(0), mRefCount(0) {
    std::string leaf = FileGetLeaf(name);
    mHandle.VFunc01(leaf.c_str());
    mNameCrc = crc32(leaf.c_str());
    mModel.mUnk098 = 0.00001f * (float)(mNameCrc & 0xFFFF);
}

ModelInstanceEntry* ModelInstanceEntry::fn_8009F788(const char* name) {
    std::string leaf = FileGetLeaf(name);
    unsigned int nameCrc = crc32(leaf.c_str());
    for (EntryList::iterator it = GetEntryList().begin(); it != GetEntryList().end(); ++it) {
        ModelInstanceEntry* entry = *it;
        if (entry != 0 && nameCrc == entry->mNameCrc) {
            return entry;
        }
    }
    ModelInstanceEntry* entry = new (MEMORY_TAG_6, "", "", 0) ModelInstanceEntry(name);
    bool isStored = false;
    for (EntryList::iterator it = GetEntryList().begin(); it != GetEntryList().end(); ++it) {
        if (*it == 0) {
            *it = entry;
            isStored = true;
            break;
        }
    }
    if (!isStored) {
        GetEntryList().push_back(entry);
    }
    return entry;
}

void ModelInstanceEntry::fn_8009FE24() {
    for (EntryList::iterator it = GetEntryList().begin(); it != GetEntryList().end(); ++it) {
        if (*it != 0 && (*it)->mRefCount == 0) {
            delete *it;
            *it = 0;
        } else if (*it != 0) {
            if (!(*it)->fn_8009FFCC() && (*it)->mModel.mUnk20F_01) {
                (*it)->mModel.fn_80095CD0();
            }
        }
    }
}

int ModelInstanceEntry::fn_8009FFCC() {
    if (mUnk008 == 0) {
        if (mHandle.IsLoading()) {
            return 1;
        }
        fn_800A005C();
        mHandle.Release();
        mUnk008 = 1;
    }
    if (mUnk00C == 0) {
        if (mModel.IsLoading()) {
            return 1;
        }
        mUnk00C = 1;
    }
    return 0;
}

void ModelInstanceEntry::fn_800A005C() {
    CsvTab csv(mHandle.GetBuffer(), mHandle.GetSize());
    std::string folder = FileGetBranchPath(mHandle.GetName());
    do {
        const char* word = csv.GetNextCell();
        if (strcmp(word, "FOLDER") == 0) {
            folder = csv.GetNextCell();
        } else if (strcmp(word, "MODEL") == 0) {
            const char* first = csv.GetNextCell();
            char path[256];
            sprintf(path, "%s/%s", folder.c_str(), first);
            const char* second = csv.GetNextCell();
            if (strcmp(second, "") == 0) {
                mModel.LoadRequest(path, 0);
            } else {
                char secondPath[256];
                sprintf(secondPath, "%s/%s", folder.c_str(), second);
                mModel.LoadRequest(path, secondPath);
            }
        } else if (strcmp(word, "MODEL_LOD") == 0) {
            const char* first = csv.GetNextCell();
            char path[256];
            sprintf(path, "%s/%s", folder.c_str(), first);
            const char* second = csv.GetNextCell();
            char secondPath[256];
            sprintf(secondPath, "%s/%s", folder.c_str(), second);
            mModel.fn_80092F1C(path, secondPath, 0.6f * atof(csv.GetNextCell()));
        }
    } while (csv.NextLine());
}

}  // namespace atn
