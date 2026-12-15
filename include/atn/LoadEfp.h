#ifndef ATN_LOADEFP_H
#define ATN_LOADEFP_H

#include "atn/LoadCore.h"

namespace gmk {
struct ItemSlotAnime;
void DestroyEntryArray(ItemSlotAnime* entries, void (*destroyEntry)(ItemSlotAnime*, int));
} // namespace gmk

extern "C" void fn_80243758(gmk::ItemSlotAnime* entry, int flag);

namespace atn {

struct EfpEntryHolder;

} // namespace atn

extern "C" void fn_802437C0(atn::EfpEntryHolder* holder);

namespace atn {

struct EfpEntryHolder {
    unsigned int mCount;              // +0x00
    gmk::ItemSlotAnime* mEntries;     // +0x04

    ~EfpEntryHolder() {
        fn_802437C0(this);
        if (mEntries != 0) {
            gmk::DestroyEntryArray(mEntries, &fn_80243758);
        }
        mEntries = 0;
        mCount = 0;
    }
};

class LoadEfp : public LoadCore {
public:
    virtual ~LoadEfp();
    virtual void VFunc01();

    EfpEntryHolder mHolder; // +0x5C
};

} // namespace atn

#endif // ATN_LOADEFP_H
