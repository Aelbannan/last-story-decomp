#ifndef ATN_LOADSCENE_H
#define ATN_LOADSCENE_H

#include "atn/LoadCore.h"

namespace gmk {
struct ItemSlotAnime;
void DestroyEntryArray(ItemSlotAnime* entries, void (*destroyEntry)(ItemSlotAnime*, int));
} // namespace gmk

extern "C" void fn_8004B338(gmk::ItemSlotAnime* entry, int flag);

namespace Event {

class PoseExtraOwner {
public:
    unsigned int mPad00[4]; // +0x00..+0x0F

    void ReleaseExtra();
};

} // namespace Event

namespace atn {

struct SceneExtraInner {
    unsigned int mWord; // +0x00
};

struct SceneExtraObject : Event::PoseExtraOwner, SceneExtraInner {
};

struct SceneExtraHolder {
    unsigned int mCount;          // +0x00
    SceneExtraInner* mInner;      // +0x04

    ~SceneExtraHolder() {
        if (mInner != 0) {
            SceneExtraObject* object = static_cast<SceneExtraObject*>(mInner);
            object->ReleaseExtra();
        }
        mInner = 0;
        mCount = 0;
    }
};

struct SceneEntryHolder {
    unsigned int mCount;              // +0x00
    gmk::ItemSlotAnime* mEntries;     // +0x04

    ~SceneEntryHolder() {
        if (mEntries != 0) {
            gmk::DestroyEntryArray(mEntries, &fn_8004B338);
        }
        mEntries = 0;
        mCount = 0;
    }
};

class LoadScene : public LoadCore {
public:
    virtual ~LoadScene();
    virtual void VFunc01();

    unsigned int mPad5C;              // +0x5C
    SceneExtraHolder mExtraHolder;    // +0x60
    SceneEntryHolder mEntryHolder;    // +0x68
};

} // namespace atn

#endif // ATN_LOADSCENE_H
