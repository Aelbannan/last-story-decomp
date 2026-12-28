#include <revolution/VF/VFInternal.h>

// Bits of the configuration
#define CONFIG_UNK_10000 0x10000
#define CONFIG_UNK_20000 0x20000
#define CONFIG_MASK (CONFIG_UNK_10000 | CONFIG_UNK_20000)

#define ERROR_BAD_CONFIG 10

typedef struct VFVolume {
    u8 mUnk0000[0x1880];
} VFVolume;

typedef struct VFSystemWork {
    u32 mUnk00;                      // 0x00
    u32 mUnk04;                      // 0x04
    VFVolume* mCurrentVolume;        // 0x08
    int mUnk0C;                      // 0x0C
    int mUnk10;                      // 0x10
    u32 mConfig;                     // 0x14
    void* mUnk18;                    // 0x18
    int mLastError;                  // 0x1C
    int mUnk20;                      // 0x20
    VFCodePage mCodePage;            // 0x24
    int mUnk3C;                      // 0x3C
    int mUnk40;                      // 0x40
    int mUnk44;                      // 0x44
    VFVolume mVolumes[VF_DRIVE_MAX]; // 0x48
    char unk27D48[8];                // 0x27D48, the next object in the game starts at 0x27D50
} VFSystemWork;

static VFSystemWork sSystemWork;

// 0x806A5EF0
int VFiPFFATFS_initializeFATFS(u32 config, void* param) {
    return VFiPFVOL_InitModule(config, param);
}

// 0x806A5F00
int VFiPFVOL_InitModule(u32 config, void* param) {
    VFVolume* volume;
    int i;

    if ((config & ~CONFIG_MASK) != 0) {
        sSystemWork.mLastError = ERROR_BAD_CONFIG;
        return ERROR_BAD_CONFIG;
    }
    if ((config & CONFIG_MASK) == CONFIG_MASK) {
        sSystemWork.mLastError = ERROR_BAD_CONFIG;
        return ERROR_BAD_CONFIG;
    }

    if ((config & CONFIG_UNK_10000) != 0) {
        sSystemWork.mConfig |= CONFIG_UNK_10000;
    } else {
        sSystemWork.mConfig &= ~CONFIG_UNK_10000;
    }

    sSystemWork.mCurrentVolume = sSystemWork.mVolumes;
    sSystemWork.mUnk00 |= 1;
    sSystemWork.mUnk0C = 0;
    sSystemWork.mUnk10 = 0;
    if ((config & CONFIG_UNK_10000) != 0) {
        sSystemWork.mConfig |= CONFIG_UNK_10000;
    } else {
        sSystemWork.mConfig &= ~CONFIG_UNK_10000;
    }

    sSystemWork.mUnk18 = param;
    sSystemWork.mLastError = 0;
    sSystemWork.mUnk20 = 0;
    sSystemWork.mUnk3C = 1;
    sSystemWork.mCodePage.oemToUnicode = VFiPFCODE_CP932_OEM2Unicode;
    sSystemWork.mCodePage.unicodeToOem = VFiPFCODE_CP932_Unicode2OEM;
    sSystemWork.mCodePage.oemCharWidth = VFiPFCODE_CP932_OEMCharWidth;
    sSystemWork.mCodePage.isOemMultiByte = VFiPFCODE_CP932_isOEMMBchar;
    sSystemWork.mCodePage.unicodeCharWidth = VFiPFCODE_CP932_UnicodeCharWidth;
    sSystemWork.mCodePage.isUnicodeMultiByte = VFiPFCODE_CP932_isUnicodeMBchar;

    volume = sSystemWork.mVolumes;
    for (i = 0; i < VF_DRIVE_MAX; i++) {
        VFipf_memset(volume, 0, sizeof(VFVolume));
        volume++;
    }
    VFiPF_InitLockFile();

    return 0;
}
