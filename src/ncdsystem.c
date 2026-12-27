#include "ncdsystem.h"

#include <revolution/IPC.h>
#include <revolution/OS.h>
#include <string.h>

#define NCD_HEAP_SIZE 0x1B60

// Flags of a profile
#define NCD_PROFILE_WIRED 0x01
#define NCD_PROFILE_DHCP 0x06
#define NCD_PROFILE_PROXY 0x10
#define NCD_PROFILE_ENABLED 0x80

// Requests to the driver
enum {
    NCD_IOCTL_READ_CONFIG = 3,
    NCD_IOCTL_WRITE_CONFIG = 4,
    NCD_IOCTL_READ_CONFIG2 = 5,
    NCD_IOCTL_WRITE_CONFIG2 = 6,
    NCD_IOCTL_GET_LINK_STATUS = 7,
    NCD_IOCTL_GET_MAC_ADDRESS = 8
};

// 0x91C bytes
typedef struct NCDProfile {
    u8 mFlags;                 // +0x000, NCD_PROFILE_
    u8 mUnk001[3];
    NCDIpProfile mIp;          // +0x004
    NCDAdjustProfile mAdjust;  // +0x018
    NCDProxyProfile mProxy;    // +0x024
    NCDNetifConfig mNetif;     // +0x7C0
} NCDProfile;

// 0x1B5C bytes, the settings of the console
typedef struct NCDConfig {
    u8 mUnk0[6];
    u8 mUnk6;  // +0x6, NCDIfConfig::mUnk001
    u8 mUnk7;
    NCDProfile mProfiles[NCD_PROFILE_NUM];  // +0x8
} NCDConfig;

static s32 fn_8069832C(const char* name, NCDConfig* config, s32 request);

static u32 s_ncdState = 0;
static NCDConfig* s_ncdHeapLo = NULL;

char __NCDVersion[] = "<< RVL_SDK - NCD \trelease build: Jun  9 2009 11:59:48 (0x4199_60831) >>";
char* s_ncdVersion = __NCDVersion;

static OSMutex s_ncdSystem ALIGN(32) = {0};
static s32 lbl_80833100[8] ALIGN(32) = {0};       // result and number of the current profile
static IPCIOVector lbl_80833120[4] ALIGN(32) = {0};

s32 NCDGetCurrentIfConfig(NCDIfConfig* config) {
    s32 result = NCD_RESULT_SUCCESS;
    NCDConfig* current;
    s32 index;

    if (config == (NCDIfConfig*)NULL) {
        return NCD_RESULT_INVALID_ARGUMENT;
    }
    NCDInit();
    result = fn_8069832C("NCDGetCurrentIfConfig", NULL, NCD_IOCTL_READ_CONFIG);
    if (result == NCD_RESULT_SUCCESS) {
        current = s_ncdHeapLo;
        index = lbl_80833100[1];
        if (index < 0 || index >= NCD_PROFILE_NUM) {
            result = NCD_RESULT_NO_PROFILE;
        } else {
            if (current->mProfiles[index].mFlags & NCD_PROFILE_WIRED) {
                config->mMedia = NCD_MEDIA_WIRED;
                memcpy(&config->mNetif.mWired, &current->mProfiles[index].mNetif.mWired, sizeof(NCDWiredConfig));
            } else {
                config->mMedia = NCD_MEDIA_WIRELESS;
                memcpy(&config->mNetif.mWireless, &current->mProfiles[index].mNetif.mWireless,
                       sizeof(NCDWirelessConfig));
            }
            config->mUnk001 = current->mUnk6;
        }
    }
    OSUnlockMutex(&s_ncdSystem);
    return result;
}

s32 NCDGetCurrentIpConfig(NCDIpConfig* config) {
    s32 result = NCD_RESULT_SUCCESS;
    NCDConfig* current;
    s32 index;

    if (config == (NCDIpConfig*)NULL) {
        return NCD_RESULT_INVALID_ARGUMENT;
    }
    NCDInit();
    result = fn_8069832C("NCDGetCurrentIpConfig", NULL, NCD_IOCTL_READ_CONFIG);
    if (result == NCD_RESULT_SUCCESS) {
        current = s_ncdHeapLo;
        index = lbl_80833100[1];
        if (index < 0 || index >= NCD_PROFILE_NUM) {
            result = NCD_RESULT_NO_PROFILE;
        } else {
            memcpy(&config->mAdjust, &current->mProfiles[index].mAdjust, sizeof(NCDAdjustProfile));
            if (current->mProfiles[index].mFlags & NCD_PROFILE_DHCP) {
                config->mUseDhcp = TRUE;
                memcpy(&config->mIp, &current->mProfiles[index].mIp, sizeof(NCDIpProfile));
            } else {
                config->mUseDhcp = FALSE;
                memcpy(&config->mIp, &current->mProfiles[index].mIp, sizeof(NCDIpProfile));
            }
            if (current->mProfiles[index].mFlags & NCD_PROFILE_PROXY) {
                config->mUseProxy = TRUE;
                memcpy(&config->mProxy, &current->mProfiles[index].mProxy, sizeof(NCDProxyProfile));
            } else {
                config->mUseProxy = FALSE;
                memset(&config->mProxy, 0, sizeof(NCDProxyProfile));
            }
        }
    }
    OSUnlockMutex(&s_ncdSystem);
    return result;
}

s32 fn_80697F84(void) {
    s32 result;
    s32 fd;

    if (OSGetCurrentThread() == NULL) {
        return NCD_RESULT_NO_THREAD;
    }
    NCDInit();
    fd = IOS_Open("/dev/net/ncd/manage", IPC_OPEN_NONE);
    if (fd < 0) {
        if (fd == IPC_RESULT_NOEXISTS_INTERNAL) {
            result = NCD_RESULT_NO_DEVICE;
        } else {
            result = NCD_RESULT_IPC_ERROR;
        }
    } else {
        lbl_80833120[0].base = lbl_80833100;
        lbl_80833120[0].length = sizeof(lbl_80833100);
        if (IOS_Ioctlv(fd, NCD_IOCTL_GET_LINK_STATUS, 0, 1, lbl_80833120) < 0) {
            result = NCD_RESULT_IPC_ERROR;
        } else {
            result = lbl_80833100[0];
            if (result == NCD_RESULT_SUCCESS) {
                result = lbl_80833100[1] >= 0 ? lbl_80833100[1] : NCD_RESULT_FAILURE;
            }
        }
        if (IOS_Close(fd) < 0) {
            result = NCD_RESULT_FAILURE;
        }
    }
    OSUnlockMutex(&s_ncdSystem);
    return result;
}

s32 fn_80698088(u8* address) {
    s32 result = NCD_RESULT_SUCCESS;
    s32 fd;

    if (address == (u8*)NULL) {
        return NCD_RESULT_INVALID_ARGUMENT;
    }
    if (OSGetCurrentThread() == NULL) {
        return NCD_RESULT_NO_THREAD;
    }
    NCDInit();
    fd = IOS_Open("/dev/net/ncd/manage", IPC_OPEN_NONE);
    if (fd < 0) {
        if (fd == IPC_RESULT_NOEXISTS_INTERNAL) {
            result = NCD_RESULT_NO_DEVICE;
        } else {
            result = NCD_RESULT_IPC_ERROR;
        }
    } else {
        lbl_80833120[0].base = lbl_80833100;
        lbl_80833120[0].length = sizeof(lbl_80833100);
        lbl_80833120[1].base = s_ncdHeapLo;
        lbl_80833120[1].length = 6;
        if (IOS_Ioctlv(fd, NCD_IOCTL_GET_MAC_ADDRESS, 0, 2, lbl_80833120) < 0) {
            result = NCD_RESULT_IPC_ERROR;
        } else {
            result = lbl_80833100[0];
            if (result == NCD_RESULT_SUCCESS) {
                memcpy(address, s_ncdHeapLo, 6);
            }
        }
        if (IOS_Close(fd) < 0) {
            result = NCD_RESULT_FAILURE;
        }
    }
    OSUnlockMutex(&s_ncdSystem);
    return result;
}

s32 NCDiGetEnabledConfigList(u32* wired, u32* wireless, u32* wirelessType1) {
    s32 result = NCD_RESULT_SUCCESS;
    u32 wiredBits = 0;
    u32 wirelessBits = 0;
    u32 type1Bits = 0;
    NCDConfig* current;
    u8 flags;
    int i;

    NCDInit();
    result = fn_8069832C("NCDiGetEnabledConfigList", NULL, NCD_IOCTL_READ_CONFIG);
    if (result == NCD_RESULT_SUCCESS) {
        current = s_ncdHeapLo;
        for (i = 0; i < NCD_PROFILE_NUM; i++) {
            NCDProfile* profile = &current->mProfiles[i];

            flags = profile->mFlags;
            if (flags & NCD_PROFILE_ENABLED) {
                if (flags & NCD_PROFILE_WIRED) {
                    wiredBits |= 1 << i;
                } else {
                    if (profile->mNetif.mWireless.mConfigMethod != 1) {
                        wirelessBits |= 1 << i;
                    }
                    if (profile->mNetif.mWireless.mConfigMethod == 1) {
                        type1Bits |= 1 << i;
                    }
                }
            }
        }
    }
    OSUnlockMutex(&s_ncdSystem);
    if (wired != NULL) {
        *wired = wiredBits;
    }
    if (wireless != NULL) {
        *wireless = wirelessBits;
    }
    if (wirelessType1 != NULL) {
        *wirelessType1 = type1Bits;
    }
    return result;
}

// Reads the settings into the buffer of the library or writes them. The name of the caller is not used.
static s32 fn_8069832C(const char* name, NCDConfig* config, s32 request) {
    s32 result = NCD_RESULT_SUCCESS;
    s32 fd;

    if (OSGetCurrentThread() == NULL) {
        return NCD_RESULT_NO_THREAD;
    }
    NCDInit();
    fd = IOS_Open("/dev/net/ncd/manage", IPC_OPEN_NONE);
    if (fd < 0) {
        if (fd == IPC_RESULT_NOEXISTS_INTERNAL) {
            result = NCD_RESULT_NO_DEVICE;
        } else {
            result = NCD_RESULT_IPC_ERROR;
        }
    } else {
        lbl_80833120[0].base = s_ncdHeapLo;
        lbl_80833120[0].length = sizeof(NCDConfig);
        lbl_80833120[1].base = lbl_80833100;
        lbl_80833120[1].length = sizeof(lbl_80833100);
        switch (request) {
        case NCD_IOCTL_READ_CONFIG:
        case NCD_IOCTL_READ_CONFIG2:
            if (IOS_Ioctlv(fd, request, 0, 2, lbl_80833120) < 0) {
                result = NCD_RESULT_IPC_ERROR;
            } else {
                result = lbl_80833100[0];
                if (result == NCD_RESULT_SUCCESS && config != (NCDConfig*)NULL) {
                    memcpy(config, s_ncdHeapLo, sizeof(NCDConfig));
                }
            }
            break;
        case NCD_IOCTL_WRITE_CONFIG:
        case NCD_IOCTL_WRITE_CONFIG2:
            if (config != (NCDConfig*)NULL) {
                memcpy(s_ncdHeapLo, config, sizeof(NCDConfig));
            }
            if (IOS_Ioctlv(fd, request, 1, 1, lbl_80833120) < 0) {
                result = NCD_RESULT_IPC_ERROR;
            } else {
                result = lbl_80833100[0];
            }
            break;
        }
        if (IOS_Close(fd) < 0) {
            result = NCD_RESULT_FAILURE;
        }
    }
    OSUnlockMutex(&s_ncdSystem);
    return result;
}

// Starts the library if needed and locks it; the caller unlocks s_ncdSystem.
void NCDInit(void) {
    BOOL enabled = OSDisableInterrupts();
    if ((s_ncdState & 1) == 0) {
        u8* lo;
        u8* hi;

        OSRegisterVersion(s_ncdVersion);
        OSInitMutex(&s_ncdSystem);
        lo = (u8*)ROUND_UP((u32)IPCGetBufferLo(), 32);
        hi = (u8*)IPCGetBufferHi();
        if ((u32)(hi - lo) < NCD_HEAP_SIZE) {
            OSPanic("ncdsystem.c", 1500, "Could not reserve heap for NCD library from IPC arena");
        }
        IPCSetBufferLo(lo + NCD_HEAP_SIZE);
        s_ncdHeapLo = (NCDConfig*)lo;
        memset(lo, 0, NCD_HEAP_SIZE);
        memset(lbl_80833100, 0, sizeof(lbl_80833100));
        memset(lbl_80833120, 0, sizeof(lbl_80833120));
        s_ncdState |= 1;
    }
    OSRestoreInterrupts(enabled);
    OSLockMutex(&s_ncdSystem);
}
