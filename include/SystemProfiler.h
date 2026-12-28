#pragma once
#ifndef SYSTEMPROFILER_H
#define SYSTEMPROFILER_H

#include <revolution/os/OSTime.h>

// Times of the parts of a frame and the used memory, sizeof 0x98. Created by 0x8047A4C8, the parts are measured by main
// and GameTask. The type name is descriptive.
class SystemProfiler {
public:
    // One part, sizeof 0x18.
    struct Record {
        Record() {
            mStart = mEnd = 0;
            mTime = 0;
        }
        // Inlined in main (0x80479C04) and 0x80366E54, the names are descriptive.
        void Start() { mStart = OSGetTime(); }
        void End() {
            mEnd = OSGetTime();
            s64 time = mEnd - mStart;
            mTime = time;
        }
        double GetMicroSeconds() const { return OS_TICKS_TO_USEC(static_cast<u32>(mTime)); }

        s64 mStart;  // +0x00
        s64 mEnd;    // +0x08
        s64 mTime;   // +0x10
    };

    SystemProfiler();           // 0x805A6B58
    // The start of the game, inlined in 0x80366E54 and GameTask::LoopExecute; the names are descriptive.
    void StartLoad() { mUnk60.Start(); }
    void EndLoad() { mUnk60.End(); }
    void fn_805A6BD8();         // empty, called at the start of a frame
    void fn_805A6BDC();         // converts the times, called at the end of a frame
    float fn_805A6D14() const;  // frames in one second

    Record mUnk00;        // +0x00, the whole frame
    Record mUnk18;        // +0x18, the tasks
    Record mUnk30;        // +0x30, the drawing (callbacks 0x80479998 and 0x804799CC)
    Record mUnk48;        // +0x48, the sound
    Record mUnk60;        // +0x60, the start of the game (0x80366E54)
    float mUnk78;         // +0x78, mUnk00 in microseconds
    float mUnk7C;         // +0x7C, mUnk18
    float mUnk80;         // +0x80, mUnk30
    float mUnk84;         // +0x84, mUnk48
    unsigned int mUnk88;  // +0x88, used bytes of MEM1
    unsigned int mUnk8C;  // +0x8C, used bytes of MEM2
    unsigned int mUnk90;  // +0x90, used bytes of the spare heap
    int mUnk94;           // +0x94, no access is known
};

extern SystemProfiler* gSystemProfiler;

#endif  // SYSTEMPROFILER_H
