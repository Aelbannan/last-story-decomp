#ifndef AIMANAGER_H
#define AIMANAGER_H

#include "atn/LoadHandle.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Task.h"

class AIManager : public atn::Task {
public:
    virtual ~AIManager();
    virtual bool Query();
    virtual void Draw();

    struct Handle : public atn::LoadHandle {
        virtual void VFunc01(const char* name);
    };

    struct BufferCore {
        char* mData;      // +0x00
        int mCount;       // +0x04

        ~BufferCore() {
            if (mData != 0) {
                mCount = mCount - (int)(mCount - mCount + mCount);
                delete mData;
            }
        }
    };

    struct BufferMid {
        BufferCore mCore;
    };

    struct Buffer {
        BufferMid mMid;
    };

    struct Entry {
        unsigned char mReserved[0x34];

        ~Entry();
    };

    struct EntryArrayCore {
        unsigned int mReserved;  // +0x00
        Entry mEntries[16];      // +0x04
    };

    struct EntryArray {
        EntryArrayCore mCore;
    };

private:
    unsigned char mReserved48[0x14];  // +0x48
    Handle mHandle5C;                 // +0x5C
    Handle mHandle64;                 // +0x64
    Buffer mBuffer6C;                 // +0x6C
    unsigned char mReserved74[0x1C];  // +0x74
    int mField90;                     // +0x90
    float mField94;                   // +0x94
    int mField98;                     // +0x98
    unsigned char mReserved9C[0x40];  // +0x9C
    int mFieldDC;                     // +0xDC
    EntryArray mArrayE0;              // +0xE0
    unsigned char mReserved424[0x68]; // +0x424
    EntryArray mArray48C;             // +0x48C
    unsigned char mReserved7D0[0xC];  // +0x7D0
    atn::MindowsScopePtr mFolder;     // +0x7DC
};

extern AIManager* lbl_8087EE68;  // the original name is unknown

#endif  // AIMANAGER_H
