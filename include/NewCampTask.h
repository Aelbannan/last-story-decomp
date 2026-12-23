#pragma once
#ifndef NEWCAMPTASK_H
#define NEWCAMPTASK_H

#include "atn/LH_Binary.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SoundHandle.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "std/vector.h"

class CosEditProtector;
class MapTask;
class NewCampPartsBase;
class NewCampPartsGmk;
class NewCampPartsHint;
class NewCampPartsItem;
class NewCampPartsMapSelect;
class NewCampPartsOption;
class NewCampPartsStatus;
class NewCampPartsTop;

namespace atn {
class FadeColor;
class ModelBase;
}  // namespace atn

// sizeof 0x1380. Creator 0x8052A88C, constructor 0x8052A8F0, destructor 0x8052B014, vtable 0x80793830.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class NewCampTask : public atn::Task {
public:
    // sizeof 0x14, constructor 0x8052ACAC. The name is from LastWorld_tools.rso; that it is this type is an inference.
    struct OpenOption {
        OpenOption() : mUnk00(0), mUnk04(-1), mUnk08(-1), mUnk0C(-1), mUnk10(-1) {}  // 0x8052ACAC

        int mUnk00;  // +0x00, starts as 0
        int mUnk04;  // +0x04, starts as -1
        int mUnk08;  // +0x08, starts as -1
        int mUnk0C;  // +0x0C, starts as -1
        int mUnk10;  // +0x10, starts as -1
    };

    // Camera, scene and render settings of one map, sizeof 0x6B4, constructor 0x8052ACDC.
    struct Unk468 {
        unsigned char mUnk00[0x1F4];   // +0x00, an atn::Camera (0x8052ACFC)
        unsigned char mUnk1F4[0x64];   // +0x1F4, constructed by 0x80079044
        unsigned char mUnk258[0x2B4];  // +0x258, an atn::Scene (0x8052AD0C)
        unsigned char mUnk50C[0x1A8];  // +0x50C, render settings (0x8052AD4C)
    };

    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk11F4;
    struct Unk12B0;
    struct Unk12C0;
    struct Unk134C;

    explicit NewCampTask(atn::Task* parent);
    virtual ~NewCampTask();      // slot 0, 0x8052B014
    virtual bool Query();        // slot 1, 0x8052B190
    virtual void LoopExecute();  // slot 2, 0x8052BD00
    virtual void Draw();         // slot 3, 0x8052C0F4

    void fn_8052C9C8();
    void fn_8052CA70();
    void fn_8052DEF0(int page);  // changes the current page
    void fn_80530178();
    void fn_80530330(atn::Vector3 a, atn::Vector3 b);  // sets mUnk12D4 and mUnk12E0 at once
    void fn_80530CD4(int frame);  // starts the fade mUnk64
    void fn_80530D34(int arg0);
    void fn_80530D8C(int no, atn::ModelBase* model);

    // Inlined in 0x8051D868; the names are descriptive.
    void SetUnk12D4(atn::Vector3 value) { mUnk12D4 = value; }
    void SetUnk12E0(atn::Vector3 value) { mUnk12E0 = value; }

    OpenOption mUnk48;                // +0x48, constructed at 0x8052A920
    int mUnk5C;                       // +0x5C, 0x8052A928
    int mUnk60;                       // +0x60, 0x8052A934
    atn::FadeColor* mUnk64;           // +0x64, 0x8052AC78
    unsigned char mUnk68[0x4];        // +0x68, unknown
    unsigned char mUnk6C[0x1F4];      // +0x6C, an atn::Camera (0x1F4 bytes, set up like the one of 0x8004B290 at 0x8052A8F0)
    unsigned char mUnk260[0x1F4];     // +0x260, an atn::Camera (0x1F4 bytes, set up like the one of 0x8004B290 at 0x8052A8F0)
    int mUnk454;                      // +0x454, 0x8052A95C
    float mUnk458;                    // +0x458, 0x8052A960
    float mUnk45C;                    // +0x45C, 0x8052A964
    MapTask* mUnk460;                 // +0x460, 0x8052AB94
    int mUnk464;                      // +0x464, 0x8052A968
    Unk468 mUnk468[2];                // +0x468, constructed at 0x8052A96C
    NewCampPartsTop* mUnk11D0;        // +0x11D0, 0x8052ABB4
    NewCampPartsStatus* mUnk11D4;     // +0x11D4, 0x8052ABC8
    NewCampPartsMapSelect* mUnk11D8;  // +0x11D8, 0x8052ABDC
    NewCampPartsItem* mUnk11DC;       // +0x11DC, 0x8052ABF0
    NewCampPartsOption* mUnk11E0;     // +0x11E0, 0x8052AC04
    CosEditProtector* mUnk11E4;       // +0x11E4, 0x8052AC18
    NewCampPartsHint* mUnk11E8;       // +0x11E8, 0x8052AC40
    NewCampPartsGmk* mUnk11EC;        // +0x11EC, 0x8052AC2C
    NewCampPartsBase* mUnk11F0;       // +0x11F0, current page (0x8050FD24)
    Unk11F4* mUnk11F4;                // +0x11F4, 0x8052A984
    int mUnk11F8;                     // +0x11F8, 0x8052A98C
    atn::Vector3 mUnk11FC;            // +0x11FC, constructed at 0x8052A994
    atn::Vector3 mUnk1208;            // +0x1208, constructed at 0x8052A9A8
    float mCamAng;                    // +0x1214, debug label "CamAng"
    atn::MindowsScopePtr mUnk1218;    // +0x1218, constructed at 0x8052A9BC
    int mFreeCamera;                  // +0x121C, debug label "FreeCamera"
    int mDispLocId;                   // +0x1220, debug label "DispLocId"
    unsigned char mUnk1224[0x88];     // +0x1224, constructed by 0x8052AFAC
    int mUnk12AC;                     // +0x12AC, 0x8052A9D8
    std::vector<Unk12B0> mUnk12B0;    // +0x12B0, destroyed at 0x8052B0D4, element type unknown
    unsigned char mUnk12BC[0x4];      // +0x12BC, unknown
    std::vector<Unk12C0> mUnk12C0;    // +0x12C0, destroyed at 0x8052B0A8, element type unknown
    unsigned char mUnk12CC[0x4];      // +0x12CC, unknown
    float mUnk12D0;                   // +0x12D0, 0x8052A9EC
    atn::Vector3 mUnk12D4;            // +0x12D4, 0x80530248
    atn::Vector3 mUnk12E0;            // +0x12E0, 0x8053025C
    atn::Vector3 mUnk12EC;            // +0x12EC, 0x80530228
    atn::Vector3 mUnk12F8;            // +0x12F8, 0x80530238
    int mUnk1304;                     // +0x1304, 0x8052AA24
    int mUnk1308;                     // +0x1308, 0x8052AA2C
    unsigned char mUnk130C[0x4];      // +0x130C, unknown
    int mUnk1310;                     // +0x1310, 0x8052D288
    int mUnk1314;                     // +0x1314, 0x8053045C
    float mUnk1318;                   // +0x1318, 0x8053046C
    float mUnk131C;                   // +0x131C, 0x80530468
    float mUnk1320;                   // +0x1320, 0x8053047C
    float mUnk1324;                   // +0x1324, 0x80530478
    float mUnk1328;                   // +0x1328, 0x80530484
    float mUnk132C;                   // +0x132C, 0x8053048C
    float mUnk1330;                   // +0x1330, 0x80530494
    atn::LH_Binary mUnk1334;          // +0x1334, constructed at 0x8052AA38
    int mUnk133C;                     // +0x133C, 0x8052AA3C
    atn::SoundHandle mUnk1340;        // +0x1340, constructed at 0x8052AA44
    atn::LH_Binary mUnk1344;          // +0x1344, constructed at 0x8052AA4C
    Unk134C* mUnk134C;                // +0x134C, counted reference to a loaded file (0x803BF818)
    int mUnlockMapAll;                // +0x1350, debug label "UnlockMapAll"
    int mBackType;                    // +0x1354, debug label "BackType"
    int mUnk1358;                     // +0x1358, 0x8052AA78
    int mInfoOnTime;                  // +0x135C, debug label "InfoOnTime"
    int mUnk1360;                     // +0x1360, 0x8052AC84
    int mMapLinkDebug;                // +0x1364, debug label "MapLinkDebug"
    float mCameraSpeed;               // +0x1368, debug label "CameraSpeed"
    int mUnk136C;                     // +0x136C, 0x8052AA88
    atn::Vector3 mCameraOfsAspect43;  // +0x1370, debug label "CameraOfs(Aspect4:3)"
    unsigned char mUnk137C[0x4];      // +0x137C, unknown
};

#endif  // NEWCAMPTASK_H
