#pragma once
#ifndef GIMMICKMOTIONCOMMAND_H
#define GIMMICKMOTIONCOMMAND_H

#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/SimpleArray.h"
#include "atn/SoundHandle.h"

namespace atn {
class MindowsFolder;
}  // namespace atn

// Effects and sounds that a gimmick plays at given motion frames. sizeof 0x34.
// Constructor 0x803EF608, destructor 0x803EF64C; the element types of the arrays follow the destructor.
class GimmickMotionCommand {
public:
    struct MotcmdData;
    struct Unk20;

    GimmickMotionCommand();
    ~GimmickMotionCommand();

    void fn_803F11F8(atn::MindowsFolder* folder);   // 0x803F11F8, adds debug-menu entries

    atn::SimpleArray<MotcmdData> mCommands;         // +0x00
    atn::SimpleArray<atn::EffFile> mEffs;           // +0x08
    atn::SimpleArray<atn::EfpFile> mEfps;           // +0x10
    atn::SimpleArray<atn::SoundHandle> mSounds;     // +0x18
    atn::SimpleArray<Unk20> mUnk20;                 // +0x20
    int mUnk28;                                     // +0x28, -1
    int mUnk2C;                                     // +0x2C, 1
    int mUnk30;                                     // +0x30, 1
};

#endif  // GIMMICKMOTIONCOMMAND_H
