#ifndef ATN_LOADMOTIONCOMMANDDATA_H
#define ATN_LOADMOTIONCOMMANDDATA_H

#include "atn/LoadCore.h"
#include "atn/LoadScene.h"

extern "C" void fn_80041C0C(gmk::ItemSlotAnime* entry, int flag);
extern "C" void fn_800EF73C(gmk::ItemSlotAnime* entry, int flag);
extern "C" void fn_802375C4(gmk::ItemSlotAnime* entry, int flag);

namespace atn {

struct MotionCommandSub;

typedef void (*MotionCommandCallback)(MotionCommandSub* sub, char* buffer, unsigned int size);

struct MotionCommandPoseHolder {
    unsigned int mPad00;            // +0x00
    unsigned int mPad04;            // +0x04
    SceneExtraInner* mInner;        // +0x08

    ~MotionCommandPoseHolder() {
        if (mInner != 0) {
            SceneExtraObject* object = static_cast<SceneExtraObject*>(mInner);
            object->ReleaseExtra();
        }
    }
};

struct MotionCommandEntryHolderA {
    unsigned int mCount;              // +0x00
    unsigned int mPad04;              // +0x04
    gmk::ItemSlotAnime* mEntries;     // +0x08

    ~MotionCommandEntryHolderA() {
        if (mEntries != 0) {
            gmk::DestroyEntryArray(mEntries, &fn_802375C4);
        }
    }
};

struct MotionCommandEntryHolderB {
    unsigned int mCount;              // +0x00
    unsigned int mPad04;              // +0x04
    gmk::ItemSlotAnime* mEntries;     // +0x08

    ~MotionCommandEntryHolderB() {
        if (mEntries != 0) {
            gmk::DestroyEntryArray(mEntries, &fn_800EF73C);
        }
    }
};

struct MotionCommandEntryHolderC {
    unsigned int mCount;              // +0x00
    unsigned int mPad04;              // +0x04
    gmk::ItemSlotAnime* mEntries;     // +0x08

    ~MotionCommandEntryHolderC() {
        if (mEntries != 0) {
            gmk::DestroyEntryArray(mEntries, &fn_80041C0C);
        }
    }
};

struct MotionCommandSub {
    MotionCommandPoseHolder mPoseHolder;     // +0x00
    MotionCommandEntryHolderA mHolderA;      // +0x0C
    MotionCommandEntryHolderB mHolderB;      // +0x18
    MotionCommandEntryHolderC mHolderC;      // +0x24
};

class LoadMotionCommandData : public LoadCore {
public:
    virtual ~LoadMotionCommandData();
    virtual void VFunc01();

    unsigned int mCount;              // +0x5C
    MotionCommandCallback mCallback;  // +0x60
    char* mField64;                   // +0x64
    MotionCommandSub mSub;            // +0x68
};

} // namespace atn

#endif // ATN_LOADMOTIONCOMMANDDATA_H
