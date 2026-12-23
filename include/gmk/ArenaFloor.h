#pragma once
#ifndef GMK_ARENAFLOOR_H
#define GMK_ARENAFLOOR_H

#include "GimmickCommon.h"
#include "atn/SimpleArray.h"

namespace atn {
class ModelInstance;
}  // namespace atn

namespace gmk {

// sizeof 0x118 (allocation in 0x8041DDE4). Vtable 0x8078DEF0.
// Floor of the arena; its pieces are model instances that fall down.
class ArenaFloor : public GimmickCommon {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct UnkF4;

    // sizeof 0x14. Constructor 0x8041E23C.
    struct Piece {
        Piece();

        atn::ModelInstance* mInstance;  // +0x00
        int mUnk04;                     // +0x04
        atn::Vector3 mUnk08;            // +0x08
    };

    ArenaFloor(atn::Task* parent, int id, int no)
        : GimmickCommon(parent, id, no),
          mUnkF4(0),
          mUnkF8(0.0f),
          mUnkFC(0.0f),
          mUnk100(0.0f),
          mUnk104(0.0f),
          mUnk108(0.0f) {
        mState = 0;
    }
    virtual ~ArenaFloor();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual void Slot26(int state);

    static ArenaFloor* SetTask(atn::Task* parent, int id, int no);  // 0x8041DDE4

private:
    UnkF4* mUnkF4;                    // +0xF4, returned by 0x8049D68C, a part of the map
    float mUnkF8;                     // +0xF8
    float mUnkFC;                     // +0xFC
    float mUnk100;                    // +0x100
    float mUnk104;                    // +0x104
    float mUnk108;                    // +0x108
    atn::SimpleArray<Piece> mPieces;  // +0x10C
    unsigned char mUnk114[4];         // +0x114, unknown
};

}  // namespace gmk

#endif  // GMK_ARENAFLOOR_H
