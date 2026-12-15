#include "gmk/ItemSlotAnime.h"
#include "gmk/RecycleBuffer.h"

namespace gmk {

ItemSlotAnime* ItemSlotAnimeDestroyEntry(ItemSlotAnime* entry, int flag) {
    if (entry != 0 && flag > 0) {
        delete entry;
    }
    return entry;
}

} // namespace gmk

template <>
void DestroyEntries<gmk::ItemSlotAnime>(gmk::ItemSlotAnime* entries) {
    __destroy_new_array(entries, &gmk::ItemSlotAnimeDestroyEntry);
}


void DestroyRecycleBufferHelper(RecycleBuffer<gmk::ItemSlotAnime>* buffer) {
    buffer->~RecycleBuffer();
}
