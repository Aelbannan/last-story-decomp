#include "chr/ControlCliffhang.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>

#include "CharaTask.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "atn/ColliBase.h"
#include "atn/MatrixUtil.h"
#include "atn/Pad.h"
#include "atn/RenderConfig.h"
#include "boost/bind.hpp"

namespace chr {

ControlCliffhang::ControlCliffhang(CharaTask* owner, int a, int flags, float b)
    : ControlBase(owner), mUnk08(0), mUnk0C(0), mUnk7C(1), mUnk80(flags), mUnk94(0), mUnk98(0) {
    owner->SetCtrlModeSub(0x3A);
    mOwner->fn_8016DA4C();
    if (mOwner->GetCrouch() != 0) {
        mOwner->SetCrouch(0);
    }
    if (mOwner->GetHide() != 0) {
        mOwner->EndHide();
    }
    if ((mUnk80 & 2) == 2) {
        mUnk7C = 0;
        mUnk98 = 1;
    }
    fn_801AB6B8(a, 1, b);
}

int ControlCliffhang::VFunc01() {
    if (mUnk0C == 0) {
        atn::Model* model = mOwner->GetModel();
        atn::Vector3 rot(mOwner->GetDirection());
        switch (mUnk7C) {
            case 0: {
                float rate = 0.0f;  // its constant stands in front of the 2.0f
                if (model->GetMotionFrame(0) <= model->GetMotionEndFrame(0) - 2.0f) {
                    rate = model->GetMotionFrame(0) / (model->GetMotionEndFrame(0) - 2.0f);
                    atn::Vector3 pos(atn::Lerp(mUnk84, mUnk14, rate));
                    mOwner->SetPosition(pos);
                    mOwner->SetRotation(atn::Vector3(0.0f, mUnk90 + mOwner->GetDirection().y, 0.0f));
                } else {
                    mOwner->SetPosition(mUnk14);
                }
                if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
                    mUnk7C = 1;
                    fn_801AB6B8(mUnk2C, 0, 0.0f);
                }
                break;
            }
            case 1: {
                if (mUnk08 == 0) {
                    int motionNo = -1;
                    int dir = fn_801AC14C();
                    if (dir >= 0) {
                        motionNo = mUnk44[dir];
                    }
                    if (motionNo >= 0) {
                        mUnk08 = 1;
                        model->SetMotion(0, motionNo, 0.0f, 0, 0, 0.1f, 1);
                        if ((mUnk80 & 8) == 8) {
                            model->SetMotionSpeed(0, 1.5f);
                        }
                        mUnk6C = mUnk58[dir];
                    }
                    if (mUnk94 != 0) {
                        mUnk0C = 1;
                    }
                } else {
                    float step = mUnk6C / (mUnk14 - mUnk20).GetLength();
                    float endFrame = model->GetMotionEndFrame(0) - 1.0f;
                    if (endFrame > 0.0f) {
                        float delta = (model->GetMotionSpeed(0) * atn::RenderConfig::instance_->GetFrameStep()) / endFrame;
                        if (mUnk70 != 0) {
                            mUnk74 += step * delta;
                        } else {
                            mUnk74 -= step * delta;
                        }
                    } else {
                        mUnk74 = 1.0f;
                    }
                    mUnk74 = MIN(MAX(mUnk74, 0.0f), 1.0f);
                    mOwner->SetPosition(atn::Lerp(mUnk14, mUnk20, mUnk74));
                    if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
                        fn_801AB6B8(mUnk30, 0, 0.0f);
                    } else if (model->GetMotionFrame(0) + model->GetMotionSpeed(0) >= model->GetMotionEndFrame(0)) {
                        int motionNo = -1;
                        float speed = 0.0f;
                        if (mUnk74 >= 1.0f) {
                            fn_801AB6B8(mUnk30, 0, 0.0f);
                        } else {
                            if (mUnk78 != 0) {
                                motionNo = mUnk44[mUnk10];
                                speed = mUnk58[mUnk10];
                            } else {
                                int dir = fn_801AC14C();
                                if (dir >= 0) {
                                    motionNo = mUnk44[dir];
                                    speed = mUnk58[dir];
                                }
                            }
                            if (motionNo >= 0) {
                                model->SetMotion(0, motionNo, 0.0f, 0, 1, 0.1f, 1);
                                mUnk6C = speed;
                            } else {
                                mUnk08 = 0;
                                model->SetMotion(0, mUnk44[0], 0.0f, 1, 0, 0.1f, 1);
                                model->SetMotionSpeed(0, 1.0f);
                            }
                        }
                    }
                }
                break;
            }
            case 2: {
                if (model->GetMotionFrame(0) <= 30.0f) {
                    float step = atn::RenderConfig::instance_->GetFrameStep();
                    float speed = model->GetMotionSpeed(0);
                    float rate = (speed * step) / model->GetMotionEndFrame(0);
                    atn::Vector3 pos(mOwner->GetPosition());
                    pos += (mOwner->GetFront() * 4.0f) * rate;
                    mOwner->SetPosition(pos);
                }
                if (model->GetMotionFrame(0) >= model->GetMotionEndFrame(0)) {
                    mUnk0C = 1;
                }
                break;
            }
        }
    }
    return mUnk0C != 0;
}

boost::function<void()> ControlCliffhang::VFunc02() const {
    if (mUnk94 != 0) {
        return boost::bind(&CharaTask::StartDropDown, mOwner, atn::constant::VEC3_ZERO);
    }
    return boost::bind(&CharaTask::fn_801696E0, mOwner);
}

void ControlCliffhang::fn_801AB6B8(int pointId, int useAngle, float angle) {
    atn::Model* model = mOwner->GetModel();
    if (!fn_801AB9E4(pointId)) {
        if ((mUnk80 & 4) == 4) {
            mUnk7C = 2;
            model->SetMotion(0, mUnk98 != 0 ? 0x206 : 0x59, 0.0f, 0, 0, 0.1f, 1);
            model->SetMotionSpeed(0, 1.0f);
            mUnk84 = mOwner->GetPosition();
            if (GameVoice::instance_ != 0 && (mOwner->GetType() == 0 || rand() % 2 == 0)) {
                GameVoice::instance_->PlayBattleVoice(mOwner, 0xF, 0, 1.0f, 10.0f);
            }
        } else {
            mUnk0C = 1;
        }
        return;
    }

    atn::Vector3 rot(mOwner->GetDirection());
    if (mUnk40 != 0) {
        rot.y = mUnk34.y;
    } else if (useAngle != 0) {
        rot.y = angle;
    }

    switch (mUnk7C) {
        case 0: {
            model->SetMotion(0, mUnk98 != 0 ? 0x204 : 0x1F8, 0.0f, 0, 1, 0.1f, 1);
            mUnk84 = mOwner->GetPosition();
            float diffY = atn::NormalizeAngle(rot.y - mOwner->GetDirection().y);
            mUnk90 = diffY / (model->GetMotionEndFrame(0) - 2.0f);
            if (mUnk98 != 0 && GameVoice::instance_ != 0 && (mOwner->GetType() == 0 || rand() % 2 == 0)) {
                GameVoice::instance_->PlayBattleVoice(mOwner, 0xC, 0, 1.0f, 10.0f);
            }
            break;
        }
        case 1: {
            mOwner->SetPosition(mUnk14);
            mOwner->SetRotation(rot);
            if (mUnk78 != 0) {
                model->SetMotion(0, mUnk44[mUnk10], 0.0f, 0, 1, 0.1f, 1);
            } else {
                model->SetMotion(0, mUnk44[0], 0.0f, 1, 0, 0.1f, 1);
            }
            break;
        }
    }

    model->SetUnk34C(1);
    model->SetMotionSpeed(0, 1.0f);
    mUnk08 = mUnk78;
}

int ControlCliffhang::fn_801AB9E4(int pointId) {
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
    if (scene == 0) {
        return 0;
    }
    const gs::InteractionPointConnect* connect = scene->FindInteractionConnect(5, pointId);
    if (connect == 0) {
        return 0;
    }

    const gs::InteractionPoint& from = scene->mInteractionPointList[connect->mFrom];
    const gs::InteractionPoint& to = scene->mInteractionPointList[connect->mTo];
    mUnk14 = from.mPosition;
    mUnk20 = to.mPosition;
    mUnk2C = pointId;
    mUnk30 = to.mId;
    mUnk74 = 0.0f;
    mUnk78 = 0;
    mUnk40 = 1;

    atn::Vector3 normal;
    atn::Vector3 up(0.0f, 1.0f, 0.0f);
    if (to.mPosition.y > from.mPosition.y) {
        if (up.Dot((to.mPosition - from.mPosition).GetNormalize()) > 0.70710677f) {
            mUnk40 = 0;
        }
    } else {
        if (up.Dot((from.mPosition - to.mPosition).GetNormalize()) > 0.70710677f) {
            mUnk40 = 0;
        }
    }

    if (mUnk40 != 0) {
        atn::Vector3 dir(to.mPosition - from.mPosition);
        if (!(fabsf(dir.GetLength()) < FLT_EPSILON)) {
            dir.Normalize();
        }
        atn::Vector3 side = dir.CrossProduct(atn::Vector3(0.0f, 1.0f, 0.0f));
        if (fabsf(side.GetSquareLength()) < FLT_EPSILON) {
            side = dir.CrossProduct(atn::Vector3(0.0f, 0.0f, -1.0f));
        }
        if (!(fabsf(side.GetSquareLength()) < FLT_EPSILON)) {
            side.Normalize();
        }
        if (lbl_8087EE98->FindSegmentHitPosition(0, from.mPosition, from.mPosition + side * 5.0f, 0x80000000, 0,
                                                 0) != 0) {
            normal = side;
        } else {
            normal = -side;
        }
        if (dir.CrossProduct(normal).y < 0.0f) {
            mUnk10 = 3;
        } else {
            mUnk10 = 4;
        }
    } else {
        if (to.mPosition.y > from.mPosition.y) {
            mUnk10 = 1;
        } else {
            mUnk10 = 2;
        }
    }

    mUnk34 = atn::GetRotationFromDirection(normal);

    switch (from.mUnk18) {
        case 0:
            if (mUnk98 != 0) {
                mUnk44[0] = 0x205;
                mUnk58[0] = 0.0f;
                mUnk44[1] = 0x203;
                mUnk58[1] = 9.219f;
                mUnk44[2] = 0x202;
                mUnk58[2] = 9.219f;
                mUnk44[3] = 0x1F5;
                mUnk58[3] = 5.0f;
                mUnk44[4] = 0x1F6;
                mUnk58[4] = 5.0f;
            } else {
                mUnk44[0] = 0x1F9;
                mUnk58[0] = 0.0f;
                mUnk44[1] = 0x1FA;
                mUnk58[1] = 6.0f;
                mUnk44[2] = 0x1FA;
                mUnk58[2] = 6.0f;
                mUnk44[3] = 0x1F5;
                mUnk58[3] = 5.0f;
                mUnk44[4] = 0x1F6;
                mUnk58[4] = 5.0f;
            }
            break;
        case 1:
            mUnk44[0] = 0x1F9;
            mUnk58[0] = 0.0f;
            mUnk44[1] = 0x58;
            mUnk58[1] = 12.0f;
            mUnk44[2] = 0x58;
            mUnk58[2] = 12.0f;
            mUnk44[3] = 0x1F5;
            mUnk58[3] = 5.0f;
            mUnk44[4] = 0x1F6;
            mUnk58[4] = 5.0f;
            break;
        case 2:
            mUnk44[0] = 0x1FE;
            mUnk58[0] = 0.0f;
            mUnk44[1] = 0x1FA;
            mUnk58[1] = 6.0f;
            mUnk44[2] = 0x1FA;
            mUnk58[2] = 6.0f;
            mUnk44[3] = 0x1FC;
            mUnk58[3] = 5.0f;
            mUnk44[4] = 0x1FD;
            mUnk58[4] = 5.0f;
            break;
        case 3:
            mUnk44[mUnk10] = 0x57;
            mUnk58[mUnk10] = 10.0f;
            mUnk70 = 1;
            mUnk6C = mUnk58[mUnk10];
            mUnk78 = 1;
            break;
    }

    return 1;
}

int ControlCliffhang::fn_801AC14C() {
    int up = atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_26);
    int down = atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_25);
    int left = atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_23);
    int right = atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_24);
    int result = -1;
    if (mUnk10 == 1) {
        if (up != 0 && mUnk74 < 1.0f) {
            result = 1;
            mUnk70 = 1;
        } else if (down != 0 && (mUnk80 & 0x10) == 0x10) {
            mUnk94 = 1;
        }
    } else if (mUnk10 == 2) {
        if (up != 0 && mUnk74 > 0.0f) {
        } else if (down != 0 && mUnk74 < 1.0f) {
            mUnk70 = 1;
            result = 2;
        }
    } else if (mUnk10 == 3) {
        if (left != 0 && mUnk74 < 1.0f) {
            mUnk70 = 1;
            result = 3;
        } else if (right != 0 && mUnk74 > 0.0f) {
        }
    } else if (mUnk10 == 4) {
        if (left != 0 && mUnk74 > 0.0f) {
        } else if (right != 0 && mUnk74 < 1.0f) {
            mUnk70 = 1;
            result = 4;
        }
    }
    return result;
}

atn::Vector3 ControlCliffhang::VFunc03() const {
    CharaTask* owner = mOwner;
    int motionNo = owner->mModel.GetMotionNo(0);
    if (motionNo == 0x59 || motionNo == 0x206) {
        return atn::Lerp(mUnk84, owner->GetPosition(),
                         MIN(1.0f, MAX(0.0f, (owner->mModel.GetMotionFrame(0) - 40.0f) / 20.0f)));
    }
    return owner->GetPosition();
}

}  // namespace chr
