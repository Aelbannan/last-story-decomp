#pragma once
#ifndef GIMMICKSTATECOMMAND_H
#define GIMMICKSTATECOMMAND_H

#include "atn/Task.h"
#include "atn/static_vector.h"

class GimmickCommon;

// Child task that runs the commands attached to a gimmick's state. sizeof 0x160 (allocation in 0x803F1310,
// which inlines the constructor). Vtable 0x8078CB48, destructor 0x803F1474.
class GimmickStateCommand : public atn::Task {
public:
    virtual ~GimmickStateCommand();  // 0x803F1474
    virtual void LoopExecute();      // 0x803F1508

    // sizeof 0x10, constructor 0x803F13D4, destructor 0x803F1418.
    struct Command {
        Command();
        ~Command();

        int mUnk00[4];  // +0x00, unknown
    };

    GimmickCommon* mGimmick;  // +0x48
    int mUnk4C;               // +0x4C
    int mUnk50;               // +0x50, 1
    int mUnk54;               // +0x54, 1
    int mUnk58;               // +0x58, set to 1 when the state of the gimmick is forced
    atn::static_vector<Command, 16> mCommands;  // +0x5C
};

#endif  // GIMMICKSTATECOMMAND_H
