#ifndef ATN_LOADSCENE_H
#define ATN_LOADSCENE_H

#include "atn/LoadCore.h"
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
    // Element of mUnk60, sizeof 0x44, constructor 0x80079044 (called at 0x804778DC).
    struct Unk60 {
        Unk60() {}

        unsigned char mUnk00[0x44];  // +0x00
    };

    virtual ~LoadScene();
    virtual void VFunc01();

    unsigned int mPad5C;              // +0x5C
    SimpleArray<Unk60> mUnk60;        // +0x60
    SceneEntryHolder mEntryHolder;    // +0x68
};

} // namespace atn

#endif // ATN_LOADSCENE_H
