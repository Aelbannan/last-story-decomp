#ifndef ATN_LOADSCENE_H
#define ATN_LOADSCENE_H

#include "atn/LoadCore.h"
#include "atn/Light.h"
#include "atn/SimpleArray.h"

namespace gmk {
struct ItemSlotAnime;
} // namespace gmk

extern "C" void fn_8004B338(gmk::ItemSlotAnime* entry, int flag);
extern "C" void __destroy_new_array(gmk::ItemSlotAnime* entries,
                                     void (*destroyEntry)(gmk::ItemSlotAnime*, int));

namespace atn {

struct SceneEntryHolder {
    unsigned int mCount;              // +0x00
    gmk::ItemSlotAnime* mEntries;     // +0x04

    ~SceneEntryHolder() {
        if (mEntries != 0) {
            __destroy_new_array(mEntries, &fn_8004B338);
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
    SimpleArray<Light> mLights;       // +0x60, filled by 0x804778DC
    SceneEntryHolder mEntryHolder;    // +0x68
};

} // namespace atn

#endif // ATN_LOADSCENE_H
