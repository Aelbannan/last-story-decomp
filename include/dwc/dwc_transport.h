// Transfer of data between the consoles of a match.
#ifndef DWC_TRANSPORT_H
#define DWC_TRANSPORT_H

#include "dwc/dwc.h"
#include "gt2.h"
#include <types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define DWC_CONNECTION_MAX 32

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

BOOL DWCi_IsSendableReliable(u8 aid, u16 type);
BOOL DWCi_SendReliable(u16 type, u8 aid, const void* buffer, int size);
void DWCi_InitTransport(DWCTransportInfo* info);
void DWCi_RecvCallback(GT2Connection connection, GT2Byte* message, int size, GT2Bool reliable);
void DWCi_PingCallback(GT2Connection connection, int latency);
void DWCi_TransportProcess(void);
void DWCi_ClearTransConnection(u8 aid);
void DWCi_ShutdownTransport(void);
void DWCi_ResetLastSomeDataRecvTimeByAid(u8 aid);
void DWCi_SendUnreliable(u8 fromAid, u8 toAid, const void* buffer, int size, BOOL relay);

#ifdef __cplusplus
}
#endif

#endif
