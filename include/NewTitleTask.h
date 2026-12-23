#pragma once
#ifndef NEWTITLETASK_H
#define NEWTITLETASK_H

#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/Matrix3x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/Vector4.h"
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
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk2D0;
    struct Unk2E4;
    struct Unk3E8;
    struct Unk434;

    // sizeof 0x20.
    struct Unk348 {
        atn::Vector3 mUnk00;  // +0x00, 0x80532738
        atn::Vector3 mUnk0C;  // +0x0C, 0x80532740
        float mUnk18;         // +0x18, 0x80532094
        float mUnk1C;         // +0x1C, 0x80532098
    };

    // sizeof 0x20.
    struct Unk440 {
        atn::Vector3 mUnk00;  // +0x00, 0x80532EC4
        atn::Vector3 mUnk0C;  // +0x0C, 0x80532ED0
        float mUnk18;         // +0x18, 0x805321AC
        float mUnk1C;         // +0x1C, 0x805321B0
    };

    static NewTitleTask* SetTask(atn::Task* parent, int arg1);  // 0x80531ED4

    NewTitleTask(atn::Task* parent, int arg1);
    virtual ~NewTitleTask();     // slot 0, 0x805327B4
    virtual bool Query();        // slot 1, 0x80532ABC
    virtual void LoopExecute();  // slot 2, 0x80534074
    virtual void Draw();         // slot 3, 0x805363F8

    atn::D2A_Task* mUnk48;           // +0x48, /data/d2anime/title_logo_laststory.d2a
    atn::D2A_Task* mUnk4C;           // +0x4C, /data/d2anime/title_logo_laststory_cl.d2a
    atn::D2A_Task* mUnk50;           // +0x50, /data/d2anime/title_logo_nm.d2a
    atn::D2A_Task* mUnk54;           // +0x54, /data/d2anime/title_logo_laststory_push_op.d2a
    atn::D2A_Task* mUnk58;           // +0x58, /data/d2anime/title_logo_laststory_push_loop.d2a
    atn::D2A_Task* mUnk5C;           // +0x5C, 0x80531F9C
    atn::D2A_Task* mUnk60;           // +0x60, /data/d2anime/title_cursor.d2a
    unsigned char mUnk64[0x1F4];     // +0x64, an atn::Camera (0x1F4 bytes, set up like the one of 0x8004B290 at 0x80536130)
    MapTask* mUnk258;                // +0x258, 0x80531FA8
    MapTask* mUnk25C;                // +0x25C, 0x80533520
    int mUnk260;                     // +0x260, 0x80531FB0
    int mUnk264;                     // +0x264, 0x80531FB4
    unsigned char mUnk268[2][0x14];  // +0x268, two music players like those of GameBgm (0x14 bytes, constructor 0x8004AD9C), 0x80531FB8 and 0x80531FC0
    atn::EfpFile mUnk290;            // +0x290, constructed at 0x80531FC8
    atn::EfpFile mUnk29C;            // +0x29C, constructed at 0x80531FD0
    int mUnk2A8;                     // +0x2A8, 0x80532014
    int mUnk2AC;                     // +0x2AC, 0x80532018
    int mUnk2B0;                     // +0x2B0, 0x8053201C
    int mUnk2B4;                     // +0x2B4, 0x805352E0
    int mUnk2B8;                     // +0x2B8, 0x80532020
    int mUnk2BC;                     // +0x2BC, 0x80532024
    int mUnk2C0;                     // +0x2C0, 0x80533CA4
    int mUnk2C4;                     // +0x2C4, 0x80532028
    atn::FadeColor* mUnk2C8;         // +0x2C8, 0x8053202C
    atn::FadeCapture* mUnk2CC;       // +0x2CC, 0x80532524
    std::vector<Unk2D0> mUnk2D0;     // +0x2D0, destroyed at 0x80532A18, element type unknown (stride 0x10)
    int mUnk2DC;                     // +0x2DC, 0x805324B0
    int mUnk2E0;                     // +0x2E0, 0x805324B4
    std::vector<Unk2E4> mUnk2E4;     // +0x2E4, destroyed at 0x805329EC, element type unknown (stride 0x8)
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
    float mUnk334;                   // +0x334, 0x80532068
    float mUnk338;                   // +0x338, 0x8053206C
    float mUnk33C;                   // +0x33C, 0x80532070
    float mCameraAngle;              // +0x340, debug label "CameraAngle"
    float mAspectOfs;                // +0x344, debug label "AspectOfs"
    Unk348 mUnk348[5];               // +0x348, elements of 0x20 bytes
    Unk3E8* mUnk3E8;                 // +0x3E8, 0x80532F80
    int mUnk3EC;                     // +0x3EC, 0x8053211C
    int mUnk3F0;                     // +0x3F0, 0x80532120
    float mUnk3F4;                   // +0x3F4, 0x80532124
    float mUnk3F8;                   // +0x3F8, 0x80532128
    float mUnk3FC;                   // +0x3FC, 0x8053212C
    float mUnk400;                   // +0x400, 0x80532130
    float mUnk404;                   // +0x404, 0x80532134
    float mUnk408;                   // +0x408, 0x80532138
    float mUnk40C;                   // +0x40C, 0x8053213C
    int mUnk410;                     // +0x410, 0x80532140
    int mUnk414;                     // +0x414, 0x80532144
    float mUnk418;                   // +0x418, 0x80532148
    float mUnk41C;                   // +0x41C, 0x8053214C
    float mUnk420;                   // +0x420, 0x80532154
    float mUnk424;                   // +0x424, 0x8053215C
    float mUnk428;                   // +0x428, 0x80532160
    float mUnk42C;                   // +0x42C, 0x80532164
    float mDamageZoom;               // +0x430, debug label "Damage Zoom"
    Unk434* mUnk434;                 // +0x434, 0x80532654
    atn::LH_Binary mUnk438;          // +0x438, constructed at 0x8053216C
    Unk440 mUnk440[3];               // +0x440, elements of 0x20 bytes
    char mUnk4A0[0x100];             // +0x4A0, text buffer, 0x80532E94
    char mUnk5A0[0x100];             // +0x5A0, layout file name, 0x80532EB0
    int mUnk6A0;                     // +0x6A0, 0x805321F4
    int mStopTime;                   // +0x6A4, debug label "StopTime"
    unsigned char mUnk6A8[0x18];     // +0x6A8, unknown
    unsigned char mUnk6C0[32];       // +0x6C0, start of a save file, read by 0x803CE448 (see GameSaveBackground +0x180)
    GameLoadBackground* mUnk6E0;     // +0x6E0, 0x805321F8
    GameLoadTask* mUnk6E4;           // +0x6E4, 0x80532B4C
    GameSaveBackground* mUnk6E8;     // +0x6E8, 0x805321FC
    unsigned char mUnk6EC[0x64];     // +0x6EC, constructed by 0x80079044 at 0x80532200, type unknown
    unsigned char mUnk750[0x2B4];    // +0x750, an atn::Scene (0x2B4 bytes, constructed by 0x800C1A1C at 0x80532208)
    int mUnkA04;                     // +0xA04, 0x80532240
    int mUnkA08;                     // +0xA08, 0x80532244
    int mUnkA0C;                     // +0xA0C, 0x80532248
    int mUnkA10;                     // +0xA10, 0x8053224C
    float mUnkA14;                   // +0xA14, 0x80532250
    float mUnkA18;                   // +0xA18, 0x80532254
    float mUnkA1C;                   // +0xA1C, 0x80532258
    float mUnkA20;                   // +0xA20, 0x8053225C
    int mUnkA24;                     // +0xA24, 0x80532260
    int mUnkA28;                     // +0xA28, 0x80532264
    float mUnkA2C;                   // +0xA2C, 0x80532268
    float mUnkA30;                   // +0xA30, 0x8053226C
    int mUnkA34;                     // +0xA34, 0x80532270
    int mUnkA38;                     // +0xA38, 0x80532274
    int mUnkA3C;                     // +0xA3C, 0x80532278
    int mUnkA40;                     // +0xA40, 0x8053227C
    int mUnkA44;                     // +0xA44, 0x80532280
    float mUnkA48;                   // +0xA48, 0x80532284
    float mUnkA4C;                   // +0xA4C, 0x80532288
    float mUnkA50;                   // +0xA50, 0x8053228C
    float mUnkA54;                   // +0xA54, 0x80532290
    float mUnkA58;                   // +0xA58, 0x80532294
    float mUnkA5C;                   // +0xA5C, 0x80532298
    float mUnkA60;                   // +0xA60, 0x805322A0
    float mUnkA64;                   // +0xA64, 0x8053229C
    float mUnkA68;                   // +0xA68, 0x805322A4
    float mUnkA6C;                   // +0xA6C, 0x805322B8
    float mUnkA70;                   // +0xA70, 0x805322BC
    float mUnkA74;                   // +0xA74, 0x805322C0
    float mUnkA78;                   // +0xA78, 0x805322C4
    float mUnkA7C;                   // +0xA7C, 0x805322D8
    float mUnkA80;                   // +0xA80, 0x805322DC
    float mUnkA84;                   // +0xA84, 0x805322E0
    float mUnkA88;                   // +0xA88, 0x805322E4
    float mUnkA8C;                   // +0xA8C, 0x805323C0
    float mUnkA90;                   // +0xA90, 0x805323C4
    float mUnkA94;                   // +0xA94, 0x805323C8
    float mUnkA98;                   // +0xA98, 0x805323CC
    int mUnkA9C;                     // +0xA9C, 0x805323D0
    int mUnkAA0;                     // +0xAA0, 0x805323D4
    int mUnkAA4;                     // +0xAA4, 0x805323D8
    int mUnkAA8;                     // +0xAA8, 0x805323DC
    int mUnkAAC;                     // +0xAAC, 0x805323E0
    int mUnkAB0;                     // +0xAB0, 0x805323E4
    int mUnkAB4;                     // +0xAB4, 0x805323E8
    int mUnkAB8;                     // +0xAB8, 0x805323EC
    int mUnkABC;                     // +0xABC, 0x805323F0
    int mUnkAC0;                     // +0xAC0, 0x805323F4
    int mUnkAC4;                     // +0xAC4, 0x805323F8
    int mUnkAC8;                     // +0xAC8, 0x805323FC
    int mUnkACC;                     // +0xACC, 0x80532400
    float mUnkAD0;                   // +0xAD0, 0x80532404
    float mUnkAD4;                   // +0xAD4, 0x80532408
    float mUnkAD8;                   // +0xAD8, 0x8053240C
    float mUnkADC;                   // +0xADC, 0x80532410
    float mUnkAE0;                   // +0xAE0, 0x80532414
    float mUnkAE4;                   // +0xAE4, 0x80532418
    float mUnkAE8;                   // +0xAE8, 0x8053241C
    float mUnkAEC;                   // +0xAEC, 0x80532420
    float mUnkAF0;                   // +0xAF0, 0x80532424
    float mUnkAF4;                   // +0xAF4, 0x80532428
    float mUnkAF8;                   // +0xAF8, 0x8053242C
    int mUnkAFC;                     // +0xAFC, 0x80532430
    atn::Matrix3x4 mUnkB00;          // +0xB00, copied at 0x80532350
    atn::Vector4 mUnkB30;            // +0xB30, copied at 0x805323B8, four floats
    int mUnkB40;                     // +0xB40, 0x80532434
    int mUnkB44;                     // +0xB44, 0x80532438
    float mUnkB48;                   // +0xB48, 0x8053243C
    int mUnkB4C;                     // +0xB4C, 0x80532440
    int mUnkB50;                     // +0xB50, 0x80532444
    float mUnkB54;                   // +0xB54, 0x80532448
    float mUnkB58;                   // +0xB58, 0x8053244C
    float mUnkB5C;                   // +0xB5C, 0x80532450
    float mUnkB60;                   // +0xB60, 0x80532454
    float mUnkB64;                   // +0xB64, 0x80532458
    atn::Vector3 mUnkB68;            // +0xB68, 0x8053247C
    int mUnkB74;                     // +0xB74, 0x8053347C
    int mUnkB78;                     // +0xB78, 0x80533484
    float mUnkB7C;                   // +0xB7C, 0x8053348C
    int mUnkB80;                     // +0xB80, 0x8053349C
    int mUnkB84;                     // +0xB84, 0x80533498
    int mUnkB88;                     // +0xB88, 0x805334AC
    int mUnkB8C;                     // +0xB8C, 0x805334A8
    int mUnkB90;                     // +0xB90, 0x805334BC
    int mUnkB94;                     // +0xB94, 0x805334B8
    int mUnkB98;                     // +0xB98, 0x805334CC
    int mUnkB9C;                     // +0xB9C, 0x805334C8
    float mUnkBA0;                   // +0xBA0, 0x805334D4
    float mUnkBA4;                   // +0xBA4, 0x805334DC
    int mUnkBA8;                     // +0xBA8, 0x805334F4
    int mUnkBAC;                     // +0xBAC, 0x80532498
    int mUnkBB0;                     // +0xBB0, 0x805324A4
    unsigned char mUnkBB4[0xC];      // +0xBB4, unknown
};

#endif  // NEWTITLETASK_H
