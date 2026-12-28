#include "dwc/dwc_account.h"

#include "dwc/dwc_auth_interface.h"
#include "dwc/dwc_common.h"
#include "dwc/dwc_hash.h"
#include "dwc/dwc_random.h"

#include <revolution/OS.h>
#include <stdio.h>
#include <string.h>

#define USER_ID_BITS 43
#define PLAYER_ID_BITS 32
#define LOGIN_ID_LENGTH 21
#define FRIEND_KEY_LENGTH 13

#define CRC8_POLYNOMIAL 7
#define CRC32_POLYNOMIAL 0xEDB88320

#define FLAG_SHIFT 11
#define FLAG_MASK 0x1FFFFF
#define USER_ID_HIGH_MASK 0x7FF

static inline u32 DWCi_GetFlags(const DWCAccount* account) {
    return account->mFlags >> FLAG_SHIFT;
}

static inline void DWCi_SetFlags(DWCAccount* account, u32 flags) {
    if (flags & ~FLAG_MASK) {
        return;
    }

    account->mFlags = (account->mFlags & USER_ID_HIGH_MASK) | (flags << FLAG_SHIFT);
}

static inline u32 DWCi_GetType(const DWCAccount* account) {
    return DWCi_GetFlags(account) & DWC_ACCOUNT_TYPE_MASK;
}

static inline void DWCi_SetType(DWCAccount* account, u32 type) {
    DWCi_SetFlags(account, (DWCi_GetFlags(account) & ~DWC_ACCOUNT_TYPE_MASK) | type);
}

static inline u64 DWCi_GetFriendKey(const DWCAccount* account) {
    return ((u64)account->mFriendKey.mHigh << 32) | account->mFriendKey.mLow;
}

static inline void DWCi_ChangeFlag(DWCAccount* account, u32 flag, BOOL set) {
    u32 flags;

    if (set) {
        flags = DWCi_GetFlags(account);
        flags = (flags & (FLAG_MASK & ~flag)) | flag;
    } else {
        flags = DWCi_GetFlags(account);
        flags &= ~flag;
    }
    DWCi_SetFlags(account, flags);
}

// This function and DWCi_CalcCheckValue follow the published source of dwc_account.c
// (github.com/ACreTeam/cf-decomp, DWCi_Np_ToLE and DWC_Acc_CreateFriendKey).
static void DWCi_SwapEndianArray(void* dst, const void* src, u32 size) {
    u32 i;

    for (i = 0; i < size / sizeof(u32); i++) {
        ((u32*)dst)[i] = DWCi_SwapEndian(((const u32*)src)[i]);
    }
}

// The checksum covers the words of the user data in little endian order, except the checksum itself.
#define USER_DATA_WORDS (sizeof(DWCUserData) / sizeof(u32))
#define CRC_SIZE (sizeof(DWCUserData) - sizeof(u32))

// The high word of a friend key is a check value of the profile id and the game code.
static int DWCi_CalcCheckValue(int profileId, u32 gameCode, int version) {
    u32 code[2];
    int value;
    u32 data[2]; // code in little endian order
    u8 table[256];
    u8 digest[16];

    code[0] = profileId;
    code[1] = gameCode;
    DWCi_SwapEndianArray(data, code, sizeof(code));

    switch (version) {
        case 0:
            fn_806A243C(table, CRC8_POLYNOMIAL);
            value = fn_806A257C(table, data, sizeof(data)) & 0x7F;
            break;
        case 1:
            fn_806AB8B0(digest, data, sizeof(data));
            value = digest[0] >> 1;
            break;
    }
    return value;
}

static u64 DWCi_MakeFriendKey(int profileId, u32 gameCode, int version) {
    return ((u64)DWCi_CalcCheckValue(profileId, gameCode, version) << 32) | (u32)profileId;
}

static BOOL DWCi_CheckFriendKey(u64 friendKey, u32 gameCode, int version) {
    int profileId = (int)friendKey;

    if (profileId <= 0) {
        return FALSE;
    }

    return friendKey == DWCi_MakeFriendKey(profileId, gameCode, version);
}

// The place of its text, before all others of the file, shows that this is a function of its
// own, and not a static one.
void DWCi_FriendKeyToText(u64 friendKey, char* text) {
    snprintf(text, FRIEND_KEY_LENGTH, "%012llu", friendKey);
}

u64 fn_806CF090(const DWCAccount* account) {
    return ((u64)(account->mFlags & USER_ID_HIGH_MASK) << 32) | account->mLoginId.mUserId;
}

u32 fn_806CF0A0(const DWCAccount* account) {
    return account->mLoginId.mPlayerId;
}

void fn_806CF0B0(DWCAccount* account, u64 userId) {
    u32 high = (u32)(userId >> 32);

    if (!(high & ~USER_ID_HIGH_MASK)) {
        account->mFlags = (account->mFlags & ~USER_ID_HIGH_MASK) | high;
    }
    account->mLoginId.mUserId = (u32)userId;
}

void fn_806CF0D0(DWCAccount* account, u32 playerId) {
    account->mLoginId.mPlayerId = playerId;
}

BOOL fn_806CF0E0(const DWCAccount* account) {
    u32 flags = DWCi_GetFlags(account);

    if (fn_806CF130(account) && (flags & DWC_ACCOUNT_FLAG_08) == DWC_ACCOUNT_FLAG_08) {
        return TRUE;
    }

    return FALSE;
}

BOOL fn_806CF130(const DWCAccount* account) {
    u32 flags = DWCi_GetFlags(account);

    if ((flags & DWC_ACCOUNT_TYPE_MASK) == DWC_ACCOUNT_GS_PROFILE) {
        return (flags & DWC_ACCOUNT_ESTABLISHED) == DWC_ACCOUNT_ESTABLISHED;
    }

    return FALSE;
}

BOOL fn_806CF160(const DWCAccount* account) {
    u32 flags = DWCi_GetFlags(account);

    if ((flags & DWC_ACCOUNT_FLAG_10) == DWC_ACCOUNT_FLAG_10 && (flags & DWC_ACCOUNT_FLAG_08) != DWC_ACCOUNT_FLAG_08) {
        return TRUE;
    }

    return FALSE;
}

BOOL fn_806CF190(const DWCAccount* account) {
    return (DWCi_GetFlags(account) & DWC_ACCOUNT_FLAG_08) == DWC_ACCOUNT_FLAG_08;
}

BOOL fn_806CF1A0(const DWCAccount* account) {
    return (DWCi_GetFlags(account) & DWC_ACCOUNT_FLAG_20) == DWC_ACCOUNT_FLAG_20;
}

int fn_806CF1B0(const DWCAccount* account) {
    return DWCi_GetType(account);
}

void fn_806CF1C0(DWCAccount* account) {
    u32 flags = DWCi_GetFlags(account);

    if ((flags & DWC_ACCOUNT_TYPE_MASK) == DWC_ACCOUNT_GS_PROFILE) {
        DWCi_SetFlags(account, (flags & ~DWC_ACCOUNT_ESTABLISHED) | DWC_ACCOUNT_ESTABLISHED);
    }
}

void fn_806CF200(DWCAccount* account, BOOL set) {
    DWCi_ChangeFlag(account, DWC_ACCOUNT_FLAG_08, set);
}

void fn_806CF250(DWCAccount* account, BOOL set) {
    DWCi_ChangeFlag(account, DWC_ACCOUNT_FLAG_10, set);
}

void fn_806CF2A0(DWCAccount* account, BOOL set) {
    DWCi_ChangeFlag(account, DWC_ACCOUNT_FLAG_20, set);
}

BOOL fn_806CF2F0(const DWCUserData* userData, u64 friendKey) {
    return DWCi_CheckFriendKey(friendKey, userData->mGameCode, 1);
}

// Writes a value in base 32.
void fn_806CF3A0(u64 value, int bits, char* text) {
    int i;
    int length = (bits + 4) / 5;
    const char* digits = "0123456789abcdefghijklmnopqrstuv";

    for (i = 0; i < length; i++) {
        *(text + length - 1 - i) = digits[value & 0x1F];
        value >>= 5;
    }
    text[length] = '\0';
}

// Name of a login id on the server: user id, game code and player id.
void fn_806CF570(const DWCAccount* account, u32 gameCode, char* text) {
    char userId[LOGIN_ID_LENGTH];
    char playerId[LOGIN_ID_LENGTH];

    fn_806CF3A0(fn_806CF090(account), USER_ID_BITS, userId);
    fn_806CF3A0(fn_806CF0A0(account), PLAYER_ID_BITS, playerId);
    snprintf(text, LOGIN_ID_LENGTH, "%s%c%c%c%c%s", userId, gameCode >> 24, (gameCode >> 16) & 0xFF,
             (gameCode >> 8) & 0xFF, gameCode & 0xFF, playerId);
}

void fn_806CF700(DWCUserData* userData, u32 gameCode) {
    u32 table[256];
    u32 data[USER_DATA_WORDS];

    memset(userData, 0, sizeof(DWCUserData));
    userData->mSize = sizeof(DWCUserData);
    userData->mProfileId = 0;
    userData->mGameCode = gameCode;
    fn_806CF960(&userData->mPseudo);
    DWCi_SetType(&userData->mAuthentic, DWC_ACCOUNT_NONE);
    fn_806A24DC(table, CRC32_POLYNOMIAL);
    DWCi_SwapEndianArray(data, userData, sizeof(DWCUserData));
    userData->mCrc = fn_806A264C(table, data, CRC_SIZE);
    userData->mFlags |= 1;
}

void fn_806CF960(DWCAccount* account) {
    DWCRandContext context;

    DWCi_InitRand(&context, (u32)OSGetTime());
    fn_806CF0B0(account, fn_806D1670());
    fn_806CF0D0(account, DWCi_Rand(&context, 0));
    DWCi_SetType(account, DWC_ACCOUNT_LOGIN_ID);
}

BOOL fn_806CFA30(const DWCAccount* account) {
    return fn_806CF090(account) == fn_806D1670();
}

BOOL fn_806CFA80(const DWCAccount* account) {
    return DWCi_GetType(account) == DWC_ACCOUNT_LOGIN_ID;
}

BOOL fn_806CFAA0(const DWCUserData* userData) {
    return fn_806CFA80(&userData->mAuthentic);
}

BOOL fn_806CFAC0(const DWCAccount* account) {
    return DWCi_GetType(account) != DWC_ACCOUNT_NONE;
}

BOOL fn_806CFAE0(const DWCAccount* account) {
    return DWCi_GetType(account) != DWC_ACCOUNT_NONE;
}

void fn_806CFB00(DWCUserData* userData) {
    fn_806CF700(userData, fn_806A72B0());
}

BOOL fn_806CFB40(const DWCUserData* userData) {
    u32 table[256];
    u32 data[USER_DATA_WORDS];
    u32 crc;

    fn_806A24DC(table, CRC32_POLYNOMIAL);
    DWCi_SwapEndianArray(data, userData, sizeof(DWCUserData));
    crc = fn_806A264C(table, data, CRC_SIZE);
    return crc == userData->mCrc;
}

// Removed by the linker. Reconstructed from the texts at 0x807C1CF4, 0x807C1D00 and 0x807C1D08; the name and body are not
// proven. Prints the words of the user data and if its checksum is right.
void DWCi_DumpUserData(const DWCUserData* userData) {
    const u32* data = (const u32*)userData;
    int i;

    for (i = 0; i < USER_DATA_WORDS; i++) {
        fn_806A76B0(DWC_ALL, "%08x: %08x\n", i * sizeof(u32), data[i]);
    }

    if (fn_806CFB40(userData)) {
        fn_806A76B0(DWC_ALL, "valid\n");
    } else {
        fn_806A76B0(DWC_ALL, "invalid\n");
    }
}

BOOL fn_806CFCC0(const DWCUserData* userData) {
    return (fn_806CFAA0(userData) && userData->mProfileId > 0) ? TRUE : FALSE;
}

void fn_806CFD00(DWCUserData* userData, const DWCAccount* account, int profileId) {
    u32 table[256];
    u32 data[USER_DATA_WORDS];

    userData->mAuthentic = *account;
    userData->mProfileId = profileId;
    fn_806A24DC(table, CRC32_POLYNOMIAL);
    DWCi_SwapEndianArray(data, userData, sizeof(DWCUserData));
    userData->mCrc = fn_806A264C(table, data, CRC_SIZE);
    userData->mFlags |= 1;
}

BOOL fn_806CFE90(const DWCUserData* userData) {
    return userData->mFlags & 1;
}

void fn_806CFEA0(DWCUserData* userData) {
    fn_806CFEB0(userData);
}

void fn_806CFEB0(DWCUserData* userData) {
    u32 table[256];
    u32 data[USER_DATA_WORDS];

    userData->mFlags &= ~1;
    fn_806A24DC(table, CRC32_POLYNOMIAL);
    DWCi_SwapEndianArray(data, userData, sizeof(DWCUserData));
    userData->mCrc = fn_806A264C(table, data, CRC_SIZE);
}

u64 fn_806D0030(const DWCAccount* account) {
    if (DWCi_GetType(account) == DWC_ACCOUNT_FRIEND_KEY) {
        return DWCi_GetFriendKey(account);
    }

    return 0;
}

static int DWCi_GetProfileId(u64 friendKey, u32 gameCode) {
    int i;

    for (i = 0; i < 2; i++) {
        if (DWCi_CheckFriendKey(friendKey, gameCode, i)) {
            return (int)(friendKey & 0xFFFFFFFF);
        }
    }

    return 0;
}

// Profile id of an entry: 0 if it is not valid, -1 if it is not known yet.
int fn_806D0060(const DWCUserData* userData, const DWCAccount* account) {
    switch (DWCi_GetType(account)) {
        case DWC_ACCOUNT_FRIEND_KEY:
            return DWCi_GetProfileId(fn_806D0030(account), userData->mGameCode);
        case DWC_ACCOUNT_GS_PROFILE:
            return account->mProfile.mProfileId;
        case DWC_ACCOUNT_LOGIN_ID:
            return -1;
        default:
            return 0;
    }
}

u64 fn_806D01C0(const DWCUserData* userData) {
    u64 friendKey = 0;

    if (userData->mProfileId != 0) {
        friendKey = DWCi_MakeFriendKey(userData->mProfileId, userData->mGameCode, 1);
    }

    return friendKey;
}

void fn_806D0260(DWCAccount* account, u64 friendKey) {
    memset(account, 0, sizeof(DWCAccount));
    account->mFriendKey.mLow = (u32)friendKey;
    account->mFriendKey.mHigh = (u32)(friendKey >> 32);
    DWCi_SetType(account, DWC_ACCOUNT_FRIEND_KEY);
}

void fn_806D02E0(DWCAccount* account, int profileId) {
    memset(account, 0, sizeof(DWCAccount));
    account->mProfile.mProfileId = profileId;
    DWCi_SetType(account, DWC_ACCOUNT_GS_PROFILE);
}

void fn_806D0350(const DWCUserData* userData, const DWCAccount* account, char* text) {
    fn_806CF570(account, userData->mGameCode, text);
}

BOOL fn_806D04E0(const DWCAccount* a, const DWCAccount* b) {
    u32 type = DWCi_GetType(a);

    if (type != DWCi_GetType(b)) {
        return FALSE;
    }

    if (type == DWC_ACCOUNT_GS_PROFILE) {
        return a->mProfile.mProfileId == b->mProfile.mProfileId;
    }
    if (type == DWC_ACCOUNT_LOGIN_ID) {
        return fn_806CF090(a) == fn_806CF090(b) && fn_806CF0A0(a) == fn_806CF0A0(b);
    }
    if (type == DWC_ACCOUNT_FRIEND_KEY) {
        return DWCi_GetFriendKey(a) == DWCi_GetFriendKey(b);
    }

    return FALSE;
}

// TRUE if the entry is a GameSpy profile id with both of its flags.
static inline BOOL DWCi_HasProfileFlags(const DWCAccount* account) {
    if (DWCi_GetType(account) == DWC_ACCOUNT_GS_PROFILE &&
        (DWCi_GetFlags(account) & DWC_ACCOUNT_ESTABLISHED) == DWC_ACCOUNT_ESTABLISHED &&
        (DWCi_GetFlags(account) & DWC_ACCOUNT_FLAG_08) == DWC_ACCOUNT_FLAG_08) {
        return TRUE;
    }

    return FALSE;
}

void fn_806D05A0(const DWCUserData* userData, const DWCAccount* account) {
    char loginId[LOGIN_ID_LENGTH];
    char friendKey[FRIEND_KEY_LENGTH];
    u32 type = DWCi_GetType(account);

    if (type == DWC_ACCOUNT_GS_PROFILE) {
        if (DWCi_HasProfileFlags(account)) {
            fn_806A76B0(DWC_DEBUG, " GS_ID : %d (ok)\n", account->mProfile.mProfileId);
        } else {
            fn_806A76B0(DWC_DEBUG, " GS_ID : %d\n", account->mProfile.mProfileId);
        }
    } else if (type == DWC_ACCOUNT_FRIEND_KEY) {
        DWCi_FriendKeyToText(DWCi_GetFriendKey(account), friendKey);
        fn_806A76B0(DWC_DEBUG, " F_KEY : %s\n", friendKey);
    } else if (type == DWC_ACCOUNT_LOGIN_ID) {
        fn_806CF570(account, userData->mGameCode, loginId);
        fn_806A76B0(DWC_DEBUG, " LN_ID : %s\n", loginId);
    } else {
        fn_806A76B0(DWC_DEBUG, " NO_DATA \n");
    }
}

void fn_806D0810(const DWCUserData* userData) {
    fn_806A76B0(DWC_ALL, "*******************************\n");
    fn_806A76B0(DWC_ALL, " [pseudo login id]\n");
    fn_806D05A0(userData, &userData->mPseudo);
    fn_806A76B0(DWC_ALL, "+++++++++++++++++++++++++++++++\n");
    fn_806A76B0(DWC_ALL, " [authentic login id]\n");
    fn_806D05A0(userData, &userData->mAuthentic);
    fn_806A76B0(DWC_ALL, "+++++++++++++++++++++++++++++++\n");
    fn_806A76B0(DWC_ALL, " GS_ID : %d\n", userData->mProfileId);
    fn_806A76B0(DWC_ALL, "*******************************\n");
}
