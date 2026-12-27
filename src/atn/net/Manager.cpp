#include "atn/net/Manager.h"

#include <revolution/os/OSTime.h>
#include <revolution/SC.h>
#include <stdio.h>

#include "MP/ManagerMP.h"
#include "MP/PacketPackMP.h"
#include "atn/net/Packet.h"

// Argument of fn_806D4BE0. The name is descriptive.
struct RankingRequest {
    int mSize;         // +0x00: of the rest
    int mUnk04;        // +0x04
    int mNum;          // +0x08
    int mUnk0C;        // +0x0C
    int mFriends[64];  // +0x10
};

// Functions of the SDK for games with the Nintendo Wi-Fi Connection. The names of parameters and callbacks are
// descriptive.
extern "C" {
typedef void (*SearchCallback)(int error, int cancel, int arg2, int arg3, int arg4, int arg5);

struct NetworkConfig {
    unsigned char* (*mAlloc)(unsigned long name, long size);
    void (*mFree)(unsigned long name, unsigned char* block, long size);
};

int SOInit(const NetworkConfig* config);
void SOFinish();
int SOStartup();
void SOCleanup();
int fn_806A7020(int* code, unsigned int* type);
void fn_806A70E0();
void fn_806A7150(int type, const char* name, unsigned long gameCode, unsigned char* (*alloc)(int, unsigned long, int),
                 void (*free)(int, unsigned char*, unsigned long));
void fn_806A7250();
void fn_806A76A0(int arg0);
void fn_806A8200(int arg0);
void fn_806A8270(void (*callback)(int id, const unsigned char* data, int size));
void fn_806A8280(void (*callback)(int size, int id));
void fn_806A8290();
void fn_806A8D90(int num, void (*callback)(int error));
void fn_806A8DB0();
int fn_806A8E80(int id, const unsigned char* data, int size, int reliable);
void fn_806AC070(void (*callback)(), int arg1);
void fn_806AF6A0(DWCUserData* userData, int arg1, const char* name, int arg3, int arg4, DWCAccount* friends, int friendNum);
void fn_806AF910();
void fn_806AFAA0();
int fn_806AFDB0(const wchar_t* name, int arg1, void (*callback)(int error, int profile), int arg3);
int fn_806B0180(int arg0, void (*callback)(int error, int changed), int arg2, void (*callback2)(), int arg4,
                void (*callback3)(), int arg6);
int fn_806B0260(int num, int arg1, const char* filter, SearchCallback callback, int arg4, void (*newClient)(), int arg6,
                int (*evaluate)(int id, int arg1), int arg8, int (*connect)(const unsigned char* data, int arg1), int arg10, int arg11);
int fn_806B0410(int num, int arg1, SearchCallback callback, int arg3, void (*newClient)(), int arg5,
                int (*connect)(const unsigned char* data, int arg1), int arg7, int arg8);
int fn_806B05B0(int num, int id, SearchCallback callback, int arg3, void (*newClient)(), int arg5, int arg6,
                const unsigned char* data, int arg8);
void fn_806B0950(void (*callback)(), int arg1);
void fn_806B0980();
void fn_806B0CF0(int id);
int fn_806B0EB0(unsigned char** ids);
int fn_806B3220(int arg0, const char* key, const int* value);
int fn_806B3680(int arg0, const char* key, const char* value);
int fn_806B3C40(int closed, void (*callback)(int error, int closed), int arg2);
int fn_806B3CC0();
int fn_806CD870(int id);
int fn_806CDA90(int id, const unsigned char* data, int size);
int fn_806CDD00(int id, const unsigned char* data, int size);
void fn_806CDE00(int id, unsigned char* buffer, int size);
void fn_806CDE80(int id);
void fn_806CDF30(void (*callback)(int size, unsigned char id, void* param), void* param);
void fn_806CDF60(void (*callback)(unsigned char id, const unsigned char* data, int size, void* param), void* param);
void fn_806CDF90(void (*callback)(unsigned char id), int arg1);
void fn_806CDFC0(void (*callback)(int value, unsigned int id), int arg1);
void fn_806CDFF0(int id, unsigned long time);
void fn_806CE060(unsigned long time);
int fn_806D42E0();
int fn_806D45D0();
int fn_806D4950(const wchar_t* const* name, int arg1, int arg2, int arg3, int* arg4, int* error);
int fn_806D49C0(const char* key, const atn::net::UserData* userData);
void fn_806D4A90();
int fn_806D4AC0(int category, int arg1, int score, const wchar_t* name, int size);
int fn_806D4BE0(int mode, int category, int arg2, const RankingRequest* request);
void fn_806D4E00();
int fn_806D4E70();
int fn_806D4FD0();
int fn_806D4FE0(atn::net::Ranking::Entry* entry, int index);
int fn_806D51D0(unsigned int* num);

// Functions of the memory of the SDK, in the next file.
void fn_8050D3EC();
void fn_8050D488();
unsigned char* fn_8050D504(int name, unsigned long size, int align);
void fn_8050D5BC(int name, unsigned char* block, unsigned long size);
unsigned char* fn_8050D680(unsigned long name, long size);
void fn_8050D72C(unsigned long name, unsigned char* block, long size);

// Condition of every search, in MP/Manager2.cpp: "lw_debug" and 1.
extern char lbl_80791B00[];
extern int lbl_8087E160;
}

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

static char sDebugFilter[] = "lw_debug = 1";
static LoginResult sLoginResult;
static unsigned char sIds[16];

Manager::Manager()
    : mUnk0004(0), mUnk0008(0), mState(STATE_INVALID), mProfile(-1) {
    fn_8050D3EC();
}

Manager::~Manager() {
    fn_8050D488();
}

int Manager::fn_80508DA0(const Callbacks* callbacks) {
    if (callbacks != 0) {
        mCallbacks.mUnk00 = callbacks->mUnk00;
        mCallbacks.mUnk04 = callbacks->mUnk04;
        mCallbacks.mUnk08 = callbacks->mUnk08;
        mCallbacks.mUnk0C = callbacks->mUnk0C;
        mCallbacks.mUnk10 = callbacks->mUnk10;
        mCallbacks.mUnk14 = callbacks->mUnk14;
        mCallbacks.mLoadFriends = callbacks->mLoadFriends;
        mCallbacks.mSaveFriends = callbacks->mSaveFriends;
        mCallbacks.mUnk20 = callbacks->mUnk20;
        mCallbacks.mUnk24 = callbacks->mUnk24;
    }
    mState = STATE_UNK_1;
    OSInitMutex(&mMutex);
    fn_806A7150(1, "laststorywii", 'SLSE', fn_8050D504, fn_8050D5BC);
    if (mUnkC215 == 1 && mUnkC218 != 1) {
        fn_806A8200(0);
    }
    fn_806A76A0(0);
    if (mCallbacks.mLoadFriends != 0) {
        mCallbacks.mLoadFriends(&mUserData, 0x9F0);
    }
    mUnk0008 = 0;
    mUnk0004 = 0;
    mFrame = 0;
    mUnk025C = 0;
    mUnk00C0 = 0;
    mUnk0264 = 8;
    mFlags = 0;
    mUnk01F8_9 = 1;
    mUnk0268 = 0;
    mUnk0260 = 2;
    mHostUpdateTimer = 30;
    mHostPingTimer = 300;
    mProfilerTimer = 1000;
    mUnkBEC8 = 0;
    mUnkBEC4 = 0;
    mUnkBECC = 0;
    mSendIndex = 0;
    mUnk000C = 0;
    mPlayers.resize(8);
    return 1;
}

int Manager::VFunc01() {
    lbl_8087F628->mThread.fn_8050CF20(7, 0);
    if (mUnkC215 == 1 && mUnkC218 != 1) {
        fn_806A8DB0();
    }
    fn_806A7250();
    mState = STATE_INVALID;
    return 1;
}

int Manager::fn_80508FB0() {
    NetworkConfig config;
    memset(&config, 0, sizeof(config));
    config.mAlloc = fn_8050D680;
    config.mFree = fn_8050D72C;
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
    if (mUnkC215 != 1 || mUnkC218 != 1) {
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
            if (idle == 1 && mCallbacks.mUnk20() == 0) {
                if (mCallbacks.mUnk24() != 0 || mCallbacks.mUnk00 != 0 ||
                    (mCallbacks.mUnk0C != 0 && mCallbacks.mUnk0C(&mUserData.mSetting, 0) == 0)) {
                    mUserData.fn_8050E998();
                    if (mCallbacks.mUnk0C != 0) {
                        mCallbacks.mUnk0C(&mUserData.mSetting, 1);
                    }
                }
                mUserData.fn_8050EB8C();
                mState = STATE_INITIALIZE;
            }
            return 0;
        case STATE_INITIALIZE:
            return 1;
        case STATE_REGISTER:
            lbl_8087F628->mUnk01F8_14 = 0;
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
            if (idle == 1 && mCallbacks.mUnk20() == 0) {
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

    if (mUnkC215 == 0) {
        if (lbl_8087F628->mThread.mIdle == 1) {
            fn_806AFAA0();
        }
    } else if (mUnkC218 > 1 && lbl_8087F628->mUnk01F8_14 == 1) {
        fn_806A8290();
    }

    int code;
    unsigned int type;
    int error = fn_806A7020(&code, &type);
    if (error != 0) {
        AddError(17, error);
        mState = STATE_ERROR;
    }

    switch (mState) {
        case STATE_JOIN:
            if (mUnkC215 == 0) {
                if (fn_8050A104()) {
                    mState = STATE_JOINING;
                } else {
                    AddError(18, 0);
                    mState = STATE_ERROR;
                }
            } else {
                fn_8050B228(0, 0, 0, 0, 0, 0);
                lbl_8087F628->mUnk01F8_0 = 1;
                lbl_8087F628->mUnk01F8_1 = 1;
                lbl_8087F628->mUnk01F8_6 = 1;
                lbl_8087F628->mUnk01F8_7 = 1;
                lbl_8087F628->mUnk01F8_2 = 1;
                lbl_8087F628->mUnk01F8_3 = 1;
            }
            break;
        case STATE_JOINING:
            if (lbl_8087F628->mUnk01F8_15 == 0) {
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
    if (mUnk0004 > 0 && --mUnk0004 == 0) {
        mUnk0008 = 0;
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
    if (mUnk01F8_7 == 1) {
        if (send) {
            lbl_8087F62C->fn_8050E098(-1, 20, 0, 1);
            lbl_8087F62C->fn_8050DDE0(-1, 1);
        }
        if (mUnk01F8_9 == 0) {
            return 0;
        }
        if (fn_806B3CC0() == 0 && mUnk01F8_8 == 0) {
            return 0;
        }
        mUnk01F8_8 = 0;
        mUnk01F8_9 = 0;
        if (mUnkC215 == 0) {
            int result = fn_806B3C40(0, fn_8050B1AC, 0);
            lbl_8087F628->mUnk01F8_9 = 1;
            lbl_8087F628->mUnk01F8_10 = 0;
            if (result == 0) {
                mUnk01F8_9 = 1;
            }
            return result;
        }
        return 1;
    }
    return 0;
}

inline int Manager::Close(int send) {
    if (mUnk01F8_10 == 1) {
        return 1;
    }
    if (mUnk01F8_7 == 1) {
        if (send) {
            lbl_8087F62C->fn_8050E098(-1, 19, 0, 1);
            lbl_8087F62C->fn_8050DDE0(-1, 1);
        }
        if (mUnk01F8_9 == 0) {
            return 0;
        }
        if (fn_806B3CC0() == 1 && mUnk01F8_8 == 1) {
            return 0;
        }
        mUnk01F8_8 = 1;
        mUnk01F8_9 = 0;
        if (mUnkC215 == 0) {
            int result = fn_806B3C40(1, fn_8050B1AC, 0);
            if (result == 0) {
                mUnk01F8_9 = 1;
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
    if (mUnk01F8_7 == 1) {
        lbl_8087F62C->fn_8050E098(-1, 8, 0, 1);
        lbl_8087F62C->fn_8050DDE0(-1, 1);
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
    if (mUnk01F8_6 == 1) {
        Open(0);
        if (mUnkC215 == 0) {
            fn_806B0980();
        }
        mUnk01F8_6 = 0;
        mState = STATE_REGISTERED;
    }
    return 1;
}

int Manager::fn_80509DA4() {
    if (mUnk01F8_0 == 1) {
        Open(0);
        mUnk01F8_6 = 0;
        Disconnect();
        mState = STATE_INITIALIZE;
    }
    return 1;
}

void Manager::fn_80509F0C() {
    fn_806A70E0();
    mUnkBEC8 = 0;
    mUnkBEC4 = 0;
    mUnkBECC = 0;
}

inline void Manager::Disconnect() {
    if (mUnk01F8_6 == 1) {
        if (mUnkC215 == 0) {
            fn_806B0980();
        }
        mUnk01F8_6 = 0;
    }
    if (mUnk01F8_2 == 1) {
        mUnk01F8_2 = 0;
    }
    if (mUnk01F8_0 == 1) {
        fn_806AF910();
        mUnk01F8_0 = 0;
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
    if (mUnkC215 == 0) {
        fn_806AF6A0(&mUserData.mUserData, 0x32B9, "2sapf3", 0, 0, mUserData.mFriends, 32);
        wchar_t name[16];
        wcscpy(name, mUserData.mName);
        if (!fn_806AFDB0(name, 0, fn_8050AAE4, 0)) {
            return 0;
        }
        lbl_8087F628->mUnk01F8_0 = 1;
        lbl_8087F628->mUnk01F8_1 = 0;
    } else {
        if (mUnkC218 != 1) {
            fn_806A8270(fn_8050AAD4);
            fn_806A8280(fn_8050AA90);
        }
        if (mUnkC218 == 1) {
            lbl_8087F628->mOffline = 1;
            fn_8050B228(0, 0, 0, 0, 0, 0);
        } else {
            fn_806A8D90(mUnkC218, fn_8050B65C);
        }
        lbl_8087F628->mUnk01F8_0 = 1;
        lbl_8087F628->mUnk01F8_1 = 1;
        lbl_8087F628->mUnk01F8_6 = 1;
        lbl_8087F628->mUnk01F8_7 = 1;
        lbl_8087F628->mUnk01F8_2 = 1;
        lbl_8087F628->mUnk01F8_3 = 1;
        lbl_8087F628->mUnk01F8_14 = 1;
    }
    return 1;
}

// The three texts end with a second 0 in the pool.
int Manager::fn_8050A104() {
    memset(mFilter, 0, sizeof(mFilter));
    mUnk026C = 0;
    mUnkC210 = 0;
    fn_806B3220(0, lbl_80791B00, &lbl_8087E160);
    strcpy(mFilter, sDebugFilter);
    for (int i = 0; i < 8; i++) {
        UnkD8& condition = mUnk00D8[i];
        char text[0x80];
        text[0] = '\0';
        if (condition.mType == 1) {
            fn_806B3680(0, condition.mKey.c_str(), condition.mString.c_str());
            if ((condition.mUnk20 & 1) != 1) {
                sprintf(text, "%s = %s\0", condition.mKey.c_str(), condition.mString.c_str());
            }
        } else if (condition.mType == 2) {
            fn_806B3220(0, condition.mKey.c_str(), &condition.mNumber);
            if ((condition.mUnk20 & 1) != 1) {
                sprintf(text, "%s = %d\0", condition.mKey.c_str(), condition.mNumber);
            }
        } else {
            break;
        }
        if ((condition.mUnk20 & 1) != 1) {
            strcat(mFilter, " and \0");
            strcat(mFilter, text);
        }
    }

    lbl_8087F628->mUnk01F8_15 = 1;
    int started = 0;
    if (mUnk025C == 0) {
        if (lbl_8087F628->mUnkC215 == 0) {
            lbl_8087F628->mUnk01F8_7 = 0;
            started = lbl_8087F628->mThread.fn_8050CF20(5, 0);
        }
    } else {
        lbl_8087F628->mUnk01F8_7 = 0;
        started = lbl_8087F628->mThread.fn_8050CF20(6, 0);
    }
    if (!started) {
        return 0;
    }
    lbl_8087F628->mUnk01F8_6 = 1;
    lbl_8087F628->mUnk01F8_7 = 0;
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
    if (fn_806B3CC0() == 0) {
        mUnk01F8_8 = 0;
        mUnk01F8_10 = 0;
        mUnk01F8_9 = 1;
    }
}

int Manager::fn_8050A638(int closed) {
    if (mUnk01F8_9 == 0) {
        return 0;
    }
    if (closed == fn_806B3CC0() && mUnk01F8_8 == (closed != 0)) {
        return 0;
    }
    mUnk01F8_8 = closed != 0;
    mUnk01F8_9 = 0;
    if (mUnkC215 == 0) {
        int result = fn_806B3C40(closed, fn_8050B1AC, 0);
        if (closed == 0) {
            lbl_8087F628->mUnk01F8_9 = 1;
            lbl_8087F628->mUnk01F8_10 = 0;
        }
        if (result == 0) {
            mUnk01F8_9 = 1;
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
    int old = lbl_8087F628->mPlayers[index].mUnk08;
    lbl_8087F628->mPlayers[index] = *player;
    lbl_8087F628->mPlayers[index].mUnk08 = old;
}

void Manager::fn_8050A7F8(unsigned int index, const unsigned char* data) {
    lbl_8087F628->Close(0);
}

void Manager::fn_8050A8A8(unsigned int index, const unsigned char* data) {
    lbl_8087F628->Open(0);
}

void Manager::fn_8050A964(unsigned int index, const unsigned char* data) {
    if (lbl_8087F628->mUnk01F8_7 == 1) {
        lbl_8087F628->mState = STATE_PLAY;
    }
}

void Manager::fn_8050A984(unsigned int index, const unsigned char* data) {
    lbl_8087F628->mState = STATE_JOINED;
}

void Manager::fn_8050A994(unsigned int index, const unsigned char* data) {
    unsigned char id = *data;
    if (index < lbl_8087F628->mPlayers.size() && lbl_8087F628->GetMyId() == lbl_8087F628->GetHostId()) {
        fn_806B0CF0(id);
    }
}

void Manager::fn_8050AA70(int size, unsigned char id, void* param) {
    lbl_8087F628->mProfiler.AddSent(size);
}

void Manager::fn_8050AA90(int size, int id) {
    MP::ManagerMP::Instance()->fn_8050AA70(size, id, 0);
}

void Manager::fn_8050AA9C(unsigned char id, const unsigned char* data, int size, void* param) {
    lbl_8087F628->mProfiler.AddReceived(size);
    if (lbl_8087F628->mCallbacks.mUnk08 != 0) {
        lbl_8087F628->mCallbacks.mUnk08(id, data, size);
    }
}

void Manager::fn_8050AAD4(int id, const unsigned char* data, int size) {
    MP::ManagerMP::Instance()->fn_8050AA9C(id, data, size, 0);
}

void Manager::fn_8050AAE0() {}

void Manager::fn_8050AAE4(int error, int profile) {
    sLoginResult.mError = error;
    sLoginResult.mProfile = profile;
    lbl_8087F628->mThread.fn_8050CF20(3, &sLoginResult);
}

void Manager::fn_8050AB5C(int error, int profile) {
    if (lbl_8087F628->mState != STATE_REGISTERING) {
        return;
    }
    if (error == 0) {
        if (fn_806D42E0() == 2) {
            lbl_8087F628->AddError(7, 0);
            lbl_8087F628->mState = STATE_ERROR;
            return;
        }
        lbl_8087F628->mUnk01F8_1 = 1;
        fn_806AC070(fn_8050ADA8, 0);
        if (lbl_8087F628->mState == STATE_REGISTERING) {
            lbl_8087F628->mUnk01F8_3 = 1;
            if (!fn_806B0180(0, fn_8050AE40, 0, fn_8050B1A8, 0, fn_8050ADF4, 0)) {
                lbl_8087F628->AddError(10, 0);
                lbl_8087F628->mState = STATE_ERROR;
            } else {
                lbl_8087F628->mUserData.fn_8050F19C();
                lbl_8087F628->mUnk01F8_4 = 1;
                lbl_8087F628->mUnk01F8_5 = 0;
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
        lbl_8087F628->mUserData.fn_8050EAEC();
        lbl_8087F628->mCallbacks.mSaveFriends(&lbl_8087F628->mUserData, 0x9F0);
    }
}

void Manager::fn_8050ADA8() {
    SaveFriends();
}

void Manager::fn_8050ADF4() {
    SaveFriends();
}

void Manager::fn_8050AE40(int error, int changed) {
    if (error == 0) {
        if (changed != 0) {
            SaveFriends();
        }
        if (lbl_8087F628->mState == STATE_REGISTERING) {
            lbl_8087F628->mUnk01F8_5 = 1;
            lbl_8087F628->mUserData.fn_8050EB8C();
            if (lbl_8087F628->mUserData.fn_8050EAE8()) {
                if (fn_806CFE90(&lbl_8087F628->mUserData.mUserData)) {
                    fn_806CFEA0(&lbl_8087F628->mUserData.mUserData);
                }
                SaveFriends();
                lbl_8087F628->mState = STATE_UNK_7;
            } else {
                lbl_8087F628->mState = STATE_REGISTERED;
            }
            lbl_8087F628->SetTimeout(lbl_8087F628->mUnk01F8_13);
        }
    } else {
        lbl_8087F628->AddError(12, 0);
        lbl_8087F628->mState = STATE_ERROR;
    }
}

void Manager::fn_8050B01C(unsigned char id) {
    if (lbl_8087F628->GetMyId() != lbl_8087F628->GetHostId() && id != lbl_8087F628->GetHostId()) {
        Packet<ClientTimeout> packet;
        packet.mId = 16;
        packet.mData.mId = id;
        lbl_8087F62C->fn_8050E098(-1, 16, &packet.mData, 1);
        lbl_8087F62C->fn_8050DDE0(-1, 1);
    }
}

void Manager::fn_8050B1A8() {}

void Manager::fn_8050B1AC(int error, int closed) {
    if (error == 0) {
        lbl_8087F628->mUnk01F8_9 = 1;
        lbl_8087F628->mUnk01F8_10 = closed != 0;
    }
}

void Manager::fn_8050B1E0(int value, unsigned int id) {
    Player* player = lbl_8087F628->GetPlayer(id);
    if (player != 0) {
        player->mUnk08 = value;
    }
}

void Manager::fn_8050B228(int error, int cancel, int arg2, int arg3, int arg4, int arg5) {
    if (error == 0) {
        if (cancel == 0) {
            lbl_8087F628->mPlayers.resize(lbl_8087F628->mUnk0264);
            for (unsigned int i = 0; i < lbl_8087F628->mPlayers.size(); i++) {
                Player& player = lbl_8087F628->mPlayers[i];
                memset(player.mName, 0, sizeof(player.mName));
                player.mUnk30 = 0;
            }
            if (lbl_8087F628->GetMyId() > lbl_8087F628->mPlayers.size()) {
                lbl_8087F628->AddError(13, 0);
                lbl_8087F628->mState = STATE_ERROR;
                return;
            }
            lbl_8087F628->fn_8050BDC8();
            lbl_8087F628->SetReceiveBuffers();
            if (lbl_8087F628->mUnkC215 == 0) {
                fn_806CDF30(fn_8050AA70, 0);
                fn_806CDF60(fn_8050AA9C, 0);
                fn_806CDF90(fn_8050B01C, 0);
                fn_806B0950(fn_8050AAE0, 0);
                fn_806CDFC0(fn_8050B1E0, 0);
            }
            lbl_8087F628->UpdateUnk026C();
            lbl_8087F628->mUnk01F8_7 = 1;
            lbl_8087F628->mState = STATE_JOINED;
        } else if (arg2 != 0 || arg3 != 0) {
            lbl_8087F628->AddError(14, 0);
            lbl_8087F628->mState = STATE_ERROR;
        }
    } else {
        lbl_8087F628->AddError(15, 0);
        lbl_8087F628->mState = STATE_ERROR;
    }
    if (lbl_8087F628->mUnk0008 > 0 && --lbl_8087F628->mUnk0008 == 0) {
        lbl_8087F628->mUnk0004 = 0;
    }
}

void Manager::fn_8050B65C(int error) {
    fn_8050B228(error, 0, 0, 0, 0, 0);
}

inline void Manager::SetReceiveBuffers() {
    if (mUnkC215 == 0) {
        unsigned char* ids;
        int num = fn_806B0EB0(&ids);
        for (int i = 0, skipped = 0; i < num; i++) {
            if (ids[i] == GetMyId()) {
                skipped++;
            } else {
                fn_806CDE00(ids[i], mReceive[i - skipped], sizeof(mReceive[0]));
                fn_806CDFF0(ids[i], 15000);
            }
        }
    }
}

void Manager::fn_8050B674() {
    lbl_8087F628->SetReceiveBuffers();
}

int Manager::fn_8050B760(int id, int arg1) {
    if (lbl_8087F628->mCallbacks.mUnk10 != 0) {
        return lbl_8087F628->mCallbacks.mUnk10(id, arg1);
    }
    return 1;
}

int Manager::fn_8050B780(const unsigned char* data, int arg1) {
    if (lbl_8087F628->mUnk01F8_8 != 0) {
        return 0;
    }
    int result = 1;
    if (lbl_8087F628->mCallbacks.mUnk14 != 0) {
        result = lbl_8087F628->mCallbacks.mUnk14(data, arg1);
    }
    if (result == 1) {
        lbl_8087F628->mUnkC210++;
    }
    return result;
}

int Manager::fn_8050B7F0(const unsigned char* data, int size, int id, int reliable) {
    if (mOffline) {
        return -4;
    }
    if (mUnkC215 == 0 && !fn_806B1170(id)) {
        return -1;
    }
    int result;
    if (reliable == 0) {
        if (mUnkC215 == 0) {
            result = fn_806CDD00(id, data, size);
        } else {
            result = fn_806A8E80(id, data, size, 0);
        }
    } else {
        if (mUnkC215 == 0 && !fn_806CD870(id)) {
            return -2;
        }
        memcpy(mSend[mSendIndex].mData, data, size);
        if (mUnkC215 == 0) {
            result = fn_806CDA90(id, mSend[mSendIndex].mData, size);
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
    if (lbl_8087F628->mUnkC215 == 0) {
        return fn_806B0EB0(ids);
    }
    *ids = sIds;
    for (int i = 0; i < lbl_8087F628->mUnkC218; i++) {
        sIds[i] = i;
    }
    return lbl_8087F628->mUnkC218;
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
    player->mUnk04 = mProfile;
    player->mConnected = 1;
    player->mIsHost = GetMyId() == GetHostId();
    player->mIsMe = 1;
    player->mUnk0C_3 = mUnk01F8_10 == 0;
    player->mUnk0C_4 = mUnk01F8_11;
    wcscpy(player->mName, mUserData.mName);
    player->mUnk30 = mUserData.mExp;

    Packet<Player> packet;
    packet.mId = 6;
    packet.mData = *player;
    packet.mData.mIsMe = 0;
    lbl_8087F62C->fn_8050E098(-1, 6, &packet.mData, 0);
    return 1;
}

int Manager::fn_8050C0B8() const {
    switch (mUnkBECC) {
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
    unsigned int type;
    int error = fn_806A7020(&code, &type);
    lbl_8087F628->mUnkBEC4 = code - code * 2;
    lbl_8087F628->mUnkBEC8 = error;
    lbl_8087F628->mUnkBECC = type;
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
    fn_806D4A90();
    if (mKind != -1) {
        mTimes[mKind] = -1;
    }
    mState = 2;
}

int Ranking::fn_8050C1DC(const UserData* userData) {
    mState = 1;
    if (!CheckRankingResult(fn_806D49C0("ObYnBUEJZyZjEVrjqxjJ00005695000079650000004030025acblaststorywii", userData))) {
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
            switch (fn_806D45D0()) {
                case 2:
                    if (mUnk73C != 0) {
                        Abort();
                        return 0;
                    }
                    if (!CheckRankingResult(fn_806D4AC0(mCategory, 2, mScore, mName, mNameSize))) {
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
            if (fn_806D4E70()) {
                if (fn_806D4FD0() == 6) {
                    Abort();
                    return 0;
                }
                mState = 5;
            }
            return 1;
        case 6:
            if (fn_806D4E70()) {
                if (fn_806D4FD0() == 6) {
                    Abort();
                    return 0;
                }
                unsigned int num;
                if (!CheckRankingResult(fn_806D51D0(&num))) {
                    Abort();
                    return 0;
                }
                for (unsigned int i = 0; i < num; i++) {
                    Entry entry;
                    if (!CheckRankingResult(fn_806D4FE0(&entry, i))) {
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
    fn_806D4A90();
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
    RankingRequest request;
    request.mSize = 12;
    request.mUnk04 = 1;
    request.mNum = arg2;
    request.mUnk0C = arg3;
    bool result = CheckRankingResult(fn_806D4BE0(1, category, 2, &request));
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
    RankingRequest request;
    request.mSize = 12;
    request.mUnk04 = 1;
    request.mNum = num > 2 ? num : 2;
    request.mUnk0C = arg3;
    bool result = CheckRankingResult(fn_806D4BE0(2, category, 2, &request));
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
    RankingRequest request;
    memset(&request, 0, sizeof(request));
    request.mSize = 12 + sizeof(request.mFriends);
    request.mUnk04 = 1;
    request.mNum = num > 2 ? num : 2;
    request.mUnk0C = arg3;
    int i = lbl_8087F628->GetUserData()->fn_8050F5AC(1);
    for (int friendNum = 0; i != -1; friendNum++) {
        request.mFriends[friendNum] = lbl_8087F628->GetUserData()->fn_8050F758(i);
        i = lbl_8087F628->GetUserData()->fn_8050F668(1);
    }
    bool result = CheckRankingResult(fn_806D4BE0(3, category, 2, &request));
    if (result) {
        mState = 6;
        mTimes[2] = lbl_8087F628->GetFrame();
    } else {
        Abort();
    }
    return result;
}

inline int Ranking::Authenticate(int category, int score, const wchar_t* name, int size) {
    mUnk73C = 0;
    memset(&mUnk738, 0, sizeof(mUnk738));
    mCategory = category;
    mScore = score;
    mName = name;
    mNameSize = size;
    return fn_806D4950(&name, 1, 0, 0, &mUnk738, &mUnk73C);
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
    fn_806D4A90();
    return 1;
}

bool SessionThread::fn_8050CDD4(OSThreadFunc function, int priority) {
    mStack = atn::MemoryManager::Instance()->fn_800838B8(STACK_SIZE, 4, MEMORY_TAG_5, "", "", 0);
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
        switch (lbl_8087F628->mThread.mCommand) {
            case 1:
                lbl_8087F628->mThread.mResult = lbl_8087F628->fn_80508DA0(static_cast<Callbacks*>(lbl_8087F628->mThread.mArg));
                lbl_8087F628->mThread.mCommand = 11;
                next = true;
                break;
            case 2:
                lbl_8087F628->mThread.mResult = lbl_8087F628->fn_80509F4C();
                lbl_8087F628->mThread.mCommand = 11;
                next = true;
                break;
            case 3: {
                LoginResult* result = static_cast<LoginResult*>(lbl_8087F628->mThread.mArg);
                lbl_8087F628->fn_8050AB5C(result->mError, result->mProfile);
                lbl_8087F628->mThread.mCommand = 11;
                break;
            }
            case 7:
                lbl_8087F628->Disconnect();
                lbl_8087F628->mThread.mCommand = 11;
                next = true;
                break;
            case 5: {
                int result = fn_806B0260(lbl_8087F628->mUnk0260, 6, lbl_8087F628->mFilter, fn_8050B228, 0, fn_8050B674, 0,
                                         fn_8050B760, 0, fn_8050B780, 0, 0);
                lbl_8087F628->mUnk01F8_6 = 1;
                lbl_8087F628->mUnk01F8_7 = 0;
                lbl_8087F628->mOffline = 0;
                lbl_8087F628->mUnk01F8_15 = result;
                lbl_8087F628->mThread.mCommand = 8;
                next = true;
                break;
            }
            case 6: {
                int result;
                if (lbl_8087F628->mUnk0090 == 1) {
                    result = fn_806B0410(lbl_8087F628->mUnk0260, 6, fn_8050B228, 0, fn_8050B674, 0, fn_8050B780, 0, 0);
                } else {
                    result = fn_806B05B0(lbl_8087F628->mUnk0260, lbl_8087F628->mUnkC214, fn_8050B228, 0, fn_8050B674, 0,
                                         0, lbl_8087F628->mUnk00C1, 0);
                }
                lbl_8087F628->mUnk01F8_6 = 1;
                lbl_8087F628->mUnk01F8_7 = 0;
                lbl_8087F628->mOffline = 0;
                lbl_8087F628->mUnk01F8_15 = result;
                lbl_8087F628->mThread.mCommand = 8;
                next = true;
                break;
            }
            case 8:
                if (lbl_8087F628->mThread.mCancel == 1) {
                    lbl_8087F628->mThread.mCancel = 0;
                    lbl_8087F628->mThread.mCommand = 11;
                } else if (lbl_8087F628->IsJoined() == 1) {
                    lbl_8087F628->mThread.mCommand = 11;
                } else {
                    lbl_8087F628->mUnk00C0 = 1;
                    fn_806AFAA0();
                    lbl_8087F628->mUnk00C0 = 0;
                    OSSleepTicks(OS_USEC_TO_TICKS((s64)16666));
                }
                next = true;
                break;
            case 12:
                goto end;
            default:
                lbl_8087F628->mThread.mCancel = 0;
                lbl_8087F628->mThread.mIdle = 1;
                OSSleepThread(&lbl_8087F628->mThread.mQueue);
                lbl_8087F628->mThread.mIdle = 0;
                next = true;
                break;
        }
        if (!next) {
            OSSleepTicks(OS_MSEC_TO_TICKS((s64)100));
        }
    }

end:
    lbl_8087F628->mThread.mIdle = 1;
    return 0;
}

}  // namespace net
}  // namespace atn
