#pragma once
#ifndef GAMEVOICE_H
#define GAMEVOICE_H

#include "atn/Task.h"

// Character voices, sizeof 0x1F98. Primary vtable 0x8078C698. No member is known yet.
class GameVoice : public atn::Task {
public:
    virtual ~GameVoice();        // slot 0 0x803E8948
    virtual bool Query();        // slot 1 0x803E8A24
    virtual void LoopExecute();  // slot 2 0x803E8A50
    virtual void Draw();         // slot 3 0x80043128

    static GameVoice* instance_;  // 0x8087F498
};

#endif  // GAMEVOICE_H
