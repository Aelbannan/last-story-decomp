#pragma once
#ifndef GMK_CHICKENMANAGER_H
#define GMK_CHICKENMANAGER_H

#include "GimmickCommon.h"
#include "atn/SimpleArray.h"
#include "atn/SoundHandle.h"
#include "gs/GimmickPoint.h"

namespace gmk {

// sizeof 0x648 (allocation in 0x8040D1D0). Vtable 0x8078D500.
class ChickenManager : public GimmickCommon {
public:
    // sizeof 0x434. Constructor 0x8040B560, destructor 0x8040B60C.
    struct Unit {
        Unit();
        ~Unit();

        int mUnk00;                // +0x00
        atn::Model mModel;         // +0x04
        atn::Vector3 mPosition;    // +0x3D4
        float mUnk3E0;             // +0x3E0
        float mUnk3E4;             // +0x3E4
        float mUnk3E8;             // +0x3E8
        float mUnk3EC;             // +0x3EC
        float mUnk3F0;             // +0x3F0
        float mUnk3F4;             // +0x3F4
        float mUnk3F8;             // +0x3F8
        float mUnk3FC;             // +0x3FC
        float mUnk400;             // +0x400
        atn::Vector3 mUnk404;      // +0x404
        float mUnk410;             // +0x410
        float mUnk414;             // +0x414
        int mUnk418;               // +0x418
        int mUnk41C;               // +0x41C
        int mUnk420;               // +0x420
        int mUnk424;               // +0x424
        int mUnk428;               // +0x428, 3
        int mUnk42C;               // +0x42C
        bool mUnk430;              // +0x430
        bool mUnk431;              // +0x431
        unsigned char mUnk432[2];  // +0x432, unknown
    };

    ChickenManager(atn::Task* parent, const gs::GimmickPoint* point);  // 0x8040D244
    virtual ~ChickenManager();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void Slot6();

    static ChickenManager* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x8040D1D0

private:
    bool mUnkF4;                     // +0xF4
    char mModelName[256];            // +0xF5
    char mMotionName[4][256];        // +0x1F5
    int mMotionNo[4];                // +0x5F8
    atn::SimpleArray<Unit> mUnits;   // +0x608
    int mUnk610;                     // +0x610
    unsigned char mUnk614[0xc];      // +0x614, unknown
    atn::Vector3 mUnk620;            // +0x620
    float mUnk62C;                   // +0x62C
    const gs::GimmickPoint* mPoint;  // +0x630
    int mUnk634;                     // +0x634
    atn::SoundHandle mUnk638;        // +0x638
    float mUnk63C;                   // +0x63C
    int mUnk640;                     // +0x640
    int mUnk644;                     // +0x644
};

}  // namespace gmk

#endif  // GMK_CHICKENMANAGER_H
