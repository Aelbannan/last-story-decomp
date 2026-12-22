#pragma once
#ifndef GAMEMESSAGEWINDOW_H
#define GAMEMESSAGEWINDOW_H

#include "atn/Task.h"

class GameMessageWindowOwner;

// Task that holds the parameters of the message window owned by
// GameMessageWindow. Only the fields touched here are recovered.
class GameMessageWindowTask : public atn::Task {
    friend class GameMessageWindow;

public:
    GameMessageWindowOwner* mOwner;  // +0x48
    unsigned int mUnk4C;  // +0x4C
    float mUnk50;   // +0x50
    float mUnk54;   // +0x54
    int mUnk58;     // +0x58
};

// vtable: 0x8078B4A0 (5 slots: ~GameMessageWindow, Query, LoopExecute,
// inherited atn::Task::Draw and atn::Task::DeleteCallBack)
// Choice of one of several answers. The name is not known.
struct GameMessageChoice {
    unsigned char mUnk00[0x78];  // +0x00
    int mUnk78;                  // +0x78: state, 3 once an answer is chosen
    int mUnk7C;                  // +0x7C: number of the answer
};

class GameMessageWindow : public atn::Task {
public:
    virtual ~GameMessageWindow();
    virtual bool Query();
    virtual void LoopExecute();

    bool IsOpen() const { return mState == 2 || mState == 4; }
    GameMessageChoice* GetChoice() const { return mChoice; }

private:
    GameMessageWindowTask* mMsg;  // +0x48
    unsigned int mUnk4C;          // +0x4C
    int mState;                   // +0x50
    GameMessageChoice* mChoice;   // +0x54
    int mCounter;                 // +0x58
};

#endif  // GAMEMESSAGEWINDOW_H
