#include <revolution/VF/VFInternal.h>

typedef struct dDriveInfo {
    int mUnk00; // 0x00
    int mUnk04; // 0x04
    int mUnk08; // 0x08
    int mUnk0C; // 0x0C
    int mUnk10; // 0x10
} dDriveInfo;

static dDriveInfo sDriveInfo[VF_DRIVE_MAX];

void dCommon_initDriveInfo(void) {
    int i;
    dDriveInfo* info = sDriveInfo;

    for (i = 0; i < VF_DRIVE_MAX; i++) {
        info->mUnk00 = 0;
        info->mUnk04 = 0;
        info->mUnk08 = 0;
        info->mUnk0C = 0;
        info->mUnk10 = 0;
        info++;
    }
}
