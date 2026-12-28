#include "CharaAIData.h"

#include <stdlib.h>
#include <string.h>

#include "AIManager.h"
#include "BattleCharaTask.h"
#include "CharaTask.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GimmickCommon.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/ColliBase.h"

// Finds what a line from from to to hits first; hit may be null.

// 0x8011BD14
CharaAIData::CharaAIData()
    : mState(0),
      mStateTimer(0),
      mUnk08(0),
      mUnkB4(0),
      mUnkB8(0),
      mTime(0),
      mUnkC0(0),
      mTarget(0),
      mPrevTarget(0),
      mUnkCC(0),
      mUnkD0(0),
      mUnkD4(0),
      mActionFlag(0),
      mUnkDC(0),
      mUnkE0_8000(0),
      mActEndFlg(0),
      mUnkE0_2000(0),
      mUnkE0_1000(0),
      mUnkE0_0800(0),
      mUnkE0_0400(0),
      mActMode(0),
      mOldActMode(0),
      mActModeSub(0),
      mUnkE8(0),
      mActCount(0),
      mUnkF8(0.0f, 0.0f, 0.0f),
      mUnk108(0.0f),
      mUnk10C(0),
      mUnk110(0),
      mUnk114(0),
      mUnk118(0),
      mUnk2B0(0),
      mUnk2B4(0),
      mUnk2B8(0) {
    fn_8011BE54();
    memset(mUnkF0, 0, sizeof(mUnkF0));
    mPointMove.Reset();
}

// 0x8011BE54
void CharaAIData::fn_8011BE54() {
    mActionFlag &= ~6;
    memset(mUnk140, 0, sizeof(mUnk140));
    memset(mUnk1A0, 0, sizeof(mUnk1A0));
    memset(mComment, 0, sizeof(mComment));
}

// 0x8011BEB8
void CharaAIData::ClearAction(int clearGimmick) {
    mState = 0;
    if (clearGimmick != 0) {
        mUnkD0 = 0;
    }
    mTime = 0;
    SetAction(0);
    mPointMove.Reset();
    mActionFlag |= 4;
}

// 0x8011BF3C
atn::Vector3 CharaAIData::GetTargetPosition(int kind) const {
    if (mUnkD0 != 0) {
        return mUnkD0->GetCenterPosition();
    }
    if (mTarget != 0) {
        return mTarget->GetTargetPosition(kind);
    }
    return atn::constant::VEC3_ZERO;
}

// 0x8011BF94
void CharaAIData::Clear() {
    ClearAction(1);
    mUnkB4 = 0;
    mActionFlag &= ~1;
    mUnkB8 = 0;
    mUnk118 = 0;
    mUnk2B0 = 0;
    mTarget = 0;
    mPrevTarget = 0;
    mUnkD0 = 0;
    mUnkCC = 0;
    mUnkD4 = 0;
    mUnkDC = 0;
    mUnkC0 = 0;
}

// 0x8011C044
void CharaAIData::SetAction(int action) {
    mOldActMode = mActMode;
    mActMode = action;
    mActModeSub = 0;
    mActEndFlg = 0;
    mUnkE8 = 0;
    mActCount = 0;
    mPointMove.Reset();
}

// 0x8011C074
void CharaAIData::StartAction(CharaTask* chara, int action) {
    SetAction(action);
    if (mActMode == 4 || (mActMode == 0 && !lbl_8087EE68->fn_80018BAC(chara))) {
        chara->mGuard = 1;
        chara->mLookTarget = mTarget;
    } else {
        chara->mLookTarget = 0;
        chara->mGuard = 0;
    }
    if (chara->mHide) {
        if (mActMode != 0 && mActMode != 6 && mActMode != 7) {
            int side = chara->FindHideSide();
            if ((side == 1 || side == 2) && chara->fn_8014FCC4() && rand() % 100 < 50) {
                chara->StartDive(chara->FindHideSide() == 1 ? -chara->mHideDirection : chara->mHideDirection);
            }
            chara->EndHide();
        }
        if (!chara->HasHideSide() && mActMode == 6) {
            chara->fn_80153FA0();
        } else if (chara->HasHideSide() && mOldActMode == 6 && mActMode != 6) {
            chara->fn_80154344();
        }
    } else if (!chara->mCrouch && mActMode == 6) {
        chara->SetCrouch(1);
    } else if (chara->mCrouch && mOldActMode == 6 && mActMode != 6 && mActMode != 0) {
        chara->SetCrouch(0);
    }
}

// 0x8011C2D4
void CharaAIData::fn_8011C2D4(CharaTask* chara, int time) {
    StartAction(chara, 0);
    mTime = time;
}

// 0x8011C314
void CharaAIData::StartMoveToMovePoint(CharaTask* chara, int no) {
    StartAction(chara, 1);
    mPointMove.SetPoint(no, chara->mPosition, 0);
    mPointMove.Start();
}

// 0x8011C378
void CharaAIData::fn_8011C378(CharaTask* chara, int no) {
    StartAction(chara, 2);
    if ((mActionFlag & 4) == 4) {
        mActionFlag &= ~4;
    }
    mPointMove.StartHidePoint(no, chara->mPosition, 0);
    mPointMove.Start();
}

// 0x8011C3F4
void CharaAIData::StartMoveToChara(CharaTask* chara, CharaTask* target, float distance) {
    StartAction(chara, 3);
    mUnk108 = distance;
    mPointMove.SetTarget(target, chara->mPosition, 0);
    mPointMove.mUnk28 = distance;
    mPointMove.Start();
}

// 0x8011C46C
void CharaAIData::fn_8011C46C(CharaTask* chara, int time) {
    StartAction(chara, 4);
    mTime = time;
}

// 0x8011C4AC
void CharaAIData::fn_8011C4AC(CharaTask* chara) {
    if (chara->mType == 3 && !chara->IsMainChara() && chara->mStatus.mTension >= 1.0f &&
        chara->mStatus.mSkillPacks[3].mSkillIds[0] > 0) {
        if (mTarget != 0 && mTarget->HasAttacker(chara)) {
            mTarget->RemoveAttacker(chara);
        }
        StartUseSkillPack(chara, 3, mTarget);
        return;
    }
    StartAction(chara, 5);
    if (mTarget == 0) {
        return;
    }
    atn::Vector3 from = chara->mColliCapsule.GetEnd();
    atn::Vector3 to = mTarget->mColliCapsule.GetEnd();
    if (lbl_8087EE98->FindSegmentHitPosition(0, from, to, 0x80000000, 0, 0)) {
        mActModeSub = 0;
        mPointMove.SetTarget(mTarget, chara->mPosition, 0);
        mPointMove.Start();
    } else {
        mActModeSub = 1;
    }
}

// 0x8011C610
void CharaAIData::fn_8011C610(CharaTask* chara, int count) {
    StartAction(chara, 6);
    mActCount = count;
}

// 0x8011C650
void CharaAIData::StartUseSkillPack(CharaTask* chara, unsigned int no, CharaTask* target) {
    StartAction(chara, 7);
    mUnk10C = target;
    if (no < chara->mStatus.mSkillPacks.size()) {
        mUnkDC = &chara->mStatus.mSkillPacks[no];
    }
}

// 0x8011C6C4
void CharaAIData::fn_8011C6C4(CharaTask* chara, int pointId, float distance) {
    StartAction(chara, 8);
    mUnk104 = pointId;
    mUnk108 = distance;
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
    const gs::WarpPoint* point = scene != 0 ? scene->FindPoint(pointId) : 0;
    if (point != 0) {
        mUnkF8 = point->mPosition;
    } else {
        mUnkF8 = chara->mPosition;
    }
}

// 0x8011C7C0
void CharaAIData::fn_8011C7C0(CharaTask* chara, CharaTask* target, float distance) {
    StartAction(chara, 9);
    mUnkCC = target;
    mUnk108 = distance;
    if (target != 0) {
        mUnkF8 = target->mPosition;
    } else {
        mUnkF8 = chara->mPosition;
    }
}

// 0x8011C850
void CharaAIData::fn_8011C850(CharaTask* chara) {
    StartAction(chara, 15);
    atn::Vector3 position;
    float radius;
    if (lbl_8087EE68->FindNearestSkillEffect(chara, &position, &radius)) {
        mUnkF8 = position;
        mUnk108 = 0.75f * radius;
    } else {
        mActModeSub = -1;
        mActEndFlg = 1;
    }
}

// 0x8011C8E4
void CharaAIData::fn_8011C8E4(CharaTask* chara) { StartAction(chara, 10); }

// 0x8011C8EC
void CharaAIData::fn_8011C8EC(CharaTask* chara, int warpPointId) {
    StartAction(chara, 11);
    mUnk104 = warpPointId;
}

// 0x8011C92C
void CharaAIData::fn_8011C92C(CharaTask* chara, int warpPointId, float distance) {
    StartAction(chara, 12);
    mUnk104 = warpPointId;
    mUnk108 = distance;
}

// 0x8011C97C
void CharaAIData::fn_8011C97C(CharaTask* chara, CharaTask* target, float distance) {
    StartAction(chara, 13);
    mUnk10C = target;
    mUnk108 = distance;
    chara->mAIData.mPointMove.SetTarget(target, chara->mPosition, 0);
    chara->mAIData.mPointMove.mUnk28 = distance;
    chara->mAIData.mPointMove.Start();
}

// 0x8011C9F8
void CharaAIData::fn_8011C9F8(CharaTask* chara) { StartAction(chara, 14); }

// 0x8011CA00
void CharaAIData::fn_8011CA00(CharaTask* chara) { StartAction(chara, 16); }

// 0x8011CA08
void CharaAIData::fn_8011CA08(CharaTask* chara, CharaTask* target, float distance) {
    StartAction(chara, 17);
    mUnkCC = target;
    mUnk10C = target;
    mUnk108 = distance;
}

// 0x8011CA5C
void CharaAIData::fn_8011CA5C(CharaTask* chara, CharaTask* target, float distance, float rotationY) {
    StartAction(chara, 18);
    mUnk108 = distance;
    mPointMove.fn_80128C08(target, chara->mPosition, rotationY, 0);
    mPointMove.mUnk28 = distance;
    mPointMove.Start();
}

// 0x8011CAE4
void CharaAIData::StartReturnToSetPoint(CharaTask* chara, float distance) {
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
    if (scene == 0) {
        return;
    }
    const atn::SimpleArray<gs::NpcSetPoint>* points = 0;
    if (chara->IsUnkF()) {
        points = &scene->mNpcSetPointList;
    } else if (chara->IsUnkG()) {
        points = &scene->mEnemySetPointList;
    } else if (chara->IsUnkL()) {
        points = &scene->mFriendSetPointList;
    }
    if (points == 0) {
        return;
    }
    const gs::NpcSetPoint* point = 0;
    for (unsigned int i = 0; i < points->size(); i++) {
        if ((*points)[i].mId == chara->GetScriptID()) {
            point = &(*points)[i];
            break;
        }
    }
    if (point != 0) {
        StartAction(chara, 19);
        mUnk108 = distance;
        mPointMove.SetPosition(point->mPosition, chara->mPosition, point->mRotationY, 0);
        mPointMove.mUnk28 = distance;
        mPointMove.Start();
    }
}

// 0x8011CC30
void CharaAIData::StartMotion(CharaTask* chara, int motion, int loop) {
    StartAction(chara, 20);
    mUnkF0[0] = motion;
    mUnkF0[1] = mUnkF0[2] = mUnkF0[3] = -1;
    mUnkE0_2000 = loop;
    mActCount = 1;
}

// 0x8011CCA0
void CharaAIData::StartMotion(CharaTask* chara, int motion0, int motion1, int loop) {
    StartAction(chara, 21);
    mUnkF0[0] = motion0;
    mUnkF0[1] = motion1;
    mUnkF0[2] = mUnkF0[3] = -1;
    mUnkE0_2000 = loop;
    mActCount = 2;
}

// 0x8011CD1C
void CharaAIData::StartMotion(CharaTask* chara, int motion0, int motion1, int motion2, int loop) {
    StartAction(chara, 22);
    mUnkF0[0] = motion0;
    mUnkF0[1] = motion1;
    mUnkF0[2] = motion2;
    mUnkF0[3] = -1;
    mUnkE0_2000 = loop;
    mActCount = 3;
}

// 0x8011CD84
void CharaPickData::SetState(BattleCharaTask* chara, int state) {
    if (chara != 0 && (chara->mStatus.mCondition & 0x80) == 0x80) {
        chara->SetNextAction(BattleCharaTask::NextActionCommand(12, state));
        return;
    }
    int oldState = mState;
    mState = state;
    mUnk02 = 0;
    mUnk04 = 0;
    mFlags &= ~1;
    if (chara->HasPoint()) {
        chara->fn_80171DB0();
        chara->fn_8017BC4C();
    }
    switch (mState) {
        case 0:
            chara->mUnk14A8_04 = 1;
            mFirstState = mState;
            break;
        case 2:
            if (oldState != 3) {
                chara->StartLookAround(60);
            }
            mUnk06 = 0;
            break;
        case 3:
            chara->StartLookAround(60);
            chara->mUnk12C8 = 10;
            break;
        case 4: {
            PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetCharaTop() : 0;
            if (player != 0) {
                if (mWarpPointId > 0) {
                    chara->MoveToWarpPoint(mWarpPointId, 0);
                } else {
                    float length = (player->mPosition - chara->mPosition).GetLength();
                    float nearest = 3.0f + (player->GetCollisionRadius() + chara->GetCollisionRadius());
                    float distance;
                    if (chara->mAIData.mPick.mSightRadius > 0.0f) {
                        if (mUnk06 < 1) {
                            distance = 0.2f * length > 30.0f ? 0.2f * length : 30.0f;
                        } else {
                            distance = nearest;
                        }
                    } else {
                        if (mUnk06 < 1) {
                            if (length < 60.0f) {
                                distance = 30.0f > nearest ? 30.0f : nearest;
                            } else {
                                distance = 0.4f * length > nearest ? 0.4f * length : nearest;
                            }
                        } else {
                            distance = nearest;
                        }
                    }
                    if (length < 90.0f) {
                        mFlags |= 1;
                    }
                    chara->MoveToPosition(player->mPosition, 8, 0.0f, distance);
                }
                chara->mUnk12C8 = 10;
                mUnk06++;
            } else {
                SetState(chara, 3);
            }
            break;
        }
        case 5:
            chara->StartLookAround(90);
            break;
        case 6: {
            if (chara->fn_80139F04() && chara->fn_8017B3C0()) {
                chara->fn_8017B434();
                mState = 2;
                mUnk06 = 0;
                break;
            }
            GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
            if (scene != 0) {
                for (unsigned int i = 0; i < scene->mEnemySetPointList.size(); i++) {
                    const gs::NpcSetPoint& point = scene->mEnemySetPointList[i];
                    if (point.mId == chara->mScriptID) {
                        chara->MoveToPosition(point.mPosition, 0, point.mRotationY, -1.0f);
                        mFlags |= 1;
                        break;
                    }
                }
            }
            break;
        }
        case 1:
            chara->fn_80171DB0();
            if ((chara->mStatus.mCondition & 0x10) == 0x10) {
                chara->fn_8016EB48(0, 0, 0);
                chara->StartRestoreSleep();
            } else if ((chara->mStatus.mCondition & 0x40) != 0x40) {
                chara->fn_8016EB48(0, 0, 0);
            }
            chara->mUnk14A8_04 = 1;
            if ((GetFlags() & 2) == 2) {
                mFlags |= 4;
            } else {
                mFlags &= ~4;
            }
            if ((mFlags & 4) != 4) {
                chara->mUnk12C8 = 10;
            }
            break;
    }
}

// 0x8011D1FC
bool CharaPickData::HasState() const { return mState >= 1; }

// 0x8011D21C
bool CharaPickData::fn_8011D21C() const { return !HasState() || mState == 1; }
