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
    int OnUpdate();
};

class ControlLookAround : public ControlBase {
public:
    ~ControlLookAround();
    int OnUpdate();
};

ControlLookAroundEgg::ControlLookAroundEgg(CharaTask* owner, int counter) : ControlBase() {
    mOwner = owner;
    mCounter = counter;
    CharaTaskView* view = (CharaTaskView*)owner;
    view->mField58C = 5;
    CondState* cond = &view->mCond;
    cond->mEntries[6].mId = 1;
    cond->mEntry0.mField20 = lbl_808825C8;
    cond->mEntry0.mField0C = lbl_808825C8;
    fn_80097C08(cond, lbl_808825CC, lbl_808825D0, 0, 0x142, 0, 0, 1);
    cond->mEntry0.mValue = (float)(rand() % 1001) / lbl_808825D8 * lbl_808825D4;
}

int ControlLookAroundEgg::OnUpdate() {
    float f1 = lbl_808825CC;
    float f2 = lbl_808825C8;
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    owner->Slot13(f1, f2, &owner->mVec534, 0);
    return 0;
}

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
