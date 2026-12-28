#include "atn/net/Manager.h"

#include <revolution/os/OSTime.h>
#include <revolution/SC.h>
#include <revolution/SO.h>
#include <stdio.h>

#include "MP/ManagerMP.h"
#include "MP/PacketPackMP.h"
#include "atn/net/DwcAllocator.h"
#include "atn/net/Packet.h"
#include "dwc/dwc_error.h"
#include "dwc/dwc_init.h"
#include "dwc/dwc_nastime.h"
#include "dwc/dwc_prof.h"
#include "dwc/dwc_ranking.h"
#include "dwc/dwc_report.h"

namespace atn {
namespace net {

// Arguments of 0x8050AAE4, kept for the thread. The names are descriptive.
struct LoginResult : SessionArgument {
    int mError;
    int mProfile;
};

// Contents of message 16. The names are descriptive.
struct ClientTimeout : FuncMessagePayload {
    unsigned char mId;
};

static LoginResult sLoginResult;
static unsigned char sIds[16];

Manager::Manager()
    : mJoiningTimeout(0), mJoiningNum(0), mState(STATE_INVALID), mProfile(-1) {
    fn_8050D3EC();
}

Manager::~Manager() {
    fn_8050D488();
}

int Manager::fn_80508DA0(const Callbacks* callbacks) {
    if (callbacks != 0) {
        mCallbacks.mWithoutFriends = callbacks->mWithoutFriends;
        mCallbacks.mUnk04 = callbacks->mUnk04;
        mCallbacks.mReceive = callbacks->mReceive;
        mCallbacks.mSetting = callbacks->mSetting;
        mCallbacks.mEvaluate = callbacks->mEvaluate;
        mCallbacks.mAccept = callbacks->mAccept;
        mCallbacks.mLoadFriends = callbacks->mLoadFriends;
        mCallbacks.mSaveFriends = callbacks->mSaveFriends;
        mCallbacks.mIsSaveBusy = callbacks->mIsSaveBusy;
        mCallbacks.mUnk24 = callbacks->mUnk24;
    }
    mState = STATE_UNK_1;
    OSInitMutex(&mMutex);
    DWC_Init(DWC_SVR_RELEASE, "laststorywii", 'SLSE', fn_8050D504, fn_8050D5BC);
    if (mIsLan == 1 && mLanPlayerNum != 1) {
        fn_806A8200(0);
    }
    DWC_SetReportLevel(0);
    if (mCallbacks.mLoadFriends != 0) {
        mCallbacks.mLoadFriends(&mUserData, 0x9F0);
    }
    mJoiningNum = 0;
    mJoiningTimeout = 0;
    mFrame = 0;
    mConnectType = 0;
    mIsProcessing = 0;
    mPlayerMax = 8;
    mFlags = 0;
    mSuspendMatchReady = 1;
    mUnk0268 = 0;
    mMatchType = 2;
    mHostUpdateTimer = 30;
    mHostPingTimer = 300;
    mProfilerTimer = 1000;
    mLastError = 0;
    mLastErrorCode = 0;
    mLastErrorType = 0;
    mSendIndex = 0;
    mUnk000C = 0;
    mPlayers.resize(8);
    return 1;
}

int Manager::VFunc01() {
    lbl_8087F628->mThread.fn_8050CF20(7, 0);
    if (mIsLan == 1 && mLanPlayerNum != 1) {
        fn_806A8DB0();
    }
    DWC_Shutdown();
    mState = STATE_INVALID;
    return 1;
}

int Manager::fn_80508FB0() {
    SOLibraryConfig config;
    memset(&config, 0, sizeof(config));
    config.alloc = fn_8050D680;
    config.free = fn_8050D72C;
    int error = SOInit(&config);
    if (error != 0) {
        switch (error) {
            case -7:
                AddError(1, -7);
                break;
            case -28:
                AddError(2, 0);
                break;
            case -49:
                AddError(3, 0);
                break;
            default:
                AddError(4, error);
                break;
        }
        return 0;
    }
    if (mIsLan != 1 || mLanPlayerNum != 1) {
        error = SOStartup();
        if (error != 0) {
            AddError(5, error);
            return 0;
        }
    }
    return 1;
}

int Manager::fn_80509300() {
    int idle = mThread.mIdle;
    if (idle == 0) {
        return 1;
    }

    switch (mState) {
        case STATE_INVALID:
        case STATE_ERROR:
            return 0;
        case STATE_UNK_1:
            if (idle == 1 && mCallbacks.mIsSaveBusy() == 0) {
                if (mCallbacks.mUnk24() != 0 || mCallbacks.mWithoutFriends != 0 ||
                    (mCallbacks.mSetting != 0 && mCallbacks.mSetting(&mUserData.mSetting, 0) == 0)) {
                    mUserData.fn_8050E998();
                    if (mCallbacks.mSetting != 0) {
                        mCallbacks.mSetting(&mUserData.mSetting, 1);
                    }
                }
                mUserData.fn_8050EB8C();
                mState = STATE_INITIALIZE;
            }
            return 0;
        case STATE_INITIALIZE:
            return 1;
        case STATE_REGISTER:
            lbl_8087F628->mLanStarted = 0;
            lbl_8087F628->mThread.fn_8050CF20(2, 0);
            mState = STATE_REGISTER2;
            break;
        case STATE_REGISTER2:
            if (lbl_8087F628->mThread.mIdle == 1) {
                if (lbl_8087F628->mThread.mResult != 0) {
                    if (mState == STATE_REGISTER2) {
                        mState = STATE_REGISTERING;
                    }
                } else {
                    AddError(16, 0);
                    mState = STATE_ERROR;
                }
            }
            break;
        case STATE_UNK_7:
            if (idle == 1 && mCallbacks.mIsSaveBusy() == 0) {
                if (mCallbacks.mUnk24() != 0) {
                    AddError(19, 0);
                    mState = STATE_ERROR;
                } else {
                    mState = STATE_REGISTERED;
                }
            }
            break;
        case STATE_UNREGISTER:
            lbl_8087F628->mThread.fn_8050CF20(7, 0);
            mState = STATE_INITIALIZE;
            return 1;
        default:
            break;
    }

    if (mIsLan == 0) {
        if (lbl_8087F628->mThread.mIdle == 1) {
            DWC_ProcessFriendsMatch();
        }
    } else if (mLanPlayerNum > 1 && lbl_8087F628->mLanStarted == 1) {
        fn_806A8290();
    }

    int code;
    u32 type;
    int error = DWC_GetLastErrorEx(&code, &type);
    if (error != 0) {
        AddError(17, error);
        mState = STATE_ERROR;
    }

    switch (mState) {
        case STATE_JOIN:
            if (mIsLan == 0) {
                if (fn_8050A104()) {
                    mState = STATE_JOINING;
                } else {
                    AddError(18, 0);
                    mState = STATE_ERROR;
                }
            } else {
                fn_8050B228(0, 0, 0, 0, 0, 0);
                lbl_8087F628->mFriendsMatchStarted = 1;
                lbl_8087F628->mLoginDone = 1;
                lbl_8087F628->mJoinStarted = 1;
                lbl_8087F628->mJoined = 1;
                lbl_8087F628->mUnk01F8_2 = 1;
                lbl_8087F628->mUnk01F8_3 = 1;
            }
            break;
        case STATE_JOINING:
            if (lbl_8087F628->mConnectStarted == 0) {
                AddError(18, 0);
                mState = STATE_ERROR;
            }
            break;
        case STATE_JOINED:
            if (mFrame % mHostUpdateTimer == 0) {
                fn_8050BDC8();
            }
            fn_8050BAC8();
            break;
        case STATE_PLAY:
            mState = STATE_PLAYING;
            break;
        case STATE_PLAYING:
            if (mFrame % mHostUpdateTimer == 0) {
                fn_8050BDC8();
            }
            fn_8050BAC8();
            break;
    }

    mProfiler.fn_8050E6D0(mProfilerTimer);
    mProfiler.fn_8050E6F8();
    mProfiler.fn_8050E7E0(mProfiler.mSent.mLast, 3);
    mProfiler.fn_8050E7E0(mProfiler.mSent.mMax, 3);
    mProfiler.fn_8050E7E0(mProfiler.mReceived.mLast, 3);
    mProfiler.fn_8050E7E0(mProfiler.mReceived.mMax, 3);
    mFrame++;
    if (mJoiningTimeout > 0 && --mJoiningTimeout == 0) {
        mJoiningNum = 0;
    }
    return 1;
}

void Manager::fn_80509A8C() {
    OSLockMutex(&mMutex);
}

void Manager::fn_80509A94() {
    OSUnlockMutex(&mMutex);
}

int Manager::fn_80509A9C() {
    if (mState != STATE_INITIALIZE) {
        return 0;
    }
    if (SCCheckPCMessageRestriction()) {
        mState = STATE_ERROR;
    } else {
        mState = STATE_REGISTER;
    }
    return 1;
}

int Manager::fn_80509AFC() {
    if (mState != STATE_INITIALIZE) {
        mState = STATE_UNREGISTER;
    } else {
        return 0;
    }
    return 1;
}

int Manager::fn_80509B24(s64 value) {
    if (mState != STATE_REGISTERED) {
        return 0;
    }
    mUnk00D0 = value;
    mState = STATE_JOIN;
    return 1;
}

inline int Manager::Open(int send) {
    if (mJoined == 1) {
        if (send) {
            lbl_8087F62C->AddMessage(-1, 20, 0, 1);
            lbl_8087F62C->Flush(-1, 1);
        }
        if (mSuspendMatchReady == 0) {
            return 0;
        }
        if (DWC_GetSuspendMatch() == 0 && mSuspendMatch == 0) {
            return 0;
        }
        mSuspendMatch = 0;
        mSuspendMatchReady = 0;
        if (mIsLan == 0) {
            int result = DWC_RequestSuspendMatchAsync(0, fn_8050B1AC, 0);
            lbl_8087F628->mSuspendMatchReady = 1;
            lbl_8087F628->mMatchSuspended = 0;
            if (result == 0) {
                mSuspendMatchReady = 1;
            }
            return result;
        }
        return 1;
    }
    return 0;
}

inline int Manager::Close(int send) {
    if (mMatchSuspended == 1) {
        return 1;
    }
    if (mJoined == 1) {
        if (send) {
            lbl_8087F62C->AddMessage(-1, 19, 0, 1);
            lbl_8087F62C->Flush(-1, 1);
        }
        if (mSuspendMatchReady == 0) {
            return 0;
        }
        if (DWC_GetSuspendMatch() == 1 && mSuspendMatch == 1) {
            return 0;
        }
        mSuspendMatch = 1;
        mSuspendMatchReady = 0;
        if (mIsLan == 0) {
            int result = DWC_RequestSuspendMatchAsync(1, fn_8050B1AC, 0);
            if (result == 0) {
                mSuspendMatchReady = 1;
            }
            return result;
        }
        return 1;
    }
    return 0;
}

int Manager::fn_80509B50(s64 value) {
    if (mState != STATE_JOINED) {
        return 0;
    }
    mUnk00D0 = value;
    Close(1);
    if (mJoined == 1) {
        lbl_8087F62C->AddMessage(-1, 8, 0, 1);
        lbl_8087F62C->Flush(-1, 1);
        mState = STATE_PLAY;
    }
    return 1;
}

int Manager::fn_80509C8C() {
    if (mState != STATE_PLAYING) {
        return 0;
    }
    mState = STATE_JOINED;
    return 1;
}

int Manager::fn_80509CB0() {
    if (mJoinStarted == 1) {
        Open(0);
        if (mIsLan == 0) {
            DWC_CloseAllConnectionsHard();
        }
        mJoinStarted = 0;
        mState = STATE_REGISTERED;
    }
    return 1;
}

int Manager::fn_80509DA4() {
    if (mFriendsMatchStarted == 1) {
        Open(0);
        mJoinStarted = 0;
        Disconnect();
        mState = STATE_INITIALIZE;
    }
    return 1;
}

void Manager::fn_80509F0C() {
    DWC_ClearError();
    mLastError = 0;
    mLastErrorCode = 0;
    mLastErrorType = 0;
}

inline void Manager::Disconnect() {
    if (mJoinStarted == 1) {
        if (mIsLan == 0) {
            DWC_CloseAllConnectionsHard();
        }
        mJoinStarted = 0;
    }
    if (mUnk01F8_2 == 1) {
        mUnk01F8_2 = 0;
    }
    if (mFriendsMatchStarted == 1) {
        DWC_ShutdownFriendsMatch();
        mFriendsMatchStarted = 0;
    }
    fn_80509F0C();
    mErrors.clear();
    SOCleanup();
    SOFinish();
}

int Manager::fn_80509F4C() {
    if (!fn_80508FB0()) {
        mState = STATE_ERROR;
        return 0;
    }
    if (mIsLan == 0) {
        DWC_InitFriendsMatch(&mUserData.mUserData, 0x32B9, "2sapf3", 0, 0, mUserData.mFriends, 32);
        wchar_t name[16];
        wcscpy(name, mUserData.mName);
        if (!DWC_LoginAsync(name, 0, fn_8050AAE4, 0)) {
            return 0;
        }
        lbl_8087F628->mFriendsMatchStarted = 1;
        lbl_8087F628->mLoginDone = 0;
    } else {
        if (mLanPlayerNum != 1) {
            fn_806A8270(fn_8050AAD4);
            fn_806A8280(fn_8050AA90);
        }
        if (mLanPlayerNum == 1) {
            lbl_8087F628->mOffline = 1;
            fn_8050B228(0, 0, 0, 0, 0, 0);
        } else {
            fn_806A8D90(mLanPlayerNum, fn_8050B65C);
        }
        lbl_8087F628->mFriendsMatchStarted = 1;
        lbl_8087F628->mLoginDone = 1;
        lbl_8087F628->mJoinStarted = 1;
        lbl_8087F628->mJoined = 1;
        lbl_8087F628->mUnk01F8_2 = 1;
        lbl_8087F628->mUnk01F8_3 = 1;
        lbl_8087F628->mLanStarted = 1;
    }
    return 1;
}

// The two formats end with a second 0 in the pool.
int Manager::fn_8050A104() {
    memset(mFilter, 0, sizeof(mFilter));
    mMatchingType = 0;
    mAcceptNum = 0;
    DWC_AddMatchKeyInt(0, MP::ManagerMP::GetVersionKey(), &lbl_8087E160);
    ResetFilter();
    for (int i = 0; i < 8; i++) {
        SessionKey& condition = mSearchKeys[i];
        char text[0x80];
        text[0] = '\0';
        if (condition.mType == 1) {
            DWC_AddMatchKeyString(0, condition.mKey.c_str(), condition.mString.c_str());
            if ((condition.mFlags & 1) != 1) {
                sprintf(text, "%s = %s\0", condition.mKey.c_str(), condition.mString.c_str());
            }
        } else if (condition.mType == 2) {
            DWC_AddMatchKeyInt(0, condition.mKey.c_str(), &condition.mNumber);
            if ((condition.mFlags & 1) != 1) {
                sprintf(text, "%s = %d\0", condition.mKey.c_str(), condition.mNumber);
            }
        } else {
            break;
        }
        if ((condition.mFlags & 1) != 1) {
            strcat(mFilter, " and ");
            strcat(mFilter, text);
        }
    }

    lbl_8087F628->mConnectStarted = 1;
    int started = 0;
    if (mConnectType == 0) {
        if (lbl_8087F628->mIsLan == 0) {
            lbl_8087F628->mJoined = 0;
            started = lbl_8087F628->mThread.fn_8050CF20(5, 0);
        }
    } else {
        lbl_8087F628->mJoined = 0;
        started = lbl_8087F628->mThread.fn_8050CF20(6, 0);
    }
    if (!started) {
        return 0;
    }
    lbl_8087F628->mJoinStarted = 1;
    lbl_8087F628->mJoined = 0;
    lbl_8087F628->mOffline = 0;
    return 1;
}

int Manager::fn_8050A3D4(int send) {
    return Open(send);
}

int Manager::fn_8050A4E4(int send) {
    return Close(send);
}

void Manager::fn_8050A5F0() {
    if (DWC_GetSuspendMatch() == 0) {
        mSuspendMatch = 0;
        mMatchSuspended = 0;
        mSuspendMatchReady = 1;
    }
}

int Manager::fn_8050A638(int closed) {
    if (mSuspendMatchReady == 0) {
        return 0;
    }
    if (closed == DWC_GetSuspendMatch() && mSuspendMatch == (closed != 0)) {
        return 0;
    }
    mSuspendMatch = closed != 0;
    mSuspendMatchReady = 0;
    if (mIsLan == 0) {
        int result = DWC_RequestSuspendMatchAsync(closed, fn_8050B1AC, 0);
        if (closed == 0) {
            lbl_8087F628->mSuspendMatchReady = 1;
            lbl_8087F628->mMatchSuspended = 0;
        }
        if (result == 0) {
            mSuspendMatchReady = 1;
        }
        return result;
    }
    return 1;
}

void Manager::fn_8050A730(unsigned int index, const Player* player) {
    if (index >= lbl_8087F628->mPlayers.size()) {
        return;
    }
    if (player->mId != index) {
        return;
    }
    if (lbl_8087F628->mPlayers[index].mConnected == 0 && player->mConnected != 0 && lbl_8087F628->mUnk000C == 1) {
        return;
    }
    int old = lbl_8087F628->mPlayers[index].mLatency;
    lbl_8087F628->mPlayers[index] = *player;
    lbl_8087F628->mPlayers[index].mLatency = old;
}

void Manager::fn_8050A7F8(unsigned int index, const unsigned char* data) {
    lbl_8087F628->Close(0);
}

void Manager::fn_8050A8A8(unsigned int index, const unsigned char* data) {
    lbl_8087F628->Open(0);
}

void Manager::fn_8050A964(unsigned int index, const unsigned char* data) {
    if (lbl_8087F628->mJoined == 1) {
        lbl_8087F628->mState = STATE_PLAY;
    }
}

void Manager::fn_8050A984(unsigned int index, const unsigned char* data) {
    lbl_8087F628->mState = STATE_JOINED;
}

void Manager::fn_8050A994(unsigned int index, const unsigned char* data) {
    unsigned char id = *data;
    if (index < lbl_8087F628->mPlayers.size() && lbl_8087F628->GetMyId() == lbl_8087F628->GetHostId()) {
        DWC_CloseConnectionHard(id);
    }
}

void Manager::fn_8050AA70(int size, u8 id, void* param) {
    lbl_8087F628->mProfiler.AddSent(size);
}

void Manager::fn_8050AA90(int size, int id) {
    MP::ManagerMP::Instance()->fn_8050AA70(size, id, 0);
}

void Manager::fn_8050AA9C(u8 id, u8* data, int size, void* param) {
    lbl_8087F628->mProfiler.AddReceived(size);
    if (lbl_8087F628->mCallbacks.mReceive != 0) {
        lbl_8087F628->mCallbacks.mReceive(id, data, size);
    }
}

void Manager::fn_8050AAD4(int id, u8* data, int size) {
    MP::ManagerMP::Instance()->fn_8050AA9C(id, data, size, 0);
}

void Manager::fn_8050AAE0(int error, BOOL isLocal, BOOL isServer, u8 id, int index, void* param) {}

void Manager::fn_8050AAE4(int error, int profile, void* param) {
    sLoginResult.mError = error;
    sLoginResult.mProfile = profile;
    lbl_8087F628->mThread.fn_8050CF20(3, &sLoginResult);
}

void Manager::fn_8050AB5C(int error, int profile) {
    if (lbl_8087F628->mState != STATE_REGISTERING) {
        return;
    }
    if (error == 0) {
        if (DWC_GetIngamesnCheckResult() == DWC_INGAMESN_INVALID) {
            lbl_8087F628->AddError(7, 0);
            lbl_8087F628->mState = STATE_ERROR;
            return;
        }
        lbl_8087F628->mLoginDone = 1;
        DWC_SetBuddyFriendCallback(fn_8050ADA8, 0);
        if (lbl_8087F628->mState == STATE_REGISTERING) {
            lbl_8087F628->mUnk01F8_3 = 1;
            if (!DWC_UpdateServersAsync(0, fn_8050AE40, 0, fn_8050B1A8, 0, fn_8050ADF4, 0)) {
                lbl_8087F628->AddError(10, 0);
                lbl_8087F628->mState = STATE_ERROR;
            } else {
                lbl_8087F628->mUserData.fn_8050F19C();
                lbl_8087F628->mUpdateServersStarted = 1;
                lbl_8087F628->mUpdateServersDone = 0;
            }
        }
        lbl_8087F628->mProfile = profile;
        lbl_8087F628->mUnk01F8_2 = 1;
        lbl_8087F628->mUnk01F8_3 = 0;
    } else {
        lbl_8087F628->mState = STATE_ERROR;
    }
}

inline void Manager::SaveFriends() {
    if (lbl_8087F628->mCallbacks.mSaveFriends != 0) {
        lbl_8087F628->mUserData.UpdateCheckSum();
        lbl_8087F628->mCallbacks.mSaveFriends(&lbl_8087F628->mUserData, 0x9F0);
    }
}

void Manager::fn_8050ADA8(int index, void* param) {
    SaveFriends();
}

void Manager::fn_8050ADF4(int deletedIndex, int sourceIndex, void* param) {
    SaveFriends();
}

void Manager::fn_8050AE40(int error, BOOL changed, void* param) {
    if (error == 0) {
        if (changed != 0) {
            SaveFriends();
        }
        if (lbl_8087F628->mState == STATE_REGISTERING) {
            lbl_8087F628->mUpdateServersDone = 1;
            lbl_8087F628->mUserData.fn_8050EB8C();
            if (lbl_8087F628->mUserData.fn_8050EAE8()) {
                if (DWC_CheckDirtyFlag(&lbl_8087F628->mUserData.mUserData)) {
                    DWC_ClearDirtyFlag(&lbl_8087F628->mUserData.mUserData);
                }
                SaveFriends();
                lbl_8087F628->mState = STATE_UNK_7;
            } else {
                lbl_8087F628->mState = STATE_REGISTERED;
            }
            lbl_8087F628->SetTimeout(lbl_8087F628->mTimeoutDisabled);
        }
    } else {
        lbl_8087F628->AddError(12, 0);
        lbl_8087F628->mState = STATE_ERROR;
    }
}

void Manager::fn_8050B01C(u8 id, void* param) {
    if (lbl_8087F628->GetMyId() != lbl_8087F628->GetHostId() && id != lbl_8087F628->GetHostId()) {
        Packet<ClientTimeout> packet;
        packet.mId = 16;
        packet.mData.mId = id;
        lbl_8087F62C->AddMessage(-1, 16, &packet.mData, 1);
        lbl_8087F62C->Flush(-1, 1);
    }
}

// Removes the status text that the friends see.
// Removed by the linker. Reconstructed from the empty text 0x8075B0C4, which the string pool has between the texts of
// 0x8050A104 and 0x8050B96C; the name and body are not proven.
BOOL ClearOwnStatus() {
    return DWC_SetOwnStatusString("");
}

void Manager::fn_8050B1A8(int index, u8 status, const char* statusString, void* param) {}

void Manager::fn_8050B1AC(int error, int closed, void* param) {
    if (error == 0) {
        lbl_8087F628->mSuspendMatchReady = 1;
        lbl_8087F628->mMatchSuspended = closed != 0;
    }
}

void Manager::fn_8050B1E0(int latency, u8 id, void* param) {
    Player* player = lbl_8087F628->GetPlayer(id);
    if (player != 0) {
        player->mLatency = latency;
    }
}

void Manager::fn_8050B228(int error, BOOL cancel, BOOL self, BOOL isServer, int index, void* param) {
    if (error == 0) {
        if (cancel == 0) {
            lbl_8087F628->mPlayers.resize(lbl_8087F628->mPlayerMax);
            for (unsigned int i = 0; i < lbl_8087F628->mPlayers.size(); i++) {
                Player& player = lbl_8087F628->mPlayers[i];
                memset(player.mName, 0, sizeof(player.mName));
                player.mExp = 0;
            }
            if (lbl_8087F628->GetMyId() > lbl_8087F628->mPlayers.size()) {
                lbl_8087F628->AddError(13, 0);
                lbl_8087F628->mState = STATE_ERROR;
                return;
            }
            lbl_8087F628->fn_8050BDC8();
            lbl_8087F628->SetReceiveBuffers();
            if (lbl_8087F628->mIsLan == 0) {
                DWC_SetUserSendCallback(fn_8050AA70, 0);
                DWC_SetUserRecvCallback(fn_8050AA9C, 0);
                DWC_SetUserRecvTimeoutCallback(fn_8050B01C, 0);
                DWC_SetConnectionClosedCallback(fn_8050AAE0, 0);
                DWC_SetUserPingCallback(fn_8050B1E0, 0);
            }
            lbl_8087F628->UpdateUnk026C();
            lbl_8087F628->mJoined = 1;
            lbl_8087F628->mState = STATE_JOINED;
        } else if (self != 0 || isServer != 0) {
            lbl_8087F628->AddError(14, 0);
            lbl_8087F628->mState = STATE_ERROR;
        }
    } else {
        lbl_8087F628->AddError(15, 0);
        lbl_8087F628->mState = STATE_ERROR;
    }
    if (lbl_8087F628->mJoiningNum > 0 && --lbl_8087F628->mJoiningNum == 0) {
        lbl_8087F628->mJoiningTimeout = 0;
    }
}

void Manager::fn_8050B65C(int error) {
    fn_8050B228(error, 0, 0, 0, 0, 0);
}

inline void Manager::SetReceiveBuffers() {
    if (mIsLan == 0) {
        unsigned char* ids;
        int num = DWC_GetAIDList(&ids);
        for (int i = 0, skipped = 0; i < num; i++) {
            if (ids[i] == GetMyId()) {
                skipped++;
            } else {
                DWC_SetRecvBuffer(ids[i], mReceive[i - skipped], sizeof(mReceive[0]));
                DWC_SetSendSplitMax(ids[i], 15000);
            }
        }
    }
}

void Manager::fn_8050B674(int index, void* param) {
    lbl_8087F628->SetReceiveBuffers();
}

int Manager::fn_8050B760(int index, void* param) {
    if (lbl_8087F628->mCallbacks.mEvaluate != 0) {
        return lbl_8087F628->mCallbacks.mEvaluate(index, param);
    }
    return 1;
}

int Manager::fn_8050B780(u8* data, void* param) {
    if (lbl_8087F628->mSuspendMatch != 0) {
        return 0;
    }
    int result = 1;
    if (lbl_8087F628->mCallbacks.mAccept != 0) {
        result = lbl_8087F628->mCallbacks.mAccept(data, param);
    }
    if (result == 1) {
        lbl_8087F628->mAcceptNum++;
    }
    return result;
}

int Manager::fn_8050B7F0(const unsigned char* data, int size, unsigned char id, int reliable) {
    if (mOffline) {
        return -4;
    }
    if (mIsLan == 0 && !DWC_IsValidAID(id)) {
        return -1;
    }
    int result;
    if (reliable == 0) {
        if (mIsLan == 0) {
            result = DWC_SendUnreliable(id, data, size);
        } else {
            result = fn_806A8E80(id, data, size, 0);
        }
    } else {
        if (mIsLan == 0 && !DWC_IsSendableReliable(id)) {
            return -2;
        }
        memcpy(mSend[mSendIndex].mData, data, size);
        if (mIsLan == 0) {
            result = DWC_SendReliable(id, mSend[mSendIndex].mData, size);
        } else {
            result = fn_806A8E80(id, mSend[mSendIndex].mData, size, 1);
        }
        if (++mSendIndex >= 12) {
            mSendIndex = 0;
        }
    }
    return result != 0 ? 0 : -3;
}

const char* Manager::fn_8050B96C(int state) const {
    switch (state) {
        case STATE_INVALID:
            return "INVALID";
        case STATE_INITIALIZE:
            return "INITIALIZE";
        case STATE_ERROR:
            return "ERROR";
        case STATE_REGISTER:
            return "REGISTER";
        case STATE_REGISTER2:
            return "REGISTER2";
        case STATE_REGISTERING:
            return "REGISTERING";
        case STATE_REGISTERED:
            return "REGISTERED";
        case STATE_JOIN:
            return "JOIN";
        case STATE_JOINING:
            return "JOINING";
        case STATE_JOINED:
            return "JOINED";
        case STATE_PLAY:
            return "PLAY";
        case STATE_PLAYING:
            return "PLAYING";
        case STATE_UNREGISTER:
            return "UNREGISTER";
        default:
            return "UNKNOW";
    }
}

int Manager::fn_8050BA6C(unsigned char** ids) {
    if (lbl_8087F628->mIsLan == 0) {
        return DWC_GetAIDList(ids);
    }
    *ids = sIds;
    for (int i = 0; i < lbl_8087F628->mLanPlayerNum; i++) {
        sIds[i] = i;
    }
    return lbl_8087F628->mLanPlayerNum;
}

int Manager::fn_8050BAC8() {
    int result = 1;
    for (int i = 0; i < (int)mPlayers.size(); i++) {
        Player& player = mPlayers[i];
        if (player.mId != i) {
            player.mId = i;
            result = 0;
        }
        if ((unsigned char)i != GetMyId()) {
            int connected = IsConnected(i);
            if ((player.mConnected == 1 && connected == 0) || (player.mConnected == 0 && connected != 0)) {
                player.mConnected = connected != 0;
                result = 0;
            }
            int isHost = (unsigned char)i == GetHostId();
            if ((player.mIsHost == 1 && isHost == 0) || (player.mIsHost == 0 && isHost != 0)) {
                player.mIsHost = isHost != 0;
                result = 0;
            }
            int isMe = (unsigned char)i == GetMyId();
            if ((player.mIsMe == 1 && isMe == 0) || (player.mIsMe == 0 && isMe != 0)) {
                player.mIsMe = isMe != 0;
                result = 0;
            }
        }
    }
    if (mFrame % mHostPingTimer == 0) {
        for (int i = 0; i < (int)mPlayers.size(); i++) {
            if (mPlayers[i].mConnected) {
                CheckTimeout(i);
            }
        }
    }
    return result;
}

int Manager::fn_8050BDC8() {
    Player* player = GetPlayer(GetMyId());
    if (player == 0) {
        return 0;
    }
    player->mId = GetMyId();
    player->mProfile = mProfile;
    player->mConnected = 1;
    player->mIsHost = GetMyId() == GetHostId();
    player->mIsMe = 1;
    player->mIsOpen = mMatchSuspended == 0;
    player->mUnk0C_4 = mUnk01F8_11;
    wcscpy(player->mName, mUserData.mName);
    player->mExp = mUserData.mExp;

    Packet<Player> packet;
    packet.mId = 6;
    packet.mData = *player;
    packet.mData.mIsMe = 0;
    lbl_8087F62C->AddMessage(-1, 6, &packet.mData, 0);
    return 1;
}

int Manager::fn_8050C0B8() const {
    switch (mLastErrorType) {
        case 0:
            return 0;
        case 1:
            return 1;
        case 2:
            return 1;
        case 3:
        case 4:
        case 5:
            return 2;
        case 6:
            return 3;
        case 7:
        case 8:
            return 4;
        default:
            return 0;
    }
}

int Manager::fn_8050C12C(int* value) {
    if (mErrors.empty()) {
        return 0;
    }
    Error error = mErrors.back();
    mErrors.clear();
    *value = error.mValue;
    return error.mKind;
}

bool Manager::fn_8050C16C() const {
    int code;
    u32 type;
    int error = DWC_GetLastErrorEx(&code, &type);
    lbl_8087F628->mLastErrorCode = code - code * 2;
    lbl_8087F628->mLastError = error;
    lbl_8087F628->mLastErrorType = type;
    return type > 1;
}

// Results of the ranking functions of the SDK: false for an error that is known. The name is descriptive.
static bool CheckRankingResult(unsigned int result) {
    switch (result) {
        case 1:
            return false;
        case 3:
            return false;
        case 4:
            return false;
        case 5:
            return false;
        case 6:
            return false;
        case 7:
        case 10:
            return false;
        case 16:
            return false;
        case 2:
            return false;
        case 8:
            return false;
        case 17:
            return false;
        case 9:
        case 12:
            return false;
        case 18:
            return false;
        case 15:
            return false;
        default:
            return true;
    }
}

inline void Ranking::Abort() {
    fn_806D4E00();
    DWC_RnkShutdown();
    if (mKind != -1) {
        mTimes[mKind] = -1;
    }
    mState = 2;
}

int Ranking::fn_8050C1DC(const UserData* userData) {
    mState = 1;
    if (!CheckRankingResult(DWC_RnkInitialize("ObYnBUEJZyZjEVrjqxjJ00005695000079650000004030025acblaststorywii", &userData->mUserData))) {
        Abort();
        return 0;
    }
    mEntries.clear();
    mKind = -1;
    return 1;
}

int Ranking::fn_8050C2F8() {
    switch (mState) {
        case 0:
            return 0;
        case 2:
            return 0;
        case 1:
            return 1;
        case 3: {
            switch (DWC_CheckProfanityProcess()) {
                case 2:
                    if (mBadWordNum != 0) {
                        Abort();
                        return 0;
                    }
                    if (!CheckRankingResult(DWC_RnkPutScoreAsync(mCategory, DWC_RNK_REGION_US, mScore, mName,
                                                                 mNameSize))) {
                        Abort();
                        return 0;
                    }
                    mState = 4;
                    break;
                case 0:
                case 3:
                    Abort();
                    return 0;
            }
            return 1;
        }
        case 4:
            if (DWC_RnkProcess()) {
                if (fn_806D4FD0() == DWC_RNK_STATE_ERROR) {
                    Abort();
                    return 0;
                }
                mState = 5;
            }
            return 1;
        case 6:
            if (DWC_RnkProcess()) {
                if (fn_806D4FD0() == DWC_RNK_STATE_ERROR) {
                    Abort();
                    return 0;
                }
                u32 num;
                if (!CheckRankingResult(DWC_RnkResGetRowCount(&num))) {
                    Abort();
                    return 0;
                }
                for (unsigned int i = 0; i < num; i++) {
                    Entry entry;
                    if (!CheckRankingResult(DWC_RnkResGetRow((DWCRnkData*)&entry, i))) {
                        Abort();
                        return 0;
                    }
                    mEntries.push_back(entry);
                }
                if (mCallback != 0 && !mEntries.empty()) {
                    mCallback(0, mEntries.begin());
                }
                mState = 8;
            }
            return 1;
        case 5:
        case 8:
            return 1;
        default:
            break;
    }
    return 1;
}

int Ranking::fn_8050C7F4() {
    if (mState == 0) {
        return 0;
    }
    DWC_RnkShutdown();
    mEntries.clear();
    mState = 0;
    return 1;
}

int Ranking::fn_8050C844(unsigned int kind) {
    if (lbl_8087F628 == 0 || kind > 3) {
        return 0;
    }
    if (mTimes[kind] == -1) {
        return 1;
    }
    return lbl_8087F628->GetFrame() - mTimes[kind] >= 4500;
}

int Ranking::fn_8050C89C(int category, int arg2, int arg3, Callback callback) {
    mKind = 1;
    mCallback = callback;
    DWCRnkGetParam request;
    request.size = sizeof(request.toplist);
    request.toplist.sort = DWC_RNK_ORDER_DES;
    request.toplist.limit = arg2;
    request.toplist.since = arg3;
    bool result = CheckRankingResult(DWC_RnkGetScoreAsync(DWC_RNK_GET_MODE_TOPLIST, category, DWC_RNK_REGION_US,
                                                          &request));
    if (result) {
        mState = 6;
        mTimes[1] = lbl_8087F628->GetFrame();
    } else {
        Abort();
    }
    return result;
}

int Ranking::fn_8050C9D8(int category, int num, int arg3, Callback callback) {
    mKind = 0;
    mCallback = callback;
    DWCRnkGetParam request;
    request.size = sizeof(request.near);
    request.near.sort = DWC_RNK_ORDER_DES;
    request.near.limit = num > 2 ? num : 2;
    request.near.since = arg3;
    bool result = CheckRankingResult(DWC_RnkGetScoreAsync(DWC_RNK_GET_MODE_NEAR, category, DWC_RNK_REGION_US,
                                                          &request));
    if (result) {
        mState = 6;
        mTimes[0] = lbl_8087F628->GetFrame();
    } else {
        Abort();
    }
    return result;
}

int Ranking::fn_8050CB28(int category, int num, int arg3, Callback callback) {
    mKind = 2;
    mCallback = callback;
    DWCRnkGetParam request;
    memset(&request, 0, sizeof(request));
    request.size = sizeof(request.friends);
    request.friends.sort = DWC_RNK_ORDER_DES;
    request.friends.limit = num > 2 ? num : 2;
    request.friends.since = arg3;
    int i = lbl_8087F628->GetUserData()->fn_8050F5AC(1);
    for (int friendNum = 0; i != -1; friendNum++) {
        request.friends.friends[friendNum] = lbl_8087F628->GetUserData()->fn_8050F758(i);
        i = lbl_8087F628->GetUserData()->fn_8050F668(1);
    }
    bool result = CheckRankingResult(DWC_RnkGetScoreAsync(DWC_RNK_GET_MODE_FRIENDS, category, DWC_RNK_REGION_US,
                                                          &request));
    if (result) {
        mState = 6;
        mTimes[2] = lbl_8087F628->GetFrame();
    } else {
        Abort();
    }
    return result;
}

inline int Ranking::Authenticate(int category, int score, const wchar_t* name, int size) {
    mBadWordNum = 0;
    memset(mProfanityResult, 0, sizeof(mProfanityResult));
    mCategory = category;
    mScore = score;
    mName = name;
    mNameSize = size;
    return DWC_CheckProfanityAsync(&name, 1, 0, 0, mProfanityResult, &mBadWordNum);
}

int Ranking::fn_8050CCD4(int category, int score, const wchar_t* name, int size) {
    mKind = 3;
    int result = Authenticate(category, score, name, size);
    if (result) {
        mState = 3;
        mTimes[3] = lbl_8087F628->GetFrame();
    } else {
        Abort();
    }
    return result;
}

int Ranking::fn_8050CDAC() {
    fn_806D4E00();
    DWC_RnkShutdown();
    return 1;
}

bool SessionThread::fn_8050CDD4(OSThreadFunc function, int priority) {
    mStack = atn::MemoryManager::Instance()->Alloc(STACK_SIZE, 4, MEMORY_TAG_5, "", "", 0);
    if (mStack == 0) {
        return false;
    }
    mCommand = 0;
    OSInitThreadQueue(&mQueue);
    return OSCreateThread(&mThread, function, 0, mStack + STACK_SIZE, STACK_SIZE, priority, OS_THREAD_DETACHED) != 0;
}

int SessionThread::fn_8050CEA0() {
    if (!OSIsThreadTerminated(&mThread)) {
        fn_8050CF20(12, 0);
    }
    return 1;
}

int SessionThread::fn_8050CF18() {
    return OSIsThreadTerminated(&mThread);
}

int SessionThread::fn_8050CF20(int command, SessionArgument* arg) {
    if (OSIsThreadSuspended(&mThread) == 1) {
        OSResumeThread(&mThread);
    }
    mArg = arg;
    mCommand = command;
    OSWakeupThread(&mQueue);
    mIdle = 0;
    return 1;
}

void SessionThread::fn_8050CF94() {
    mCancel = 0;
    if (mCommand == 8) {
        mCommand = 11;
    } else if (mCommand == 5 || mCommand == 6) {
        mCancel = 1;
    }
}

int Manager::fn_8050CFCC() {
    for (;;) {
        bool next = false;
        switch (lbl_8087F628->GetNetThread()->GetCommand()) {
            case 1:
                lbl_8087F628->mThread.mResult =
                    lbl_8087F628->fn_80508DA0(static_cast<Callbacks*>(lbl_8087F628->GetNetThread()->mArg));
                lbl_8087F628->GetNetThread()->mCommand = 11;
                next = true;
                break;
            case 2:
                lbl_8087F628->mThread.mResult = lbl_8087F628->fn_80509F4C();
                lbl_8087F628->GetNetThread()->mCommand = 11;
                next = true;
                break;
            case 3: {
                LoginResult* result = static_cast<LoginResult*>(lbl_8087F628->GetNetThread()->mArg);
                lbl_8087F628->fn_8050AB5C(result->mError, result->mProfile);
                lbl_8087F628->GetNetThread()->mCommand = 11;
                break;
            }
            case 7:
                lbl_8087F628->Disconnect();
                lbl_8087F628->GetNetThread()->mCommand = 11;
                next = true;
                break;
            case 5: {
                int result = DWC_ConnectToAnybodyAsync(lbl_8087F628->GetUnk260(), 6, lbl_8087F628->mFilter, fn_8050B228, 0, fn_8050B674,
                                         0, fn_8050B760, 0, fn_8050B780, 0, 0);
                lbl_8087F628->mJoinStarted = 1;
                lbl_8087F628->mJoined = 0;
                lbl_8087F628->mOffline = 0;
                lbl_8087F628->mConnectStarted = result;
                lbl_8087F628->GetNetThread()->mCommand = 8;
                next = true;
                break;
            }
            case 6: {
                int result;
                if (lbl_8087F628->mIsGameServer == 1) {
                    result = DWC_SetupGameServer(lbl_8087F628->mMatchType, 6, fn_8050B228, 0, fn_8050B674, 0, fn_8050B780, 0, 0);
                } else {
                    result = DWC_ConnectToGameServerAsync(lbl_8087F628->mMatchType, lbl_8087F628->mServerIndex, fn_8050B228, 0, fn_8050B674, 0,
                                         0, lbl_8087F628->mSessionMode, 0);
                }
                lbl_8087F628->mJoinStarted = 1;
                lbl_8087F628->mJoined = 0;
                lbl_8087F628->mOffline = 0;
                lbl_8087F628->mConnectStarted = result;
                lbl_8087F628->GetNetThread()->mCommand = 8;
                next = true;
                break;
            }
            case 8:
                if (lbl_8087F628->GetNetThread()->mCancel == 1) {
                    lbl_8087F628->GetNetThread()->mCancel = 0;
                    lbl_8087F628->GetNetThread()->mCommand = 11;
                } else if (lbl_8087F628->IsJoined() == 1) {
                    lbl_8087F628->GetNetThread()->mCommand = 11;
                } else {
                    lbl_8087F628->mIsProcessing = 1;
                    DWC_ProcessFriendsMatch();
                    lbl_8087F628->mIsProcessing = 0;
                    OSSleepTicks(OS_USEC_TO_TICKS((s64)16666));
                }
                next = true;
                break;
            case 12:
                goto end;
            default:
                lbl_8087F628->GetNetThread()->mCancel = 0;
                lbl_8087F628->GetNetThread()->mIdle = 1;
                OSSleepThread(&lbl_8087F628->GetNetThread()->mQueue);
                lbl_8087F628->GetNetThread()->mIdle = 0;
                next = true;
                break;
        }
        if (!next) {
            OSSleepTicks(OS_MSEC_TO_TICKS((s64)100));
        }
    }

end:
    lbl_8087F628->GetNetThread()->mIdle = 1;
    return 0;
}

}  // namespace net
}  // namespace atn
