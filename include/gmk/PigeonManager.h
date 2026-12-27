#pragma once
#ifndef GMK_PIGEONMANAGER_H
#define GMK_PIGEONMANAGER_H

#include "GimmickCommon.h"
#include "atn/SimpleArray.h"
#include "atn/SoundHandle.h"
#include "atn/Sphere.h"
#include "gs/GimmickPoint.h"

class CharaTask;

namespace gmk {

// sizeof 0x640 (allocation in 0x80405DD4). Vtable 0x8078D290.
class PigeonManager : public GimmickCommon {
public:
    // sizeof 0x43C. Constructor 0x804047A4, destructor 0x80404864.
    struct Unit {
        // Values of mState, the names are descriptive.
        enum { STATE_NONE = 0, STATE_WAIT = 1, STATE_WALK = 2, STATE_FLY = 3 };

        Unit();
        ~Unit();

        void fn_804048CC();                       // moves and calculates the model
        void fn_80404E70();                       // places it at random
        void fn_804050C0();                       // STATE_WAIT
        void fn_804052EC();                       // STATE_WALK
        void fn_804058A4();                       // STATE_FLY
        void fn_80405A14(const CharaTask* chara);  // reacts to the character
        // The next ones are inlined, the names are descriptive.
        bool Place();
        void UpdateDirection();
        void Turn(int range);
        void CalcFlyPosition(atn::Vector3& position) const;
        void StartTimer();
        void SetArea(atn::Vector3 center, float radius) {
            mArea.mCenter = center;
            mArea.mRadius = radius;
        }
        atn::Vector3 GetPosition() const { return mPosition; }
        int GetState() const { return mState; }
        float GetDistance(const atn::Vector3& position) const { return (position - mArea.mCenter).fn_8000D3A4(); }

        PigeonManager* mManager;   // +0x00
        atn::Model mModel;         // +0x04
        atn::Vector3 mPosition;    // +0x3D4
        atn::Vector3 mRotation;    // +0x3E0
        atn::Vector3 mDirection;   // +0x3EC
        atn::Vector3 mUnk3F8;      // +0x3F8
        atn::Sphere mArea;         // +0x404
        float mSpeed;              // +0x414
        int mTimer;                // +0x418
        int mTurn;                 // +0x41C
        int mState;                // +0x420
        bool mUnk424;              // +0x424
        bool mUnk425;              // +0x425
        int mTryNum;               // +0x428, 3
        int mUnk42C;               // +0x42C
        atn::SoundHandle mSound;   // +0x430
        float mUnk434;             // +0x434, 0.7
        bool mUnk438;              // +0x438, true
        unsigned char mUnk439[3];  // +0x439, unknown
    };

    PigeonManager(atn::Task* parent, const gs::GimmickPoint* point);  // 0x80405E48
    virtual ~PigeonManager();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void Slot6();

    static PigeonManager* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x80405DD4

    // Inlined in fn_804052EC and Query: the first pigeon near the position. The name is descriptive.
    Unit* FindNear(const Unit* unit);

    void Reset() {  // inlined in LoopExecute, the name is descriptive
        for (int i = 0; i < mUnitNum; i++) {
            mUnits[i].fn_80404E70();
        }
    }

private:
    // Values of mState2, the names are descriptive.
    enum { STATE_ACTIVE = 0, STATE_FAR = 1, STATE_RESET = 2 };

    bool mUnkF4;                     // +0xF4
    char mModelName[256];            // +0xF5
    char mMotionName[4][256];        // +0x1F5
    int mMotionNo[4];                // +0x5F8
    atn::SimpleArray<Unit> mUnits;   // +0x608
    int mUnitNum;                    // +0x610
    atn::Vector3 mUnk614;            // +0x614
    atn::Sphere mArea;               // +0x620
    const gs::GimmickPoint* mPoint;  // +0x630
    atn::SoundHandle mSound;         // +0x634
    int mState2;                     // +0x638
    unsigned char mUnk63C[4];        // +0x63C, unknown
};

}  // namespace gmk

#endif  // GMK_PIGEONMANAGER_H
