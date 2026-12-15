#include "chr/ControlBase.h"

namespace chr {

class ControlDashAttack : public ControlBase {
public:
    ~ControlDashAttack();
};

class ControlJumpAttack : public ControlBase {
public:
    ~ControlJumpAttack();
};

class ControlJumpAttack2 : public ControlBase {
public:
    ~ControlJumpAttack2();
};

class ControlMultiAttack : public ControlBase {
public:
    ~ControlMultiAttack();
};

class ControlSideWallAttack : public ControlBase {
public:
    ~ControlSideWallAttack();
};

class ControlGuardCounter : public ControlBase {
public:
    ~ControlGuardCounter();
};

class ControlHitBackBullet : public ControlBase {
public:
    ~ControlHitBackBullet();
};

class ControlSwapAttack : public ControlBase {
public:
    ~ControlSwapAttack();
};

class ControlAttackLastOne : public ControlBase {
public:
    ~ControlAttackLastOne();
};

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
