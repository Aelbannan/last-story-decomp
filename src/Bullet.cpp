#include "Bullet.h"

Bullet::Bullet()
    : mFlags(0),
      mPosition(0.0f, 0.0f, 0.0f),
      mUnk14(0.0f, 0.0f, 0.0f),
      mVelocity(0.0f, 0.0f, 0.0f),
      mUnk78(0.0f),
      mUnk7C(0),
      mUnk84(0),
      mOwner(0),
      mUnk8C(0),
      mUnk94(-1.0f),
      mUnk9C(0) {
    mMatrix.SetIdentity();
}

Bullet::~Bullet() {}

CharaTask* Bullet::vfunc7() {
    return 0;
}
