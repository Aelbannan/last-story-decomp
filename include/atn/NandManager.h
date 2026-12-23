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

    // The names of the three are from LastWorld_tools.rso, matched by their parameters.
    // Whether a request is running; the argument gets the last error.
    bool IsProcessing(int& error) const;  // 0x800A4228
    // Both start a request and return 1. The last argument is not used.
    int SaveRequest(const char* name, const signed char* buffer, int size, int offset, int& error);  // 0x800A48B8
    int LoadRequest(const char* name, signed char* buffer, int size, int offset, int& error);        // 0x800A49C4

    bool fn_800A4460() const;  // 0x800A4460: a request is running or a task of it is shown

    static NandManager* instance_;  // 0x8087EF68

    int mUnk048;                   // +0x048: 2 for a save request to a Wii of type 1, else 3
    char mName[0x100];             // +0x04C: file name of the request
    const signed char* mBuffer;    // +0x14C
    int mSize;                     // +0x150
    int mOffset;                   // +0x154
    int mUnk158;                   // +0x158: result of 0x800A4494 if the type of the console is not known
    int mProcessing;               // +0x15C: 1 while a request is running
    unsigned char mUnk160[8];      // +0x160: unknown
    int mLastError;                // +0x168
    unsigned char mUnk16C[4];      // +0x16C: unknown
    int mUnk170;                   // +0x170: 5 for a save request
    int mUnk174;                   // +0x174: the home button menu stays closed while this is positive
};

}  // namespace atn

#endif  // ATN_NANDMANAGER_H
