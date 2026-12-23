#pragma once
#ifndef GAMEOVERTASK_H
#define GAMEOVERTASK_H

#include "atn/EfpFile.h"
#include "atn/Task.h"

class GameLoadTask;

namespace atn {
class D2A_Task;
class FadeColor;
}  // namespace atn

// sizeof 0x298. Creator 0x80376B68, constructor 0x80376BE8, destructor 0x80376D40, vtable 0x8078A4B8.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class GameOverTask : public atn::Task {
public:
    GameOverTask(atn::Task* parent, int arg1);
    virtual ~GameOverTask();     // slot 0, 0x80376D40
    virtual bool Query();        // slot 1, 0x80376DD8
    virtual void LoopExecute();  // slot 2, 0x803775DC
    virtual void Draw();         // slot 3, 0x803780F8

    atn::D2A_Task* mUnk48;        // +0x48, /data/d2anime/ui_gameover.d2a
    atn::D2A_Task* mUnk4C;        // +0x4C, /data/d2anime/camp_cursor.d2a
    atn::D2A_Task* mUnk50;        // +0x50, /data/d2anime/ui_demo_end.d2a
    atn::EfpFile mUnk54;          // +0x54, constructed at 0x80376C24
    unsigned char mUnk60[0x4];    // +0x60, unknown
    GameLoadTask* mUnk64;         // +0x64, 0x80376C28
    int mUnk68;                   // +0x68, 0x80376C38
    int mUnk6C;                   // +0x6C, 0x80376C3C
    atn::D2A_Task* mUnk70;        // +0x70, 0x80376C40
    int mUnk74;                   // +0x74, 0x80377844
    int mUnk78;                   // +0x78, 0x80376C44
    int mUnk7C;                   // +0x7C, 0x80376C48
    int mUnk80[5];                // +0x80, indexed at 0x8037730C; length up to the next known member
    unsigned char mUnk94[0x1F4];  // +0x94, an atn::Camera (0x1F4 bytes, set up like the one of 0x8004B290 at 0x803781A0)
    int mUnk288;                  // +0x288, 0x80376C54
    atn::FadeColor* mUnk28C;      // +0x28C, 0x80376C60
    unsigned char mUnk290[0x8];   // +0x290, unknown
};

#endif  // GAMEOVERTASK_H
