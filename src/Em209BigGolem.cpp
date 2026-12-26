#include "Em209BigGolem.h"

#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"

Em209BigGolem::Em209BigGolem(atn::Task* parent, const gs::NpcSetPoint* point) : Em209SmallGolem(parent, point) {
    mUnk1510 = 1033;
    mUnk1514 = 1032;
    mUnk1518 = 40.0f;
    mUnk1548 = true;
}

Em209BigGolem::~Em209BigGolem() {}

void Em209BigGolem::Damaged(AttackInfo& info, int a) {
    fn_80151448(info);
    DamagedSub(info);
}

void Em209BigGolem::DamagedSub(AttackInfo& info) {
    if (mCtrlMode == 6 && (mUnk560 == 0x16 || mUnk560 == 0x17)) {
        mActionMode = 0;
    }
    if (IsUnkI()) {
        StartDead();
    }
}

void Em209BigGolem::UpdateCollision() {
    float radius = mUnk5B0;
    mUnk614.mRadius = radius / 2.0f;
    mUnk614.mCenter = mPosition + mUnk5A4;
    mUnk614.mCenter.y += mUnk614.mRadius;
    atn::Vector3 start;
    atn::Vector3 end;
    start = mPosition + mUnk5A4;
    start.y += 0.8f * radius;
    end = mModel.GetNodeMatrix("spine1")->GetTranslation();
    mColliCapsule.Set(start, end, radius);
}

void Em209BigGolem::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        if (!mUnk1548) {
            if (mUnk1434 > 0) {
                if (mUnk1434 == 30) {
                    fn_800EB7A0();
                } else if (mUnk1434 == 15) {
                    atn::EffectManager::instance_->PlayEfp(mUnk1528, &mModel, 1.0f);
                    StopModelEfp(1);
                }
                mUnk1434--;
            } else {
                mUnk12A6_80 = 1;
                fn_801765D8();
                fn_800EE360();
            }
        }
    } else {
        mUnk1450 = 60;
    }
}

float Em209BigGolem::GetConditionEffScale() const { return 3.0f; }
