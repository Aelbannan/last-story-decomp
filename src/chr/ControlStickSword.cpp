#include "chr/ControlBase.h"

namespace chr {

class ControlStickSword : public ControlBase {
public:
    ~ControlStickSword();
    int OnUpdate();
};

ControlStickSword::~ControlStickSword() {}

int ControlStickSword::OnUpdate() {
    CharaTaskView* target = (CharaTaskView*)mTarget;
    float value = target->mCond.mEntry0.mValue;
    if (value >= fn_80097D7C(&target->mCond, 0)) {
        ((CharaTaskView*)mTarget)->Slot17();
        return 1;
    }
    return 0;
}

}  // namespace chr
