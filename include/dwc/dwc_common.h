// Shared declarations of the DWC library (Nintendo Wi-Fi Connection on top of the GameSpy SDK).
// Functions without a name in the game's strings keep their address as their name.
#ifndef DWC_COMMON_H
#define DWC_COMMON_H

#include <stddef.h>
#include <types.h>

// The SDK's null is a pointer: the library compares pointers with it unsigned (cmplw).
#ifndef __cplusplus
#undef NULL
#define NULL ((void*)0)
#endif

#ifdef __cplusplus
extern "C" {
#endif

// The time base runs at a quarter of the bus clock, which the OS globals hold.
#define DWC_BUS_CLOCK (*(const u32*)0x800000F8)
#define DWC_TICKS_TO_MSEC(ticks) ((ticks) / (DWC_BUS_CLOCK / 4 / 1000))
#define DWC_MSEC_TO_TICKS(msec) ((u64)(msec) * (DWC_BUS_CLOCK / 4 / 1000))

// Classes of log messages; the names are the prefixes that DWC_Printf prints.
enum DWCReportFlag {
    DWC_INFO = 0x00000001,
    DWC_ERROR = 0x00000002,
    DWC_DEBUG = 0x00000004,
    DWC_WARN = 0x00000008,
    DWC_ACHECK = 0x00000010,
    DWC_LOGIN = 0x00000020,
    DWC_MATCH_NN = 0x00000040,
    DWC_MATCH_GT2 = 0x00000080,
    DWC_TRANSPORT = 0x00000100,
    DWC_QR2_REQ = 0x00000200,
    DWC_SB_UPDATE = 0x00000400,
    DWC_SEND = 0x00008000,
    DWC_RECV = 0x00010000,
    DWC_UPDATE_SV = 0x00020000,
    DWC_CONNECTINET = 0x00040000,
    DWC_AUTH = 0x01000000,
    DWC_AC = 0x02000000,
    DWC_BM = 0x04000000,
    DWC_UTIL = 0x08000000,
    DWC_OPTION_CF = 0x10000000,
    DWC_OPTION_CONNTEST = 0x20000000,
    DWC_GAMESPY = 0x80000000,
    DWC_ALL = 0xFFFFFFFF
};

// Prints a log message if its class is enabled.
void DWC_SetReportLevel(u32 flags);
void DWC_Printf(int flag, const char* format, ...);

// Kinds of errors. 0x806CA040 shows that the variables have an enum type: a test of the constant is not folded there.
typedef enum DWCErrorType {
    DWC_ERROR_NONE = 0,
    DWC_ERROR_NETWORK = 6,
    DWC_ERROR_FATAL = 9
} DWCErrorType;

// Error state of the library: get, test, set (error, detailed code), clear.
int DWC_GetLastErrorEx(int* code, u32* type);  // the type is unsigned in 0x8050C16C
BOOL DWCi_IsError(void);
void DWCi_SetError(int error, int code);
void DWC_ClearError(void);

// Game code that was passed to the initialisation.
u32 DWCi_GetGamecode(void);

// Memory of the library; the first argument is the kind of the allocation.
void* DWC_Alloc(int kind, u32 size);
void* DWC_AllocEx(int kind, u32 size, int align);
void DWC_Free(int kind, void* buffer, u32 size);
void DWCi_GsFree(void* buffer);

// Base 64: length of the encoded text or -1.
int DWC_Base64Encode(const void* src, u32 srcSize, char* dst, u32 dstSize);
int DWC_Base64Decode(const char* src, int srcSize, void* dst, u32 dstSize);

// Checksums: the first function makes the table for a polynomial.
void MATHi_CRC8InitTable(u8* table, u8 polynomial);
u8 MATH_CalcCRC8(const u8* table, const void* data, u32 size);
void MATHi_CRC32InitTableRev(u32* table, u32 polynomial);
u32 MATH_CalcCRC32(const u32* table, const void* data, u32 size);

// Reverses the bytes of a word.
static inline u32 DWCi_SwapEndian(u32 value) {
    u32 swapped = ((value >> 8) & 0x00FF00FF) | ((value << 8) & 0xFF00FF00);
    return (swapped >> 16) | (swapped << 16);
}

// Text of the form <separator>key<separator>value.
int DWC_SetCommonKeyValueString(const char* key, const char* value, char* buffer, char separator);
int DWC_AddCommonKeyValueString(const char* key, const char* value, char* buffer, char separator);
int DWC_GetCommonValueString(const char* key, char* value, const char* buffer, char separator);

// Random number below max, or any number if max is 0.
u32 DWCi_GetMathRand32(u32 max);

u32 _StrLenW(const u16* text);

#ifdef __cplusplus
}
#endif

#endif
