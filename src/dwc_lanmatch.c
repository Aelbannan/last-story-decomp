#include "dwc_lanmatch.h"

#include "dwc/dwc_common.h"

#include <string.h>

#define PORT 12345
#define PLAYER_MAX 16

enum LanMatchState {
    LAN_MATCH_STATE_ERROR = 0,
    LAN_MATCH_STATE_LISTEN = 1,
    LAN_MATCH_STATE_ACCEPT = 2,
    LAN_MATCH_STATE_CONNECT = 3,
    LAN_MATCH_STATE_CONNECTED = 4,
    LAN_MATCH_STATE_6 = 6,
    LAN_MATCH_STATE_START = 7,
    LAN_MATCH_STATE_PLAY = 8
};

// A connection and the player that it belongs to
typedef struct LanMatchConnection {
    /* 0x00 */ GT2Connection mConnection;
    /* 0x04 */ int mPlayer;
} LanMatchConnection;

typedef struct LanMatchSocket {
    /* 0x00 */ GT2Socket mSocket;
    /* 0x04 */ GT2ConnectionCallbacks mCallbacks;
    /* 0x14 */ LanMatchConnection mConnections[PLAYER_MAX];
    /* 0x94 */ int mSlots[PLAYER_MAX]; // index of each player's connection, or -1
    /* 0xD4 */ int mPlayerNum;         // with this console
} LanMatchSocket;

// The server sends the addresses of all players.
typedef struct LanMatchPlayerList {
    /* 0x00 */ int mPlayer;
    /* 0x04 */ u32 mIps[PLAYER_MAX];
} LanMatchPlayerList;

typedef struct LanMatchPeer {
    /* 0x00 */ u32 mIp;
    /* 0x04 */ BOOL mIsComplete;
} LanMatchPeer;

typedef struct LanMatchControl {
    /* 0x000 */ int mState;
    /* 0x004 */ u8 mUnk004[0x8];
    /* 0x00C */ BOOL mIsSearchDone;
    /* 0x010 */ u8 mUnk010[0x44];
    /* 0x054 */ LanMatchSocket mSocket;
    /* 0x12C */ LanMatchPlayerList mPlayerList;
    /* 0x170 */ u32 mMyIp;
    /* 0x174 */ int mMyPlayer;
    /* 0x178 */ int mPlayerNum;
    /* 0x17C */ LanMatchPeer mPeers[PLAYER_MAX];
    /* 0x1FC */ void (*mStartCallback)(int result);
    /* 0x200 */ void (*mRecvCallback)(int player, GT2Byte* message, int size);
    /* 0x204 */ void (*mSendCallback)(int size, int player);
} LanMatchControl;

static LanMatchControl* sControl;
static LanMatchSocket* sSocket;

static GT2Connection* AddConnection(int player) {
    int slot;

    for (slot = 0; sSocket->mConnections[slot].mConnection != NULL && slot < PLAYER_MAX; slot++) {
    }

    if (slot < PLAYER_MAX) {
        sSocket->mSlots[player] = slot;
        sSocket->mConnections[slot].mPlayer = player;
        return &sSocket->mConnections[slot].mConnection;
    }

    return NULL;
}

static GT2Connection* GetConnection(int player) {
    int slot = sSocket->mSlots[player];

    if (slot == -1) {
        return NULL;
    }

    return &sSocket->mConnections[slot].mConnection;
}

static int GetPlayer(GT2Connection connection) {
    int i;

    for (i = 0; i < PLAYER_MAX; i++) {
        if (connection == sSocket->mConnections[i].mConnection) {
            return sSocket->mConnections[i].mPlayer;
        }
    }

    return -1;
}

static void CloseConnection(int player) {
    int slot = sSocket->mSlots[player];

    if (slot != -1) {
        sSocket->mSlots[player] = -1;
        sSocket->mConnections[slot].mPlayer = -1;
        gt2CloseConnectionHard(sSocket->mConnections[slot].mConnection);
    }
}

static int FindPeer(GT2Connection connection) {
    int player = 0;
    u32 ip = gt2GetRemoteIP(connection);

    while (sControl->mPeers[player].mIp != 0) {
        if (ip == sControl->mPeers[player].mIp) {
            break;
        }
        player++;
    }

    return player;
}

static void SendToPlayer(int player, const LanMatchPlayerList* data, int size) {
    gt2Send(*GetConnection(player), (const GT2Byte*)data, size, GT2True);
    if (sControl->mState == LAN_MATCH_STATE_PLAY) {
        sControl->mSendCallback(size, player);
    }
}

void cn_sockerror(GT2Socket socket) {
    OSPanic("dwc_lanmatch.c", 471, "cn_sockerror\n");
}

void fn_806A8F40(ServerBrowser browser, SBCallbackReason reason, SBServer server, void* userData) {
    fn_806A76B0(DWC_INFO, "CBServerBrowsing:(%d)\n", reason);
    if (reason == sbc_updatecomplete) {
        sControl->mIsSearchDone = TRUE;
    }
}

void fn_806A8FA0(int keyId, qr2_buffer_t buffer, void* userData) {
}

void fn_806A8FB0(int keyId, int index, qr2_buffer_t buffer, void* userData) {
}

void fn_806A8FC0(int keyId, int index, qr2_buffer_t buffer, void* userData) {
}

void fn_806A8FD0(qr2_key_type keyType, qr2_keybuffer_t keyBuffer, void* userData) {
}

int fn_806A8FE0(qr2_key_type keyType, void* userData) {
    return 0;
}

void fn_806A8FF0(qr2_error_t error, char* message, void* userData) {
}

static void fn_806A9170(GT2Connection connection, GT2Result result, GT2Byte* message, int size);
static void fn_806A9290(GT2Connection connection, GT2Byte* message, int size, GT2Bool reliable);
static void fn_806A9400(GT2Connection connection, GT2CloseReason reason);
static void fn_806A9420(GT2Socket socket, GT2Connection connection, unsigned int ip, unsigned short port, int latency,
                        GT2Byte* message, int size);

void fn_806A9000(u32 ip) {
    int i;

    sSocket = &sControl->mSocket;
    sSocket->mPlayerNum = 1;
    memset(sSocket->mSlots, -1, sizeof(sSocket->mSlots));
    for (i = 0; i < PLAYER_MAX; i++) {
        sSocket->mConnections[i].mPlayer = -1;
    }

    memset(&sSocket->mCallbacks, 0, sizeof(sSocket->mCallbacks));
    sSocket->mCallbacks.connected = fn_806A9170;
    sSocket->mCallbacks.received = fn_806A9290;
    sSocket->mCallbacks.closed = fn_806A9400;

    gt2CreateSocket(&sSocket->mSocket, gt2AddressToString(ip, PORT, NULL), 0, 0, cn_sockerror);
    gt2Listen(sSocket->mSocket, fn_806A9420);
}

static void fn_806A9170(GT2Connection connection, GT2Result result, GT2Byte* message, int size) {
    if (result == GT2Success) {
        sControl->mState = LAN_MATCH_STATE_CONNECT;
    } else {
        sControl->mState = LAN_MATCH_STATE_LISTEN;
        CloseConnection(GetPlayer(connection));
    }

    fn_806A76B0(DWC_INFO, "connect to %s (%d)\n", gt2AddressToString(gt2GetRemoteIP(connection), 0, NULL), result);
}

static void fn_806A9290(GT2Connection connection, GT2Byte* message, int size, GT2Bool reliable) {
    int i = 0;

    switch (sControl->mState) {
        case LAN_MATCH_STATE_PLAY:
            sControl->mRecvCallback(GetPlayer(connection), message, size);
            break;
        case LAN_MATCH_STATE_CONNECT: {
            const LanMatchPlayerList* list = (const LanMatchPlayerList*)message;
            u32 ip;

            for (; (ip = list->mIps[i]) != 0; i++) {
                sControl->mPeers[i].mIp = ip;
                if (ip == sControl->mMyIp) {
                    sControl->mMyPlayer = i;
                } else {
                    sSocket->mPlayerNum++;
                }
            }
            break;
        }
        case LAN_MATCH_STATE_CONNECTED: {
            int player = GetPlayer(connection);

            sControl->mPeers[player].mIsComplete = TRUE;
            fn_806A76B0(DWC_INFO, "%d complete\n", player);
            break;
        }
        case LAN_MATCH_STATE_START:
            sControl->mState = LAN_MATCH_STATE_PLAY;
            sControl->mStartCallback(0);
            break;
    }
}

static void fn_806A9400(GT2Connection connection, GT2CloseReason reason) {
    fn_806A76B0(DWC_INFO, "cn_closed (%d)\n", reason);
}

static void fn_806A9420(GT2Socket socket, GT2Connection connection, unsigned int ip, unsigned short port, int latency,
                        GT2Byte* message, int size) {
    BOOL isAccepted = FALSE;
    int i;

    switch (sControl->mState) {
        case LAN_MATCH_STATE_LISTEN:
            sControl->mState = LAN_MATCH_STATE_ACCEPT;
            // fallthrough
        case LAN_MATCH_STATE_ACCEPT:
            if (sSocket->mPlayerNum < sControl->mPlayerNum) {
                *AddConnection(sSocket->mPlayerNum++) = connection;
                gt2Accept(connection, &sSocket->mCallbacks);
                isAccepted = TRUE;

                if (sSocket->mPlayerNum == sControl->mPlayerNum) {
                    // all players are here
                    sControl->mState = LAN_MATCH_STATE_CONNECTED;
                    sControl->mMyPlayer = 0;
                    sControl->mPlayerList.mPlayer = 0;
                    memset(sControl->mPlayerList.mIps, 0, sizeof(sControl->mPlayerList.mIps));
                    sControl->mPlayerList.mIps[0] = sControl->mMyIp;
                    for (i = 1; i < sSocket->mPlayerNum; i++) {
                        sControl->mPlayerList.mIps[i] = gt2GetRemoteIP(*GetConnection(i));
                    }
                    for (i = 1; i < sSocket->mPlayerNum; i++) {
                        SendToPlayer(i, &sControl->mPlayerList, sizeof(sControl->mPlayerList));
                    }
                }
            }
            break;
        case LAN_MATCH_STATE_CONNECT:
        case LAN_MATCH_STATE_6:
        case LAN_MATCH_STATE_START:
            *AddConnection(FindPeer(connection)) = connection;
            gt2Accept(connection, &sSocket->mCallbacks);
            isAccepted = TRUE;
            break;
        default:
            gt2Reject(connection, NULL, 0);
            break;
    }

    fn_806A76B0(DWC_INFO, "%s %s (%d)\n", isAccepted ? "accept" : "reject", gt2AddressToString(ip, port, NULL),
                sControl->mState);
}

static void SwapIps(u32* list, int a, int b) {
    u32 ip = list[a];

    list[a] = list[b];
    list[b] = ip;
}

void fn_806A97B0(u32* list, int left, int right) {
    int last;
    int i;

    if (left >= right) {
        return;
    }

    SwapIps(list, left, (left + right) / 2);
    last = left;
    for (i = left + 1; i <= right; i++) {
        if (list[i] < list[left]) {
            SwapIps(list, i, ++last);
        }
    }
    SwapIps(list, left, last);
    fn_806A97B0(list, left, last - 1);
    fn_806A97B0(list, last + 1, right);
}
