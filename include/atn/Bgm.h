#pragma once
#ifndef ATN_BGM_H
#define ATN_BGM_H

#include "atn/SoundHandle.h"

namespace atn {

// Loader and player of a music stream. The class name is in LastWorld_tools.rso (atn::Bgm::LoadStep);
// that it is this type is inferred from its state and SoundHandle.
struct Bgm {
    int mUnk00;          // +0x00
    int mUnk04;          // +0x04: 1 while the stream is being prepared (0x8004B0E4)
    SoundCore* mUnk08;   // +0x08: an atn::SoundHandle; its header has no accessor for the pointer yet
    int mUnk0C;          // +0x0C
    int mUnk10;          // +0x10
    int mUnk14;          // +0x14
};

}  // namespace atn

#endif  // ATN_BGM_H
