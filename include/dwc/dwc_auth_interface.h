// Interface to the authentication server.
#ifndef DWC_AUTH_INTERFACE_H
#define DWC_AUTH_INTERFACE_H

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void* (*DWCAuthAlloc)(int kind, u32 size);
typedef void (*DWCAuthFree)(int kind, void* buffer, u32 size);

// Answer of the profanity check of words.
typedef struct DWCProfResult {
    /* 0x00 */ char mWords[0x34]; // one character for each word
    /* 0x34 */ BOOL mError;
} DWCProfResult;

// Selects the server: test, release or development.
BOOL fn_806D08E0(int server);
int fn_806D0970(void);

// Starts the authentication; the user id is 0 if the login id is not authenticated yet.
BOOL fn_806D0980(const wchar_t* playerName, const char* playerId, u64 userId, DWCAuthAlloc alloc, DWCAuthFree free);

// Starts the profanity check of words.
BOOL fn_806D0B40(const void* words, int size, char region, DWCAuthAlloc alloc, DWCAuthFree free);

void fn_806D0C30(void); // abort
void fn_806D0EA0(void); // process

// Result of the authentication.
BOOL fn_806D1590(void);
BOOL fn_806D15E0(void);
int fn_806D1600(void);
void fn_806D1610(char* authToken, char* partnerChallenge);
void fn_806D1660(void);

// User id of this console, and whether the server has given it.
u64 fn_806D1670(void);
BOOL fn_806D1690(void);

int fn_806D16A0(void);
DWCProfResult* fn_806D16B0(void);

#ifdef __cplusplus
}
#endif

#endif
