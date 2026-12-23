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

void fn_806D52B0(BOOL isDevelopment, const char* key) {
    fn_806D3BF0(isDevelopment ? DWC_GAMESTATS_RELEASE : DWC_GAMESTATS_DEVELOPMENT, key);
}

int fn_806D52C0(void) {
    return fn_806D3D70();
}

void fn_806D52D0(void) {
    fn_806D3F50();
}

void fn_806D52E0(void) {
    fn_806D3F90();
}

char* fn_806D52F0(int* size) {
    return fn_806D4030(size);
}

int fn_806D5300(u32 category, int profileId, u32 region, int score, const void* data, u32 size) {
    PutHeader header;
    int result;
    u8* buffer;

    header.mRegion = DWCi_HToLE(region);
    header.mCategory = DWCi_HToLE(category);
    header.mScore = DWCi_HToLE(score);
    header.mSize = DWCi_HToLE(size);

    buffer = fn_806A72E0(7, size + sizeof(header));
    if (buffer == NULL) {
        return DWC_GAMESTATS_NO_MEMORY;
    }

    memcpy(buffer, &header, sizeof(header));
    memcpy(buffer + sizeof(header), data, size);
    result = fn_806D42D0("/web/client/put2.asp", profileId, buffer, size + sizeof(header), NULL);
    fn_806A7400(7, buffer, 0);
    return result;
}

int fn_806D5420(int mode, u32 category, int profileId, u32 region, const DWCRankingParam* param) {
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

    buffer = fn_806A72E0(7, request.mSize + sizeof(header));
    if (buffer == NULL) {
        return DWC_GAMESTATS_NO_MEMORY;
    }

    memcpy(buffer, &header, sizeof(header));
    memcpy(buffer + sizeof(header), &request.u, request.mSize);
    result = fn_806D42D0("/web/client/get2.asp", profileId, buffer, request.mSize + sizeof(header), fn_806D55A0);
    fn_806A7400(7, buffer, 0);
    return result;
}

// Converts an answer from little endian order.
BOOL fn_806D55A0(char* response, int size) {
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
                u32 i;
                u32 position = 3;

                words[1] = DWCi_HToLE(words[1]);
                words[2] = DWCi_HToLE(words[2]);
                for (i = 0; i < words[1]; i++) {
                    DWCRankingEntry* entry;

                    if ((char*)&words[position + 5] > response + size) {
                        fn_806A76B0(DWC_ERROR, "memory access over\n");
                        return FALSE;
                    }
                    entry = (DWCRankingEntry*)&words[position];
                    entry->mUnk00[0] = DWCi_HToLE(entry->mUnk00[0]);
                    entry->mUnk00[1] = DWCi_HToLE(entry->mUnk00[1]);
                    entry->mUnk00[2] = DWCi_HToLE(entry->mUnk00[2]);
                    entry->mUnk00[3] = DWCi_HToLE(entry->mUnk00[3]);
                    entry->mUnk00[4] = DWCi_HToLE(entry->mUnk00[4]);
                    entry->mUserDataSize = DWCi_HToLE(entry->mUserDataSize);
                    position += entry->mUserDataSize / 4 + 6;
                }
                break;
            }
            default:
                fn_806A76B0(DWC_ERROR, "Invalid RNK_GET mode : %d\n", words[0]);
                return FALSE;
        }
    }

    return TRUE;
}
