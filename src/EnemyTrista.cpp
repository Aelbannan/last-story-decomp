#include "EnemyTrista.h"

#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "GameTask.h"
#include "PlayerManager.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "chr/ControlAttack.h"
#include "chr/ControlBase.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
int fn_80041A28(int a, const CharaTask* chara, const CharaTask* target);  // chooses the kind of an attack
int fn_800FB4B0(BattleTask* battle, CharaTask* attacker, const db::Skill* skill, int hitId,
                const atn::Vector3& position, int a, int b, int c, int d);
void fn_801562A0(CharaTask* chara, const db::Skill* skill, const atn::Vector3& position, int a, int b, int c, int d,
                 float distance);
void fn_8015783C(CharaTask* chara, const db::Skill* skill, const atn::Vector3& position, float distance);
void fn_80161880(CharaTask* chara, int motionNo, const atn::ModelBase::Unk008* target, int a);
}

static const char* const sShinganSounds[] = {"SE_BTCOM_026", "SE_BTCOM_040"};
static const char* const sShinganEfp = "/effect/ef_sp007a.efp";
static const char* const sShinganLoopEfp = "/effect/ef_sp007d.efp";
static const char* const sShinganEndEfp = "/effect/ef_sp007e.efp";

namespace {

// Prepares for a time in which nothing hits the owner. The name is in the RTTI at 0x80789B80.
class ControlShingan : public chr::ControlBase {
public:
    ControlShingan(CharaTask* owner, int time);
    virtual int VFunc01();

private:
    float mUnk08;  // +0x08, frames until the end of the motion
    int mUnk0C;    // +0x0C, time for fn_8035DC58
};

ControlShingan::ControlShingan(CharaTask* owner, int time) : chr::ControlBase(owner), mUnk0C(time) {
    owner->mUnk560 = 0x2E;
    atn::Model& model = mOwner->mModel;
    mOwner->fn_8015495C(0, 1, 1, 1);
    model.mUnk34C = 1;
    model.mMotionSets[0].mUnk20 = 1.0f;
    model.SetMotionSpeed(0, 1.0f);
    model.SetMotion(0, 371, 0.0f, 0, 0, 0.1f, 1);
    mUnk08 = model.GetMotionEndFrame(0);
    mOwner->fn_801446F0();
    atn::SE::Play(sShinganSounds[0], mOwner->mPosition, 1.0f, 0, -1);
    EnemyTrista* trista = static_cast<EnemyTrista*>(mOwner);
    fn_80232B7C(0, 0);
    atn::EffectManager::instance_->PlayEfp(trista->mUnk14F8, &trista->mModel, 1.0f);
}

int ControlShingan::VFunc01() {
    int result = 0;
    mUnk08 -= atn::RenderConfig::instance_->GetFrameStep();
    if (mUnk08 <= 0.0f) {
        atn::SE::Play(sShinganSounds[1], mOwner->mPosition, 1.0f, 0, -1);
        static_cast<EnemyTrista*>(mOwner)->fn_8035DC58(1, mUnk0C);
        result = 1;
    }
    return result;
}

}  // namespace

EnemyTrista::EnemyTrista(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId),
      mUnk14B8(0),
      mUnk14BC(0),
      mUnk14C0(0),
      mUnk14D0(-1),
      mUnk14D4(-1),
      mUnk14D8(0),
      mUnk14DC(0),
      mUnk14E0(0),
      mUnk14E4(0.0f),
      mUnk14E8(0),
      mUnk14EC(0),
      mUnk14F0(0),
      mUnk14F4(0),
      mWaitFrame(120),
      mDamageSubtractWait(30),
      mAttackChanceFrame(9.0f),
      mChaseCancelFrame(300) {
    mUnk12A5_40 = 1;
    mUnk14B0.VFunc01("database/chara/special/db_enemy_trista.csv");
    atn::MindowsFolder* folder = mUnk15B4.CreateFolder("EnemyTrista");
    folder->AddInt("WaitFrame", &mWaitFrame, 0, 1000000, 1, 0, 0);
    folder->AddInt("DamageSubtractWait", &mDamageSubtractWait, 0, 1000000, 1, 0, 0);
    folder->AddFloat("AttackChanceFrame", &mAttackChanceFrame, 0.0f, 100000.0f, 1.0f, 0, 0);
    folder->AddInt("ChaseCancelFrame", &mChaseCancelFrame, 0, 1000000, 1, 0, 0);
    mUnk14F8.LoadRequest(sShinganEfp);
    mUnk1504.LoadRequest(sShinganLoopEfp);
    mUnk1510.LoadRequest(sShinganEndEfp);
    mUnk151C.push_back(db::GetSkill(200));
}

bool EnemyTrista::Query() {
    bool result = true;
    if (IsLoading()) {
        result = false;
    }
    if (mUnk14B0.IsLoading()) {
        result = false;
    }
    if (mUnk14F8.IsLoading()) {
        result = false;
    }
    if (mUnk1504.IsLoading()) {
        result = false;
    }
    if (mUnk1510.IsLoading()) {
        result = false;
    }
    if (result) {
        mActionMode = 6;
        fn_8035C1B4();
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 1;
        mStatus.mUnk18 |= 0x1000000;
        return true;
    }
    return false;
}

void EnemyTrista::fn_8035C1B4() {
    atn::Csv csv((const char*)mUnk14B0.GetBuffer(), mUnk14B0.GetSize());
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] == ';' || cell[0] == '\0') {
            continue;
        }
        if (strcmp(cell, "NormalAttackID") == 0) {
            mUnk14E8 = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "GuardCounterID") == 0) {
            mUnk14EC = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "HighJumpAttackID") == 0) {
            mUnk14F0 = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "EventDamageSkillID") == 0) {
            mUnk14F4 = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "WaitFrame") == 0) {
            mWaitFrame = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "AttackChanceFrame") == 0) {
            mAttackChanceFrame = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "DamageSubtractWait") == 0) {
            mDamageSubtractWait = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "ChaseCancelFrame") == 0) {
            mChaseCancelFrame = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "Event") == 0) {
            Unk1544 event;
            event.mUnk00 = atoi(csv.GetNextCell());
            event.mUnk04 = atoi(csv.GetNextCell());
            event.mUnk08 = atn::atof(csv.GetNextCell());
            mUnk1540.push_back(event);
        }
    } while (csv.NextLine());
}

inline void EnemyTrista::SetAction(int mode, int timer) {
    mActionMode = mode;
    mUnk14B8 = timer;
}

inline void EnemyTrista::EndCamera(GameCamera* camera) {
    if (mUnk14D8) {
        camera->mTarget = 0;
        camera->mUnk46C.mState = 0;
        camera->mAttention.mEnable = false;
        mUnk14D8 = 0;
    }
}

inline void EnemyTrista::StartEvent() {
    for (int i = 0; i < mUnk1540.size(); i++) {
        const Unk1544& event = mUnk1540[i];
        if (GameTask::instance_->GetLocalFlag(event.mUnk00) == 0) {
            GameTask::instance_->SetLocalFlag(event.mUnk00, 1);
            mUnk14D0 = i;
            break;
        }
    }
}

void EnemyTrista::LoopExecute() {
    if (mCtrlMode == 2) {
        SetControlMode(3);
    }
    if (mAIData.mUnkC0 != 0) {
        mUnk14B8++;
        if (mAIData.mTarget == 0) {
            mAIData.mTarget = PlayerManager::instance_->GetHead();
        }
        if (mUnk14D0 >= 0) {
            const Unk1544& event = mUnk1540[mUnk14D0];
          if (GameTask::instance_->GetLocalFlag(event.mUnk00) != 1) {
            if (GameTask::instance_->GetLocalFlag(event.mUnk04) == 0) {
                mUnk14D4 = mUnk14D0;
                if (mUnk14D4 >= 1) {
                    mUnk14C0 = 1;
                    mUnk14B8 = mWaitFrame - 15;
                }
            } else {
                atn::Vector3 position = mAIData.mTarget->mPosition + mAIData.mTarget->fn_8014052C();
                BattleTask* battle = BattleTask::instance_;
                fn_800FB4B0(battle, this, mUnk14F4, battle->GetHitId(), position, 0, 30, -1, 1);
            }
            mUnk14D0 = -1;
          }
        }
        if (mActionMode != 8) {
            GameTask* game = GameTask::instance_;
            EndCamera(&game->mCamera);
        }
        if (mUnk14DC && (mCtrlMode != 6 || mUnk560 < 0x14 || mUnk560 > 0x17)) {
            mUnk14DC = 0;
        }
        if (mUnk14E0) {
            mUnk14E4 -= atn::RenderConfig::instance_->GetFrameStep();
            if (mUnk14E4 <= 0.0f || IsUnkI()) {
                fn_8035DC58(0, 0.0f);
            }
        }
        switch (mActionMode) {
            case 7:
                fn_8035CF78();
                break;
            case 8:
                fn_8035D294();
                break;
            case 9:
                switch (mCtrlMode) {
                    case 6:
                        if (mUnk560 != 2) {
                            SetAction(6, mWaitFrame / 2);
                        }
                        break;
                    case 7:
                        break;
                    default:
                        SetAction(6, mWaitFrame / 2);
                        break;
                }
                break;
            case 10:
                switch (mCtrlMode) {
                    case 6:
                        if (mUnk560 != 0x2E) {
                            SetAction(6, 0);
                        }
                        break;
                    case 7:
                        break;
                    default:
                        SetAction(6, 0);
                        break;
                }
                break;
            case 11:
                if (mAIData.mTarget != 0 && mAIData.mTarget->mCtrlMode == 6 && mAIData.mTarget->IsAttackingFrame()) {
                    StartEvent();
                    SetControlMode(3);
                    SetAction(6, 0);
                }
                break;
            default:
                fn_8035C8CC();
                break;
        }
    }
    ControlAction();
    fn_8014C540();
    Update();
    if (fn_8035DA94()) {
        StartEvent();
    }
}

static inline atn::Vector3 Cross(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 result;
    PSVECCrossProduct((const Vec*)&a, (const Vec*)&b, (Vec*)&result);
    return result;
}

// Is the target far away, with nothing between.
inline bool EnemyTrista::IsHighJumpAttack() const {
    if (mAIData.mTarget == 0) {
        return false;
    }
    bool result = false;
    if ((mAIData.mTarget->mPosition - mPosition).fn_8000D3A4() > 65.0f) {
        atn::Vector3 start = mPosition;
        atn::Vector3 end = mAIData.mTarget->mPosition;
        start.y += 9.5f;
        end.y += 9.5f;
        atn::ColliList* list = lbl_8087EE98;
        if (!list->fn_8004ED34(0, start, end, fn_80179D44() | 0x80000000, 0, 0)) {
            result = true;
        }
    }
    return result;
}

void EnemyTrista::fn_8035C8CC() {
    switch (mCtrlMode) {
        case 6:
            if (mUnk560 == 10) {
                SetAction(7, 0);
                mUnk590 = BattleTask::instance_->GetHitId();
                mUnk598 = 0;
                mUnk59D = 0;
                mUnk59C = 0;
                mPrevSkill = mSkill;
                mSkill = mUnk14EC;
                mUnk594 = 1;
                mUnk59F = 1;
                static_cast<chr::ControlGuardCounter*>(mControl.get())->SetUnk1C(1);
            } else if (mUnk560 == 0x27) {
                mUnk14B8 = 0;
            }
            break;
        case 7:
            SetControlMode(3);
            if (mUnk14BC) {
                fn_80155790(fn_8014052C());
                mUnk14BC = 0;
                mUnk14B8 += 500;
            }
            break;
        default:
            mUnkFC0 = mAIData.mTarget;
            mUnk12A7_20 = 1;
            if (mAIData.mTarget != 0 && mAIData.mTarget->IsUnkI()) {
                SetAction(6, 0);
                fn_80161880(this, 322, &mAIData.mTarget->mModel.mUnk008, 0);
                mUnk12A7_20 = 0;
            } else if (mUnk14BC) {
                atn::Vector3 side = Cross(fn_8014052C(), atn::Vector3(0.0f, 1.0f, 0.0f));
                atn::Vector3 start = mPosition;
                start.y += 5.0f;
                atn::Vector3 end = start + side * 10.0f;
                atn::ColliList* list = lbl_8087EE98;
                if (!list->fn_8004ED34(0, start, end, fn_80179D44() | 0x80000000, 0, 0)) {
                    fn_80155790(side);
                } else {
                    side = Cross(fn_8014052C(), atn::Vector3(0.0f, -1.0f, 0.0f));
                    end = start + side * 10.0f;
                    list = lbl_8087EE98;
                    if (!list->fn_8004ED34(0, start, end, fn_80179D44() | 0x80000000, 0, 0)) {
                        fn_80155790(side);
                    }
                }
                mUnk14BC = 0;
                mUnk14B8 += 100;
            } else if (mUnk14B8 > mWaitFrame) {
                if (mAIData.mTarget != 0) {
                    if (mUnk14C0) {
                        mUnk14C0 = 0;
                        SetAction(10, 0);
                        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) ControlShingan(this, 900000));
                        GameTask::instance_->SetLocalFlag(103, 1);
                    } else if (IsHighJumpAttack()) {
                        SetAction(8, 0);
                        mUnk590 = BattleTask::instance_->GetHitId();
                        mUnk594 = 1;
                        mUnk598 = 0;
                        mUnk12A7_20 = 0;
                        StartCharge(mUnk14F0, 0, 0);
                    } else {
                        fn_8035CE58();
                    }
                } else {
                    SetAction(6, 0);
                }
            }
            break;
    }
}

void EnemyTrista::fn_8035CE58() {
    SetAction(7, 0);
    mUnk590 = BattleTask::instance_->GetHitId();
    mUnk594 = 1;
    mUnk598 = 0;
    atn::Vector3 difference = mAIData.mTarget->mPosition - mPosition;
    float distance = difference.fn_8000D3A4();
    if (distance < 25.0f) {
        mUnk12A7_20 = 0;
        int side = fn_80041A28(0, this, mAIData.mTarget);
        if (side == 2) {
            fn_8015783C(this, mUnk14E8, mAIData.mTarget->mPosition, 3.0f);
        } else {
            fn_801562A0(this, mUnk14E8, mAIData.mTarget->mPosition, 0, 0, 0, 0, 3.0f);
        }
    } else {
        fn_80170A20(mAIData.mTarget, 20.0f, 0);
    }
}

void EnemyTrista::fn_8035CF78() {
    switch (mCtrlMode) {
        case 6:
            if (!fn_80158BB4()) {
                if ((mUnk560 == 4 || mUnk560 == 9) &&
                    mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0) - 6.0001f) {
                    mModel.SetMotionSpeed(0, 6.0f / (6.0f + mAttackChanceFrame));
                }
                if (BattleTask::instance_ != 0 && fn_80158CA4()) {
                    if (mControl && mControl->VFunc10() > mUnk598) {
                        mUnk598 = mControl->VFunc10();
                        mUnk594 = 1;
                        mUnk590 = BattleTask::instance_->GetHitId();
                    }
                    if (mUnk594 != 0) {
                        fn_80144710();
                        int hit = BattleTask::instance_->Attack(0, 0, this, mSkill, mUnk590, 0.0f, 30, mUnk594);
                        if (mUnk594 > 0) {
                            mUnk594 -= hit;
                        }
                    }
                }
            } else {
                if (mUnk560 == 4 || mUnk560 == 9 || mUnk560 == 10) {
                    SetControlMode(3);
                }
                SetAction(6, 0);
            }
            break;
        case 7:
            if (mPointMove.mUnk2C != 0) {
                fn_801562A0(this, mUnk14E8, mAIData.mTarget->mPosition, 0, 0, 0, 0, 3.0f);
            } else if ((mAIData.mTarget->mPosition - mPosition).fn_8000D3A4() < 25.0f) {
                if (fn_80041A28(0, this, mAIData.mTarget) == 2) {
                    fn_8015783C(this, mUnk14E8, mAIData.mTarget->mPosition, 3.0f);
                } else {
                    fn_801562A0(this, mUnk14E8, mAIData.mTarget->mPosition, 0, 0, 0, 0, 3.0f);
                }
            } else if (mUnk14B8 > mChaseCancelFrame) {
                SetAction(6, 0);
            }
            break;
        default:
            SetAction(6, 0);
            break;
    }
}

void EnemyTrista::fn_8035D294() {
    GameTask* game = GameTask::instance_;
    GameCamera* camera = &game->mCamera;
    switch (mCtrlMode) {
        case 6:
            if (mUnk560 == 13) {
                break;
            }
            if (mUnk560 == 14) {
                atn::Vector3 position = mPosition;
                position.y += 15.0f;
                if (!mUnk14D8) {
                    GameCamera::Param param = camera->mDefaultParam;
                    param.mPitch = -0.43633232f;
                    param.mAngleOfView = 0.7853982f;
                    param.mLength = 15.0f;
                    param.mOffsetY = 8.0f;
                    camera->mTarget = this;
                    camera->StartParamChange(param, 0.05f);
                    atn::Vector3 attention = mPosition;
                    attention.y += 25.0f;
                    camera->StartAttention(attention);
                    mUnk14D8 = 1;
                } else {
                    camera->mTarget = this;
                    camera->mAttention.mPosition = position;
                }
            } else {
                EndCamera(camera);
                SetAction(6, 0);
            }
            break;
        case 7:
            break;
        default:
            SetAction(6, 0);
            break;
    }
}

bool EnemyTrista::fn_8035D4E0(const AttackInfo& info) {
    if (mAIData.mTarget == 0) {
        return false;
    }
    atn::Vector3 direction = info.mUnk28;
    direction.y = 0.0f;
    atn::Vector3 start = mPosition;
    atn::Vector3 end = mPosition + direction * 80.0f;
    start.y += 4.0f;
    end.y += 4.0f;
    atn::ColliEntry entry;
    atn::ColliList* list = lbl_8087EE98;
    if (!list->fn_8004ED34(&entry, start, end, fn_80179D44() | 0x80000000, 0, 0)) {
        mUnk14C4 = end;
        mUnk14C4.y -= 4.0f;
        return true;
    }
    atn::Vector3 difference = entry.mUnk04 - start;
    if (difference.fn_8000D3A4() > 10.0f) {
        mUnk14C4 = entry.mUnk04;
        mUnk14C4.y -= 4.0f;
        return true;
    }
    mUnk14C4 = mPosition;
    return true;
}

int EnemyTrista::GetOverrideAttackBonus(int a, const CharaTask* b) const {
    int result = 0;
    switch (a) {
        case 0: {
            float rate = 0.5f;
            if (mUnk14E0) {
                rate = 1.0f;
            }
            if (rand() % 1001 / 1000.0f < rate) {
                result = 2;
            }
            break;
        }
        case 1: {
            float rate = 0.0f;
            if (rand() % 1001 / 1000.0f < rate) {
                result = 3;
            }
            break;
        }
    }
    return result;
}

inline bool EnemyTrista::IsInvalidSkill(const db::Skill* skill) {
    for (int i = 0; i < mUnk151C.size(); i++) {
        if (mUnk151C[i] == skill) {
            return true;
        }
    }
    return false;
}

// The HP cannot fall below the value of the next event.
inline void EnemyTrista::KeepEventHp() {
    int next = mUnk14D4 + 1;
    if (next < (int)mUnk1540.size()) {
        float hp = mStatus.mUnkE8.mUnk84 * (mUnk1540[next].mUnk08 - 0.01f);
        if (mStatus.mHP < hp) {
            mStatus.mHP = hp;
        }
    }
}

void EnemyTrista::Damaged(AttackInfo& info, int a) {
    if (info.mUnk44 == 1) {
        info.mUnk0C |= 0x8008;
        if (mCtrlMode == 6 && mUnk560 == 14) {
            return;
        }
    } else if (mUnk14E0) {
        if (IsInvalidSkill(info.mSkill)) {
            GameTask::instance_->SetLocalFlag(109, 1);
            if (fn_8035D4E0(info)) {
                SetAction(9, 0);
                mUnk12A7_20 = 0;
                fn_80155A88(mUnk14C4, 0);
                mDamageInfos.push_back(DamageInfo(info.mUnk34, info.mUnk38));
                info.mUnk88 = -1;
                return;
            }
            info.mUnk0C |= 0x8008;
        } else {
            mUnk151C.push_back(info.mSkill);
            fn_8035DC58(0, 0.0f);
            GameTask::instance_->SetLocalFlag(118, 1);
            info.mUnk50 |= 8;
            mUnk14DC = 1;
        }
    }
    CharaTask::Damaged(info, a);
    mUnk14B8 += mDamageSubtractWait;
    KeepEventHp();
}

void EnemyTrista::SetDead() {
    KeepEventHp();
    mStatus.ClearCondition(0x20);
}

bool EnemyTrista::fn_8035DA94() {
    if (mUnk14E0 || mUnk14DC) {
        return false;
    }
    if (mUnk14D0 >= 0) {
        return false;
    }
    if (mAIData.mTarget == 0) {
        return false;
    }
    if (mAIData.mTarget->mCtrlMode != 6 || !mAIData.mTarget->IsAttackingFrame()) {
        return false;
    }
    const db::Skill* skill = mAIData.mTarget->mSkill;
    if (skill == 0) {
        return false;
    }
    float distance = (mAIData.mTarget->mPosition - mPosition).fn_8000D3A4();
    float range =
        mAIData.mTarget->mUnk560 == 14 ? skill->mUnk58 : skill->mUnk40 + mAIData.mTarget->mStatus.mUnkE8.mUnk28;
    if (distance > 8.0f + range) {
        return false;
    }
    float rate = mStatus.mHP / mStatus.mUnkE8.mUnk84;
    for (int i = 0; i < mUnk1540.size(); i++) {
        const Unk1544& event = mUnk1540[i];
        if (GameTask::instance_->GetLocalFlag(event.mUnk00) == 0 && rate <= event.mUnk08) {
            return true;
        }
    }
    return false;
}

void EnemyTrista::fn_8035DC58(int enable, float time) {
    int prev = mUnk14E0;
    mUnk14E0 = enable;
    mUnk14E4 = time;
    if (enable) {
        if (!prev) {
            fn_80232B7C(this, 5);
            atn::EffectManager::instance_->mUnkB8 = 2;
            atn::EffectManager::instance_->PlayEfp(mUnk1504, &mModel, 1.0f);
            atn::EffectManager::instance_->mUnkB8 = 0;
            atn::SE::Play("SE_PC006_001", mPosition, 1.0f, 0, -1);
        }
    } else if (prev) {
        atn::EffectManager::instance_->GroupClear(this, 5, 1);
        fn_80232B7C(0, 0);
        atn::EffectManager::instance_->PlayEfp(mUnk1510, &mModel, 1.0f);
        atn::SE::Play("SE_PC006_003", mPosition, 1.0f, 0, -1);
    }
}

EnemyTrista::~EnemyTrista() {}
