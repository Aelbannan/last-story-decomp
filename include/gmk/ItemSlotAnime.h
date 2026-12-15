#ifndef GMK_ITEMSLOTANIME_H
#define GMK_ITEMSLOTANIME_H

#include "atn/Task.h"

namespace gmk {

class ItemSlotAnimeBuffer;

class ItemSlot : public atn::Task {
    friend class ItemSlotAnimeBuffer;
public:
    unsigned char mReserved48[4]; // +0x48
    unsigned char mFlag4C;        // +0x4C
    unsigned char mFlag4D;        // +0x4D
};

struct ItemSlotAnime {
    atn::Task* mModel;      // +0x00
    int mCountA;            // +0x04
    ItemSlot* mItemsA[3];   // +0x08
    int mCountB;            // +0x14
    ItemSlot* mItemsB[3];   // +0x18
    int mCountC;            // +0x24
    ItemSlot* mItemsC[2];   // +0x28
    int mCountD;            // +0x30
    ItemSlot* mItemsD[2];   // +0x34
    ItemSlot* mItemSingle;  // +0x3C
    int mCountE;            // +0x40
    ItemSlot* mItemsE[16];  // +0x44
};

ItemSlotAnime* ItemSlotAnimeDestroyEntry(ItemSlotAnime* entry, int flag);
void DestroyEntryArray(ItemSlotAnime* entries, void (*destroyEntry)(ItemSlotAnime*, int));
extern "C" void __destroy_new_array(ItemSlotAnime* entries, ItemSlotAnime* (*destroyEntry)(ItemSlotAnime*, int));

} // namespace gmk

#endif // GMK_ITEMSLOTANIME_H
