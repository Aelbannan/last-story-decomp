#pragma once
#ifndef MP_MANAGERMP_H
#define MP_MANAGERMP_H

#include "atn/SingletonNoStatic.h"
#include "MP/PacketPackMP.h"
#include "atn/net/Manager.h"

extern "C" unsigned char fn_806B0E30();  // 0xFF while not connected
extern "C" unsigned char fn_806B1250();  // 0xFF while not connected
extern "C" int fn_806A8E40();            // -1 while not connected
extern "C" float fn_8050E7E0(const atn::net::Manager::Profiler* profiler, float value, int);
extern "C" int fn_806B0DE0();
extern "C" int fn_806A8E70();
extern "C" int fn_8050BA6C(const unsigned char** ids);  // numbers of the connected consoles, returns how many

extern MP::PacketPackMP* lbl_8087F61C;

namespace MP {

// Multiplayer manager, allocated in 0x804D0328, sizeof 0xC220. Vtable 0x807916A0. The names of the inline methods
// are descriptive.
class ManagerMP : public atn::net::Manager, public atn::SingletonNoStatic<ManagerMP> {
public:
    virtual ~ManagerMP() {}  // slot 0, 0x804D24B4
    virtual int VFunc01() {  // slot 1, 0x804FC294: also deletes the message object
        int result = Manager::VFunc01();
        if (lbl_8087F61C != 0) {
            delete lbl_8087F61C;
            lbl_8087F61C = 0;
        }
        return result;
    }
    // Slots 2 and 3, 0x804FC244 and 0x804FC26C.
    virtual Player* GetPlayer(unsigned int index) { return Manager::GetPlayer(index & 0xF); }
    virtual const Player* GetPlayer(unsigned int index) const { return Manager::GetPlayer(index & 0xF); }

    // Number of this console in the session.
    unsigned char GetMyId() const {
        if (mUnkC215 == 0) {
            return mOffline ? 0 : fn_806B0E30();
        }
        return mOffline ? 0 : fn_806A8E40();
    }

    // Number of the console that runs the shared objects.
    unsigned char GetHostId() const {
        if (mUnkC215 == 0) {
            return mOffline ? 0 : fn_806B1250();
        }
        return 0;
    }

    int IsHost(unsigned char id) const { return id == GetHostId(); }  // 0x804D627C

    // Number of connected consoles, 0x804D6304.
    int GetMemberNum() const {
        if (mUnkC215 == 0) {
            return mOffline ? 1 : fn_806B0DE0();
        }
        return mOffline ? 1 : fn_806A8E70();
    }

    int IsConnected() const { return mUnk00C8 >= 8; }           // 0x804D5F80
    int GetUnkBEC4() const { return mUnkBEC4; }                  // the last error
    int GetUnkBE80() const { return mUnkBE80; }                  // number of errors
    int GetUnkBECC() const { return mUnkBECC; }                  // 0x804D5FE4
    // Rates in bytes for the debug text, inlined in 0x804F8468.
    float GetUpRate() const { return fn_8050E7E0(&mProfiler, mProfiler.mUp, 3); }
    float GetUpRateMax() const { return fn_8050E7E0(&mProfiler, mProfiler.mUpMax, 3); }
    float GetDownRate() const { return fn_8050E7E0(&mProfiler, mProfiler.mDown, 3); }
    float GetDownRateMax() const { return fn_8050E7E0(&mProfiler, mProfiler.mDownMax, 3); }
    int IsDebugConnection() const { return mUnk01F8_13; }        // inlined in 0x804F7F58
    void ClearUnkBE80() { mUnkBE80 = 0; }                        // 0x804D5FF0
    void SetUnkC(int a) { mUnk000C = a; }                        // 0x804D6164
    int GetUnkC0() const { return mUnk00C0[0]; }       // 0x804D6224
    int GetUnk264() const { return mUnk0250[5]; }                // 0x804D6204
    bool fn_804D6360() const { return false; }                   // 0x804D6360
    bool fn_804D616C() const { return mUnk01F8_6 == 1 && mUnk01F8_7 == 1; }  // 0x804D616C
    int GetUnkC8() const { return mUnk00C8; }      // 0x804D5F9C
    int GetUnk25C() const { return mUnk0250[3]; }  // 0x804D6214
    // Conditions of the search for other players, inlined in 0x804DB478.
    void ClearKeys() {
        for (int i = 0; i < 8; i++) {
            mUnk00D8[i].mUnk0C = 0;
        }
    }
    void SetKey(int index, const char* name, int value, int a) { mUnk00D8[index] = UnkD8(name, value, a); }
    void SetUnk25C(int value) { mUnk0250[3] = value; }
    void SetUnk264(int value) { mUnk0250[5] = value; }
    void SetUnkC215(bool value) { mUnkC215 = value; }
    void SetUnkC218(int value) { mUnkC218 = value; }
    const UnkD8& GetKey(int index) const { return mUnk00D8[index]; }  // inlined in 0x804EDB10
    void SetUnk4(int a) {  // inlined in 0x804EDCD0
        mUnk0008++;
        mUnk0004 = a;
    }
    int* GetTimer(int index) { return &mUnk0250[index]; }  // "Profiler timer", "Host update timer", "Host ping timer"
    NetThread* GetNetThread() { return &mNetThread; }  // 0x804D16E8
    UserData* GetUserData() { return &mUserData; }
    const Player& GetPlayerData(int index) const { return mPlayers[index]; }
    unsigned char GetUnkC215() const { return mUnkC215; }
    int fn_804D634C() const { return mUnkC215; }  // 0x804D634C, the same as int
    int GetUnkC218() const { return mUnkC218; }
    bool IsOnline() const { return mUnk0090; }

    // Number of a connected console, 0xFF if there is none.
    unsigned char GetMemberId(int index) const {
        if (mOffline) {
            return 0;
        }
        const unsigned char* ids;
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
        const unsigned char* ids;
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

extern "C" MP::ManagerMP* lbl_8087F628;

#endif  // MP_MANAGERMP_H
