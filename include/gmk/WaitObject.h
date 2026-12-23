#pragma once
#ifndef GMK_WAITOBJECT_H
#define GMK_WAITOBJECT_H

#include "GimmickCommon.h"
#include "atn/EfpFile.h"
#include "gs/GimmickPoint.h"

#include <string.h>

namespace atn {
class ColliBase;
class ColliObject;
}  // namespace atn

namespace gmk {

// sizeof 0x818 (allocation in 0x80418EAC). Vtable 0x8078DC88.
class WaitObject : public GimmickCommon {
public:
    // sizeof 0x28.
    struct Unk51C {
        Unk51C()
            : mUnk00(0),
              mUnk04(0.0f),
              mUnk08(1),
              mUnk09(1),
              mUnk0C(0.0f),
              mUnk10(0),
              mColli(0),
              mUnk18(0.0f, 0.0f, 0.0f),
              mUnk24(0.0f) {}

        int mUnk00;              // +0x00
        float mUnk04;            // +0x04
        unsigned char mUnk08;    // +0x08, 1
        unsigned char mUnk09;    // +0x09, 1
        float mUnk0C;            // +0x0C
        int mUnk10;              // +0x10
        atn::ColliBase* mColli;  // +0x14, owned
        atn::Vector3 mUnk18;     // +0x18
        float mUnk24;            // +0x24
    };

    // sizeof 0x1C.
    struct Unk638 {
        // sizeof 0x14. The constructor clears it with one memset.
        struct Values {
            float mUnk00;  // +0x00
            float mUnk04;  // +0x04
            float mUnk08;  // +0x08
            int mUnk0C;    // +0x0C
            int mUnk10;    // +0x10
        };

        Unk638() : mState(0), mUnk01(0), mType(0) { memset(&mValues, 0, sizeof(mValues)); }

        char mState;     // +0x00, state the row belongs to
        char mUnk01;     // +0x01
        int mType;       // +0x04, 4: Slot22 is true, 5: Slot18 gives the collision
        Values mValues;  // +0x08
    };

    WaitObject(atn::Task* parent, int id, int no);  // 0x80419010
    virtual ~WaitObject();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual atn::Model* GetCurrentModel();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual int Slot15(GimmickDamageParam* param);
    virtual bool Slot16(const atn::Vector3& position, const atn::Vector3& direction, int arg);
    virtual void Slot17(atn::Task* chara);
    virtual atn::ColliBase* Slot18();
    virtual atn::Vector3 Slot19();
    virtual float Slot20();
    virtual int Slot21();
    virtual bool Slot22();
    virtual void Slot25(atn::MindowsFolder* folder);
    virtual void Slot26(int state);

    static WaitObject* SetTask(atn::Task* parent, int id, int no);  // 0x80418EAC
    static WaitObject* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x80418F30

    // Inlined at 0x80176070, the names are descriptive.
    bool IsStateIndex(int state) const { return 0 <= state && state < 7; }
    int fn_80176070() const { return IsStateIndex(mState) ? (mUnk51C[mState].mUnk10 >> 6) & 1 : 0; }

private:
    atn::Model mModel;               // +0xF4
    atn::ColliObject* mColli;        // +0x4C4, owned
    atn::EfpFile mUnk4C8[7];         // +0x4C8
    Unk51C mUnk51C[7];               // +0x51C
    unsigned int mUnk634;                     // +0x634, number of elements used in mUnk638
    Unk638 mUnk638[16];              // +0x638
    int mUnk7F8;                     // +0x7F8
    atn::Vector3 mUnk7FC;            // +0x7FC
    atn::Vector3 mUnk808;            // +0x808
    const gs::GimmickPoint* mPoint;  // +0x814, only set by the SetTask that takes a point
};

}  // namespace gmk

#endif  // GMK_WAITOBJECT_H
