#include "dwc/dwc_gamestats.h"

#include "dwc/dwc_auth_interface.h"
#include "dwc/dwc_alloc.h"
#include "dwc/dwc_common.h"
#include "dwc/dwc_hash.h"
#include "dwc/dwc_http.h"

#include "common/gsPlatformUtil.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SECRET_LENGTH 20
#define GAME_NAME_SIZE 32
#define TOKEN_LENGTH 32
#define DIGEST_SIZE 20
#define DIGEST_TEXT_LENGTH (DIGEST_SIZE * 2)
#define ERROR_GAMESTATS -90040

typedef struct GamestatsControl {
    /* 0x00 */ int mState;
    /* 0x04 */ BOOL mIsInitialized;
    /* 0x08 */ int mRequest;
    /* 0x0C */ BOOL mHasKey;
    /* 0x10 */ char mGameName[GAME_NAME_SIZE];
    /* 0x30 */ char mSecret[SECRET_LENGTH];
    // generator that scrambles the data
    /* 0x44 */ u32 mMul;
    /* 0x48 */ u32 mAdd;
    /* 0x4C */ u32 mMod;
    /* 0x50 */ u32 mMask;
    // the url and two places in it
    /* 0x54 */ char* mUrl;
    /* 0x58 */ char* mHash;
    /* 0x5C */ char* mData;
    /* 0x60 */ char* mResponse;
    /* 0x64 */ int mResponseSize;
    /* 0x68 */ char* mBody;
    /* 0x6C */ int mBodySize;
    /* 0x70 */ DWCGamestatsCallback mCallback;
    /* 0x74 */ char mToken[DIGEST_TEXT_LENGTH + 1];
} GamestatsControl;

static GamestatsControl sControl = { DWC_GAMESTATS_STATE_NOT_INITIALIZED };
static const char* sServerUrl = NULL;
static u32 sRandom;

static inline u32 DWCi_HToLE(u32 value) {
    return ((value >> 24) | ((value >> 8) & 0xFF00)) | ((value << 24) | ((value << 8) & 0xFF0000));
}

static void DWCi_Gamestats_SetError(void) {
    if (!DWCi_IsError()) {
        DWCi_SetError(6, ERROR_GAMESTATS);
    }
    sControl.mState = DWC_GAMESTATS_STATE_ERROR;
}

// Length of a text with the data in base 64, and the size of the buffer for it with the closing zero. Both follow the
// public decompilation yannicksuter/mscharged-decomp (CC0).
static u32 DWCi_EncB64Size(u32 len) {
    u32 i;

    i = (len % 3 != 0) ? 1 : 0;
    return ((len / 3) + i) * 4;
}

static u32 DWCi_EncB64BufSize(u32 len) {
    return DWCi_EncB64Size(len) + 1;
}

static u8 DWCi_Gamestats_Rand(void) {
    sRandom = (sControl.mMul * sRandom + sControl.mAdd) % sControl.mMod;
    return sRandom >> 16;
}

BOOL DWCi_EncValidateKey(const char* gameName, const char* secret, u32 mul, u32 add, u32 mod, u32 mask) {
    int i;
    int bits;

    sControl.mHasKey = FALSE;

    if (strlen(gameName) >= GAME_NAME_SIZE) {
        return FALSE;
    }
    if (strlen(secret) != SECRET_LENGTH) {
        return FALSE;
    }

    // the generator only has its full period with such values
    if ((mul - 5) % 8 != 0) {
        return FALSE;
    }
    if (add % 2 == 0) {
        return FALSE;
    }
    bits = 0;
    for (i = 0; i < 32; i++) {
        if (((mod >> i) & 1) == 1) {
            bits++;
        }
    }
    if (bits != 1) {
        return FALSE;
    }

    strncpy(sControl.mGameName, gameName, GAME_NAME_SIZE);
    memcpy(sControl.mSecret, secret, SECRET_LENGTH);
    sControl.mMul = mul;
    sControl.mAdd = add;
    sControl.mMod = mod;
    sControl.mMask = mask;
    sControl.mHasKey = TRUE;
    return TRUE;
}

// Compares the hash at the end of an answer.
BOOL DWCi_EncSessionValidateResponse(char* response, int size) {
    char text[DIGEST_TEXT_LENGTH + 1];
    u8 digest[DIGEST_SIZE];
    char hex[] = "0123456789abcdef";
    u32 bodySize;
    char* buffer;
    int i;

    if (size <= DIGEST_TEXT_LENGTH) {
        DWC_Printf(DWC_WARN, "response too short\n");
        return FALSE;
    }

    bodySize = size - DIGEST_TEXT_LENGTH;
    buffer = DWC_Alloc(8, DWCi_EncB64Size(bodySize) + SECRET_LENGTH * 2 + 1);
    if (buffer == NULL) {
        DWC_Printf(DWC_WARN, "no enough memory\n");
        return FALSE;
    }

    memcpy(buffer, sControl.mSecret, SECRET_LENGTH);
    B64Encode(response, buffer + SECRET_LENGTH, bodySize, 2);
    memcpy(buffer + DWCi_EncB64Size(bodySize) + SECRET_LENGTH, sControl.mSecret, SECRET_LENGTH);
    MATH_CalcSHA1((u32*)digest, (const u8*)buffer, DWCi_EncB64Size(bodySize) + SECRET_LENGTH * 2);
    DWC_Free(8, buffer, 0);

    for (i = 0; i < DIGEST_SIZE; i++) {
        text[i * 2] = hex[digest[i] >> 4];
        text[i * 2 + 1] = hex[digest[i] & 0xF];
    }
    text[DIGEST_TEXT_LENGTH] = '\0';

    if (strncmp(&response[size - DIGEST_TEXT_LENGTH], text, DIGEST_TEXT_LENGTH) != 0) {
        DWC_Printf(DWC_WARN, "invalid HMAC\n");
        return FALSE;
    }

    sControl.mBody = response;
    sControl.mBodySize = bodySize;
    return TRUE;
}

static void DWCi_EncSessionProgressCallback(int state, const char* buffer, int bufferSize, int received, int total, void* param) {
}

static void DWCi_EncSessionCompleteCallback(char* buffer, int size, int error, void* param) {
    sControl.mRequest = -1;

    if (sControl.mState == DWC_GAMESTATS_STATE_ERROR) {
        return;
    }

    if (error == 0) {
        switch (sControl.mState) {
            case DWC_GAMESTATS_STATE_GETTING_TOKEN:
                if (size == TOKEN_LENGTH) {
                    char hex[] = "0123456789abcdef";
                    char source[SECRET_LENGTH + TOKEN_LENGTH];
                    // the digest is written behind the place of its text
                    u8* digest = (u8*)sControl.mHash + DIGEST_SIZE;
                    int i;

                    memcpy(source, sControl.mSecret, SECRET_LENGTH);
                    memcpy(source + SECRET_LENGTH, buffer, TOKEN_LENGTH);
                    MATH_CalcSHA1((u32*)digest, (const u8*)source, sizeof(source));
                    for (i = 0; i < DIGEST_SIZE; i++) {
                        sControl.mHash[i * 2] = hex[digest[i] >> 4];
                        sControl.mHash[i * 2 + 1] = hex[digest[i] & 0xF];
                    }
                    *(sControl.mHash - strlen("&hash=")) = '&';
                    strncpy(sControl.mToken, sControl.mHash, DIGEST_TEXT_LENGTH + 1);
                    sControl.mState = DWC_GAMESTATS_STATE_SEND;
                } else {
                    DWC_Printf(DWC_WARN, "invalid response length : %d\n", size);
                    DWCi_Gamestats_SetError();
                }
                DWCi_GsFree(buffer);
                break;
            case DWC_GAMESTATS_STATE_SENDING:
                if (strncmp(buffer, "error:", strlen("error:")) == 0) {
                    DWC_Printf(DWC_WARN, "invalid response : (%s)\n", buffer);
                    DWCi_GsFree(buffer);
                    DWCi_Gamestats_SetError();
                    break;
                }
                if (sControl.mResponse != NULL) {
                    DWCi_GsFree(sControl.mResponse);
                    sControl.mResponse = NULL;
                }
                if (!DWCi_EncSessionValidateResponse(buffer, size)) {
                    DWCi_GsFree(buffer);
                    DWCi_Gamestats_SetError();
                    break;
                }
                if (sControl.mCallback != NULL && !sControl.mCallback(buffer, size)) {
                    DWCi_GsFree(buffer);
                    DWCi_Gamestats_SetError();
                    break;
                }
                sControl.mResponse = buffer;
                sControl.mResponseSize = size;
                sControl.mState = DWC_GAMESTATS_STATE_COMPLETED;
                break;
        }
    } else {
        DWCi_Gamestats_SetError();
    }
}

// Scrambles the data of a request and writes it as text. The first word of the buffer is the checksum.
static int DWCi_EncSessionEncrypt(char* text, const u8* header, int headerSize, const u8* data, int dataSize) {
    u8* buffer;
    u32 sum = 0;
    int size = dataSize + headerSize;
    int i;

    buffer = DWC_Alloc(8, dataSize + headerSize + sizeof(u32));
    if (buffer == NULL) {
        return DWC_GAMESTATS_NO_MEMORY;
    }

    for (i = 0; i < headerSize; i++) {
        buffer[i + 4] = header[i];
    }
    for (i = 0; i < dataSize; i++) {
        buffer[sizeof(u32) + headerSize + i] = data[i];
    }
    for (i = 0; i < size; i++) {
        sum += buffer[i + 4];
    }

    sRandom = sum | (sum << 16);
    for (i = 0; i < size; i++) {
        buffer[i + 4] ^= DWCi_Gamestats_Rand();
    }

    sum ^= sControl.mMask;
    buffer[0] = sum >> 24;
    buffer[1] = sum >> 16;
    buffer[2] = sum >> 8;
    buffer[3] = sum;
    B64Encode((const char*)buffer, text, dataSize + headerSize + sizeof(u32), 2);
    DWC_Free(8, buffer, 0);
    text[DWCi_EncB64BufSize(dataSize + headerSize + sizeof(u32)) - 1] = '\0';
    return DWC_GAMESTATS_OK;
}

// The key: 20 characters of the secret, four hexadecimal numbers and the name of the game.
void DWCi_EncSessionInitialize(int server, const char* key) {
    char number[9] = { 0 };
    char secret[SECRET_LENGTH + 1];
    u32 mul;
    u32 add;
    u32 mod;
    u32 mask;

    sControl.mRequest = -1;
    sControl.mUrl = NULL;
    sControl.mHash = NULL;
    sControl.mData = NULL;
    sControl.mResponse = NULL;
    sControl.mResponseSize = 0;

    switch (server) {
        case DWC_GAMESTATS_RELEASE:
            sServerUrl = "http://gamestats2.gs.nintendowifi.net/";
            break;
        case DWC_GAMESTATS_DEVELOPMENT:
            sServerUrl = "http://sdkdev.gamespy.com/games/";
            break;
        case DWC_GAMESTATS_LOCAL:
            sServerUrl = "http://ishikawa.servebeer.com/games/";
            break;
    }

    strncpy(secret, key, SECRET_LENGTH);
    secret[SECRET_LENGTH] = '\0';
    mul = strtoul(strncpy(number, key + 20, 8), NULL, 16);
    add = strtoul(strncpy(number, key + 28, 8), NULL, 16);
    mod = strtoul(strncpy(number, key + 36, 8), NULL, 16);
    mask = strtoul(strncpy(number, key + 44, 8), NULL, 16);
    DWCi_EncValidateKey(key + 52, secret, mul, add, mod, mask);

    DWC_InitGHTTP(0);
    sControl.mState = DWC_GAMESTATS_STATE_READY;
    sControl.mIsInitialized = TRUE;
}

int DWCi_EncSessionProcess(void) {
    switch (sControl.mState) {
        case DWC_GAMESTATS_STATE_ERROR:
            DWCi_Gamestats_SetError();
            break;
        case DWC_GAMESTATS_STATE_GET_TOKEN:
            sControl.mRequest = DWC_GetGHTTPDataEx(sControl.mUrl, 0, FALSE, DWCi_EncSessionProgressCallback, DWCi_EncSessionCompleteCallback, NULL);
            if (sControl.mRequest >= 0) {
                sControl.mState = DWC_GAMESTATS_STATE_GETTING_TOKEN;
            } else {
                DWCi_Gamestats_SetError();
            }
            break;
        case DWC_GAMESTATS_STATE_GETTING_TOKEN:
            if (!DWC_ProcessGHTTP()) {
                DWCi_Gamestats_SetError();
            }
            break;
        case DWC_GAMESTATS_STATE_SEND:
            sControl.mRequest = DWC_GetGHTTPDataEx(sControl.mUrl, 0, FALSE, DWCi_EncSessionProgressCallback, DWCi_EncSessionCompleteCallback, NULL);
            if (sControl.mRequest >= 0) {
                sControl.mState = DWC_GAMESTATS_STATE_SENDING;
            } else {
                DWCi_Gamestats_SetError();
            }
            break;
        case DWC_GAMESTATS_STATE_SENDING:
            if (!DWC_ProcessGHTTP()) {
                DWCi_Gamestats_SetError();
            }
            break;
    }

    return sControl.mState;
}

void DWCi_EncSessionCancel(void) {
    if (sControl.mRequest >= 0) {
        DWC_CancelGHTTPRequest(sControl.mRequest);
    }
    sControl.mState = DWC_GAMESTATS_STATE_IDLE;
}

void DWCi_EncSessionShutdown(void) {
    if (!sControl.mIsInitialized) {
        return;
    }

    if (sControl.mUrl != NULL) {
        DWC_Free(8, sControl.mUrl, 0);
        sControl.mUrl = NULL;
    }
    if (sControl.mResponse != NULL) {
        DWCi_GsFree(sControl.mResponse);
        sControl.mResponseSize = 0;
        sControl.mResponse = NULL;
    }
    DWC_ShutdownGHTTP();
    sControl.mState = DWC_GAMESTATS_STATE_NOT_INITIALIZED;
    sControl.mIsInitialized = FALSE;
}

char* DWCi_EncSessionGetResponse(int* size) {
    *size = sControl.mBodySize;
    return sControl.mBody;
}

int DWCi_EncSessionGetAsyncEx(const char* path, int profileId, const void* data, int size, DWCGamestatsCallback callback,
                BOOL hasToken) {
    char number[16];
    u32 header[2];

    if (sControl.mHasKey != TRUE) {
        return DWC_GAMESTATS_NO_KEY;
    }

    if (sControl.mUrl != NULL) {
        DWC_Free(8, sControl.mUrl, 0);
        sControl.mUrl = NULL;
    }

    // the data gets a checksum and a header of two words
    sControl.mUrl = DWC_Alloc(8, strlen(sServerUrl) + strlen(sControl.mGameName) + strlen(path) + strlen("?pid=") +
                                       snprintf(number, sizeof(number), "%d", profileId) + strlen("&hash=") +
                                       DIGEST_TEXT_LENGTH + strlen("&data=") + DWCi_EncB64BufSize(size + 12));
    if (sControl.mUrl == NULL) {
        return DWC_GAMESTATS_NO_MEMORY;
    }

    sprintf(sControl.mUrl, "%s%s%s?pid=%d&hash=%s&data=", sServerUrl, sControl.mGameName, path, profileId,
            "0000000000000000000000000000000000000000", "");
    sControl.mData = sControl.mUrl + strlen(sControl.mUrl);
    sControl.mHash = sControl.mData - strlen("&data=") - DIGEST_TEXT_LENGTH;

    header[0] = DWCi_HToLE(profileId);
    header[1] = DWCi_HToLE(size);
    if (DWCi_EncSessionEncrypt(sControl.mData, (const u8*)header, sizeof(header), data, size) == DWC_GAMESTATS_NO_MEMORY) {
        DWC_Free(8, sControl.mUrl, 0);
        sControl.mUrl = NULL;
        return DWC_GAMESTATS_NO_MEMORY;
    }

    if (hasToken) {
        memcpy(sControl.mHash, sControl.mToken, DIGEST_TEXT_LENGTH);
        sControl.mState = DWC_GAMESTATS_STATE_SEND;
    } else {
        // the first request only has the profile id: the server answers with a token
        *(sControl.mHash - strlen("&hash=")) = '\0';
        sControl.mState = DWC_GAMESTATS_STATE_GET_TOKEN;
    }

    sControl.mCallback = callback;
    return DWC_GAMESTATS_OK;
}

int DWCi_EncSessionGetAsync(const char* path, int profileId, const void* data, int size, DWCGamestatsCallback callback) {
    return DWCi_EncSessionGetAsyncEx(path, profileId, data, size, callback, FALSE);
}

int fn_806D42E0(void) {
    return DWCi_Auth_GetIngamesnCheckResult();
}
