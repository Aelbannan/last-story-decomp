#ifndef GMK_ITEMSLOTANIMEBUFFER_H
#define GMK_ITEMSLOTANIMEBUFFER_H

#include "gmk/ItemSlotAnime.h"
#include "gmk/RecycleBuffer.h"

namespace gmk {

class ItemSlotAnimeBuffer : public RecycleBuffer<ItemSlotAnime> {
public:
    explicit ItemSlotAnimeBuffer(atn::Task* parent);
    virtual ~ItemSlotAnimeBuffer();
    virtual bool Query();

private:
    ItemSlotAnime* GetEntry(unsigned int index) {
        return &mEntries[index];
    }

    ItemSlotAnime* GetEntryByOffset(ItemSlotAnime* entries, unsigned int offset) {
        union {
            unsigned char* bytes;
            ItemSlotAnime* entry;
        } u;
        unsigned char* base = (unsigned char*)entries;
        u.bytes = base;
        u.bytes += offset;
        return u.entry;
    }

    int CheckEntry(ItemSlotAnime* entry) {
        ItemSlot** item;
        for (item = entry->mItemsE; item != entry->mItemsE + entry->mCountE; item++) {
            if (*item != 0 && ((*item)->mFlags & 2) != 2) {
                return 0;
            }
        }
        return 1;
    }

    void ClearEntries() {
        for (unsigned int i = 0; i < mCount; i++) {
            ItemSlotAnime* entry = &mEntries[i];
            entry->mModel = 0;
            entry->mCountA = 0;
            entry->mCountB = 0;
            entry->mCountC = 0;
            entry->mCountD = 0;
            entry->mItemSingle = 0;
            entry->mCountE = 0;
        }
    }

    unsigned int mReserved54; // +0x54
};

extern ItemSlotAnimeBuffer* gItemSlotAnimeBuffer;

} // namespace gmk

template <>
inline void DestroyEntries<gmk::ItemSlotAnime>(gmk::ItemSlotAnime* entries) {
    gmk::DestroyEntryArray(entries, &gmk::ItemSlotAnimeDestroyEntry);
}

#endif // GMK_ITEMSLOTANIMEBUFFER_H
