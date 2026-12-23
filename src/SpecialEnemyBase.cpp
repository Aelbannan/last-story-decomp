#include "SpecialEnemyBase.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "EnemyManager.h"
#include "Event/CommonData.h"
#include "EventHookList.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "PlayerManager.h"
#include "atn/ColliBase.h"
#include "atn/ColliSphere.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/Vector2.h"
#include "gs/NpcSetPoint.h"

static const char* const SE_LOCK_ON = "SE_UICOM_011";

// Line from one point to another. The name is descriptive.
struct ColliLine {
    atn::Vector3 mStart;  // +0x00
    atn::Vector3 mEnd;    // +0x0C
};

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
bool fn_8011D21C(const signed char* order);
void fn_8011CD84(signed char* order, BattleCharaTask* chara, int a);
void fn_80126214(CharaPointMove* pointMove);
bool fn_8017B3C0(CharaTask* chara);
void fn_8017B434(CharaTask* chara);
void fn_8017BC4C(CharaTask* chara);
int fn_8006A004(const Event::String* string, const char* text, unsigned int position, unsigned int count);  // find
Event::String fn_80069BF4(const Event::String* string, unsigned int position, unsigned int count);          // substr
bool fn_80051B70(const ColliLine* line, const atn::ColliShape* sphere);
bool fn_803ABE54(const atn::Vector3& start, const atn::Vector3& end, float radius);
void fn_803E3050(GameUI* ui, atn::Vector3 position, atn::Vector3 screenPosition, const atn::Vector2& size, float distance);
void fn_803E6ADC(GameUI* ui, const atn::Vector3& a, const atn::Vector3& b);
}

static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

SpecialEnemyBase::SpecialEnemyBase(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mSetPoint(point) {
    mActionState = 0;
    mActionTimer = 0;
    mUnk14C4 = 0;
    mUnk14C8 = 0;
    mUnk14CC_80 = 0;
    mUnk14CC_40 = 0;
    mUnk14CC_20 = 0;
    mUnk14CC_10 = 0;
    mUnk14CC_08 = 1;
    mUnk14D0 = 0;
    mStatus.mUnk18 |= 0x1;
    mStatus.mUnk18 |= 0x10;
    mStatus.mUnk18 |= 0x40;
    mStatus.mUnk18 |= 0x80;
    mStatus.mUnk18 |= 0x100;
    mStatus.mUnk18 |= 0x4000;
    mStatus.mUnk18 |= 0x10000;
    mStatus.mUnk18 |= 0x2000000;
}

SpecialEnemyBase::~SpecialEnemyBase() {}

int SpecialEnemyBase::fn_805A3D6C(char* name, const char* userData) {
    if (userData == 0 || userData[0] == '\0') {
        return 0;
    }
    const char* entry = strstr(userData, "db_name=");
    if (entry != 0) {
        Event::String text(entry + 8);
        const char* extension = ".csv";
        int end = fn_8006A004(&text, extension, 0, strlen(extension));
        if (end != -1) {
            text = fn_80069BF4(&text, 0, end + 4);
        }
        if (name != 0) {
            sprintf(name, "%s", text.c_str());
        }
        return 1;
    }
    return 0;
}

bool SpecialEnemyBase::vfunc60() {
    bool result = false;
    if (mAIData.mUnkC0 != 0 && fn_8011D21C(&mAIData.mUnk11C) && mAIData.mTarget != 0 &&
        mAIData.mTarget->mAIData.mUnkC0 != 0) {
        result = true;
    }
    return result;
}

bool SpecialEnemyBase::vfunc65(AttackInfo& info) {
    if (mUnk14CC_20) {
        return false;
    }
    if (mUnk14CC_10) {
        info.mUnk10 *= 0.0f;
    }
    return true;
}

void SpecialEnemyBase::Damaged(AttackInfo& info, int a) {
    if (mActionMode != 2 && vfunc65(info)) {
        fn_80151448(info);
        if (!mUnk12A7_04) {
            DamagedSub(info);
        } else {
            vfunc68(info);
        }
    }
}

void SpecialEnemyBase::fn_805A40BC() {
    if (!mUnk12A4_02) {
        if ((mCtrlMode == 2 && mModel.GetMotionFrame(0) < mModel.GetMotionEndFrame(0) && !mModel.mMotionSets[0].mLoop) ||
            (mCtrlMode == 6 && !fn_8015EB2C())) {
            vfunc64();
            mUnk1450 = 0;
            return;
        }
    }
    mColliCapsule.ClearFlags(1);
    mUnk12A4_02 = 1;
    fn_800EAECC();
}

void SpecialEnemyBase::fn_805A418C(AttackInfo& info) {
    if ((mStatus.mUnk0C & 0x40) != 0x40 && !fn_8011D21C(&mAIData.mUnk11C)) {
        if (info.mAttacker != 0 && info.mAttacker->mUnk12A4_10) {
            fn_8011CD84(&mAIData.mUnk11C, this, 1);
        } else if (mAIData.mWarpPointId >= 0 && mAIData.mUnk11C >= 2) {
            if (info.mUnk44 == 1) {
                fn_8011CD84(&mAIData.mUnk11C, this, 4);
            } else {
                fn_8011CD84(&mAIData.mUnk11C, this, 1);
            }
        }
    }
}

void SpecialEnemyBase::fn_805A4258() {
    float power = 0.0f;
    float speed = 1.0f;
    atn::Vector3 rotation = mRotation;
    if (mCtrlMode == 2) {
        if (mUnk1400.size() >= 2 && fn_8017B3C0(this)) {
            fn_8017B434(this);
        }
    } else if (mCtrlMode == 7) {
        fn_80126214(&mPointMove);
        atn::Vector3 move = mPointMove.mUnk58;
        power = move.fn_8000D3A4();
        if (power > 0.0001f) {
            rotation = GetRotation(move.GetNormalize());
        } else {
            rotation = mRotation;
        }
        if ((mAIData.mUnk13C & 1u) == 1) {
            speed *= 0.3f;
        }
        if (mUnk1400.size() >= 2 && IsUnkH()) {
            if (mPointMove.mUnk2C != 0) {
                fn_8017B434(this);
            } else if (!fn_8017B3C0(this)) {
                fn_80171DB0();
                fn_8017BC4C(this);
            }
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_8013CB68(power, rotation, mMoveSpeed * speed, 0);
}

int SpecialEnemyBase::fn_805A45FC(float distance, float angle, float rotation) {
    int count = 0;
    atn::Vector3 direction = fn_8014052C();
    atn::Matrix3x4 matrix = atn::RotMatrix('y', rotation);
    PSMTXMultVec(matrix.m, (const Vec*)&direction, (Vec*)&direction);
    float limit = cos(0.017453292f * angle);
    if (PlayerManager::instance_ != 0) {
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if (player->IsUnkD() && (player->mUnk54C & 0x2000) != 0x2000 && !player->fn_8016F3D0(this, 1)) {
                atn::Vector3 diff = player->mPosition - mPosition;
                float length = diff.GetSquareLength();
                if (length > 0.0f) {
                    diff.fn_800F7FF0();
                }
                if (length > distance * distance) {
                    continue;
                }
                bool outside = direction.fn_801A03E8(diff) < limit;
                if (!outside) {
                    count++;
                }
            }
        }
    }
    if (EnemyManager::instance_ != 0) {
        for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
            if (enemy->IsUnkD() && (enemy->mUnk54C & 0x2000) != 0x2000 && !enemy->fn_8016F3D0(this, 1)) {
                atn::Vector3 diff = enemy->mPosition - mPosition;
                float length = diff.GetSquareLength();
                if (length > 0.0f) {
                    diff.fn_800F7FF0();
                }
                if (length > distance * distance) {
                    continue;
                }
                bool outside = direction.fn_801A03E8(diff) < limit;
                if (!outside) {
                    count++;
                }
            }
        }
    }
    return count;
}

void SpecialEnemyBase::fn_805A4984(EventFlag& flag, atn::CsvBase<char, ',', '\r', '"'>& csv) {
    flag.mUnk00 = csv.GetNextCell()[0] == 'G';
    flag.mUnk04 = atoi(csv.GetNextCell());
}

int SpecialEnemyBase::fn_805A49E8(const EventFlag& flag) {
    if (GameTask::instance_ != 0) {
        if (flag.mUnk00 == 0) {
            return GameTask::instance_->GetLocalFlag(flag.mUnk04);
        }
        if (flag.mUnk00 == 1) {
            return GameTask::instance_->GetGlobalFlag(flag.mUnk04);
        }
    }
    return -1;
}

void SpecialEnemyBase::fn_805A4A20(const EventFlag& flag, int value) {
    if (GameTask::instance_ != 0) {
        if (flag.mUnk00 == 0) {
            GameTask::instance_->SetLocalFlag(flag.mUnk04, value);
        } else if (flag.mUnk00 == 1) {
            GameTask::instance_->SetGlobalFlag(flag.mUnk04, value, 0);
        }
    }
}

static inline float GetDistance(const atn::Vector3& a, const atn::Vector3& b) {
    return (a - b).fn_8000D3A4();
}

bool SpecialEnemyBase::fn_805A4A58(const TargetPoint& point) {
    if (point.mMatrix == 0 || point.mRadius <= 0.0f || !point.mEnable) {
        return false;
    }
    GameTask* game = GameTask::instance_;
    if (game->mCamera.mMode == 3 || game->mCamera.mMode == 1 || game->mCamera.mMode == 4) {
        ColliLine line;
        line.mStart = game->mCamera.mCamera.GetPosition();
        line.mEnd = game->mCamera.mCamera.GetTarget();
        line.mEnd -= line.mStart;
        line.mEnd.fn_800F7FF0();
        line.mEnd *= 800.0f;
        line.mEnd += line.mStart;
        atn::ColliShape target;
        target.mCenter = atn::GetTranslation(*point.mMatrix) + point.mOffset;
        target.mRadius = point.mRadius;
        atn::ColliShape sphere = target;
        float distance = GetDistance(sphere.mCenter, game->mCamera.mCamera.GetPosition());
        atn::Vector3 corner0(-target.mRadius, -target.mRadius, 0.0f);
        atn::Vector3 corner1(target.mRadius, target.mRadius, 0.0f);
        atn::Matrix3x4 matrix = game->mCamera.mCamera.mInverseViewMtx;
        matrix.m[0][3] = 0.0f;
        matrix.m[1][3] = 0.0f;
        matrix.m[2][3] = 0.0f;
        PSMTXMultVec(matrix.m, (const Vec*)&corner0, (Vec*)&corner0);
        PSMTXMultVec(matrix.m, (const Vec*)&corner1, (Vec*)&corner1);
        atn::Vector3 screen0 = target.mCenter + corner0;
        screen0 = atn::RenderManager::instance_->GetScreenPosition(screen0);
        atn::Vector3 screen1 = target.mCenter + corner1;
        screen1 = atn::RenderManager::instance_->GetScreenPosition(screen1);
        atn::Vector2 center((screen0.x + screen1.x) * 0.5f, (screen0.y + screen1.y) * 0.5f);
        atn::Vector2 size((float)__fabs(screen0.x - screen1.x) * 0.5f, (float)__fabs(screen0.y - screen1.y) * 0.5f);
        size.x += 12.0f;
        size.y += 12.0f;
        if (fn_80051B70(&line, &sphere) && fn_803ABE54(line.mStart, sphere.mCenter, sphere.mRadius)) {
            fn_803E6ADC(GameUI::instance_, target.mCenter + corner0, target.mCenter + corner1);
            atn::SE::Play(SE_LOCK_ON, 1.0f, 0, -1);
            return true;
        }
        if (distance < 800.0f && fn_803ABE54(line.mStart, sphere.mCenter, sphere.mRadius)) {
            atn::Vector3 screen(center.x, center.y, screen0.z);
            fn_803E3050(GameUI::instance_, target.mCenter, screen, size, distance);
        }
    }
    return false;
}

void SpecialEnemyBase::fn_805A4F20(int motionNo, float speed, float frame, int loop, int force) {
    mModel.SetMotionSpeed(0, speed);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, motionNo, frame, loop, force, 0.1f, 1);
}

void SpecialEnemyBase::GetSyncState(SyncState* state) {
    state->mActionMode = mActionMode;
    state->mActionState = mActionState;
}

void SpecialEnemyBase::SetSyncState(const SyncState* state) {
    mActionMode = state->mActionMode;
    mActionState = state->mActionState;
}

void SpecialEnemyBase::vfunc68(AttackInfo& info) {
    EventHookList::Instance().Call(8, this, &info);
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        SetDead();
    }
}

void SpecialEnemyBase::fn_805A507C(atn::Vector3 position, atn::Vector3 direction, int damage, float distance,
                                   float angle) {
    for (GimmickCommon* gimmick = GimmickManager::instance_->GetHead(); gimmick != 0; gimmick = gimmick->mNext) {
        if (gimmick->mKind == 1) {
            atn::Vector3 target = gimmick->Slot19();
            atn::Vector3 diff(target.x - position.x, 0.0f, target.z - position.z);
            float length = diff.fn_8000D3A4();
            atn::ColliSphere* colli = static_cast<atn::ColliSphere*>(gimmick->Slot18());
            if (colli != 0) {
                length -= colli->GetRadius();
            }
            if (length <= distance) {
                diff.fn_800F7FF0();
                atn::Vector3 front = direction;
                front.y = 0.0f;
                if ((float)acos(diff.fn_801A03E8(front)) <= angle * 0.5f) {
                    GimmickDamageParam param;
                    memset(&param, 0, sizeof(param));
                    param.mUnk00 = damage;
                    gimmick->Slot15(&param);
                }
            }
        }
    }
}

void SpecialEnemyBase::fn_805A5224(atn::MindowsFolder* folder) {
    folder->AddVector3("position", &mPosition, -9999.0f, 9999.0f, 1.0f, 0, 0);
    folder->AddVector3Radian("rotation", &mRotation, -360.0f, 360.0f, 10.0f, 0, 0);
    folder->AddVector3("scale", &mScale, -9999.0f, 9999.0f, 0.25f, 0, 0);
    folder->AddFloat("moveSpeed", &mMoveSpeed, 0.0f, 9999.0f, 0.05f, 0, 0);
}
