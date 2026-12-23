#pragma once
#ifndef LOADSETABLETASK_H
#define LOADSETABLETASK_H

#include "atn/LH_Binary.h"
#include "atn/Task.h"

// sizeof 0x68. Creator 0x803EEB78, constructor 0x803EEC64, destructor 0x803EF4DC, vtable 0x8078CA78.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class LoadSeTableTask : public atn::Task {
public:
    // The second argument is a callback that is copied to +0x50; its type is unknown.
    virtual ~LoadSeTableTask();  // slot 0, 0x803EF4DC
    virtual bool Query();        // slot 1, 0x803EEEDC

    atn::LH_Binary mUnk48;     // +0x48, constructed at 0x803EECA4
    unsigned char mUnk50[20];  // +0x50, callback copied from the constructor argument (0x803EECDC)
    int mUnk64;                // +0x64, 0x803EECEC
};

#endif  // LOADSETABLETASK_H
