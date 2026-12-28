#pragma once
#ifndef GAMEOVERTASK_H
#define GAMEOVERTASK_H

#include "atn/Camera.h"
#include "atn/EfpFile.h"
#include "atn/Task.h"
#include "atn/static_vector.h"

class GameLoadTask;

namespace atn {
class D2A_Task;
class FadeColor;
}  // namespace atn

// sizeof 0x298. Creator 0x80376B68, constructor 0x80376BE8, destructor 0x80376D40, vtable 0x8078A4B8.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class GameOverTask : public atn::Task {
public:
    static GameOverTask* fn_80376B68(atn::Task* parent, int arg1);  // 0x80376B68

    GameOverTask(atn::Task* parent, int arg1);
    virtual ~GameOverTask();     // slot 0, 0x80376D40
    virtual bool Query();        // slot 1, 0x80376DD8
    virtual void LoopExecute();  // slot 2, 0x803775DC
    virtual void Draw();         // slot 3, 0x803780F8

    void fn_80377298();  // 0x80377298
    void SetState(int state);

    atn::D2A_Task* mUnk48;                // +0x48, /data/d2anime/ui_gameover.d2a
    atn::D2A_Task* mUnk4C;                // +0x4C, /data/d2anime/camp_cursor.d2a
    atn::D2A_Task* mUnk50;                // +0x50, /data/d2anime/ui_demo_end.d2a
    atn::EfpFile mUnk54;                  // +0x54, constructed at 0x80376C24
    unsigned char mUnk60[0x4];            // +0x60, unknown
    GameLoadTask* mUnk64;                 // +0x64, 0x80376C28
    int mUnk68;                           // +0x68, 0x80376C38
    int mUnk6C;                           // +0x6C, 0x80376C3C
    int mUnk70;                           // +0x70, 0x80376C40
    int mUnk74;                           // +0x74, 0x80377844
    int mUnk78;                           // +0x78, 0x80376C44
    atn::static_vector<int, 5> mUnk7C;    // +0x7C, cleared at 0x803772BC, pushed in 0x80377298
    atn::Camera mUnk94;                   // +0x94, constructed at 0x80376C4C, destroyed at 0x80376D78
    int mUnk288;                          // +0x288, 0x80376C54
    atn::FadeColor* mUnk28C;              // +0x28C, 0x80376C60
    unsigned char mUnk290[0x8];           // +0x290, unknown
};

extern GameOverTask* gGameOverTask;

#endif  // GAMEOVERTASK_H
