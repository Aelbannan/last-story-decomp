#pragma once
#ifndef GMK_CHAIN_H
#define GMK_CHAIN_H

#include "GimmickCommon.h"
#include "atn/Matrix3x4.h"
#include "atn/ModelBase.h"
#include "gs/GimmickPoint.h"

class CharaTask;

namespace gmk {

// sizeof 0x348 (allocation in 0x8043B778). Vtable 0x8078F0C0.
// Chain that hangs in the map; the model is it087_00.model.
class Chain : public GimmickCommon {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk330;

    // sizeof 0x5C. Constructor 0x8043C334.
    struct Node {
        Node();

        int mUnk00;             // +0x00
        atn::Vector3 mUnk04;    // +0x04
        atn::Vector3 mUnk10;    // +0x10
        atn::Matrix3x4 mUnk1C;  // +0x1C
        atn::Vector3 mUnk4C;    // +0x4C
        float mUnk58;           // +0x58
    };

    Chain(atn::Task* parent, const gs::GimmickPoint* point);  // 0x8043B7E8
    virtual ~Chain();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void Slot13(atn::Scene* scene);
    virtual int ScriptTrigger(ScriptParam* param);

    static Chain* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x8043B778

private:
    const gs::GimmickPoint* mPoint;  // +0xF4
    atn::ModelBase mModel;           // +0xF8
    CharaTask* mUnk30C;              // +0x30C
    int mUnk310;                     // +0x310
    atn::Vector3 mUnk314;            // +0x314
    atn::Vector3 mUnk320;            // +0x320
    Node* mNodes;                    // +0x32C, owned, mNodeNum elements
    Unk330* mUnk330;                 // +0x330, owned array, mNodeNum elements (0x8043C238)
    int mNodeNum;                    // +0x334
    float mUnk338;                   // +0x338
    float mUnk33C;                   // +0x33C
    float mUnk340;                   // +0x340, 0.98
    unsigned char mUnk344[4];        // +0x344, unknown
};

}  // namespace gmk

#endif  // GMK_CHAIN_H
