#include "QuadrupedTask.h"

#include "MemoryTag.h"
#include "chr/ControlDropDown.h"
#include "chr/ControlMountle.h"

QuadrupedTask::QuadrupedTask(atn::Task* parent, int charaId)
    : EnemyTask(parent, charaId),
      mUnk14B0(0.0f), mUnk14B4(0.0f), mUnk14B8(0.0f), mUnk1564(0) {
    mUnk14F8 = 0.0f;
    mUnk14FC = 0.0f;
    mUnk1500 = 70.0f;
    mUnk1504 = 0.0f;
    mUnk1508 = 0.0f;
    mUnk150C = 45;
    mUnk1510 = 15;
    mUnk1514 = 0;
    mUnk1518 = 0;
    mUnk151C = 300.0f;
    mUnk1520 = 150.0f;
    mUnk1524 = 30.0f;
    mUnk1528 = 70.0f;
    mUnk152C = 10000.0f;
    mUnk1530 = 10000.0f;
    mUnk14A8_80 = 1;
}

QuadrupedTask::~QuadrupedTask() {}

void QuadrupedTask::StartMountle(const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMountleQuadruped(this, a, 2.5f));
}

void QuadrupedTask::StartDropDown(const atn::Vector3& a) {
    SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlDropDownQuadruped(this, a));
}

void QuadrupedTask::fn_80568EE4(float* speed, atn::Vector3* rotation) {
    if (mAIData.mUnkBC > 0) {
        mAIData.mUnkBC--;
    }
    if (mAIData.mUnkBC <= 0) {
        mAIData.mUnkE0 |= 0x4000;
    }
}
