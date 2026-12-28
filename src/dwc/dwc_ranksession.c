#include "dwc/dwc_auth_interface.h"
#include "dwc/dwc_common.h"
#include "dwc/dwc_gamestats.h"
#include "dwc/dwc_ranking.h"

#include <revolution/OS.h>

#define CATEGORY_MAX 1000
#define DATA_SIZE_MAX 764
#define TIMEOUT 30000 // ms
#define ERROR_TIMEOUT -98070

typedef struct RankingControl {
    /* 0x00 */ int mState;
    /* 0x04 */ int mProfileId;
} RankingControl;

// Answer to a request for a list
typedef struct RankingList {
    /* 0x00 */ u32 mNum;
    /* 0x04 */ u32 mTotal;
    /* 0x08 */ DWCRankingEntry mEntries[1]; // each with its user data
} RankingList;

typedef struct RankingAnswer {
    /* 0x00 */ int mMode;
    /* 0x04 */ RankingList* mList;
} RankingAnswer;

static RankingControl sControl;
static s64 sStartTime;

static void DWCi_ResetTimeout(void) {
    sStartTime = OSGetTime();
    DWC_Printf(DWC_INFO, "Timeout counter has been reset.\n");
}

int DWC_RnkInitialize(const char* key, const DWCUserData* userData) {
    int profileId;

    if (!DWC_CheckUserData(userData) || !DWC_CheckHasProfile(userData)) {
        return DWC_RANKING_INVALID_USER;
    }

    profileId = userData->mProfileId;
    if (DWCi_IsError()) {
        return DWC_RANKING_ERROR;
    }
    if (sControl.mState != DWC_RANKING_STATE_NOT_INITIALIZED) {
        return DWC_RANKING_ALREADY_INITIALIZED;
    }

    sControl.mProfileId = profileId;
    if (DWCi_Auth_GetServer() == 1) {
        DWCi_RankingSessionInitialize(TRUE, key);
    } else {
        DWCi_RankingSessionInitialize(FALSE, key);
    }

    sControl.mState = DWC_RANKING_STATE_READY;
    return DWC_RANKING_OK;
}

int DWC_RnkShutdown(void) {
    DWCi_RankingSessionShutdown();
    sControl.mState = DWC_RANKING_STATE_NOT_INITIALIZED;
    return DWC_RANKING_OK;
}

int DWC_RnkPutScoreAsync(u32 category, u32 region, int score, const void* data, u32 size) {
    if (DWCi_IsError()) {
        return DWC_RANKING_ERROR;
    }
    if (sControl.mState != DWC_RANKING_STATE_READY && sControl.mState != DWC_RANKING_STATE_COMPLETED) {
        return DWC_RANKING_PUT_NOT_READY;
    }
    if (category > CATEGORY_MAX || size > DATA_SIZE_MAX) {
        return DWC_RANKING_INVALID_PARAMETER;
    }
    if (data == NULL && size != 0) {
        return DWC_RANKING_INVALID_PARAMETER;
    }

    switch (DWCi_RankingSessionPutAsync(category, sControl.mProfileId, region, score, data, size)) {
        case DWC_GAMESTATS_NO_KEY:
            return DWC_RANKING_PUT_NO_KEY;
        case DWC_GAMESTATS_NO_MEMORY:
            return DWC_RANKING_PUT_NO_MEMORY;
    }

    sControl.mState = DWC_RANKING_STATE_PUT;
    DWCi_ResetTimeout();
    return DWC_RANKING_OK;
}

int DWC_RnkGetScoreAsync(int mode, u32 category, u32 region, const DWCRankingParam* param) {
    if (DWCi_IsError()) {
        return DWC_RANKING_ERROR;
    }
    if (sControl.mState != DWC_RANKING_STATE_READY && sControl.mState != DWC_RANKING_STATE_COMPLETED) {
        return DWC_RANKING_GET_NOT_READY;
    }
    if (category > CATEGORY_MAX || param == NULL) {
        return DWC_RANKING_INVALID_PARAMETER;
    }

    switch (mode) {
        case DWC_RANKING_MODE_ORDER:
            if (param->mSize != sizeof(param->u.mOrder)) {
                return DWC_RANKING_INVALID_PARAMETER;
            }
            if (param->u.mOrder.mSort != 0 && param->u.mOrder.mSort != 1) {
                return DWC_RANKING_INVALID_PARAMETER;
            }
            break;
        case DWC_RANKING_MODE_TOP:
            if (param->mSize != sizeof(param->u.mList)) {
                return DWC_RANKING_INVALID_PARAMETER;
            }
            if (param->u.mList.mSort != 0 && param->u.mList.mSort != 1) {
                return DWC_RANKING_INVALID_PARAMETER;
            }
            if (param->u.mList.mMax > DWC_RANKING_LIST_MAX || param->u.mList.mMax == 0) {
                return DWC_RANKING_INVALID_PARAMETER;
            }
            break;
        case DWC_RANKING_MODE_NEAR:
        case DWC_RANKING_MODE_4:
        case DWC_RANKING_MODE_5:
            if (param->mSize != sizeof(param->u.mList)) {
                return DWC_RANKING_INVALID_PARAMETER;
            }
            if (param->u.mList.mSort != 0 && param->u.mList.mSort != 1) {
                return DWC_RANKING_INVALID_PARAMETER;
            }
            if (param->u.mList.mMax < 2 || param->u.mList.mMax > DWC_RANKING_LIST_MAX) {
                return DWC_RANKING_INVALID_PARAMETER;
            }
            break;
        case DWC_RANKING_MODE_FRIENDS:
            if (param->mSize != sizeof(param->u.mFriends)) {
                return DWC_RANKING_INVALID_PARAMETER;
            }
            if (param->u.mFriends.mSort != 0 && param->u.mFriends.mSort != 1) {
                return DWC_RANKING_INVALID_PARAMETER;
            }
            if (param->u.mFriends.mMax < 2 || param->u.mFriends.mMax > DWC_RANKING_FRIEND_MAX + 1) {
                return DWC_RANKING_INVALID_PARAMETER;
            }
            break;
    }

    switch (DWCi_RankingSessionGetAsync(mode, category, sControl.mProfileId, region, param)) {
        case DWC_GAMESTATS_NO_KEY:
            return DWC_RANKING_GET_NO_KEY;
        case DWC_GAMESTATS_NO_MEMORY:
            return DWC_RANKING_GET_NO_MEMORY;
    }

    sControl.mState = DWC_RANKING_STATE_GET;
    DWCi_ResetTimeout();
    return DWC_RANKING_OK;
}

int fn_806D4E00(void) {
    if (DWCi_IsError()) {
        return DWC_RANKING_ERROR;
    }
    if (sControl.mState != DWC_RANKING_STATE_PUT && sControl.mState != DWC_RANKING_STATE_GET) {
        return DWC_RANKING_CANCEL_NOT_BUSY;
    }

    DWCi_RankingSessionCancel();
    sControl.mState = DWC_RANKING_STATE_ERROR;
    return DWC_RANKING_OK;
}

int DWC_RnkProcess(void) {
    if (DWCi_IsError()) {
        return DWC_RANKING_ERROR;
    }
    if (sControl.mState == DWC_RANKING_STATE_TIMEOUT) {
        return DWC_RANKING_TIMEOUT;
    }
    if (sControl.mState != DWC_RANKING_STATE_PUT && sControl.mState != DWC_RANKING_STATE_GET) {
        return DWC_RANKING_PROCESS_NOT_BUSY;
    }

    switch (DWCi_RankingSessionProcess()) {
        case DWC_GAMESTATS_STATE_ERROR:
            sControl.mState = DWC_RANKING_STATE_ERROR;
            break;
        case DWC_GAMESTATS_STATE_IDLE:
            sControl.mState = DWC_RANKING_STATE_ERROR;
            break;
        case DWC_GAMESTATS_STATE_GET_TOKEN:
        case DWC_GAMESTATS_STATE_GETTING_TOKEN:
        case DWC_GAMESTATS_STATE_SEND:
        case DWC_GAMESTATS_STATE_SENDING:
            if (DWC_TICKS_TO_MSEC(OSGetTime() - sStartTime) > TIMEOUT) {
                DWC_Printf(DWC_INFO, "Timeout!!");
                DWCi_RankingSessionCancel();
                sControl.mState = DWC_RANKING_STATE_TIMEOUT;
                DWCi_SetError(7, ERROR_TIMEOUT);
                return DWC_RANKING_TIMEOUT;
            }
            break;
        case DWC_GAMESTATS_STATE_COMPLETED:
            sControl.mState = DWC_RANKING_STATE_COMPLETED;
            break;
    }

    return DWC_RANKING_OK;
}

int fn_806D4FD0(void) {
    return sControl.mState;
}

static int DWCi_GetAnswer(void* buffer, int* size) {
    RankingAnswer* answer = buffer;
    int bodySize;
    char* body;

    if (DWCi_IsError()) {
        return DWC_RANKING_ERROR;
    }
    if (sControl.mState != DWC_RANKING_STATE_COMPLETED) {
        return DWC_RANKING_NOT_COMPLETED;
    }

    body = DWCi_RankingSessionGetResponse(&bodySize);
    if (bodySize == 0) {
        return DWC_RANKING_NO_ANSWER;
    }

    answer->mMode = *(int*)body;
    answer->mList = (RankingList*)(body + sizeof(int));
    *size = bodySize;
    return DWC_RANKING_OK;
}

int DWC_RnkResGetRow(DWCRankingData* data, u32 index) {
    RankingAnswer answer;
    int size;
    int result;
    const DWCRankingEntry* entry;

    if (DWCi_IsError()) {
        return DWC_RANKING_ERROR;
    }

    result = DWCi_GetAnswer(&answer, &size);
    if (result != DWC_RANKING_OK) {
        return result;
    }
    if (answer.mMode == DWC_RANKING_MODE_ORDER) {
        return DWC_RANKING_NOT_A_LIST;
    }
    if (data == NULL) {
        return DWC_RANKING_INVALID_PARAMETER;
    }
    if (index >= answer.mList->mNum) {
        return DWC_RANKING_INVALID_PARAMETER;
    }

    entry = answer.mList->mEntries;
    for (; index != 0; index--) {
        entry = (const DWCRankingEntry*)((const char*)(entry + 1) + entry->mUserDataSize);
    }
    if ((const char*)(entry + 1) + entry->mUserDataSize > (const char*)answer.mList + size) {
        return DWC_RANKING_INVALID_PARAMETER;
    }

    data->mEntry = *entry;
    data->mUserData = entry + 1;
    return DWC_RANKING_OK;
}

int DWC_RnkResGetRowCount(u32* total) {
    RankingAnswer answer;
    int size;
    int result;

    if (DWCi_IsError()) {
        return DWC_RANKING_ERROR;
    }

    result = DWCi_GetAnswer(&answer, &size);
    if (result != DWC_RANKING_OK) {
        return result;
    }
    if (total == NULL) {
        return DWC_RANKING_INVALID_PARAMETER;
    }
    if (answer.mMode == DWC_RANKING_MODE_ORDER) {
        return DWC_RANKING_NOT_A_LIST;
    }

    *total = answer.mList->mNum;
    return DWC_RANKING_OK;
}
