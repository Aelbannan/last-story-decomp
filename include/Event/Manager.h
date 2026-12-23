#pragma once
#ifndef EVENT_MANAGER_H
#define EVENT_MANAGER_H

#include "Event/Actor.h"
#include "Unk800C16C0.h"
#include "atn/Bgm.h"
#include "atn/Camera.h"
#include "atn/Light.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SoundHandle.h"
#include "atn/RenderConfig.h"
#include "atn/Task.h"
#include "atn/Vector2.h"
#include "atn/Vector3.h"
#include "atn/Vector4.h"
#include "std/basic_string.h"
#include "std/list.h"
#include "std/vector.h"

class GameScene;

namespace atn {
class D2A_Task;
class FadeColor;
}  // namespace atn

namespace Event {

class Sequence;

// sizeof 0x65C. Event::Camera is a class of the RSO; that it is this one is inferred. The constructor calls the one of
// atn::Camera on the object itself.
class Camera : public atn::Camera {
public:
    Camera();   // 0x80112254
    ~Camera();  // 0x8047DC98

    unsigned char mUnk1F4[8];      // +0x1F4
    float mUnk1FC;                 // +0x1FC: set together with mAngleOfView
    unsigned char mUnk200[0x40];   // +0x200
    Actor* mActor;                 // +0x240
    unsigned char mUnk244[0x200];  // +0x244
    atn::Camera mUnk444;           // +0x444: the camera of the game when the event starts (0x803A11D8)
    float mUnk638;                 // +0x638: 0
    float mUnk63C;                 // +0x63C: 30
    unsigned char mUnk640[0x1C];   // +0x640
};

// A colour matrix and the values stored with it, sizeof 0x50.
typedef atn::RenderConfig::ColorMatrix ColorMatrixParam;

// The folder AutoLightFix of the debug menu.
struct AutoLightFix {
    int mType;                // +0x00: 0 to 3
    float mRatio;             // +0x04: 0.5
    float mKeyIntensity;      // +0x08: 1
    float mAmbientIntensity;  // +0x0C: 1
};

// Vtable 0x807900C8. The members follow the constructor (0x8047CF7C) and the destructor; the constructor gives some
// of them to the debug menu, and those have the names of the menu.
class Manager : public atn::Task {
public:
    // Element of the lists +0x2394 and +0x23A0, sizeof 0x10 (0x8048D3A4).
    struct Unk2394 {
        struct Node;

        int mUnk00;     // +0x00
        Node* mUnk04;   // +0x04: owned
        int mUnk08[2];  // +0x08
    };

    // Values of the renderer. sizeof 0x2C0.
    struct Unk1AB0 {
        unsigned char mUnk000[0x110];  // +0x000
        std::vector<int> mUnk110;      // +0x110: numbers or pointers
        unsigned char mUnk11C[0x150];  // +0x11C
        atn::Light mLight;             // +0x26C
        unsigned char mUnk2B0[0x10];   // +0x2B0
    };

    // Constructor 0x80221E08, sizeof 0x78.
    struct Unk1DFC {
        struct Line {
            int mUnk00;                       // +0x00
            std::vector<std::string> mUnk04;  // +0x04
            int mUnk10;                       // +0x10
        };
        // Filled by 0x80220168 from a table.
        struct Table {
            int mUnk00[2];             // +0x00
            std::vector<Line> mLines;  // +0x08
            int mUnk14;                // +0x14
        };

        int mUnk00;              // +0x00: 0
        float mUnk04[3];         // +0x04: 30, 30, 14
        int mUnk10;              // +0x10: -1
        Table mUnk14;            // +0x14
        Table mUnk2C;            // +0x2C
        Table mUnk44;            // +0x44
        void (*mUnk5C[6])();     // +0x5C: 0x80221FA4, 0x80222AD0, 0x8022354C, 0x80223A10, 0x80224184, 0x80224638
        int mUnk74;              // +0x74: 0
    };

    static Manager* SetTask(atn::Task* parent);  // 0x8047E4BC: creates the instance

    Manager(atn::Task* parent);  // 0x8047CF7C
    virtual ~Manager();          // 0x8047DF70
    virtual bool Query();        // 0x80487184
    virtual void LoopExecute();  // 0x80487490
    virtual void Draw();         // 0x80487FA0

    void fn_8048D3A4(int index);  // frees an element of mUnk23A0
    void fn_8048DE54(int index);  // frees an element of mUnk2394

    // Curves that move something from 0 to 1.
    int fn_8048B3B8(int id);               // 0x8048B3B8: starts to use the curve and returns its number
    float fn_8048BD04(int id, float rate);  // 0x8048BD04: value of the curve
    void fn_8048C884(int id);              // 0x8048C884: stops to use it

    static Manager* GetInstance() { return s_Instance; }  // weak at 0x8000DB1C

    static Manager* s_Instance;  // 0x8087F540

    void SetActiveCamera(int index) { mActiveCamera = index < 0 ? 0 : index; }
    bool IsMovieWaiting() const { return mUnk1F6C > 0.0f; }
    bool IsMultiAudioLoading() { return mUnk1F34 != 0 && mMultiAudio.fn_8004B0E4(); }

    atn::D2A_Task* mUnk0048;             // +0x0048: ui_aspect_event
    atn::Vector3 mUnk004C;               // +0x004C
    int mUnk0058;                        // +0x0058
    float mAcceptAnimeScale;             // +0x005C: 5
    float mAcceptAnimeSpeed;             // +0x0060: 2
    std::vector<Sequence*> mSequences;   // +0x0064: inferred from the next member; pointers
    Sequence* mSequence;                 // +0x0070: current sequence
    int mUnk0074[16];                    // +0x0074: 0
    float mFrameStep;                    // +0x00B4: frames that pass in one update
    std::list<int> mUnk00B8;              // +0x00B8: numbers or pointers
    int mSkip;                           // +0x00C4: set while the event is skipped
    Camera mCameras[4];                  // +0x00C8
    int mActiveCamera;                   // +0x1A38
    int mUnk1A3C;                        // +0x1A3C: 0
    int mDebugCamera;                    // +0x1A40
    int mDebugInfoDisplay;               // +0x1A44
    int mUnk1A48;                        // +0x1A48: 0
    int mUnk1A4C;                        // +0x1A4C: 1
    int mUnk1A50;                        // +0x1A50: 0x3E
    int mUnk1A54;                        // +0x1A54: 0
    float mFastForwardSpeed;             // +0x1A58: 8
    atn::MindowsScopePtr mFolder;        // +0x1A5C: the folder Event of the debug menu
    std::vector<void*> mUnk1A60;         // +0x1A60: pointers to an unknown class
    GameScene* mScene;                   // +0x1A6C
    std::vector<void*> mUnk1A70;         // +0x1A70: pointers to an unknown class
    atn::D2A_Task* mUnk1A7C;             // +0x1A7C: ui_c_black_mask
    atn::D2A_Task* mUnk1A80;             // +0x1A80: ui_event_start_fade
    float mUnk1A84;                      // +0x1A84: 0
    int mUnk1A88;                        // +0x1A88: 0
    int mUnk1A8C;                        // +0x1A8C: 5
    int mUnk1A90[4];                     // +0x1A90: 0
    int mUnk1AA0;                        // +0x1AA0: 0
    int mUnk1AA4;                        // +0x1AA4: 0
    atn::FadeColor* mFadeColor;          // +0x1AA8
    int mUnk1AAC;                        // +0x1AAC: 0
    Unk1AB0 mUnk1AB0;                    // +0x1AB0
    ColorMatrixParam mColorMatrix;       // +0x1D70
    int mUnk1DC0[3];                     // +0x1DC0: 0
    float mUnk1DCC;                      // +0x1DCC: 1
    float mUnk1DD0;                      // +0x1DD0: 0
    int mUnk1DD4[2];                     // +0x1DD4: 0
    float mUnk1DDC[2];                   // +0x1DDC: 0.02
    int mUnk1DE4;                        // +0x1DE4: -1
    int mUnk1DE8[5];                     // +0x1DE8: 0
    Unk1DFC mUnk1DFC;                    // +0x1DFC
    int mUnk1E74[2];                     // +0x1E74: 0
    std::string mUnk1E7C;                // +0x1E7C
    float mUnk1E88[2];                   // +0x1E88: 0
    int mDrawViewEventSphere;            // +0x1E90
    unsigned char mUnk1E94[0x10];        // +0x1E94
    int mUnk1EA4[3];                     // +0x1EA4: 0
    int mUnk1EB0;                        // +0x1EB0
    float mUnk1EB4;                      // +0x1EB4: 30
    Unk800C16C0 mUnk1EB8;                // +0x1EB8: with the picture gm044_000a
    int mUnk1F08;                        // +0x1F08
    int mUnk1F0C;                        // +0x1F0C
    std::vector<void*> mUnk1F10;         // +0x1F10: pointers to an unknown class
    int mUnk1F1C;                        // +0x1F1C: 0
    atn::Bgm mMultiAudio;                // +0x1F20
    int mUnk1F34;                        // +0x1F34
    char mUnk1F38[0x20];                 // +0x1F38: a name, empty at the start
    int mUnk1F58;                        // +0x1F58: 0
    int mUnk1F5C;                        // +0x1F5C: 0
    int mMultiAudioStartOffset;          // +0x1F60: "MAStartOffset" in the debug menu
    int mMultiAudioStartDelay;           // +0x1F64: "MAStartDelay" in the debug menu, 2
    float mUnk1F68;                      // +0x1F68: 0
    float mUnk1F6C;                      // +0x1F6C
    int mUnk1F70[2];                     // +0x1F70: 0
    int mUnk1F78[128][2];                // +0x1F78: 0
    unsigned char mUnk2378[4];           // +0x2378
    int mUnk237C[2];                     // +0x237C: 0
    int mSimulateWave;                   // +0x2384
    int mFixEventDelay;                  // +0x2388: 1
    int mDraw2DMode;                     // +0x238C: 0 to 5; no messages are shown while this is positive
    int mUnk2390;                        // +0x2390
    std::vector<Unk2394> mUnk2394;       // +0x2394: freed one by one with 0x8048DE54
    std::vector<Unk2394> mUnk23A0;       // +0x23A0: freed one by one with 0x8048D3A4
    atn::D2A_Task* mGradations[2];       // +0x23AC: ev_gradation
    int mUnk23B4[2];                     // +0x23B4: 0
    int mUnk23BC[9][2];                  // +0x23BC: 0
    unsigned char mUnk2404Bit7 : 1;      // +0x2404
    unsigned char mUnk2404Rest : 7;
    unsigned char mUnk2408[4];           // +0x2408
    AutoLightFix mAutoLightFix;          // +0x240C
    atn::D2A_Task* mSeek;                // +0x241C: ui_seek
    unsigned char mUnk2420[0x18];        // +0x2420: two positions and an angle
    atn::D2A_Task* mSeekArrow;           // +0x2438: ui_seek_arow
    atn::Vector3 mUnk243C;               // +0x243C: (0, 0, 1)
    int mUnk2448;                        // +0x2448: 0
};

}  // namespace Event

#endif  // EVENT_MANAGER_H
