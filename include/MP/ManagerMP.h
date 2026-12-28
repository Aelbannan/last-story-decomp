#pragma once
#ifndef MP_MANAGERMP_H
#define MP_MANAGERMP_H

#include "atn/SingletonNoStatic.h"
#include "MP/PacketPackMP.h"
#include "atn/net/Manager.h"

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

    virtual ~ManagerMP() {}  // slot 0, 0x804D24B4
    virtual int VFunc01() {  // slot 1, 0x804FC294: also deletes the message object
        int result = Manager::VFunc01();
        PacketPackMP::Delete();
        return result;
    }
    // Slots 2 and 3, 0x804FC244 and 0x804FC26C.
    virtual const Player* GetPlayer(unsigned int index) const { return Manager::GetPlayer(index & 0xF); }
    virtual Player* GetPlayer(unsigned int index) { return Manager::GetPlayer(index & 0xF); }
};

}  // namespace MP

#endif  // MP_MANAGERMP_H
