// Transfer of data between the consoles of a match.
#ifndef DWC_TRANSPORT_H
#define DWC_TRANSPORT_H

#include "gt2.h"
#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DWC_CONNECTION_MAX 32

typedef void (*DWCUserSendCallback)(int size, u8 aid, void* param);
typedef void (*DWCUserRecvCallback)(u8 aid, u8* buffer, int size, void* param);
typedef void (*DWCUserRecvTimeoutCallback)(u8 aid, void* param);
typedef void (*DWCUserPingCallback)(int latency, u8 aid, void* param);

enum DWCSendState {
    DWC_SEND_STATE_IDLE = 0,
    DWC_SEND_STATE_BUSY = 1
};

enum DWCRecvState {
    DWC_RECV_STATE_NO_BUFFER = 0,
    DWC_RECV_STATE_HEADER = 1,       // waits for a header
    DWC_RECV_STATE_BODY = 2,         // waits for the data
    DWC_RECV_STATE_SYSTEM_DATA = 3,  // waits for data of the library
    DWC_RECV_STATE_ERROR = 4         // the data does not fit into the buffer
};

// 0x40 bytes
typedef struct DWCTransportConnection {
    /* 0x00 */ const u8* mSendBuffer;
    /* 0x04 */ u8* mRecvBuffer;
    /* 0x08 */ int mRecvBufferSize;
    /* 0x0C */ int mSendOffset;
    /* 0x10 */ int mRecvOffset;
    /* 0x14 */ int mSendSize;
    /* 0x18 */ int mRecvSize;
    /* 0x1C */ u8 mSendState;
    /* 0x1D */ u8 mRecvState;
    /* 0x1E */ u8 mLastRecvState;
    /* 0x20 */ u16 mUnk20;
    /* 0x22 */ u16 mRecvType;
    /* 0x28 */ s64 mRecvTime;
    /* 0x30 */ u32 mRecvTimeout; // ms, 0: no timeout
    /* 0x38 */ s64 mLastAlive;
} DWCTransportConnection;

// 0x828 bytes
typedef struct DWCTransportInfo {
    /* 0x000 */ DWCTransportConnection mConnections[DWC_CONNECTION_MAX];
    /* 0x800 */ DWCUserSendCallback mSendCallback;
    /* 0x804 */ DWCUserRecvCallback mRecvCallback;
    /* 0x808 */ DWCUserRecvTimeoutCallback mRecvTimeoutCallback;
    /* 0x80C */ DWCUserPingCallback mPingCallback;
    /* 0x810 */ void* mSendParam;
    /* 0x814 */ void* mRecvParam;
    /* 0x818 */ void* mRecvTimeoutParam;
    /* 0x81C */ void* mPingParam;
    /* 0x820 */ u16 mSendSplitMax;
    /* 0x824 */ u32 mAliveTimeout; // ms
} DWCTransportInfo;

BOOL fn_806CD870(u8 aid);
BOOL fn_806CD880(u8 aid, u16 type);
BOOL fn_806CDA90(u8 aid, const void* buffer, int size);
BOOL fn_806CDAB0(u16 type, u8 aid, const void* buffer, int size);
BOOL fn_806CDD00(u8 aid, const void* buffer, int size);
BOOL fn_806CDE00(u8 aid, void* buffer, int size);
BOOL fn_806CDE80(u8 aid);
BOOL fn_806CDF30(DWCUserSendCallback callback, void* param);
BOOL fn_806CDF60(DWCUserRecvCallback callback, void* param);
BOOL fn_806CDF90(DWCUserRecvTimeoutCallback callback, void* param);
BOOL fn_806CDFC0(DWCUserPingCallback callback, void* param);
BOOL fn_806CDFF0(u8 aid, u32 time);
BOOL fn_806CE060(u32 time);
void fn_806CE090(DWCTransportInfo* info);
void fn_806CE0F0(GT2Connection connection, GT2Byte* message, int size, GT2Bool reliable);
void fn_806CE1E0(GT2Connection connection, int latency);
void fn_806CE250(void);
void fn_806CE660(u8 aid);
void fn_806CE6F0(void);
void fn_806CE700(u8 aid);
void fn_806CE750(u8 fromAid, u8 toAid, const void* buffer, int size, BOOL relay);

#ifdef __cplusplus
}
#endif

#endif
