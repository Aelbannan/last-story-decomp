#include "ChaserGuard.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "ChaseManager.h"
#include "Config.h"
#include "EnemyManager.h"
#include "Event/Manager.h"
#include "Event/Sequence.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GameMessage.h"
#include "GameUI.h"
#include "PlayerManager.h"
#include "TownTask.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/Font.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
// Draws a cylinder and a fan.
void fn_80062C8C(atn::DrawHelper* helper, int divisions, float x, float y, float z, float rotation, float radius,
                 float height, unsigned int color);
void fn_80063484(atn::DrawHelper* helper, int divisions, unsigned int color, float x, float y, float z, float rotation,
                 float a, float radius, float angle);
void fn_8006F2F0(atn::Font* font, wchar_t* result, const char* text, int length);  // converts a text to UTF-16
void fn_803E3BE8(GameUI* ui, GameMessage* text, int length, float time);
void fn_804AAD68(MiniMapTask* miniMap, ChaserGuard* guard, const atn::Color& color);
void fn_804AAFCC(MiniMapTask* miniMap, ChaserGuard* guard);
}

static const char* sStateNames[] = {"START", "CHASE", "DETECT", "CAUGHT", "LOST", "SEARCH", "CLEAR"};

static inline bool IsRunning(const CharaTask* chara) {
    return (chara->GetFlags() & 4) != 4 && (chara->GetFlags() & 1) != 1;
}

static inline bool IsAlive(const CharaTask* chara) {
    return IsRunning(chara) && (chara->mStatus.mUnk0C & 0x20) != 0x20;
}

static inline bool IsCtrlMode(const CharaTask* chara, int mode, int subMode) {
    return chara->mCtrlMode == mode && chara->mUnk560 == subMode;
}

static inline bool IsActive(const CharaTask* chara) {
    return IsAlive(chara) && !IsCtrlMode(chara, 6, 0x1C);
}

static inline bool IsCaught(const CharaTask* chara) {
    return chara->mUnk560 == 0x64 || chara->mUnk560 == 0x65;
}

static inline void PlayMotion(atn::Model& model, int motionNo, int loop, float speed) {
    model.SetUnk34C(1);
    model.SetUnk20(0, 1.0f);
    model.SetMotion(0, motionNo, 0.0f, loop, 0, 0.1f, 1);
    model.SetMotionSpeed(0, speed);
}

// Vector from a position to the player of the chase.
static inline atn::Vector3 GetTargetDirection(const atn::Vector3& position) {
    return ChaseManager::sInstance->GetTargetPlayer(position)->mPosition - position;
}

inline bool ChaserGuard::IsHearing() const {
    PlayerTask* player = ChaseManager::sInstance->GetTargetPlayer(mPosition);
    if (player == 0) {
        return false;
    }
    float squareLength = (player->mPosition - mPosition).GetSquareLength();
    bool walking = player->mUnk570 <= 0.6f;
    float distance = Config::instance_->mChase.mHearRun;
    if (walking) {
        distance = Config::instance_->mChase.mHearWalk;
    }
    return squareLength < distance * distance;
}

inline void ChaserGuard::TurnHead() {
    const Config::ChaseConfig& chase = Config::instance_->mChase;
    atn::Vector3 offset(0.0f, mUnk1500 * chase.mScanRate, 0.0f);
    atn::Vector3 target = mSightControl.mUnk18 + offset;
    mSightControl.fn_80129954(target, 0.3f);
    if ((float)__fabs(target.y) > mSightControl.mUnk24.y) {
        mUnk1500 *= -1.0f;
    }
}

ChaserGuard::ChaserGuard(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId),
      mState(0),
      mTarget(0),
      mUnk14B8(0.0f, 0.0f, 0.0f),
      mUnk14D0(0),
      mUnk14D4(0),
      mUnk14D8(0),
      mPointIndex(0),
      mUnk14FC(0),
      mUnk1500(1.0f),
      mUnk1504(0),
      mUnk1508(0),
      mUnk1510(0.0f, 0.0f, 0.0f) {
    atn::Csv csv(point->mUserData, strlen(point->mUserData));
    for (const char* cell = csv.GetNextCell(); cell != 0 && strcmp("", cell) != 0; cell = csv.GetNextCell()) {
        mPoints.push_back(GameTask::instance_->mUnk10D8->fn_803C17FC(atn::atoi(cell)));
    }
    mStartPosition = point->mPosition;
    mStartRotation = point->mRotationY;
    mUnk12A4_01 = 0;
    mUnk1454 = 0;
}

ChaserGuard::~ChaserGuard() {
    if (TownTask::instance_ != 0) {
        fn_804AAFCC(TownTask::instance_->mMiniMap, this);
    }
}

void ChaserGuard::LoopExecute() {
    if (ChaseManager::sInstance->GetState() != ChaseManager::STATE_0 && PlayerManager::instance_->GetHead() != 0 &&
        !PlayerManager::instance_->GetHead()->IsUnkI()) {
        if (mCtrlMode == 6) {
            ControlAction();
            Update();
        } else if (ChaseManager::sInstance->GetState() != ChaseManager::STATE_3) {
            fn_8017D13C();
            Update();
        }
    }
}

void ChaserGuard::Draw() {
    DrawRegister();
}

void ChaserGuard::fn_8017D13C() {
    mAIData.mTarget = PlayerManager::instance_->GetHead();
    mAIData.mPick.mFirstState = 0;
    if (ChaseManager::sInstance->GetState() == ChaseManager::STATE_0 && mState != 3 && mState != 5) {
        SetState(5);
        return;
    }
    if (ChaseManager::sInstance->GetState() == ChaseManager::STATE_0) {
        mUnk14D0 = 0;
    }
    mColliCapsule.SetFlags(1);
    switch (mState) {
    case 0:
        SetState(5);
        break;
    case 5:
        fn_8017F348();
        break;
    case 2:
        mAIData.mPick.mFirstState = 1;
        CheckPlayer();
        mUnk14D4 = 0;
        if (++mUnk14D0 > Config::instance_->mChase.mChaseDelay) {
            fn_8016EB48(0, 0, 0);
            SetState(1);
        }
        break;
    case 1:
        fn_8017E650();
        break;
    case 3:
        fn_8017E9D8();
        break;
    case 4:
        fn_8017F118();
        break;
    }
    if (mState != 1) {
        mUnk1504 = 0;
    }

    float distance = Config::instance_->mChase.mVisSearchDistance;
    if (Config::instance_->mChase.mUnk00 == 0) {
        return;
    }
    wchar_t text[0x100];
    atn::Color color(1.0f, 1.0f, 1.0f, 1.0f);
    switch (mState) {
    case 1:
    case 2:
        distance = Config::instance_->mChase.mVisChaseDistance;
        color = atn::Color(1.0f, 1.0f, 0.0f, 1.0f);
        atn::DrawHelper::instance_->DrawLine(mPosition + atn::Vector3(0.0f, 5.0f, 0.0f),
                                             mUnk14B8 + atn::Vector3(0.0f, 5.0f, 0.0f), 0.0f,
                                             atn::Color(1.0f, 1.0f, 1.0f, 1.0f).ToArgb());
        fn_80062C8C(atn::DrawHelper::instance_, 12, mPosition.x, mPosition.y, mPosition.z, 0.0f,
                    Config::instance_->mChase.mCatchDistance, 10.0f, color.ToArgb());
        break;
    case 3:
        color = atn::Color(1.0f, 0.0f, 0.0f, 1.0f);
        fn_80062C8C(atn::DrawHelper::instance_, 12, mPosition.x, mPosition.y, mPosition.z, 0.0f,
                    Config::instance_->mChase.mCatchDistance, 10.0f, color.ToArgb());
        break;
    case 4:
        color = atn::Color(0.0f, 0.0f, 1.0f, 1.0f);
        atn::DrawHelper::instance_->DrawLine(mPosition + atn::Vector3(0.0f, 5.0f, 0.0f),
                                             mUnk14B8 + atn::Vector3(0.0f, 5.0f, 0.0f), 0.0f,
                                             atn::Color(1.0f, 1.0f, 1.0f, 1.0f).ToArgb());
        atn::DrawHelper::instance_->DrawLine(
            mPosition + atn::Vector3(0.0f, 5.0f, 0.0f),
            GameTask::instance_->mUnk10D8->fn_8030C190(mAIData.mPointMove.mUnk08)->mPosition +
                atn::Vector3(0.0f, 5.0f, 0.0f),
            0.0f, atn::Color(1.0f, 1.0f, 1.0f, 1.0f).ToArgb());
        fn_80062C8C(atn::DrawHelper::instance_, 12, mPosition.x, mPosition.y, mPosition.z, 0.0f,
                    Config::instance_->mChase.mHearWalk, 10.0f, atn::Color(0.5f, 0.5f, 0.0f, 1.0f).ToArgb());
        fn_80062C8C(atn::DrawHelper::instance_, 12, mPosition.x, mPosition.y, mPosition.z, 0.0f,
                    Config::instance_->mChase.mHearRun, 10.0f, atn::Color(0.1f, 0.1f, 0.0f, 1.0f).ToArgb());
        break;
    case 5:
        color = atn::Color(0.0f, 1.0f, 0.0f, 1.0f);
        fn_80062C8C(atn::DrawHelper::instance_, 12, mPosition.x, mPosition.y, mPosition.z, 0.0f,
                    Config::instance_->mChase.mHearWalk, 10.0f,
                    (IsHearing() ? atn::Color(1.0f, 0.5f, 0.0f, 1.0f) : atn::Color(0.5f, 0.5f, 0.0f, 1.0f)).ToArgb());
        fn_80062C8C(atn::DrawHelper::instance_, 12, mPosition.x, mPosition.y, mPosition.z, 0.0f,
                    Config::instance_->mChase.mHearRun, 10.0f,
                    (IsHearing() ? atn::Color(1.0f, 0.5f, 0.0f, 1.0f) : atn::Color(0.1f, 0.1f, 0.0f, 1.0f)).ToArgb());
        break;
    }
    float rotation = mRotation.y + mSightControl.mUnk18.y;
    fn_80063484(atn::DrawHelper::instance_, 12, color.ToArgb(), mPosition.x, 15.0f + mPosition.y, mPosition.z,
                rotation, 0.0f, distance, Config::instance_->mChase.mVisAngle);
    atn::Vector3 screen =
        atn::RenderManager::instance_->GetScreenPosition(mPosition + atn::Vector3(0.0f, 25.0f, 0.0f));
    if (screen.z > 0.0f && screen.z < 1.0f) {
        fn_8006F2F0(atn::Font::instance_, text, sStateNames[mState], 0x100);
        atn::DrawHelper::instance_->DrawFontU(screen.x, screen.y, 0.0f, 12.0f, 12.0f, text, color.ToArgb(), true, 1,
                                              0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
    }
}

void ChaserGuard::fn_8017E650() {
    mAIData.mPick.mFirstState = 1;
    mUnk1508++;
    if (CheckPlayer()) {
        mUnk14D4 = 0;
        mUnk1504 = 1;
        PlayerTask* player = ChaseManager::sInstance->GetTargetPlayer(mPosition);
        if (player == 0 || (player->mCtrlMode == 6 && player->mUnk560 == 0x66)) {
            SetState(3);
            atn::Vector3 direction =
                player != 0 ? (mPosition - player->mPosition).GetNormalize() : atn::Vector3(0.0f, 0.0f, 1.0f);
            direction *= 3.0f;
            fn_8015E7A0(direction, 0x38, 0);
            mModel.SetMotionSpeed(0, 0.5f);
            mTarget = 0;
        } else {
            float distance = Config::instance_->mChase.mCatchDistance;
            if (ChaseManager::sInstance->GetFoundPlayer() != 0) {
                distance *= 1.8f;
            }
            distance *= distance;
            if ((player->mPosition - mPosition).GetSquareLength() < distance) {
                ChaseManager::sInstance->FoundPlayer(this, player);
                SetState(3);
                mTarget = player;
                return;
            }
        }
    } else {
        mUnk1504 = 0;
        mUnk14D4++;
        const Config::ChaseConfig& chase = Config::instance_->mChase;
        if (mUnk14D4 > chase.mLoseTime) {
            SetState(4);
            return;
        }
        for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
            if (enemy != this && IsActive(enemy) && enemy->mUnk60->mUnk24 == 0x35) {
                ChaserGuard* guard = static_cast<ChaserGuard*>(enemy);
                if (guard->mUnk1504 != 0 && (guard->mPosition - mPosition).GetSquareLength() < 1600.0f) {
                    mUnk14D4 = 0;
                    mUnk14B8 = guard->mUnk14B8;
                    break;
                }
            }
        }
    }
    mAIData.mPointMove.fn_80128A30(mUnk14B8, mPosition, 8, 0.0f);
    mAIData.mPointMove.fn_801255C8();
    fn_8017FED0();
}

void ChaserGuard::fn_8017E9D8() {
    mColliCapsule.ClearFlags(1);
    if (mTarget != 0) {
        if (IsCaught(mTarget)) {
            mUnk14D4++;
            if (mUnk150C != 0) {
                if (mModel.GetMotionNo(0) != 0x8C) {
                    atn::Vector3 direction = mUnk1510 - mPosition;
                    if (direction.GetSquareLength() <= 9.0f) {
                        PlayMotion(mModel, 0x8C, 1, 1.5f);
                        mUnk580 = 0.0f;
                        mUnk584 = 0.0f;
                        if (ChaseManager::sInstance->GetTargetPlayer(mPosition) != 0) {
                            atn::Vector3 rotation = GetTargetDirection(GetPosition());
                            atn::DirectionToRotation(rotation);
                            mRotation = rotation;
                        }
                    } else {
                        mPosition += direction.GetNormalize() * 3.0f;
                        mRotation.y = atn::fn_80011034(direction).y;
                    }
                }
            } else if (mModel.GetMotionNo(0) == 0x87 && mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                PlayMotion(mModel, 0x88, 1, 1.0f);
            }
        } else {
            mTarget = 0;
            if (ChaseManager::sInstance->GetFoundGuard() == this) {
                ChaseManager::sInstance->ResetFound();
            }
            if (mModel.GetMotionNo(0) == 0x88) {
                fn_80161570(0x89, 0, 0, -1.0f, -1.0f);
                mModel.SetMotionSpeed(0, 0.7f);
            } else if (ChaseManager::sInstance->GetTargetPlayer(mPosition) != 0) {
                atn::Vector3 direction =
                    mPosition - ChaseManager::sInstance->GetTargetPlayer(mPosition)->mPosition;
                if (direction.GetSquareLength() > 0.01f) {
                    direction.fn_800F7FF0();
                    direction *= 3.0f;
                } else {
                    direction.Set(0.0f, 0.0f, 1.0f);
                }
                fn_8015E7A0(direction, 0x38, 0);
                mModel.SetMotionSpeed(0, 0.5f);
            }
        }
    }
    if (mTarget == 0) {
        if (mCtrlMode != 2) {
            ControlAction();
        } else {
            GameTask::instance_->mUnk5660 = 0;
            if (++mUnk14D0 > Config::instance_->mChase.mCatchDelay) {
                mUnk14D8 = 45;
                SetState(1);
            }
        }
    }
}

void ChaserGuard::fn_8017F118() {
    mAIData.mPick.mFirstState = 5;
    if (CheckPlayer()) {
        mUnk14D4 = 0;
        if (++mUnk14D0 > Config::instance_->mChase.mFindTime) {
            fn_8016EB48(0, 0, 0);
            SetState(1);
            return;
        }
    } else {
        mUnk14D0 = 0;
        if (++mUnk14D4 > Config::instance_->mChase.mWaitTime) {
            fn_8016EB48(0, 0, 0);
            mUnk14FC = 1;
            SetState(5);
            return;
        }
    }
    if (mAIData.mPointMove.mUnk2C != 0) {
        if (mModel.GetMotionNo(0) != 0x45) {
            PlayMotion(mModel, 0x45, 1, 1.0f);
        }
        TurnHead();
    } else {
        TurnHead();
        fn_8017FED0();
    }
}

void ChaserGuard::fn_8017F348() {
    bool found = CheckPlayer();
    if (ChaseManager::sInstance->GetState() != ChaseManager::STATE_0) {
        if (found) {
            if (++mUnk14D0 > Config::instance_->mChase.mFindTime) {
                SetState(2);
                return;
            }
        } else {
            mUnk14D0 = 0;
        }
    }
    if (mAIData.mPointMove.mUnk2C != 0 && mPoints.size() != 0) {
        mUnk14FC = 0;
        mPointIndex = (mPointIndex + 1) % mPoints.size();
        mAIData.mPointMove.fn_80128508(mPoints[mPointIndex], mPosition, 8);
        mAIData.mPointMove.fn_801255C8();
    }
    TurnHead();
    fn_8017FED0();
}

void ChaserGuard::SetState(int state) {
    mTarget = 0;
    mUnk14D0 = 0;
    mUnk14D4 = 0;
    mSightControl.fn_80129A48(0.3f);
    switch (state) {
    case 4: {
        mAIData.mPointMove.fn_80128A30(mUnk14B8, mPosition, 8, 0.0f);
        mAIData.mPointMove.fn_801255C8();
        mAIData.mUnkC0 = 0;
        if (ChaseManager::sInstance->GetTargetPlayer(mPosition) != 0) {
            ChaseManager::sInstance->GetTargetPlayer(mPosition)->mAIData.mUnkC0--;
        }
        GameUI* ui = GameUI::instance_;
        if (ui != 0) {
            fn_803E3BE8(ui, GameTask::instance_->mUnk10D8->fn_803CC6B4(10004), 0, 10.0f);
        }
        break;
    }
    case 5: {
        if (mPoints.size() != 0) {
            mAIData.mPointMove.fn_80128508(mPoints[mPointIndex], mPosition, 8);
        } else {
            mAIData.mPointMove.fn_80128A30(mStartPosition, mPosition, 8, mStartRotation);
        }
        mAIData.mPointMove.fn_801255C8();
        GameUI* ui = GameUI::instance_;
        if (ui != 0 && ChaseManager::sInstance->GetState() != ChaseManager::STATE_0 && mState == 4) {
            fn_803E3BE8(ui, GameTask::instance_->mUnk10D8->fn_803CC6B4(10005), 0, 10.0f);
        }
        break;
    }
    case 3: {
        mUnk150C = 0;
        ChaserGuard* found = ChaseManager::sInstance->GetFoundGuard();
        if (found == this) {
            PlayMotion(mModel, 0x87, 0, 1.0f);
            mUnk580 = 0.0f;
            mUnk584 = 0.0f;
            GameUI* ui = GameUI::instance_;
            fn_803E3BE8(ui, GameTask::instance_->mUnk10D8->fn_803CC6B4(10007), 0, 10.0f);
        } else {
            mUnk1510 = mPosition;
            mUnk150C = found;
            if (mUnk150C != 0) {
                float angle = 2.0f * (float)M_PI * (ChaseManager::sInstance->GetGuardCount() - 2) / 8.0f;
                for (int i = 0; i < 8; i++) {
                    atn::Vector3 direction = -mUnk150C->fn_8014052C();
                    direction.fn_80011410(atn::RotMatrixY(angle + 2.0f * (float)M_PI * i / 9.0f));
                    atn::Vector3 position = mUnk150C->mPosition + direction * 20.0f;
                    atn::Vector3 start = mUnk150C->mPosition;
                    atn::Vector3 end = position;
                    start.y += 5.0f;
                    end.y += 5.0f;
                    atn::ColliEntry entry;
                    if (!lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
                        mUnk1510 = position - direction * 5.0f;
                        break;
                    }
                }
                PlayMotion(mModel, 0x20, 1, 1.5f);
            }
        }
        PlayerTask* player = ChaseManager::sInstance->GetTargetPlayer(mPosition);
        if (mAIData.mUnkC0 != 0) {
            mAIData.mUnkC0 = 0;
            if (player != 0) {
                player->mAIData.mUnkC0--;
            }
        }
        if (player != 0) {
            mSightControl.fn_80129978(&player->mModel, "neck", lbl_807C7030, 0.3f);
        }
        break;
    }
    case 2: {
        mUnk12C8 = 10;
        atn::SE::Play("SE_UI001_020", 1.0f, 0, -1);
        PlayerTask* player = ChaseManager::sInstance->GetTargetPlayer(mPosition);
        if (player != 0) {
            mSightControl.fn_80129978(&player->mModel, "neck", lbl_807C7030, 0.3f);
        }
        PlayMotion(mModel, 2, 1, 1.0f);
        mUnk1508 = 0;
        fn_804AAD68(TownTask::instance_->mMiniMap, this, atn::Color(1.0f, 0.0f, 0.0f, 1.0f));
        break;
    }
    case 1: {
        if (mState != 2) {
            mUnk12C8 = 10;
        }
        mAIData.mUnkC0 = 1;
        PlayerTask* player = ChaseManager::sInstance->GetTargetPlayer(mPosition);
        if (player != 0) {
            player->mAIData.mUnkC0++;
            mSightControl.fn_80129978(&player->mModel, "neck", lbl_807C7030, 0.3f);
        }
        mAIData.mPointMove.fn_80128A30(mUnk14B8, mPosition, 8, 0.0f);
        mAIData.mPointMove.fn_801255C8();
        GameUI* ui = GameUI::instance_;
        if (ui != 0) {
            if (mState == 3) {
                fn_803E3BE8(ui, GameTask::instance_->mUnk10D8->fn_803CC6B4(10002), 0, 10.0f);
            } else {
                fn_803E3BE8(ui, GameTask::instance_->mUnk10D8->fn_803CC6B4(10001), 0, 10.0f);
            }
        }
        break;
    }
    }
    mState = state;
}

bool ChaserGuard::CheckPlayer() {
    PlayerTask* player = ChaseManager::sInstance->GetTargetPlayer(mPosition);
    if (player == 0) {
        return false;
    }
    float squareLength = (player->mPosition - mPosition).GetSquareLength();
    float distance = Config::instance_->mChase.mVisSearchDistance;
    if (mState == 1) {
        distance = Config::instance_->mChase.mVisChaseDistance;
    }
    if (squareLength < distance * distance) {
        bool result = false;
        atn::Vector3 offset(0.0f, 20.0f, 0.0f);
        atn::Vector3 start = mPosition + offset;
        atn::Vector3 end = player->mPosition + offset;
        atn::Vector3 direction = (end - start).GetNormalize();
        atn::Vector3 front(0.0f, 0.0f, 1.0f);
        front.fn_80011410(atn::RotMatrixY(mRotation.y + mSightControl.mUnk18.y));
        if ((float)acos(front.GetNormalize().fn_801A03E8(direction)) < 0.5f * Config::instance_->mChase.mVisAngle) {
            atn::ColliEntry entry;
            result = !lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0);
            if (Config::instance_->mChase.mUnk00 != 0) {
                if (!result) {
                    atn::DrawHelper::instance_->DrawLine(start, entry.mUnk04, 0.0f, 0xFFFFFF00);
                    atn::DrawHelper::instance_->DrawLine(entry.mUnk04, end, 0.0f, 0xFF4D4D00);
                } else {
                    atn::DrawHelper::instance_->DrawLine(start, end, 0.0f, 0xFF4D4D00);
                }
            }
        }
        if (result) {
            mUnk14B8 = player->mPosition;
            mUnk14C4 = mPosition - mUnk14B8;
        }
        return result;
    }
    return false;
}

void ChaserGuard::fn_8017FED0() {
    CharaPointMove* pointMove = &mAIData.mPointMove;
    pointMove->fn_80126214();
    atn::Vector3 direction = pointMove->GetUnk58();
    atn::Vector3 rotation = mRotation;
    float speed = 1.0f;
    if (mAIData.mPointMove.mUnk2C == 0) {
        if (direction.GetSquareLength() > 0.01f) {
            direction.fn_800F7FF0();
            rotation = atn::fn_80011034(direction);
        }
    } else {
        speed = 0.0f;
    }
    if ((mState == 4 || mState == 5) && IsHearing()) {
        if (ChaseManager::sInstance->GetTargetPlayer(mPosition) != 0) {
            atn::Vector3 target = GetTargetDirection(GetPosition());
            rotation = atn::fn_80011034(target);
        }
    }
    float moveSpeed = Config::instance_->mChase.mRunSpeed;
    if (mState == 5) {
        if (mUnk14FC != 0) {
            moveSpeed = Config::instance_->mChase.mReturnSpeed;
        } else {
            moveSpeed = Config::instance_->mChase.mWalkSpeed;
        }
    } else if (mState == 4) {
        moveSpeed = Config::instance_->mChase.mLostSpeed;
    } else if (mState == 1) {
        if (mUnk1508 < 450) {
            moveSpeed *= 1.15f;
        } else if (mUnk1508 < 750) {
            moveSpeed *= 1.1f;
        } else if (mUnk1508 >= 1800) {
            if (mUnk1508 < 2700) {
                moveSpeed *= 0.9f;
            } else {
                moveSpeed *= 0.8f;
            }
        }
        if (mUnk1504 == 0) {
            moveSpeed *= 0.9f;
        }
        if (mUnk14D8 > 0) {
            mUnk14D8--;
            moveSpeed *= 0.85f;
        }
        bool slow = GameTask::instance_->GetGlobalFlag(212) == 1;
        if (slow) {
            moveSpeed *= 0.9f;
        }
        if (ChaseManager::sInstance->GetFrame() > 4500) {
            moveSpeed *= slow ? 0.5f : 0.7f;
        } else if (ChaseManager::sInstance->GetFrame() > 3600) {
            moveSpeed *= slow ? 0.65f : 0.8f;
        } else if (ChaseManager::sInstance->GetFrame() > 2700) {
            moveSpeed *= slow ? 0.8f : 0.9f;
        }
    }
    ControlActionSub(speed, rotation, moveSpeed, 0);
}
