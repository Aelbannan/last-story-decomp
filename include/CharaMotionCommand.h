#pragma once
#ifndef CHARAMOTIONCOMMAND_H
#define CHARAMOTIONCOMMAND_H

#include "atn/LH_MotionCommandData.h"
#include "atn/Matrix3x4.h"
#include "atn/SoundHandle.h"

class CharaTask;

// Effects and sounds that a character plays at given motion frames. sizeof 0x34, constructor 0x80120F5C, destructor 0x80121048, LoadRequest 0x801210B4.
class CharaMotionCommand {
public:
    CharaMotionCommand();
    ~CharaMotionCommand();

    void LoadRequest(const char* name);  // 0x801210B4
    int GetUnk04() const { return mUnk04; }
    bool GetUnk10() const { return mUnk10; }  // inlined in 0x8000F1EC
    int IsLoading();                     // 0x801210C4
    void fn_80121114(CharaTask* owner);  // 0x80121114, stores mUnk00
    void fn_8012111C();                  // 0x8012111C, runs the commands of the current frame
    void fn_80121E14(int atOnce);        // 0x80121E14, stops the looped effect and the sound

private:
    // 0x8012133C: result 1 if something was played; found is set if the file has commands for the motion.
    int fn_8012133C(const atn::MotionCommandData* data, int* found);

public:
    CharaTask* mUnk00;                  // +0x00
    int mUnk04;                         // +0x04, last motion; never written by the constructor
    int mUnk08;                         // +0x08, motion set with the largest weight; never written by the constructor
    int mUnk0C;                         // +0x0C
    bool mUnk10;                        // +0x10, initially 1; 0 stops everything
    bool mUnk11;                        // +0x11, initially 1; 0 switches the sounds off
    unsigned char mUnk12;               // +0x12, initially 1; has the present motion commands
    atn::LH_MotionCommandData mUnk14;   // +0x14
    const atn::MotionCommandData* mUnk20;  // +0x20, 0 until the file has been loaded
    const atn::EfpFile* mUnk24;         // +0x24, looped effect
    atn::SoundHandle mUnk28;            // +0x28, looped sound
    const atn::Matrix3x4* mUnk2C;       // +0x2C, node that mUnk28 follows, or 0
    unsigned int mUnk30;                // +0x30, CRC of the last motion file
};

#endif  // CHARAMOTIONCOMMAND_H
