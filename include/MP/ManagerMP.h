#pragma once
#ifndef MP_MANAGERMP_H
#define MP_MANAGERMP_H

#include "atn/SingletonNoStatic.h"
#include "MP/PacketPackMP.h"
#include "atn/net/Manager.h"

namespace MP {
class ManagerMP;
}

extern "C" MP::ManagerMP* lbl_8087F628;
extern MP::PacketPackMP* lbl_8087F62C;
extern int lbl_8087F630;  // number of players of a LAN match

// Callbacks of the network thread in MP/Manager2.cpp, also used by the menus.
int fn_804F7EF4(atn::net::UserData* list, int size);  // writes the user data to the file
int fn_804F7F1C();                                    // is something being loaded or saved

// Condition of every search, in MP/Manager2.cpp: "lw_debug" and 1.
extern char lbl_80791B00[];
extern int lbl_8087E160;

namespace MP {

// Multiplayer manager, allocated in 0x804D0328, sizeof 0xC220. Vtable 0x807916A0.
class ManagerMP : public atn::net::Manager, public atn::SingletonNoStatic<ManagerMP> {
public:
    static ManagerMP* instance_;                           // 0x8087F618
    static ManagerMP* Instance() { return lbl_8087F628; }  // 0x804D1698
    // 0x804AE3BC. Called through Instance(), that is why it is never inlined: where a caller is over the limit of the
    // compiler both calls are left (0x804D27A8, 0x804D4228).
    static atn::net::PacketPack* GetPacketPack() { return lbl_8087F62C; }

    virtual ~ManagerMP() {}  // slot 0, 0x804D24B4
    virtual int VFunc01() {  // slot 1, 0x804FC294: also deletes the message object
        int result = Manager::VFunc01();
        PacketPackMP::Delete();
        return result;
    }
    // Slots 2 and 3, 0x804FC244 and 0x804FC26C.
    virtual const Player* GetPlayer(unsigned int index) const { return Manager::GetPlayer(index & 0xF); }
    virtual Player* GetPlayer(unsigned int index) { return Manager::GetPlayer(index & 0xF); }

    int IsHost(unsigned char id) const { return id == GetHostId(); }  // 0x804D627C

    // Number of connected consoles, 0x804D6304.
    int GetMemberNum() const {
        if (mUnkC215 == 0) {
            return mOffline ? 1 : fn_806B0DE0();
        }
        return mOffline ? 1 : fn_806A8E70();
    }

    int IsConnected() const { return mState >= STATE_REGISTERED; }  // 0x804D5F80
    int GetUnkBEC4() const { return mUnkBEC4; }                  // the last error
    int GetUnkBE80() const { return mErrors.size(); }            // number of errors
    int GetUnkBECC() const { return mUnkBECC; }                  // 0x804D5FE4
    // Rates in bytes for the debug text, inlined in 0x804F8468.
    float GetUpRate() const { return mProfiler.fn_8050E7E0(mProfiler.mSent.mLast, 3); }
    float GetUpRateMax() const { return mProfiler.fn_8050E7E0(mProfiler.mSent.mMax, 3); }
    float GetDownRate() const { return mProfiler.fn_8050E7E0(mProfiler.mReceived.mLast, 3); }
    float GetDownRateMax() const { return mProfiler.fn_8050E7E0(mProfiler.mReceived.mMax, 3); }
    int IsDebugConnection() const { return mUnk01F8_13; }        // inlined in 0x804F7F58
    void ClearUnkBE80() { mErrors.clear(); }                     // 0x804D5FF0
    void SetUnkC(int a) { mUnk000C = a; }                        // 0x804D6164
    int GetUnkC0() const { return mUnk00C0; }          // 0x804D6224
    int GetUnk264() const { return mUnk0264; }                   // 0x804D6204
    unsigned char GetByteC0() const { return mUnk00C0; }         // inlined in 0x804B2C20, the same as a byte
    // Mode of the session, sent with it. Inlined in 0x804B274C; the names are descriptive.
    unsigned char* GetSessionMode() { return mUnk00C1; }
    void SetSessionMode(const unsigned char* mode) { memcpy(mUnk00C1, mode, 4); }
    int GetUnkE38() const { return mProfile; }                   // inlined in 0x804B3EFC
    bool fn_804D6360() const { return false; }                   // 0x804D6360
    bool fn_804D616C() const { return mUnk01F8_6 == 1 && mUnk01F8_7 == 1; }  // 0x804D616C
    int GetUnkC8() const { return mState; }        // 0x804D5F9C
    int GetUnk25C() const { return mUnk025C; }  // 0x804D6214
    // Conditions of the search for other players, inlined in 0x804DB478.
    void ClearKeys() {
        for (int i = 0; i < 8; i++) {
            mUnk00D8[i].mType = 0;
        }
    }
    void SetKey(int index, const char* name, int value, int a) { mUnk00D8[index] = UnkD8(name, value, a); }
    void SetUnk25C(int value) { mUnk025C = value; }
    void SetUnk264(int value) { mUnk0264 = value; }
    void SetInternet(int internet) { mUnkC215 = internet == 0; }
    void SetUnkC218(int value) { mUnkC218 = value; }
    const UnkD8& GetKey(int index) const { return mUnk00D8[index]; }  // inlined in 0x804EDB10
    void SetUnk4(int a) {  // inlined in 0x804EDCD0
        mUnk0008++;
        mUnk0004 = a;
    }
    int* GetProfilerTimer() { return &mProfilerTimer; }
    unsigned int* GetHostUpdateTimer() { return &mHostUpdateTimer; }
    unsigned int* GetHostPingTimer() { return &mHostPingTimer; }
    atn::net::SessionThread* GetNetThread() { return &mThread; }  // 0x804D16E8
    atn::net::UserData* GetUserData() { return &mUserData; }
    const Player& GetPlayerData(int index) const { return mPlayers[index]; }
    bool GetUnkC215() const { return mUnkC215; }
    int fn_804D634C() const { return mUnkC215; }  // 0x804D634C, the same as int
    int GetUnkC218() const { return mUnkC218; }
    bool IsOnline() const { return mUnk0090; }
    void SetOnline(bool online) { mUnk0090 = online; }  // inlined in 0x804BA970, the name is descriptive
    void SetUnkC214(int friendNo) { mUnkC214 = friendNo; }  // inlined in 0x804BA970: the friend whose room is entered

    // Number of a connected console, 0xFF if there is none.
    unsigned char GetMemberId(int index) const {
        if (mOffline) {
            return 0;
        }
        unsigned char* ids;
        if (fn_8050BA6C(&ids) > index) {
            return ids[index];
        }
        return 0xFF;
    }

    // Position of a console among the connected ones, -1 if it is not connected.
    int GetMemberIndex(unsigned char id) const {
        if (mOffline) {
            return 0;
        }
        unsigned char* ids;
        int count = fn_8050BA6C(&ids);
        for (int i = 0; i < count; i++) {
            if (id == ids[i]) {
                return i;
            }
        }
        return -1;
    }

    bool IsOffline() const { return mOffline; }
};

}  // namespace MP

#endif  // MP_MANAGERMP_H
