#include "dwc/dwc_friend.h"

#include "dwc/dwc_common.h"
#include "dwc/dwc_login.h"
#include "dwc/dwc_match.h"

#include "gpi.h"
#include "gstats.h"
#include "gpersist.h"
#include <stdlib.h>
#include <string.h>

#define PROCESS_INTERVAL 300 // ms

static DWCFriendControl* sControl;
static int sPersistState;
static BOOL sInPersistThink;
static BOOL sCloseStatsRequest;
static BOOL sStatsClosing;

static void DWCi_UpdateFriendReq(DWCAccount* list, int listLength);
static BOOL DWCi_RefreshFriendListForth(DWCAccount* list, int index, int profileId);
static int DWCi_RefreshFriendListAll(DWCAccount* list, int listLength, int profileId);
static GPResult DWCi_HandleGPError(GPResult result);
static int DWCi_HandlePersistError(int result);
static void DWCi_GPProfileSearchCallback(GPConnection* connection, GPProfileSearchResponseArg* arg, void* param);
static void DWCi_GPGetInfoCallback_RecvBuddyRequest(GPConnection* connection, GPGetInfoResponseArg* arg, void* param);
static void DWCi_GPGetInfoCallback_RecvAuthMessage(GPConnection* connection, GPGetInfoResponseArg* arg, void* param);
static void DWCi_PersistAuthCallback(int localId, int profileId, int authenticated, char* message, void* instance);
static void DWCi_PersDataSaveCallback(int localId, int profileId, persisttype_t type, int index, int success, time_t modified,
                        void* instance);
static void fn_806AE4C0(GPConnection* connection, GPGetReverseBuddiesListResponseArg* arg, void* param);

// Ends the update of the servers without a result.
static void DWCi_ClearUpdateState(void) {
    if (sControl == NULL) {
        return;
    }

    sControl->mState = 0;
    sControl->mListState = 0;
    sControl->mListCount = 0;
}

static void DWCi_FreeProfiles(void) {
    if (sControl->mProfiles != NULL) {
        DWC_Free(4, sControl->mProfiles, 0);
        sControl->mProfiles = NULL;
    }
}

static void DWCi_EndUpdateServers(int error) {
    sControl->mUpdateCallback(error, sControl->mChanged, sControl->mUpdateParam);
}

// Lets the GP connection work, but not too often.
static GPResult DWCi_ProcessGP(void) {
    GPResult result = GP_NO_ERROR;
    s64 now = OSGetTime();

    if (DWC_TICKS_TO_MSEC(now - sControl->mLastProcess) >= PROCESS_INTERVAL) {
        sControl->mProcessCount++;
        result = gpProcess(sControl->mGpConnection);
        now = OSGetTime();
        sControl->mLastProcess = now;
    }

    return result;
}

static void DWCi_SendBuddyRequest(int profileId) {
    DWCi_HandleGPError(gpSendBuddyRequest(sControl->mGpConnection, profileId, ""));
    DWC_Printf(DWC_UPDATE_SV, "Send buddy request to %u\n", profileId);
}

// Removes an entry of the list because it is the same friend as another one.
static void DWCi_DeleteFriend(DWCAccount* list, int index, int sourceIndex) {
    if (sControl == NULL) {
        return;
    }

    memset(&list[index], 0, sizeof(DWCAccount));
    if (sControl->mDeleteCallback != NULL) {
        sControl->mDeleteCallback(index, sourceIndex, sControl->mDeleteParam);
    }
}

static void DWCi_SetBuddyFlags(int index) {
    fn_806CF200(&sControl->mList[index], TRUE);
    if (DWC_IsBuddyFriendData(&sControl->mList[index])) {
        fn_806CF250(&sControl->mList[index], TRUE);
    }
}

static void DWCi_CallBuddyCallback(int index) {
    if (sControl->mBuddyCallback != NULL && sControl->mState != 1) {
        sControl->mBuddyCallback(index, sControl->mBuddyParam);
    }
}

static void DWCi_CallStatusCallback(int index) {
    GPBuddyStatus buddyStatus;
    u8 status;

    if (sControl->mStatusCallback != NULL) {
        status = DWC_GetFriendStatusSC(&sControl->mList[index], NULL, NULL, buddyStatus.locationString);
        sControl->mStatusCallback(index, status, buddyStatus.locationString, sControl->mStatusParam);
    }
}

u8 DWC_GetFriendStatus(const DWCAccount* account, char* statusString) {
    return DWC_GetFriendStatusSC(account, NULL, NULL, statusString);
}

u8 DWC_GetFriendStatusSC(const DWCAccount* account, u8* maxEntry, u8* numEntry, char* statusString) {
    GPBuddyStatus buddyStatus;
    char text[4];

    if (DWCi_GetFriendBuddyStatus(account, &buddyStatus)) {
        u8 status;

        if (buddyStatus.status == 6) {
            if (maxEntry != NULL) {
                if (DWC_GetCommonValueString("SCM", text, buddyStatus.statusString, '/') > 0) {
                    *maxEntry = (u8)strtoul(text, NULL, 10);
                } else {
                    *maxEntry = 0;
                }
            }
            if (numEntry != NULL) {
                if (DWC_GetCommonValueString("SCN", text, buddyStatus.statusString, '/') > 0) {
                    *numEntry = (u8)strtoul(text, NULL, 10);
                } else {
                    *numEntry = 0;
                }
            }
        } else {
            if (maxEntry != NULL) {
                *maxEntry = 0;
            }
            if (numEntry != NULL) {
                *numEntry = 0;
            }
        }

        if (statusString != NULL) {
            strcpy(statusString, buddyStatus.locationString);
        }

        status = (u8)buddyStatus.status;
        if (DWCi_IsLockedBuddyStatus(&buddyStatus)) {
            status = 2;
        }
        return status;
    }

    if (maxEntry != NULL) {
        *maxEntry = 0;
    }
    if (numEntry != NULL) {
        *numEntry = 0;
    }
    return 0;
}

BOOL DWC_SetOwnStatusString(const char* statusString) {
    if (sControl == NULL || !DWCi_CheckLogin()) {
        return FALSE;
    }

    return DWCi_SetGPStatus(-1, NULL, statusString) == GP_NO_ERROR;
}

BOOL DWC_GetOwnStatusString(char* statusString) {
    if (sControl == NULL || *sControl->mGpConnection == NULL || statusString == NULL) {
        return FALSE;
    }

    strcpy(statusString, ((GPIConnection*)*sControl->mGpConnection)->lastLocationString);
    return TRUE;
}

BOOL DWC_CanChangeFriendList(void) {
    if (sControl != NULL && (sControl->mListState == 1 || sControl->mListState == 2)) {
        return FALSE;
    }

    return TRUE;
}

void DWC_DeleteBuddyFriendData(DWCAccount* account) {
    int profileId;

    if (sControl != NULL && DWCi_CheckLogin() && DWCi_GetUserData() != NULL &&
        (profileId = DWC_GetGsProfileId(DWCi_GetUserData(), account)) != 0 && profileId != -1 &&
        gpIsBuddy(sControl->mGpConnection, profileId)) {
        gpDeleteBuddy(sControl->mGpConnection, profileId);
        DWC_Printf(DWC_DEBUG, "DWC_DeleteBuddyFriendData : Deleted buddy.\n");
    } else {
        DWC_Printf(DWC_DEBUG, "DWC_DeleteBuddyFriendData : Only clear data.\n");
    }

    memset(account, 0, sizeof(DWCAccount));
}

BOOL DWC_SetBuddyFriendCallback(DWCBuddyFriendCallback callback, void* param) {
    if (sControl == NULL) {
        return FALSE;
    }

    sControl->mBuddyCallback = callback;
    sControl->mBuddyParam = param;
    return TRUE;
}

// Removed by the linker. Reconstructed from its two helpers, DWCi_HandlePersistError and DWCi_PersistAuthCallback, which
// need a caller; the name and body are not proven. Logs in to the server for the data of the players.
BOOL DWC_LoginToStorageServerAsync(const char* authToken, const char* partnerChallenge) {
    char response[33];

    if (sControl == NULL || DWCi_IsError() || !DWCi_CheckLogin() || sPersistState != 0) {
        return FALSE;
    }

    if (DWCi_HandlePersistError(InitStatsConnection(0)) != GE_NOERROR) {
        return FALSE;
    }

    sPersistState = 1;
    GenerateAuth(GetChallenge(NULL), partnerChallenge, response);
    PreAuthenticatePlayerPartner(0, authToken, response, DWCi_PersistAuthCallback, NULL);
    return TRUE;
}

static inline void DWCi_SetPersistData(int profileId, persisttype_t type, int index, char* data, void* param) {
    if (sControl->mSaveCount == -1) {
        DWCi_StopFriendProcess(9, -70009);
    } else {
        sControl->mSaveCount++;
    }

    SetPersistDataValues(0, profileId, type, index, data, DWCi_PersDataSaveCallback, param);
}

BOOL DWC_SavePublicDataAsync(char* data, void* param) {
    if (sPersistState != 2 || DWCi_IsError() || sControl == NULL) {
        return FALSE;
    }

    DWCi_SetPersistData(sControl->mProfileId, pd_public_rw, 0, data, param);
    return TRUE;
}

void DWCi_FriendInit(DWCFriendControl* control, GPConnection* connection, const u16* playerName, DWCAccount* list,
                 int listLength) {
    int i;

    sControl = control;
    sControl->mState = 0;
    sControl->mGpConnection = connection;
    sControl->mProcessCount = 0;
    sControl->mLastProcess = 0;
    sControl->mListLength = listLength;
    sControl->mList = list;
    sControl->mIndex = 0;
    sControl->mChanged = FALSE;
    sControl->mListState = 0;
    sControl->mListCount = 0;
    sControl->mSaveCount = 0;
    sControl->mProfileId = 0;
    sControl->mPlayerName = playerName;
    sControl->mUpdateCallback = NULL;
    sControl->mUpdateParam = NULL;
    sControl->mStatusCallback = NULL;
    sControl->mStatusParam = NULL;
    sControl->mDeleteCallback = NULL;
    sControl->mDeleteParam = NULL;
    sControl->mBuddyCallback = NULL;
    sControl->mBuddyParam = NULL;
    sControl->mUnk50 = NULL;
    sControl->mUnk54 = NULL;
    sControl->mSaveCallback = NULL;
    sControl->mUnk5C = NULL;
    sControl->mProfiles = NULL;

    for (i = 0; i < listLength; i++) {
        fn_806CF2A0(&sControl->mList[i], FALSE);
    }
}

void DWCi_FriendProcess(void) {
    int count;
    int i;
    int j;

    if (sControl == NULL || DWCi_IsError()) {
        return;
    }

    if (sControl->mList == NULL) {
        if (sControl->mGpConnection != NULL && *sControl->mGpConnection != NULL) {
            DWCi_ProcessGP();
        }
        return;
    }

    if (sControl->mSaveCount != 0 || IsStatsConnected()) {
        sInPersistThink = TRUE;
        sCloseStatsRequest = FALSE;
        if (!PersistThink()) {
            sInPersistThink = FALSE;
            DWC_Printf(DWC_WARN, "Connection to the stats server was lost\n");
        }
        sInPersistThink = FALSE;
        if (sCloseStatsRequest == TRUE) {
            sCloseStatsRequest = FALSE;
            CloseStatsConnection();
        }
    }

    if (sControl->mGpConnection != NULL && *sControl->mGpConnection != NULL) {
        if (DWCi_ProcessGP() != GP_NO_ERROR) {
            return;
        }
        if (sControl->mState == 0) {
            return;
        }

        if (sControl->mList != NULL && sControl->mListState != 3 && sControl->mProcessCount > 7u) {
            if (sControl->mListState == 0 || sControl->mListState == 1) {
                DWCi_UpdateFriendReq(sControl->mList, sControl->mListLength);
            }
            if (sControl->mIndex >= sControl->mListLength) {
                sControl->mListState = 3;
                sControl->mListCount++;
            }
        }
    }

    if (sControl->mListCount >= 2) {
        if (sControl->mGpConnection != NULL && *sControl->mGpConnection != NULL) {
            count = 0;
            for (i = 0; i < sControl->mListLength; i++) {
                if (DWC_GetFriendDataType(&sControl->mList[i]) == DWC_ACCOUNT_GS_PROFILE) {
                    count++;
                }
            }

            if (count == 0) {
                sControl->mListCount = 0;
                DWCi_EndUpdateServers(0);
                sControl->mState = 2;
                return;
            }

            sControl->mProfiles = DWC_Alloc(4, count * sizeof(GPProfile));
            if (sControl->mProfiles == NULL) {
                DWC_Printf(DWC_DEBUG, "DWC_Alloc Error\n");
                DWCi_StopFriendProcess(9, -70001);
                return;
            }

            j = 0;
            for (i = 0; i < sControl->mListLength; i++) {
                if (DWC_GetFriendDataType(&sControl->mList[i]) == DWC_ACCOUNT_GS_PROFILE) {
                    sControl->mProfiles[j] = DWC_GetGsProfileId(DWCi_GetUserData(), &sControl->mList[i]);
                    j++;
                }
            }

            if (DWCi_HandleGPError(gpGetReversBuddiesList(sControl->mGpConnection, sControl->mProfiles, count,
                                                   GP_NON_BLOCKING, (GPCallback)fn_806AE4C0, NULL)) != GP_NO_ERROR) {
                return;
            }
        }
        sControl->mListCount = 0;
    }
}

BOOL fn_806AC820(void) {
    return sControl != NULL && sControl->mState == 1;
}

void DWCi_UpdateServersAsync(const char* authToken, const char* partnerChallenge, DWCUpdateServersCallback updateCallback, void* updateParam,
                 DWCFriendStatusCallback statusCallback, void* statusParam, DWCDeleteFriendCallback deleteCallback,
                 void* deleteParam) {
    sControl->mUpdateCallback = updateCallback;
    sControl->mUpdateParam = updateParam;
    sControl->mStatusCallback = statusCallback;
    sControl->mStatusParam = statusParam;
    sControl->mDeleteCallback = deleteCallback;
    sControl->mDeleteParam = deleteParam;
    sControl->mChanged = FALSE;
    sControl->mListState = 0;
    sControl->mListCount = 0;
    sControl->mIndex = 0;
    sControl->mState = 1;
    if (sControl->mList == NULL) {
        sControl->mListCount++;
    }
    sControl->mListCount++;
}

void DWCi_StopFriendProcess(int error, int code) {
    if (sControl == NULL || error == 0) {
        return;
    }

    DWCi_SetError(error, code);
    if (fn_806AC820()) {
        DWCi_FreeProfiles();
        DWCi_EndUpdateServers(error);
    }
    DWCi_ClearUpdateState();
}

void DWCi_GPRecvBuddyRequestCallback(GPConnection* connection, GPRecvBuddyRequestArg* arg, void* param) {
    DWC_Printf(DWC_UPDATE_SV, "Received buddy request from %u\n", arg->profile);
    if (sControl->mList != NULL) {
        DWC_Printf(DWC_UPDATE_SV, "Begin to search gpInfo.\n");
        gpGetInfo(connection, arg->profile, GP_DONT_CHECK_CACHE, GP_NON_BLOCKING, (GPCallback)DWCi_GPGetInfoCallback_RecvBuddyRequest, NULL);
    }
}

BOOL DWCi_GPRecvBuddyAuthCallback(GPConnection* connection, GPRecvBuddyAuthArg* arg, void* param) {
    DWC_Printf(DWC_UPDATE_SV, "Received buddy authenticated message from %u.\n", arg->profile);
    DWC_Printf(DWC_UPDATE_SV, "Begin to search gpInfo.\n");
    gpGetInfo(connection, arg->profile, GP_DONT_CHECK_CACHE, GP_NON_BLOCKING, (GPCallback)DWCi_GPGetInfoCallback_RecvAuthMessage, NULL);
    return TRUE;
}

void DWCi_GPRecvBuddyStatusCallback(GPConnection* connection, GPRecvBuddyStatusArg* arg, void* param) {
    GPBuddyStatus status;
    int index;

    DWC_Printf(DWC_UPDATE_SV, "RECV update friend status. p:%d\n", arg->profile);

    index = DWCi_GetFriendListIndex(arg->profile);
    if (index == -1) {
        DWC_Printf(DWC_UPDATE_SV, " But from already deleted friend.\n");
        if (gpIsBuddy(connection, arg->profile)) {
            gpDeleteBuddy(connection, arg->profile);
            DWC_Printf(DWC_UPDATE_SV, " delete friend again.\n");
        }
    } else if (sControl->mStatusCallback != NULL) {
        gpGetBuddyStatus(connection, arg->index, &status);
        sControl->mStatusCallback(index, (u8)status.status, status.locationString, sControl->mStatusParam);
    }
}

int DWCi_GetProfileIDFromList(int index) {
    int profileId;

    if (sControl->mList == NULL) {
        return 0;
    }

    profileId = DWC_GetGsProfileId(DWCi_GetUserData(), &sControl->mList[index]);
    if (!profileId || profileId == -1) {
        return 0;
    } else {
        return profileId;
    }
}

int DWCi_GetFriendListIndex(int profileId) {
    int i;

    if (sControl == NULL || profileId == 0) {
        return -1;
    }

    for (i = 0; i < sControl->mListLength; i++) {
        if (profileId == DWCi_GetProfileIDFromList(i)) {
            return i;
        }
    }

    return -1;
}

void DWCi_InitGPProcessCount(void) {
    if (sControl != NULL) {
        sControl->mProcessCount = 0;
        sControl->mLastProcess = OSGetTime();
    }
}

GPResult DWCi_SetGPStatus(int status, const char* statusString, const char* locationString) {
    if (sControl == NULL || !DWCi_CheckLogin()) {
        return GP_NO_ERROR;
    }

    if (status == -1) {
        status = ((GPIConnection*)*sControl->mGpConnection)->lastStatusState;
    } else {
        DWC_Printf(DWC_DEBUG, "Change GP status->status %d\n", status);
    }
    if (statusString == NULL) {
        statusString = ((GPIConnection*)*sControl->mGpConnection)->lastStatusString;
    } else {
        DWC_Printf(DWC_DEBUG, "Change GP status->statusString %s\n", statusString);
    }
    if (locationString == NULL) {
        locationString = ((GPIConnection*)*sControl->mGpConnection)->lastLocationString;
    } else {
        DWC_Printf(DWC_DEBUG, "Change GP status->locationString %s\n", locationString);
    }

    return gpSetStatus(sControl->mGpConnection, (GPEnum)status, statusString, locationString);
}

void DWCi_ShutdownFriend(void) {
    sControl = NULL;
}

// Compares the friend list with the buddy list of the server and sends the requests that are missing.
static void DWCi_UpdateFriendReq(DWCAccount* list, int listLength) {
    GPBuddyStatus status;
    char lastName[24];
    int numBuddies;
    int buddyIndex;
    int profileId;
    int j;

    if (sControl->mListState == 0) {
        DWCi_HandleGPError(gpGetNumBuddies(sControl->mGpConnection, &numBuddies));
        DWC_Printf(DWC_UPDATE_SV, "gpGetNumBuddies -> %d\n", numBuddies);

        for (buddyIndex = 0; buddyIndex < numBuddies; buddyIndex++) {
            DWCi_HandleGPError(gpGetBuddyStatus(sControl->mGpConnection, buddyIndex, &status));

            for (j = 0; j < listLength; j++) {
                if (status.profile == DWCi_GetProfileIDFromList(j)) {
                    if (!fn_806CF130(&list[j])) {
                        DWC_SetGsProfileId(&list[j], status.profile);
                        DWCi_SetBuddyFriendData(&list[j]);
                        if (DWC_IsBuddyFriendData(&sControl->mList[j])) {
                            fn_806CF250(&sControl->mList[j], TRUE);
                        }
                        sControl->mChanged = TRUE;
                    }
                    break;
                }
            }

            if (j == listLength) {
                DWC_Printf(DWC_UPDATE_SV, "Deleted buddy %u\n", status.profile);
                DWCi_HandleGPError(gpDeleteBuddy(sControl->mGpConnection, status.profile));
                numBuddies--;
                buddyIndex--;
            }
        }

        sControl->mListState = 1;
    }

    while (sControl->mIndex < listLength) {
        if (!fn_806CF1A0(&list[sControl->mIndex])) {
            profileId = DWCi_GetProfileIDFromList(sControl->mIndex);
            if (profileId != 0) {
                if (!DWCi_RefreshFriendListForth(list, sControl->mIndex, profileId)) {
                    DWCi_HandleGPError(gpGetBuddyIndex(sControl->mGpConnection, profileId, &buddyIndex));
                    if (buddyIndex == -1) {
                        DWCi_SendBuddyRequest(profileId);
                        fn_806CF2A0(&list[sControl->mIndex], TRUE);
                    }
                }
            } else if (DWC_GetGsProfileId(DWCi_GetUserData(), &list[sControl->mIndex]) == -1) {
                DWC_LoginIdToUserName(DWCi_GetUserData(), &list[sControl->mIndex], lastName);
                gpProfileSearch(sControl->mGpConnection, NULL, NULL, NULL, NULL, lastName, 0, GP_NON_BLOCKING,
                                (GPCallback)DWCi_GPProfileSearchCallback, (void*)sControl->mIndex);
                DWC_Printf(DWC_UPDATE_SV, "Called gpProfileSearch().\n");
                sControl->mListState = 2;
                break;
            }
        }
        sControl->mIndex++;
    }
}

// Deletes an entry if an earlier one is the same profile, or the other way round.
static BOOL DWCi_RefreshFriendListForth(DWCAccount* list, int index, int profileId) {
    int i;
    int otherId;

    if (DWC_GetFriendDataType(&list[index]) == DWC_ACCOUNT_LOGIN_ID) {
        return FALSE;
    }

    for (i = 0; i < index; i++) {
        otherId = DWCi_GetProfileIDFromList(i);
        if (otherId != 0 && otherId == profileId) {
            DWC_Printf(DWC_UPDATE_SV, "Found same friend in the list [%d] & [%d], %d\n", i, index,
                        DWC_GetFriendDataType(&list[i]));
            if (fn_806CF130(&list[index]) && !fn_806CF130(&list[i])) {
                DWCi_DeleteFriend(list, i, index);
            } else {
                DWCi_DeleteFriend(list, index, i);
            }
            sControl->mChanged = TRUE;
            return TRUE;
        }
    }

    return FALSE;
}

// Leaves one entry for each profile. Returns the index of the given profile.
static int DWCi_RefreshFriendListAll(DWCAccount* list, int listLength, int profileId) {
    int found = -1;
    int i;
    int j;
    int id;

    for (i = 0; i < listLength; i++) {
        id = DWCi_GetProfileIDFromList(i);
        if (id == 0) {
            continue;
        }

        if (id == profileId) {
            found = i;
        }

        for (j = i + 1; j < listLength; j++) {
            if (id == DWCi_GetProfileIDFromList(j)) {
                if (DWC_GetFriendDataType(&list[i]) == DWC_ACCOUNT_FRIEND_KEY &&
                    DWC_GetFriendDataType(&list[j]) == DWC_ACCOUNT_GS_PROFILE) {
                    DWC_SetGsProfileId(&list[i], id);
                }
                if (fn_806CF130(&list[j])) {
                    DWCi_SetBuddyFriendData(&list[i]);
                    if (DWC_IsBuddyFriendData(&sControl->mList[i])) {
                        fn_806CF250(&sControl->mList[i], TRUE);
                    }
                }
                DWC_Printf(DWC_UPDATE_SV, "Found same friend in the list [%d] & [%d], %d\n", i, j,
                            DWC_GetFriendDataType(&list[i]));
                DWCi_DeleteFriend(list, j, i);
                sControl->mChanged = TRUE;
            }
        }
    }

    return found;
}

BOOL DWCi_GetFriendBuddyStatus(const DWCAccount* account, GPBuddyStatus* status) {
    int index = 0;
    int profileId;
    GPResult result;
    u8 isValid;

    if (sControl == NULL || !DWCi_CheckLogin()) {
        return FALSE;
    }

    profileId = DWC_GetGsProfileId(DWCi_GetUserData(), account);
    if (profileId > 0) {
        result = gpGetBuddyIndex(sControl->mGpConnection, profileId, &index);
        if (result != GP_NO_ERROR) {
            return FALSE;
        }
    }
    if (profileId <= 0 || index == -1) {
        return FALSE;
    }

    result = gpGetBuddyStatus(sControl->mGpConnection, index, status);
    if (result == GP_NO_ERROR) {
        isValid = TRUE;
    } else {
        isValid = FALSE;
    }
    return isValid;
}

static GPResult DWCi_HandleGPError(GPResult result) {
    int error;
    int code;

    if (result == GP_NO_ERROR) {
        return GP_NO_ERROR;
    }

    DWC_Printf(DWC_ERROR, "Friend, GP error %d\n", result);
    switch (result) {
        case GP_MEMORY_ERROR:
            error = 9;
            code = -1;
            break;
        case GP_PARAMETER_ERROR:
            error = 9;
            code = -2;
            break;
        case GP_NETWORK_ERROR:
            error = 6;
            code = -10;
            break;
        case GP_SERVER_ERROR:
            error = 6;
            code = -20;
            break;
    }

    DWCi_StopFriendProcess(error, code - 71000);
    return result;
}

// Removed by the linker. Reconstructed from the text at 0x807BD520; the name and body are not proven.
static int DWCi_HandlePersistError(int result) {
    int error;
    int code;

    if (result == GE_NOERROR) {
        return GE_NOERROR;
    }

    DWC_Printf(DWC_ERROR, "Friend, persistent error %d\n", result);
    switch (result) {
        case GE_NOSOCKET:
            error = 9;
            code = -1;
            break;
        case GE_NODNS:
        case GE_NOCONNECT:
            error = 6;
            code = -10;
            break;
        case GE_DATAERROR:
            error = 6;
            code = -20;
            break;
        case GE_TIMEDOUT:
            error = 6;
            code = -70;
            break;
    }

    DWCi_StopFriendProcess(error, code - 70000);
    return result;
}

static void DWCi_GPProfileSearchCallback(GPConnection* connection, GPProfileSearchResponseArg* arg, void* param) {
    int listIndex = (int)param;
    int buddyIndex;
    int i;

    DWC_Printf(DWC_DEBUG, "ProfileSearch: num:%d m:%x\n", arg->numMatches, arg->more);

    if (arg->result == GP_NO_ERROR && arg->numMatches != 0 &&
        DWC_GetFriendDataType(&sControl->mList[listIndex]) != DWC_ACCOUNT_NONE) {
        if (arg->numMatches > 1) {
            DWC_Printf(DWC_UPDATE_SV, "Happned to find %d profiles.\n", arg->numMatches);
        }

        if (sControl->mState != 1) {
            return;
        }

        for (i = 0; i < arg->numMatches; i++) {
            if (DWCi_RefreshFriendListForth(sControl->mList, listIndex, arg->matches[i].profile)) {
                sControl->mIndex++;
                sControl->mListState = 1;
                arg->more = GP_DONE;
                return;
            }
        }

        for (i = 0; i < arg->numMatches; i++) {
            DWCi_HandleGPError(gpGetBuddyIndex(connection, arg->matches[i].profile, &buddyIndex));
            if (buddyIndex == -1) {
                DWCi_SendBuddyRequest(arg->matches[i].profile);
                fn_806CF2A0(&sControl->mList[listIndex], TRUE);
            } else {
                DWC_SetGsProfileId(&sControl->mList[listIndex], arg->matches[0].profile);
                DWCi_SetBuddyFriendData(&sControl->mList[listIndex]);
                DWCi_SetBuddyFlags(listIndex);
                DWCi_CallBuddyCallback(listIndex);
                DWCi_CallStatusCallback(listIndex);
                sControl->mIndex++;
                sControl->mListState = 1;
                arg->more = GP_DONE;
                sControl->mChanged = TRUE;
                return;
            }
        }

        if (arg->more != GP_MORE) {
            sControl->mIndex++;
            sControl->mListState = 1;
        } else {
            DWC_Printf(DWC_DEBUG, "more profiles will come...\n");
        }
    } else {
        if (arg->result != GP_NO_ERROR) {
            if (DWCi_HandleGPError(arg->result) != GP_NO_ERROR) {
                return;
            }
        } else if (sControl->mState == 1 || DWC_GetFriendDataType(&sControl->mList[listIndex]) == DWC_ACCOUNT_NONE) {
            sControl->mIndex++;
            sControl->mListState = 1;
        }
    }
}

static void DWCi_GPGetInfoCallback_RecvBuddyRequest(GPConnection* connection, GPGetInfoResponseArg* arg, void* param) {
    char lastName[24];
    char gameCode[5];
    int i;
    BOOL found = FALSE;
    BOOL established = FALSE;

    if (arg->result != GP_NO_ERROR) {
        DWC_Printf(DWC_LOGIN, " ERROR: GetInfo Req. why??? : %d\n", arg->result);
        return;
    }

    DWC_Printf(DWC_DEBUG, "GetInfo Req: profileID %u, lastname '%s'.\n", arg->profile, arg->lastname);

    for (i = 0; i < sControl->mListLength; i++) {
        if (DWC_GetFriendDataType(&sControl->mList[i]) == DWC_ACCOUNT_LOGIN_ID) {
            DWC_LoginIdToUserName(DWCi_GetUserData(), &sControl->mList[i], lastName);
            if (strcmp(lastName, arg->lastname) == 0) {
                if (DWC_IsBuddyFriendData(&sControl->mList[i])) {
                    established = TRUE;
                }
                gpAuthBuddyRequest(connection, arg->profile);
                DWC_SetGsProfileId(&sControl->mList[i], arg->profile);
                found = TRUE;
                DWC_Printf(DWC_UPDATE_SV, "Auth buddy request from %u, friend[%d]mp.\n", arg->profile, i);
            }
        } else if (DWC_GetFriendDataType(&sControl->mList[i]) == DWC_ACCOUNT_GS_PROFILE ||
                   DWC_GetFriendDataType(&sControl->mList[i]) == DWC_ACCOUNT_FRIEND_KEY) {
            u32 code = DWCi_GetUserData()->mGameCode;

            snprintf(gameCode, sizeof(gameCode), "%c%c%c%c", code >> 24, (code >> 16) & 0xFF, (code >> 8) & 0xFF,
                     code & 0xFF);
            if (arg->profile == DWC_GetGsProfileId(DWCi_GetUserData(), &sControl->mList[i]) &&
                memcmp(gameCode, arg->lastname + 9, 4) == 0) {
                if (DWC_IsBuddyFriendData(&sControl->mList[i])) {
                    established = TRUE;
                }
                gpAuthBuddyRequest(connection, arg->profile);
                found = TRUE;
                DWC_Printf(DWC_UPDATE_SV, "Auth buddy request from %u, friend[%d]gs.\n", arg->profile, i);
            }
        }
    }

    if (found) {
        DWCi_SendBuddyRequest(arg->profile);
        i = DWCi_RefreshFriendListAll(sControl->mList, sControl->mListLength, arg->profile);
        fn_806CF200(&sControl->mList[i], TRUE);
        if (DWC_IsBuddyFriendData(&sControl->mList[i])) {
            fn_806CF250(&sControl->mList[i], TRUE);
            if (!established) {
                DWCi_CallBuddyCallback(i);
                DWCi_CallStatusCallback(i);
                sControl->mChanged = TRUE;
            }
        }
    } else {
        gpDenyBuddyRequest(connection, arg->profile);
        DWC_Printf(DWC_UPDATE_SV, "Denied buddy request from %u.\n", arg->profile);
    }
}

static void DWCi_GPGetInfoCallback_RecvAuthMessage(GPConnection* connection, GPGetInfoResponseArg* arg, void* param) {
    char lastName[24];
    int i;
    BOOL found = FALSE;
    BOOL already = FALSE;

    if (arg->result != GP_NO_ERROR) {
        DWC_Printf(DWC_LOGIN, " ERROR: GetInfo Auth. why??? : %d\n", arg->result);
        return;
    }

    DWC_Printf(DWC_DEBUG, "GetInfo Auth: profileID %u, lastname '%s'.\n", arg->profile, arg->lastname);

    for (i = 0; i < sControl->mListLength; i++) {
        if (DWC_GetFriendDataType(&sControl->mList[i]) == DWC_ACCOUNT_LOGIN_ID) {
            DWC_LoginIdToUserName(DWCi_GetUserData(), &sControl->mList[i], lastName);
            if (strcmp(lastName, arg->lastname) == 0) {
                DWC_SetGsProfileId(&sControl->mList[i], arg->profile);
                DWCi_SetBuddyFriendData(&sControl->mList[i]);
                found = TRUE;
                DWC_Printf(DWC_UPDATE_SV, "Established buddy with %u, friend[%d]mp.\n", arg->profile, i);
            }
        } else if (DWC_GetFriendDataType(&sControl->mList[i]) == DWC_ACCOUNT_GS_PROFILE ||
                   DWC_GetFriendDataType(&sControl->mList[i]) == DWC_ACCOUNT_FRIEND_KEY) {
            if (arg->profile == DWC_GetGsProfileId(DWCi_GetUserData(), &sControl->mList[i])) {
                if (fn_806CF130(&sControl->mList[i]) == TRUE) {
                    DWC_Printf(DWC_UPDATE_SV, "This profile is already my friend[%d].\n", i);
                    already = TRUE;
                } else {
                    DWC_SetGsProfileId(&sControl->mList[i], arg->profile);
                    DWCi_SetBuddyFriendData(&sControl->mList[i]);
                    found = TRUE;
                    DWC_Printf(DWC_UPDATE_SV, "Established buddy with %u, friend[%d]gs.\n", arg->profile, i);
                }
            }
        }
    }

    if (found) {
        i = DWCi_RefreshFriendListAll(sControl->mList, sControl->mListLength, arg->profile);
        if (!already) {
            DWCi_SetBuddyFlags(i);
            DWCi_CallBuddyCallback(i);
            DWCi_CallStatusCallback(i);
        }
        sControl->mChanged = TRUE;
    } else if (!already) {
        DWC_Printf(DWC_UPDATE_SV, "Not Established buddy with %u.\n", arg->profile);
    }
}

// Removed by the linker. Reconstructed from the texts at 0x807BD760, 0x807BD788 and 0x807BD790; the name and body are not
// proven. It is the only place for the state 2 and for the profile id that DWC_SavePublicDataAsync needs.
static void DWCi_PersistAuthCallback(int localId, int profileId, int authenticated, char* message, void* instance) {
    if (!authenticated) {
        DWC_Printf(DWC_ERROR, "Stats server authentication failed.\n");
        DWC_Printf(DWC_ERROR, "%s\n", message);
        sPersistState = 0;
        return;
    }

    DWC_Printf(DWC_DEBUG, "Stats server authentication succeeded.\n");
    sControl->mProfileId = profileId;
    sPersistState = 2;
}

static void DWCi_PersDataSaveCallback(int localId, int profileId, persisttype_t type, int index, int success, time_t modified,
                        void* instance) {
    BOOL isPublic;

    if (sControl->mSaveCount == 0) {
        DWCi_StopFriendProcess(9, -70009);
    } else {
        sControl->mSaveCount--;
    }

    DWC_Printf(DWC_DEBUG, "Saved data to persistent server.\n");

    if (type == pd_public_ro || type == pd_public_rw) {
        isPublic = TRUE;
    } else {
        isPublic = FALSE;
    }

    if (success) {
        if (sControl->mSaveCallback != NULL) {
            sControl->mSaveCallback(TRUE, isPublic, instance);
        }
    } else {
        DWC_Printf(DWC_ERROR, "Failed to save persistent data.\n");
        if (sControl->mSaveCallback != NULL) {
            sControl->mSaveCallback(FALSE, isPublic, instance);
        }
    }
}

void DWCi_BeginCloseStatsConnection(void) {
    sStatsClosing = TRUE;
}

void DWCi_EndCloseStatsConnection(void) {
    sStatsClosing = FALSE;
}

static void fn_806AE4C0(GPConnection* connection, GPGetReverseBuddiesListResponseArg* arg, void* param) {
    int i;
    int j;

    if (!fn_806AC820()) {
        return;
    }

    DWCi_FreeProfiles();

    if (arg->result != GP_NO_ERROR) {
        DWC_Printf(DWC_DEBUG, " ERROR: GetReverseBuddies Req. why??? : %d\n", arg->result);
        DWCi_EndUpdateServers(0);
        sControl->mState = 2;
        return;
    }

    for (i = 0; i < arg->numOfUniqueMatchs; i++) {
        DWC_Printf(DWC_DEBUG, "GetReverseBuddies   profileID = %u \n", arg->matches[i].profile);
    }

    for (i = 0; i < sControl->mListLength; i++) {
        if (DWC_GetFriendDataType(&sControl->mList[i]) != DWC_ACCOUNT_GS_PROFILE) {
            continue;
        }

        for (j = 0; j < arg->numOfUniqueMatchs; j++) {
            if (arg->matches[j].profile == DWC_GetGsProfileId(DWCi_GetUserData(), &sControl->mList[i])) {
                if (!fn_806CF190(&sControl->mList[i])) {
                    sControl->mChanged = TRUE;
                    DWCi_SetBuddyFlags(i);
                }
                break;
            }
        }

        if (j == arg->numOfUniqueMatchs && fn_806CF190(&sControl->mList[i]) == TRUE) {
            sControl->mChanged = TRUE;
            fn_806CF200(&sControl->mList[i], FALSE);
        }

        if (DWC_IsBuddyFriendData(&sControl->mList[i])) {
            fn_806CF250(&sControl->mList[i], TRUE);
        }
    }

    DWCi_EndUpdateServers(0);
    sControl->mState = 2;
}
