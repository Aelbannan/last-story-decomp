#include "ChaserNpc.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Config.h"
#include "EnemyManager.h"
#include "GameScene.h"
#include "GameTask.h"
#include "PlayerManager.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_801598B4(CharaTask* chara, CharaTask* target, int a, int motionNo);
void fn_80159BA4(CharaTask* chara, CharaTask* target);
}

static const char* sStateNames[] = {"START", "STAY", "WALK", "RUN", "CAUGHT", "END"};

static inline void PlayMotion(atn::Model& model, int motionNo, int loop, float speed) {
    model.SetUnk34C(1);
    model.SetUnk20(0, 1.0f);
    model.SetMotion(0, motionNo, 0.0f, loop, 0, 0.1f, 1);
    model.SetMotionSpeed(0, speed);
}

ChaserNpc* ChaserNpc::sInstance;

ChaserNpc* ChaserNpc::GetInstance() {
    return sInstance;
}

// Distance to the player.
inline float ChaserNpc::GetPlayerDistance() const {
    return (PlayerManager::instance_->GetHead()->mPosition - mPosition).fn_8000D3A4();
}

ChaserNpc::ChaserNpc(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId),
      mState(0),
      mPointIndex(-1),
      mUnk14C4(1.0f),
      mUnk14C8(0),
      mUnk14CC(0),
      mUnk14D0(0) {
    atn::Csv csv(point->mUserData, strlen(point->mUserData));
    for (const char* cell = csv.GetNextCell(); cell != 0 && strcmp("", cell) != 0; cell = csv.GetNextCell()) {
        mPoints.push_back(atn::atoi(cell));
    }
    mUnk12A4_01 = 0;
    sInstance = this;
}

ChaserNpc::~ChaserNpc() {
    sInstance = 0;
}

void ChaserNpc::LoopExecute() {
    mMoveSpeed = 1.0f;
    if (mCtrlMode == 6) {
        if (mState != 0 && mState != 4 && mUnk14D0 == 0 && PlayerManager::instance_->GetHead()->mUnk560 != 0x69 &&
            GetPlayerDistance() < Config::instance_->mChaseNpc.mCatchDistance) {
            SetState(4);
        } else {
            ControlAction();
            Update();
        }
    } else {
        fn_80180AE0();
        Update();
    }
}

void ChaserNpc::Draw() {
    DrawRegister();
}

void ChaserNpc::fn_80180AE0() {
    mAIData.mTarget = 0;
    mAIData.mPick.mFirstState = 0;
    mUnk14D0 = MAX(0, mUnk14D0 - 1);
    switch (mState) {
    case 0:
        ControlAction();
        break;
    case 1:
        if (GetPlayerDistance() < Config::instance_->mChaseNpc.mCatchDistance && mUnk14D0 == 0 &&
            PlayerManager::instance_->GetHead()->mUnk560 != 0x69) {
            SetState(4);
        } else {
            mUnk14C4 = 1.0f;
            mUnk14C8 = MAX(0, mUnk14C8 - 1);
        }
        break;
    case 3:
        fn_8018128C();
        break;
    case 2:
        fn_801814F0();
        break;
    case 4:
        mUnk14D0 = Config::instance_->mChaseNpc.mCatchRest;
        SetState(3);
        break;
    case 5:
        mUnk14C8 = 0;
        break;
    }

    if (Config::instance_->mChaseNpc.mUnk00 == 0) {
        return;
    }
    atn::Vector3 screen =
        atn::RenderManager::instance_->GetScreenPosition(mPosition + atn::Vector3(0.0f, 25.0f, 0.0f));
    if (screen.z > 0.0f && screen.z < 1.0f) {
        char text[0x100];
        float y = screen.y - 12.0f;
        sprintf(text, "%s", sStateNames[mState]);
        atn::DrawHelper::instance_->DrawFont(screen.x, y, 0.0f, 12.0f, 12.0f, text,
                                             atn::Color(1.0f, 1.0f, 1.0f, 1.0f).ToArgb(), true, 1, 0.0f, false);
        sprintf(text, "W %d, V %f", mPointIndex >= 0 ? mPoints[mPointIndex] : -1, mUnk14C4 / 1.32f);
        y += 12.0f;
        atn::DrawHelper::instance_->DrawFont(screen.x, y, 0.0f, 12.0f, 12.0f, text,
                                             atn::Color(1.0f, 1.0f, 1.0f, 1.0f).ToArgb(), true, 1, 0.0f, false);
        y += 12.0f;
        sprintf(text, "S %d, R %d, D %f", mUnk14C8, mUnk14D0,
                (PlayerManager::instance_->GetHead()->mPosition - mPosition).fn_8000D3A4());
        atn::DrawHelper::instance_->DrawFont(screen.x, y, 0.0f, 12.0f, 12.0f, text,
                                             atn::Color(1.0f, 1.0f, 1.0f, 1.0f).ToArgb(), true, 1, 0.0f, false);
    }
}

void ChaserNpc::Start() {
    SetState(1);
    PlayerManager::instance_->GetHead()->fn_8014C0B4(3, 31);
    PlayerManager::instance_->GetHead()->fn_8014C0B4(2, 25);
    fn_8014C0B4(3, 31);
    fn_8014C0B4(2, 25);
}

void ChaserNpc::Move() {
    SetState(3);
}

void ChaserNpc::fn_8018128C() {
    mAIData.mPick.mFirstState = 1;
    float distance = GetPlayerDistance();
    const Config* config = Config::instance_;
    if (distance < config->mChaseNpc.mCatchDistance && mUnk14D0 == 0 &&
        PlayerManager::instance_->GetHead()->mUnk560 != 0x69) {
        SetState(4);
        return;
    }
    mUnk14C8++;
    if (distance > config->mChaseNpc.mRunToWalkDistance &&
        lbl_8087EE98->fn_8004ED34(0, mPosition, PlayerManager::instance_->GetHead()->mPosition, 0x80000000, 0, 0)) {
        if (++mUnk14CC > config->mChaseNpc.mRunToWalkFrames) {
            SetState(2);
            return;
        }
    } else {
        mUnk14CC = 0;
    }
    mUnk14C4 /= 1.32f;
    if (distance > 100.0f) {
        mUnk14C4 = MAX(mUnk14C4 - config->mChaseNpc.mAcceleration, config->mChaseNpc.mMinSpeed);
    } else if (distance < 60.0f) {
        mUnk14C4 = MIN(mUnk14C4 + config->mChaseNpc.mAcceleration, config->mChaseNpc.mMaxSpeed);
    }
    float deceleration = config->mChaseNpc.mDeceleration * (mUnk14C8 / config->mChaseNpc.mDecelerationFrames);
    float maxSpeed = config->mChaseNpc.mMaxSpeed - deceleration;
    mUnk14C4 = MIN(mUnk14C4, maxSpeed);
    mUnk14C4 = MAX(mUnk14C4, config->mChaseNpc.mMinSpeed);
    mUnk14C4 *= 1.32f;
    if (mAIData.mPointMove.mUnk2C != 0) {
        if (distance > config->mChaseNpc.mRunStopDistance) {
            SetState(1);
            return;
        }
        fn_80181A64();
    }
    fn_80181D94();
}

void ChaserNpc::fn_801814F0() {
    const Config* config = Config::instance_;
    mUnk14C4 = 1.32f * config->mChaseNpc.mWalkSpeed;
    float distance = GetPlayerDistance();
    if (distance < config->mChaseNpc.mCatchDistance && mUnk14D0 == 0 &&
        PlayerManager::instance_->GetHead()->mUnk560 != 0x69) {
        SetState(4);
        return;
    }
    if (mAIData.mPointMove.mUnk2C != 0) {
        SetState(1);
        return;
    }
    if (distance < (CheckPlayer() ? config->mChaseNpc.mSeeRunDistance : config->mChaseNpc.mMinRunDistance)) {
        SetState(3);
        return;
    }
    fn_80181D94();
}

void ChaserNpc::SetState(int state) {
    switch (mState) {
    case 1:
        fn_80181A64();
        break;
    case 3:
        mUnk14CC = 0;
        break;
    case 4:
        fn_80181A64();
        break;
    }
    switch (state) {
    case 3:
        atn::SE::Play("SE_UI001_020", 1.0f, 0, -1);
        PlayerManager::instance_->GetHead()->fn_8014C0B4(3, 31);
        PlayerManager::instance_->GetHead()->fn_8014C0B4(2, 25);
        fn_8014C0B4(3, 31);
        fn_8014C0B4(2, 25);
        if (mState == 2 || mState == 0) {
            fn_80181A64();
        }
        break;
    case 1:
        PlayMotion(mModel, 0x8B, 1, 1.0f);
        break;
    case 4: {
        PlayerManager::instance_->GetHead()->fn_8014C228();
        fn_8014C228();
        PlayerTask* player = PlayerManager::instance_->GetHead();
        atn::Vector3 front(0.0f, 0.0f, 1.0f);
        front.fn_80011410(atn::RotMatrixY(player->mRotation.y));
        mUnk14D4 = ScaleMatrix(mScale);
        PSMTXConcat(atn::EulerMatrix(player->mRotation).m, mUnk14D4.m, mUnk14D4.m);
        mUnk14D4.SetTranslation(player->mPosition - front * 5.0f + atn::Vector3(0.0f, 0.5f, 0.0f));
        fn_801598B4(this, player, -1, 0x96);
        fn_80159BA4(player, this);
        break;
    }
    }
    mState = state;
}

void ChaserNpc::fn_80181A64() {
    PlayerTask* player = PlayerManager::instance_->GetHead();
    GameScene* scene = GameTask::instance_->mUnk10D8;
    int index = -1;
    int playerPoint = scene->fn_803C1560(player->mPosition, player->fn_80179D44(), 0, 0, -1.0f, 1);
    int start = scene->fn_803C1560(mPosition, fn_80179D44(), 0, 0, -1.0f, 1);
    atn::Vector3 playerDirection = (player->mPosition - mPosition).GetNormalize();
    int count = 0;
    int best = -1;
    int i = rand() % mPoints.size();
    float bestAngle = 0.0f;
    while (index == -1) {
        int id = mPoints[i];
        const GameScene::Point* point = scene->FindPoint(id);
        int target = scene->fn_803C1560(point->mPosition, fn_80179D44(), 0, 0, -1.0f, 1);
        bool found = true;
        count++;
        int next = scene->GetNextPoint(start, target);
        atn::Vector3 direction = scene->fn_8030C190(next)->GetPosition() - mPosition;
        float angle = acos(direction.GetNormalize().fn_801A03E8(playerDirection));
        while (next != 0 && next != target) {
            if (next == playerPoint) {
                found = false;
                break;
            }
            next = scene->GetNextPoint(next, target);
        }
        if (found) {
            if (best == -1 || bestAngle < angle) {
                best = i;
                bestAngle = angle;
            }
            if (angle < (float)M_PI / 2.0f) {
                found = false;
            }
        }
        if (found) {
            index = i;
        } else if (count >= (int)mPoints.size()) {
            index = best;
            if (index == -1) {
                index = i;
            }
        }
        i = (i + 1) % mPoints.size();
    }
    mPointIndex = index;
    mAIData.mPointMove.fn_80128818(mPoints[mPointIndex], mPosition, 8);
    mAIData.mPointMove.fn_801255C8();
}

void ChaserNpc::fn_80181D94() {
    CharaPointMove* pointMove = &mAIData.mPointMove;
    if (!pointMove->fn_80125474()) {
        GameScene* scene = GameTask::instance_->mUnk10D8;
        int no = scene->fn_803C1560(mPosition, 0, 0, 0, -1.0f, 1);
        if (no != 0) {
            mPosition = scene->fn_8030C190(no)->GetPosition();
        } else {
            mPosition = scene->FindPoint(mPoints[mPointIndex])->mPosition;
        }
        mAIData.mPointMove.fn_80128818(mPoints[mPointIndex], mPosition, 8);
        mAIData.mPointMove.fn_801255C8();
    }
    pointMove->fn_80126214();
    atn::Vector3 direction = pointMove->GetUnk58();
    atn::Vector3 rotation = mRotation;
    float speed = mUnk14C4;
    if (mAIData.mPointMove.mUnk2C == 0) {
        if (direction.GetSquareLength() > 0.01f) {
            direction.fn_800F7FF0();
            rotation = atn::fn_80011034(direction);
        }
    } else {
        speed = 0.0f;
    }
    ControlActionSub(speed, rotation, mUnk14C4, 0);
}

bool ChaserNpc::CheckPlayer() {
    PlayerTask* player = PlayerManager::instance_->GetHead();
    float distance = (player->mPosition - mPosition).fn_8000D3A4();
    float viewAngle = Config::instance_->mChaseNpc.mUnk34;
    if (distance < Config::instance_->mChaseNpc.mUnk30) {
        bool result = false;
        atn::Vector3 offset(0.0f, 20.0f, 0.0f);
        atn::Vector3 start = mPosition + offset;
        atn::Vector3 end = player->mPosition + offset;
        atn::Vector3 direction = (end - start).GetNormalize();
        atn::Vector3 front(0.0f, 0.0f, 1.0f);
        front.fn_80011410(atn::RotMatrixY(mRotation.y + mSightControl.mUnk18.y));
        if ((float)acos(front.GetNormalize().fn_801A03E8(direction)) < 0.5f * viewAngle) {
            atn::ColliEntry entry;
            result = !lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0);
            if (Config::instance_->mChaseNpc.mUnk00 != 0) {
                if (!result) {
                    atn::DrawHelper::instance_->DrawLine(start, entry.mUnk04, 0.0f, 0xFFFFFF00);
                    atn::DrawHelper::instance_->DrawLine(entry.mUnk04, end, 0.0f, 0xFF4D4D00);
                } else {
                    atn::DrawHelper::instance_->DrawLine(start, end, 0.0f, 0xFF4D4D00);
                }
            }
        }
        return result;
    }
    return false;
}
