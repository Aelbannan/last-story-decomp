#pragma once
#ifndef ATN_LOADER_H
#define ATN_LOADER_H

#include "atn/Task.h"

namespace atn {

// File loader thread, sizeof 0x4048. Primary vtable 0x8078FB78. Only the member used so far is listed.
class Loader : public Task {
public:
    virtual ~Loader();           // slot 0 0x8046D9B0
    virtual bool Query();        // slot 1 0x8046DD5C
    virtual void LoopExecute();  // slot 2 0x8046DD60
    virtual void Draw();         // slot 3 0x8046E058

    char* ReadFile(const char* name, int* size, int arg2);  // 0x8046DC5C
    void FreeFile(void* buffer);                            // 0x8046DD20

    static Loader* sInstance;  // 0x8087F518

    unsigned char mUnk0048[0x3E94];  // +0x0048: unknown
    int mUnk3EDC;                    // +0x3EDC: set when a core file is no longer referenced
};

}  // namespace atn

#endif  // ATN_LOADER_H
