#pragma once
#ifndef CONFIG_H
#define CONFIG_H

#include "atn/Vector3.h"

// Object inside Config that 0x8012476C, 0x801231D0 and 0x80124C6C read the controller from.
// Name and size are unknown.
struct ConfigKeyInput {
    int mUnk00;  // +0x00
};

// Game settings and debug switches. sizeof 0x1144. The layout is only partly known.
class Config {
public:
    unsigned char mUnk000[0x18];   // +0x000
    int mUnk018;                   // +0x018, gimmicks draw their models while it is set
    unsigned char mUnk01C[0x14];   // +0x01C
    int mUnk030;                   // +0x030, frame rate: times in seconds are multiplied by it
    unsigned char mUnk034[0x40];   // +0x034
    int mUnk074;                   // +0x074, gimmicks print their debug name while it is set
    unsigned char mUnk078[0xFC];   // +0x078
    int mUnk174;                   // +0x174, 0x805602B0 changes a volume while it is 3 or more
    unsigned char mUnk178[0x1C];   // +0x178
    int mUnk194;                   // +0x194
    unsigned char mUnk198[0x1C];   // +0x198
    char mUnk1B4[4];               // +0x1B4, sequence unit name (real length unknown)
    unsigned char mUnk1B8[0x2D4];  // +0x1B8
    ConfigKeyInput mUnk48C;        // +0x48C
    unsigned char mUnk490[0x94];   // +0x490
    int mUnk524;                   // +0x524, given to 0x801598B4 with mUnk528 (0x80182788)
    int mUnk528;                   // +0x528
    atn::Vector3 mUnk52C;          // +0x52C, offset of the chase direction effect from the player
    float mUnk538;                 // +0x538, its angle around the view axis

    static Config* instance_;  // 0x8087F0A8, name from LastWorld_tools.rso
};

#endif  // CONFIG_H
