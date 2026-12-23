#pragma once
#ifndef STRAPTASK_H
#define STRAPTASK_H

#include "atn/Texture.h"

// sizeof 0xB8. Creator 0x805A620C, constructor 0x805A6270, destructor 0x805A6370, vtable 0x807975B0.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class StrapTask : public atn::Task {
public:
    static StrapTask* SetTask(atn::Task* parent);  // 0x805A620C

    explicit StrapTask(atn::Task* parent);
    virtual ~StrapTask();        // slot 0, 0x805A6370
    virtual bool Query();        // slot 1, 0x805A6404
    virtual void LoopExecute();  // slot 2, 0x805A646C
    virtual void Draw();         // slot 3, 0x805A6614

    int mUnk48;                        // +0x48, 0x805A62B0
    atn::Task* mUnk4C;                 // +0x4C, 0x805A62BC
    int mUnk50;                        // +0x50, 0x805A62C0
    atn::Texture mUnk54[2];  // +0x54, array built at 0x805A62C4, 0x30-byte elements
    unsigned char mUnkB4[0x4];         // +0xB4, unknown
};

#endif  // STRAPTASK_H
