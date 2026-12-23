#pragma once
#ifndef GMK_BAT_H
#define GMK_BAT_H

#include "GimmickCommon.h"
#include "atn/SimpleArray.h"
#include "gs/GimmickPoint.h"

namespace gmk {

// sizeof 0x110 (allocation in 0x80402978). Vtable 0x8078D1F8.
// Group of bats that fly up together.
class Bat : public GimmickCommon {
public:
    // sizeof 0x42C. Constructor 0x80403B58.
    struct Unit {
        Unit();

        int mUnk00;            // +0x00
        int mUnk04;            // +0x04
        int mUnk08;            // +0x08
        unsigned int mUnk0C;            // +0x0C
        atn::Model mModel;     // +0x10
        atn::Vector3 mUnk3E0;  // +0x3E0
        atn::Vector3 mUnk3EC;  // +0x3EC
        atn::Vector3 mUnk3F8;  // +0x3F8
        atn::Vector3 mUnk404;  // +0x404
        atn::Vector3 mUnk410;  // +0x410
        atn::Vector3 mUnk41C;  // +0x41C
        float mUnk428;         // +0x428
    };

    Bat(atn::Task* parent, const gs::GimmickPoint* point)
        : GimmickCommon(parent, point->mGimmickId, point->mNo), mUnkFC(10), mUnk100(0), mPoint(point) {
        mPosition = point->mPosition;
        mRotation.y = point->mRotationY;
    }
    virtual ~Bat();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void Slot6();
    virtual int ScriptTrigger(ScriptParam* param);

    static Bat* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x80402978

private:
    int mUnkF4;                      // +0xF4
    unsigned char mUnkF8;            // +0xF8
    int mUnkFC;                      // +0xFC, 10
    int mUnk100;                     // +0x100
    const gs::GimmickPoint* mPoint;  // +0x104
    atn::SimpleArray<Unit> mUnits;   // +0x108
};

}  // namespace gmk

#endif  // GMK_BAT_H
