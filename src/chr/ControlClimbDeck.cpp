#include "chr/ControlBase.h"

namespace chr {

class ControlClimbDeck : public ControlBase {
public:
    ~ControlClimbDeck();
    int OnUpdate();
};

ControlClimbDeck::~ControlClimbDeck() {}

int ControlClimbDeck::OnUpdate() {
    mCounter++;
    CharaTaskView* owner = (CharaTaskView*)mOwner;
    float value = owner->mCond.mEntry0.mValue;
    int result = 0;
    if (value >= fn_80097D7C(&owner->mCond, 0)) {
        result = 1;
    }
    return result;
}

}  // namespace chr
