#include "Em202ForestSpider.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "EnemyManager.h"
#include "Event/CommonData.h"
#include "FriendManager.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "SpecialEnemyBase.h"
#include "atn/ColliBase.h"
#include "atn/ColliUtil.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/Material.h"
#include "atn/MatrixUtil.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "chr/ControlBase.h"
#include "db/CharaParam.h"
#include "db/Skill.h"
#include "gmk/ScriptParam.h"
#include "gs/NpcSetPoint.h"

static const float PI = 3.1415927f;

// Defined in Em202SpiderBase.cpp: color of the body while the guard is disabled.
extern const atn::Color lbl_807C8398;

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
void fn_8004D124(atn::ColliList* list);
int fn_800C3118(const char* group);  // is a group of sounds loaded
void fn_801426A4(CharaTask* chara, const atn::Vector3& rotation, float distance, float speed);
void fn_8015C0C0(CharaTask* chara, CharaTask* enemy, int a);  // the thread catches the character
void fn_8015C3A8(CharaTask* chara, CharaTask* enemy);
void fn_80370C6C(GameTask* gameTask);
}

// Sound of the legs in a wall. The names are descriptive.
static const char* const LEG_SE = "SE_DG001_014";
static const char* const LEG_SE_GROUP = "GROUP_DG001";
static const char* LEG_NODES[6] = {"leftbackarm2",  "leftmiddlearm2",  "leftfrontarm2",
                                   "rightbackarm2", "rightmiddlearm2", "rightfrontarm2"};

static inline GXColor ToGXColor(const atn::Color& color) {
    GXColor result;
    result.r = 255.0f * color.r;
    result.g = 255.0f * color.g;
    result.b = 255.0f * color.b;
    result.a = 255.0f * color.a;
    return result;
}

Em202ForestSpider::Em202ForestSpider(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14BC(0), mUnk14D4(0), mUnk14DC(0), mUnk14E0(0), mUnk14E4(0),
      mUnk14E8(0), mUnk14EC(0), mUnk14F0(0.0f), mUnk14F4(0.0f), mUnk14F8(0), mUnk14FC(1), mUnk1500(0),
      mUnk1504(30.0f), mUnk1508(1010), mUnk150C(1010), mUnk1510(40.0f), mUnk1514(180.0f), mUnk1518(2), mUnk151C(0),
      mUnk1520(3), mUnk1524(60), mUnk1528(5), mUnk152C(150), mUnk1530(0), mUnk1534(0), mUnk18E8(0), mUnk18EC(0),
      mUnk18F0(0), mUnk18F8(0.0f), mUnk1904(1), mUnk1940(1.0f, 1.0f, 1.0f, 1.0f), mUnk1950(1.0f, 1.0f, 1.0f, 1.0f),
      mDebugDisp(0) {
    mUnk12A5_40 = 1;
    mStatus.mUnkE8.mUnk9C |= 0x10;
    mUnk18FC = 0.8f;
    mUnk1900 = 0x40000000;
    Event::String path("database/chara/special/");
    Event::String name("db_em202_02_00.csv");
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
    Event::String fileName(path + name);
    mUnk1938.VFunc01(fileName.c_str());
    mUnk1908.clear();
    mUnk14B0.clear();
    mUnk14C0.clear();
    mUnk1914.LoadRequest("/effect/ef_bd003.efp");
    mUnk1920.LoadRequest("/effect/ef_uc007.efp");
    mUnk192C.LoadRequest("/effect/ef_sc003_01b.efp");
    for (int i = 0; i < 4; i++) {
        mUnk1538[i].mUnk8C.LoadRequest("/effect/ef_bs006a.efp");
        mUnk1538[i].mUnk98.LoadRequest("/effect/ef_bs006b_01.eff");
        mUnk1538[i].mUnkA4.LoadRequest("/effect/ef_bs006c.efp");
        mUnk1538[i].mUnkB0.LoadRequest("/effect/ef_bs009_01.eff");
        mUnk1538[i].mUnkBC.LoadRequest("/effect/ef_bs010_01.eff");
        mUnk1538[i].mUnkC8.LoadRequest("/effect/ef_bs011.efp");
        mUnk1538[i].mUnkD4.LoadRequest("/effect/ef_uc045.efp");
        mUnk1538[i].mUnkE0.LoadRequest("/effect/ef_bs011d.efp");
    }
}

Em202ForestSpider::~Em202ForestSpider() {}

bool Em202ForestSpider::Query() {
    bool loading = false;
    for (int i = 0; i < 4; i++) {
        if (mUnk1538[i].mUnk8C.IsLoading() || mUnk1538[i].mUnk98.IsLoading() || mUnk1538[i].mUnkA4.IsLoading() ||
            mUnk1538[i].mUnkB0.IsLoading() || mUnk1538[i].mUnkBC.IsLoading() || mUnk1538[i].mUnkC8.IsLoading() ||
            mUnk1538[i].mUnkD4.IsLoading() || mUnk1538[i].mUnkE0.IsLoading()) {
            loading = true;
            break;
        }
    }
    if (!IsLoading() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && !mUnk1914.IsLoading() &&
        !mUnk1920.IsLoading() && !mUnk192C.IsLoading() && !mUnk1938.IsLoading() && !loading) {
        if (mUnk1938.GetBuffer() != 0 && GameTask::instance_ != 0 && GameTask::instance_->mUnk10D8 != 0) {
            atn::Csv csv(mUnk1938.GetBuffer(), mUnk1938.GetSize());
            do {
                const char* cell = csv.GetNextCell();
                if (strcmp(cell, "AttackDist") == 0) {
                    mUnk1504 = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "StopDist") == 0) {
                    mUnk1510 = atn::atof(csv.GetNextCell());
                } else if (strcmp(cell, "GuardTheta") == 0) {
                    mUnk1514 = atn::atof(csv.GetNextCell());
                    if ((float)__fabs(mUnk1514 - 180.0f) < FLT_EPSILON) {
                        mUnk1514 = 179.0f;
                    }
                } else if (strcmp(cell, "TackleID") == 0) {
                    mUnk150C = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "AttackID") == 0) {
                    mUnk1508 = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "AttackNum") == 0) {
                    mUnk1518 = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "TackleNum") == 0) {
                    mUnk1520 = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "WaitTime") == 0) {
                    mUnk1524 = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ReinforceCount") == 0) {
                    mUnk152C = atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ReinforceCenter") == 0) {
                    mUnk14BC = atn::atoi(csv.GetNextCell());
                } else if (strcmp(cell, "ThreadPoint") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        const GameScene::Point* threadPoint = GameTask::instance_->FindPoint(id);
                        if (threadPoint != 0) {
                            mUnk14C0.push_back(threadPoint);
                        }
                    } while (id != 0);
                } else if (strcmp(cell, "ReinforceChara") == 0) {
                    int id;
                    do {
                        id = atn::atoi(csv.GetNextCell());
                        CharaTask* chara = EnemyManager::instance_->FindByField58(id);
                        if (chara != 0) {
                            mUnk14B0.push_back(chara);
                        }
                    } while (id != 0);
                }
            } while (csv.NextLine());
        }
        mStatus.mUnk18 |= 0x1C0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC219;
        mStatus.mUnk18 |= 0x3800000;
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        return true;
    }
    return false;
}

void Em202ForestSpider::LoopExecute() {
    vfunc60();
    if ((mStatus.mUnk0C & 4) == 4) {
        PlayerTask* player = PlayerManager::instance_->fn_8054A340(5);
        if (player != 0 && player->IsUnkD()) {
            mStatus.fn_80133130(4, 10, 0);
        }
    }
    if (mUnk18F0 > 0) {
        PlayerTask* player = PlayerManager::instance_->GetHead();
        if (player != 0 && player->mSkill != 0) {
            if (player->mCtrlMode == 6 && player->mUnk560 == 14) {
                chr::ControlBase* control = player->mControl.get();
                if (control != 0 && control->VFunc19() != 0 && mUnk1904 != 0) {
                    mUnk1904 = 0;
                    bool hit = false;
                    for (int i = 0; i < 4; i++) {
                        if (mUnk1538[i].mUnk00 != 0) {
                            float radius = 0.7f * player->mSkill->mUnk58;
                            atn::ColliSegment segment;
                            atn::Vector3 start = mUnk1538[i].mUnk88->mModel.GetNodeMatrix("spine")->GetTranslation();
                            atn::Vector3 end = mModel.GetNodeMatrix("head")->GetTranslation();
                            atn::Vector3 position(player->mPosition);
                            start.y = 0.0f;
                            end.y = 0.0f;
                            position.y = 0.0f;
                            atn::Sphere sphere;
                            segment.mStart = start;
                            segment.mEnd = end;
                            sphere.mCenter = position;
                            sphere.mRadius = radius;
                            if (atn::fn_80051B70(segment, sphere)) {
                                hit = true;
                            }
                        }
                    }
                    if (hit) {
                        mUnk18F0 = 0;
                        if (mUnk18EC != 0) {
                            mUnk18EC->fn_8015C6A0();
                        }
                        mUnk18EC = 0;
                        mUnk14E0 = 600;
                        fn_80279054();
                        vfunc82();
                    }
                }
            } else {
                mUnk1904 = 1;
            }
        }
    } else {
        mUnk1904 = 1;
    }
    if (mAIData.mUnkC0 == 0 || mUnk14D4 == 0) {
        SetControlMode(3);
        mActionMode = 6;
        vfunc61();
    } else {
        if (mActionMode == 0) {
            mActionMode = 6;
        }
        switch (mActionMode) {
            case 7:
                vfunc64();
                break;
            case 8:
                vfunc65();
                break;
            case 9:
                vfunc66();
                break;
            case 10:
                vfunc67();
                break;
            case 11:
                vfunc68();
                break;
            case 12:
                vfunc69();
                break;
            case 16:
                vfunc70();
                break;
            case 13:
                vfunc71();
                break;
            case 14:
                vfunc72();
                break;
            case 15:
                vfunc73();
                break;
            case 2:
                vfunc57();
                break;
            case 17:
                vfunc74();
                break;
            case 18:
                vfunc75();
                break;
            default:
                vfunc63();
                if (mActionMode == 6) {
                    vfunc62();
                }
                break;
        }
    }
    fn_8014C540();
    Update();
    fn_80279280();
    mUnk14DC++;
    if (mUnk14E0 > 0) {
        mUnk14E0--;
    }
    atn::Vector3 start(mPosition);
    atn::Vector3 end;
    end = start;
    end.y = mPosition.y + mUnk5B0;
    mColliCapsule.Set(start, end, mUnk5B0);
    mUnk1500++;
    if (mUnk1500 > 10 && (mActionMode == 6 || mActionMode == 16)) {
        fn_80277BC0();
        mUnk1500 = 0;
    }
    SpecialEnemyBase::fn_805A507C(mPosition, fn_8014052C(), 1000, 1.2f * mUnk5B0, PI);
}

void Em202ForestSpider::Draw() {
    atn::Color color(mUnk1950);
    if (mStatus.fn_80267B30()) {
        color = lbl_807C8398;
    }
    mUnk1940 = Lerp(mUnk1940, color, 0.15f);
    mModel.fn_80092954("em202_body")->SetUnk18(ToGXColor(mUnk1940));
    mModel.fn_80092954("em202_tail")->SetUnk18(ToGXColor(mUnk1940));
    DrawRegister();
}

void Em202ForestSpider::Damaged(AttackInfo& info, int a) {
    if (!mStatus.fn_80267B30() && mActionMode != 17) {
        if (mActionMode != 6) {
            info.mUnk10 = lbl_807C7030;
        }
        if (info.mSkill->mType != 1) {
            bool guard = false;
            float dot = (info.mUnk1C - mPosition).fn_801A03E8(fn_8014052C());
            if (dot > (float)cos(mUnk1514 / 2.0f)) {
                guard = true;
            }
            if (guard) {
                info.mUnk10 = lbl_807C7030;
                info.mUnk48 = 1;
            }
        } else {
            mUnk1534++;
            if (mUnk1534 >= 2) {
                mUnk1530 = 1;
            }
        }
    }
    if (mActionMode == 18) {
        info.mUnk10 *= 0.0f;
    }
    float squareLength = info.mUnk10.GetSquareLength();
    if (!((float)__fabs(squareLength) < FLT_EPSILON) && squareLength >= 25.0f) {
        info.mUnk10.fn_800F7FF0();
        info.mUnk10 *= 4.9f;
    }
    fn_80151448(info);
    DamagedSub(info);
}

void Em202ForestSpider::DamagedSub(AttackInfo& info) {
    if (IsUnkI()) {
        vfunc87();
    } else if (info.mSkill != 0 && info.mSkill->mId == 6033) {
        vfunc89();
    }
}

void Em202ForestSpider::StartGuarded(int a) {
    vfunc88();
}

void Em202ForestSpider::UpdateDamageSphere() {
    if (mDamageSpheres.size() != 0) {
        mDamageSpheres[0].mRadius = 1.5f * mUnk5B0;
        mDamageSpheres[0].mPosition = mPosition + mUnk5A4;
        mDamageSpheres[0].mPosition.y += 0.5f * mDamageSpheres[0].mRadius;
    }
}

void Em202ForestSpider::vfunc60() {
    mAIData.mPrevTarget = mAIData.mTarget;
    switch (mActionMode) {
        case 9:
        case 10:
        case 11:
            mUnk1454 = 0;
            mUnk14D4 = mUnk18E8;
            break;
        case 15:
        case 16:
            mUnk1454 = 0;
            break;
        default: {
            PlayerTask* player = PlayerManager::instance_->GetHead();
            if (player->mUnk12A4_10) {
                mUnk1454 = 0;
                mUnk14D4 = player;
            } else {
                PlayerTask* target = 0;
                for (; player != 0; player = player->GetNext()) {
                    if (mUnk1530 != 0) {
                        if (player->IsUnkD() && player->mStatus.fn_80134270()) {
                            target = player;
                            break;
                        }
                    } else {
                        if (player->IsUnkD() && player->mStatus.fn_80134290()) {
                            target = player;
                            break;
                        }
                    }
                }
                if (target != 0) {
                    mUnk1454 = 0;
                    mUnk14D4 = target;
                } else {
                    mUnk1454 = 1;
                    mUnk14D4 = mAIData.mTarget;
                }
            }
            break;
        }
    }
    mAIData.mTarget = mUnk14D4;
}

void Em202ForestSpider::vfunc61() {
    float distance = 0.0f;
    float rate = 1.5f;
    atn::Vector3 rotation(mRotation);
    if (mCtrlMode == 7) {
        mPointMove.fn_80126214();
        atn::Vector3 move(mPointMove.mUnk58);
        distance = move.fn_8000D3A4();
        if (distance > 0.0001f) {
            rotation = atn::fn_80011034(move.GetNormalize());
        }
        const CharaTask* target = mUnk14D4;
        move = target->mPosition - mPosition;
        move.y = 0.0f;
        float targetDistance = move.fn_8000D3A4();
        move.fn_800F7FF0();
        atn::DirectionToRotation(move);
        mRotation.y = move.y;
        if (mUnk14F8 != 0) {
            rate *= 2.5f;
        } else if (targetDistance < mUnk1510) {
            rate = 0.0f;
        }
        fn_801426A4(this, rotation, distance, mMoveSpeed * rate);
    } else if (mCtrlMode == 6) {
        fn_8013A258();
    } else {
        fn_8013CB68(distance, rotation, mMoveSpeed * rate, 0);
    }
}

void Em202ForestSpider::vfunc62() {
    if (mUnk14D4 != 0) {
        if (mUnk14FC > 0) {
            mUnk14FC--;
            if (mUnk14FC == 0) {
                if (mUnk14BC != 0) {
                    vfunc85();
                } else {
                    vfunc84();
                }
                return;
            }
        } else if (fn_8027819C()) {
            mUnk14FC = mUnk152C;
        }
        if (mUnk14DC >= mUnk1524) {
            float distance = (mUnk14D4->mPosition - mPosition).fn_801C3910();
            if (mUnk14E0 <= 0 && (mStatus.mUnk0C & 4) != 4) {
                vfunc86();
            } else if (distance <= mUnk1504) {
                if (mUnk14E4 % 5 == 0) {
                    vfunc77();
                } else {
                    vfunc78();
                }
            }
        }
    }
}

void Em202ForestSpider::vfunc63() {
    if (mCtrlMode != 6) {
        if (mCtrlMode == 7) {
            if (mUnk14D4 != mPointMove.mTarget) {
                if (vfunc83(6)) {
                    return;
                }
                mActionMode = 6;
                SetControlMode(3);
            }
        } else {
            if (vfunc83(6)) {
                return;
            }
            mActionMode = 6;
            SetControlMode(3);
            fn_80170A20(mUnk14D4, -1.0f, 0);
        }
    }
    vfunc61();
}

void Em202ForestSpider::vfunc57() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        if (mUnk1434 > 0) {
            mUnk1434--;
        } else {
            for (unsigned int i = 0; i < mUnk1908.size(); i++) {
                CharaTask* chara = mUnk1908[i];
                chara->fn_80176ACC();
                chara->SetPosition(mPosition);
                chara->SetUnkF1C(0);
                chara->mUnk12AA_02 = 0;
                chara->mModel.SetMotion(0, 50, 1.0f, 1, 0, 0.1f, 1);
                chara->fn_8015EFAC(10);
            }
            mUnk12A6_80 = 1;
            fn_801765D8();
            fn_800EE360();
            fn_800EB7A0();
        }
    } else {
        mUnk1434 = 5;
    }
}

void Em202ForestSpider::vfunc64() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        vfunc76();
    } else if (mModel.GetMotionFrame(0) >= 17.0f && mModel.GetMotionFrame(0) <= 22.0f) {
        BattleTask::instance_->Attack(this, db::GetSkill(mUnk1508), mUnk590, 0.0f, 30, -1);
    }
}

void Em202ForestSpider::vfunc65() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        vfunc76();
    }
    if (mModel.GetMotionFrame(0) >= 12.0f && mModel.GetMotionFrame(0) <= 17.0f) {
        BattleTask::instance_->Attack(this, db::GetSkill(mUnk150C), mUnk590, 0.0f, 30, -1);
    }
}

void Em202ForestSpider::vfunc66() {
    if (mUnk14D8 == 0) {
        atn::Vector3 direction = mUnk18E8->mPosition - mPosition;
        direction.fn_800F7FF0();
        mRotation = atn::fn_80011034(direction);
        if (mUnk14DC > 30) {
            mModel.ClearMotion(0, 0.0f);
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 326, 0.0f, 0, 0, 0.1f, 1);
            mUnk14DC = 0;
            mUnk14D8 = 1;
        }
    } else if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        if (mUnk1538[0].mUnk04 != 0) {
            mUnk18EC = mUnk1538[0].mUnk88;
            wchar_t text[256];
            memset(text, 0, sizeof(text));
            const CharaIdTable* table = mUnk18EC->mUnk60;
            atn::swprintf(text, lbl_8087F1E4->GetText(90), table->mName);
            BattleTask::instance_->fn_80109828(text);
            GameTask::instance_->SetLocalFlag(110, mUnk18EC->mType == 0 ? 10 : mUnk18EC->mUnk58);
            vfunc80();
        } else {
            mUnk14E0 = 600;
            fn_80279054();
            vfunc76();
        }
    } else if (mUnk14DC == 15) {
        // The first thread is for the target.
        int next = 1;
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if (player->IsUnkD() || player->mStatus.mUnk224 > 0) {
                int index = next;
                int isTarget = 0;
                if (player == mUnk18E8) {
                    index = 0;
                    isTarget = 1;
                }
                if (player->IsUnkI()) {
                    fn_80278634(player, index, isTarget);
                    mUnk1538[index].mUnk28.SetTranslation(player->GetModel()->GetNodeMatrix("waist")->GetTranslation());
                    mUnk1538[index].mUnk04 = 1;
                    fn_8015C0C0(mUnk1538[index].mUnk88, this, mUnk1538[index].mUnk0C);
                    atn::SE::Play("SE_EM202_012", mUnk1538[index].mUnk28.GetTranslation(), 1.0f, 0, -1);
                    fn_80232B7C(0, 0);
                    atn::EffectManager::instance_->PlayEfp(mUnk1538[index].mUnkA4, 0,
                                                           mUnk1538[index].mUnk28.GetTranslation(),
                                                           atn::fn_80011034(mUnk1538[index].mUnk10), 1.0f);
                    fn_80232B7C(&mUnk1538[index], 102);
                    atn::EffectManager::instance_->PlayEfp(mUnk1538[index].mUnkC8, &mUnk1538[index].mUnk88->mModel, 1.0f);
                    fn_80232B7C(&mUnk1538[index], 103);
                    atn::EffectManager::instance_->PlayEfp(mUnk1538[index].mUnkD4, &mUnk1538[index].mUnk88->mModel, 1.0f);
                } else {
                    fn_80278634(player, index, isTarget);
                    fn_80232B7C(&mUnk1538[index], 100);
                    atn::EffectManager::instance_->PlayEx(&mUnk1538[index].mUnk98, -1, 5, &mUnk1538[index].mUnk28, 0, 0,
                                                          1.0f, 0, 0, -1, 1);
                }
                if (player != mUnk18E8) {
                    next++;
                }
            }
        }
    }
}

void Em202ForestSpider::vfunc67() {
    bool caught = false;
    if (mUnk18EC->mCtrlMode == 6) {
        if (mUnk18EC->mUnk560 == 0x74) {
            mUnk14DC = 0;
            float angle = PI / 2.0f + mUnk18EC->mRotation.y;
            atn::Vector3 direction = mUnk18EC->mPosition - mPosition;
            direction.y = 0.0f;
            mUnk18F8 = atn::NormalizeAngle(atn::fn_80011034(direction).y - angle) / 10.0f;
            caught = true;
        } else if (mUnk18EC->mUnk560 == 0x75) {
            atn::Vector3 direction = mUnk18EC->mPosition - mPosition;
            direction.y = 0.0f;
            float distance = direction.fn_8000D3A4();
            if (mUnk14DC <= 10) {
                float speed = distance - 40.0f;
                atn::Vector3 position(mUnk18EC->GetPosition());
                speed = speed < 1.5f ? speed : 1.5f;
                speed = speed > -1.5f ? speed : -1.5f;
                atn::Vector3 move = (-direction).GetNormalize() * speed;
                mUnk18EC->SetPosition(move + position);
                atn::Vector3 rotation(mUnk18EC->mRotation);
                rotation.y += mUnk18F8;
                mUnk18EC->SetRotation(rotation);
            } else if (distance <= 45.0f) {
                vfunc81();
                return;
            } else {
                float speed = distance - 40.0f;
                atn::Vector3 position(mUnk18EC->GetPosition());
                speed = speed < mUnk18FC ? speed : mUnk18FC;
                atn::Vector3 move = (-direction).GetNormalize() * speed;
                mUnk18EC->SetPosition(move + position);
            }
            caught = true;
        }
    }
    if (!caught) {
        mUnk18EC->fn_8015C6A0();
        mUnk18EC = 0;
        mUnk14E0 = 600;
        fn_80279054();
        vfunc82();
    }
}

void Em202ForestSpider::vfunc68() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        wchar_t text[256];
        memset(text, 0, sizeof(text));
        const CharaIdTable* table = mUnk18EC->mUnk60;
        atn::swprintf(text, lbl_8087F1E4->GetText(91), table->mName);
        BattleTask::instance_->fn_80109828(text);
        mUnk14E0 = 600;
        mUnk1908.push_back(mUnk18EC);
        mUnk18EC->fn_801765D8();
        mUnk18EC = 0;
        fn_80279054();
        vfunc76();
    }
}

void Em202ForestSpider::vfunc69() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        vfunc76();
    }
}

void Em202ForestSpider::vfunc70() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk14D4 = mUnk14D0;
        switch (mUnk14E8) {
            case 7:
                vfunc77();
                break;
            case 8:
                vfunc78();
                break;
            case 9:
                vfunc79();
                break;
            default:
                vfunc76();
                break;
        }
    } else if (5.0f <= mModel.GetMotionFrame(0) && mModel.GetMotionFrame(0) <= 16.0f) {
        mUnk14EC += 2;
        float angle = atn::NormalizeAngle(mUnk14F4 - mUnk14F0);
        mRotation.y = atn::NormalizeAngle(mUnk14F0 + mUnk14EC * angle / 12.0f);
    }
}

void Em202ForestSpider::vfunc71() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_80277DC4();
        vfunc76();
    }
}

void Em202ForestSpider::vfunc72() {
    const GameScene::Point* point = GameTask::instance_->FindPoint(mUnk14BC);
    atn::Vector3 difference = mPosition - point->mPosition;
    difference.y = 0.0f;
    if (difference.GetSquareLength() < 100.0f) {
        mUnk14F8 = 0;
        mRotation.y = point->mRotationY;
        vfunc84();
    } else {
        vfunc61();
    }
}

void Em202ForestSpider::vfunc73() {
    atn::Vector3 difference = mPosition - mUnk14CC->mPosition;
    difference.y = 0.0f;
    if (difference.GetSquareLength() < 100.0f) {
        mUnk14F8 = 0;
        if (!vfunc83(9)) {
            vfunc79();
        }
    } else {
        vfunc61();
    }
}

void Em202ForestSpider::vfunc75() {
    if (mUnk14DC >= 450) {
        vfunc76();
    }
}

void Em202ForestSpider::fn_8027688C() {
    mUnk14D8 = 0;
    mUnk14DC = 0;
    mUnk590 = BattleTask::instance_->GetHitId();
}

void Em202ForestSpider::vfunc76() {
    fn_8027688C();
    mActionMode = 6;
    SetControlMode(3);
    mUnk18F0 = 0;
    mUnk14F8 = 0;
    atn::EffectManager::instance_->GroupClear(this, 200, 0);
}

void Em202ForestSpider::vfunc87() {
    fn_8027688C();
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 2;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 46, 0.0f, 0, 0, 0.1f, 1);
    if (mUnk18EC != 0) {
        mUnk18EC->fn_8015C6A0();
        mUnk18EC = 0;
        fn_80279054();
    }
    fn_80232B7C(0, 0);
    atn::EffectManager::instance_->PlayEfp(mUnk1914, &mModel, 1.0f);
    StopModelEfp(1);
    atn::EffectManager::instance_->GroupClear(this, 200, 0);
}

void Em202ForestSpider::vfunc78() {
    if (!vfunc83(8)) {
        fn_8027688C();
        mActionMode = 8;
        mUnk14E4++;
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 325, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em202ForestSpider::vfunc77() {
    if (!vfunc83(7)) {
        fn_8027688C();
        mActionMode = 7;
        mUnk14E4++;
        mModel.ClearMotion(0, 0.0f);
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotion(0, 319, 0.0f, 0, 0, 0.1f, 1);
    }
}

void Em202ForestSpider::vfunc79() {
    fn_8027688C();
    mActionMode = 9;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, 331, 0.0f, 1, 0, 0.1f, 1);
    mModel.SetMotionSpeed(0, mModel.GetMotionEndFrame(0) / 60.0f);
    mUnk18E8 = vfunc91();
}

CharaTask* Em202ForestSpider::vfunc91() {
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk5694 != 0) {
        return mUnk14D4;
    }
    // Numbers of the members in the order of preference.
    int members[] = {5, 2, 4, 0, -1};
    CharaTask* target = 0;
    for (int* member = members; target == 0 && *member >= 0; member++) {
        target = PlayerManager::instance_->fn_8054A340(*member);
        if (target == 0 || !target->IsUnkA()) {
            target = 0;
        }
    }
    if (target == 0) {
        target = mUnk14D4;
    }
    return target;
}

void Em202ForestSpider::vfunc80() {
    fn_8027688C();
    mActionMode = 10;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 327, 0.0f, 1, 0, 0.1f, 1);
    mUnk18F0 = mUnk1528;
}

void Em202ForestSpider::vfunc81() {
    fn_8027688C();
    mActionMode = 11;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 328, 0.0f, 0, 0, 0.1f, 1);
    atn::Vector3 direction = mUnk18EC->mPosition - mPosition;
    direction.fn_800F7FF0();
    mRotation = atn::fn_80011034(direction);
    mUnk18F0 = 0;
    atn::EffectManager::instance_->GroupClear(&mUnk1538[0], 103, 1);
    mUnk18EC->SetPosition(mPosition + direction * 45.0f);
    mUnk18EC->mRotation = atn::fn_80011034(direction);
    fn_8015C3A8(mUnk18EC, this);
    int id;
    if (mUnk18EC->mType == 0) {
        id = 10;
    } else {
        id = mUnk18EC->mUnk58;
    }
    GameTask::instance_->SetLocalFlag(121, id);
    if (mUnk18EC->mType == 0) {
        fn_80370C6C(GameTask::instance_);
    }
}

void Em202ForestSpider::vfunc82() {
    fn_8027688C();
    mActionMode = 12;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 51, 0.0f, 0, 0, 0.1f, 1);
}

bool Em202ForestSpider::vfunc83(int mode) {
    if (mUnk14D4 == 0) {
        return false;
    }
    if (mActionMode == 16) {
        return false;
    }
    mUnk14F0 = mRotation.y;
    mUnk14F4 = atn::fn_80011034(mUnk14D4->mPosition - mPosition).y;
    float angle = atn::NormalizeAngle(mUnk14F4 - mUnk14F0);
    if (-PI / 8.0f < angle && angle < PI / 8.0f) {
        return false;
    }
    mUnk14EC = 0;
    mUnk14E8 = mode;
    mUnk14D0 = mUnk14D4;
    fn_8027688C();
    mActionMode = 16;
    mModel.ClearMotion(0, 0.0f);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 2.0f);
    mModel.SetMotion(0, 333, 0.0f, 0, 0, 0.1f, 1);
    return true;
}

void Em202ForestSpider::vfunc84() {
    fn_8027688C();
    mActionMode = 13;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotion(0, 331, 0.0f, 0, 0, 0.1f, 1);
    mModel.SetMotionSpeed(0, 1.5f);
}

void Em202ForestSpider::vfunc85() {
    fn_8027688C();
    mActionMode = 14;
    mUnk14F8 = 1;
    fn_8017039C(mUnk14BC, 2);
}

void Em202ForestSpider::vfunc86() {
    fn_8027688C();
    mActionMode = 15;
    mUnk14F8 = 1;
    mUnk14CC = vfunc90();
    if (mUnk14CC != 0) {
        fn_8017039C(mUnk14CC->mId, 2);
    } else if (!vfunc83(9)) {
        vfunc79();
    }
}

void Em202ForestSpider::vfunc89() {
    fn_8027688C();
    mActionMode = 18;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 0.0f);
    mModel.SetMotion(0, 2, 0.0f, 1, 1, 0.1f, 1);
    fn_80232B7C(this, 200);
    atn::EffectManager::instance_->PlayEfp(mUnk192C, &mModel, 1.0f);
    BattleTask::GetInstance()->fn_80108F38(fn_801781B0(), 0x80);
}

void Em202ForestSpider::vfunc74() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        vfunc76();
    }
}

void Em202ForestSpider::vfunc88() {
    fn_8027688C();
    mActionMode = 17;
    SetControlMode(6);
    mUnk560 = 0x16;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 477, 0.0f, 0, 0, 0.05f, 1);
}

int Em202ForestSpider::fn_80277B84(const CharaTask* chara) const {
    for (unsigned int i = 0; i < mUnk1908.size(); i++) {
        if (mUnk1908[i] == chara) {
            return 1;
        }
    }
    return 0;
}

void Em202ForestSpider::fn_80277BC0() {
    bool played = false;
    for (int i = 0; i < 6; i++) {
        atn::Vector3 end;
        end = mModel.GetNodeMatrix(LEG_NODES[i])->GetTranslation();
        end -= GetPosition();
        end.x *= 1.3f;
        end.z *= 1.3f;
        end += GetPosition();
        end.y = mPosition.y;
        atn::ColliEntry entry;
        if (lbl_8087EE98->fn_8004ED34(&entry, GetPosition(), end, 0x80000000, 0, 0)) {
            if (!played && fn_800C3118(LEG_SE_GROUP)) {
                atn::SE::Play(LEG_SE, entry.mPosition, 1.0f, 0, -1);
                played = true;
            }
            fn_80232B7C(0, 0);
            atn::EffectManager::instance_->PlayEfp(mUnk1920, entry.mPosition, lbl_807C7030, 1.0f);
        }
    }
}

void Em202ForestSpider::fn_80277DC4() {
    int count = 0;
    atn::Vector3 offset(0.0f, 0.0f, 40.0f);
    for (unsigned int i = 0; i < mUnk14B0.size(); i++) {
        CharaTask* chara = mUnk14B0[i];
        if (chara != 0 && (chara->IsUnkI() || chara->mAIData.mUnkC0 == 0)) {
            offset.fn_80011410(atn::RotMatrix('y', PI / 2.0f));
            atn::Vector3 position = mPosition + offset;
            atn::Vector3 rotation(0.0f, atn::fn_80011034(offset).y, 0.0f);
            chara->mUnk12A6_80 = 0;
            chara->MeltTask();
            chara->fn_80176ACC();
            chara->ResumeTask();
            chara->mStatus.ResetHpMp();
            chara->mActionMode = 0;
            chara->fn_8015495C(0, 1, 1, 1);
            chara->SetPosition(position);
            chara->SetRotation(rotation);
            chara->Update();
            chara->mAIData.mUnkC0 = 1;
            chara->StartAppear(position, offset);
            count++;
        }
    }
    if (count > 0) {
        wchar_t text[256];
        memset(text, 0, sizeof(text));
        atn::swprintf(text, lbl_8087F1E4->GetText(92), mUnk60->mName);
        BattleTask::instance_->fn_80109828(text);
    }
}

bool Em202ForestSpider::fn_8027819C() const {
    unsigned int count = 0;
    if (mUnk14B0.empty()) {
        return false;
    }
    for (unsigned int i = 0; i < mUnk14B0.size(); i++) {
        CharaTask* chara = mUnk14B0[i];
        if (chara != 0 && !chara->IsUnkI() && chara->mAIData.mUnkC0 != 0) {
            count++;
        }
    }
    return count <= 1;
}

void Em202ForestSpider::fn_80278218(atn::Vector3& result) {
    int count = 1;
    result = lbl_807C7030;
    result = PlayerManager::instance_->GetHead()->mPosition;
    for (PlayerTask* chara = FriendManager::instance_->GetFriendTop(); chara != 0; chara = chara->GetNext()) {
        if (!chara->IsUnkI() && chara->mAIData.mUnkC0 != 0) {
            count++;
            result += chara->mPosition;
        }
    }
    float scale = 1.0f / count;
    result *= scale;
}

const GameScene::Point* Em202ForestSpider::vfunc90() {
    // Looks for the farthest point.
    atn::Vector3 center;
    fn_80278218(center);
    const GameScene::Point* farthest = 0;
    float maxLength = 0.0f;
    for (unsigned int i = 0; i < mUnk14C0.size(); i++) {
        float squareLength = (center - mUnk14C0[i]->mPosition).GetSquareLength();
        if (maxLength < squareLength) {
            maxLength = squareLength;
            farthest = mUnk14C0[i];
        }
    }
    return farthest;
}

int Em202ForestSpider::fn_8027851C(CharaTask* chara) {
    atn::Vector3 start = mModel.GetNodeMatrix("head")->GetTranslation();
    atn::Vector3 end = chara->GetModel()->GetNodeMatrix("waist")->GetTranslation();
    atn::ColliEntry entry;
    if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, &mColliCapsule, 0)) {
        return 0;
    }
    return 1;
}

void Em202ForestSpider::fn_80278634(CharaTask* chara, int index, int isTarget) {
    Unk1538* thread = &mUnk1538[index];
    thread->mUnk00 = 1;
    thread->mUnk0C = isTarget;
    atn::EffectManager::instance_->GroupClear(thread, 100, 1);
    atn::EffectManager::instance_->GroupClear(thread, 101, 1);
    atn::EffectManager::instance_->GroupClear(thread, 103, 0);
    thread->mUnk04 = 0;
    thread->mUnk08 = 30;
    atn::Vector3 start = mModel.GetNodeMatrix("head")->GetTranslation();
    atn::Vector3 end = chara->GetModel()->GetNodeMatrix("waist")->GetTranslation();
    thread->mUnk88 = chara;
    thread->mUnk10 = end - start;
    thread->mUnk10.fn_800F7FF0();
    thread->mUnk10 *= 60.0f;
    thread->mUnk28.SetIdentity();
    thread->mUnk28.Rotate(atn::fn_80011034(thread->mUnk10));
    thread->mUnk28.SetTranslation(start);
    atn::Vector3 direction = thread->mUnk10.GetNormalize();
    atn::Vector3 rotation = atn::fn_80011034(direction);
    float scale = direction.fn_8000D3A4() / 50.0f;
    thread->mUnk58.SetIdentity();
    thread->mUnk58.SetTranslation(start);
    thread->mUnk58.Rotate(rotation);
    thread->mUnk58.Scale(1.0f, 1.0f, scale);
    fn_80232B7C(thread, 101);
    atn::EffectManager::instance_->PlayEx(&thread->mUnkB0, -1, 5, &thread->mUnk58, 0, 0, 1.0f, 0, 0, -1, 1);
}

void Em202ForestSpider::fn_80279054() {
    for (int i = 0; i < 4; i++) {
        fn_802790A0(i);
    }
}

void Em202ForestSpider::fn_802790A0(int index) {
    Unk1538* thread = &mUnk1538[index];
    thread->mUnk00 = 0;
    thread->mUnk0C = 0;
    atn::EffectManager::instance_->GroupClear(thread, 100, 1);
    atn::EffectManager::instance_->GroupClear(thread, 101, 1);
    atn::EffectManager::instance_->GroupClear(thread, 102, 0);
    atn::EffectManager::instance_->GroupClear(thread, 103, 0);
    if (thread->mUnk04 != 0 && thread->mUnk88 != 0) {
        if (thread->mUnk88 == PlayerManager::instance_->GetHead()) {
            if (!GameTask::instance_->GetLocalFlag(115)) {
                GameTask::instance_->SetLocalFlag(115, 1);
            }
        }
        if (thread->mUnk88->mCtrlMode == 6 && (thread->mUnk88->mUnk560 == 0x74 || thread->mUnk88->mUnk560 == 0x75)) {
            thread->mUnk88->fn_8015C6A0();
        }
        if (!thread->mUnk88->mUnk12AA_02) {
            fn_80232B7C(0, 0);
            atn::EffectManager::instance_->PlayEfp(thread->mUnkE0, &thread->mUnk88->mModel, 1.0f);
            fn_80232B7C(0, 0);
            atn::EffectManager::instance_->PlayEx(&thread->mUnkBC, -1, 5, &thread->mUnk58, 0, 0, 1.0f, 0, 0, -1, 1);
        }
    }
    thread->mUnk04 = 0;
    thread->mUnk88 = 0;
}

void Em202ForestSpider::fn_80279280() {
    for (int i = 0; i < 4; i++) {
        Unk1538* thread = &mUnk1538[i];
        if (thread->mUnk00 != 0) {
            if (thread->mUnk04 != 0) {
                if (thread->mUnk88 != 0) {
                    atn::Matrix3x4 matrix(*thread->mUnk88->GetModel()->GetNodeMatrix("spine"));
                    thread->mUnk28 = matrix;
                    bool caught = false;
                    if (thread->mUnk0C == 0) {
                        if (thread->mUnk88->GetCtrlMode() == 6 &&
                            (thread->mUnk88->GetUnk560() == 0x74 || thread->mUnk88->GetUnk560() == 0x75)) {
                            caught = true;
                        }
                        if (!caught) {
                            fn_802790A0(i);
                        }
                    }
                }
            } else {
                thread->mUnk08--;
                if (thread->mUnk08 < 0) {
                    fn_802790A0(i);
                    break;
                }
                atn::Vector3 start = thread->mUnk28.GetTranslation();
                atn::Vector3 end = start + thread->mUnk10;
                // Gimmicks of kind 1 that the thread touches change their state.
                for (GimmickCommon* gimmick = GimmickManager::GetInstance()->GetHead(); gimmick != 0;
                     gimmick = gimmick->GetNext()) {
                    if (gimmick->GetKind() == 1) {
                        atn::Vector3 a(start);
                        a.y = 0.0f;
                        atn::Vector3 b(end);
                        b.y = 0.0f;
                        atn::Vector3 position(gimmick->GetPosition());
                        position.y = 0.0f;
                        atn::Vector3 line = b - a;
                        float squareLength = line.GetSquareLength();
                        float rate = -line.fn_801A03E8(a - position) / squareLength;
                        if (0.0f < rate && rate < 1.0f) {
                            atn::Vector3 nearest = a + line * rate;
                            float radius = gimmick->Slot20();
                            if ((nearest - position).fn_8000D3A4() < radius && gimmick->Slot21()) {
                                gmk::ScriptParam param;
                                param.mState = 4;
                                gimmick->ScriptTrigger(&param);
                                fn_8004D124(fn_801404F8());
                            }
                        }
                    }
                }
                atn::ColliEntry entry;
                if (fn_801404F8()->fn_8004ED34(&entry, start, end, mUnk1900, &mColliCapsule, 0)) {
                    if (entry.mOwner != 0 && entry.mOwner->fn_801A03F4()) {
                        if (entry.mOwner->GetOwner() == thread->mUnk88) {
                            thread->mUnk28.SetTranslation(entry.mPosition);
                            atn::EffectManager::GetInstance()->GroupClear(thread, 100, 1);
                            thread->mUnk04 = 1;
                            fn_8015C0C0(thread->mUnk88, this, thread->mUnk0C);
                            atn::SE::Play("SE_EM202_012", thread->mUnk28.GetTranslation(), 1.0f, 0, -1);
                            atn::EffectManager::GetInstance()->fn_800F7FA8(0, 0);
                            atn::EffectManager::GetInstance()->PlayEfp(thread->mUnkA4, 0,
                                                                       thread->mUnk28.GetTranslation(),
                                                                       atn::fn_80011034(thread->mUnk10), 1.0f);
                            atn::EffectManager::GetInstance()->fn_800F7FA8((const atn::Task*)thread, 102);
                            atn::EffectManager::GetInstance()->PlayEfp(thread->mUnkC8, thread->mUnk88->GetModel(), 1);
                            atn::EffectManager::GetInstance()->fn_800F7FA8((const atn::Task*)thread, 103);
                            atn::EffectManager::GetInstance()->PlayEfp(thread->mUnkD4, thread->mUnk88->GetModel(), 1);
                        } else {
                            thread->mUnk28.SetTranslation(end);
                        }
                    } else {
                        thread->mUnk88 = 0;
                        fn_802790A0(i);
                    }
                } else {
                    thread->mUnk28.SetTranslation(end);
                }
            }
            atn::Vector3 head = mModel.GetNodeMatrix("head")->GetTranslation();
            atn::Vector3 direction = thread->mUnk28.GetTranslation() - head;
            atn::Vector3 rotation = atn::fn_80011034(direction);
            float scale = direction.fn_8000D3A4() / 50.0f;
            thread->mUnk58.SetIdentity();
            thread->mUnk58.SetTranslation(head);
            thread->mUnk58.Rotate(rotation);
            thread->mUnk58.Scale(1.0f, 1.0f, scale);
        }
    }
}

void Em202ForestSpider::fn_802797DC() {
    atn::MindowsFolder* folder = mUnk1960.CreateFolder("em202_FSpider");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
}

float Em202ForestSpider::GetConditionEffScale() const {
    return 5.0f;
}
