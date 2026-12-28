#include "dwc/dwc_ranking.h"

#include "dwc/dwc_common.h"
#include "dwc/dwc_gamestats.h"

#include <string.h>

// Headers of the requests, in little endian order
typedef struct PutHeader {
    /* 0x00 */ u32 mRegion;
    /* 0x04 */ u32 mCategory;
    /* 0x08 */ u32 mScore;
    /* 0x0C */ u32 mSize;
} PutHeader;

typedef struct GetHeader {
    /* 0x00 */ u32 mRegion;
    /* 0x04 */ u32 mCategory;
    /* 0x08 */ u32 mMode;
    /* 0x0C */ u32 mSize;
} GetHeader;

static inline u32 DWCi_HToLE(u32 value) {
    return ((value >> 24) | ((value >> 8) & 0xFF00)) | ((value << 24) | ((value << 8) & 0xFF0000));
}

void DWCi_RankingSessionInitialize(BOOL isDevelopment, const char* key) {
    DWCi_EncSessionInitialize(isDevelopment ? DWC_GAMESTATS_RELEASE : DWC_GAMESTATS_DEVELOPMENT, key);
}

int DWCi_RankingSessionProcess(void) {
    return DWCi_EncSessionProcess();
}

void DWCi_RankingSessionCancel(void) {
    DWCi_EncSessionCancel();
}

void DWCi_RankingSessionShutdown(void) {
    DWCi_EncSessionShutdown();
}

char* DWCi_RankingSessionGetResponse(int* size) {
    return DWCi_EncSessionGetResponse(size);
}

int DWCi_RankingSessionPutAsync(u32 category, int profileId, u32 region, int score, const void* data, u32 size) {
    PutHeader header;
    int result;
    u8* buffer;

    header.mRegion = DWCi_HToLE(region);
    header.mCategory = DWCi_HToLE(category);
    header.mScore = DWCi_HToLE(score);
    header.mSize = DWCi_HToLE(size);

    buffer = DWC_Alloc(7, size + sizeof(header));
    if (buffer == NULL) {
        return DWC_GAMESTATS_NO_MEMORY;
    }

    memcpy(buffer, &header, sizeof(header));
    memcpy(buffer + sizeof(header), data, size);
    result = DWCi_EncSessionGetAsync("/web/client/put2.asp", profileId, buffer, size + sizeof(header), NULL);
    DWC_Free(7, buffer, 0);
    return result;
}

int DWCi_RankingSessionGetAsync(int mode, u32 category, int profileId, u32 region, const DWCRankingParam* param) {
    DWCRankingParam request = *param;
    GetHeader header;
    int result;
    u8* buffer;
    u32* word;
    u32 i;

    header.mRegion = DWCi_HToLE(region);
    header.mCategory = DWCi_HToLE(category);
    header.mMode = DWCi_HToLE(mode);
    header.mSize = DWCi_HToLE(request.mSize);
    word = request.u.mWords;
    for (i = 0; i < request.mSize / 4; i++, word++) {
        *word = DWCi_HToLE(*word);
    }

    buffer = DWC_Alloc(7, request.mSize + sizeof(header));
    if (buffer == NULL) {
        return DWC_GAMESTATS_NO_MEMORY;
    }

    memcpy(buffer, &header, sizeof(header));
    memcpy(buffer + sizeof(header), &request.u, request.mSize);
    result = DWCi_EncSessionGetAsync("/web/client/get2.asp", profileId, buffer, request.mSize + sizeof(header), DWCi_RankingSessionVaridateResponse);
    DWC_Free(7, buffer, 0);
    return result;
}

// Converts an answer from little endian order.
BOOL DWCi_RankingSessionVaridateResponse(char* response, int size) {
    u32* words = (u32*)response;

    if (size > 0) {
        words[0] = DWCi_HToLE(words[0]);

        switch (words[0]) {
            case DWC_RANKING_MODE_ORDER:
                words[1] = DWCi_HToLE(words[1]);
                words[2] = DWCi_HToLE(words[2]);
                break;
            case DWC_RANKING_MODE_TOP:
            case DWC_RANKING_MODE_NEAR:
            case DWC_RANKING_MODE_FRIENDS:
            case DWC_RANKING_MODE_4:
            case DWC_RANKING_MODE_5: {
                int position = 3;
                u32 i;

                words[1] = DWCi_HToLE(words[1]);
                words[2] = DWCi_HToLE(words[2]);
                for (i = 0; i < words[1]; i++) {
                    int j;

                    if ((char*)&words[position + 5] > response + size) {
                        DWC_Printf(DWC_ERROR, "memory access over\n");
                        return FALSE;
                    }
                    for (j = 0; j < 6; j++) {
                        u32 value = words[position + j];

                        words[position + j] = DWCi_HToLE(value);
                    }
                    position += words[position + 5] / 4 + 6;
                }
                break;
            }
            default:
                DWC_Printf(DWC_ERROR, "Invalid RNK_GET mode : %d\n", words[0]);
                return FALSE;
        }
    }

    return TRUE;
}
