#include "chr/ControlBase.h"

namespace chr {

class ControlAppear : public ControlBase {
public:
    ~ControlAppear();
};

class ControlAppearEnd : public ControlBase {
public:
    ~ControlAppearEnd();
};

class ControlAppearSkelton : public ControlBase {
public:
    ~ControlAppearSkelton();
};

class ControlAppearCoffin : public ControlBase {
public:
    ~ControlAppearCoffin();
    int OnUpdate();
};

ControlAppear::~ControlAppear() {}

ControlAppearEnd::~ControlAppearEnd() {}

ControlAppearSkelton::~ControlAppearSkelton() {}

ControlAppearCoffin::~ControlAppearCoffin() {}

int ControlAppearCoffin::OnUpdate() {
    if (mCounter <= 0) {
        CharaTaskView* owner = (CharaTaskView*)mOwner;
        owner->mFlags5C0 |= 1;
        fn_8016E4C4(mOwner, 1);
        return 1;
    }
    mCounter--;
    return 0;
}

}  // namespace chr
