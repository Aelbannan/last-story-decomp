#ifndef GAMELOADBACKGROUND_H
#define GAMELOADBACKGROUND_H

#include "atn/Task.h"

class GameLoadBackground : public atn::Task {
public:
    virtual ~GameLoadBackground();
    virtual void LoopExecute();

    void Start(const char* name, signed char* buffer, unsigned int size, int a);

private:
    char mName[0x100];          // +0x48
    unsigned int mUnk148;       // +0x148
    unsigned int mSize;         // +0x14C
    unsigned int mUnk150;       // +0x150
    unsigned char mUnk154;      // +0x154
    unsigned char mPad155[3];   // +0x155
    signed char* mBuffer;       // +0x158
};

#endif  // GAMELOADBACKGROUND_H
