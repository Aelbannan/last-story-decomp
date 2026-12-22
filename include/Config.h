#pragma once
#ifndef CONFIG_H
#define CONFIG_H

#include "atn/Vector3.h"

// Instance pointer 0x8087F0A8 (Config::instance_ in LastWorld_tools.rso).
// Only the members that are used so far are listed.
class Config {
public:
    unsigned char mUnk000[0x524];  // +0x000, unknown
    int mUnk524;                   // +0x524, given to 0x801598B4 with mUnk528 (0x80182788)
    int mUnk528;                   // +0x528
    atn::Vector3 mUnk52C;          // +0x52C, offset of the chase direction effect from the player
    float mUnk538;                 // +0x538, its angle around the view axis
};

#endif  // CONFIG_H
