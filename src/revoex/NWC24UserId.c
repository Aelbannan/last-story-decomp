#include <revolution/NWC24.h>
#include <revolution/OS.h>
#include <revolution/OS/OSHardware.h>

// The friend code of the console. The name of the file is descriptive.

#define USER_ID_NONE 9999999999999999ULL

typedef struct NWC24WorkHeader {
    u8 mUnk00[8];  // +0x00
    u64 userId;    // +0x08
} NWC24WorkHeader;

NWC24WorkHeader* lbl_808803F8;  // nothing that is left in the game sets it

NWC24Err NWC24iCheckUserIdCRC(u64 userId);

static inline NWC24Err CheckUserId(u64* userId) {
    *userId = OS_NWC24_USER_ID;
    if (*userId == 0) {
        return NWC24_ERR_NULL;
    }
    return NWC24iCheckUserIdCRC(*userId);
}

static inline NWC24Err RequestUserId(u64* userId) {
    u32 count = 0;
    NWC24Err result;

    if (userId == NULL) {
        return NWC24_ERR_INVALID_VALUE;
    }
    *userId = USER_ID_NONE;
    result = NWC24iRequestGenerateUserId(userId, &count);
    OS_NWC24_USER_ID = *userId;
    DCStoreRange(OS_NWC24_USER_ID_BUFFER, sizeof(OS_NWC24_USER_ID_BUFFER));
    return result;
}

static inline NWC24Err GenerateUserId(u64* userId) {
    NWC24Err result;
    NWC24Err blockResult = NWC24BlockOpenMsgLib(TRUE);

    if (blockResult < 0) {
        return blockResult;
    }
    result = RequestUserId(userId);
    blockResult = NWC24BlockOpenMsgLib(FALSE);
    if (result >= 0) {
        result = blockResult;
    }
    return result;
}

// 0x806A12E8: gives the friend code, makes one if there is none
NWC24Err NWC24GetMyUserId(u64* userId) {
    NWC24Err result = NWC24_OK;
    NWC24Err error;

    if (NWC24IsMsgLibOpened() || NWC24IsMsgLibOpenedByTool()) {
        *userId = lbl_808803F8->userId;
    } else {
        error = CheckUserId(userId);
        if (error == NWC24_OK) {
            return error;
        }
        error = NWC24SuspendScheduler();
        if (error < 0) {
            return error;
        }
        result = GenerateUserId(userId);
        if (result == NWC24_ERR_ID_REGISTERED || result == NWC24_ERR_ID_GENERATED) {
            result = NWC24_OK;
        }
        error = NWC24ResumeScheduler();
        if (error < 0) {
            result = result != NWC24_OK ? result : error;
        }
    }
    return result;
}
