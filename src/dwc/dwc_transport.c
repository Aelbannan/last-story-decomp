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

static void fn_806CE910(GT2Connection connection, GT2Byte* message, int size);
static void fn_806CEB00(GT2Connection connection, GT2Byte* message, int size);
static void fn_806CED40(u8 aid, GT2Byte* message, int size);
static void fn_806CEED0(u8 aid, GT2Byte* message, int size);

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
    int size = gt2GetOutgoingBufferFreeSpace(fn_806B14D0(aid)) - BUFFER_RESERVE;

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
            count = fn_806CCCB0() - 1;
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

    fn_806A9CA0(&header, message, sizeof(header));
    if (memcmp(header.mMagic, RELIABLE_MAGIC, sizeof(header.mMagic)) == 0) {
        return DWCi_SwapEndian16(header.mType);
    }

    return MESSAGE_NONE;
}

// Sends a reliable message, or queues it if older ones are still waiting.
static void DWCi_SendReliable(GT2Connection connection, const void* data, int size) {
    if (fn_806CD610()) {
        GT2Result result = gt2Send(connection, data, size, GT2True);

        if (result == GT2Success) {
            return;
        }
        fn_806A76B0(DWC_SEND, "gt2Send() Failed code:%d\n", result);
    }

    if (!fn_806CD740(connection, data, size)) {
        fn_806A7130(6, -97630);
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

BOOL fn_806CD870(u8 aid) {
    return fn_806CD880(aid, MESSAGE_USER);
}

BOOL fn_806CD880(u8 aid, u16 type) {
    int freeSpace;

    if (fn_806A7110() || (type == MESSAGE_USER && !fn_806B1170(aid))) {
        fn_806A76B0(DWC_WARN, "aid %d is unavailable.\n", aid);
        return FALSE;
    }

    if (!fn_806B1730(aid)) {
        fn_806A76B0(DWC_WARN, "aid %d doesn't have GT2 connection.\n", aid);
        return FALSE;
    }

    if (DWCi_GetSendState(aid) == DWC_SEND_STATE_BUSY) {
        fn_806A76B0(DWC_SEND, "+++ Cannot send to %d from %d (busy)\n", aid, fn_806B0E30());
        return FALSE;
    }

    freeSpace = DWCi_GetFreeSpace(aid);
    if (freeSpace < DWCi_GetMessageSize(type)) {
        fn_806A76B0(DWC_SEND, "+++ Cannot send to %d from %d (outgoing buffer is not enough) %d < %d\n", aid,
                    fn_806B0E30(), freeSpace, DWCi_GetMessageSize(type));
        return FALSE;
    }

    return fn_806CD5E0() ? TRUE : FALSE;
}

BOOL fn_806CDA90(u8 aid, const void* buffer, int size) {
    return fn_806CDAB0(MESSAGE_USER, aid, buffer, size);
}

BOOL fn_806CDAB0(u16 type, u8 aid, const void* buffer, int size) {
    DWCTransportConnection* connection = &sTransport->mConnections[aid];
    ReliableHeader header;

    if (!fn_806CD880(aid, type)) {
        return FALSE;
    }

    connection->mSendState = DWC_SEND_STATE_BUSY;
    connection->mSendBuffer = buffer;
    connection->mSendOffset = 0;
    connection->mSendSize = size;

    DWCi_MakeHeader(&header, type, size);
    DWCi_SendReliable(fn_806B14D0(aid), &header, sizeof(header));

    if (size > sTransport->mSendSplitMax) {
        size = sTransport->mSendSplitMax;
    }
    if (size > DWCi_GetFreeSpace(aid)) {
        return TRUE;
    }

    DWCi_SendReliable(fn_806B14D0(aid), buffer, size);

    connection->mSendOffset += size;
    if (connection->mSendOffset == connection->mSendSize) {
        DWCi_EndSend(connection, aid, type);
    }

    return TRUE;
}

BOOL fn_806CDD00(u8 aid, const void* buffer, int size) {
    if (fn_806A7110()) {
        return FALSE;
    }

    if (!fn_806B1170(aid)) {
        fn_806A76B0(DWC_WARN, "aid %d is now unavailable.\n", aid);
        return FALSE;
    }

    if (size > UNRELIABLE_SIZE_MAX) {
        fn_806A76B0(DWC_SEND, "+++ SendUnreliable size is too large ( %d > %d )\n", size, UNRELIABLE_SIZE_MAX);
        return FALSE;
    }

    fn_806CE750(fn_806B0E30(), aid, buffer, size, TRUE);
    if (sTransport->mSendCallback != NULL) {
        sTransport->mSendCallback(size, aid, sTransport->mSendParam);
    }
    return TRUE;
}

BOOL fn_806CDE00(u8 aid, void* buffer, int size) {
    DWCTransportConnection* connection = &sTransport->mConnections[aid];

    if (DWCi_GetRecvState(aid) == DWC_RECV_STATE_BODY) {
        fn_806A76B0(DWC_RECV, "+++ Cannot set recv buffer\n");
        return FALSE;
    }

    connection->mRecvBuffer = buffer;
    connection->mRecvBufferSize = size;
    connection->mRecvState = DWC_RECV_STATE_HEADER;
    connection->mRecvOffset = 0;
    connection->mRecvSize = 0;
    return TRUE;
}

BOOL fn_806CDE80(u8 aid) {
    GT2Connection connection;

    if (fn_806A7110()) {
        return FALSE;
    }

    connection = fn_806B14D0(aid);
    if (aid == fn_806B0E30() || connection == NULL || gt2GetConnectionState(connection) != GT2Connected) {
        fn_806A76B0(DWC_SEND, "DWC_Ping:not connected yet:%d\n", aid);
        return FALSE;
    }

    gt2Ping(connection);
    return TRUE;
}

BOOL fn_806CDF30(DWCUserSendCallback callback, void* param) {
    if (sTransport == NULL) {
        return FALSE;
    }

    sTransport->mSendCallback = callback;
    sTransport->mSendParam = param;
    return TRUE;
}

BOOL fn_806CDF60(DWCUserRecvCallback callback, void* param) {
    if (sTransport == NULL) {
        return FALSE;
    }

    sTransport->mRecvCallback = callback;
    sTransport->mRecvParam = param;
    return TRUE;
}

BOOL fn_806CDF90(DWCUserRecvTimeoutCallback callback, void* param) {
    if (sTransport == NULL) {
        return FALSE;
    }

    sTransport->mRecvTimeoutCallback = callback;
    sTransport->mRecvTimeoutParam = param;
    return TRUE;
}

BOOL fn_806CDFC0(DWCUserPingCallback callback, void* param) {
    if (sTransport == NULL) {
        return FALSE;
    }

    sTransport->mPingCallback = callback;
    sTransport->mPingParam = param;
    return TRUE;
}

BOOL fn_806CDFF0(u8 aid, u32 time) {
    s64 now;

    if (sTransport == NULL) {
        return FALSE;
    }

    sTransport->mConnections[aid].mRecvTimeout = time;
    now = OSGetTime();
    sTransport->mConnections[aid].mRecvTime = now;
    return TRUE;
}

BOOL fn_806CE060(u32 time) {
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

void fn_806CE090(DWCTransportInfo* info) {
    sTransport = info;
    memset(info, 0, sizeof(DWCTransportInfo));
    sTransport->mSendSplitMax = SEND_SPLIT_MAX;
    fn_806CE060(ALIVE_TIMEOUT);
    fn_806CD540();
}

void fn_806CE0F0(GT2Connection connection, GT2Byte* message, int size, GT2Bool reliable) {
    u8 aid;

    if (sTransport == NULL) {
        return;
    }

    if (message == NULL || size == 0) {
        fn_806A76B0(DWC_WARN, "Recv NULL message %x, size = %d\n", message, size);
        return;
    }

    aid = fn_806B1570(connection);
    if (aid < DWC_CONNECTION_MAX && aid != fn_806B0E30()) {
        fn_806CE700(aid);
    }

    if (reliable) {
        fn_806CE910(connection, message, size);
    } else {
        fn_806CEB00(connection, message, size);
    }
}

void fn_806CE1E0(GT2Connection connection, int latency) {
    if (sTransport->mPingCallback != NULL) {
        u8 aid = fn_806B1570(connection);

        sTransport->mPingCallback(latency, aid, sTransport->mPingParam);
    }
}

// Tells the game that nothing was received from a console for too long. Its name is descriptive.
static void DWCi_CheckRecvTimeout(u8 aid) {
    if (fn_806B1170(aid)) {
        s64 now = OSGetTime();
        DWCTransportConnection* connection = &sTransport->mConnections[aid];

        if (sTransport->mRecvTimeoutCallback != NULL && connection->mRecvTimeout != 0) {
            u32 timeout = connection->mRecvTimeout;
            u32 elapsed = DWC_TICKS_TO_MSEC(now - connection->mRecvTime);

            if (elapsed > timeout) {
                fn_806A76B0(DWC_RECV, "DWCi_TransportProcess:timeout aid=%d,time=%d[ms],timeout time=%d[ms]\n",
                            aid, elapsed, timeout);
                sTransport->mRecvTimeoutCallback(aid, sTransport->mRecvTimeoutParam);
                connection->mRecvTime = now;
            }
        }
    }
}

// Sends the next part of a long message. Its name is descriptive.
static void DWCi_ContinueSend(u8 aid) {
    if (aid != fn_806B0E30()) {
        DWCTransportConnection* connection = &sTransport->mConnections[aid];

        if (DWCi_GetSendState(aid) == DWC_SEND_STATE_BUSY) {
            int size = connection->mSendSize - connection->mSendOffset;
            int freeSpace;

            if (size > sTransport->mSendSplitMax) {
                size = sTransport->mSendSplitMax;
            }

            freeSpace = DWCi_GetFreeSpace(aid);
            if (freeSpace < size) {
                fn_806A76B0(DWC_SEND, "DWCi_TransportProcess:freeSpace < sendSize:aid:%d, %d < %d\n", aid, freeSpace,
                            size);
                return;
            }

            DWCi_SendReliable(fn_806B14D0(aid), connection->mSendBuffer + connection->mSendOffset, size);

            connection->mSendOffset += size;
            if (connection->mSendOffset == connection->mSendSize) {
                DWCi_EndSend(connection, aid, MESSAGE_USER);
            }
        }
    }
}

void fn_806CE250(void) {
    u8* aids;
    int count;
    int i;
    s64 now;
    u32 timeout;

    if (sTransport == NULL) {
        return;
    }

    count = fn_806B0EB0(&aids);
    now = OSGetTime();
    timeout = DWCi_GetAliveTimeout();

    // close the connections that are silent for too long
    if (fn_806B12F0() || (fn_806CCB40() && fn_806CB4C0())) {
        for (i = 0; i < count; i++) {
            u32 elapsed;
            s64 lastAlive;
            u8 aid = aids[i];

            if (aid == fn_806B0E30()) {
                continue;
            }

            lastAlive = sTransport->mConnections[aid].mLastAlive;
            elapsed = DWC_TICKS_TO_MSEC(now - lastAlive);
            if (elapsed > timeout) {
                fn_806A76B0(DWC_RECV,
                            "shutdown client: DWCi_TransportProcess:timeout aid=%d,time=%d[ms],timeout time=%d[ms]\n",
                            aid, elapsed, lastAlive);
                fn_806B1A00(aid);
                fn_806CB8F0(1);
            }
        }
    } else {
        u8 aid = fn_806B30A0();

        if (aid != 0xFF && aid != fn_806B0E30()) {
            s64 lastAlive = sTransport->mConnections[aid].mLastAlive;
            u32 elapsed = DWC_TICKS_TO_MSEC(now - lastAlive);
            if (elapsed > timeout) {
                fn_806A76B0(DWC_RECV,
                            "shutdown server: DWCi_TransportProcess:timeout aid=%d,time=%d[ms],timeout time=%d[ms]\n",
                            aid, elapsed, lastAlive);
                fn_806B1A00(aid);
            }
        }
    }

    for (i = 0; i < count; i++) {
        u8 aid = aids[i];

        fn_806CD610();
        DWCi_CheckRecvTimeout(aid);
        DWCi_ContinueSend(aid);
    }
}

void fn_806CE660(u8 aid) {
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

void fn_806CE6F0(void) {
    sTransport = NULL;
    fn_806CD560();
}

void fn_806CE700(u8 aid) {
    s64 now = OSGetTime();

    sTransport->mConnections[aid].mLastAlive = now;
}

// Sends an unreliable message. Without a connection to the console the server passes it on.
void fn_806CE750(u8 fromAid, u8 toAid, const void* buffer, int size, BOOL relay) {
    BOOL needsRelay = FALSE;
    GT2Connection connection = fn_806B14D0(toAid);

    if (connection == NULL) {
        if (!fn_806B12F0()) {
            DWCNodeInfo* server = fn_806CCED0(0);

            connection = fn_806B14D0(server->mAid);
            if (connection == NULL) {
                fn_806A76B0(DWC_SEND, "+++ drop relay unreliable data. (aid %d->%d)\n", fromAid, toAid);
                fn_806A76B0(DWC_SEND, "+++ sv gt2Connection is NULL.(sv aid:%d myaid:%d)\n", server->mAid,
                            fn_806B0E30());
                return;
            }
            fn_806A76B0(DWC_SEND, "+++ forward unreliable. sent(aid %d->%d)\n", fromAid, toAid);
            needsRelay = TRUE;
        } else {
            fn_806A76B0(DWC_SEND, "+++ drop relay unreliable data. (aid %d->%d)\n", fromAid, toAid);
            return;
        }
    }

    if (relay == TRUE && needsRelay == TRUE) {
        RelayHeader* header = fn_806A72E0(4, size + RELAY_HEADER_SIZE);

        if (header == NULL) {
            return;
        }

        strncpy(header->mMagic, RELAY_MAGIC, sizeof(header->mMagic));
        header->mFromAid = fromAid;
        header->mToAids = DWCi_SwapEndian(1 << toAid);
        fn_806A9CA0(header + 1, buffer, size);
        gt2Send(connection, (const GT2Byte*)header, size + RELAY_HEADER_SIZE, GT2False);
        if (header != NULL) {
            fn_806A7400(4, header, 0);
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

    if (fn_806A7110()) {
        return FALSE;
    }

    serverAid = fn_806B1250();
    if (!fn_806B1170(serverAid)) {
        fn_806A76B0(DWC_WARN, "server is now unavailable.\n");
        return FALSE;
    }

    header = fn_806A72E0(4, size + RELAY_HEADER_SIZE);
    if (header == NULL) {
        return FALSE;
    }

    strncpy(header->mMagic, RELAY_MAGIC, sizeof(header->mMagic));
    header->mFromAid = fn_806B0E30();
    header->mToAids = DWCi_SwapEndian(toAids);
    fn_806A9CA0(header + 1, buffer, size);
    gt2Send(fn_806B14D0(serverAid), (const GT2Byte*)header, size + RELAY_HEADER_SIZE, GT2False);
    fn_806A7400(4, header, 0);
    return TRUE;
}

static void fn_806CE910(GT2Connection connection, GT2Byte* message, int size) {
    u8 aid = fn_806B1570(connection);

    if (aid == 0xFF) {
        fn_806A76B0(DWC_RECV, "+++ Invalid connection. has no DWCConnectionInfo\n");
        fn_806A7130(6, -97640);
        return;
    }

    switch (DWCi_GetRecvState(aid)) {
        case DWC_RECV_STATE_NO_BUFFER: {
            u16 type = DWCi_GetHeaderType(message);

            if (type >= MESSAGE_SYSTEM_2 && type <= MESSAGE_SYSTEM_4) {
                fn_806CED40(aid, message, size);
            } else {
                fn_806A76B0(DWC_RECV, "+++ Recv buffer is not set\n");
            }
            break;
        }
        case DWC_RECV_STATE_HEADER:
            fn_806CED40(aid, message, size);
            break;
        case DWC_RECV_STATE_BODY:
            fn_806CEED0(aid, message, size);
            break;
        case DWC_RECV_STATE_SYSTEM_DATA: {
            DWCTransportConnection* info = &sTransport->mConnections[aid];

            info->mRecvState = info->mLastRecvState;
            switch (info->mRecvType) {
                case MESSAGE_SYSTEM_2:
                case MESSAGE_SYSTEM_3:
                case MESSAGE_SYSTEM_4:
                    fn_806B97B0(aid, info->mRecvType, (u32*)message);
                    break;
            }
            break;
        }
        case DWC_RECV_STATE_ERROR:
            fn_806A76B0(DWC_RECV, "+++ Recv size is too large ( buffer size = %d < %d )\n",
                        sTransport->mConnections[aid].mRecvBufferSize, size);
            sTransport->mConnections[aid].mRecvState = DWC_RECV_STATE_HEADER;
            sTransport->mConnections[aid].mRecvOffset = 0;
            sTransport->mConnections[aid].mRecvSize = 0;
            break;
        default:
            fn_806A76B0(DWC_ERROR, "Recv error (state is %d).\n", DWCi_GetRecvState(aid));
            fn_806A7130(6, -97610);
            break;
    }
}

static void fn_806CEB00(GT2Connection connection, GT2Byte* message, int size) {
    DWCTransportConnection* info;
    u8 fromAid;
    u8 aid = fn_806B1570(connection);
    BOOL isRelay = FALSE;
    BOOL isForMe = FALSE;
    u8 i;

    if (aid == 0xFF) {
        fn_806A76B0(DWC_RECV, "+++ Invalid connection. has no DWCConnectionInfo\n");
        fn_806A7130(6, -97640);
        return;
    }

    fromAid = aid;
    if ((u32)size >= MATCH_COMMAND_SIZE && strncmp((const char*)message, MATCH_MAGIC, 4) == 0) {
        fn_806C9CE0(message, size);
        return;
    }

    if (size >= RELAY_HEADER_SIZE && memcmp(message, RELAY_MAGIC, 3) == 0) {
        isRelay = TRUE;
    }

    if (isRelay == TRUE) {
        const RelayHeader* header = (const RelayHeader*)message;
        u32 toAids = DWCi_SwapEndian(header->mToAids);

        fromAid = header->mFromAid;
        if (!fn_806B12F0()) {
            if (toAids & (1 << fn_806B0E30())) {
                isForMe = TRUE;
            } else {
                return;
            }
        } else {
            fn_806A76B0(DWC_RECV, "+++ fwd received unreliable. sent(aid %d->%08x)\n", fromAid, toAids);
            for (i = 0; i < DWC_CONNECTION_MAX; i++) {
                if (toAids & (1 << i)) {
                    if (i == fn_806B0E30()) {
                        isForMe = TRUE;
                    } else {
                        fn_806CE750(fromAid, i, message, size, FALSE);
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
        fn_806A76B0(DWC_RECV, "Recv data size is too large (%d > %d)\n", size, info->mRecvBufferSize);
    }
}

// Reads the header of a reliable message.
static void fn_806CED40(u8 aid, GT2Byte* message, int size) {
    DWCTransportConnection* connection = &sTransport->mConnections[aid];
    u16 type;

    connection->mLastRecvState = connection->mRecvState;
    type = DWCi_GetHeaderType(message);

    switch (type) {
        case MESSAGE_USER: {
            ReliableHeader header;

            if (size != sizeof(ReliableHeader)) {
                fn_806A76B0(DWC_RECV, "+++ Invalid header from aid %d\n", aid);
                return;
            }

            fn_806A9CA0(&header, message, sizeof(header));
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
            fn_806A76B0(DWC_RECV, "Received system header(%d).\n", type);
            connection->mRecvState = DWC_RECV_STATE_SYSTEM_DATA;
            break;
        default:
            fn_806A76B0(DWC_RECV, "+++ Invalid header from aid %d (type:%d)\n", aid, type);
            break;
    }

    connection->mRecvType = type;
}

// Reads the data of a reliable message.
static void fn_806CEED0(u8 aid, GT2Byte* message, int size) {
    DWCTransportConnection* connection = &sTransport->mConnections[aid];

    if (DWCi_GetRecvState(aid) == DWC_RECV_STATE_BODY) {
        if (connection->mRecvOffset + size > connection->mRecvBufferSize) {
            fn_806A76B0(DWC_ERROR, "Recv buffer over flow.\n");
            fn_806A7130(6, -97620);
            return;
        }
        fn_806A9CA0(connection->mRecvBuffer + connection->mRecvOffset, message, size);
    }

    connection->mRecvOffset += size;
    fn_806A76B0(DWC_RECV, "aid = %d size = %d/%d state = %d incoming buffer = %d\n", aid, connection->mRecvOffset,
                connection->mRecvSize, DWCi_GetRecvState(aid),
                gt2GetIncomingBufferFreeSpace(fn_806B14D0(aid)));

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
