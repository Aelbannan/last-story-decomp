#pragma once
#ifndef ATN_KEYBOARD_H
#define ATN_KEYBOARD_H

namespace atn {

// Keyboard of the debug menus. The class name and the method name are descriptive, not recovered; only the members used
// so far are listed.
class Keyboard {
public:
    // Reports of the keys, in the layout that 0x8007708C reads.
    struct KeyTable {
        unsigned char mUnk00[0x68];  // +0x00
    };

    // Is the key in the table of +0x34. Inlined in 0x802FD328.
    bool IsTrigger(unsigned short code);

    unsigned char mUnk000[0x34];  // +0x000: unknown
    KeyTable mUnk034;             // +0x034
    KeyTable mUnk09C;             // +0x09C, read by the debug menu (0x80085E2C)
    unsigned char mUnk104[0xC8C];  // +0x104: unknown
    int mUnkD90;                  // +0xD90, is a keyboard connected (inferred: every key test reads it first)
};

}  // namespace atn

extern atn::Keyboard* lbl_8087EEF0;  // the original name is unknown
extern "C" int fn_8007708C(atn::Keyboard* keyboard, const atn::Keyboard::KeyTable* table, unsigned short code);

inline bool atn::Keyboard::IsTrigger(unsigned short code) {
    bool result = false;
    if (mUnkD90 != 0 && fn_8007708C(this, &mUnk034, code)) {
        result = true;
    }
    return result;
}

#endif  // ATN_KEYBOARD_H
