#pragma once
#ifndef MP_MANAGERMP_H
#define MP_MANAGERMP_H

extern "C" unsigned char fn_806B0E30();  // 0xFF while not connected
extern "C" unsigned char fn_806B1250();  // 0xFF while not connected
extern "C" int fn_806A8E40();            // -1 while not connected

namespace MP {

// Multiplayer manager, allocated in 0x804D0328, sizeof 0xC220. Vtable 0x807916A8 (4 slots).
// The base class atn::SingletonNoStatic<MP::ManagerMP> is not written out. The method names are descriptive.
class ManagerMP {
public:
    virtual ~ManagerMP();     // slot 0 0x804D24B4
    virtual void VFunc01();   // slot 1 0x804FC294
    virtual void VFunc02();   // slot 2 0x804FC244
    virtual void VFunc03();   // slot 3 0x804FC26C

    // Number of this console in the session.
    unsigned char GetMyId() const {
        if (mUnkC215 == 0) {
            return mUnk1F8_12 ? 0 : fn_806B0E30();
        }
        return mUnk1F8_12 ? 0 : fn_806A8E40();
    }

    // Number of the console that runs the shared objects.
    unsigned char GetHostId() const {
        if (mUnkC215 == 0) {
            return mUnk1F8_12 ? 0 : fn_806B1250();
        }
        return 0;
    }

    unsigned char mUnk004[0x1F4];      // +0x00004
    unsigned int mUnk1F8_0 : 12;       // +0x001F8
    unsigned int mUnk1F8_12 : 1;
    unsigned int mUnk1F8_13 : 19;
    unsigned char mUnk1FC[0xC019];   // +0x001FC
    unsigned char mUnkC215;           // +0xC215
};

}  // namespace MP

extern "C" MP::ManagerMP* lbl_8087F628;
extern "C" MP::ManagerMP* fn_804D1698();  // returns it

#endif  // MP_MANAGERMP_H
