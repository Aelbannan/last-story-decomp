#pragma once
#ifndef GMK_MOTIONOBJECT_H
#define GMK_MOTIONOBJECT_H

#include "GimmickCommon.h"
#include "atn/ColliObject.h"
#include "atn/ColliSphere.h"
#include "atn/EfpFile.h"
#include "atn/SimpleArray.h"
#include "atn/static_string.h"
#include "gmk/ModelAnimeRow.h"

namespace gmk {

// sizeof 0x2348 (allocation in 0x80412AFC). Vtable 0x8078D8B0.
class MotionObject : public GimmickCommon {
public:
    // Motion of one state, a line MOTION of the file. sizeof 0x14. The name is descriptive.
    struct MotionParam {
        MotionParam() : mUnk00(-1), mUnk04(0.0f), mUnk08(0), mUnk09(0), mUnk0C(0.0f), mUnk10(1.0f) {}

        int mUnk00;    // +0x00, -1
        float mUnk04;  // +0x04
        bool mUnk08;   // +0x08
        bool mUnk09;   // +0x09
        float mUnk0C;  // +0x0C
        float mUnk10;  // +0x10, 1
    };

    // Collision of one state, the lines COLLI_OBJECT and TARGET_COLLI of the file. sizeof 0x0C. Constructor 0x80412D94,
    // destructor 0x80412DA8. The name is descriptive.
    struct ColliParam {
        // A line TARGET_COLLI, sizeof 0x5C. The name is descriptive.
        struct TargetColli {
            atn::ColliSphere mColli;  // +0x00
            atn::Sphere mBase;        // +0x4C
        };

        ColliParam() : mUnk00(0), mUnk04(0), mColli(0) {}
        ~ColliParam() {
            if (mUnk00 != 0) {
                delete mUnk00;
                mUnk00 = 0;
            }
            if (mColli != 0) {
                delete mColli;
                mColli = 0;
            }
        }

        atn::ColliObject* mUnk00;      // +0x00, owned
        const atn::Matrix3x4* mUnk04;  // +0x04, node matrix
        TargetColli* mColli;           // +0x08, owned
    };

    // Effect of one state, a line EFP of the file. sizeof 0x10. Constructor 0x80412E5C, destructor 0x80412EA0.
    // The name is descriptive.
    struct EfpParam {
        EfpParam() : mUnk0C(0) {}

        atn::EfpFile mUnk00;  // +0x00
        unsigned int mUnk0C;  // +0x0C
    };

    // A line STATE_SETTING of the file. sizeof 0x08. The name is descriptive.
    struct StateSetting {
        StateSetting() : mUnk00(-1), mUnk04(0) {}

        int mUnk00;  // +0x00, -1
        int mUnk04;  // +0x04
    };

    // A line PLAYER_ACTION of the file. sizeof 0x24. The name is descriptive.
    struct PlayerAction {
        PlayerAction() : mUnk00(0) {}

        int mUnk00;           // +0x00
        float mUnk04;         // +0x04
        float mUnk08;         // +0x08
        float mUnk0C;         // +0x0C
        float mUnk10;         // +0x10
        atn::Vector3 mUnk14;  // +0x14
        float mUnk20;         // +0x20
    };

    MotionObject(atn::Task* parent, int id, int no);  // 0x80412B80
    virtual ~MotionObject();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual bool Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual atn::Model* GetCurrentModel();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual int Slot15(GimmickDamageParam* param);
    virtual bool Slot16(const atn::Vector3& position, const atn::Vector3& direction, int arg);
    virtual void Slot17(CharaTask* chara);
    virtual const atn::ColliBase* Slot18() const;
    virtual atn::Vector3 Slot19() const;
    virtual float Slot20() const;
    virtual int Slot21() const;
    virtual void Slot26(int state);

    static MotionObject* SetTask(atn::Task* parent, int id, int no);  // 0x80412AFC

private:
    void fn_804137F4();  // 0x804137F4
    void fn_804139D8();  // 0x804139D8

    int mUnkF4;                                       // +0xF4
    int mUnkF8;                                       // +0xF8
    atn::Model mModels[8];                            // +0xFC
    int mUnk1F7C[8];                                  // +0x1F7C
    MotionParam mMotion[8];                           // +0x1F9C
    ColliParam mUnk203C[8];                           // +0x203C
    EfpParam mEfp[8];                                 // +0x209C
    StateSetting mStateSetting[8];                    // +0x211C
    int mUnk215C;                                     // +0x215C
    PlayerAction mPlayerAction[8];                    // +0x2160
    int mInitState;                                   // +0x2280, -1
    atn::static_string<32, char> mBoundCenterNode;    // +0x2284
    int mUnk22A4[8];                                  // +0x22A4
    atn::SimpleArray<MaterialAlphaRow> mMatAlpha[8];  // +0x22C4
    atn::SimpleArray<NodeVisibleRow> mNodeVis[8];     // +0x2304
    unsigned char mUnk2344[4];                        // +0x2344, unknown
};

}  // namespace gmk

#endif  // GMK_MOTIONOBJECT_H
