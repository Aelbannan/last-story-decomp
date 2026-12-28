#include "dwc/dwc_transport.h"

#include "dwc/dwc_common.h"
#include "dwc/dwc_main.h"
#include "dwc/dwc_match.h"
#include "dwc/dwc_memfunc.h"
#include "dwc/dwc_queue.h"

#include <string.h>

#define SEND_SPLIT_MAX 1465
#define UNRELIABLE_SIZE_MAX 1462
#define ALIVE_TIMEOUT 20000 // ms
#define BUFFER_RESERVE 0x207 // GT2 needs this for its own messages

// Types of a message; 2 to 4 are messages of the library.
enum MessageType {
    MESSAGE_NONE = 0,
    MESSAGE_USER = 1,
    MESSAGE_SYSTEM_2 = 2,
    MESSAGE_SYSTEM_3 = 3,
    MESSAGE_SYSTEM_4 = 4
};

// Header of a reliable message, in little endian order.
typedef struct ReliableHeader {
    /* 0x00 */ int mSize;
    /* 0x04 */ u16 mType;
    /* 0x06 */ char mMagic[2];
} ReliableHeader;

// Header of an unreliable message that the server passes on, in little endian order.
typedef struct RelayHeader {
    /* 0x00 */ char mMagic[3];
    /* 0x03 */ u8 mFromAid;
    /* 0x04 */ u32 mToAids; // one bit for each console
} RelayHeader;

#define RELIABLE_MAGIC "DT"
#define RELAY_MAGIC "F\xFCW"
#define MATCH_MAGIC "\xBBI\xCCM"
#define MATCH_COMMAND_SIZE 0x14
#define RELAY_HEADER_SIZE 8 // sizeof(RelayHeader)

static DWCTransportInfo* sTransport;

// The same as in dwc_match.c
static inline s64 DWCi_GetTick(void) {
    return OSGetTime();
}

static DWCTransportConnection* DWCs_GetTransConnection(u8 aid) {
    return &sTransport->mConnections[aid];
}

static void DWCs_HandleReliableMessage(GT2Connection connection, GT2Byte* message, int size);
static void DWCs_HandleUnreliableMessage(GT2Connection connection, GT2Byte* message, int size);
static void DWCs_RecvDataHeader(u8 aid, GT2Byte* message, int size);
static void DWCs_RecvDataBody(u8 aid, GT2Byte* message, int size);

static inline u16 DWCi_SwapEndian16(u16 value) {
    return (value >> 8) | (value << 8);
}

static int DWCi_GetSendState(u8 aid) {
    return sTransport->mConnections[aid].mSendState;
}

static int DWCi_GetRecvState(u8 aid) {
    return sTransport->mConnections[aid].mRecvState;
}

static int DWCi_GetFreeSpace(u8 aid) {
    int size = gt2GetOutgoingBufferFreeSpace(DWCi_GetGT2Connection(aid)) - BUFFER_RESERVE;

    return size > 0 ? size : 0;
}

// Size of a message of the library with its header
static int DWCi_GetMessageSize(u16 type) {
    int count;

    switch (type) {
        case MESSAGE_SYSTEM_2:
            return 0x24;
        case MESSAGE_SYSTEM_3:
            return 0x0C;
        case MESSAGE_SYSTEM_4:
            count = DWCi_NodeInfoList_GetCount() - 1;
            if (count == 0) {
                return 0x10;
            }
            return count * 0x18 + 0x10;
        default:
            return sizeof(ReliableHeader);
    }
}

static void DWCi_MakeHeader(ReliableHeader* header, u16 type, int size) {
    strncpy(header->mMagic, RELIABLE_MAGIC, sizeof(header->mMagic));
    header->mType = DWCi_SwapEndian16(type);
    header->mSize = DWCi_SwapEndian(size);
}

static u16 DWCi_GetHeaderType(const GT2Byte* message) {
    ReliableHeader header;

    DWCi_Np_CPUCopyFast(&header, message, sizeof(header));
    if (memcmp(header.mMagic, RELIABLE_MAGIC, sizeof(header.mMagic)) == 0) {
        return DWCi_SwapEndian16(header.mType);
    }

    return MESSAGE_NONE;
}

// Sends a reliable message, or queues it if older ones are still waiting.
static void DWCs_Send(u8 aid, const void* data, int size) {
    GT2Connection connection = DWCi_GetGT2Connection(aid);

    if (DWCi_ProcessReliableQueue()) {
        GT2Result result = gt2Send(connection, data, size, GT2True);

        if (result == GT2Success) {
            return;
        }
        DWC_Printf(DWC_SEND, "gt2Send() Failed code:%d\n", result);
    }

    if (!DWCi_InsertReliableQueue(connection, data, size)) {
        DWCi_SetError(6, -97630);
    }
}

static void DWCi_EndSend(DWCTransportConnection* connection, u8 aid, u16 type) {
    int size = connection->mSendSize;

    connection->mSendState = DWC_SEND_STATE_IDLE;
    connection->mSendBuffer = NULL;
    connection->mSendOffset = 0;
    connection->mSendSize = 0;
    if (sTransport->mSendCallback != NULL && type == MESSAGE_USER) {
        sTransport->mSendCallback(size, aid, sTransport->mSendParam);
    }
}

BOOL DWC_IsSendableReliable(u8 aid) {
    return DWCi_IsSendableReliable(aid, MESSAGE_USER);
}

BOOL DWCi_IsSendableReliable(u8 aid, u16 type) {
    int freeSpace;

    if (DWCi_IsError() || (type == MESSAGE_USER && !DWC_IsValidAID(aid))) {
        DWC_Printf(DWC_WARN, "aid %d is unavailable.\n", aid);
        return FALSE;
    }

    if (!DWCi_IsValidAID(aid)) {
        DWC_Printf(DWC_WARN, "aid %d doesn't have GT2 connection.\n", aid);
        return FALSE;
    }

    if (DWCi_GetSendState(aid) == DWC_SEND_STATE_BUSY) {
        DWC_Printf(DWC_SEND, "+++ Cannot send to %d from %d (busy)\n", aid, DWC_GetMyAID());
        return FALSE;
    }

    freeSpace = DWCi_GetFreeSpace(aid);
    if (freeSpace < DWCi_GetMessageSize(type)) {
        DWC_Printf(DWC_SEND, "+++ Cannot send to %d from %d (outgoing buffer is not enough) %d < %d\n", aid,
                    DWC_GetMyAID(), freeSpace, DWCi_GetMessageSize(type));
        return FALSE;
    }

    return DWCi_IsReliableQueueFree() ? TRUE : FALSE;
}

BOOL DWC_SendReliable(u8 aid, const void* buffer, int size) {
    return DWCi_SendReliable(MESSAGE_USER, aid, buffer, size);
}

BOOL DWCi_SendReliable(u16 type, u8 aid, const void* buffer, int size) {
    DWCTransportConnection* connection = &sTransport->mConnections[aid];
    ReliableHeader header;

    if (!DWCi_IsSendableReliable(aid, type)) {
        return FALSE;
    }

    connection->mSendState = DWC_SEND_STATE_BUSY;
    connection->mSendBuffer = buffer;
    connection->mSendOffset = 0;
    connection->mSendSize = size;

    DWCi_MakeHeader(&header, type, size);
    DWCs_Send(aid, &header, sizeof(header));

    if (size > sTransport->mSendSplitMax) {
        size = sTransport->mSendSplitMax;
    }
    if (size > DWCi_GetFreeSpace(aid)) {
        return TRUE;
    }

    DWCs_Send(aid, buffer, size);

    connection->mSendOffset += size;
    if (connection->mSendOffset == connection->mSendSize) {
        DWCi_EndSend(connection, aid, type);
    }

    return TRUE;
}

BOOL DWC_SendUnreliable(u8 aid, const void* buffer, int size) {
    if (DWCi_IsError()) {
        return FALSE;
    }

    if (!DWC_IsValidAID(aid)) {
        DWC_Printf(DWC_WARN, "aid %d is now unavailable.\n", aid);
        return FALSE;
    }

    if (size > UNRELIABLE_SIZE_MAX) {
        DWC_Printf(DWC_SEND, "+++ SendUnreliable size is too large ( %d > %d )\n", size, UNRELIABLE_SIZE_MAX);
        return FALSE;
    }

    DWCi_SendUnreliable(DWC_GetMyAID(), aid, buffer, size, TRUE);
    if (sTransport->mSendCallback != NULL) {
        sTransport->mSendCallback(size, aid, sTransport->mSendParam);
    }
    return TRUE;
}

BOOL DWC_SetRecvBuffer(u8 aid, void* buffer, int size) {
    DWCTransportConnection* connection = &sTransport->mConnections[aid];

    if (DWCi_GetRecvState(aid) == DWC_RECV_STATE_BODY) {
        DWC_Printf(DWC_RECV, "+++ Cannot set recv buffer\n");
        return FALSE;
    }

    connection->mRecvBuffer = buffer;
    connection->mRecvBufferSize = size;
    connection->mRecvState = DWC_RECV_STATE_HEADER;
    connection->mRecvOffset = 0;
    connection->mRecvSize = 0;
    return TRUE;
}

BOOL DWC_Ping(u8 aid) {
    GT2Connection connection;

    if (DWCi_IsError()) {
        return FALSE;
    }

    connection = DWCi_GetGT2Connection(aid);
    if (aid == DWC_GetMyAID() || connection == NULL || gt2GetConnectionState(connection) != GT2Connected) {
        DWC_Printf(DWC_SEND, "DWC_Ping:not connected yet:%d\n", aid);
        return FALSE;
    }

    gt2Ping(connection);
    return TRUE;
}

BOOL DWC_SetUserSendCallback(DWCUserSendCallback callback, void* param) {
    if (sTransport == NULL) {
        return FALSE;
    }

    sTransport->mSendCallback = callback;
    sTransport->mSendParam = param;
    return TRUE;
}

BOOL DWC_SetUserRecvCallback(DWCUserRecvCallback callback, void* param) {
    if (sTransport == NULL) {
        return FALSE;
    }

    sTransport->mRecvCallback = callback;
    sTransport->mRecvParam = param;
    return TRUE;
}

BOOL DWC_SetUserRecvTimeoutCallback(DWCUserRecvTimeoutCallback callback, void* param) {
    if (sTransport == NULL) {
        return FALSE;
    }

    sTransport->mRecvTimeoutCallback = callback;
    sTransport->mRecvTimeoutParam = param;
    return TRUE;
}

BOOL DWC_SetUserPingCallback(DWCUserPingCallback callback, void* param) {
    if (sTransport == NULL) {
        return FALSE;
    }

    sTransport->mPingCallback = callback;
    sTransport->mPingParam = param;
    return TRUE;
}

BOOL DWC_SetSendSplitMax(u8 aid, u32 time) {
    s64 now;

    if (sTransport == NULL) {
        return FALSE;
    }

    sTransport->mConnections[aid].mRecvTimeout = time;
    now = OSGetTime();
    sTransport->mConnections[aid].mRecvTime = now;
    return TRUE;
}

BOOL DWC_SetConnectionKeepAliveTime(u32 time) {
    if (sTransport == NULL || time == 0) {
        return FALSE;
    }

    sTransport->mAliveTimeout = time;
    return TRUE;
}

static u32 DWCi_GetAliveTimeout(void) {
    if (sTransport != NULL) {
        return sTransport->mAliveTimeout;
    }

    return 0;
}

void DWCi_InitTransport(DWCTransportInfo* info) {
    sTransport = info;
    memset(info, 0, sizeof(DWCTransportInfo));
    sTransport->mSendSplitMax = SEND_SPLIT_MAX;
    DWC_SetConnectionKeepAliveTime(ALIVE_TIMEOUT);
    DWCi_InitReliableQueue();
}

void DWCi_RecvCallback(GT2Connection connection, GT2Byte* message, int size, GT2Bool reliable) {
    u8 aid;

    if (sTransport == NULL) {
        return;
    }

    if (message == NULL || size == 0) {
        DWC_Printf(DWC_WARN, "Recv NULL message %x, size = %d\n", message, size);
        return;
    }

    aid = DWCi_GetConnectionAID(connection);
    if (aid < DWC_CONNECTION_MAX && aid != DWC_GetMyAID()) {
        DWCi_ResetLastSomeDataRecvTimeByAid(aid);
    }

    if (reliable) {
        DWCs_HandleReliableMessage(connection, message, size);
    } else {
        DWCs_HandleUnreliableMessage(connection, message, size);
    }
}

void DWCi_PingCallback(GT2Connection connection, int latency) {
    if (sTransport->mPingCallback != NULL) {
        u8 aid = DWCi_GetConnectionAID(connection);

        sTransport->mPingCallback(latency, aid, sTransport->mPingParam);
    }
}

// Follows the public decompilation yannicksuter/mscharged-decomp (CC0).
void DWCi_TransportProcess(void) {
    u8* aids;
    int count;
    int i;
    s64 now;
    u32 timeout;

    if (sTransport == NULL) {
        return;
    }

    count = DWC_GetAIDList(&aids);
    now = DWCi_GetTick();
    timeout = DWCi_GetAliveTimeout();

    // close the connections that are silent for too long
    if (DWC_IsServerMyself() || (DWCi_IsServerChanging() && DWCi_IsBackupMine())) {
        for (i = 0; i < count; i++) {
            u32 elapsed;
            s64 lastAlive;
            u8 aid = aids[i];

            if (aid == DWC_GetMyAID()) {
                continue;
            }

            lastAlive = sTransport->mConnections[aid].mLastAlive;
            elapsed = DWC_TICKS_TO_MSEC(now - lastAlive);
            if (elapsed > timeout) {
                DWC_Printf(DWC_RECV,
                            "shutdown client: DWCi_TransportProcess:timeout aid=%d,time=%d[ms],timeout time=%d[ms]\n",
                            aid, elapsed, lastAlive);
                DWCi_CloseConnectionHard(aid);
                DWCi_SendServerPolling(1);
            }
        }
    } else {
        u8 aid = DWCi_GetServerOrSubServerAID();

        if (aid != 0xFF && aid != DWC_GetMyAID()) {
            s64 lastAlive = sTransport->mConnections[aid].mLastAlive;
            u32 elapsed = DWC_TICKS_TO_MSEC(now - lastAlive);
            if (elapsed > timeout) {
                DWC_Printf(DWC_RECV,
                            "shutdown server: DWCi_TransportProcess:timeout aid=%d,time=%d[ms],timeout time=%d[ms]\n",
                            aid, elapsed, lastAlive);
                DWCi_CloseConnectionHard(aid);
            }
        }
    }

    for (i = 0; i < count; i++) {
        u8 aid = aids[i];

        DWCi_ProcessReliableQueue();

        if (DWC_IsValidAID(aid)) {
            s64 recvTime = DWCi_GetTick();
            DWCTransportConnection* connection = DWCs_GetTransConnection(aid);

            if (sTransport->mRecvTimeoutCallback != NULL && connection->mRecvTimeout > 0) {
                u32 elapsed = DWC_TICKS_TO_MSEC(recvTime - connection->mRecvTime);

                if (elapsed > connection->mRecvTimeout) {
                    DWC_Printf(DWC_RECV, "DWCi_TransportProcess:timeout aid=%d,time=%d[ms],timeout time=%d[ms]\n",
                               aid, elapsed, connection->mRecvTimeout);
                    sTransport->mRecvTimeoutCallback(aid, sTransport->mRecvTimeoutParam);
                    connection->mRecvTime = recvTime;
                }
            }
        }

        if (aid != DWC_GetMyAID() && DWCi_GetSendState(aid) == DWC_SEND_STATE_BUSY) {
            int rest;
            int size;
            int freeSpace;
            DWCTransportConnection* connection = DWCs_GetTransConnection(aid);

            rest = connection->mSendSize - connection->mSendOffset;
            if (rest > sTransport->mSendSplitMax) {
                size = sTransport->mSendSplitMax;
            } else {
                size = rest;
            }

            freeSpace = DWCi_GetFreeSpace(aid);
            if (freeSpace < size) {
                DWC_Printf(DWC_SEND, "DWCi_TransportProcess:freeSpace < sendSize:aid:%d, %d < %d\n", aid, freeSpace,
                           size);
                continue;
            }

            DWCs_Send(aid, connection->mSendBuffer + connection->mSendOffset, size);
            connection->mSendOffset += size;
            if (connection->mSendOffset == connection->mSendSize) {
                DWCi_EndSend(connection, aid, MESSAGE_USER);
            }
        }
    }
}

void DWCi_ClearTransConnection(u8 aid) {
    if (sTransport == NULL) {
        return;
    }

    sTransport->mConnections[aid].mSendOffset = 0;
    sTransport->mConnections[aid].mRecvOffset = 0;
    sTransport->mConnections[aid].mSendSize = 0;
    sTransport->mConnections[aid].mRecvSize = 0;
    sTransport->mConnections[aid].mSendState = DWC_SEND_STATE_IDLE;
    sTransport->mConnections[aid].mRecvBuffer = NULL;
    sTransport->mConnections[aid].mRecvBufferSize = 0;
    sTransport->mConnections[aid].mRecvState = DWC_RECV_STATE_NO_BUFFER;
    sTransport->mConnections[aid].mRecvType = MESSAGE_NONE;
}

void DWCi_ShutdownTransport(void) {
    sTransport = NULL;
    DWCi_CleanupReliableQueue();
}

void DWCi_ResetLastSomeDataRecvTimeByAid(u8 aid) {
    s64 now = OSGetTime();

    sTransport->mConnections[aid].mLastAlive = now;
}

// Sends an unreliable message. Without a connection to the console the server passes it on.
void DWCi_SendUnreliable(u8 fromAid, u8 toAid, const void* buffer, int size, BOOL relay) {
    BOOL needsRelay = FALSE;
    GT2Connection connection = DWCi_GetGT2Connection(toAid);

    if (connection == NULL) {
        if (!DWC_IsServerMyself()) {
            DWCNodeInfo* server = DWCi_NodeInfoList_GetNodeInfoForIndex(0);

            connection = DWCi_GetGT2Connection(server->mAid);
            if (connection == NULL) {
                DWC_Printf(DWC_SEND, "+++ drop relay unreliable data. (aid %d->%d)\n", fromAid, toAid);
                DWC_Printf(DWC_SEND, "+++ sv gt2Connection is NULL.(sv aid:%d myaid:%d)\n", server->mAid,
                            DWC_GetMyAID());
                return;
            }
            DWC_Printf(DWC_SEND, "+++ forward unreliable. sent(aid %d->%d)\n", fromAid, toAid);
            needsRelay = TRUE;
        } else {
            DWC_Printf(DWC_SEND, "+++ drop relay unreliable data. (aid %d->%d)\n", fromAid, toAid);
            return;
        }
    }

    if (relay == TRUE && needsRelay == TRUE) {
        RelayHeader* header = DWC_Alloc(4, size + RELAY_HEADER_SIZE);

        if (header == NULL) {
            return;
        }

        strncpy(header->mMagic, RELAY_MAGIC, sizeof(header->mMagic));
        header->mFromAid = fromAid;
        header->mToAids = DWCi_SwapEndian(1 << toAid);
        DWCi_Np_CPUCopyFast(header + 1, buffer, size);
        gt2Send(connection, (const GT2Byte*)header, size + RELAY_HEADER_SIZE, GT2False);
        if (header != NULL) {
            DWC_Free(4, header, 0);
        }
    } else {
        gt2Send(connection, buffer, size, GT2False);
    }
}

// Removed by the linker. Reconstructed from the text at 0x807C1AD0; the name and body are not proven.
// Sends an unreliable message to the server, which passes it on to the consoles of the bitmap.
BOOL DWCi_SendUnreliableToServer(u32 toAids, const void* buffer, int size) {
    u8 serverAid;
    RelayHeader* header;

    if (DWCi_IsError()) {
        return FALSE;
    }

    serverAid = DWC_GetServerAID();
    if (!DWC_IsValidAID(serverAid)) {
        DWC_Printf(DWC_WARN, "server is now unavailable.\n");
        return FALSE;
    }

    header = DWC_Alloc(4, size + RELAY_HEADER_SIZE);
    if (header == NULL) {
        return FALSE;
    }

    strncpy(header->mMagic, RELAY_MAGIC, sizeof(header->mMagic));
    header->mFromAid = DWC_GetMyAID();
    header->mToAids = DWCi_SwapEndian(toAids);
    DWCi_Np_CPUCopyFast(header + 1, buffer, size);
    gt2Send(DWCi_GetGT2Connection(serverAid), (const GT2Byte*)header, size + RELAY_HEADER_SIZE, GT2False);
    DWC_Free(4, header, 0);
    return TRUE;
}

static void DWCs_HandleReliableMessage(GT2Connection connection, GT2Byte* message, int size) {
    u8 aid = DWCi_GetConnectionAID(connection);

    if (aid == 0xFF) {
        DWC_Printf(DWC_RECV, "+++ Invalid connection. has no DWCConnectionInfo\n");
        DWCi_SetError(6, -97640);
        return;
    }

    switch (DWCi_GetRecvState(aid)) {
        case DWC_RECV_STATE_NO_BUFFER: {
            u16 type = DWCi_GetHeaderType(message);

            if (type >= MESSAGE_SYSTEM_2 && type <= MESSAGE_SYSTEM_4) {
                DWCs_RecvDataHeader(aid, message, size);
            } else {
                DWC_Printf(DWC_RECV, "+++ Recv buffer is not set\n");
            }
            break;
        }
        case DWC_RECV_STATE_HEADER:
            DWCs_RecvDataHeader(aid, message, size);
            break;
        case DWC_RECV_STATE_BODY:
            DWCs_RecvDataBody(aid, message, size);
            break;
        case DWC_RECV_STATE_SYSTEM_DATA: {
            DWCTransportConnection* info = &sTransport->mConnections[aid];

            info->mRecvState = info->mLastRecvState;
            switch (info->mRecvType) {
                case MESSAGE_SYSTEM_2:
                case MESSAGE_SYSTEM_3:
                case MESSAGE_SYSTEM_4:
                    DWCi_ProcessMatchSynPacket(aid, info->mRecvType, (u32*)message);
                    break;
            }
            break;
        }
        case DWC_RECV_STATE_ERROR:
            DWC_Printf(DWC_RECV, "+++ Recv size is too large ( buffer size = %d < %d )\n",
                        sTransport->mConnections[aid].mRecvBufferSize, size);
            sTransport->mConnections[aid].mRecvState = DWC_RECV_STATE_HEADER;
            sTransport->mConnections[aid].mRecvOffset = 0;
            sTransport->mConnections[aid].mRecvSize = 0;
            break;
        default:
            DWC_Printf(DWC_ERROR, "Recv error (state is %d).\n", DWCi_GetRecvState(aid));
            DWCi_SetError(6, -97610);
            break;
    }
}

static void DWCs_HandleUnreliableMessage(GT2Connection connection, GT2Byte* message, int size) {
    DWCTransportConnection* info;
    u8 fromAid;
    u8 aid = DWCi_GetConnectionAID(connection);
    BOOL isRelay = FALSE;
    BOOL isForMe = FALSE;
    u8 i;

    if (aid == 0xFF) {
        DWC_Printf(DWC_RECV, "+++ Invalid connection. has no DWCConnectionInfo\n");
        DWCi_SetError(6, -97640);
        return;
    }

    fromAid = aid;
    if ((u32)size >= MATCH_COMMAND_SIZE && strncmp((const char*)message, MATCH_MAGIC, 4) == 0) {
        DWCi_HandleGT2UnreliableMatchCommandMessage(message, size);
        return;
    }

    if (size >= RELAY_HEADER_SIZE && memcmp(message, RELAY_MAGIC, 3) == 0) {
        isRelay = TRUE;
    }

    if (isRelay == TRUE) {
        const RelayHeader* header = (const RelayHeader*)message;
        u32 toAids = DWCi_SwapEndian(header->mToAids);

        fromAid = header->mFromAid;
        if (!DWC_IsServerMyself()) {
            if (toAids & (1 << DWC_GetMyAID())) {
                isForMe = TRUE;
            } else {
                return;
            }
        } else {
            DWC_Printf(DWC_RECV, "+++ fwd received unreliable. sent(aid %d->%08x)\n", fromAid, toAids);
            for (i = 0; i < DWC_CONNECTION_MAX; i++) {
                if (toAids & (1 << i)) {
                    if (i == DWC_GetMyAID()) {
                        isForMe = TRUE;
                    } else {
                        DWCi_SendUnreliable(fromAid, i, message, size, FALSE);
                    }
                }
            }
        }

        if (!isForMe) {
            return;
        }
    }

    info = &sTransport->mConnections[fromAid];
    if (isRelay == TRUE) {
        message += RELAY_HEADER_SIZE;
        size -= RELAY_HEADER_SIZE;
    }

    if (info->mRecvBuffer != NULL && info->mRecvBufferSize >= size) {
        if (sTransport->mRecvCallback != NULL) {
            sTransport->mRecvCallback(fromAid, message, size, sTransport->mRecvParam);
        }
        if (sTransport->mRecvTimeoutCallback != NULL && info->mRecvTimeout != 0) {
            s64 now = OSGetTime();

            info->mRecvTime = now;
        }
    } else {
        DWC_Printf(DWC_RECV, "Recv data size is too large (%d > %d)\n", size, info->mRecvBufferSize);
    }
}

// Reads the header of a reliable message.
static void DWCs_RecvDataHeader(u8 aid, GT2Byte* message, int size) {
    DWCTransportConnection* connection = &sTransport->mConnections[aid];
    u16 type;

    connection->mLastRecvState = connection->mRecvState;
    type = DWCi_GetHeaderType(message);

    switch (type) {
        case MESSAGE_USER: {
            ReliableHeader header;

            if (size != sizeof(ReliableHeader)) {
                DWC_Printf(DWC_RECV, "+++ Invalid header from aid %d\n", aid);
                return;
            }

            DWCi_Np_CPUCopyFast(&header, message, sizeof(header));
            header.mSize = DWCi_SwapEndian(header.mSize);
            header.mType = DWCi_SwapEndian16(header.mType);
            connection->mRecvSize = header.mSize;
            connection->mRecvOffset = 0;
            if (connection->mRecvBuffer != NULL && connection->mRecvBufferSize >= connection->mRecvSize) {
                connection->mRecvState = DWC_RECV_STATE_BODY;
            } else {
                connection->mRecvState = DWC_RECV_STATE_ERROR;
            }
            break;
        }
        case MESSAGE_SYSTEM_2:
        case MESSAGE_SYSTEM_3:
        case MESSAGE_SYSTEM_4:
            DWC_Printf(DWC_RECV, "Received system header(%d).\n", type);
            connection->mRecvState = DWC_RECV_STATE_SYSTEM_DATA;
            break;
        default:
            DWC_Printf(DWC_RECV, "+++ Invalid header from aid %d (type:%d)\n", aid, type);
            break;
    }

    connection->mRecvType = type;
}

// Reads the data of a reliable message.
static void DWCs_RecvDataBody(u8 aid, GT2Byte* message, int size) {
    DWCTransportConnection* connection = &sTransport->mConnections[aid];

    if (DWCi_GetRecvState(aid) == DWC_RECV_STATE_BODY) {
        if (connection->mRecvOffset + size > connection->mRecvBufferSize) {
            DWC_Printf(DWC_ERROR, "Recv buffer over flow.\n");
            DWCi_SetError(6, -97620);
            return;
        }
        DWCi_Np_CPUCopyFast(connection->mRecvBuffer + connection->mRecvOffset, message, size);
    }

    connection->mRecvOffset += size;
    DWC_Printf(DWC_RECV, "aid = %d size = %d/%d state = %d incoming buffer = %d\n", aid, connection->mRecvOffset,
                connection->mRecvSize, DWCi_GetRecvState(aid),
                gt2GetIncomingBufferFreeSpace(DWCi_GetGT2Connection(aid)));

    if (connection->mRecvOffset == connection->mRecvSize) {
        int recvSize = connection->mRecvSize;

        connection->mRecvState = DWC_RECV_STATE_HEADER;
        connection->mRecvOffset = 0;
        connection->mRecvSize = 0;
        if (sTransport->mRecvCallback != NULL) {
            sTransport->mRecvCallback(aid, connection->mRecvBuffer, recvSize, sTransport->mRecvParam);
        }
    }

    if (sTransport->mRecvTimeoutCallback != NULL && connection->mRecvTimeout != 0) {
        s64 now = OSGetTime();

        connection->mRecvTime = now;
    }
}
