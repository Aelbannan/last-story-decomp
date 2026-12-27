#pragma once
#ifndef EVENT_MANAGER_H
#define EVENT_MANAGER_H

#include "Event/Actor.h"
#include "Event/Camera.h"
#include "Event/DebugInfo.h"
#include "Unk800C16C0.h"
#include "Event/Path.h"
#include "Event/Sequence.h"
#include "atn/Bgm.h"
#include "atn/Camera.h"
#include "atn/Curve.h"
#include "atn/Light.h"
#include "atn/MindowsScopePtr.h"
#include "atn/RenderConfig.h"
#include "atn/Scene.h"
#include "atn/SoundHandle.h"
#include "atn/RenderConfig.h"
#include "atn/Task.h"
#include "atn/Vector2.h"
#include "atn/Vector3.h"
#include "atn/Vector4.h"
#include "atn/static_deque.h"
#include "atn/static_string.h"
#include "atn/static_vector.h"
#include "std/basic_string.h"
#include "std/list.h"
#include "std/vector.h"

class CharaTask;
class GameBgm;
class GameScene;
class MapManager;
class MapTask;
struct MapArea;
class NewStaffRoll;

namespace atn {
class D2A_Task;
class FadeCapture;
class FadeColor;
class VideoTHP;
}  // namespace atn

namespace Event {

class Action;
class Cut;
class Sequence;

// The folder AutoLightFix of the debug menu.
struct AutoLightFix {
    AutoLightFix() : mType(0), mRatio(0.5f), mKeyIntensity(1.0f), mAmbientIntensity(1.0f) {}

    int mType;                // +0x00: 0 to 3
    float mRatio;             // +0x04: 0.5
    float mKeyIntensity;      // +0x08: 1
    float mAmbientIntensity;  // +0x0C: 1
};

// Vtable 0x807900C8. The members follow the constructor (0x8047CF7C) and the destructor; the constructor gives some
// of them to the debug menu, and those have the names of the menu.
class Manager : public atn::Task {
public:
    // Curve for the movement of an actor or a camera, sizeof 0x10. The name is in LastWorld_tools.rso.
    struct MoveCurve {
        MoveCurve(int id) : mId(id), mCurve(0), mCurve2(0), mPoints(0) {}

        void fn_80489D08(int type);  // 0x80489D08: 0 to 7 are fixed curves, the others those of the sequence

        int mId;               // +0x00
        atn::Curve* mCurve;    // +0x04: speed
        atn::Curve* mCurve2;   // +0x08: added to it
        Event::Sequence::BezierCurve* mPoints;  // +0x0C: used without mCurve
    };

    // Values of a scene, sizeof 0x190. The name is in LastWorld_tools.rso.
    struct SceneBackup {
        void Get(atn::Scene* scene);                // inlined, name descriptive
        void Set(atn::Scene* scene);                // 0x8047C88C, name descriptive
        void SetLerp(atn::Scene* scene, float rate);  // 0x8047CB74, name descriptive

        atn::RenderConfig::Fog mFog;             // +0x000
        atn::Color mAmbient;              // +0x01C
        atn::Color mUnk02C;               // +0x02C
        atn::Color mUnk03C;               // +0x03C
        atn::RenderConfig::GodRay mUnk04C;       // +0x04C
        atn::RenderConfig::ShadowParam mUnk094;       // +0x094
        atn::RenderConfig::ColorMatrix mUnk0BC;    // +0x0BC
        atn::RenderConfig::Haze mUnk10C;       // +0x10C
        int mUnk148;                      // +0x148
        atn::Light mLight;                // +0x14C
    };

    // SceneBackup of one map area, sizeof 0x194.
    struct AreaBackup : public SceneBackup {
        explicit AreaBackup(MapArea* area);  // inlined in 0x80481B9C

        unsigned int mArea;   // +0x190: MapArea::mUnk24
    };

    // Values of the renderer. sizeof 0x2C0.
    struct Unk1AB0 {
        unsigned char mUnk000;             // +0x000: 0, set while the values are saved
        unsigned char mUnk001;             // +0x001: 0
        float mUnk004;                     // +0x004: rate of 0x8047CB74
        atn::RenderConfig::Bloom mBloom;   // +0x008
        atn::RenderConfig::Dof mDof;       // +0x088
        atn::RenderConfig::MotionBlur mMotionBlur;  // +0x0B8
        atn::RenderConfig::Unk374 mUnk0DC;  // +0x0DC
        atn::RenderConfig::Rain mUnk100;  // +0x100
        std::vector<AreaBackup> mUnk110;   // +0x110
        Unk800C16C0* mUnk11C;              // +0x11C
        SceneBackup mUnk120;               // +0x120: of the main scene
        unsigned char mUnk2B0[4];          // +0x2B0
        int mUnk2B4;                       // +0x2B4: number of the music
        float mUnk2B8;                     // +0x2B8: its volume
        int mUnk2BC;                       // +0x2BC: brightness of the map
    };

    // Voice that an action plays. The name is in LastWorld_tools.rso.
    struct VoiceAction {
        VoiceAction() : mAction(0), mUnk04(0) {}
        VoiceAction(Action* action, int frame) : mAction(action), mUnk04(frame) {}

        Action* mAction;  // +0x00
        int mUnk04;       // +0x04: frame in the sequence
    };

    // Call of fn_8047E964 that waits for the next update.
    struct Request23B8 {
        Request23B8() : mId(0), mUnk04(0) {}
        explicit Request23B8(int id) : mId(id), mUnk04(0) {}

        int mId;     // +0x00
        int mUnk04;  // +0x04
    };

    static Manager* SetTask(atn::Task* parent);  // 0x8047E4BC: creates the instance

    Manager(atn::Task* parent);  // 0x8047CF7C
    virtual ~Manager();          // 0x8047DF70
    virtual bool Query();        // 0x80487184
    virtual void LoopExecute();  // 0x80487490
    virtual void Draw();         // 0x80487FA0

    // Names with an address are unknown; the others are in LastWorld_tools.rso.
    void fn_8047E528();                       // deletes all sequences
    int Request(int id);                      // 0x8047E5DC: loads a sequence, 0 if there is no such event
    int fn_8047E964(int id, int wait);        // 0x8047E964: prepares a sequence, now or in the next update
    int Play(int id, atn::Vector3 position, float rotation, int arg4);  // 0x8047EA34
    int Stop(int id, int skip);               // 0x8047EFD8
    int IsPrepared(int id);                   // 0x8047F268
    int fn_8047F2EC(int id);                  // 0x8047F2EC: is it in state 10
    int IsFinished(int id);                   // 0x8047F364
    int fn_8047F420(int id);                  // 0x8047F420: has it type 1
    int fn_8047F498(int id);                  // 0x8047F498: has it type 3
    int fn_8047F510(int id);                  // 0x8047F510
    int fn_8047F580();                        // 0x8047F580: ends the sequence in mUnk2380
    int fn_8047F6B0(int frame);               // 0x8047F6B0: starts or ends the captured fade
    void fn_8047F6E4();                       // 0x8047F6E4
    void fn_8047F730();                       // 0x8047F730: updates the captured fade
    void fn_8047F850(int duration, unsigned int colorStart, unsigned int colorEnd);  // 0x8047F850: starts mFadeColor
    void fn_8047F88C(int frame);              // 0x8047F88C
    void fn_8047F8A4(float depth);            // 0x8047F8A4
    void fn_8047F8B0();                       // 0x8047F8B0: ends mFadeColor
    void fn_8047F8C0(int pause);              // 0x8047F8C0: pauses both fades
    void fn_8047F91C();                       // 0x8047F91C: ends the current sequence
    void SetSpeed(float speed);               // 0x8047F984
    void fn_8047F994(int command, int now);   // 0x8047F994: adds a command to mUnk00B8
    void fn_8047FAD0();                       // 0x8047FAD0: starts to skip
    void fn_8047FCC0();                       // 0x8047FCC0: runs the commands in mUnk00B8
    // 0x8047FF70: kind 0 is the player; 1 to 3 are the character lists of the scene
    CharaTask* fn_8047FF70(int kind, int charaId, const atn::Vector3& position, float rotation);
    int fn_804803A4();                        // 0x804803A4: is the map of the event ready
    MapTask* fn_80480438();                   // 0x80480438: map of the event, or the current one
    void fn_80480468(Sequence* sequence, unsigned int flags);  // 0x80480468: asks for another map
    void fn_804805B4();                       // 0x804805B4
    void fn_804805F0(Sequence* sequence, unsigned int flags);  // 0x804805F0: creates the map and the characters
    void fn_804814F8();                       // 0x804814F8: updates the black mask
    int fn_80481654();                        // 0x80481654: is the black mask running
    int fn_80481668();                        // 0x80481668: is it closing
    void fn_8048169C(int now);                // 0x8048169C: ends the black mask
    void fn_804816F4();                       // 0x804816F4: starts the flash of the event start
    void fn_804817D4();                       // 0x804817D4: ends it
    void fn_80481800(int value);              // 0x80481800
    void fn_80481818();                       // 0x80481818
    void fn_80481A20();                       // 0x80481A20
    void fn_80482ED8();                       // 0x80482ED8: saves the values in mUnk1AB0
    void fn_80483714(int changeBgm, int keep);  // 0x80483714: restores them
    void fn_80483E94(int changeBgm);          // 0x80483E94: restores the sounds
    atn::RenderConfig::ColorMatrix* fn_80483F70();         // 0x80483F70: color matrix at the target of the camera
    // Inlined in 0x8056248C, descriptive.
    void SetColorMatrix(const atn::RenderConfig::ColorMatrix& matrix) { mColorMatrix = matrix; }
    Unk1AB0& GetUnk1AB0() { return mUnk1AB0; }      // inlined in 0x80482ED8, descriptive
    Camera* GetCamera(int index) { return &mCameras[index]; }  // inlined in 0x8055A4A0, descriptive
    float GetFrameStep() const { return mFrameStep; }  // inlined in 0x8047F730, descriptive
    int GetUnk1A3C() const { return mUnk1A3C; }  // inlined at 0x80222D24, descriptive
    float GetUnk1EB4() const { return mUnk1EB4; }  // inlined at 0x802228CC, descriptive
    float GetUnk1E8C() const { return mUnk1E8C; }  // inlined at 0x802227F4, descriptive
    float GetUnk1E88() const { return mUnk1E88; }  // inlined at 0x802227F4, descriptive
    Camera* fn_80484074() { return &mCameras[mActiveCamera]; }  // 0x80484074
    void fn_80484088(atn::RenderConfig::ColorMatrix& param, float rate);  // 0x80484088: mixes it into all areas
    void fn_804846FC(const atn::Vector3& direction, unsigned int argb);  // 0x804846FC: sets the first light
    atn::Light fn_804848D0();                 // 0x804848D0: light at the target of the camera
    void fn_80484A78(unsigned int argb);      // 0x80484A78: sets the ambient light of all areas
    void fn_80484BF4();                       // 0x80484BF4: gives mUnk1EB8 to all scenes
    void fn_80484D40(atn::Vector2 position, atn::Vector2 speed, float rate);  // 0x80484D40
    void fn_80484D64(atn::Vector2 position, atn::Vector2 speed);              // 0x80484D64
    void fn_80484E88();                       // 0x80484E88: takes mUnk1EB8 back
    void fn_80484FBC();                       // 0x80484FBC: removes the lights
    void fn_80485028(int id, const atn::Vector3& position, float radius, unsigned int argb);  // 0x80485028
    void fn_80485964(const atn::Vector3& position, const atn::Vector3& direction, float, float, unsigned int argb);
    void RemoveDirectionalLight();  // inlined in 0x804862C4 and 0x8048FC7C, the name is descriptive
    void fn_804862C4(const atn::Vector3& direction, unsigned int argb);  // 0x804862C4
    void fn_80486BEC(unsigned int argb, float value);  // 0x80486BEC
    void fn_80486DAC(unsigned int argb);      // 0x80486DAC
    void fn_80486F50();                       // 0x80486F50
    void fn_80487064(unsigned int brightness);  // 0x80487064: 0 to 3
    void fn_804870F4();                       // 0x804870F4: restores the brightness of the map

    void fn_80488534(Sequence* sequence, int frame);                  // 0x80488534: ends a pause of the sounds
    void PrepareMultiAudio(Sequence* sequence, const char* name, int frame, int startTime);  // 0x8048871C
    void PrepareResumeMultiAudio(int frame);  // 0x80488B5C: after a skip
    void CreateVoiceList(const Sequence* sequence);                   // 0x80488E00
    void fn_80488050(Sequence* sequence, Action* action);             // 0x80488050: pauses the sounds of an action
    // 0x804881B8: pauses the sounds with a number and starts a new one
    void fn_804881B8(Sequence* sequence, const char* name, float volume, int frame, int bgm, int envSe, int envSe2,
                     int actors, int charas, unsigned int flags);
    void fn_80488A74(const char* name, int frame, float volume);  // 0x80488A74: starts mMultiAudio
    void fn_80488D6C();                       // 0x80488D6C: ends its pause
    void StopMultiAudio(int frame);           // 0x80488D80
    void fn_80488DB8();                       // 0x80488DB8: ends its pause after mMultiAudioStartDelay
    void fn_80489A2C();                       // 0x80489A2C: stops the voices
    void fn_80489A50(Action* action, int now);  // 0x80489A50: loads the voice after that of an action
    void fn_80489C98();                       // 0x80489C98: goes to the end of the current cut
    int fn_8048B048(int type);                // 0x8048B048: adds a curve to mUnk23A0, returns its number
    int fn_8048B3B8(int type);                // 0x8048B3B8: adds a curve to mUnk2394
    float fn_8048B720(MoveCurve& curve, float rate);  // 0x8048B720: way at a rate of the time
    float fn_8048BD04(int id, float rate);    // 0x8048BD04: value of a curve in mUnk2394
    void fn_8048BD64(int id);                 // 0x8048BD64: removes a curve of mUnk23A0
    void fn_8048C884(int id);                 // 0x8048C884: removes a curve of mUnk2394
    void fn_8048E904();                       // 0x8048E904: removes all curves
    void fn_8048E9A4(atn::VideoTHP* movie, int frame);  // 0x8048E9A4: starts a movie after some frames
    void fn_8048E9E0();                       // 0x8048E9E0: stops the tasks of the game for a movie
    void fn_8048EE78(int index, unsigned int argb, float x, float y, float width, float height, float angle,
                     float rate);             // 0x8048EE78: shows a gradation
    void fn_8048F184(int index);              // 0x8048F184: hides it
    void fn_8048F9B0(const Cut* cut);         // 0x8048F9B0: turns the light to the camera (mAutoLightFix)
    void fn_8048FC7C();                       // 0x8048FC7C: takes that back
    void fn_8048FE88();                       // 0x8048FE88: starts the staff roll
    void fn_8048FEF0();                       // 0x8048FEF0: ends it
    int fn_8048FF34();                        // 0x8048FF34: is it still loading
    float fn_8048BCA4(int id, float rate);   // 0x8048BCA4: value of a curve in mUnk23A0
    void fn_8048EC7C();                       // 0x8048EC7C: lets them run again
    void fn_8048D3A4(int index);  // frees an element of mUnk23A0
    void fn_8048DE54(int index);  // frees an element of mUnk2394

    static Manager* GetInstance() { return s_Instance; }  // weak at 0x8000DB1C
    // Both are inlined in 0x80222AD0.
    int GetActiveCamera() const { return mActiveCamera; }
    // Inlined in 0x80221FA4: the times of the multi audio and of the event that its delay is made from.
    Sequence* fn_80112F54() const { return mSequence; }   // weak at 0x80112F54
    int fn_801130F4() const { return mSkip; }             // weak at 0x801130F4
    std::string fn_80222A38() const { return mUnk1E7C; }  // weak at 0x80222A38

    static Manager* s_Instance;  // 0x8087F540

    Sequence* GetSequence(int id);  // inlined everywhere; the name is in LastWorld_tools.rso
    Sequence* AddSequence();        // inlined in Request; the name is in LastWorld_tools.rso

    // The next two are inlined in Play and Stop, the names are descriptive.
    void AddRunningSequence(Sequence* sequence) {
        for (int i = 0; i < 16; i++) {
            if (mUnk0074[i] == 0) {
                mUnk0074[i] = sequence;
                break;
            }
        }
    }
    void RemoveRunningSequence(Sequence* sequence) {
        for (int i = 0; i < 16; i++) {
            if (mUnk0074[i] == sequence) {
                mUnk0074[i] = 0;
                break;
            }
        }
    }

    void SetActiveCamera(int index) { mActiveCamera = index < 0 ? 0 : index; }
    // Inlined; the names are in LastWorld_tools.rso.
    void PrepareSound(int id);
    void StartPreloadVoice();
    void EndPreloadVoice();
    void ClearVoiceList() {
        mVoiceActions.clear();
        mUnk2378 = -1;
    }
    // The next ones are inlined in 0x80561248, 0x8056248C and 0x8055BCAC; the names are descriptive.
    void SetUnk1F0C(int a) { mUnk1F0C = a; }
    void SaveMotionBlur() { mUnk1DC0 = atn::RenderConfig::instance_->mMotionBlur; }
    void RestoreMotionBlur() {
        if (atn::RenderConfig::instance_ != 0) {
            atn::RenderConfig::instance_->mMotionBlur = mUnk1AB0.mMotionBlur;
        }
    }

    void SetUnk004C(atn::Vector3 center) { mUnk004C = center; }  // inlined in 0x8055E720
    // The next two are inlined in 0x8054FBE4, the names are descriptive.
    void ClearCommands() { mUnk00B8.clear(); }
    void ResumeMultiAudio() {
        if (strlen(mUnk1F38.c_str()) != 0) {
            if (mUnk1F5C != 0) {
                mUnk1F5C = 0;
            } else if ((s_Instance->mUnk1F1C & 0x80000000) == 0x80000000) {
                fn_80488D6C();
            }
        }
    }

    bool IsMovieWaiting() const { return mUnk1F6C > 0.0f; }
    bool IsMultiAudioLoading() { return mUnk1F34 != 0 && mMultiAudio.fn_8004B0E4(); }

    atn::D2A_Task* mUnk0048;             // +0x0048: ui_aspect_event
    atn::Vector3 mUnk004C;               // +0x004C
    float mUnk0058;                      // +0x0058: radius of the sphere at mUnk004C (0x8055E720)
    float mAcceptAnimeScale;             // +0x005C: 5
    float mAcceptAnimeSpeed;             // +0x0060: 2
    std::vector<Sequence*> mSequences;   // +0x0064: inferred from the next member; pointers
    Sequence* mSequence;                 // +0x0070: current sequence
    Sequence* mUnk0074[16];              // +0x0074: running sequences of the other types
    float mFrameStep;                    // +0x00B4: frames that pass in one update
    std::list<int> mUnk00B8;             // +0x00B8: commands, 0 to 2 (0x8047FCC0)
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
    std::vector<MapTask*> mUnk1A60;      // +0x1A60: maps of the event
    GameScene* mScene;                   // +0x1A6C
    std::vector<CharaTask*> mUnk1A70;    // +0x1A70: characters of the event
    atn::D2A_Task* mUnk1A7C;             // +0x1A7C: ui_c_black_mask
    atn::D2A_Task* mUnk1A80;             // +0x1A80: ui_event_start_fade
    float mUnk1A84;                      // +0x1A84: 0
    int mUnk1A88;                        // +0x1A88: 0
    int mUnk1A8C;                        // +0x1A8C: 5
    int mUnk1A90;                        // +0x1A90: 0
    atn::Camera* mUnk1A94;               // +0x1A94: 0, copied to a camera of the event
    int mUnk1A98;                        // +0x1A98: 0, index of that camera
    atn::FadeCapture* mFadeCapture;      // +0x1A9C: 0, used without a GameTask
    int mUnk1AA0;                        // +0x1AA0: state of the captured fade, 0 to 4
    int mUnk1AA4;                        // +0x1AA4: its frames
    atn::FadeColor* mFadeColor;          // +0x1AA8
    int mUnk1AAC;                        // +0x1AAC: 0
    Unk1AB0 mUnk1AB0;                    // +0x1AB0
    atn::RenderConfig::ColorMatrix mColorMatrix;  // +0x1D70
    atn::RenderConfig::MotionBlur mUnk1DC0;  // +0x1DC0
    int mUnk1DE4;                        // +0x1DE4: -1
    Sequence* mUnk1DE8;                  // +0x1DE8: 0, sequence that asked for the map
    int mUnk1DEC[3];                     // +0x1DEC: 0, map, sub and point
    unsigned int mUnk1DF8;               // +0x1DF8: 0
    DebugInfo mUnk1DFC;                  // +0x1DFC
    int mUnk1E74;                        // +0x1E74: 0
    int mUnk1E78;                        // +0x1E78: 0, set while other sounds are paused
    std::string mUnk1E7C;                // +0x1E7C
    float mUnk1E88;                      // +0x1E88: 0
    float mUnk1E8C;                      // +0x1E8C: 0
    int mDrawViewEventSphere;            // +0x1E90
    atn::Sphere mUnk1E94;                // +0x1E94: sphere that is drawn and that ActionCheck looks for
    int mUnk1EA4;                        // +0x1EA4: 0, shows mSeek and mSeekArrow
    int mUnk1EA8;                        // +0x1EA8: 0
    int mUnk1EAC;                        // +0x1EAC: 0, frames that they are shown
    int mUnk1EB0;                        // +0x1EB0
    float mUnk1EB4;                      // +0x1EB4: 30
    Unk800C16C0 mUnk1EB8;                // +0x1EB8: with the picture gm044_000a
    float mUnk1F08;                      // +0x1F08
    int mUnk1F0C;                        // +0x1F0C
    std::vector<int> mUnk1F10;           // +0x1F10: numbers of the lights that the event added
    unsigned int mUnk1F1C;               // +0x1F1C: 0, sounds that are paused
    atn::Bgm mMultiAudio;                // +0x1F20
    int mUnk1F34;                        // +0x1F34
    atn::static_string<32, char> mUnk1F38;  // +0x1F38: name of the music in mMultiAudio
    int mUnk1F58;                        // +0x1F58: 0
    int mUnk1F5C;                        // +0x1F5C: 0
    int mMultiAudioStartOffset;          // +0x1F60: "MAStartOffset" in the debug menu
    int mMultiAudioStartDelay;           // +0x1F64: "MAStartDelay" in the debug menu, 2
    float mUnk1F68;                      // +0x1F68: 0
    float mUnk1F6C;                      // +0x1F6C
    atn::VideoTHP* mUnk1F70;             // +0x1F70: 0
    atn::static_vector<VoiceAction, 128> mVoiceActions;  // +0x1F74
    int mUnk2378;                        // +0x2378
    int mUnk237C;                        // +0x237C: 0
    int mUnk2380;                        // +0x2380: 0, sequence that was stopped and has to end
    int mSimulateWave;                   // +0x2384
    int mFixEventDelay;                  // +0x2388: 1
    int mDraw2DMode;                     // +0x238C: 0 to 5; no messages are shown while this is positive
    int mUnk2390;                        // +0x2390
    std::vector<MoveCurve> mUnk2394;     // +0x2394: freed one by one with 0x8048DE54
    std::vector<MoveCurve> mUnk23A0;     // +0x23A0: freed one by one with 0x8048D3A4
    atn::D2A_Task* mGradations[2];       // +0x23AC: ev_gradation
    int mUnk23B4;                        // +0x23B4: 0
    atn::static_deque<Request23B8, 8> mUnk23B8;  // +0x23B8
    NewStaffRoll* mUnk2400;              // +0x2400: 0
    unsigned char mUnk2404Bit7 : 1;      // +0x2404: set during a movie; the others are the flags of the tasks before
    unsigned char mMapFrozen : 1;
    unsigned char mPlayerFrozen : 1;
    unsigned char mEnemyFrozen : 1;
    unsigned char mNpcFrozen : 1;
    unsigned char mCrowdFrozen : 1;
    unsigned char mEffectFrozen : 1;
    unsigned char mGimmickFrozen : 1;
    unsigned char mUnk2405Bit7 : 1;      // +0x2405: RenderConfig::mUnk3AC before the movie
    unsigned char mUnk2405Rest : 7;
    int mUnk2408;                        // +0x2408: RenderConfig::mUnk034 before the movie
    // Both inlined in 0x803A11D8, the names are descriptive.
    void SetAutoLightFix(int type, float ratio) {
        mAutoLightFix.mType = type;
        mAutoLightFix.mRatio = ratio;
    }
    void SetAutoLightFixIntensity(float key, float ambient) {
        mAutoLightFix.mKeyIntensity = key;
        mAutoLightFix.mAmbientIntensity = ambient;
    }
    AutoLightFix mAutoLightFix;          // +0x240C
    atn::D2A_Task* mSeek;                // +0x241C: ui_seek
    int mUnk2420;                        // +0x2420
    atn::Vector2 mUnk2424;               // +0x2424: position of both
    atn::Vector2 mUnk242C;               // +0x242C: its target
    float mUnk2434;                      // +0x2434: opacity of the arrow
    atn::D2A_Task* mSeekArrow;           // +0x2438: ui_seek_arow
    atn::Vector3 mUnk243C;               // +0x243C: (0, 0, 1)
    int mUnk2448;                        // +0x2448: 0
};

}  // namespace Event

// Places of the text of ActionMessagePrint (Event/Manager.cpp); the original name is unknown.
extern atn::Vector2 lbl_807C8AB0[3];

#endif  // EVENT_MANAGER_H
