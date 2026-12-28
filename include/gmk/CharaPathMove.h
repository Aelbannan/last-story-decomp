#pragma once
#ifndef GMK_CHARAPATHMOVE_H
#define GMK_CHARAPATHMOVE_H

#include "GimmickCommon.h"
#include "atn/NaturalCubicCurve.h"
#include "Event/CommonData.h"
#include "gmk/GmkChara.h"
#include "std/vector.h"

namespace gmk {

// sizeof 0x1A0 (allocation in 0x8043D594). Vtable 0x8078F178.
class CharaPathMove : public GimmickCommon {
public:
    // Character on the path, a line CHARA of the file. sizeof 0x30 (allocation in 0x8043DE34). The name is descriptive.
    struct PathChara {
        PathChara(CharaPathMove* owner)
            : mOwner(owner), mUnk04(0), mChara(0), mUnk0C(atn::constant::VEC3_ZERO), mUnk18(atn::constant::VEC3_ZERO), mSpeed(0.2f),
              mUnk28(0), mUnk2C(0) {}

        // Descriptive name; inlined in Query (0x8043D940).
        bool IsLoading() {
            if (mChara != 0 && mChara->IsQueriedTask()) {
                mChara->SetTaskPause(0);
                return false;
            }
            return true;
        }

        void fn_8043E6B0(const char* motionName, const std::vector<Event::String>& upperMotions, float speed);
        void fn_8043E770();
        void fn_8043EA64(int arg);

        CharaPathMove* mOwner;  // +0x00
        int mUnk04;             // +0x04
        GmkChara* mChara;       // +0x08
        atn::Vector3 mUnk0C;    // +0x0C
        atn::Vector3 mUnk18;    // +0x18
        float mSpeed;           // +0x24
        int mUnk28;             // +0x28
        int mUnk2C;             // +0x2C
    };

    CharaPathMove(atn::Task* parent, int id, int no);  // 0x8043D618
    virtual ~CharaPathMove();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot22();
    virtual void Slot25(atn::MindowsFolder* folder);
    virtual void Slot26(int state);

    static CharaPathMove* SetTask(atn::Task* parent, int id, int no);  // 0x8043D594

private:
    void UpdateCharas(int arg);  // inlined in Slot8 and LoopExecute, name is descriptive

    int mUnkF4;                               // +0xF4
    int mUnkF8;                               // +0xF8
    int mUnkFC;                               // +0xFC
    int mUnk100;                              // +0x100
    float mMoveSpeed;                         // +0x104, 0.2
    Event::String mMotion;                    // +0x108
    std::vector<Event::String> mUpperMotion;  // +0x114
    int mUnk120;                              // +0x120
    std::vector<PathChara*> mChara;           // +0x124, the objects are deleted by the destructor
    unsigned char mUnk130[4];                 // +0x130, unknown
    std::vector<atn::Vector3> mPathPoint;     // +0x134
    atn::NaturalCubicCurve mPath;             // +0x140
    unsigned char mUnk190[4];                 // +0x190, unknown
    int mUpperMotionInterval;                 // +0x194
    int mShowPath;                            // +0x198, debug label "ShowPath"
    unsigned char mUnk19C[4];                 // +0x19C, unknown
};

}  // namespace gmk

#endif  // GMK_CHARAPATHMOVE_H
