#pragma once
#ifndef TOWNTPCLOADER_H
#define TOWNTPCLOADER_H

#include "atn/Task.h"
#include "atn/static_vector.h"

class CharaTask;

// sizeof 0x160. Creator 0x805B9B0C with the constructor inlined in it, destructor 0x805B9E74, vtable 0x80797928.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class TownTpcLoader : public atn::Task {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk158;

    TownTpcLoader(atn::Task* parent, int arg1, int arg2, Unk158* arg3);
    virtual ~TownTpcLoader();  // slot 0, 0x805B9E74
    virtual bool Query();      // slot 1, 0x805B9BA8

    atn::static_vector<CharaTask*, 64> mUnk48;  // +0x48, count and items, 0x805B9B74; capacity up to the next known member
    int mUnk14C;                                // +0x14C, 0x805B9B78
    int mUnk150;                                // +0x150, 0x805B9B7C
    int mUnk154;                                // +0x154, 0x805B9B80
    Unk158* mUnk158;                            // +0x158, 0x805B9B84
    unsigned char mUnk15C[0x4];                 // +0x15C, unknown
};

#endif  // TOWNTPCLOADER_H
