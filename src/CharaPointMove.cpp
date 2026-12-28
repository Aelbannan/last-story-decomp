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
        atn::Vector3 side = mMoveVector.CrossProduct(up);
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
    : mHide(0), mIsStopped(1), mMovePointType(0), mOwner(0) {
    mSection.mPosition.Set(0.0f, 0.0f, 0.0f);
    mSection.mDirection.Set(0.0f, 0.0f, 1.0f);
    mSection.mStartRadius = 0.0f;
    mSection.mEndRadius = 0.0f;
    Reset();
    mIsStopped = 1;
}

void CharaPointMove::Reset() {
    if (mIsStopped == 0) {
        GameScene* scene = GetCurrentScene();
        if (scene != 0 && mHide > 0) {
            scene->mHidePointList[mHide - 1].mIsUsed = 0;
        }
    }
    mMoveKind = -1;
    mFlags = 0;
    mHideMoveFrame = 0;
    mLastPosition = atn::constant::VEC3_ZERO;
    mStuckFrame = 0;
    mUsePoints = 1;
    mNow = mNext = mDest = mHide = 0;
    mHidePosition = atn::constant::VEC3_ZERO;
    mHideSide = 0;
    mWarpPointId = 0;
    mTarget = 0;
    mGoalDistance = 0.0f;
    mIsStopped = 0;
}

bool CharaPointMove::IsValid() const {
    GameScene* scene = GetCurrentScene();
    if (scene == 0) {
        return false;
    }
    if ((mNext > 0 && mNext <= scene->mMovePointNum && scene->mMovePointList[mNext - 1].mEnable == 0) ||
        (mDest > 0 && mDest <= scene->mMovePointNum && scene->mMovePointList[mDest - 1].mEnable == 0) ||
        (mHide > 0 && mHide <= scene->mHidePointNum && scene->mHidePointList[mHide - 1].mEnable == 0)) {
        return false;
    }
    if (mDest <= 0) {
        return false;
    }
    if (mMoveKind == 0 && mNext <= 0) {
        return false;
    }
    if (mMoveKind == 1 && mHide <= 0) {
        return false;
    }
    if ((mMoveKind == 4 || mMoveKind == 6 || mMoveKind == 7) && mTarget == 0) {
        return false;
    }
    return true;
}

int CharaPointMove::Start() {
    if (mOwner->CheckFlag(0x20)) {
        mFlags |= 0x10;
    }
    if (IsValid()) {
        if (mOwner->mHide) {
            mOwner->EndHide();
        }
        if (mOwner->mCrouch) {
            mOwner->SetCrouch(0);
        }
        GameScene* scene = GetCurrentScene();
        mDestKind = mMoveKind;
        if (!HasFlag(0x40) && CanGoStraight()) {
            GoToDestination();
        } else {
            switch (mMoveKind) {
            case 0:
                mNextPosition = GetPointPosition(mNext);
                break;
            case 1:
                if (mNext > 0) {
                    mMoveKind = 0;
                    mNextPosition = GetPointPosition(mNext);
                } else {
                    mNextPosition = mHidePosition;
                    mUsePoints = 0;
                }
                break;
            case 3:
                if (mNext > 0) {
                    mMoveKind = 0;
                    mNextPosition = GetPointPosition(mNext);
                } else {
                    mNextPosition = scene->FindPoint(mWarpPointId)->mPosition;
                    mUsePoints = 0;
                }
                break;
            case 4:
                if (mNext > 0) {
                    mMoveKind = 0;
                    mNextPosition = GetPointPosition(mNext);
                } else {
                    mNextPosition = mTarget->GetPosition();
                    mUsePoints = 0;
                }
                break;
            case 6:
                if (mNext > 0) {
                    mMoveKind = 0;
                    mNextPosition = GetPointPosition(mNext);
                } else {
                    mNextPosition = mOwner->GetPosition();
                    mUsePoints = 0;
                }
                break;
            case 5:
                if (mNext > 0) {
                    mMoveKind = 0;
                    mNextPosition = GetPointPosition(mNext);
                } else {
                    mNextPosition = mTargetPosition;
                    mUsePoints = 0;
                }
                break;
            case 7:
                if (mNext > 0) {
                    mMoveKind = 0;
                    mNextPosition = GetPointPosition(mNext);
                } else {
                    mNextPosition = mTarget->GetPosition();
                    atn::Vector3 offset = mTarget->GetFront();
                    offset.Transform(atn::RotMatrixY(mTargetOffsetAngle));
                    mNextPosition += offset * 15.0f;
                    mUsePoints = 0;
                }
                break;
            }
            mMoveVector = mNextPosition - mOwner->GetPosition();
        }
        mSection = FindSection(mNow, mNext);
        return 1;
    }
    mIsStopped = 1;
    return 0;
}

void CharaPointMove::Update() {
    if (!IsValid()) {
        Stop(0, 0, 0);
        return;
    }
    GameScene* scene = GetCurrentScene();
    mMoveVector = mNextPosition - mOwner->GetPosition();
    switch (mMoveKind) {
    case 0:
        if (mDestKind == 4) {
            mDest = scene->FindMovePoint(mTarget->GetPosition(), mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1);
        } else if (mDestKind == 5) {
            mDest = scene->FindMovePoint(mTargetPosition, mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1);
        } else if (mDestKind == 7) {
            atn::Vector3 position = mTarget->GetPosition();
            atn::Vector3 offset = mTarget->GetFront();
            offset.Transform(atn::RotMatrixY(mTargetOffsetAngle));
            position += offset * 15.0f;
            mDest = scene->FindMovePoint(position, mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1);
        }
        if (mMoveVector.GetSquareLength() < 100.0f) {
            mHideMoveFrame = 0;
            if (mNext == mDest || CanGoStraight()) {
                GoToDestination();
            } else {
                mNow = mNext;
                mNext = scene->mPointConnectList[mNext - 1].GetNextNo(mDest - 1);
                if (mNext > 0) {
                    mNextPosition = GetPointPosition(mNext);
                } else {
                    mNextPosition = mOwner->GetPosition();
                }
                mMoveVector = mNextPosition - mOwner->GetPosition();
            }
        } else if (mDestKind == 4) {
            atn::Vector3 difference = mTarget->GetPosition() - mOwner->GetPosition();
            if (fabsf(difference.y) > 30.0f) {
                difference.y = 0.0f;
            }
            if (difference.GetSquareLength() < mGoalDistance * mGoalDistance) {
                Stop(0, 0, 0);
            }
        } else if (mDestKind == 5) {
            if ((mOwner->GetPosition() - mTargetPosition).GetSquareLength() < mGoalDistance * mGoalDistance) {
                GoToDestination();
            }
        } else if (mDestKind == 6) {
            if ((mOwner->GetPosition() - mTarget->GetPosition()).GetSquareLength() < mGoalDistance * mGoalDistance) {
                GoToDestination();
            }
        }
        break;
    case 1: {
        float radius = mOwner->GetCollisionRadius();
        if (mMoveVector.GetSquareLength() < radius * 2.0f * radius * 2.0f ||
            (fabsf(mMoveVector.y) < 10.0f &&
             mMoveVector.GetSquareLengthXZ() < mOwner->GetCollisionRadius() * 1.5f * mOwner->GetCollisionRadius() * 1.5f)) {
            GameScene::HideWall wall;
            if (GameTask::instance_->FindHideWall(&wall, mOwner, 0, mHide)) {
                mOwner->StartHide(wall, 0);
                if (mHideSide == 3) {
                    Stop(1, 0, 0);
                } else {
                    if (mHideSide == 1) {
                        mOwner->mHideForward = 1;
                    } else {
                        mOwner->mHideForward = 0;
                    }
                    mNextPosition = scene->mHidePointList[mHide - 1].mPosition;
                    mMoveVector = mHideSide == 1 ? wall.mDirection : -wall.mDirection;
                    mMoveKind = 2;
                }
            }
        }
        break;
    }
    case 2:
        mHideMoveFrame++;
        if ((mMoveVector.GetSquareLength() < 2.0f && mHideMoveFrame > 1) || mHideMoveFrame > 90) {
            Stop(1, 0, 0);
        }
        break;
    case 3:
        if (mMoveVector.GetSquareLength() < mGoalDistance * mGoalDistance) {
            const gs::WarpPoint* point = scene->FindPoint(mWarpPointId);
            float angle = atn::NormalizeAngle(point->mRotationY - mOwner->mRotation.y);
            if (HasFlag(8) || fabsf(angle) < (float)M_PI / 15.0f) {
                Stop(0, 0, 0);
            } else {
                mNextPosition = mOwner->GetPosition();
                atn::Vector3 offset(0.0f, 0.0f, 0.1f);
                offset.Transform(atn::RotMatrixY(point->mRotationY));
                mNextPosition += offset;
                mMoveVector = mNextPosition - mOwner->GetPosition();
            }
        }
        break;
    case 4:
        if (mMoveVector.GetSquareLength() < mGoalDistance * mGoalDistance ||
            (fabsf(mMoveVector.y) > 30.0f && mMoveVector.GetSquareLengthXZ() < mGoalDistance * mGoalDistance)) {
            Stop(0, 0, 0);
        } else {
            mNextPosition = mTarget->GetPosition();
            mMoveVector = mNextPosition - mOwner->GetPosition();
        }
        break;
    case 5:
        if (mMoveVector.GetSquareLength() < mGoalDistance * mGoalDistance) {
            float angle = atn::NormalizeAngle(mTargetRotationY - mOwner->mRotation.y);
            if (HasFlag(8) || fabsf(angle) < (float)M_PI / 15.0f) {
                Stop(0, 0, 0);
            } else {
                mNextPosition = mOwner->GetPosition();
                atn::Vector3 offset(0.0f, 0.0f, 0.1f);
                offset.Transform(atn::RotMatrixY(mTargetRotationY));
                mNextPosition += offset;
                mMoveVector = mNextPosition - mOwner->GetPosition();
            }
        } else {
            mNextPosition = mTargetPosition;
            mMoveVector = mNextPosition - mOwner->GetPosition();
        }
        break;
    case 6:
        mMoveVector = atn::constant::VEC3_ZERO;
        if ((mOwner->GetPosition() - mTarget->GetPosition()).GetSquareLength() >= mGoalDistance * mGoalDistance * 1.2f * 1.2f) {
            int no = scene->FindMovePoint(mTarget->GetPosition(), mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1);
            if (no != mDest) {
                Restart();
            }
        }
        break;
    case 7:
        if (mMoveVector.GetSquareLength() < mGoalDistance * mGoalDistance) {
            Stop(0, 0, 0);
        } else {
            mNextPosition = mTarget->GetPosition();
            atn::Vector3 offset = mTarget->GetFront();
            offset.Transform(atn::RotMatrixY(mTargetOffsetAngle));
            mNextPosition += offset * 15.0f;
            mMoveVector = mNextPosition - mOwner->GetPosition();
        }
        break;
    }
    mSection = FindSection(mNow, mNext);
    if (!HasFlag(0x20)) {
        if ((mLastPosition - mOwner->GetPosition()).GetSquareLength() < mOwner->mVelocity.GetSquareLength() * 0.25f) {
            if (++mStuckFrame > 30) {
                Restart();
            }
        } else {
            mStuckFrame = 0;
        }
    }
    mLastPosition = mOwner->GetPosition();
}

float CharaPointMove::GetDistance() const {
    switch (mMoveKind) {
    case 0:
        if (mDestKind == 4) {
            return (mTarget->GetPosition() - mOwner->GetPosition()).GetLength();
        } else if (mDestKind == 5) {
            return (mTargetPosition - mOwner->GetPosition()).GetLength();
        } else if (mDestKind == 7) {
            atn::Vector3 position = mTarget->GetPosition();
            atn::Vector3 offset = mTarget->GetFront();
            offset.Transform(atn::RotMatrixY(mTargetOffsetAngle));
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
        return mMoveVector.GetLength();
    case 6:
        return (mTarget->GetPosition() - mOwner->GetPosition()).GetLength();
    }
    return -1.0f;
}

void CharaPointMove::Stop(int keepHide, int keepGuard, int c) {
    mNextPosition = mOwner->mPosition;
    mMoveVector = atn::constant::VEC3_ZERO;
    if (mOwner->IsLiving()) {
        mOwner->ResetControl(keepHide, keepGuard, c);
    }
    mIsStopped = 1;
    if (!mOwner->mHide && mDestKind == 1) {
        int no = mHide;
        if (no > 0) {
            GameScene* scene = GetCurrentScene();
            if (scene != 0 && scene->mHidePointList[no - 1].mIsUsed != 0) {
                scene->mHidePointList[no - 1].mIsUsed = 0;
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
    switch (mDestKind) {
    case 0:
        SetPoint(mDest, mOwner->GetPosition(), mFlags);
        break;
    case 1:
        StartHidePoint(mHide, mOwner->GetPosition(), mFlags);
        break;
    case 2:
        return;
    case 3:
        SetWarpPoint(mWarpPointId, mOwner->GetPosition(), mFlags);
        break;
    case 4:
        SetTarget(mTarget, mOwner->GetPosition(), mFlags);
        break;
    case 5:
        SetPosition(mTargetPosition, mOwner->GetPosition(), mTargetRotationY, mFlags);
        break;
    case 6:
        SetTargetDistance(mTarget, mOwner->GetPosition(), mGoalDistance, mFlags);
        break;
    case 7:
        SetTargetAngle(mTarget, mOwner->GetPosition(), mTargetOffsetAngle, mFlags);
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
            mMoveKind = 0;
            mFlags = flags;
            mDest = no;
            mNow = start;
            mNext = scene->mPointConnectList[start - 1].GetNextNo(no - 1);
            gs::MovePoint* point = &scene->mMovePointList[mNow - 1];
            if (mNext > 0) {
                if ((point->mPosition - position).GetSquareLength() >= point->mRadius * point->mRadius) {
                    const gs::MovePoint* next = &scene->mMovePointList[mNext - 1];
                    atn::Vector3 offset(0.0f, 10.0f, 0.0f);
                    atn::Vector3 from = position + offset;
                    atn::Vector3 to = next->mPosition + offset;
                    if (gColliList->FindSegmentHitPosition(0, from, to, 0x80000000, 0, 0)) {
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
            scene->mHidePointList[no - 1].mIsUsed = 1;
            mHide = no;
            mHidePosition = hidePosition;
            mHideSide = unk;
        }
        mMoveKind = 1;
        mFlags = flags;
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
            mMoveKind = 3;
            mFlags = flags;
            mWarpPointId = id;
            mGoalDistance = 3.0f;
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
    mMoveKind = 4;
    mFlags = flags;
    mTarget = target;
    float distance = 5.0f + (mOwner->GetCollisionRadius() + target->GetCollisionRadius());
    mGoalDistance = 30.0f > distance ? 30.0f : distance;
}

void CharaPointMove::SetPosition(const atn::Vector3& target, const atn::Vector3& position, float rotationY, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene != 0) {
        Reset();
        SetPoint(scene->FindMovePoint(target, mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1), position, flags);
        mMoveKind = 5;
        mFlags = flags;
        mTargetPosition = target;
        mTargetRotationY = rotationY;
        mGoalDistance = 3.0f;
    }
}

void CharaPointMove::SetTargetDistance(CharaTask* target, const atn::Vector3& position, float distance, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene == 0 || target == 0) {
        return;
    }
    Reset();
    SetPoint(scene->FindMovePoint(target->mPosition, mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1), position, flags);
    mMoveKind = 6;
    mFlags = flags;
    mTarget = target;
    mGoalDistance = distance;
}

void CharaPointMove::SetTargetAngle(CharaTask* target, const atn::Vector3& position, float rotationY, int flags) {
    GameScene* scene = GetCurrentScene();
    if (scene == 0 || target == 0) {
        return;
    }
    Reset();
    SetPoint(scene->FindMovePoint(target->mPosition, mOwner->GetColliMask(), 0, mMovePointType, -1.0f, 1), position, flags);
    mMoveKind = 7;
    mFlags = flags;
    mTarget = target;
    mGoalDistance = 30.0f;
    mTargetOffsetAngle = rotationY;
}

bool CharaPointMove::CanGoStraight() const {
    if (Config::instance_->mEnableGoStraight == 0) {
        return false;
    }
    if (HasFlag(2) || HasFlag(4)) {
        return false;
    }
    GameScene* scene = GetCurrentScene();
    atn::Vector3 offset(0.0f, mOwner->GetCollisionRadius(), 0.0f);
    atn::Vector3 from = mOwner->GetPosition() + offset;
    atn::Vector3 to;
    switch (mDestKind) {
    case 1:
        to = mHidePosition + offset;
        break;
    case 3:
        to = scene->FindPoint(mWarpPointId)->mPosition + offset;
        break;
    case 4:
    case 7:
        if (mNext <= 0) {
            return true;
        }
        return false;
    case 5:
        to = mTargetPosition + offset;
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
    if (gColliList->FindSegmentHitPosition(0, from + side, to + side, 0x80000000, 0, 0) ||
        gColliList->FindSegmentHitPosition(0, from - side, to - side, 0x80000000, 0, 0)) {
        return false;
    }
    return true;
}

void CharaPointMove::GoToDestination() {
    GameScene* scene = GetCurrentScene();
    switch (mDestKind) {
    case 1:
        mNow = mDest;
        mNextPosition = mHidePosition;
        mMoveVector = mNextPosition - mOwner->GetPosition();
        break;
    case 3:
        mNow = mDest;
        mNextPosition = scene->FindPoint(mWarpPointId)->mPosition;
        mMoveVector = mNextPosition - mOwner->GetPosition();
        break;
    case 4:
    case 6:
    case 7:
        if (mOwner->GetAIData()->mAreaID > 0 && mTarget->GetAIData()->mAreaID > 0 &&
            mOwner->GetAIData()->mAreaID != mTarget->GetAIData()->mAreaID) {
            Stop(0, 0, 0);
        } else {
            mNow = mDest;
            mNextPosition = mTarget->GetPosition();
            mMoveVector = mNextPosition - mOwner->GetPosition();
        }
        if (mDestKind == 6) {
            mFlags |= 0x20;
        }
        break;
    case 5:
        mNow = mDest;
        mNextPosition = mTargetPosition;
        mMoveVector = mNextPosition - mOwner->GetPosition();
        break;
    default:
        Stop(0, 0, 0);
        break;
    }
    mMoveKind = mDestKind;
    mUsePoints = 0;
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
        section.mPosition = mSection.mPosition;
        section.mDirection = mSection.mDirection;
        section.mStartRadius = mSection.mStartRadius;
        section.mEndRadius = mSection.mEndRadius;
    }
    return section;
}
