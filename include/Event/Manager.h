#pragma once
#ifndef EVENT_MANAGER_H
#define EVENT_MANAGER_H

#include "Event/Actor.h"
#include "atn/Bgm.h"
#include "atn/SoundHandle.h"
#include "atn/Task.h"
#include "atn/Vector2.h"
#include "atn/Vector3.h"
#include "atn/Vector4.h"

class GameScene;

namespace Event {

class Sequence;

// sizeof 0x65C. Event::Camera is a class of the RSO; that it is this one is inferred.
class Camera {
public:
    unsigned char mUnk000[8];      // +0x000
    atn::Vector3 mPosition;        // +0x008
    atn::Vector3 mTarget;          // +0x014
    unsigned char mUnk020[0x30];   // +0x020
    float mUnk050;                 // +0x050: radians
    float mUnk054;                 // +0x054
    unsigned char mUnk058[0x1A4];  // +0x058
    float mUnk1FC;                 // +0x1FC: set together with mUnk050
    unsigned char mUnk200[0x40];   // +0x200
    Actor* mActor;                 // +0x240
    unsigned char mUnk244[0x418];  // +0x244
};

// A colour matrix and the values stored with it, sizeof 0x50.
struct ColorMatrixParam {
    ColorMatrixParam() : mUnk44(0), mUnk48(0), mUnk4C(1.0f) {}

    int mUnk00;            // +0x00
    atn::Vector4 mRow[4];  // +0x04
    int mUnk44;            // +0x44
    int mUnk48;            // +0x48
    float mUnk4C;          // +0x4C
};

// Vtable 0x807900C8.
class Manager : public atn::Task {
public:
    virtual ~Manager();          // 0x8047DF70
    virtual bool Query();        // 0x80487184
    virtual void LoopExecute();  // 0x80487490
    virtual void Draw();         // 0x80487FA0

    static Manager* s_Instance;  // 0x8087F540

    void SetActiveCamera(int index) { mActiveCamera = index < 0 ? 0 : index; }
    bool IsMovieWaiting() const { return mUnk1F6C > 0.0f; }
    bool IsMultiAudioLoading() { return mUnk1F34 != 0 && mMultiAudio.fn_8004B0E4(); }

    unsigned char mUnk0048[0x28];    // +0x0048
    Sequence* mSequence;             // +0x0070: current sequence
    unsigned char mUnk0074[0x40];    // +0x0074
    float mFrameStep;                // +0x00B4: frames that pass in one update
    unsigned char mUnk00B8[0xC];     // +0x00B8
    int mSkip;                       // +0x00C4: set while the event is skipped
    Camera mCameras[4];              // +0x00C8
    int mActiveCamera;               // +0x1A38
    unsigned char mUnk1A3C[0x30];    // +0x1A3C
    GameScene* mScene;               // +0x1A6C: 0x801253CC
    unsigned char mUnk1A70[0x300];   // +0x1A70
    ColorMatrixParam mColorMatrix;   // +0x1D70
    unsigned char mUnk1DC0[0xF0];    // +0x1DC0
    int mUnk1EB0;                    // +0x1EB0
    unsigned char mUnk1EB4[0x58];    // +0x1EB4
    int mUnk1F0C;                    // +0x1F0C
    unsigned char mUnk1F10[0x10];    // +0x1F10
    atn::Bgm mMultiAudio;            // +0x1F20
    int mUnk1F34;                    // +0x1F34
    unsigned char mUnk1F38[0x34];    // +0x1F38
    float mUnk1F6C;                  // +0x1F6C
    unsigned char mUnk1F70[0x41C];   // +0x1F70
    int mUnk238C;                    // +0x238C: no messages are shown while this is positive
    int mUnk2390;                    // +0x2390
    unsigned char mUnk2394[0x70];    // +0x2394
    unsigned char mUnk2404Bit7 : 1;  // +0x2404
    unsigned char mUnk2404Rest : 7;
};

}  // namespace Event

#endif  // EVENT_MANAGER_H
