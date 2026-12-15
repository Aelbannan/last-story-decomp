#include "chr/ControlBase.h"

extern "C" float lbl_808825C8;   // 1.0f
extern "C" float lbl_808825CC;   // 0.0f
extern "C" float lbl_808825D0;   // 0.1f
extern "C" float lbl_808825D4;   // 40.0f
extern "C" float lbl_808825D8;   // 1000.0f
extern "C" int rand();

namespace chr {

class ControlLookAroundEgg : public ControlBase {
public:
    ControlLookAroundEgg(CharaTask* owner, int counter);
    ~ControlLookAroundEgg();
    int OnUpdate();
};

class ControlLookAround : public ControlBase {
public:
    ~ControlLookAround();
    int OnUpdate();
};

ControlLookAroundEgg::ControlLookAroundEgg(CharaTask* owner, int counter) : ControlBase() {
    float one = lbl_808825C8;
    float zero = lbl_808825CC;
    float tenth = lbl_808825D0;
    mOwner = owner;
    mCounter = counter;
    CharaTaskView* view = (CharaTaskView*)owner;
    view->mField58C = 5;
    CondState* cond = &view->mCond;
    cond->mEntries[6].mId = 1;
    cond->mEntry0.mField20 = one;
    cond->mEntry0.mField0C = one;
    fn_80097C08(cond, zero, tenth, 0, 0x142, 0, 0, 1);
    cond->mEntry0.mValue = (float)(rand() % 1001) / lbl_808825D8 * lbl_808825D4;
}

int ControlLookAroundEgg::OnUpdate() {
    ((CharaTaskView*)mOwner)->Slot13(lbl_808825CC, lbl_808825C8, &((CharaTaskView*)mOwner)->mVec534, 0);
    return 0;
}

ControlLookAroundEgg::~ControlLookAroundEgg() {}

ControlLookAround::~ControlLookAround() {}

int ControlLookAround::OnUpdate() {
    if (--mCounter <= 0) {
        return 1;
    }
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    owner->Slot13(lbl_808825CC, lbl_808825C8, &owner->mVec534, 0);
    return 0;
}

}  // namespace chr
