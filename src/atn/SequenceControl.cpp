#include "atn/SequenceControl.h"

extern "C" atn::SequenceUnitHandle* fn_800C3E84(atn::SequenceUnitList*, atn::SequenceUnitHandle*);
extern "C" atn::SequenceUnitHandle* fn_800C3FB0(atn::SequenceUnitList*, int);
extern "C" void fn_800D1E9C(atn::SequenceControl*, int);
extern "C" void fn_800D3F28(atn::SequenceControl*, atn::SequenceHolder::SequenceUnitBase*);

atn::SequenceControl* gSequenceControl;

namespace atn {

SequenceControl::~SequenceControl() {
    gSequenceControl = 0;
    fn_800D1E9C(this, 0);
}

int SequenceControl::IsEnabled() {
    return 1;
}

void SequenceControl::Update() {
    SequenceUnitHandle* handle;
    if (mCurrent != 0) {
        return;
    }
    handle = mField54;
    if (handle == 0) {
        SequenceUnitHandle* found = fn_800C3E84(mList, mField50);
        if (found != 0) {
            mField50 = 0;
            handle = found;
        } else {
            handle = fn_800C3FB0(mList, 0);
        }
    } else {
        mField54 = 0;
    }
    mCurrent = handle->GetUnit(this);
    mField58 = &handle->mField08;
    fn_800D3F28(this, mCurrent);
}

void SequenceControl::Release() {}

void SequenceControl::ClearCurrent(SequenceHolder::SequenceUnitBase* unit) {
    if (mCurrent == unit) {
        mCurrent = 0;
    }
}

namespace SequenceHolder {

int SequenceUnitBase::GetPriority() {
    return 0;
}

}  // namespace SequenceHolder

}  // namespace atn
