#pragma once
#ifndef ATN_NANDMANAGER_H
#define ATN_NANDMANAGER_H

#include "atn/Task.h"

namespace atn {

// Save data access, sizeof 0x82E0. Primary vtable 0x80778AA4. Only the member used so far is listed.
class NandManager : public Task {
public:
    virtual ~NandManager();      // slot 0 0x800A54B0
    virtual bool Query();        // slot 1 0x800A2D60
    virtual void LoopExecute();  // slot 2 0x800A2DE0
    virtual void Draw();         // slot 3 0x80043128

    // Whether a request is running (+0x15C); the argument gets the result code (+0x168). The name is unknown.
    int fn_800A4228(int* result);  // 0x800A4228

    static NandManager* instance_;  // 0x8087EF68

    unsigned char mUnk048[0x12C];  // +0x048: unknown
    int mUnk174;                   // +0x174: the home button menu stays closed while this is positive
};

}  // namespace atn

#endif  // ATN_NANDMANAGER_H
