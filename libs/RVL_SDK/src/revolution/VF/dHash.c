#include <revolution/VF/VFInternal.h>

#define HASH_TABLE_SIZE 31

typedef struct dHashEntry {
    u16 mUnk00;        // 0x00
    char unk02[0x0E]; // 0x02
    u8 mUnk10;         // 0x10
} dHashEntry;

static dHashEntry sHashTable[HASH_TABLE_SIZE];

void dHash_InitHashTable(void) {
    int i;
    dHashEntry* entry = sHashTable;

    for (i = 0; i < HASH_TABLE_SIZE; i++) {
        entry->mUnk00 = 0;
        entry->mUnk10 = 0;
        entry++;
    }
}
