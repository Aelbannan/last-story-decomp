#pragma once
#ifndef ATN_UNK8087EEA8_H
#define ATN_UNK8087EEA8_H

namespace atn {

// An input device with a pointer to its only object at 0x8087EEA8; the name is unknown. 0x804D0140 asks it for a button
// like the function before it asks the Keyboard for a key.
class Unk8087EEA8 {
public:
    bool fn_8005C220(int port, int button) const;  // 0x8005C220: is the button held

    int mUnk00[2];             // +0x00
    unsigned int mButtons[4];  // +0x08, one bit per button; the number of ports is unknown
};

}  // namespace atn

extern atn::Unk8087EEA8* lbl_8087EEA8;

#endif  // ATN_UNK8087EEA8_H
