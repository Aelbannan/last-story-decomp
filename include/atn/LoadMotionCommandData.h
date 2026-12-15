#ifndef ATN_LOADMOTIONCOMMANDDATA_H
#define ATN_LOADMOTIONCOMMANDDATA_H

#include "atn/LoadCore.h"
#include "atn/LoadScene.h"

#define ATN_LMCD_JOIN(a, b) a##b
extern "C" void fn_80041C0C(gmk::ItemSlotAnime* entry, int flag);
extern "C" void ATN_LMCD_JOIN(__dt, __Q23gmk13RainDropsElemFv)(gmk::ItemSlotAnime* entry, int flag);
extern "C" void fn_802375C4(gmk::ItemSlotAnime* entry, int flag);
extern "C" void __destroy_new_array(gmk::ItemSlotAnime* entries,
                                     void (*destroyEntry)(gmk::ItemSlotAnime*, int));

namespace atn {

struct MotionCommandSub;

typedef void (*MotionCommandCallback)(MotionCommandSub* sub, char* buffer, unsigned int size);

struct MotionCommandPoseHolder {
    unsigned int mPad00;            // +0x00
    unsigned int mPad04;            // +0x04
    SceneExtraInner* mInner;        // +0x08

    ~MotionCommandPoseHolder() {
        if (mInner != 0) {
            if (mInner != 0) {
                static_cast<SceneExtraObject&>(*mInner).ReleaseExtra();
            }
        }
    }
};

struct MotionCommandEntryHolderA {
    unsigned int mCount;              // +0x00
    unsigned int mPad04;              // +0x04
    gmk::ItemSlotAnime* mEntries;     // +0x08

    ~MotionCommandEntryHolderA() {
        if (mEntries != 0) {
            __destroy_new_array(mEntries, &fn_802375C4);
        }
    }
};

struct MotionCommandEntryHolderB {
    unsigned int mCount;              // +0x00
    unsigned int mPad04;              // +0x04
    gmk::ItemSlotAnime* mEntries;     // +0x08

    ~MotionCommandEntryHolderB() {
        if (mEntries != 0) {
            __destroy_new_array(mEntries, &ATN_LMCD_JOIN(__dt, __Q23gmk13RainDropsElemFv));
        }
    }
};

struct MotionCommandEntryHolderC {
    unsigned int mCount;              // +0x00
    unsigned int mPad04;              // +0x04
    gmk::ItemSlotAnime* mEntries;     // +0x08

    ~MotionCommandEntryHolderC() {
        if (mEntries != 0) {
            __destroy_new_array(mEntries, &fn_80041C0C);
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
