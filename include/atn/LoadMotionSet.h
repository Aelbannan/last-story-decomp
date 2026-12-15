#ifndef ATN_LOADMOTIONSET_H
#define ATN_LOADMOTIONSET_H

#include "atn/LoadCore.h"

namespace gmk {
struct ItemSlotAnime;
} // namespace gmk

extern "C" void fn_80476D00(gmk::ItemSlotAnime* entry, int flag);
extern "C" void __destroy_new_array(gmk::ItemSlotAnime* entries,
                                     void (*destroyEntry)(gmk::ItemSlotAnime*, int));

namespace atn {

struct MotionSetRef;

struct MotionSetRefHolder {
    MotionSetRef* mPtr; // +0x00

    ~MotionSetRefHolder();
};

} // namespace atn

extern "C" void fn_80470528(atn::MotionSetRefHolder* holder);

namespace atn {

inline MotionSetRefHolder::~MotionSetRefHolder() {
    fn_80470528(this);
}

struct MotionSetEntry {
    unsigned int mPad00;   // +0x00
    unsigned int mField04; // +0x04
    unsigned int mPad08;   // +0x08
    unsigned int mPad0C;   // +0x0C
};

struct MotionSetEntryHolder {
    unsigned int mCount; // +0x00
    union {
        gmk::ItemSlotAnime* mEntries;  // +0x04 (destroy view)
        MotionSetEntry* mTypedEntries; // +0x04 (parse view)
    };

    ~MotionSetEntryHolder() {
        if (mEntries != 0) {
            __destroy_new_array(mEntries, &fn_80476D00);
        }
        mEntries = 0;
        mCount = 0;
    }
};

class LoadMotionSet : public LoadCore {
public:
    virtual ~LoadMotionSet();
    virtual void VFunc01();

    MotionSetEntryHolder mEntryHolder; // +0x5C
    unsigned int mLoadParam;           // +0x64
    unsigned int mFlag68;              // +0x68
    MotionSetRefHolder mRefHolder;     // +0x6C
};

} // namespace atn

#endif // ATN_LOADMOTIONSET_H
