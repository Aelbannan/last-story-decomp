#ifndef RVL_SDK_VF_INTERNAL_H
#define RVL_SDK_VF_INTERNAL_H
#include <types.h>
#ifdef __cplusplus
extern "C" {
#endif

// Parts of the VF library, a FAT file system, that the game links. Few of its names are in the game.

#define VF_DRIVE_MAX 26 // A to Z

// The functions of a code page return the sizes of both characters as (OEM << 16) + Unicode.
typedef struct VFCodePage {
    s32 (*oemToUnicode)(const s8* oem, u16* unicode);   // 0x00
    s32 (*unicodeToOem)(const u16* unicode, s8* oem);   // 0x04
    s32 (*oemCharWidth)(const s8* oem);                 // 0x08
    BOOL (*isOemMultiByte)(s8 character, u32 position); // 0x0C
    s32 (*unicodeCharWidth)(const u16* unicode);        // 0x10
    BOOL (*isUnicodeMultiByte)(u16 character, u32 position); // 0x14
} VFCodePage;

void* VFipf_memset(void* dest, int value, u32 size);

s32 VFiPFCODE_Combine_Width(u32 oemWidth, u32 unicodeWidth);
void VFiPFCODE_Divide_Width(u32 widths, s16* oemWidth, s16* unicodeWidth);

int VFipdm_init_diskmanager(int param1, int param2);
int VFiPFFATFS_initializeFATFS(u32 config, void* param);
int VFiPFVOL_InitModule(u32 config, void* param);

s32 VFiPFCODE_CP932_OEM2Unicode(const s8* oem, u16* unicode);
s32 VFiPFCODE_CP932_Unicode2OEM(const u16* unicode, s8* oem);
s32 VFiPFCODE_CP932_OEMCharWidth(const s8* oem);
BOOL VFiPFCODE_CP932_isOEMMBchar(s8 character, u32 position);
s32 VFiPFCODE_CP932_UnicodeCharWidth(const u16* unicode);
BOOL VFiPFCODE_CP932_isUnicodeMBchar(u16 character, u32 position);

int VFiPFAPI_convertReturnValue(int error);
int VFipf2_init_prfile2(u32 config, void* param);
void VFiPF_InitLockFile(void);
void VFiPFSYS_initializeSYS(void);

void VFInitEx(void* heapStart, u32 heapSize);
void VFFinalize(void);
BOOL VFIsAvailable(void);

void VFSysInit(void* heapStart, u32 heapSize);
void VFSysFinalize(void);
u32 VFSysSetTimeStampCallback(u32 value);

void dHash_InitHashTable(void);
void dCommon_initDriveInfo(void);
void VFi_InitSDWrok(void);

#ifdef __cplusplus
}
#endif
#endif
