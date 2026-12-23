#pragma once
#ifndef SONGMANAGER_H
#define SONGMANAGER_H

#include "atn/Bgm.h"
#include "atn/Task.h"
#include "atn/Vector3.h"

// Player of the song scene: moves the sound source and its distance and volume. sizeof 0x100, created by
// 0x805A2244 with the constructor inlined, primary vtable 0x80797330.
class SongManager : public atn::Task {
public:
    // Value that goes from one end to the other in a given time (0x805A2510). The name is descriptive.
    template <typename T>
    struct Interpolator {
        explicit Interpolator(const T& value)
            : mTime(0.0f), mDuration(0.0f), mSpeed(1.0f), mActive(false), mStart(value), mEnd(value), mValue(value),
              mMove(mEnd - mStart) {}

        float mTime;      // +0x00
        float mDuration;  // +0x04
        float mSpeed;     // +0x08: added to mTime for every frame, may be negative
        bool mActive;     // +0x0C
        T mStart;         // +0x10
        T mEnd;
        T mValue;
        T mMove;          // change of mValue in the last frame
    };

    static SongManager* SetTask(atn::Task* parent);  // 0x805A2244, creates the instance when needed
    static int IsSongScene(int type, int sceneId, int subId);   // 0x805A2408, name descriptive

    explicit SongManager(atn::Task* parent);
    virtual ~SongManager();      // slot 0, 0x805A2438
    virtual void LoopExecute();  // slot 2, 0x805A2510
    virtual void Draw();         // slot 3, 0x805A2FD4, empty

    static SongManager* instance_;  // 0x8087F9F0

    // Inlined in 0x803A7EB8; the names are descriptive.
    float GetUnkB0() const { return mUnkB0.mEnd; }
    float GetUnkD0() const { return mUnkD0.mEnd; }
    int GetFadeFrame() const;  // inlined in the destructor, name descriptive

    int mState;                            // +0x48: 1 while the song is playing
    int mUnk4C;                            // +0x4C
    Interpolator<atn::Vector3> mPosition;  // +0x50: position of the sound
    Interpolator<float> mUnk90;            // +0x90: 300
    Interpolator<float> mUnkB0;            // +0xB0: 0.1
    Interpolator<float> mUnkD0;            // +0xD0: 1
    int mUnkF0;                            // +0xF0: value for EnvSeManager +0x18C
    int mFadeFrame;                        // +0xF4
    atn::Bgm* mBgm;                        // +0xF8
    int mLoading;                          // +0xFC: 1 until the stream is ready
};

#endif  // SONGMANAGER_H
