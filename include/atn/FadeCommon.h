#ifndef ATN_FADECOMMON_H
#define ATN_FADECOMMON_H

#include "atn/Task.h"

namespace atn {

// Common base of the screen fades, sizeof 0x78. The class name is in the RTTI at 0x80777BB8; the constructor is
// inline (0x8006A250, 0x8006A5A8). Per-frame update at 0x8006A0F4. The member names are descriptive.
class FadeCommon : public Task {
public:
    FadeCommon(Task* parent, int duration, unsigned int colorStart, unsigned int colorEnd)
        : Task(parent), mActive(0), mTime(0), mStep(1), mDuration(duration), mStart(0), mHold(0), mPauseAtEnd(0),
          mFlagAtEnd(0), mDeleteAtEnd(0), mColorStart(colorStart), mColorEnd(colorEnd), mDepth(-100.0f) {}
    virtual ~FadeCommon();                         // slot 0, 0x8006A09C
    virtual bool Query() { return true; }          // slot 1, 0x8006A944
    virtual void LoopExecute() { fn_8006A0F4(); }  // slot 2, 0x8006A940
    virtual void Draw() {}                         // slot 3, 0x8006A94C

    void fn_8006A0F4();       // 0x8006A0F4, advances the time; the name is unknown
    int fn_8006A204() const;  // 0x8006A204, is it over

    // The color at this time. Inlined in 0x8006A374 and 0x8006A734, the name is descriptive.
    unsigned int GetColor() const {
        if (mTime < mStart) {
            return mColorStart;
        }
        if (mTime >= mDuration + mStart) {
            return mColorEnd;
        }
        float rate = (float)(mTime - mStart) / (float)mDuration;
        unsigned int color = 0;
        unsigned int end = mColorEnd;
        unsigned int start = mColorStart;
        for (int shift = 24; shift >= 0; shift -= 8) {
            color <<= 8;
            color |= (unsigned int)((1.0f - rate) * (start >> shift & 0xFF) + rate * (end >> shift & 0xFF));
        }
        return color;
    }
    // Whether the alpha falls, so that the screen appears, or not. Inlined in 0x803CDCA0, the names are descriptive.
    bool IsFadeIn() const { return (mColorStart >> 24) > (mColorEnd >> 24); }
    bool IsFadeOut() const { return !IsFadeIn(); }
    // Whether the fade has not begun or has reached the last color, inlined in the same place, descriptive names.
    bool IsBeforeStart() const { return mTime - mStart <= 0; }
    bool IsAfterEnd() const { return mTime - mDuration - mStart >= 0; }
    void SetActive(int a) { mActive = a; }
    void SetTime(int a) { mTime = a; }
    void SetDuration(int a) { mDuration = a; }
    void SetStart(int a) { mStart = a; }
    void SetPauseAtEnd(int a) { mPauseAtEnd = a; }
    void SetDeleteAtEnd(int a) { mDeleteAtEnd = a; }
    void SetColorStart(unsigned int a) { mColorStart = a; }
    void SetColorEnd(unsigned int a) { mColorEnd = a; }
    void SetDepth(float a) { mDepth = a; }
    void SetHold(int a) { mHold = a; }     // 0x804D6370
    int GetHold() const { return mHold; }  // 0x804D6380

    int mActive;               // +0x48, 0 = finished or not started: nothing is drawn
    int mTime;                 // +0x4C, frames since the start, plus mStep per frame
    int mStep;                 // +0x50, 1; a negative step runs the fade backwards
    int mDuration;             // +0x54, frames from mColorStart to mColorEnd
    int mStart;                // +0x58, frames before the fade starts
    int mHold;                 // +0x5C, frames to stay after the end
    int mPauseAtEnd;           // +0x60, pauses the task at the end
    int mFlagAtEnd;            // +0x64, sets bit 0x4 of the task flags at the end
    int mDeleteAtEnd;          // +0x68, deletes the task at the end
    unsigned int mColorStart;  // +0x6C, RGBA
    unsigned int mColorEnd;    // +0x70, RGBA
    float mDepth;              // +0x74, z of the rectangle
};

} // namespace atn

#endif // ATN_FADECOMMON_H
