#pragma once
#ifndef GMK_LEAF_H
#define GMK_LEAF_H

#include "GimmickCommon.h"
#include "atn/SimpleArray.h"

namespace atn {
class ModelInstance;
}  // namespace atn

class CharaTask;

namespace gmk {

// sizeof 0x138 (allocation in 0x80400728). Vtable 0x8078D130.
class Leaf : public GimmickCommon {
public:
    // sizeof 0x30. Constructor 0x80401610.
    struct Piece {
        Piece();

        atn::ModelInstance* mInstance;  // +0x00
        atn::Vector3 mUnk04;            // +0x04
        atn::Vector3 mUnk10;            // +0x10
        float mUnk1C;                   // +0x1C
        float mUnk20;                   // +0x20
        float mUnk24;                   // +0x24
        float mUnk28;                   // +0x28
        unsigned char mUnk2C[4];        // +0x2C, unknown
    };

    Leaf(atn::Task* parent, int id, int no)
        : GimmickCommon(parent, id, no),
          mWindDir(0.0f, 0.0f, 1.0f),
          mWindVel(0.3f),
          mUnk10C(0.3f),
          mFlowLength(180.0f),
          mNumLeaf(10),
          mUnk118(false),
          mUnk120(0.0f),
          mUnk124(0.0f),
          mUnk128(0) {
        mUnkF4 = 0;
    }
    virtual ~Leaf();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void Slot6();
    virtual float Slot20() const;
    virtual void Slot25(atn::MindowsFolder* folder);

    void SetGust(float a, int time) {  // inlined at 0x80439468; the name is descriptive
        mUnk124 = a;
        mUnk128 = time;
    }

    static Leaf* SetTask(atn::Task* parent, int id, int no);  // 0x80400728

private:
    void UpdateInstance(int index);  // inlined in LoopExecute, the name is descriptive
    void fn_80400D08();
    void fn_8040161C();
    void fn_80401BF0();
    void fn_80401E50(CharaTask* chara);
    void fn_804023E0();
    void fn_80402764();
    unsigned int mUnkF4;              // +0xF4, compared unsigned at 0x804009D8, debug label "state", which is also the label of mState
    int mType;                        // +0xF8, debug label "type"
    atn::Vector3 mWindDir;            // +0xFC, debug label "winddir"
    float mWindVel;                   // +0x108, debug label "windvel"
    float mUnk10C;                    // +0x10C
    float mFlowLength;                // +0x110, debug label "flowlength"
    int mNumLeaf;                     // +0x114, debug label "numleaf", 10
    bool mUnk118;                     // +0x118
    float mSize;                      // +0x11C, debug label "size"
    float mUnk120;                    // +0x120
    float mUnk124;                    // +0x124
    int mUnk128;                      // +0x128
    atn::SimpleArray<Piece> mPieces;  // +0x12C
    unsigned char mUnk134[4];         // +0x134, unknown
};

}  // namespace gmk

#endif  // GMK_LEAF_H
