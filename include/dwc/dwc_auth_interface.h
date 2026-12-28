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
BOOL DWCi_Auth_InitInterface(int server);
int DWCi_Auth_GetServer(void);

// Starts the authentication; the user id is 0 if the login id is not authenticated yet.
BOOL DWCi_Auth_StartAuthentication(const wchar_t* playerName, const char* playerId, u64 userId, DWCAuthAlloc alloc, DWCAuthFree free);

// Starts the profanity check of words.
BOOL DWCi_Auth_Prof_StartAuthentication(const void* words, int size, char region, DWCAuthAlloc alloc, DWCAuthFree free);

void DWCi_Auth_AbortAuthentication(void); // abort
void DWCi_Auth_ProcessAuthentication(void); // process

// Result of the authentication.
BOOL DWCi_Auth_IsFinished(void);
BOOL DWCi_Auth_IsSucceeded(void);
int DWCi_Auth_GetErrorCode(void);
void DWCi_Auth_GetGameSpyToken(char* authToken, char* partnerChallenge);
void fn_806D1660(void);

// User id of this console, and whether the server has given it.
u64 DWCi_Auth_GetConsoleUserId(void);
BOOL fn_806D1690(void);

int DWCi_Auth_GetIngamesnCheckResult(void);
DWCProfResult* fn_806D16B0(void);

#ifdef __cplusplus
}
#endif

#endif
