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
    // sizeof 0x42C. Constructor 0x80403B58, destructor 0x80402A40.
    struct Unit {
        Unit();

        void (Bat::*mFunc)(int);  // +0x00
        unsigned int mUnk0C;      // +0x0C
        atn::Model mModel;        // +0x10
        atn::Vector3 mUnk3E0;     // +0x3E0
        atn::Vector3 mUnk3EC;     // +0x3EC
        atn::Vector3 mUnk3F8;     // +0x3F8
        atn::Vector3 mUnk404;     // +0x404
        atn::Vector3 mUnk410;     // +0x410
        float mUnk41C;            // +0x41C
        float mUnk420;            // +0x420
        float mUnk424;            // +0x424
        float mUnk428;            // +0x428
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
    // Inlined in 0x80402B24; the name is descriptive.
    bool IsLoading() {
        if (CheckCommonState() != 0) {
            return true;
        }
        for (int i = 0; i < mUnkF4; i++) {
            if (mUnits[i].mModel.IsLoading() != 0) {
                return true;
            }
        }
        return false;
    }
    void fn_80403308();
    void UpdateModel(int index);  // inlined in 0x80403308, the name is descriptive
    void fn_80403BF4(int index);
    void fn_80403BF8(int index);
    void fn_80403BFC(int index);
    void StartNext(int index);  // inlined in 0x80403BFC, the name is descriptive
    void fn_80404064(int index);
    void fn_80404290(int index);

    int mUnkF4;                      // +0xF4
    unsigned char mUnkF8;            // +0xF8
    int mUnkFC;                      // +0xFC, 10
    int mUnk100;                     // +0x100
    const gs::GimmickPoint* mPoint;  // +0x104
    atn::SimpleArray<Unit> mUnits;   // +0x108
};

}  // namespace gmk

#endif  // GMK_BAT_H
