#include "CharaPointMove.h"

#include "AIManager.h"
#include "CharaTask.h"
#include "Config.h"
#include "Event/Manager.h"
#include "GameScene.h"
#include "GameTask.h"
#include "atn/ColliBase.h"
#include "atn/MatrixUtil.h"

// The scene of the game or, while there is no game, of the event viewer. Inlined at every use; the name is descriptive.
static inline GameScene* GetCurrentScene() {
    if (GameTask::instance_ != 0) {
        return GameTask::instance_->GetScene();
    }
    if (Event::Manager::s_Instance != 0) {
        return Event::Manager::s_Instance->mScene;
    }
    return 0;
}

inline atn::Vector3 CharaPointMove::GetPointPosition(int no) const {
    GameScene* scene = GetCurrentScene();
    if (HasFlag(2)) {
        return scene->mMovePointList[no - 1].mPosition;
    }
    if (HasFlag(0x10)) {
        atn::Vector3 up(0.0f, 1.0f, 0.0f);
        atn::Vector3 side = mUnk58.CrossProduct(up);
        if (0.0f == side.GetSquareLength()) {
            side = up;
        } else {
            side = side.GetNormalize();
        }
        return scene->GetRandomMovePosition(no, side);
    }
    return scene->GetRandomMovePosition(no);
}

CharaPointMove::CharaPointMove()
    : mHide(0), mUnk2C(1), mMovePointType(0), mOwner(0) {
    mUnk70.mPosition.Set(0.0f, 0.0f, 0.0f);
    mUnk70.mDirection.Set(0.0f, 0.0f, 1.0f);
    mUnk70.mStartRadius = 0.0f;
    mUnk70.mEndRadius = 0.0f;
    Reset();
    mUnk2C = 1;
}

void CharaPointMove::Reset() {
    if (mUnk2C == 0) {
        GameScene* scene = GetCurrentScene();
        if (scene != 0 && mHide > 0) {
            scene->mHidePointList[mHide - 1].mUnk3C = 0;
        }
    }
    mUnk40 = -1;
    mUnk48 = 0;
    mUnk90 = 0;
    mUnk64 = atn::constant::VEC3_ZERO;
    mUnk98 = 0;
    mUnk94 = 1;
    mNow = mNext = mDest = mHide = 0;
    mUnk10 = atn::constant::VEC3_ZERO;
    mUnk1C = 0;
    mUnk20 = 0;
    mTarget = 0;
    mUnk28 = 0.0f;
    mUnk2C = 0;
}

bool CharaPointMove::IsValid() const {
    GameScene* scene = GetCurrentScene();
    if (scene == 0) {
        return false;
    }
    if ((mNext > 0 && mNext <= scene->mMovePointNum && scene->mMovePointList[mNext - 1].mUnk2C == 0) ||
        (mDest > 0 && mDest <= scene->mMovePointNum && scene->mMovePointList[mDest - 1].mUnk2C == 0) ||
        (mHide > 0 && mHide <= scene->mHidePointNum && scene->mHidePointList[mHide - 1].mUnk38 == 0)) {
        return false;
    }
    if (mDest <= 0) {
        return false;
    }
    if (mUnk40 == 0 && mNext <= 0) {
        return false;
    }
    if (mUnk40 == 1 && mHide <= 0) {
        return false;
    }
    if ((mUnk40 == 4 || mUnk40 == 6 || mUnk40 == 7) && mTarget == 0) {
        return false;
    }
    return true;
}

int CharaPointMove::Start() {
    if (mOwner->CheckFlag(0x20)) {
        mUnk48 |= 0x10;
    }
    if (IsValid()) {
        if (mOwner->mHide) {
            mOwner->EndHide();
        }
        if (mOwner->mCrouch) {
            mOwner->SetCrouch(0);
        }
        GameScene* scene = GetCurrentScene();
        mUnk44 = mUnk40;
        if (!HasFlag(0x40) && CanGoStraight()) {
            GoToDestination();
        } else {
            switch (mUnk40) {
            case 0:
                mUnk4C = GetPointPosition(mNext);
                break;
            case 1:
                if (mNext > 0) {
                    mUnk40 = 0;
                    mUnk4C = GetPointPosition(mNext);
                } else {
                    mUnk4C = mUnk10;
                    mUnk94 = 0;
                }
                break;
            case 3:
                if (mNext > 0) {
                    mUnk40 = 0;
                    mUnk4C = GetPointPosition(mNext);
                } else {
                    mUnk4C = scene->FindPoint(mUnk20)->mPosition;
                    mUnk94 = 0;
                }
                break;
            case 4:
                if (mNext > 0) {
                    mUnk40 = 0;
                    mUnk4C = GetPointPosition(mNext);
                } else {
                    mUnk4C = mTarget->GetPosition();
                    mUnk94 = 0;
                }
                break;
            case 6:
                if (mNext > 0) {
                    mUnk40 = 0;
                    mUnk4C = GetPointPosition(mNext);
                } else {
                    mUnk4C = mOwner->GetPosition();
                    mUnk94 = 0;
                }
                break;
            case 5:
                if (mNext > 0) {
                    mUnk40 = 0;
                    mUnk4C = GetPointPosition(mNext);
                } else {
                    mUnk4C = mUnk30;
                    mUnk94 = 0;
                }
                break;
            case 7:
                if (mNext > 0) {
                    mUnk40 = 0;
                    mUnk4C = GetPointPosition(mNext);
                } else {
                    mUnk4C = mTarget->GetPosition();
                    atn::Vector3 offset = mTarget->GetFront();
                    offset.Transform(atn::RotMatrixY(mUnk9C));
                    mUnk4C += offset * 15.0f;
                    mUnk94 = 0;
                }
                break;
            }
            mUnk58 = mUnk4C - mOwner->GetPosition();
        }
        mUnk70 = FindSection(mNow, mNext);
        return 1;
    }
    mUnk2C = 1;
    return 0;
}

void CharaPointMove::Update() {
    if (!IsValid()) {
        Stop(0, 0, 0);
        return;
    }
    GameScene* scene = GetCurrentScene();
    mUnk58 = mUnk4C - mOwner->GetPosition();
    switch (mUnk40) {
    case 0:
        if (mUnk44 == 4) {
            mDest = scene->FindMovePoint(mTarget->GetPosition(), mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1);
        } else if (mUnk44 == 5) {
            mDest = scene->FindMovePoint(mUnk30, mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1);
        } else if (mUnk44 == 7) {
            atn::Vector3 position = mTarget->GetPosition();
            atn::Vector3 offset = mTarget->GetFront();
            offset.Transform(atn::RotMatrixY(mUnk9C));
            position += offset * 15.0f;
            mDest = scene->FindMovePoint(position, mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1);
        }
        if (mUnk58.GetSquareLength() < 100.0f) {
            mUnk90 = 0;
            if (mNext == mDest || CanGoStraight()) {
                GoToDestination();
            } else {
                mNow = mNext;
                mNext = scene->mUnkA0[mNext - 1].fn_803CD958(mDest - 1);
                if (mNext > 0) {
                    mUnk4C = GetPointPosition(mNext);
                } else {
                    mUnk4C = mOwner->GetPosition();
                }
                mUnk58 = mUnk4C - mOwner->GetPosition();
            }
        } else if (mUnk44 == 4) {
            atn::Vector3 difference = mTarget->GetPosition() - mOwner->GetPosition();
            if (fabsf(difference.y) > 30.0f) {
                difference.y = 0.0f;
            }
            if (difference.GetSquareLength() < mUnk28 * mUnk28) {
                Stop(0, 0, 0);
            }
        } else if (mUnk44 == 5) {
            if ((mOwner->GetPosition() - mUnk30).GetSquareLength() < mUnk28 * mUnk28) {
                GoToDestination();
            }
        } else if (mUnk44 == 6) {
            if ((mOwner->GetPosition() - mTarget->GetPosition()).GetSquareLength() < mUnk28 * mUnk28) {
                GoToDestination();
            }
        }
        break;
    case 1: {
        float radius = mOwner->GetCollisionRadius();
        if (mUnk58.GetSquareLength() < radius * 2.0f * radius * 2.0f ||
            (fabsf(mUnk58.y) < 10.0f &&
             mUnk58.GetSquareLengthXZ() < mOwner->GetCollisionRadius() * 1.5f * mOwner->GetCollisionRadius() * 1.5f)) {
            GameScene::HideWall wall;
            if (GameTask::instance_->FindHideWall(&wall, mOwner, 0, mHide)) {
                mOwner->StartHide(wall, 0);
                if (mUnk1C == 3) {
                    Stop(1, 0, 0);
                } else {
                    if (mUnk1C == 1) {
                        mOwner->mHideForward = 1;
                    } else {
                        mOwner->mHideForward = 0;
                    }
                    mUnk4C = scene->mHidePointList[mHide - 1].mPosition;
                    mUnk58 = mUnk1C == 1 ? wall.mDirection : -wall.mDirection;
                    mUnk40 = 2;
                }
            }
        }
        break;
    }
    case 2:
        mUnk90++;
        if ((mUnk58.GetSquareLength() < 2.0f && mUnk90 > 1) || mUnk90 > 90) {
            Stop(1, 0, 0);
        }
        break;
    case 3:
        if (mUnk58.GetSquareLength() < mUnk28 * mUnk28) {
            const gs::WarpPoint* point = scene->FindPoint(mUnk20);
            float angle = atn::NormalizeAngle(point->mRotationY - mOwner->mRotation.y);
            if (HasFlag(8) || fabsf(angle) < (float)M_PI / 15.0f) {
                Stop(0, 0, 0);
            } else {
                mUnk4C = mOwner->GetPosition();
                atn::Vector3 offset(0.0f, 0.0f, 0.1f);
                offset.Transform(atn::RotMatrixY(point->mRotationY));
                mUnk4C += offset;
                mUnk58 = mUnk4C - mOwner->GetPosition();
            }
        }
        break;
    case 4:
        if (mUnk58.GetSquareLength() < mUnk28 * mUnk28 ||
            (fabsf(mUnk58.y) > 30.0f && mUnk58.GetSquareLengthXZ() < mUnk28 * mUnk28)) {
            Stop(0, 0, 0);
        } else {
            mUnk4C = mTarget->GetPosition();
            mUnk58 = mUnk4C - mOwner->GetPosition();
        }
        break;
    case 5:
        if (mUnk58.GetSquareLength() < mUnk28 * mUnk28) {
            float angle = atn::NormalizeAngle(mUnk3C - mOwner->mRotation.y);
            if (HasFlag(8) || fabsf(angle) < (float)M_PI / 15.0f) {
                Stop(0, 0, 0);
            } else {
                mUnk4C = mOwner->GetPosition();
                atn::Vector3 offset(0.0f, 0.0f, 0.1f);
                offset.Transform(atn::RotMatrixY(mUnk3C));
                mUnk4C += offset;
                mUnk58 = mUnk4C - mOwner->GetPosition();
            }
        } else {
            mUnk4C = mUnk30;
            mUnk58 = mUnk4C - mOwner->GetPosition();
        }
        break;
    case 6:
        mUnk58 = atn::constant::VEC3_ZERO;
        if ((mOwner->GetPosition() - mTarget->GetPosition()).GetSquareLength() >= mUnk28 * mUnk28 * 1.2f * 1.2f) {
            int no = scene->FindMovePoint(mTarget->GetPosition(), mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1);
            if (no != mDest) {
                Restart();
            }
        }
        break;
    case 7:
        if (mUnk58.GetSquareLength() < mUnk28 * mUnk28) {
            Stop(0, 0, 0);
        } else {
            mUnk4C = mTarget->GetPosition();
            atn::Vector3 offset = mTarget->GetFront();
            offset.Transform(atn::RotMatrixY(mUnk9C));
            mUnk4C += offset * 15.0f;
            mUnk58 = mUnk4C - mOwner->GetPosition();
        }
        break;
    }
    mUnk70 = FindSection(mNow, mNext);
    if (!HasFlag(0x20)) {
        if ((mUnk64 - mOwner->GetPosition()).GetSquareLength() < mOwner->mVelocity.GetSquareLength() * 0.25f) {
            if (++mUnk98 > 30) {
                Restart();
            }
        } else {
            mUnk98 = 0;
        }
    }
    mUnk64 = mOwner->GetPosition();
}

float CharaPointMove::GetDistance() const {
    switch (mUnk40) {
    case 0:
        if (mUnk44 == 4) {
            return (mTarget->GetPosition() - mOwner->GetPosition()).GetLength();
        } else if (mUnk44 == 5) {
            return (mUnk30 - mOwner->GetPosition()).GetLength();
        } else if (mUnk44 == 7) {
            atn::Vector3 position = mTarget->GetPosition();
            atn::Vector3 offset = mTarget->GetFront();
            offset.Transform(atn::RotMatrixY(mUnk9C));
            position += offset * 15.0f;
            return (position - mOwner->GetPosition()).GetLength();
        }
        return (GetPointPosition(mDest) - mOwner->GetPosition()).GetLength();
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
        return mUnk58.GetLength();
    case 6:
        return (mTarget->GetPosition() - mOwner->GetPosition()).GetLength();
    }
    return -1.0f;
}

void CharaPointMove::Stop(int keepHide, int keepGuard, int c) {
    mUnk4C = mOwner->mPosition;
    mUnk58 = atn::constant::VEC3_ZERO;
    if (mOwner->IsUnkD()) {
        mOwner->fn_8016EB48(keepHide, keepGuard, c);
    }
    mUnk2C = 1;
    if (!mOwner->mHide && mUnk44 == 1) {
        int no = mHide;
        if (no > 0) {
            GameScene* scene = GetCurrentScene();
            if (scene != 0 && scene->mHidePointList[no - 1].mUnk3C != 0) {
                scene->mHidePointList[no - 1].mUnk3C = 0;
            }
        }
    }
}

bool CharaPointMove::StopUnlessKept() {
    bool isStopped = !HasFlag(1);
    if (isStopped) {
        Stop(0, 0, 0);
        return true;
    }
    return false;
}

void CharaPointMove::Restart() {
    switch (mUnk44) {
    case 0:
        SetPoint(mDest, mOwner->GetPosition(), mUnk48);
        break;
    case 1:
        StartHidePoint(mHide, mOwner->GetPosition(), mUnk48);
        break;
    case 2:
        return;
    case 3:
        SetWarpPoint(mUnk20, mOwner->GetPosition(), mUnk48);
        break;
    case 4:
        SetTarget(mTarget, mOwner->GetPosition(), mUnk48);
        break;
    case 5:
        SetPosition(mUnk30, mOwner->GetPosition(), mUnk3C, mUnk48);
        break;
    case 6:
        fn_80128B20(mTarget, mOwner->GetPosition(), mUnk28, mUnk48);
        break;
    case 7:
        fn_80128C08(mTarget, mOwner->GetPosition(), mUnk9C, mUnk48);
        break;
    }
    Start();
}

void CharaPointMove::SetPoint(int no, const atn::Vector3& position, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene != 0 && no > 0) {
        Reset();
        int start = scene->FindMovePoint(position, mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1);
        if (start > 0) {
            mUnk40 = 0;
            mUnk48 = flags;
            mDest = no;
            mNow = start;
            mNext = scene->mUnkA0[start - 1].fn_803CD958(no - 1);
            gs::MovePoint* point = &scene->mMovePointList[mNow - 1];
            if (mNext > 0) {
                if ((point->mPosition - position).GetSquareLength() >= point->mRadius * point->mRadius) {
                    const gs::MovePoint* next = &scene->mMovePointList[mNext - 1];
                    atn::Vector3 offset(0.0f, 10.0f, 0.0f);
                    atn::Vector3 from = position + offset;
                    atn::Vector3 to = next->mPosition + offset;
                    if (lbl_8087EE98->FindSegmentHitPosition(0, from, to, 0x80000000, 0, 0)) {
                        mNext = mNow;
                    }
                }
            }
        }
    }
}

void CharaPointMove::StartHidePoint(int no, const atn::Vector3& position, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene != 0 && no > 0) {
        Reset();
        atn::Vector3 hidePosition;
        int unk;
        int isFound = AIManager::Instance()->GetHidePosition(&hidePosition, &unk, no, 0);
        if (isFound) {
            int point = scene->FindMovePoint(scene->mHidePointList[no - 1].mPosition, mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1);
            SetPoint(point, position, flags);
            scene->mHidePointList[no - 1].mUnk3C = 1;
            mHide = no;
            mUnk10 = hidePosition;
            mUnk1C = unk;
        }
        mUnk40 = 1;
        mUnk48 = flags;
    }
}

void CharaPointMove::SetWarpPoint(int id, const atn::Vector3& position, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene != 0) {
        const gs::WarpPoint* point = scene->FindPoint(id);
        if (point != 0) {
            Reset();
            SetPoint(scene->FindMovePoint(point->mPosition, mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1), position,
                     flags);
            mUnk40 = 3;
            mUnk48 = flags;
            mUnk20 = id;
            mUnk28 = 3.0f;
        }
    }
}

void CharaPointMove::SetTarget(CharaTask* target, const atn::Vector3& position, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene == 0 || target == 0) {
        return;
    }
    Reset();
    SetPoint(scene->FindMovePoint(target->mPosition, mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1), position, flags);
    mUnk40 = 4;
    mUnk48 = flags;
    mTarget = target;
    float distance = 5.0f + (mOwner->GetCollisionRadius() + target->GetCollisionRadius());
    mUnk28 = 30.0f > distance ? 30.0f : distance;
}

void CharaPointMove::SetPosition(const atn::Vector3& target, const atn::Vector3& position, float rotationY, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene != 0) {
        Reset();
        SetPoint(scene->FindMovePoint(target, mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1), position, flags);
        mUnk40 = 5;
        mUnk48 = flags;
        mUnk30 = target;
        mUnk3C = rotationY;
        mUnk28 = 3.0f;
    }
}

void CharaPointMove::fn_80128B20(CharaTask* target, const atn::Vector3& position, float distance, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene == 0 || target == 0) {
        return;
    }
    Reset();
    SetPoint(scene->FindMovePoint(target->mPosition, mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1), position, flags);
    mUnk40 = 6;
    mUnk48 = flags;
    mTarget = target;
    mUnk28 = distance;
}

void CharaPointMove::fn_80128C08(CharaTask* target, const atn::Vector3& position, float rotationY, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene == 0 || target == 0) {
        return;
    }
    Reset();
    SetPoint(scene->FindMovePoint(target->mPosition, mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1), position, flags);
    mUnk40 = 7;
    mUnk48 = flags;
    mTarget = target;
    mUnk28 = 30.0f;
    mUnk9C = rotationY;
}

bool CharaPointMove::CanGoStraight() const {
    if (Config::instance_->mUnk060 == 0) {
        return false;
    }
    if (HasFlag(2) || HasFlag(4)) {
        return false;
    }
    GameScene* scene = GetCurrentScene();
    atn::Vector3 offset(0.0f, mOwner->GetCollisionRadius(), 0.0f);
    atn::Vector3 from = mOwner->GetPosition() + offset;
    atn::Vector3 to;
    switch (mUnk44) {
    case 1:
        to = mUnk10 + offset;
        break;
    case 3:
        to = scene->FindPoint(mUnk20)->mPosition + offset;
        break;
    case 4:
    case 7:
        if (mNext <= 0) {
            return true;
        }
        return false;
    case 5:
        to = mUnk30 + offset;
        break;
    default:
        return false;
    }
    atn::Vector3 direction = to - from;
    if (direction.GetSquareLength() < 0.0001f) {
        return true;
    }
    direction.Normalize();
    atn::Vector3 side = direction.CrossProduct(atn::Vector3(0.0f, 1.0f, 0.0f));
    if (fabsf(side.GetSquareLength()) < FLT_EPSILON) {
        side = direction.CrossProduct(atn::Vector3(0.0f, 0.0f, -1.0f));
        if (fabsf(side.GetSquareLength()) < FLT_EPSILON) {
            return true;
        }
    }
    side.Normalize();
    side *= mOwner->GetCollisionRadius();
    if (lbl_8087EE98->FindSegmentHitPosition(0, from + side, to + side, 0x80000000, 0, 0) ||
        lbl_8087EE98->FindSegmentHitPosition(0, from - side, to - side, 0x80000000, 0, 0)) {
        return false;
    }
    return true;
}

void CharaPointMove::GoToDestination() {
    GameScene* scene = GetCurrentScene();
    switch (mUnk44) {
    case 1:
        mNow = mDest;
        mUnk4C = mUnk10;
        mUnk58 = mUnk4C - mOwner->GetPosition();
        break;
    case 3:
        mNow = mDest;
        mUnk4C = scene->FindPoint(mUnk20)->mPosition;
        mUnk58 = mUnk4C - mOwner->GetPosition();
        break;
    case 4:
    case 6:
    case 7:
        if (mOwner->GetAIData()->mUnkB4 > 0 && mTarget->GetAIData()->mUnkB4 > 0 &&
            mOwner->GetAIData()->mUnkB4 != mTarget->GetAIData()->mUnkB4) {
            Stop(0, 0, 0);
        } else {
            mNow = mDest;
            mUnk4C = mTarget->GetPosition();
            mUnk58 = mUnk4C - mOwner->GetPosition();
        }
        if (mUnk44 == 6) {
            mUnk48 |= 0x20;
        }
        break;
    case 5:
        mNow = mDest;
        mUnk4C = mUnk30;
        mUnk58 = mUnk4C - mOwner->GetPosition();
        break;
    default:
        Stop(0, 0, 0);
        break;
    }
    mUnk40 = mUnk44;
    mUnk94 = 0;
}

CharaPointMove::Section CharaPointMove::FindSection(int start, int end) {
    GameScene* scene = GetCurrentScene();
    Section section;
    if (start > 0 && end > 0 && start != end) {
        section.mPosition = scene->mMovePointList[start - 1].mPosition;
        section.mDirection = scene->mMovePointList[end - 1].mPosition - section.mPosition;
        section.mStartRadius = scene->mMovePointList[start - 1].mRadius;
        section.mEndRadius = scene->mMovePointList[end - 1].mRadius;
    } else if (end > 0) {
        section.mPosition = mOwner->GetPosition();
        section.mDirection = scene->mMovePointList[end - 1].mPosition - section.mPosition;
        section.mStartRadius = scene->mMovePointList[end - 1].mRadius;
        section.mEndRadius = scene->mMovePointList[end - 1].mRadius;
    } else {
        section.mPosition = mUnk70.mPosition;
        section.mDirection = mUnk70.mDirection;
        section.mStartRadius = mUnk70.mStartRadius;
        section.mEndRadius = mUnk70.mEndRadius;
    }
    return section;
}
