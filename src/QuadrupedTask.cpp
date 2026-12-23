#include "QuadrupedTask.h"

#include "MemoryTag.h"
#include "chr/ControlDropDown.h"

QuadrupedTask::~QuadrupedTask() {}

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
