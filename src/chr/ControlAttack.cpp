#include "chr/ControlAttack.h"

#include "GameBgm.h"
#include "HomingBullet.h"
#include "atn/RenderConfig.h"
#include "chr/ControlExtern.h"


namespace chr {

int ControlAttackSetup::VFunc01() {
    float step = atn::RenderConfig::instance_->mFrameStep;
    mUnk08 = mUnk08 - step;
    CharaTask* owner = mOwner;
    atn::Model& model = owner->mModel;
    if (owner->mModel.GetMotionFrame(0) > model.GetMotionEndFrame(0)) {
        model.SetMotion(0, 0x174, 0.0f, 1, 0, 0.1f, 1);
    }
    return 0;
}

atn::Vector3 ControlJumpAttack::VFunc03() const {
    CharaTask* owner = mOwner;
    atn::Vector3 position(owner->mPosition);
    float frame = owner->mModel.GetMotionFrame(0);
    if (frame <= 20.0f) {
        position.y = mUnk28.y;
    } else if (frame <= 30.0f) {
        position.y = owner->mPosition.y + (30.0f - frame) / 10.0f * (mUnk28.y - owner->mPosition.y);
    }
    return position;
}

atn::Vector3 ControlJumpAttack2::VFunc03() const {
    CharaTask* owner = mOwner;
    atn::Vector3 position(owner->mPosition);
    float frame = owner->mModel.GetMotionFrame(0);
    if (frame <= 20.0f) {
        position.y = mUnk28.y;
    } else if (frame <= 30.0f) {
        position.y = owner->mPosition.y + (30.0f - frame) / 10.0f * (mUnk28.y - owner->mPosition.y);
    }
    return position;
}

void ControlMultiAttack::VFunc05() { atn::RenderConfig::instance_->mFrameStep = 1.0f; }

void ControlGuardCounter::VFunc05() { atn::RenderConfig::instance_->mFrameStep = 1.0f; }

void ControlHitBackBullet::VFunc05() {
    for (int i = 0; i < mUnk1C.size(); i++) {
        mUnk1C[i]->vfunc1(1, 0);
    }
}

void ControlSwapAttack::VFunc05() {}

void ControlAttackLastOne::VFunc05() {
    atn::RenderConfig::instance_->mFrameStep = 1.0f;
    if (mUnk24 && !mUnk25 && GameBgm::instance_ != 0) {
        fn_8037D49C(GameBgm::instance_, 30, GameBgm::instance_->mUnkE0);
    }
}

// The original destructors are implicit and come out with the vtable. These classes have no vtable
// here until VFunc01 is decompiled, so their destructors are written out.

ControlAttack::~ControlAttack() {}

ControlAttackNext::~ControlAttackNext() {}

ControlDashAttack::~ControlDashAttack() {}

ControlJumpAttack::~ControlJumpAttack() {}

ControlJumpAttack2::~ControlJumpAttack2() {}

ControlMultiAttack::~ControlMultiAttack() {}

ControlSideWallAttack::~ControlSideWallAttack() {}

ControlGuardCounter::~ControlGuardCounter() {}

ControlHitBackBullet::~ControlHitBackBullet() {}

ControlSwapAttack::~ControlSwapAttack() {}

ControlAttackLastOne::~ControlAttackLastOne() {}

}  // namespace chr
