#pragma once
#ifndef GMK_FRAGILEOBJECT_H
#define GMK_FRAGILEOBJECT_H

#include "GimmickCommon.h"
#include "atn/ColliObject.h"
#include "atn/ColliSphere.h"
#include "atn/EfpFile.h"
#include "atn/SimpleArray.h"
#include "atn/static_string.h"
#include "gmk/ModelAnimeRow.h"

namespace gmk {

// sizeof 0xAC8 (allocation in 0x803F1BB4). Vtable 0x8078CB98.
class FragileObject : public GimmickCommon {
public:
    // sizeof 0x10.
    struct UnkA84 {
        atn::Model* mModel;  // +0x00, one of the two models below, "LIGHTMAP_BLEND" of the CSV file
        int mUnk04;          // +0x04, is it active
        int mUnk08;          // +0x08
        int mUnk0C;          // +0x0C
    };

    FragileObject(atn::Task* parent, int id, int no);  // 0x803F1C38
    virtual ~FragileObject();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual atn::Model* GetCurrentModel();
    virtual void Slot13(atn::Scene* scene);
    virtual int ScriptTrigger(ScriptParam* param);
    virtual int Slot15(GimmickDamageParam* param);
    virtual atn::ColliBase* Slot18();
    virtual atn::Vector3 Slot19();
    virtual float Slot20();
    virtual int Slot21();
    virtual void Slot25(atn::MindowsFolder* folder);
    virtual void Slot26(int state);

    static FragileObject* SetTask(atn::Task* parent, int id, int no);  // 0x803F1BB4

private:
    // Inlined in GetCurrentModel; the name is descriptive.
    bool IsBroken() const { return mState >= 4 && mState <= 6; }

    atn::ColliObject mUnkF4;                // +0xF4
    atn::ColliObject mUnk17C;               // +0x17C
    float mUnk204;                          // +0x204
    float mUnk208;                          // +0x208
    int mUnk20C;                            // +0x20C
    int mUnk210;                            // +0x210
    atn::ColliSphere mUnk214;               // +0x214
    atn::Vector3 mOffset;                   // +0x260, debug label "offset"
    unsigned char mUnk26C[0xc];             // +0x26C, unknown
    float mSize;                            // +0x278, debug label "size"
    int mHP;                                // +0x27C, debug label "HP"
    int mValidDamage;                       // +0x280, debug label "ValidDamage"
    int mUnk284;                            // +0x284
    int mUnk288;                            // +0x288
    atn::Model mUnk28C;                     // +0x28C, "MODEL_BEFORE" of the CSV file
    atn::Model mUnk65C;                     // +0x65C, "MODEL_AFTER"
    atn::EfpFile mUnkA2C;                   // +0xA2C
    atn::EfpFile mUnkA38;                   // +0xA38
    atn::EfpFile mUnkA44;                   // +0xA44
    int mUnkA50;                            // +0xA50, skill number
    float mUnkA54;                          // +0xA54, 0.01
    int mUnkA58;                            // +0xA58
    int mUnkA5C;                            // +0xA5C
    int mUnkA60;                            // +0xA60
    float mUnkA64;                          // +0xA64
    unsigned int mUnkA68;                   // +0xA68
    atn::SimpleArray<Unk803F3334> mUnkA6C;  // +0xA6C, "MATALPHA"
    atn::SimpleArray<Unk803F3360> mUnkA74;  // +0xA74, "NODEVIS"
    atn::SimpleArray<Unk803F3374> mUnkA7C;  // +0xA7C, "MATGLOW"
    UnkA84 mUnkA84[2];                      // +0xA84
    atn::static_string<32, char> mUnkAA4;   // +0xAA4, "BOUND_CENTER_NODE"
    unsigned char mUnkAC4[4];               // +0xAC4, unknown
};

}  // namespace gmk

#endif  // GMK_FRAGILEOBJECT_H
