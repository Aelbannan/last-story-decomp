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

s32 fn_806A5DA0(u32 oemWidth, u32 unicodeWidth);
void fn_806A5DB0(u32 widths, s16* oemWidth, s16* unicodeWidth);

int fn_806A5DC0(int param1, int param2);
int fn_806A5EF0(u32 config, void* param);
int fn_806A5F00(u32 config, void* param);

s32 fn_806A6090(const s8* oem, u16* unicode);
s32 fn_806A6250(const u16* unicode, s8* oem);
s32 VFiPFCODE_CP932_OEMCharWidth(const s8* oem);
BOOL fn_806A64F0(s8 character, u32 position);
s32 fn_806A6570(const u16* unicode);
BOOL fn_806A6580(u16 character, u32 position);

int fn_806A6590(int error);
int VFipf2_init_prfile2(u32 config, void* param);
void fn_806A65E0(void);
void fn_806A65F0(void);

void fn_806A6600(void* heapStart, u32 heapSize);
void fn_806A66D0(void);
BOOL fn_806A6740(void);

void VFSysInit(void* heapStart, u32 heapSize);
void fn_806A68F0(void);
u32 fn_806A6A80(u32 value);

void dHash_InitHashTable(void);
void dCommon_initDriveInfo(void);
void fn_806A6C90(void);

#ifdef __cplusplus
}
#endif
#endif
