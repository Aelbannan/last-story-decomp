#include "Em101ElderZesyaSecond.h"

#include <float.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Event/CommonData.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GimmickCommon.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "SkillEffectManager.h"
#include "atn/ColliBase.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "chr/ControlMagic.h"
#include "db/CharaParam.h"
#include "db/Database.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
Event::String fn_8006AFF8(const Event::String& a, const Event::String& b);  // operator+
int fn_80108378(const BattleTask::HateStruct* hate, const CharaTask* chara);  // index of a character
void fn_80126214(CharaPointMove* pointMove);
void fn_801603CC(CharaTask* chara, int a, float b);  // starts the magic of mSkill
int fn_8059C6E0(SkillEffectManager* manager, const db::Skill* skill, const CharaTask* chara);
}

static const char* const sBarrierSounds[] = {"SE_SP007_001", "SE_SP007_003"};

// Rotation around x and y that points along a direction.
static inline atn::Vector3 GetRotation(const atn::Vector3& direction) {
    atn::Vector3 rotation(direction);
    atn::DirectionToRotation(rotation);
    return rotation;
}

inline void Em101ElderZesyaSecond::ResetAction() {
    mUnk14D4 = 0;
    mUnk14D8 = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
    atn::EffectManager::instance_->GroupClear(this, 1000, 1);
}

inline int Em101ElderZesyaSecond::CountNearPlayers(atn::Vector3 position, float range) const {
    int count = 0;
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if ((player->mStatus.mUnk0C & 0x20) != 0x20) {
            if ((player->mPosition - position).GetSquareLength() < range * range) {
                count++;
            }
        }
    }
    return count;
}

inline bool Em101ElderZesyaSecond::IsBarrierBroken(const db::Skill* skill) const {
    bool result = false;
    int type = mUnk15D4;
    if (type == 0 && skill->mUnk74[3] > 0.0f) {
        result = true;
    }
    if (type == 1 && skill->mUnk74[0] > 0.0f) {
        result = true;
    }
    return result;
}

Em101ElderZesyaSecond::Em101ElderZesyaSecond(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14CC(0), mUnk14D0(0), mUnk14D4(0), mUnk14D8(0), mUnk14DC(0), mUnk14E0(0),
      mUnk1504(0), mUnk1554(0), mUnk15CC(1), mUnk15D0(1), mUnk15D4(0), mUnk15D8(0), mUnk15DC(0), mUnk15E4(0) {
    mUnk12A5_40 = 1;
    mUnk14B8 = 0;
    mUnk14BC = 1e16f;
    mUnk14C0.clear();
    Event::String path("database/chara/special/");
    Event::String name("db_em101_03_00.csv");
    atn::Csv csv(point->mUserData, strlen(point->mUserData));
    do {
        const char* cell = csv.GetNextCell();
        if (cell == 0 || strcmp(cell, "") == 0) {
            break;
        }
        if (strncmp(cell, "db_name=", 8) == 0) {
            name = cell + 8;
        }
    } while (csv.NextLine());
    Event::String fileName(fn_8006AFF8(path, name));
    mUnk14B0.VFunc01(fileName.c_str());
    mUnk1518.LoadRequest("cm002_00.efp");
    mUnk1524.LoadRequest("ef_sk026a.efp");
    mUnk1530.LoadRequest("ef_bs007a.efp");
    mUnk153C.LoadRequest("ef_bs066e.efp");
    mUnk155C.LoadRequest("ef_bs067a.efp");
    mUnk1568.LoadRequest("ef_bs067b.efp");
    mUnk1574.LoadRequest("ef_ui002b.efp");
    mUnk121C.reset(new (MEMORY_TAG_1, "", "", 0) atn::EfpFile);
    mUnk121C->LoadRequest("ef_bu013.efp");
    mSkillIds[0] = 1510;
    mSkillIds[1] = 1514;
    mUnk12AA_08 = 1;
    mUnk12AB_20 = 1;
}

Em101ElderZesyaSecond::~Em101ElderZesyaSecond() {}

bool Em101ElderZesyaSecond::Query() {
    if (!fn_8013655C() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk14B0.IsLoading() &&
        !mUnk1518.IsLoading() && !mUnk153C.IsLoading() && !mUnk155C.IsLoading() && !mUnk1568.IsLoading() &&
        !mUnk1574.IsLoading() && !mUnk1530.IsLoading()) {
        if (mUnk14B0.GetBuffer() != 0 && GameTask::instance_ != 0 && GameTask::instance_->mUnk10D8 != 0) {
            atn::Csv csv(mUnk14B0.GetBuffer(), mUnk14B0.GetSize());
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "warp_count") == 0) {
                    mUnk14B8 = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "warp_count_dist") == 0) {
                    mUnk14BC = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "warp_point") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const GameScene::Point* point = GameTask::instance_->mUnk10D8->FindPoint(id);
                        if (point != 0) {
                            mUnk14C0.push_back(point);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "center_warp_point") == 0) {
                    mUnk14CC = GameTask::instance_->mUnk10D8->FindPoint(::atoi(csv.GetNextCell()));
                }
            } while (csv.NextLine());
        }
        mStatus.mUnk18 |= 0x141;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0x21C;
        mStatus.mUnk18 |= 0x80C000;
        mStatus.mUnk18 |= 0x3000000;
        atn::ColliShape shape;
        shape.mCenter = atn::Vector3(0.0f, -10000.0f, 0.0f);
        shape.mRadius = 20.0f;
        mUnk1580.SetShape(shape);
        mUnk1580.SetFlags(3);
        mUnk1580.SetOwner(this);
        mUnk1580.SetAttribute(0x80);
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        return true;
    }
    return false;
}

void Em101ElderZesyaSecond::LoopExecute() {
    mUnk14D0 = mAIData.mTarget;
    if (mUnk14D0 == 0) {
        mAIData.mTarget = mUnk14D0 = PlayerManager::instance_->GetHead();
    }
    mUnk14D8++;
    if (mActionMode != 10 && mActionMode != 11) {
        mUnk1504 += CountNearPlayers(mPosition, mUnk14BC);
    }
    if (mUnk15D8 > 2 || GameTask::instance_->GetLocalFlag(232) == 1) {
        mUnk14DC = 1;
    }
    if (mAIData.mUnkC0 == 0 || mUnk14D0 == 0) {
        SetControlMode(3);
    } else {
        switch (mActionMode) {
            case 2:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    mUnk12A4_02 = 1;
                    mColliCapsule.ClearFlags(1);
                    mUnk12A6_80 = 1;
                    fn_801765D8();
                    fn_800EE360();
                }
                break;
            case 7:
                fn_8025BD1C();
                break;
            case 8:
                fn_8025BF58();
                break;
            case 10:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    fn_8025C460();
                }
                break;
            case 11:
                if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
                    if (mUnk14DC == 1 && mUnk1554 == 0) {
                        ResetAction();
                        mActionMode = 9;
                        SetControlMode(3);
                        mModel.mUnk34C = 1;
                        mModel.mMotionSets[0].mUnk20 = 1.0f;
                        mModel.SetMotionSpeed(0, 1.0f);
                        mModel.SetMotion(0, 0x6A, 0.0f, 0, 0, 0.1f, 1);
                    } else {
                        ResetAction();
                        mActionMode = 0;
                        SetControlMode(3);
                    }
                }
                break;
            case 9: {
                float frame = mModel.GetMotionFrame(0);
                if ((float)__fabs(frame - 24.0f) < FLT_EPSILON) {
                    mUnk1554 = 1;
                    mUnk1558 = 0;
                    atn::EffectManager::instance_->mUnkB8 = 2;
                    fn_80232B7C(this, 1001);
                    atn::EffectManager::instance_->PlayEfp(
                        mUnk155C, &mModel, 0, lbl_807C7030, lbl_807C7030, 1.0f,
                        atn::Color(mUnk15D4 == 0 ? atn::Color(0.0f, 1.0f, 0.35f, 1.0f)
                                                 : atn::Color(1.0f, 0.3f, 0.0f, 1.0f)),
                        -1, -1, 1);
                    atn::EffectManager::instance_->mUnkB8 = 0;
                    atn::SE::Play(sBarrierSounds[0], mPosition, 1.0f, 0, -1);
                    int flag = mUnk15D4 == 0 ? 233 : 234;
                    if (GameTask::instance_->GetLocalFlag(flag) == 0) {
                        GameTask::instance_->SetLocalFlag(flag, 1);
                    }
                    wchar_t text[256];
                    memset(text, 0, sizeof(text));
                    const wchar_t* format = lbl_8087F1E4->GetText(82);
                    atn::swprintf(text, format, mUnk60->mName);
                    BattleTask::instance_->fn_80109828((const char*)text);
                } else if (frame >= mModel.GetMotionEndFrame(0)) {
                    mUnkFB8 = 0.0f;
                    ResetAction();
                    mActionMode = 0;
                    SetControlMode(3);
                }
                break;
            }
            default:
                if (mCtrlMode == 6) {
                    if (mUnk560 == 30 && mControl && static_cast<chr::ControlMagic*>(mControl.get())->IsUnk1D() &&
                        GameTask::instance_->GetLocalFlag(236) == 0) {
                        GameTask::instance_->SetLocalFlag(236, 1);
                    }
                } else {
                    SetControlMode(3);
                }
                fn_8025B9EC();
                if (mCtrlMode != 6) {
                    if (mUnk1504 >= mUnk14B8) {
                        mUnk1504 = 0;
                        ResetAction();
                        mActionMode = 10;
                        SetControlMode(3);
                        mModel.mUnk34C = 1;
                        mModel.mMotionSets[0].mUnk20 = 1.0f;
                        mModel.SetMotionSpeed(0, 1.0f);
                        mModel.SetMotion(0, 0x1EA, 0.0f, 0, 0, 0.1f, 1);
                        fn_80232B7C(this, 0x65);
                        atn::EffectManager::instance_->PlayEfp(mUnk1530, &mModel, 1.0f);
                    } else if (mUnk14D0 != 0) {
                        int index = 1;
                        SkillEffectManager* manager = SkillEffectManager::instance_;
                        if (fn_8059C6E0(manager, db::GetSkill(mSkillIds[1]), this)) {
                            index = 0;
                        }
                        fn_8025C29C(index);
                    }
                }
                break;
        }
    }
    fn_8014C540();
    fn_80145334();
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        if (player->mType != 0 && player->IsUnkD()) {
            BattleTask::HateStruct* hate = BattleTask::instance_->GetHateStruct(player);
            if (hate != 0) {
                int index = fn_80108378(hate, this);
                if (index >= 0) {
                    hate->mUnk128[index] = 100.0f;
                }
            }
        }
    }
    atn::ColliShape shape;
    shape.mRadius = 20.0f;
    if (mUnk1554 != 0) {
        shape.mCenter = mModel.GetNodeMatrix("spine")->GetTranslation();
    } else {
        shape.mCenter = atn::Vector3(0.0f, -10000.0f, 0.0f);
    }
    mUnk1580.SetShape(shape);
}

void Em101ElderZesyaSecond::Draw() {
    fn_80149A30();
}

void Em101ElderZesyaSecond::Damaged(AttackInfo& info, int a) {
    if (mActionMode == 10 || mActionMode == 11) {
        info.mUnk90 = 1;
        info.mUnk84 = 2;
        info.mUnk64.mUnk04 = 0;
        info.mUnk8C = 0;
    } else if (mUnk1554 != 0) {
        if (info.mAttacker != 0 && info.mSkill != 0 && IsBarrierBroken(info.mSkill)) {
            if (mUnk15D0 != 0) {
                if (GameTask::instance_->GetLocalFlag(230) == 0) {
                    GameTask::instance_->SetLocalFlag(230, 1);
                }
                mUnk15D0 = 0;
            }
            fn_8025C624();
        } else {
            if (mUnk15CC != 0) {
                GameTask::instance_->SetLocalFlag(231, 1);
                mUnk15CC = 0;
            }
            info.mUnk64.mUnk00 = 1;
            info.mUnk90 = 1;
            info.mUnk84 = 1;
            info.mUnk64.mUnk04 = 0;
            info.mUnk8C = 0;
            if (info.mAttacker != 0 && info.mUnk44 == 0 && info.mAttacker->mCtrlMode == 6 &&
                (info.mAttacker->mUnk560 == 4 || info.mAttacker->mUnk560 == 5)) {
                info.mAttacker->StartGuarded(0);
            }
        }
    } else {
        if (info.mAttacker != 0 && info.mAttacker->mType != 0) {
            info.mUnk10 *= 0.0f;
        }
        fn_80151448(info);
        DamagedSub(info);
    }
}

void Em101ElderZesyaSecond::DamagedSub(AttackInfo& info) {
    mUnk15D8++;
    if (mCtrlMode == 6) {
        if (mUnk560 == 22 || mUnk560 == 23) {
            if (mUnk560 == 23) {
                fn_8015E4B0(mUnk6B8, -1);
            }
            mActionMode = 0;
            ResetAction();
            mUnk1504 = mUnk14B8;
        }
        if (mUnk560 == 30 && info.mAttacker != 0 && info.mAttacker->mType == 0) {
            fn_8015E4B0(info.mUnk28 * 2.0f, -1);
        }
    }
    if ((mStatus.mUnk0C & 0x20) == 0x20) {
        if (GameTask::instance_->GetLocalFlag(38) > 0 && info.mAttacker != 0 && info.mAttacker->mType == 0) {
            ClearConditionEffect();
            fn_80178A6C();
            fn_8015495C(0, 1, 1, 1);
            fn_8016DA4C();
            mActionMode = 2;
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x2E, 0.0f, 0, 0, 0.1f, 1);
            fn_800EB7A0();
        } else {
            mStatus.ClearCondition(0x20);
            mStatus.mHP = 1.0f;
            fn_8015E4B0(info.mUnk28 * 2.0f, -1);
        }
    }
}

void Em101ElderZesyaSecond::fn_8025B9EC() {
    atn::Vector3 direction(mRotation);
    float power = 0.0f;
    float speed = 1.0f;
    atn::Vector3 target(mUnk14D0->GetPosition());
    atn::Vector3 distance = target - mPosition;
    distance.fn_8000D3A4();
    if (mCtrlMode == 7) {
        fn_80126214(&mPointMove);
        atn::Vector3 move(mPointMove.mUnk58);
        power = move.fn_8000D3A4();
        if (power > 0.0001f) {
            direction = GetRotation(move.GetNormalize());
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_8013CB68(power, direction, mMoveSpeed * speed, 1);
}

void Em101ElderZesyaSecond::fn_8025BD1C() {
    bool isEnd = false;
    mSkill = db::GetSkill(mSkillIds[mUnk14E0]);
    mUnkFBC = mSkill->mUnkC0;
    if (mUnkFB8 < mSkill->mUnkC0) {
        mUnkFB8 += 1.0f;
        if (mUnkFB8 == mSkill->mUnkC0) {
            isEnd = true;
        }
    } else {
        isEnd = true;
    }
    float maxHeight = 12.0f;
    if (mPosition.y - mUnk14F0.y < maxHeight) {
        mPosition.y += 0.08f;
    }
    if (isEnd) {
        mUnkFB8 = 0.0f;
        mUnkF7C = mUnk14D0;
        mUnkF6C = mUnk14D0->mPosition;
        if (mUnk14E0 == 0) {
            ResetAction();
            mActionMode = 8;
            SetControlMode(3);
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 0x6B, 0.0f, 0, 0, 0.1f, 1);
        } else {
            ResetAction();
            mActionMode = 0;
            SetControlMode(3);
            if (mUnk14CC != 0) {
                mUnkF6C = mUnk14CC->mPosition;
                fn_801603CC(this, 1, 1.0f);
            } else {
                fn_801603CC(this, 0, 1.0f);
            }
        }
        atn::EffectManager::instance_->GroupClear(this, 0, 1);
    }
}

void Em101ElderZesyaSecond::fn_8025BF58() {
    mSkill = db::GetSkill(mSkillIds[mUnk14E0]);
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        atn::EffectManager::instance_->GroupClear(this, 1000, 1);
        mUnkFB8 = 0.0f;
        ResetAction();
        mActionMode = 0;
        SetControlMode(3);
        SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlMagicEnd(this));
    } else if ((float)__fabs(mModel.GetMotionFrame(0) - 12.0f) < FLT_EPSILON) {
        mUnk14E4 = mUnk14D0->mPosition;
        atn::Vector3 start = mUnk14E4 + atn::Vector3(0.0f, 1.0f, 0.0f);
        atn::Vector3 end = mUnk14E4 + atn::Vector3(0.0f, -100.0f, 0.0f);
        atn::ColliEntry entry;
        if (fn_8004ED34(lbl_8087EE98, &entry, &start, &end, 0x80000000, 0, 0)) {
            mUnk14E4 = entry.mPosition;
        }
        mUnk14E4 += atn::Vector3(0.0f, 0.0f, 1.0f);
        fn_80232B7C(this, 1000);
        atn::EffectManager::instance_->PlayEfp(mUnk153C, mUnk14E4, mRotation, 1.0f);
        atn::SE::Play("SE_SP016_001_2", 1.0f, 0, -1);
    } else if ((float)__fabs(mModel.GetMotionFrame(0) - 62.0f) < FLT_EPSILON) {
        wchar_t text[256];
                    memset(text, 0, sizeof(text));
        atn::swprintf(text, lbl_8087F1E4->GetText(81), mUnk60->mName);
        BattleTask::instance_->fn_80109828((const char*)text);
        BattleTask::instance_->Explode(this, mSkill, mUnk590, mUnk14E4, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    }
}

void Em101ElderZesyaSecond::fn_8025C29C(int index) {
    ResetAction();
    mActionMode = 7;
    SetControlMode(6);
    mUnk560 = 29;
    mUnk14E0 = index;
    mSkill = db::GetSkill(mSkillIds[index]);
    mUnk14F0 = mPosition;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x66, 0.0f, 1, 0, 0.1f, 1);
    mUnkFB8 = 0.0f;
    fn_80232B7C(this, 0);
    if (mUnk14E0 == 0) {
        atn::EffectManager::instance_->PlayEfp(mUnk1524, &mModel, 1.0f);
    } else {
        atn::EffectManager::instance_->PlayEfp(mUnk1518, &mModel, 1.0f);
    }
}

void Em101ElderZesyaSecond::fn_8025C460() {
    ResetAction();
    mActionMode = 11;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 0x1EA, 0.0f, 0, 0, 0.1f, 1);
    fn_8025C7A8(mUnk1508, mUnk1514);
    atn::ColliEntry entry;
    mPosition = mUnk1508;
    atn::Vector3 end = atn::Vector3(0.0f, -100.0f, 0.0f) + mUnk1508;
    if (fn_8004ED34(lbl_8087EE98, &entry, &mUnk1508, &end, 0x80000000, &mColliCapsule, 0)) {
        mPosition = entry.mPosition;
    }
    mRotation.y = mUnk1514;
    fn_80232B7C(this, 0x65);
    atn::EffectManager::instance_->PlayEfp(mUnk1530, &mModel, 1.0f);
}

void Em101ElderZesyaSecond::fn_8025C624() {
    mUnk1554 = 0;
    atn::EffectManager::instance_->GroupClear(this, 1001, 0);
    atn::EffectManager::instance_->GroupClear(this, 1002, 0);
    fn_80232B7C(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk1574, &mModel, 1.0f);
    atn::SE::Play(sBarrierSounds[1], mPosition, 1.0f, 0, -1);
    GameTask::instance_->SetShake(5, 1.0f, 2.0f);
    mUnk15DC++;
    if (mUnk15DC < 2) {
        mUnk15D4 = 0;
    } else if (mUnk15DC < 4) {
        mUnk15D4 = 1;
    } else {
        mUnk15D4 = (mUnk15D4 + 1) % 2;
    }
}

int Em101ElderZesyaSecond::fn_8025C7A8(atn::Vector3& position, float& angle) {
    if (mUnk14C0.size() == 0) {
        return 0;
    }
    for (unsigned int i = 0; i < mUnk14C0.size() - 1; i++) {
        for (unsigned int j = mUnk14C0.size() - 1; j > i; j--) {
            float a = (mUnk14C0[j]->mPosition - mPosition).GetSquareLength();
            unsigned int previous = j - 1;
            float b = (mUnk14C0[previous]->mPosition - mPosition).GetSquareLength();
            if (a > b) {
                std::swap(mUnk14C0[j], mUnk14C0[previous]);
            }
        }
    }
    int count = mUnk14C0.size() > 3 ? 3 : mUnk14C0.size();
    int index = rand() % count;
    position = mUnk14C0[index]->mPosition;
    angle = mUnk14C0[index]->mRotationY;
    return 1;
}

int Em101ElderZesyaSecond::GetMagicGuardType(CharaTask* attacker, const db::Skill* skill, const atn::Vector3& a,
                                             const atn::Vector3& b) const {
    if (mUnk1554 != 0 && skill != 0 && !IsBarrierBroken(skill)) {
        return 4;
    }
    return 0;
}
