#pragma once
#ifndef ATN_LOADER_H
#define ATN_LOADER_H

#include "MemoryTag.h"
#include "atn/Crc.h"
#include "atn/File.h"
#include "atn/LoadCore.h"
#include "atn/MindowsScopePtr.h"
#include "atn/PackFile.h"
#include "atn/Task.h"
#include "atn/static_string.h"
#include "atn/static_vector.h"
#include "std/basic_string.h"
#include "std/list.h"

#include <algorithm>
#include <revolution/DVD.h>

namespace atn {

class D2A_Task;
class FileList;

// Writes the path under which the file is opened. The name is unknown.
void fn_8046D1EC(char* path, const char* name);  // 0x8046D1EC

// Loads the files of the game, sizeof 0x4048. Primary vtable 0x8078FB70.
// Member names without a source in their comment are descriptive.
class Loader : public Task {
public:
    static Loader* SetTask(Task* parent);  // 0x8046D7D8
    explicit Loader(Task* parent);         // 0x8046D84C
    virtual ~Loader();           // slot 0 0x8046D9B0
    virtual bool Query();        // slot 1 0x8046DD5C
    virtual void LoopExecute();  // slot 2 0x8046DD60
    virtual void Draw();         // slot 3 0x8046E058

    void fn_8046DBF8(char* dest, const char* name);         // 0x8046DBF8: copies the name with "_jp" for "_xx"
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
    typedef static_vector<LoadCore*, 0xFA0> CoreList;

    // Order of mCores. The name is descriptive.
    struct NameCrcLess {
        bool operator()(const LoadCore* a, const LoadCore* b) const { return a->mNameCrc < b->mNameCrc; }
    };

    void OutputLog(const char* path);  // not in the game; the name is in LastWorld_tools.rso
    LoadCore* fn_8046F834(const CoreList& list, unsigned int nameCrc);  // 0x8046F834: null if there is none
    bool fn_8046C3FC(LoadCore* core);                                   // 0x8046C3FC: starts reading the file
    void fn_8046F5CC(LoadCore* core);                                   // 0x8046F5CC: adds it to mCores

    // File that has to wait until the archive with it is loaded. The name is in LastWorld_tools.rso.
    struct PreloadWaitFile {
        PreloadWaitFile(PackFile* pack, LoadCore* core, const char* name, int index)
            : mPack(pack), mCore(core), mName(name), mIndex(index) {}

        PackFile* GetPack() const { return mPack; }  // inlined in 0x8046DD60, the name is descriptive

        PackFile* mPack;                  // +0x00
        LoadCore* mCore;                  // +0x04
        static_string<0x40, char> mName;  // +0x08
        int mIndex;                       // +0x48: number of the file in the archive
    };

    // Is a file in mWaitFiles? Inlined in 0x8046DD60, the name is descriptive.
    bool IsWaiting(const LoadCore* core) {
        for (std::list<PreloadWaitFile>::iterator it = mWaitFiles.begin(); it != mWaitFiles.end(); ++it) {
            if (it->mCore == core) {
                return true;
            }
        }
        return false;
    }

    // The part for the disc drive, in LoaderDVD.cpp.
    void fn_8046C1C8();                                                               // 0x8046C1C8: ends the reads
    void fn_8046C2D4(PackFile* pack, LoadCore* core, const char* name, int index);  // 0x8046C2D4: from a loaded archive
    void fn_8046CBB0();                                                               // 0x8046CBB0: for the constructor
    void fn_8046CBBC();                                                               // 0x8046CBBC: for the destructor
    static bool fn_8046CBC0(const char* name);  // 0x8046CBC0: is the file on the disc

    // Out of line once for each type of file (0x80470604, 0x80472A9C, 0x80478518 and others). With share, a file
    // that is already loaded or loading is used again. The name is descriptive.
    template <class T>
    T* Request(const char* name, int share);
    void fn_8046EED8();                                     // 0x8046EED8: freezes the task at +0x3EE0

    void fn_8046E410();  // 0x8046E410: deletes the files without a reference and sorts mCores

    // The loading screen.
    void fn_8046EC7C();       // 0x8046EC7C: creates it
    bool fn_8046ECC8();       // 0x8046ECC8: is it not ready yet
    // 0x8046ECDC: shows it for the next frames; the argument adds the message for low batteries. The name is in
    // LastWorld_tools.rso.
    void SetNowLoading(int showBattery);

    // Archives.
    PackFile* LoadPreloadPack(const char* name, const char* headerName, int wait);  // 0x8046EF08, name descriptive: adds one to mPreloadPacks
    void AddFileSystemPack(const char* name, const char* headerName);  // inlined in 0x8046F014, name descriptive
    void LoadFileSystem();                         // 0x8046F014; the name is in LastWorld_tools.rso
    void fn_8046F2C4();                            // 0x8046F2C4: adds the ones of the directory "preload"
    PackFile* fn_8046F460(const char* name);       // 0x8046F460: searches mPreloadPacks
    // 0x8046F544: adds the names in a directory of the archives to the list and returns their number.
    int fn_8046F544(FileList* list, const char* path, const char* extension, unsigned int flags);

    // Both take sorted CRCs of names. The first adds a reference to each file and sets the CRC to 0 if it is not loaded,
    // the second one releases them.
    void fn_8046F8B8(unsigned int* nameCrcs, unsigned int count);  // 0x8046F8B8
    void fn_8046F96C(unsigned int* nameCrcs, unsigned int count);  // 0x8046F96C

    // Out of line in 0x8046CC90; the names are unknown.
    int fn_8046D184() const { return mAddTypeDirectory; }         // 0x8046D184
    int fn_8046D18C() const { return mUseTestDirectory; }         // 0x8046D18C
    const char* fn_8046D194() const { return mTestDirectory.c_str(); }  // 0x8046D194
    const std::string& fn_8046D1C4() const { return mOverrideDirectory; }  // 0x8046D1C4

    static Loader* Order() { return sInstance; }  // 0x8020A3E4, name in LastWorld_tools.rso, assigned by elimination
    static Loader* sInstance;  // 0x8087F518

    CoreList mCores;                 // +0x0048
    std::list<LoadCore*> mRequests;  // +0x3ECC: files that are being read
    int mDiscFirst;                  // +0x3ED8: files on the disc come before those in the archives
    int mCoreReleased;               // +0x3EDC: set when a core file is no longer referenced
    D2A_Task* mLoadingTask;          // +0x3EE0: layout of the loading screen (0x8046EC7C)
    int mLoadingScreenTime;          // +0x3EE4: frames for which the loading screen is shown
    int mLoadingSpeedUpWait;         // +0x3EE8: frames until the speed of the loading screen can be raised
    int mBatteryTested;              // +0x3EEC: the batteries were tested
    int mBatteryLow;                 // +0x3EF0: and are low
    int mUnk3EF4;                    // +0x3EF4: tested before fn_8046EED8
    int mUnk3EF8;                    // +0x3EF8
    std::string mUnk3EFC;            // +0x3EFC
    static_string<0x100, char> mTestDirectory;  // +0x3F08: directory whose files replace the others, "/test"
    int mUseTestDirectory;           // +0x4008: look in that directory
    int mAddTypeDirectory;           // +0x400C: add the directory of the file type to a name (0x8046CC90)
    std::string mOverrideDirectory;  // +0x4010: another directory whose files replace the others
    MindowsScopePtr mMindows;        // +0x401C
    std::list<PackFile*> mPreloadPacks;     // +0x4020: archives that are loaded as a whole
    std::list<PackFile*> mFileSystemPacks;  // +0x402C: archives that are read in parts
    std::list<PreloadWaitFile> mWaitFiles;  // +0x4038
    int mUnk4044;                    // +0x4044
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
