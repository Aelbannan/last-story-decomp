#include "EnemyJill.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GameVoice.h"
#include "PlayerManager.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"
#include "chr/ControlAttack.h"
#include "chr/ControlBase.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

namespace atn {
class Keyboard;  // the name is descriptive
}  // namespace atn

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
int fn_80041A28(int a, const CharaTask* chara, const CharaTask* target);  // chooses the kind of an attack
void fn_801562A0(CharaTask* chara, const db::Skill* skill, const atn::Vector3& position, int a, int b, int c, int d,
                 float distance);
void fn_8015783C(CharaTask* chara, const db::Skill* skill, const atn::Vector3& position, float distance);
void fn_8015802C(CharaTask* chara, const db::Skill* skill, CharaTask* target);
void fn_8015C988(CharaTask* chara, CharaTask* attacker, const db::Skill* skill);
int fn_8016ADF4(CharaTask* chara, CharaTask* attacker);
atn::SoundHandle fn_803EA09C(GameVoice* voice, CharaTask* chara, const char* name, int a, int b, int c, float volume);
atn::Keyboard* fn_802A49BC();                      // returns its only object
int fn_802A4968(atn::Keyboard* keyboard, int no, int key);
}

EnemyJill::EnemyJill(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId),
      mUnk14B8(0),
      mUnk14BC(0),
      mUnk14CC(0),
      mUnk14D0(0),
      mUnk14D4(0),
      mUnk14D8(0),
      mUnk14DC(0),
      mUnk14E8(0),
      mEventPlayIndex(-1),
      mUnk1578(0),
      mWaitFrame(40),
      mAttackChanceFrame(9.0f),
      mAttackBonusRate(0.3f),
      mGuardBonusRate(0.0f),
      mUnk1590(0),
      mUnk1594(0),
      mUnk1598(0),
      mUnk159C(0),
      mUnk15A0(0),
      mUnk15A4(0),
      mUnk15A8(6),
      mStopTalking(0),
      mDebugDisp(0),
      mDebugLog(0),
      mAttackTest(0),
      mUnk17A0(0),
      mUnk17BC(0),
      mUnk17C0(0),
      mUnk17C4(1) {
    mUnk12A5_40 = 1;
    mUnk14B0.VFunc01("database/chara/special/db_enemy_jill.csv");
    atn::MindowsFolder* folder = mUnk158C.CreateFolder("EnemyJill");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    folder->AddBool("DebugLog", &mDebugLog, 0, 0);
    folder->AddInt("WaitFrame", &mWaitFrame, 0, 1000000, 1, 0, 0);
    folder->AddFloat("AttackChanceFrame", &mAttackChanceFrame, 0.0f, 100000.0f, 1.0f, 0, 0);
    folder->AddFloat("AttackBonusRate", &mAttackBonusRate, 0.0f, 100000.0f, 1.0f, 0, 0);
    folder->AddInt("AttackTest", &mAttackTest, -1, 100, 1, 0, 0);
    folder->AddFloat("GuardBonusRate", &mGuardBonusRate, 0.0f, 100000.0f, 1.0f, 0, 0);
    folder->AddBool("StopTalking", &mStopTalking, 0, 0);
    folder->AddInt("ActionMode", &mActionMode, 0, 100000, 1, 0, 0);
    folder->AddVector3("Pos", &mPosition, -1000.0f, 1000.0f, 1.0f, 0, 0);
    folder->AddInt("EventPlayIndex", &mEventPlayIndex, 0, 100, 1, 0, 0);
    folder->AddFloat("HP", &mStatus.mHP, 0.0f, 100000.0f, 1.0f, 0, 0);
    mUnk15B4.clear();
    mUnk15E4.clear();
    mUnk1614.clear();
    mUnk17A4.LoadRequest("ef_ev114.efp");
    mUnk17B0.LoadRequest("/effect/ef_ev107a_01.eff");
}

bool EnemyJill::Query() {
    if (!IsLoading() && !mUnk14B0.IsLoading() && !mUnk17A4.IsLoading() && !mUnk17B0.IsLoading()) {
        mActionMode = 6;
        mUnk1660[0] = atn::RenderConfig::instance_->mUnk324;
        mUnk17A0 = &mUnk1660[0];
        fn_8032E3DC();
        mStatus.mUnk18 |= 0x140;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0x11;
        mStatus.mUnk18 |= 0x400000;
        mStatus.mUnk18 |= 0x4000;
        return true;
    }
    return false;
}

void EnemyJill::fn_8032E3DC() {
    atn::Csv csv((const char*)mUnk14B0.GetBuffer(), mUnk14B0.GetSize());
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] == ';' || cell[0] == '\0') {
            continue;
        }
        if (strcmp(cell, "NormalAttack") == 0) {
            mUnk14D0 = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "GuardCounter") == 0) {
            mUnk14D4 = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "SonicBoom") == 0) {
            mUnk14DC = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "HighJumpAttack") == 0) {
            mUnk14D8 = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "ChaosAttackSkill") == 0) {
            mUnk14E0 = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "AbsorbHPSkill") == 0) {
            mUnk14E4 = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "EventDamageSkillID") == 0) {
            mUnk14E8 = db::GetSkill(atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "WaitFrame") == 0) {
            mWaitFrame = atoi(csv.GetNextCell());
        } else if (strcmp(cell, "AttackChanceFrame") == 0) {
            mAttackChanceFrame = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "AttackBonusRate") == 0) {
            mAttackBonusRate = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "GuardBonusRate") == 0) {
            mGuardBonusRate = atn::atof(csv.GetNextCell());
        } else if (strcmp(cell, "Event") == 0) {
            Unk14F0 event;
            event.mUnk00 = atoi(csv.GetNextCell());
            event.mUnk04 = atoi(csv.GetNextCell());
            event.mUnk08 = atn::atof(csv.GetNextCell());
            event.mUnk0C = atoi(csv.GetNextCell());
            mUnk14EC.push_back(event);
        } else if (strcmp(cell, "Voice") == 0) {
            if (mUnk1614.size() < 5) {
                Event::String voice(csv.GetNextCell());
                mUnk1614.push_back(voice);
            }
        } else if (strcmp(cell, "ColMat") == 0) {
            int index = atoi(csv.GetNextCell());
            if (index < 4) {
                atn::ColorMatrixParam& param = mUnk1660[index];
                param.mUnk00 = 1;
                param.mRow[0].x = atn::atof(csv.GetNextCell());
                param.mRow[0].y = atn::atof(csv.GetNextCell());
                param.mRow[0].z = atn::atof(csv.GetNextCell());
                param.mRow[1].x = atn::atof(csv.GetNextCell());
                param.mRow[1].y = atn::atof(csv.GetNextCell());
                param.mRow[1].z = atn::atof(csv.GetNextCell());
                param.mRow[2].x = atn::atof(csv.GetNextCell());
                param.mRow[2].y = atn::atof(csv.GetNextCell());
                param.mRow[2].z = atn::atof(csv.GetNextCell());
                param.mRow[3].x = atn::atof(csv.GetNextCell());
                param.mRow[3].y = atn::atof(csv.GetNextCell());
                param.mRow[3].z = atn::atof(csv.GetNextCell());
            }
        }
    } while (csv.NextLine());
}

inline void EnemyJill::EndCamera(GameCamera* camera) {
    if (mUnk14CC) {
        camera->fn_8026616C(0);
        camera->fn_8032ECA0()->fn_8032EC94();
        camera->fn_80266174(0);
        mUnk14CC = 0;
    }
}

void EnemyJill::LoopExecute() {
    if (mUnk1578 == 0) {
        if (mCtrlMode == 2) {
            SetControlMode(3);
        }
        if (mUnk1590) {
            mUnk1594--;
            if (mUnk1594 < 0) {
                mUnk1590 = 0;
                mUnk1594 = 0;
            }
        } else {
            mUnk1594 = 0;
        }
        if (mAIData.mUnkC0 != 0) {
            mUnk14BC++;
            mUnk15A0++;
            fn_8032F6A8();
            if (mAIData.mTarget == 0) {
                mAIData.mTarget = PlayerManager::GetInstance()->GetHead();
            }
            if (fn_8032F608()) {
                fn_80332F78();
            }
            if (mEventPlayIndex >= 0) {
                const Unk14F0& event = mUnk14EC[mEventPlayIndex];
                if (GameTask::GetInstance()->GetLocalFlag(event.mUnk00) != 1) {
                    if (GameTask::GetInstance()->GetLocalFlag(event.mUnk04) == 1) {
                        mUnk1574 = event.mUnk0C;
                        fn_803333BC();
                        mUnk1598 = 1;
                    } else {
                        mStatus.mHP = mStatus.mUnkE8.mUnk84 * (0.05f + event.mUnk08);
                        if (mUnk14E8 != 0) {
                            BattleTask::GetInstance()->Explode(
                                this, mUnk14E8, BattleTask::GetInstance()->GetHitId(),
                                mAIData.mTarget->GetPosition() + mAIData.mTarget->fn_8014052C(), GetDirection(), 0.0f,
                                0, 30, -1, -1, 1.0f);
                        }
                    }
                    mEventPlayIndex = -1;
                }
            }
            if (mActionMode != 9) {
                GameCamera* camera = &GameTask::GetInstance()->GetCamera();
                if (mUnk14CC) {
                    camera->fn_8026616C(0);
                    camera->fn_8032ECA0()->fn_8032EC94();
                    camera->fn_80266174(0);
                    mUnk14CC = 0;
                }
            }
            switch (mActionMode) {
                case 7:
                    fn_8032FFF8();
                    break;
                case 8:
                    fn_80330218();
                    break;
                case 9:
                    fn_80330D74();
                    break;
                case 11:
                    fn_80331094();
                    break;
                case 12:
                    fn_8033135C();
                    break;
                case 14:
                    fn_803317F4();
                    break;
                case 15:
                    fn_80331DAC();
                    break;
                case 16:
                    fn_803323A0();
                    break;
                case 17:
                    fn_8033250C();
                    break;
                case 18:
                    fn_80331898();
                    break;
                default:
                    fn_8032FDE8();
                    fn_8032EF38();
                    break;
            }
        }
        ControlAction();
        fn_8014C540();
        Update();
        if (fn_8032FBF4()) {
            fn_8032FD30();
        }
        if (mDebugLog && fn_802A4968(fn_802A49BC(), 0, 'C')) {
            fn_80332BE0();
        }
    }
}

void EnemyJill::Draw() {
    EnemyTask::Draw();
}

int EnemyJill::GetOverrideAttackBonus(int a, const CharaTask* b) const {
    int result = 0;
    switch (a) {
        case 0:
            if (rand() % 1001 / 1000.0f < mAttackBonusRate) {
                result = 2;
            }
            break;
        case 1:
            if (rand() % 1001 / 1000.0f < mGuardBonusRate) {
                result = 3;
            }
            break;
    }
    return result;
}

inline void EnemyJill::SetAction(int mode) {
    mUnk14B8 = 0;
    mUnk14BC = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    mUnk594 = 1;
    mUnk598 = 0;
    if (mActionMode != 6 && mActionMode != 7 && mActionMode != 14) {
        mUnk15A8 = mActionMode;
    }
    mActionMode = mode;
}

void EnemyJill::Damaged(AttackInfo& info, int a) {
    switch (mActionMode) {
        case 15:
        case 18:
        case 20:
            info.mUnk10 *= 0.0f;
            break;
        case 12:
            if (mModel.GetMotionFrame(0) < 10.0f) {
                info.mUnk10 *= 0.0f;
            }
            break;
    }
    EnemyTask::Damaged(info, a);
    mUnk1590 = 0;
    mUnk17BC++;
    if (mCtrlMode == 6 && (mUnk560 == 0x16 || mUnk560 == 0x17 || mUnk560 == 0x14)) {
        fn_80332628();
    }
}

void EnemyJill::SetDead() {
    mStatus.ClearCondition(32);
}

void EnemyJill::fn_8032EF38() {
    if (mCtrlMode == 3) {
        if (mAIData.mTarget != 0) {
            if (mUnk17C4) {
                if (mUnk15A0 >= mWaitFrame) {
                    fn_80332B44();
                    mUnk17C4 = 0;
                }
            } else if (!fn_8032F0EC()) {
                SetAction(7);
                fn_80170A20(mAIData.mTarget, 30.0f, 0);
            }
        } else {
            fn_80332628();
        }
    }
}

bool EnemyJill::fn_8032F0EC() {
    float distance = (mAIData.mTarget->GetPosition() - mPosition).fn_8000D3A4();
    if (distance < 30.0f) {
        if (mUnk15A0 >= mWaitFrame) {
            if (mUnk1598) {
                mUnk1598 = 0;
                fn_80333024();
            } else if (rand() % 4 == 0) {
                fn_80332BE0();
            } else {
                fn_803326C0();
            }
        } else {
            if (mActionMode != 6) {
                fn_80332628();
            }
            return true;
        }
    } else if (distance > 80.0f && fn_8032F204() && mUnk15A8 != 9) {
        fn_80332B44();
    }
    return mActionMode != 6;
}

bool EnemyJill::fn_8032F204() {
    if (mAIData.mTarget == 0) {
        return false;
    }
    bool result = false;
    atn::Vector3 difference = mAIData.mTarget->mPosition - mPosition;
    if (difference.fn_8000D3A4() > 45.0f) {
        atn::Vector3 start = mPosition;
        atn::Vector3 end = mAIData.mTarget->mPosition;
        start.y += 10.0f;
        end.y += 10.0f;
        atn::ColliList* list = lbl_8087EE98;
        if (!list->fn_8004ED34(0, start, end, fn_80179D44() | 0x80000000, 0, 0)) {
            result = true;
        }
    }
    return result;
}

bool EnemyJill::fn_8032F314() {
    if (mAIData.mTarget == 0) {
        return false;
    }
    bool result = false;
    atn::ColliEntry entry;
    float angle = rand() % 1001 / 1000.0f * (2 * (float)M_PI) + -(float)M_PI;
    atn::Vector3 toTarget = mAIData.mTarget->mPosition - mPosition;
    if (toTarget.GetSquareLength() < 0.0001f) {
        toTarget.x = 0.0f;
        toTarget.y = 0.0f;
        toTarget.z = 1.0f;
    } else {
        toTarget.fn_800F7FF0();
    }
    for (unsigned int i = 0; i < 8; i++) {
        atn::Vector3 direction(0.0f, 0.0f, 1.0f);
        direction.fn_80011410(atn::RotMatrix('y', (float)M_PI / 4 * i + angle));
        if (direction.fn_801A03E8(toTarget) > 0.8660254f) {
            continue;
        }
        atn::Vector3 start = mPosition;
        atn::Vector3 end = mPosition + direction * 50.0f;
        start.y += 10.0f;
        end.y += 10.0f;
        atn::ColliList* list = lbl_8087EE98;
        if (!list->fn_8004ED34(&entry, start, end, fn_80179D44() | 0x80000000, 0, 0)) {
            mUnk14C0 = end;
            mUnk14C0.y -= 10.0f;
            result = true;
            break;
        }
    }
    return result;
}

bool EnemyJill::fn_8032F608() {
    float distance = (mAIData.mTarget->mPosition - mPosition).fn_8000D3A4();
    if (mCtrlMode == 6) {
        return false;
    }
    if (mAIData.mTarget != 0 && mAIData.mTarget->IsUnkI()) {
        return true;
    }
    return false;
}

void EnemyJill::fn_8032F6A8() {
    if (mUnk15B4.empty()) {
        fn_8032F828();
    }
    bool play = true;
    if (mStopTalking) {
        play = false;
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 != 0) {
        play = false;
    }
    if (GameUI::instance_ != 0) {
        if (GameUI::instance_->mUnk263C != 0 && GameUI::instance_->mUnk263C->mUnk50 != 0) {
            play = false;
        }
        if (GameUI::instance_->mUnk2640 != 0 && GameUI::instance_->mUnk2640->mUnk50 != 0) {
            play = false;
        }
    }
    if (play && (mUnk15B0.GetCore() == 0 || !mUnk15B0.fn_800CB58C())) {
        mUnk15B0 = fn_803EA09C(GameVoice::instance_, this, mUnk1614[mUnk15B4[0]].c_str(), 0, 1, 0, 1.0f);
        mUnk15B4.pop_front();
    }
}

inline void EnemyJill::AddVoice(int voice) {
    mUnk15B4.push_back(voice);
    if (mUnk15E4.full()) {
        mUnk15E4.pop_front();
    }
    mUnk15E4.push_back(voice);
}

void EnemyJill::fn_8032F828() {
    float rates[5];
    for (int i = 0; i < 5; i++) {
        rates[i] = 1.0f;
    }
    if (mUnk15E4.empty()) {
        for (int i = 0; i < 5; i++) {
            rates[i] *= 0.2f;
        }
    } else {
        float scale = 0.7f;
        for (int i = 0; i < mUnk15E4.size(); i++) {
            rates[mUnk15E4[i]] *= scale;
            scale *= 0.8f;
        }
        rates[mUnk15E4[mUnk15E4.size() - 1]] *= 0.001f;
    }
    int i;
    for (i = 0; i < 5; i++) {
        if (rand() % 1001 / 1000.0f < rates[i]) {
            AddVoice(i);
            break;
        }
    }
    if (i == 5) {
        int best = 0;
        for (int j = 0; j < 5; j++) {
            if (j != best && rates[j] > rates[best]) {
                best = j;
            }
        }
        AddVoice(best);
    }
}

bool EnemyJill::fn_8032FBF4() {
    if (mEventPlayIndex >= 0) {
        return false;
    }
    if (mAIData.mTarget == 0) {
        return false;
    }
    if (mAIData.mTarget->mCtrlMode != 6 || !mAIData.mTarget->IsAttackingFrame()) {
        return false;
    }
    if (mAIData.mTarget->mSkill == 0) {
        return false;
    }
    float rate = mStatus.mHP / mStatus.mUnkE8.mUnk84;
    for (int i = mUnk14EC.size() - 1; i >= 0; i--) {
        if (GameTask::instance_->GetLocalFlag(mUnk14EC[i].mUnk00) == 0 && rate <= mUnk14EC[i].mUnk08) {
            return true;
        }
    }
    return false;
}

void EnemyJill::fn_8032FD30() {
    for (int i = 0; i < mUnk14EC.size(); i++) {
        const Unk14F0& event = mUnk14EC[i];
        if (GameTask::instance_->GetLocalFlag(event.mUnk00) == 0) {
            GameTask::instance_->SetLocalFlag(event.mUnk00, 1);
            mEventPlayIndex = i;
            mUnk15B0.Stop(20, 0);
            mUnk15B4.clear();
            if (mEventPlayIndex + 1 == mUnk14EC.size()) {
                mUnk1578 = 1;
            }
            break;
        }
    }
}

void EnemyJill::fn_8032FDE8() {
    switch (mCtrlMode) {
        case 6:
            if (mUnk560 == 10) {
                SetAction(8);
                mUnk59F = 1;
                mUnk59D = 0;
                mUnk59C = 0;
                mPrevSkill = mSkill;
                mSkill = mUnk14D4;
                static_cast<chr::ControlGuardCounter*>(mControl.get())->SetUnk1C(1);
            } else if (mUnk560 == 0x27) {
                mUnk14BC = 0;
            }
            break;
        case 7:
            SetControlMode(3);
            break;
        default:
            if (mUnk1590 == 0) {
                mUnk12A7_20 = 1;
            }
            mUnkFC0 = mAIData.mTarget;
            SetControlMode(3);
            if (mUnk17BC > 5 && (mStatus.mUnk0C & 0x1000000) != 0x1000000) {
                if (rand() % 3 < 2 && fn_8032F314()) {
                    mUnk15A0 = 0;
                    SetAction(11);
                    mUnk12A7_20 = 0;
                    fn_80155A88(mUnk14C0, 0);
                } else {
                    mUnk15A0 = mUnk15A0 > mWaitFrame + 1 ? mUnk15A0 : mWaitFrame + 1;
                    mUnk17C0 = 1;
                }
                mUnk17BC = 0;
            }
            break;
    }
}

void EnemyJill::fn_8032FFF8() {
    if (mCtrlMode == 7) {
        if (mAIData.mTarget->IsUnkI()) {
            fn_80332628();
        }
        if (mPointMove.mUnk2C != 0) {
            if (!fn_8032F0EC()) {
                fn_80332628();
            }
        } else if (mUnk14BC > 120) {
            fn_80332628();
        }
    } else {
        fn_80332628();
    }
}

// The player avoids an attack that has hit for a while.
inline void EnemyJill::SetAttackHit() {
    PlayerTask* player = PlayerManager::instance_->GetHead();
    if (player != 0 && player->mUnk12A7_20) {
        mUnk1590 = 1;
        mUnk1594 = 30;
    } else {
        mUnk1590 = 0;
    }
}

// Angle between two angles, the short way round.
static inline float LerpAngle(float from, float to, float rate) {
    float difference = to - from;
    if (difference > (float)M_PI) {
        return rate * (difference - 2 * (float)M_PI) + from;
    } else if (difference < -(float)M_PI) {
        return rate * (2 * (float)M_PI + difference) + from;
    }
    return rate * difference + from;
}

inline void EnemyJill::TurnToTarget(float rate) {
    if (mAIData.mTarget == 0) {
        return;
    }
    atn::Vector3 direction = mAIData.mTarget->mPosition - mPosition;
    if (!((float)__fabs(direction.GetSquareLength()) < FLT_EPSILON)) {
        direction.fn_800F7FF0();
    }
    atn::Vector3 rotation = atn::fn_80011034(direction);
    float angle = LerpAngle(mRotation.y, rotation.y, rate);
    float step = atn::NormalizeAngle(angle - mRotation.y);
    mRotation.y = angle;
    atn::NormalizeAngle(mRotation.y);
}

inline void EnemyJill::StartNormalAttack() {
    TurnToTarget(1.0f);
    int kind = fn_80041A28(0, this, mAIData.mTarget);
    if (mUnk17C0 && fn_8016ADF4(mAIData.mTarget, this)) {
        kind = 5;
    }
    mUnk17C0 = 0;
    if (kind == 2) {
        fn_8015783C(this, mUnk14D0, mAIData.mTarget->mPosition, 3.0f);
    } else if (kind == 5) {
        fn_8015802C(this, mUnk14D0, mAIData.mTarget);
    } else {
        fn_801562A0(this, mUnk14D0, mAIData.mTarget->mPosition, 0, 0, 0, 0, 3.0f);
    }
}

void EnemyJill::fn_80330218() {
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
                        if (hit != 0) {
                            SetAttackHit();
                        }
                        if (mUnk594 > 0) {
                            mUnk594 -= hit;
                        }
                    }
                }
            } else {
                if (mUnk560 == 4 || mUnk560 == 9 || mUnk560 == 10) {
                    SetControlMode(3);
                }
                fn_80332628();
            }
            break;
        case 7:
            if (mAIData.mTarget->IsUnkI()) {
                fn_80332628();
            }
            if (mPointMove.mUnk2C != 0) {
                StartNormalAttack();
            } else if ((mAIData.mTarget->mPosition - mPosition).fn_8000D3A4() < 25.0f) {
                StartNormalAttack();
            } else if (mUnk14BC > 120) {
                fn_80332628();
            }
            break;
        default:
            fn_80332628();
            break;
    }
}

void EnemyJill::fn_80330D74() {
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
                if (!mUnk14CC) {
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
                    mUnk14CC = 1;
                } else {
                    camera->mTarget = this;
                    camera->mAttention.mPosition = position;
                }
            } else {
                EndCamera(camera);
                fn_80332628();
            }
            break;
        case 7:
            break;
        default:
            fn_80332628();
            break;
    }
}

void EnemyJill::fn_80331094() {
    switch (mCtrlMode) {
        case 6:
            if (mUnk560 != 2) {
                fn_80332628();
                mUnk14BC = mWaitFrame / 2;
            }
            break;
        case 7:
            break;
        default:
            if (rand() % 3 > 0 && fn_8032F204()) {
                fn_80332B44();
            } else {
                fn_80332628();
                mUnk14BC = mWaitFrame / 2;
            }
            break;
    }
}

void EnemyJill::fn_8033135C() {
    atn::Vector3 move(0.0f, 0.0f, 5.0f / mModel.GetMotionEndFrame(0));
    move.fn_80011410(atn::EulerMatrix(mRotation));
    mPosition += move;
    if (mCtrlMode == 6) {
        if (mUnk560 == 0x16) {
            fn_80332628();
            return;
        }
        if (mModel.GetMotionFrame(0) >= 15.0f && mModel.GetMotionFrame(0) <= 20.0f) {
            BattleTask::instance_->Attack(0, 0, this, mUnk14E0, mUnk590, 0.0f, 10, mUnk594);
        } else if (mModel.GetMotionFrame(0) >= 27.0f && mModel.GetMotionFrame(0) <= 32.0f) {
            BattleTask::instance_->Attack(0, 0, this, mUnk14E0, mUnk590, 0.0f, 10, mUnk594);
        } else if (mModel.GetMotionFrame(0) >= 46.0f && mModel.GetMotionFrame(0) <= 51.0f) {
            if (BattleTask::instance_->Attack(0, 0, this, mUnk14D0, mUnk590, 0.0f, 10, mUnk594)) {
                SetAttackHit();
            }
        }
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_80332628();
        }
    } else {
        fn_80332628();
    }
}

void EnemyJill::fn_803317F4() {
    if (mCtrlMode != 6) {
        fn_80332628();
    }
}

// The name is descriptive.
static inline atn::Vector4 Lerp(const atn::Vector4& a, const atn::Vector4& b, float rate) {
    return (b - a) * rate + a;
}

void EnemyJill::fn_80331898() {
    if (mCtrlMode == 6) {
        if (mModel.GetMotionFrame(0) >= 10.0f) {
            atn::RenderConfig* config = atn::RenderConfig::instance_;
            atn::ColorMatrixParam param = config->mUnk324;
            const atn::ColorMatrixParam& target = mUnk1660[mUnk1574];
            param.mRow[0] = Lerp(param.mRow[0], target.mRow[0], 0.1f);
            param.mRow[1] = Lerp(param.mRow[1], target.mRow[1], 0.1f);
            param.mRow[2] = Lerp(param.mRow[2], target.mRow[2], 0.1f);
            param.mRow[3] = Lerp(param.mRow[3], target.mRow[3], 0.1f);
            config->mUnk324 = param;
        }
    } else {
        atn::EffectManager::instance_->GroupClear(this, 1000, 1);
        fn_80332628();
    }
}

inline void EnemyJill::StartAbsorb() {
    SetAction(16);
    mUnk12A7_20 = 0;
    fn_80161570(0x143, 1, 0, -1.0f, -1.0f);
    fn_80232B7C(this, 1000);
    atn::EffectManager::instance_->PlayEfp(mUnk17A4, &mModel, 1.0f);
}

inline void EnemyJill::EndAbsorb() {
    SetAction(17);
    mUnk12A7_20 = 0;
    fn_80161570(0x144, 0, 0, -1.0f, -1.0f);
    atn::EffectManager::instance_->GroupClear(this, 1000, 1);
}

void EnemyJill::fn_80331DAC() {
    if (mCtrlMode == 6) {
        if (mUnk560 != 0x27) {
            if (mAIData.mTarget->mCtrlMode != 6 || mAIData.mTarget->mUnk560 != 0x82) {
                fn_80332628();
            } else {
                StartAbsorb();
            }
        } else if ((float)__fabs(mModel.GetMotionFrame(0) - 20.0f) < FLT_EPSILON) {
            atn::Vector3 difference = mAIData.mTarget->mPosition - mPosition;
            atn::Vector3 rotation = atn::fn_80011034(difference.GetNormalize());
            float angle = atn::NormalizeDegree(atn::RadToDeg(rotation.y - mRotation.y));
            float distance = difference.fn_8000D3A4();
            if (-25.0f < angle && angle < 25.0f && distance < 40.0f) {
                fn_8015C988(mAIData.mTarget, this, mUnk14E4);
            }
        }
    } else if (mAIData.mTarget->mCtrlMode != 6 || mAIData.mTarget->mUnk560 != 0x82) {
        fn_80332628();
    } else {
        StartAbsorb();
    }
}

void EnemyJill::fn_803323A0() {
    if (mCtrlMode == 6) {
        if (mAIData.mTarget->mCtrlMode != 6 || mAIData.mTarget->mUnk560 != 0x82) {
            EndAbsorb();
        }
    } else {
        EndAbsorb();
    }
}

void EnemyJill::fn_8033250C() {
    if (mCtrlMode == 6) {
        if (mUnk560 != 0x27) {
            fn_80332628();
        }
    } else {
        fn_80332628();
    }
}

void EnemyJill::fn_80332628() {
    if (mActionMode != 6 && mActionMode != 7) {
        mUnk15A0 = 0;
    }
    SetAction(6);
}

void EnemyJill::fn_803326C0() {
    SetAction(8);
    if ((mAIData.mTarget->mPosition - mPosition).fn_8000D3A4() < 25.0f) {
        mUnk12A7_20 = 0;
        StartNormalAttack();
    } else {
        fn_80170A20(mAIData.mTarget, 30.0f, 0);
    }
}

void EnemyJill::fn_80332B44() {
    SetAction(9);
    mUnk12A7_20 = 0;
    StartCharge(mUnk14D8, 0, 0);
}

void EnemyJill::fn_80332BE0() {
    TurnToTarget(1.0f);
    SetAction(12);
    mUnk12A7_20 = 0;
    fn_80161570(0x145, 0, 0, -1.0f, -1.0f);
}

void EnemyJill::fn_80332F78() {
    SetAction(14);
    mUnk12A7_20 = 0;
    fn_80161570(0x140, 0, 0, -1.0f, -1.0f);
    mModel.SetMotionSpeed(0, 0.9f);
}

void EnemyJill::fn_80333024() {
    TurnToTarget(1.0f);
    SetAction(15);
    mUnk12A7_20 = 0;
    fn_80161570(0x142, 0, 0, -1.0f, -1.0f);
}

void EnemyJill::fn_803333BC() {
    SetAction(18);
    mUnk12A7_20 = 0;
    fn_80161570(0x140, 0, 0, -1.0f, -1.0f);
    fn_80232B7C(this, 1000);
    atn::EffectManager::instance_->PlayEfp(mUnk17A4, &mModel, 1.0f);
}

EnemyJill::~EnemyJill() {
}
