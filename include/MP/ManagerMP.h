#pragma once
#ifndef MP_MANAGERMP_H
#define MP_MANAGERMP_H

#include "atn/SingletonNoStatic.h"
#include "atn/net/Manager.h"

extern "C" unsigned char fn_806B0E30();  // 0xFF while not connected
extern "C" unsigned char fn_806B1250();  // 0xFF while not connected
extern "C" int fn_806A8E40();            // -1 while not connected
extern "C" int fn_806B0DE0();
extern "C" int fn_806A8E70();
extern "C" int fn_8050BA6C(unsigned char** ids);  // numbers of the connected consoles, returns how many

namespace MP {

// Multiplayer manager, allocated in 0x804D0328, sizeof 0xC220. Vtable 0x807916A0. The names of the inline methods
// are descriptive.
class ManagerMP : public atn::net::Manager, public atn::SingletonNoStatic<ManagerMP> {
public:
    virtual ~ManagerMP();                    // slot 0, 0x804D24B4
    virtual int VFunc01();                   // slot 1, 0x804FC294: also deletes the PacketPackMP 0x8087F61C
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

    // Number of connected consoles.
    int GetMemberNum() const {
        if (mUnkC215 == 0) {
            return mOffline ? 1 : fn_806B0DE0();
        }
        return mOffline ? 1 : fn_806A8E70();
    }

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
    int GetUnk25C() const { return mUnk0250[3]; }
    unsigned char GetUnkC215() const { return mUnkC215; }
};

}  // namespace MP

extern "C" MP::ManagerMP* lbl_8087F628;
extern "C" MP::ManagerMP* fn_804D1698();  // returns it

#endif  // MP_MANAGERMP_H
