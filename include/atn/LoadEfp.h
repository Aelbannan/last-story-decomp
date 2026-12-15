#ifndef ATN_LOADEFP_H
#define ATN_LOADEFP_H

#include "atn/LoadCore.h"

namespace gmk {
struct ItemSlotAnime;
} // namespace gmk

extern "C" void fn_80243758(gmk::ItemSlotAnime* entry, int flag);
extern "C" void __destroy_new_array(gmk::ItemSlotAnime* entries,
                                     void (*destroyEntry)(gmk::ItemSlotAnime*, int));

namespace atn {

struct EfpEntryHolder;

} // namespace atn

extern "C" void fn_802437C0(atn::EfpEntryHolder* holder);

namespace atn {

struct EfpEntryHolder {
    unsigned int mCount;              // +0x00
    gmk::ItemSlotAnime* mEntries;     // +0x04

    ~EfpEntryHolder() {
        EfpEntryHolder* self = this;
        fn_802437C0(self);
        if (self != 0) {
            if (self->mEntries != 0) {
                __destroy_new_array(self->mEntries, &fn_80243758);
            }
            self->mEntries = 0;
            self->mCount = 0;
        }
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
