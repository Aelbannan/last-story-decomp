#ifndef GIMMICKMANAGER_H
#define GIMMICKMANAGER_H

#include "Event/PoseData.h"
#include "atn/Task.h"
#include "gmk/ItemSlotAnime.h"

namespace gmk {
extern atn::Task* gShakeCameraScriptObject;
}

extern "C" {
extern unsigned int lbl_8087F4A0;

void fn_800897D8(atn::Task* task, atn::Task* script);
void fn_803EDF7C(gmk::ItemSlotAnime* entry, int flag);
}

struct GimmickShakeMember {
    atn::Task* mScript;

    ~GimmickShakeMember() {
        if (mScript != 0 && gmk::gShakeCameraScriptObject != 0) {
            fn_800897D8(gmk::gShakeCameraScriptObject, mScript);
        }
    }
};

class GimmickTaskBase : public atn::Task {
public:
    void SetFlag4() { mFlags |= 4; }
    bool IsPaused() const { return (mFlags & 2) == 2; }

    unsigned char mPad48[0x14];
    GimmickTaskBase* mNext5C;
};

struct GimmickExtraOwner {
    int mField0;
    Event::PoseExtraOwner* mExtra;

    ~GimmickExtraOwner() {
        if (mExtra != 0) {
            mExtra->ReleaseExtra();
        }
        mExtra = 0;
        mField0 = 0;
    }
};

struct GimmickEntryHolder {
    unsigned char mPad00[8];
    gmk::ItemSlotAnime* mEntries;

    ~GimmickEntryHolder() {
        if (mEntries != 0) {
            gmk::DestroyEntryArray(mEntries, &fn_803EDF7C);
        }
    }
};

class GimmickManager : public atn::Task {
public:
    virtual ~GimmickManager();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

private:
    GimmickTaskBase* mField48;    // +0x48
    unsigned int mField4C;        // +0x4C
    unsigned int mField50;        // +0x50
    unsigned int mField54;        // +0x54
    unsigned int mField58;        // +0x58
    GimmickEntryHolder mHolder5C; // +0x5C
    GimmickTaskBase* mField68;    // +0x68
    int mField6C;                 // +0x6C
    GimmickShakeMember mShake70;  // +0x70
    int mField74;                 // +0x74
    GimmickExtraOwner mOwner78;   // +0x78
    GimmickTaskBase* mTask80;     // +0x80
    GimmickTaskBase* mTask84;     // +0x84
    int mState88;                 // +0x88
};

#endif  // GIMMICKMANAGER_H
