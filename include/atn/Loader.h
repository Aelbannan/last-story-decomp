#pragma once
#ifndef ATN_LOADER_H
#define ATN_LOADER_H

#include "MemoryTag.h"
#include "atn/Crc.h"
#include "atn/File.h"
#include "atn/LoadCore.h"
#include "atn/Task.h"
#include "std/list.h"

#include <algorithm>

namespace atn {

// Writes the path under which the file is opened. The name is unknown.
void fn_8046D1EC(char* path, const char* name);  // 0x8046D1EC

// File loader thread, sizeof 0x4048. Primary vtable 0x8078FB78. Only the member used so far is listed.
class Loader : public Task {
public:
    virtual ~Loader();           // slot 0 0x8046D9B0
    virtual bool Query();        // slot 1 0x8046DD5C
    virtual void LoopExecute();  // slot 2 0x8046DD60
    virtual void Draw();         // slot 3 0x8046E058

    char* ReadFile(const char* name, int* size, int arg2);  // 0x8046DC5C
    void FreeFile(void* buffer);                            // 0x8046DD20
    bool fn_8046F4D4(const char* name);                     // 0x8046F4D4: is the file in one of the loaded archives

    // Predicate for the search in mRequests. The name is descriptive.
    class NameCrcEqual {
    public:
        explicit NameCrcEqual(unsigned int nameCrc) : mNameCrc(nameCrc) {}
        bool operator()(const LoadCore* core) const { return mNameCrc == core->mNameCrc; }

    private:
        unsigned int mNameCrc;  // +0x00
    };

    // Sorted by the CRC of the name. The capacity follows from the next member. The name is descriptive.
    struct CoreList {
        unsigned int mCount;      // +0x0000
        LoadCore* mCores[0xFA0];  // +0x0004
    };

    LoadCore* fn_8046F834(const CoreList& list, unsigned int nameCrc);  // 0x8046F834: null if there is none
    bool fn_8046C3FC(LoadCore* core);                                   // 0x8046C3FC: starts reading the file
    void fn_8046F5CC(LoadCore* core);                                   // 0x8046F5CC: adds it to mCores

    // File that is loaded or loading, null if there is none. Inlined in Request; the name is descriptive.


    // Out of line once for each type of file (0x80470604, 0x80472A9C, 0x80478518 and others). With share, a file
    // that is already loaded or loading is used again. The name is descriptive.
    template <class T>
    T* Request(const char* name, int share);
    void fn_8046EED8();                                     // 0x8046EED8: freezes the task at +0x3EE0

    static Loader* GetInstance() { return sInstance; }  // 0x8020A3E4, name descriptive

    static Loader* sInstance;  // 0x8087F518

    CoreList mCores;                 // +0x0048
    std::list<LoadCore*> mRequests;  // +0x3ECC: files that are being read
    int mUnk3ED8;                    // +0x3ED8
    int mUnk3EDC;                    // +0x3EDC: set when a core file is no longer referenced
    unsigned char mUnk3EE0[0x14];    // +0x3EE0: unknown
    int mUnk3EF4;                    // +0x3EF4: tested before fn_8046EED8
};

template <class T>
T* Loader::Request(const char* name, int share) {
    char path[0x100];
    fn_8046D1EC(path, name);
    fn_8006A950(path);
    fn_8006B404(path);
    unsigned int nameCrc = crc32(path);
    LoadCore* core = 0;
    if (share != 0) {
        std::list<LoadCore*>::iterator it =
            std::find_if(mRequests.begin(), mRequests.end(), NameCrcEqual(nameCrc));
        std::list<LoadCore*>::iterator last = mRequests.end();
        if (it != last && (*it)->mFlag05 == 0) {
            core = *it;
        } else {
            core = fn_8046F834(mCores, nameCrc);
        }
    }
    if (core == 0) {
        core = new (MEMORY_TAG_2, "", "", 0) T(path);
        if (fn_8046C3FC(core)) {
            mRequests.push_back(core);
        } else {
            core->SetState(4);
            fn_8046F5CC(core);
        }
    } else {
        core->AddRef();
    }
    return (T*)core;
}

}  // namespace atn

#endif  // ATN_LOADER_H
