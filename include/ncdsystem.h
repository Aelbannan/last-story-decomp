#ifndef NCDSYSTEM_H
#define NCDSYSTEM_H

#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

// Network configuration of the console ("NCD" library). NCDGetCurrentIfConfig, NCDGetCurrentIpConfig and
// NCDiGetEnabledConfigList are named by their strings in the game; the names of the constants and members are
// descriptive.

#define NCD_PROFILE_NUM 3

enum {
    NCD_RESULT_SUCCESS = 0,
    NCD_RESULT_FAILURE = -1,
    NCD_RESULT_IPC_ERROR = -2,
    NCD_RESULT_INVALID_ARGUMENT = -3,
    NCD_RESULT_NO_THREAD = -5,
    NCD_RESULT_NO_PROFILE = -7,
    NCD_RESULT_NO_DEVICE = -8
};

enum {
    NCD_MEDIA_WIRELESS = 1,
    NCD_MEDIA_WIRED = 2
};

typedef struct NCDWiredConfig {
    u8 mUnk0[4];
} NCDWiredConfig;

typedef struct NCDWirelessConfig {
    u8 mUnk000[2];
    u8 mConfigMethod;  // +0x002
    u8 mUnk003[0x159];
} NCDWirelessConfig;

typedef union NCDNetifConfig {
    NCDWiredConfig mWired;
    NCDWirelessConfig mWireless;
} NCDNetifConfig;

// 0x15E bytes
typedef struct NCDIfConfig {
    u8 mMedia;  // +0x000, NCD_MEDIA_
    u8 mUnk001;
    NCDNetifConfig mNetif;  // +0x002
} NCDIfConfig;

typedef struct NCDIpProfile {
    u8 mUnk00[0x14];
} NCDIpProfile;

typedef struct NCDAdjustProfile {
    u8 mUnk00[0xC];
} NCDAdjustProfile;

// One proxy, 0x148 bytes
typedef struct NCDProxyConfig {
    u8 mIsUsed;           // +0x000
    u8 mHasUser;          // +0x001
    u8 mUnk002[2];        // +0x002
    char mHost[0x100];    // +0x004
    u16 mPort;            // +0x104
    char mUser[0x21];     // +0x106
    char mPassword[0x21]; // +0x127
} NCDProxyConfig;

typedef struct NCDProxyProfile {
    NCDProxyConfig mHttp;   // +0x000
    NCDProxyConfig mHttps;  // +0x148
    u8 mUnk290[0x50C];      // +0x290
} NCDProxyProfile;

// 0x7C4 bytes
typedef struct NCDIpConfig {
    BOOL mUseDhcp;              // +0x000
    BOOL mUseProxy;             // +0x004
    NCDIpProfile mIp;           // +0x008
    NCDAdjustProfile mAdjust;   // +0x01C
    NCDProxyProfile mProxy;     // +0x028
} NCDIpConfig;

void NCDInit(void);
s32 NCDGetCurrentIfConfig(NCDIfConfig* config);  // 0x80697D34
s32 NCDGetCurrentIpConfig(NCDIpConfig* config);  // 0x80697E2C
s32 fn_80697F84(void);                           // state of the connection, or an error
s32 fn_80698088(u8* address);                    // copies the 6 bytes of the MAC address
s32 NCDiGetEnabledConfigList(u32* wired, u32* wireless, u32* wirelessType1);  // 0x806981B0, one bit for each profile

#ifdef __cplusplus
}
#endif

#endif
