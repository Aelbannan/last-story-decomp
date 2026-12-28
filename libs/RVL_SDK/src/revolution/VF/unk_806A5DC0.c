#include <revolution/VF/VFInternal.h>

typedef struct UnkStruct_80837140_1A4 {
    char unk00[0x14]; // 0x00
    int mUnk14;        // 0x14
    char unk18[0x20]; // 0x18
} UnkStruct_80837140_1A4;

typedef struct UnkStruct_80837140_754 {
    char unk00[0x10]; // 0x00
    int mUnk10;        // 0x10
    char unk14[0x18]; // 0x14
} UnkStruct_80837140_754;

typedef struct UnkStruct_80837140 {
    char unk000[0x1A4];
    UnkStruct_80837140_1A4 mUnk1A4[VF_DRIVE_MAX]; // 0x1A4
    UnkStruct_80837140_754 mUnk754[VF_DRIVE_MAX]; // 0x754
} UnkStruct_80837140;

static UnkStruct_80837140 sUnk80837140;

// 0x806A5DC0
int VFipdm_init_diskmanager(int param1, int param2) {
    int i;

    VFipf_memset(&sUnk80837140, 0, sizeof(sUnk80837140));
    for (i = 0; i < VF_DRIVE_MAX; i++) {
        sUnk80837140.mUnk1A4[i].mUnk14 = 0;
    }
    for (i = 0; i < VF_DRIVE_MAX; i++) {
        sUnk80837140.mUnk754[i].mUnk10 = 0;
    }

    return 0;
}
