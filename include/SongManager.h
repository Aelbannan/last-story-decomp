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
        // Written like this in 0x805A2244 (register use).
        explicit Interpolator(const T& value) { Reset(value); }

        void Reset(const T& value, float speed = 1.0f) {
            mTime = 0.0f;
            mDuration = 0.0f;
            mSpeed = speed;
            mActive = false;
            mStart = value;
            mEnd = value;
            mValue = value;
            mMove = mEnd - mStart;
        }

        void Start(const T& end, float duration, float speed = 1.0f) {
            mDuration = duration;
            mTime = 0.0f;
            mSpeed = speed;
            mActive = true;
            mStart = mValue;
            mEnd = end;
            mMove = mValue - mStart;
            if (mDuration <= 0.0f) {
                Finish();
            }
        }

        void Finish() {
            if (mSpeed >= 0.0f) {
                mValue = mEnd;
                mTime = mDuration;
            } else {
                mValue = mStart;
                mTime = 0.0f;
            }
            mActive = false;
        }

        void Update() {
            if (!mActive) {
                return;
            }
            mTime += mSpeed;
            if (mSpeed >= 0.0f) {
                if (mTime < 0.0f) {
                    mValue = mStart;
                    mTime = 0.0f;
                } else if (mTime < mDuration) {
                    Interpolate();
                } else {
                    Finish();
                }
            } else {
                if (mTime < 0.0f) {
                    Finish();
                } else if (mTime < mDuration) {
                    Interpolate();
                } else {
                    mValue = mEnd;
                    mTime = mDuration;
                }
            }
        }

        void Interpolate() {
            T offset;
            offset = (mTime / mDuration) * (mEnd - mStart);
            T value = mStart + offset;
            mMove = value - mValue;
            mValue = value;
        }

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

    void fn_805A2FD8(int state);
    void fn_805A32CC(int value);
    void fn_805A344C(const atn::Vector3& position);
    void fn_805A3590(float value);
    void fn_805A3664(float value);
    void fn_805A3738(float value);
    void fn_805A380C(int value);

    static SongManager* instance_;  // 0x8087F9F0

    // Inlined in 0x803A7EB8; the names are descriptive.
    float GetUnkB0() const { return mUnkB0.mEnd; }
    float GetUnkD0() const { return mUnkD0.mEnd; }

    bool IsPlaying() const {
        bool playing = false;
        if (mState == 1 && mLoading == 0) {
            playing = true;
        }
        return playing;
    }

    atn::Bgm* GetBgm() const { return mBgm; }
    // The calls of Update in 0x805A2510. The name is descriptive.
    void UpdateInterpolators() {
        mPosition.Update();
        mUnk90.Update();
        mUnkD0.Update();
        mUnkB0.Update();
    }

    int GetFadeFrame() const {
        if (mFadeFrame > 0) {
            return mFadeFrame;
        }
        return IsPlaying() ? 60 : 0;
    }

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
