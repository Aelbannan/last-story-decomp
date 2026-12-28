#pragma once
#ifndef NEWTITLETASK_H
#define NEWTITLETASK_H

#include "atn/Bgm.h"
#include "atn/Camera.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/Light.h"
#include "atn/Task.h"
#include "atn/LoadMotionSet.h"
#include "atn/MindowsScopePtr.h"
#include "atn/RenderConfig.h"
#include "atn/Scene.h"
#include "atn/Vector3.h"
#include "std/vector.h"

class GameLoadBackground;
class GameLoadTask;
class GameSaveBackground;
class MapTask;

namespace atn {
class D2A_Task;
class FadeCapture;
class FadeColor;
}  // namespace atn

// sizeof 0xBC0. Creator 0x80531ED4, constructor 0x80531F48, destructor 0x805327B4, vtable 0x80793A20.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class NewTitleTask : public atn::Task {
public:
    // State of a gimmick that the title changes, sizeof 0x10; line "Gimmick" of title_param%02d.csv (0x80536CAC).
    struct Unk2D0 {
        int mUnk00;  // +0x00, id, 1000 * the first number of the name + the second
        int mUnk04;  // +0x04, third number of the name
        int mUnk08;  // +0x08, state while the title is shown
        int mUnk0C;  // +0x0C, state once the menu is open, 0 for no change
    };

    // Area of the map, sizeof 0x8; line "MapArea" of title_param%02d.csv.
    struct Unk2E4 {
        int mUnk00;    // +0x00, index of the area
        float mUnk04;  // +0x04, speed of the change
    };

    // Camera that the real one follows, sizeof 0x20. The names are from the words of title_param%02d.csv.
    struct CameraParam {
        CameraParam()
            : mPos(0.0f, 0.0f, 0.0f), mTgt(0.0f, 0.0f, 1.0f), mAng(60.0f), mLerpRate(0.075f) {}

        atn::Vector3 mPos;  // +0x00
        atn::Vector3 mTgt;  // +0x0C
        float mAng;         // +0x18
        float mLerpRate;    // +0x1C
    };

    // Render settings of a map, sizeof 0x4C0. NewCampTask::Unk468 has the same members after its camera.
    struct Unk6EC {
        Unk6EC() {}

        void Save();     // inlined in 0x80532ABC, the name is descriptive
        void Restore();  // inlined in 0x80534074, the name is descriptive

        atn::Light mLight;                            // +0x000
        atn::Color mClearColor;                       // +0x044
        unsigned char mUnk054[0x10];                  // +0x054, unknown
        atn::Scene mScene;                            // +0x064
        atn::RenderConfig::Dof mDof;                  // +0x318
        atn::RenderConfig::Bloom mBloom;              // +0x348
        atn::RenderConfig::GodRay mGodRay;            // +0x3C8
        atn::RenderConfig::ColorMatrix mColorMatrix;  // +0x410
        atn::RenderConfig::ShadowParam mShadow;       // +0x460
        atn::RenderConfig::GammaSettings mGamma;      // +0x488
        int mUnk4BC;                                  // +0x4BC, whether layer 4 of atn::RenderManager is drawn
    };

    // The names are descriptive.
    enum State {
        STATE_NONE = 0,
        STATE_LOGO = 1,         // the logos come up
        STATE_MAP = 2,          // change to the map
        STATE_READY = 3,
        STATE_PUSH = 4,         // waits for the button
        STATE_CHECK_FILE = 5,   // looks at the save file
        STATE_FILE_ERROR = 6,   // asks whether the save file is deleted
        STATE_DELETE_FILE = 7,
        STATE_DELETE_BANNER = 8,
        STATE_MENU_IN = 9,
        STATE_MENU_OUT = 10,
        STATE_MENU = 11,
        STATE_DECIDED = 12,
        STATE_13 = 13,
        STATE_LANGUAGE = 14,
        STATE_LOAD = 15,        // MenuLoadTask
        STATE_CREATE = 16,      // 16 to 22 create the save file
        STATE_CHECK_SPACE = 17,
        STATE_WAIT_SPACE = 18,
        STATE_CREATE_FILE = 19,
        STATE_WAIT_FILE = 20,
        STATE_WAIT_BANNER = 21,
        STATE_WAIT_SAVE = 22,
        STATE_SAVE_ERROR = 23,
        STATE_SAVE_ERROR_MENU = 24,
        STATE_END = 25
    };

    static NewTitleTask* SetTask(atn::Task* parent, int arg1);  // 0x80531ED4

    NewTitleTask(atn::Task* parent, int arg1);
    virtual ~NewTitleTask();     // slot 0, 0x805327B4
    virtual bool Query();        // slot 1, 0x80532ABC
    virtual void LoopExecute();  // slot 2, 0x80534074
    virtual void Draw();         // slot 3, 0x805363F8

    int fn_80533A2C(int num, int direction);  // 0x80533A2C: moves the cursor, up and down or (1) left and right
    void SetState(int state);                 // 0x80533BE0, name descriptive: changes the state
    void SetButtonUv();                       // inlined in 0x80534074, the name is descriptive
    void fn_80536CAC();                       // 0x80536CAC: reads title_param%02d.csv

    atn::D2A_Task* mUnk48;           // +0x48, /data/d2anime/title_logo_laststory.d2a
    atn::D2A_Task* mUnk4C;           // +0x4C, /data/d2anime/title_logo_laststory_cl.d2a
    atn::D2A_Task* mUnk50;           // +0x50, /data/d2anime/title_logo_nm.d2a
    atn::D2A_Task* mUnk54;           // +0x54, /data/d2anime/title_logo_laststory_push_op.d2a
    atn::D2A_Task* mUnk58;           // +0x58, /data/d2anime/title_logo_laststory_push_loop.d2a
    atn::D2A_Task* mUnk5C;           // +0x5C, 0x80531F9C
    atn::D2A_Task* mUnk60;           // +0x60, /data/d2anime/title_cursor.d2a
    atn::Camera mUnk64;              // +0x64
    MapTask* mUnk258;                // +0x258, 0x80531FA8
    MapTask* mUnk25C;                // +0x25C, 0x80533520
    int mUnk260;                     // +0x260, 0x80531FB0
    int mUnk264;                     // +0x264, 0x80531FB4
    atn::Bgm mUnk268;                // +0x268, music of the logos
    atn::Bgm mUnk27C;                // +0x27C, music of the title
    atn::EfpFile mUnk290;            // +0x290, constructed at 0x80531FC8
    atn::EfpFile mUnk29C;            // +0x29C, constructed at 0x80531FD0
    int mUnk2A8;                     // +0x2A8, 0x80532014
    int mState;                      // +0x2AC, a State
    int mUnk2B0;                     // +0x2B0, the last state
    int mUnk2B4;                     // +0x2B4, choice of the menu: 0 new game, 1 load, 2 multiplayer
    int mUnk2B8;                     // +0x2B8, cursor
    int mUnk2BC;                     // +0x2BC, 0x80532024
    int mUnk2C0;                     // +0x2C0, frames in this state
    int mUnk2C4;                     // +0x2C4, there is no save data
    atn::FadeColor* mUnk2C8;         // +0x2C8, 0x8053202C
    atn::FadeCapture* mUnk2CC;       // +0x2CC, 0x80532524
    std::vector<Unk2D0> mUnk2D0;     // +0x2D0
    int mUnk2DC;                     // +0x2DC, changes between the areas of mMapArea
    int mUnk2E0;                     // +0x2E0, area in mMapArea
    std::vector<Unk2E4> mMapArea;    // +0x2E4
    float mUnk2F0;                   // +0x2F0, 0x805335A4
    float mUnk2F4;                   // +0x2F4, 0x805335C4
    float mUnk2F8;                   // +0x2F8, 0x805335E4
    float mUnk2FC;                   // +0x2FC, 0x80533604
    float mUnk300;                   // +0x300, 0x80533624
    float mUnk304;                   // +0x304, 0x8053363C
    unsigned char mUnk308[0xC];      // +0x308, unknown
    atn::MindowsScopePtr mUnk314;    // +0x314, destroyed at 0x805329C0
    int mFreeCamera;                 // +0x318, debug label "FreeCamera"
    atn::Vector3 mCameraPos;         // +0x31C, debug label "CameraPos"
    atn::Vector3 mCameraTarget;      // +0x328, debug label "CameraTarget"
    atn::Vector3 mUnk334;            // +0x334
    float mCameraAngle;              // +0x340, debug label "CameraAngle"
    float mAspectOfs;                // +0x344, debug label "AspectOfs"
    CameraParam mUnk348;             // +0x348, while the logos are shown
    CameraParam mUnk368;             // +0x368, title, at once
    CameraParam mUnk388;             // +0x388, title, coming from the menu
    CameraParam mUnk3A8;             // +0x3A8, menu
    CameraParam mUnk3C8;             // +0x3C8, after the choice
    CameraParam* mUnk3E8;            // +0x3E8, one of the five
    atn::RenderConfig::DamageEffect mUnk3EC;  // +0x3EC, effect for the logos
    atn::RenderConfig::DamageEffect mDamageEff;  // +0x410, effect for the title; mZoom is "Damage Zoom" in the debug menu
    atn::RenderConfig::DamageEffect* mUnk434;  // +0x434, one of the two
    atn::LH_Binary mUnk438;          // +0x438, constructed at 0x8053216C
    CameraParam mStart;              // +0x440, "Start" in title_param%02d.csv
    CameraParam mEnd;                // +0x460, "End"
    CameraParam mLoad;               // +0x480, "Load"
    char mUnk4A0[0x100];             // +0x4A0, file name of the map
    char mUnk5A0[0x100];             // +0x5A0, layout file name, 0x80532EB0
    atn::MotionSetRefHolder mUnk6A0; // +0x6A0, preload/title%02d.pk; the class is used for all .pk files
    int mStopTime;                   // +0x6A4, debug label "StopTime"
    unsigned char mUnk6A8[0x18];     // +0x6A8, unknown
    signed char mUnk6C0[0x20];       // +0x6C0, start of a save file, read by 0x803CE448 (see GameSaveBackground +0x180)
    GameLoadBackground* mUnk6E0;     // +0x6E0, 0x805321F8
    GameLoadTask* mUnk6E4;           // +0x6E4, 0x80532B4C
    GameSaveBackground* mUnk6E8;     // +0x6E8, 0x805321FC
    Unk6EC mUnk6EC;                  // +0x6EC, settings of mUnk258, set when the logos are over
    int mUnkBAC;                     // +0xBAC, frames that the buttons of mUnkBB0 are down
    int mUnkBB0;                     // +0xBB0, shows Config::mUnk1F4
    unsigned char mUnkBB4[0xC];      // +0xBB4, unknown
};

#endif  // NEWTITLETASK_H
