// Rankings of a game: scores on the server that keeps the statistics.
#ifndef DWC_RANKING_H
#define DWC_RANKING_H

#include "dwc/dwc_account.h"

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

enum DWCRankingResult {
    DWC_RANKING_OK = 0,
    DWC_RANKING_ERROR = 1,
    DWC_RANKING_INVALID_PARAMETER = 2,
    DWC_RANKING_ALREADY_INITIALIZED = 3,
    DWC_RANKING_INVALID_USER = 6,
    DWC_RANKING_PUT_NOT_READY = 7,
    DWC_RANKING_PUT_NO_KEY = 8,
    DWC_RANKING_PUT_NO_MEMORY = 9,
    DWC_RANKING_GET_NOT_READY = 10,
    DWC_RANKING_GET_NO_KEY = 11,
    DWC_RANKING_GET_NO_MEMORY = 12,
    DWC_RANKING_CANCEL_NOT_BUSY = 13,
    DWC_RANKING_PROCESS_NOT_BUSY = 14,
    DWC_RANKING_TIMEOUT = 15,
    DWC_RANKING_NOT_A_LIST = 16,
    DWC_RANKING_NOT_COMPLETED = 17,
    DWC_RANKING_NO_ANSWER = 18
};

enum DWCRankingState {
    DWC_RANKING_STATE_NOT_INITIALIZED = 0,
    DWC_RANKING_STATE_READY = 1,
    DWC_RANKING_STATE_PUT = 2,
    DWC_RANKING_STATE_GET = 3,
    DWC_RANKING_STATE_COMPLETED = 4,
    DWC_RANKING_STATE_TIMEOUT = 5,
    DWC_RANKING_STATE_ERROR = 6
};

// Which part of a ranking to get.
enum DWCRankingMode {
    DWC_RANKING_MODE_ORDER = 0, // only the position of the player
    DWC_RANKING_MODE_TOP = 1,
    DWC_RANKING_MODE_NEAR = 2,
    DWC_RANKING_MODE_FRIENDS = 3,
    DWC_RANKING_MODE_4 = 4,
    DWC_RANKING_MODE_5 = 5
};

#define DWC_RANKING_LIST_MAX 30
#define DWC_RANKING_FRIEND_MAX 64

// 0x110 bytes
typedef struct DWCRankingParam {
    /* 0x00 */ u32 mSize; // of the part of the union that the mode uses
    union {
        struct {
            /* 0x04 */ u32 mSort;
            /* 0x08 */ u32 mUnk08;
        } mOrder;
        struct {
            /* 0x04 */ u32 mSort;
            /* 0x08 */ u32 mMax;
            /* 0x0C */ u32 mUnk0C;
        } mList;
        struct {
            /* 0x04 */ u32 mSort;
            /* 0x08 */ u32 mMax;
            /* 0x0C */ u32 mUnk0C;
            /* 0x10 */ u32 mFriends[DWC_RANKING_FRIEND_MAX];
        } mFriends;
        u32 mWords[67];
    } u;
} DWCRankingParam;

// Fixed part of an entry in an answer
typedef struct DWCRankingEntry {
    /* 0x00 */ u32 mUnk00[5];
    /* 0x14 */ u32 mUserDataSize;
} DWCRankingEntry;

typedef struct DWCRankingData {
    /* 0x00 */ DWCRankingEntry mEntry;
    /* 0x18 */ const void* mUserData;
} DWCRankingData;

int DWC_RnkInitialize(const char* key, const DWCUserData* userData);
int DWC_RnkShutdown(void);
int DWC_RnkPutScoreAsync(u32 category, u32 region, int score, const void* data, u32 size);
int DWC_RnkGetScoreAsync(int mode, u32 category, u32 region, const DWCRankingParam* param);
int fn_806D4E00(void);
int DWC_RnkProcess(void);
int fn_806D4FD0(void);
int DWC_RnkResGetRow(DWCRankingData* data, u32 index);
int DWC_RnkResGetRowCount(u32* total);

// Requests to the server
void DWCi_RankingSessionInitialize(BOOL isDevelopment, const char* key);
int DWCi_RankingSessionProcess(void);
void DWCi_RankingSessionCancel(void);
void DWCi_RankingSessionShutdown(void);
char* DWCi_RankingSessionGetResponse(int* size);
int DWCi_RankingSessionPutAsync(u32 category, int profileId, u32 region, int score, const void* data, u32 size);
int DWCi_RankingSessionGetAsync(int mode, u32 category, int profileId, u32 region, const DWCRankingParam* param);
BOOL DWCi_RankingSessionVaridateResponse(char* response, int size);

#ifdef __cplusplus
}
#endif

#endif
