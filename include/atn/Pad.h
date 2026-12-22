#pragma once
#ifndef ATN_PAD_H
#define ATN_PAD_H

namespace atn {

// Menu input of the four controllers, sizeof 1. The state itself is in atn::WiiPad.
// The type and method names are in LastWorld_tools.rso. The enumerators are not: they are named by value.
class Pad {
public:
    enum Port { PORT_0, PORT_1, PORT_2, PORT_3 };

    enum Key {
        KEY_0 = 0,    // up, like KEY_26 (menu cursor in MP::D2AMpMenuSetRule)
        KEY_1 = 1,    // down, like KEY_25
        KEY_2 = 2,    // like KEY_23
        KEY_3 = 3,    // like KEY_24
        KEY_4 = 4,    // decide
        KEY_5 = 5,    // cancel
        KEY_6 = 6,
        KEY_12 = 12,
        KEY_17 = 17,  // home button
        KEY_23 = 23,
        KEY_24 = 24,
        KEY_25 = 25,
        KEY_26 = 26
    };

    int Press(Port port, Key key) const;   // 0x800A555C, down since this frame
    int Repeat(Port port, Key key) const;  // 0x800A55AC, down since this frame or repeating
    int On(Port port, Key key) const;      // 0x800A55D4, held

    static Pad* instance_;  // 0x8087EF70
};

}  // namespace atn

#endif  // ATN_PAD_H
