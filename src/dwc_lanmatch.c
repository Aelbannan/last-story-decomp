#include "dwc_lanmatch.h"

#include "dwc/dwc_common.h"
#include "dwc/dwc_gamespy.h"
#include "dwc/dwc_memfunc.h"
#include "dwc/dwc_nonport.h"
#include "dwc/dwc_report.h"

#include <string.h>

#define PORT 12345
#define QUERY_PORT 0x2B67
#define CONNECT_TIMEOUT 10000 // msec
#define ADDRESS_TIMEOUT 10000 // msec
#define ERROR_NO_ADDRESS 6
#define PLAYER_MAX 16

enum LanMatchState {
    LAN_MATCH_STATE_ERROR = 0,
    LAN_MATCH_STATE_LISTEN = 1,
    LAN_MATCH_STATE_ACCEPT = 2,
    LAN_MATCH_STATE_CONNECT = 3,
    LAN_MATCH_STATE_CONNECTED = 4,
    LAN_MATCH_STATE_CONNECTING = 5,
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

// Search of the consoles
typedef struct LanMatchBrowser {
    /* 0x00 */ ServerBrowser mBrowser;
    /* 0x04 */ BOOL mIsSearchDone;
    /* 0x08 */ BOOL mIsActive;
    /* 0x0C */ u32 mIps[PLAYER_MAX];
} LanMatchBrowser;

typedef struct LanMatchControl {
    /* 0x000 */ int mState;
    /* 0x004 */ int mUnk004;
    /* 0x008 */ LanMatchBrowser mBrowser;
    /* 0x054 */ LanMatchSocket mSocket;
    /* 0x12C */ LanMatchPlayerList mPlayerList;
    /* 0x170 */ u32 mMyIp;
    /* 0x174 */ int mMyPlayer;
    /* 0x178 */ int mPlayerNum;
    /* 0x17C */ LanMatchPeer mPeers[PLAYER_MAX];
    /* 0x1FC */ void (*mStartCallback)(int result);
    /* 0x200 */ void (*mRecvCallback)(int player, GT2Byte* message, int size);
    /* 0x204 */ void (*mSendCallback)(int size, int player);
    /* 0x208 */ u64 mStartTime;
} LanMatchControl;

static LanMatchControl* sControl;
static LanMatchSocket* sSocket;
static LanMatchBrowser* sBrowser;

static const char* const sGameName = "dwctest";
static const char* const sGameKey = "d4q9GZ";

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

static void SendToPlayer(int player, const GT2Byte* data, int size, GT2Bool reliable) {
    gt2Send(*GetConnection(player), data, size, reliable);
    if (sControl->mState == LAN_MATCH_STATE_PLAY) {
        sControl->mSendCallback(size, player);
    }
}

static void ConnectToPlayer(u32 ip, int player) {
    GT2Connection* connection = AddConnection(player);

    gt2Connect(sSocket->mSocket, connection, gt2AddressToString(ip, PORT, NULL), NULL, 0, CONNECT_TIMEOUT,
               &sSocket->mCallbacks, GT2False);
}

static void StartSearch(void) {
    sBrowser = &sControl->mBrowser;
    sBrowser->mIsSearchDone = TRUE;
    qr2_init(NULL, NULL, QUERY_PORT, sGameName, sGameKey, 0, 0, fn_806A8FA0, fn_806A8FB0, fn_806A8FC0, fn_806A8FD0,
             fn_806A8FE0, fn_806A8FF0, NULL);
    sBrowser->mBrowser = ServerBrowserNewA(sGameName, sGameName, sGameKey, 0, 10, 1, SBTrue, fn_806A8F40, NULL);
    sBrowser->mIsActive = TRUE;
}

static void ThinkSearch(void) {
    if (sBrowser->mBrowser == NULL) {
        return;
    }

    if (sBrowser->mIsActive) {
        ServerBrowserThink(sBrowser->mBrowser);
        if (sBrowser->mIsSearchDone == TRUE) {
            sBrowser->mIsSearchDone = FALSE;
            ServerBrowserLANUpdate(sBrowser->mBrowser, SBTrue, QUERY_PORT, QUERY_PORT);
        }
    }
    qr2_think(NULL);
}

static void EndSearch(void) {
    qr2_shutdown(NULL);
    ServerBrowserFree(sBrowser->mBrowser);
    sBrowser = NULL;
}

static void CloseSocket(void) {
    gt2CloseAllConnections(sSocket->mSocket);
    gt2CloseSocket(sSocket->mSocket);
    sSocket = NULL;
}

// 0x806A8200: starts the match
void fn_806A8200(int arg0) {
    sControl = DWC_Alloc(DWC_ALLOCTYPE_LANMATCH, sizeof(LanMatchControl));
    memset(sControl, 0, sizeof(LanMatchControl));
    sControl->mState = LAN_MATCH_STATE_ERROR;
    sControl->mMyPlayer = -1;
    sControl->mStartTime = OSGetTime();
}

void fn_806A8270(void (*callback)(int player, GT2Byte* message, int size)) {
    sControl->mRecvCallback = callback;
}

void fn_806A8280(void (*callback)(int size, int player)) {
    sControl->mSendCallback = callback;
}

static void ThinkListen(void) {
    int num;
    int i;
    u32 ip;

    if (ServerBrowserCount(sBrowser->mBrowser) < (num = sControl->mPlayerNum)) {
        return;
    }

    sBrowser->mIsActive = FALSE;
    for (i = 0; i < num; i++) {
        sBrowser->mIps[i] = SBServerGetPublicInetAddress(ServerBrowserGetServer(sBrowser->mBrowser, i));
    }
    fn_806A97B0(sBrowser->mIps, 0, num - 1);

    // The console with the lowest address is the server.
    ip = sBrowser->mIps[0];
    if (ip != sControl->mMyIp) {
        sControl->mState = LAN_MATCH_STATE_CONNECTING;
        ConnectToPlayer(ip, 0);
    }
}

// 0x806A8290: does the work of each frame
void fn_806A8290(void) {
    int i;

    if (sControl == NULL) {
        return;
    }

    if (sControl->mState > LAN_MATCH_STATE_ERROR) {
        gt2Think(sSocket->mSocket);
        if (sControl->mState < LAN_MATCH_STATE_PLAY) {
            ThinkSearch();
        }
    }

    switch (sControl->mState) {
        case LAN_MATCH_STATE_ERROR:
            sControl->mMyIp = SOGetHostID();
            if (sControl->mMyIp != 0) {
                DWC_Printf(DWC_REPORTFLAG_INFO, "spCntl->mAddr = %s\n", gt2AddressToString(sControl->mMyIp, 0, NULL));
                sControl->mState = LAN_MATCH_STATE_LISTEN;
                fn_806A9000(sControl->mMyIp);
                StartSearch();
            } else {
                u64 now = OSGetTime();

                if (now - sControl->mStartTime > (u64)ADDRESS_TIMEOUT * (DWC_BUS_CLOCK / 4 / 1000)) {
                    sControl->mStartCallback(ERROR_NO_ADDRESS);
                    fn_806A8DB0();
                }
            }
            break;
        case LAN_MATCH_STATE_LISTEN:
            ThinkListen();
            break;
        case LAN_MATCH_STATE_CONNECT:
            if (sControl->mMyPlayer == -1) {
                break;
            }

            // The consoles connect to those before them, the last one first.
            for (i = sControl->mPlayerNum - 1; i > 0; i--) {
                if (i != sControl->mMyPlayer && GetConnection(i) == NULL) {
                    if (i > sControl->mMyPlayer) {
                        sControl->mState = LAN_MATCH_STATE_6;
                        ConnectToPlayer(sControl->mPeers[i].mIp, i);
                    }
                    break;
                }
            }

            if (i == 0) {
                sControl->mState = LAN_MATCH_STATE_START;
                sControl->mPlayerList.mPlayer = 1;
                SendToPlayer(0, (const GT2Byte*)&sControl->mPlayerList, sizeof(sControl->mPlayerList), GT2True);
            }
            break;
        case LAN_MATCH_STATE_CONNECTED:
            for (i = 1; i < sControl->mPlayerNum; i++) {
                if (!sControl->mPeers[i].mIsComplete) {
                    break;
                }
            }

            if (i == sControl->mPlayerNum) {
                sControl->mPlayerList.mPlayer = 2;
                for (i = 1; i < sControl->mPlayerNum; i++) {
                    SendToPlayer(i, (const GT2Byte*)&sControl->mPlayerList, sizeof(sControl->mPlayerList), GT2True);
                }
                sControl->mState = LAN_MATCH_STATE_PLAY;
                sControl->mStartCallback(0);
            }
            break;
    }
}

// 0x806A8D90: sets the number of players and the callback for the start or the error
BOOL fn_806A8D90(int playerNum, void (*callback)(int result)) {
    sControl->mPlayerNum = playerNum;
    sControl->mStartCallback = callback;
    return TRUE;
}

// 0x806A8DB0: ends the match
void fn_806A8DB0(void) {
    EndSearch();
    CloseSocket();
    if (sControl != NULL) {
        DWC_Free(DWC_ALLOCTYPE_LANMATCH, sControl, 0);
        sControl = NULL;
    }
}

// 0x806A8E40: number of this console, or -1 before the start
int fn_806A8E40(void) {
    if (sControl->mState >= LAN_MATCH_STATE_PLAY && sControl->mMyPlayer >= 0) {
        return sControl->mMyPlayer;
    }

    return -1;
}

// 0x806A8E70: number of the players that are connected, with this console
int fn_806A8E70(void) {
    return sSocket->mPlayerNum;
}

// 0x806A8E80: sends a message to a player
BOOL fn_806A8E80(int player, const GT2Byte* message, int size, GT2Bool reliable) {
    SendToPlayer(player, message, size, reliable);
    return TRUE;
}

void cn_sockerror(GT2Socket socket) {
    OSPanic("dwc_lanmatch.c", 471, "cn_sockerror\n");
}

void fn_806A8F40(ServerBrowser browser, SBCallbackReason reason, SBServer server, void* userData) {
    DWC_Printf(DWC_REPORTFLAG_INFO, "CBServerBrowsing:(%d)\n", reason);
    if (reason == sbc_updatecomplete) {
        sControl->mBrowser.mIsSearchDone = TRUE;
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
    const char* address;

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

    address = gt2AddressToString(ip, PORT, NULL);
    gt2CreateSocket(&sSocket->mSocket, address, 0, 0, cn_sockerror);
    gt2Listen(sSocket->mSocket, fn_806A9420);
}

static void fn_806A9170(GT2Connection connection, GT2Result result, GT2Byte* message, int size) {
    if (result == GT2Success) {
        sControl->mState = LAN_MATCH_STATE_CONNECT;
    } else {
        sControl->mState = LAN_MATCH_STATE_LISTEN;
        CloseConnection(GetPlayer(connection));
    }

    DWC_Printf(DWC_REPORTFLAG_INFO, "connect to %s (%d)\n", gt2AddressToString(gt2GetRemoteIP(connection), 0, NULL),
               result);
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
            DWC_Printf(DWC_REPORTFLAG_INFO, "%d complete\n", player);
            break;
        }
        case LAN_MATCH_STATE_START:
            sControl->mState = LAN_MATCH_STATE_PLAY;
            sControl->mStartCallback(0);
            break;
    }
}

static void fn_806A9400(GT2Connection connection, GT2CloseReason reason) {
    DWC_Printf(DWC_REPORTFLAG_INFO, "cn_closed (%d)\n", reason);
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
                GT2Connection* entry = AddConnection(sSocket->mPlayerNum++);

                *entry = connection;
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
                        SendToPlayer(i, (const GT2Byte*)&sControl->mPlayerList, sizeof(sControl->mPlayerList), GT2True);
                    }
                }
            }
            break;
        case LAN_MATCH_STATE_CONNECT:
        case LAN_MATCH_STATE_6:
        case LAN_MATCH_STATE_START: {
            int player = 0;
            u32 remoteIp = gt2GetRemoteIP(connection);

            while (sControl->mPeers[player].mIp != 0) {
                if (remoteIp == sControl->mPeers[player].mIp) {
                    break;
                }
                player++;
            }
            *AddConnection(player) = connection;
            gt2Accept(connection, &sSocket->mCallbacks);
            isAccepted = TRUE;
            break;
        }
        default:
            gt2Reject(connection, NULL, 0);
            break;
    }

    DWC_Printf(DWC_REPORTFLAG_INFO, "%s %s (%d)\n", isAccepted ? "accept" : "reject",
               gt2AddressToString(ip, port, NULL),
                sControl->mState);
}

static void SwapIps(u32* list, s32 a, s32 b) {
    u32 ip = list[a];

    list[a] = list[b];
    list[b] = ip;
}

void fn_806A97B0(u32* list, s32 left, s32 right) {
    s32 last;
    s32 i;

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
