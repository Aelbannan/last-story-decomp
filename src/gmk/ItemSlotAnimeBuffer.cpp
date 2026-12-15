#include "gmk/ItemSlotAnimeBuffer.h"

namespace gmk {

bool ItemSlotAnimeBuffer::Query() {
    unsigned int i;
    ItemSlot** item;
    int result;

    for (i = 0; i < mCount; i++) {
        ItemSlotAnime* entry = GetEntry(i);
        if (CheckEntry(entry) == 0) {
            result = 1;
            goto END;
        }
    }

    unsigned int offset;
    for (i = 0, offset = 0; i < mCount; offset += sizeof(ItemSlotAnime), i++) {
        ItemSlotAnime* entry = GetEntryByOffset(mEntries, offset);
        
        for (item = entry->mItemsE; item != entry->mItemsE + entry->mCountE; item++) {
            if (*item != 0) {
                (*item)->SetTaskPause(0);
            }
        }
        for (item = entry->mItemsE; item != entry->mItemsE + entry->mCountE; item++) {
            if (*item != 0) {
                (*item)->mFlags |= 4;
            }
        }
        for (item = entry->mItemsE; item != entry->mItemsE + entry->mCountE; item++) {
            if (*item != 0) {
                (*item)->mFlag4D = 0;
            }
        }
        for (item = entry->mItemsE; item != entry->mItemsE + entry->mCountE; item++) {
            if (*item != 0) {
                (*item)->mFlag4C = 1;
            }
        }
        for (item = entry->mItemsA; item != entry->mItemsA + entry->mCountA; item++) {
            if (*item != 0) {
                (*item)->mFlag4D = 1;
            }
        }
        for (item = entry->mItemsB; item != entry->mItemsB + entry->mCountB; item++) {
            if (*item != 0) {
                (*item)->mFlag4D = 1;
            }
        }
        entry->mItemSingle->mFlag4D = 1;
    }
    result = 0;
END:
    return !result;
}

ItemSlotAnimeBuffer::~ItemSlotAnimeBuffer() {
    ClearEntries();
    gItemSlotAnimeBuffer = 0;
}

} // namespace gmk
