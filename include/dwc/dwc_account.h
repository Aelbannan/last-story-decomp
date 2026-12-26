// Accounts of the DWC library: login ids, friend keys and the user data that the game saves.
#ifndef DWC_ACCOUNT_H
#define DWC_ACCOUNT_H

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

// Kinds of an account entry (the lowest two flags).
enum DWCAccountType {
    DWC_ACCOUNT_NONE = 0,
    DWC_ACCOUNT_LOGIN_ID = 1,   // user id and player id
    DWC_ACCOUNT_FRIEND_KEY = 2, // friend key
    DWC_ACCOUNT_GS_PROFILE = 3  // GameSpy profile id
};

// Further flags of an account entry.
enum DWCAccountFlag {
    DWC_ACCOUNT_TYPE_MASK = 0x03,
    DWC_ACCOUNT_ESTABLISHED = 0x04, // both sides are buddies
    DWC_ACCOUNT_FLAG_08 = 0x08,
    DWC_ACCOUNT_FLAG_10 = 0x10,
    DWC_ACCOUNT_FLAG_20 = 0x20
};

// One entry of the friend list, or a login id. 0x0C bytes. The flags are common to all kinds; the way the game copies an entry
// (0x8050EBCC) shows that they are inside the union.
typedef union DWCAccount {
    /* 0x00 */ u32 mFlags; // 21 bits of flags, 11 bits of the user id
    struct {
        /* 0x00 */ u32 mFlags;
        /* 0x04 */ u32 mUserId; // low word
        /* 0x08 */ u32 mPlayerId;
    } mLoginId;
    struct {
        /* 0x00 */ u32 mFlags;
        /* 0x04 */ u32 mLow; // profile id
        /* 0x08 */ u32 mHigh; // check value
    } mFriendKey;
    struct {
        /* 0x00 */ u32 mFlags;
        /* 0x04 */ int mProfileId;
        /* 0x08 */ u32 mUnk08;
    } mProfile;
} DWCAccount;

// Data of the player; the game keeps it in its save. 0x40 bytes.
typedef struct DWCUserData {
    /* 0x00 */ u32 mSize;
    /* 0x04 */ DWCAccount mPseudo;
    /* 0x10 */ DWCAccount mAuthentic;
    /* 0x1C */ int mProfileId;
    /* 0x20 */ u32 mFlags; // 1: changed, must be saved
    /* 0x24 */ u32 mGameCode;
    /* 0x28 */ u32 mReserved[5];
    /* 0x3C */ u32 mCrc;
} DWCUserData;

// Login ids
u64 fn_806CF090(const DWCAccount* account);
u32 fn_806CF0A0(const DWCAccount* account);
void fn_806CF0B0(DWCAccount* account, u64 userId);
void fn_806CF0D0(DWCAccount* account, u32 playerId);

// Friend list entries
BOOL fn_806CF0E0(const DWCAccount* account);
BOOL fn_806CF130(const DWCAccount* account);
BOOL fn_806CF160(const DWCAccount* account);
BOOL fn_806CF190(const DWCAccount* account);
BOOL fn_806CF1A0(const DWCAccount* account);
int fn_806CF1B0(const DWCAccount* account);
void fn_806CF1C0(DWCAccount* account);
void fn_806CF200(DWCAccount* account, BOOL set);
void fn_806CF250(DWCAccount* account, BOOL set);
void fn_806CF2A0(DWCAccount* account, BOOL set);

BOOL fn_806CF2F0(const DWCUserData* userData, u64 friendKey);
void fn_806CF3A0(u64 value, int bits, char* text);
void fn_806CF570(const DWCAccount* account, u32 gameCode, char* text);
void fn_806CF700(DWCUserData* userData, u32 gameCode);
void fn_806CF960(DWCAccount* account);
BOOL fn_806CFA30(const DWCAccount* account);
BOOL fn_806CFA80(const DWCAccount* account);
BOOL fn_806CFAA0(const DWCUserData* userData);
BOOL fn_806CFAC0(const DWCAccount* account);
BOOL fn_806CFAE0(const DWCAccount* account);
void fn_806CFB00(DWCUserData* userData);
BOOL fn_806CFB40(const DWCUserData* userData);
BOOL fn_806CFCC0(const DWCUserData* userData);
void fn_806CFD00(DWCUserData* userData, const DWCAccount* account, int profileId);
BOOL fn_806CFE90(const DWCUserData* userData);
void fn_806CFEA0(DWCUserData* userData);
void fn_806CFEB0(DWCUserData* userData);
u64 fn_806D0030(const DWCAccount* account);
int fn_806D0060(const DWCUserData* userData, const DWCAccount* account);
u64 fn_806D01C0(const DWCUserData* userData);
void fn_806D0260(DWCAccount* account, u64 friendKey);
void fn_806D02E0(DWCAccount* account, int profileId);
void fn_806D0350(const DWCUserData* userData, const DWCAccount* account, char* text);
BOOL fn_806D04E0(const DWCAccount* a, const DWCAccount* b);
void fn_806D05A0(const DWCUserData* userData, const DWCAccount* account);
void fn_806D0810(const DWCUserData* userData);

#ifdef __cplusplus
}
#endif

#endif
