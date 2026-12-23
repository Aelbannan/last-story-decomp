#pragma once
#ifndef GMK_CHARAPATHMOVE_H
#define GMK_CHARAPATHMOVE_H

#include "GimmickCommon.h"
#include "Unk8032AF90.h"
#include "Event/CommonData.h"
#include "std/vector.h"

namespace gmk {

// sizeof 0x1A0 (allocation in 0x8043D594). Vtable 0x8078F178.
class CharaPathMove : public GimmickCommon {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk124;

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
    int mUnkF4;                          // +0xF4
    int mUnkF8;                          // +0xF8
    int mUnkFC;                          // +0xFC
    int mUnk100;                         // +0x100
    float mUnk104;                       // +0x104, 0.2
    Event::String mUnk108;               // +0x108
    std::vector<Event::String> mUnk114;  // +0x114
    int mUnk120;                         // +0x120
    std::vector<Unk124*> mUnk124;        // +0x124, the objects are deleted by the destructor
    unsigned char mUnk130[4];            // +0x130, unknown
    std::vector<atn::Vector3> mUnk134;   // +0x134
    Unk8032AF90 mPath;                   // +0x140
    unsigned char mUnk190[4];            // +0x190, unknown
    int mUnk194;                         // +0x194
    int mShowPath;                       // +0x198, debug label "ShowPath"
    unsigned char mUnk19C[4];            // +0x19C, unknown
};

}  // namespace gmk

#endif  // GMK_CHARAPATHMOVE_H
