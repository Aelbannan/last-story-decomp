#include "Em201ZanGurgFinal.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

#include "Arms.h"
#include "BattleTask.h"
#include "Config.h"
#include "Event/CommonData.h"
#include "GameTask.h"
#include "GameUI.h"
#include "GimmickCommon.h"
#include "HomingBullet.h"
#include "Inventory.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "SkillEffectManager.h"
#include "atn/ColliBase.h"
#include "atn/Crc.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/MatrixUtil.h"
#include "atn/Mindows.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "db/CharaParam.h"
#include "db/EquipParam.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

struct SkillOption;

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
// Calculates what a skill does to a character.
int fn_8003EA3C(DamageResult* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target,
                unsigned int flags, const SkillOption* option, int, int);
extern const SkillOption lbl_807C6B90;                             // default options
Arms* fn_800457A4(int category, int number, int, CharaTask* owner, int);  // creates a weapon
// Moves a sphere and finds what it touches.
void fn_800FDB20(BattleTask* battle, CharaTask* attacker, CharaTask* target, int, const db::Skill* skill, int hitId,
                 const atn::Vector3* position, const atn::Vector3* direction, float damage, int);
// Shows the numbers of a hit.
float fn_8010B250(BattleTask* battle, int value, int);
int fn_801231D0(ConfigKeyInput* input, int button);
void fn_8014EF48(CharaTask* chara);  // after a change of mArms
void fn_8015CF98(CharaTask* chara, atn::Vector3 position);
void fn_8015D2A0(CharaTask* chara, atn::Vector3 position, atn::Vector3 direction);
void fn_8015D8C0(CharaTask* chara, const atn::Vector3* move, CharaTask* attacker, float);
void fn_8016D0A0(CharaTask* chara, int);
Inventory* fn_801D80B4();                          // returns Inventory::instance_
void fn_803E3384(GameUI* ui);                      // takes over the button help and clears it
void fn_803E6850(GameUI* ui, const CharaTask* chara, int value, int max, int);  // draws a gauge
void fn_8044D104(Inventory* inventory, int category, int number, int, int charaId);
void fn_8059C330(SkillEffectManager* manager, int);
}

// Parts of the model. The names of the tables are descriptive.
static const char* const sSwordNodes[4] = {"op_09_chain1", "op_09_chain2", "op_09_spike", "op_09_sword1"};
static const char* const sShieldNodes[3] = {"op_03_shield1", "op_03_shield2", "op_04_shield_dam_a"};
static const char* const sBrokenShieldNodes[5] = {"op_05_shield_dam_b1", "op_05_shield_dam_b2", "op_05_shield_dam_b3",
                                            "op_05_shield_dam_b4", "op_05_shield_dam_b5"};

// Math helpers that the game inlines; the names are descriptive.
static inline atn::Vector3 Cross(const atn::Vector3& a, const atn::Vector3& b) {
    atn::Vector3 result;
    PSVECCrossProduct((const Vec*)&a, (const Vec*)&b, (Vec*)&result);
    return result;
}

static inline atn::Vector3 operator*(const atn::Vector3& v, const atn::Matrix3x4& matrix) {
    atn::Vector3 result;
    result = v;
    result.fn_80011410(matrix);
    return result;
}

static inline float GetMaxScale(const atn::Matrix3x4& matrix) {
    atn::Vector3 scale = GetScale(matrix);
    return MAX(scale.x, MAX(scale.y, scale.z));
}

// Kind of weapon that breaks the shield. The name is descriptive.
static inline bool IsShieldBreaker(const Arms* arms) {
    int number = arms->mNumber;
    return number >= 0x1D5 && number <= 0x1DA;
}

Em201ZanGurgFinal::Em201ZanGurgFinal(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId),
      mUnk14B8(0),
      mUnk14BC(0),
      mUnk14C0(0),
      mUnk14C4(0),
      mUnk14C8(1.0f),
      mUnk14CC(0),
      mUnk14D0(0),
      mUnk14EC(0),
      mUnk14F0(0),
      mUnk14F4(0.0f, 0.0f, 0.0f),
      mUnk1500(45),
      mUnk1504(0),
      mUnk1508(0),
      mUnk1510(0.0f, 0.0f, 0.0f),
      mUnk152C(6),
      mUnk1530(0.0f, 0.0f, 0.0f),
      mUnk153C(0.0f),
      mUnk1540(0.0f),
      mUnk1544(0),
      mUnk1558(0.0f, 0.0f, 0.0f),
      mUnk162C(0),
      mUnk1630(0),
      mUnk1634(0),
      mUnk1638(0),
      mUnk163C(0),
      mUnk1640(0),
      mUnk1644(0),
      mUnk1648(1),
      mUnk164C(0),
      mUnk1650(0),
      mUnk1654(0),
      mUnk1688(0),
      mDebugDisp(0) {
    memset(mUnk14D4, 0, sizeof(mUnk14D4));
    mUnk12A5_40 = 1;
    Event::String path("database/chara/special/");
    Event::String name("db_zangurg_final.csv");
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
    mUnk14B0.VFunc01(fileName.c_str());
    atn::MindowsFolder* folder = mUnk168C.CreateFolder("Em201ZanGurgFinal");
    folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
    mUnk1564.LoadRequest("/effect/ef_bs007a.efp");
    mUnk1570.LoadRequest("/effect/ef_bs065a.efp");
    mUnk157C.LoadRequest("/effect/ef_bs065c.efp");
    mUnk1588.LoadRequest("/effect/ef_bu031a.efp");
    mUnk1594.LoadRequest("/effect/ef_bs064a.efp");
    mUnk15A0.LoadRequest("/effect/ef_bu032a.efp");
    mUnk15AC.LoadRequest("/effect/ef_bu033a.efp");
    mUnk15B8.LoadRequest("/effect/ef_bs063a.efp");
    mUnk15C4.LoadRequest("/effect/ef_bu040a.efp");
    mUnk15D0.LoadRequest("/effect/ef_bu040d.efp");
    mUnk15DC.LoadRequest("/effect/ef_bu040e.efp");
    mUnk15E8.LoadRequest("/effect/ef_bu040f.efp");
    mUnk15F4.LoadRequest("/effect/ef_bu040h.efp");
    mUnk1600.LoadRequest("/effect/ef_bu040g_01.eff");
    mUnk160C.LoadRequest("ef_we006.efp");
    mUnk1618.LoadRequest("ef_bs073f.efp");
    mUnk12AA_08 = 1;
    const ArmsParam* param = db::GetWeaponByItemId(0x18875);
    mUnk1628 = mUnk1624 = fn_800457A4(param->mCategory, param->mNumber, 0, this, 0);
}

Em201ZanGurgFinal::~Em201ZanGurgFinal() {
    delete mUnk1624;
}

bool Em201ZanGurgFinal::Query() {
    if (!IsLoading() && (mUnk1438 == 0 || mUnk1438->IsQueriedTask()) && mUnk1624->VFunc01() == 0 &&
        !mUnk1564.IsLoading() && !mUnk1570.IsLoading() && !mUnk157C.IsLoading() && !mUnk1588.IsLoading() &&
        !mUnk1594.IsLoading() && !mUnk15A0.IsLoading() && !mUnk15AC.IsLoading() && !mUnk15B8.IsLoading() &&
        !mUnk15C4.IsLoading() && !mUnk15D0.IsLoading() && !mUnk15DC.IsLoading() && !mUnk15E8.IsLoading() &&
        !mUnk15F4.IsLoading() && !mUnk1600.IsLoading() && !mUnk160C.IsLoading() && !mUnk1618.IsLoading() &&
        !mUnk14B0.IsLoading()) {
        mStatus.mUnk18 |= 0x1C0;
        mActionMode = 0;
        mStatus.mUnk18 |= 0x10000;
        mStatus.mUnk18 |= 0xC21D;
        mStatus.mUnk18 |= 0x3800000;
        SetControlMode(2);
        fn_8026580C();
        mStatus.mUnk2FC = 1.0f;
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
        }
        mUnk165C = 10000;
        mUnk1658 = 10000;
        if (mUnk14C0 == 1) {
            mUnk14C8 = 2.0f;
            mStatus.mUnk228 = 0.5f;
            SkillPack skill;
            skill.mUnk00 = 0x616;
            mStatus.mUnk2CC[3] = skill;
        } else if (mUnk14C0 == 0) {
            mUnk1634 = 1;
        }
        mUnk54C &= ~0x1000000;
        return true;
    }
    return false;
}

void Em201ZanGurgFinal::fn_8026580C() {
    if (GameTask::instance_ != 0) {
        const GameScene::Point* point = GameTask::GetInstance()->FindPoint(0x262);
        if (point != 0) {
            mUnk14F4 = point->mPosition;
        }
    }
    atn::Csv csv(mUnk14B0.GetBuffer(), mUnk14B0.GetSize());
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] != ';' && cell[0] != '\0') {
            if (strcmp(cell, "CenterPoint") == 0) {
                if (GameTask::instance_ != 0) {
                    const GameScene::Point* point = GameTask::GetInstance()->FindPoint(atoi(csv.GetNextCell()));
                    if (point != 0) {
                        mUnk14F4 = point->mPosition;
                    }
                }
            } else if (strcmp(cell, "Sequence") == 0) {
                mUnk14C0 = atoi(csv.GetNextCell());
            } else if (strcmp(cell, "AtkInterval") == 0) {
                mUnk1500 = atoi(csv.GetNextCell());
            } else if (strcmp(cell, "ComboOK") == 0) {
                mUnk14D4[0] = atoi(csv.GetNextCell());
                mUnk14D4[1] = atoi(csv.GetNextCell());
                mUnk14D4[2] = atoi(csv.GetNextCell());
                mUnk14D4[3] = atoi(csv.GetNextCell());
                mUnk14D4[4] = atoi(csv.GetNextCell());
                mUnk14D4[5] = atoi(csv.GetNextCell());
            } else if (strcmp(cell, "ShieldHP") == 0) {
                mUnk1658 = mUnk165C = atoi(csv.GetNextCell());
            }
        }
    } while (csv.NextLine());
}

void Em201ZanGurgFinal::LoopExecute() {
    fn_80266FC4();
    mUnk14BC++;
    if (mUnk14EC > 0) {
        mUnk14EC--;
        mStatus.mUnk228 = 0.0f;
        if (mUnk14EC == 0) {
            atn::EffectManager::GetInstance()->GroupClear(&mUnk15AC, 0, 1);
            atn::EffectManager::GetInstance()->fn_800F7FA8((const atn::Task*)&mUnk15A0, 0);
            atn::EffectManager::GetInstance()->fn_800F84D0(2);
            atn::EffectManager::GetInstance()->fn_8026607C(mUnk15A0, &mModel, 1);
            atn::EffectManager::GetInstance()->fn_800F84D0(0);
        }
    }
    if (mUnk14F0 > 0) {
        mUnk14F0--;
        if (mUnk14F0 == 0) {
            if (mActionMode == 6) {
                atn::EffectManager::GetInstance()->GroupClear(this, 1000, 0);
            } else {
                mUnk14F0 = 1;
            }
        }
    }
    if (mUnk14C0 == 1) {
        if (GameTask::GetInstance()->GetLocalFlag(233) == 2) {
            mUnk1634 = 1;
            for (int i = 0; i < 3; i++) {
                mModel.fn_8009373C(sShieldNodes[i], 0);
            }
            for (int i = 0; i < 5; i++) {
                mModel.fn_8009373C(sBrokenShieldNodes[i], 1);
            }
            fn_8026AF78();
            GameTask::GetInstance()->SetLocalFlag(233, 3);
        }
        if (mUnk1634 != 0) {
            mStatus.fn_80265804(1.0f);
        } else {
            mStatus.fn_80265804(0.0f);
        }
    }
    GameTask::GetInstance()->SetGlobalFlag(918, 0, 0);
    if (mUnk1630 != 0) {
        fn_8026DB8C();
    }
    if (mUnk1634 != 0 && mUnk1630 == 0) {
        fn_8014C0B4(25, 450);
        fn_8014C0B4(26, 451);
    } else {
        fn_8014C0B4(25, 448);
        fn_8014C0B4(26, 449);
    }
    mStatus.mUnkE8.fn_802660EC(4);
    if (mAIData.mUnkC0 == 0 || mUnk14B8 == 0) {
        if (mUnk14B8 == 0) {
            if (mActionMode == 6) {
                fn_80267F88();
            } else {
                fn_8026AF78();
            }
        } else {
            SetControlMode(3);
            fn_802657FC(0);
        }
    } else {
        if (mUnk1650 == 0 && mUnk14C0 == 1) {
            mUnk1654--;
            if (mUnk1654 < 0) {
                atn::EffectManager::GetInstance()->GroupClear(this, 200, 1);
                atn::EffectManager::GetInstance()->fn_800F7FA8(this, 200);
                atn::EffectManager::GetInstance()->fn_8026607C(mUnk15C4, &mModel, 1);
                mUnk1650 = 1;
            }
        }
        if (mCtrlMode == 2) {
            SetControlMode(3);
        }
        switch (mActionMode) {
        case 8:
            fn_802684C0();
            break;
        case 9:
            fn_8026860C();
            break;
        case 10:
            fn_80268CB4();
            break;
        case 11:
            fn_80269168();
            break;
        case 12:
            fn_802692B4();
            break;
        case 13:
            fn_802696F8();
            break;
        case 14:
            fn_80269CBC();
            break;
        case 15:
            mStatus.mUnkE8.fn_802660FC(4);
            fn_8026A010();
            break;
        case 17:
            fn_8026A4FC();
            break;
        case 18:
            fn_8026A5BC();
            break;
        case 19:
            fn_8026A628();
            break;
        case 16:
            fn_8026A34C();
            break;
        case 7:
            fn_802682C4();
            if (mCtrlMode != 6) {
                fn_802676BC();
            }
            break;
        case 20:
            fn_8026A774();
            break;
        case 21:
            fn_8026A7AC();
            break;
        case 22:
            fn_8026A828();
            break;
        case 23:
            fn_8026A8E4();
            break;
        case 24:
            fn_8026A9A0();
            break;
        case 25:
            fn_8026AC8C();
            break;
        default:
            fn_80267F88();
            if (mCtrlMode != 6) {
                fn_802676BC();
            }
            break;
        }
    }
    fn_8014C540();
    Update();
    GameCamera& camera = GameTask::GetInstance()->fn_80122550();
    PlayerTask* player = PlayerManager::GetInstance()->fn_8000DCF4();  // not used
    if (mUnk163C == 0 && mUnk1630 != 0 && mUnk1644 != 0 && mUnk1660 == 1 && mUnk1668 < 0.7f) {
        // The camera follows the sword.
        if (mUnk1640 == 0) {
            camera.fn_8026610C(mUnk1624->fn_8026615C()->fn_80266154().GetTranslation(), false, 0.0f);
            mUnk1640 = 1;
        } else {
            atn::Vector3 position = mUnk1624->fn_8026615C()->fn_80266154().GetTranslation();
            camera.fn_80266164().mPosition = position;
        }
    } else if (mUnk1640 != 0) {
        camera.fn_8026616C(0);
        camera.fn_80266174(false);
        mUnk1640 = 0;
    }
}

void Em201ZanGurgFinal::Draw() {
    BattleCharaTask::Draw();
    if (mUnk1630 != 0 && mUnk1660 != 3) {
        mUnk1624->VFunc03();
    }
    if (mUnk1634 == 0) {
        PlayerTask* player = PlayerManager::instance_->GetHead();
        if ((player->mPosition - mPosition).GetSquareLength() < 1600.0f) {
            fn_803E6850(GameUI::instance_, this, mUnk1658, mUnk165C, 0);
        }
    }
}

void Em201ZanGurgFinal::Damaged(AttackInfo& info, int a) {
    mUnk1688++;
    if (mActionMode == 16) {
        info.mUnk10 *= 0.0f;
        info.mUnk64.mKind = 3;
        info.mUnk90 = 0;
        info.mUnk84 = 2;
        info.mUnk88 = info.mSkill->mUnkC4;
        info.mUnk64.mAmount = 0;
        return;
    }
    if (info.mUnk44 == 1 || info.mSkill->mType == 1) {
        info.mUnk10 *= 0.0f;
    }
    if (mActionMode == 12) {
        info.mUnk10 *= 0.0f;
    }
    if ((info.mSkill->mUnkAC & 0x8000) == 0x8000) {
        if ((mUnk54C & 0x1000000) != 0x1000000) {
            fn_8026AF78();
            fn_8016D0A0(this, 0);
            mUnk14BC = 0;
            if (mUnk14C0 == 1 && mUnk1630 == 0) {
                fn_8026D0F8(1);
            }
        }
        info.mUnk90 = 0;
        return;
    }
    if (mUnk14C0 == 1) {
        if (mUnk1634 != 0) {
            info.mUnk10 *= 0.01f;
            fn_80151448(info);
            DamagedSub(info);
            return;
        }
        if (info.mAttacker != 0 && info.mAttacker->mUnk648 != 0 && IsShieldBreaker(info.mAttacker->mUnk648)) {
            info.mUnk50 |= 8;
            info.mUnk0C |= 0x40000000;
            atn::Vector3 rotation = atn::fn_80011034(info.mUnk28);  // not used
            atn::EffectManager::GetInstance()->fn_800F7FA8(0, 0);
            atn::EffectManager::GetInstance()->fn_8026607C(mUnk15F4, &mModel, 1);
            if (GameTask::GetInstance()->GetLocalFlag(236) == 0) {
                GameTask::GetInstance()->SetLocalFlag(236, 1);
            }
            if (!(mActionMode >= 17 && mActionMode <= 19) && mActionMode != 7 && mActionMode != 9) {
                info.mUnk10 *= 0.0f;
            }
        } else {
            if (info.mSkill->mId == 208 && mUnk1630 == 0) {
                fn_8026CB50();
            }
            info.mUnk48 = 1;
            info.mUnk0C |= 0x8008;
            if (GameTask::GetInstance()->GetLocalFlag(235) == 0) {
                GameTask::GetInstance()->SetLocalFlag(235, 1);
            }
            if (!(mActionMode >= 17 && mActionMode <= 19) && mActionMode != 7) {
                info.mUnk64.mKind = 1;
                info.mUnk90 = 1;
                info.mUnk84 = 1;
                info.mUnk88 = info.mSkill->mUnkC4;
                info.mUnk64.mAmount = 0;
                info.mUnk94 = info.mUnk0C;
                atn::EffectManager::GetInstance()->fn_800F7FA8(0, 0);
                atn::EffectManager::GetInstance()->fn_8026607C(mUnk1588, &mModel, 1);
                mStatus.AddTension(0.01f);
                atn::SE::Play("SE_EM201_008", info.mUnk1C, 1.0f, 0, -1);
                DamageInfo damage;
                damage.mUnk00 = info.mUnk34;
                damage.mUnk04 = info.mUnk38;
                mDamageInfos.push_back(damage);
                return;
            }
        }
        fn_80151448(info);
        DamagedSub(info);
    } else if (mUnk1544 == 0 || info.mUnk44 == 0) {
        fn_80151448(info);
        DamagedSub(info);
    }
}

void Em201ZanGurgFinal::DamagedSub(AttackInfo& info) {
    if (mUnk14C0 == 1) {
        if (mUnk1634 == 0) {
            mUnk1658 -= info.mUnk64.mAmount;
            mStatus.mHP = mStatus.mUnkE8.mUnk84;
            if (mStatus.fn_80139F4C()) {
                mStatus.ClearCondition(0x20);
            }
            if (mUnk1658 <= 0) {
                GameTask::GetInstance()->SetLocalFlag(233, 1);
                if (mUnk6B8.GetSquareLength() > 0.0f) {
                    fn_8015E4B0(mUnk6B8, -1);
                } else {
                    fn_8015E4B0(-fn_8014052C(), -1);
                }
                fn_802657FC(0);
                fn_8026AF24();
                mUnk1658 = 0;
            }
            if (mUnk1658 < mUnk165C / 2 && GameTask::GetInstance()->GetLocalFlag(239) == 0) {
                GameTask::GetInstance()->SetLocalFlag(239, 1);
            }
        } else if (info.mSkill->mId == 208 && mUnk1630 == 0) {
            fn_8026CB50();
        }
    }
    if (mCtrlMode == 6) {
        if (mUnk560 == 0x16 || mUnk560 == 0x17) {
            atn::EffectManager::GetInstance()->fn_800F7FA8(this, 101);
            if ((info.mUnk0C & 0x40000000) == 0x40000000 && mUnk1658 > 0) {
                atn::Vector3 move = info.mUnk10;
                mUnk1504++;
                if (mUnk1658 > 0 && info.mAttacker != 0 && info.mUnk44 == 0 && mUnk1504 >= 4) {
                    info.mAttacker->StartGuarded(1);
                    fn_8026C4E8(info.mAttacker);
                    mUnk1504 = 0;
                } else {
                    fn_8015D8C0(this, &move, info.mAttacker, 0.1f);
                    fn_80198514(move * 0.9f);
                    fn_802657FC(0);
                    fn_8026AF24();
                }
            } else if (mUnk560 == 0x17) {
                fn_8015E4B0(mUnk6B8, -1);
                fn_802657FC(0);
                fn_8026AF24();
            } else {
                fn_802657FC(0);
                fn_8026AF24();
            }
            atn::EffectManager::GetInstance()->GroupClear(this, 100, 0);
            atn::EffectManager::GetInstance()->GroupClear(this, 101, 1);
        } else if (mUnk560 == 0x14) {
            mRotation.y = atn::fn_80011034(-info.mUnk28).y;
            atn::EffectManager::GetInstance()->fn_800F7FA8(0, 0);
            atn::EffectManager::GetInstance()->fn_8026607C(mUnk1588, &mModel, 1);
            if (mActionMode != 7) {
                fn_802657FC(7);
                fn_8026AF24();
                mUnk12A7_20 = 1;
                mUnk164C = 10;
                atn::EffectManager::GetInstance()->GroupClear(this, 100, 0);
                atn::EffectManager::GetInstance()->GroupClear(this, 101, 1);
            } else if (info.mAttacker != 0) {
                mUnk1504++;
                if (mUnk1504 >= 2) {
                    if (info.mUnk44 == 0) {
                        info.mAttacker->StartGuarded(1);
                        fn_8026C4E8(info.mAttacker);
                    } else {
                        atn::Vector3 direction = info.mAttacker->GetPosition() - mPosition;
                        if (direction.fn_8000D3A4() < 35.0f) {
                            fn_8026B748();
                        } else {
                            fn_8026B118();
                        }
                    }
                    mUnk1504 = 0;
                }
            }
            mUnk14BC = 0;
        }
    }
    if (mStatus.fn_80139F4C()) {
        atn::EffectManager::GetInstance()->fn_800F7FA8(this, 101);
        mStatus.ClearCondition(0x20);
        mStatus.mHP = 1.0f;
        if (mUnk14C0 == 0) {
            mUnk1544 = 1;
            GameTask::GetInstance()->SetGlobalFlag(917, 1, 0);
        } else {
            atn::EffectManager::GetInstance()->fn_800F7FA8(this, 101);
            GameTask::GetInstance()->SetGlobalFlag(917, 0, 0);
            GameTask::GetInstance()->SetGlobalFlag(918, 0, 0);
            if (GameTask::GetInstance()->GetLocalFlag(234) == 0) {
                GameTask::GetInstance()->SetLocalFlag(234, 1);
                PlayerTask* player = PlayerManager::GetInstance()->fn_8000DCF4();
                if (player != 0 && player->fn_80266FA4()[0] == mUnk1628 && mUnk1624 != 0) {
                    int itemId = fn_80206BE4(mUnk1624->fn_80266FAC());
                    fn_801D80B4()->fn_804439FC(itemId, 1, 1, 0, 0, 1, 0);
                }
            }
            mUnk163C = 1;
        }
    }
}

void Em201ZanGurgFinal::fn_80266FC4() {
    if (mUnk14C0 == 1) {
        mAIData.mPrevTarget = mAIData.mTarget;
        PlayerTask* player = PlayerManager::instance_->GetHead();
        PlayerTask* member = PlayerManager::instance_->fn_8054A340(3);
        if (player->GetUnk12A4_10() || (mUnk1630 != 0 && mUnk1660 == 3)) {
            mUnk1454 = 0;
            mUnk14B8 = player;
        } else if (mActionMode == 24 && mUnk1648 != 0 && member != 0 && member->IsUnkD() && !member->IsUnkJ()) {
            mUnk1454 = 0;
            mUnk14B8 = member;
        } else {
            mUnk1454 = 1;
            mUnk14B8 = mAIData.mTarget;
        }
        mAIData.mTarget = mUnk14B8;
    } else {
        mUnk14B8 = mAIData.mTarget;
    }
}

void Em201ZanGurgFinal::fn_80267134() {
    float speed = 0.0f;
    float rate = 1.0f;
    atn::Vector3 rotation = mRotation;
    if (mCtrlMode == 7) {
        atn::Vector3 move = lbl_807C7030;
        if (mUnk14C0 == 1) {
            mPointMove.fn_80126214();
            move = mPointMove.mUnk58;
            speed = move.fn_8000D3A4();
            if (speed > 0.0001f) {
                rotation = atn::fn_80011034(move.GetNormalize());
            } else {
                rotation = mRotation;
            }
        } else {
            atn::Vector3 direction = (mUnk14B8->GetPosition() - mPosition).GetNormalize();
            if ((mUnk14B8->GetPosition() - mPosition).fn_8000D3A4() < 25.0f) {
                speed = 0.0f;
            } else {
                speed = direction.fn_8000D3A4();
            }
            rotation = atn::fn_80011034(direction);
        }
    } else if (mCtrlMode == 6) {
        fn_8013A258();
        return;
    }
    fn_8013CB68(speed, rotation, mMoveSpeed * rate, 0);
}

void Em201ZanGurgFinal::fn_802676BC() {
    if (mUnk14B8 == 0) {
        return;
    }
    atn::Vector3 target = mUnk14B8->GetPosition();
    atn::Vector3 direction = target - mPosition;
    float distance = direction.fn_8000D3A4();
    if (mUnk14C0 == 0) {
        if (mUnk14B8->GetCtrlMode() == 6 && mUnk14B8->GetUnk560() == 0x85) {
            fn_8026C3E0(5, 14);
            return;
        }
        if (mUnk1544 != 0) {
            fn_8026C7A4();
            return;
        }
    } else {
        if (mUnk1544 != 0) {
            fn_8026C7A4();
            return;
        }
        if (mStatus.mUnk228 >= 1.0f) {
            mStatus.mUnk228 = 0.0f;
            fn_8026C3E0(2, 16);
            return;
        }
    }
    if (mUnk14BC > mUnk1500) {
        if (mUnk14C0 == 1) {
            int count = mUnk1630 != 0 ? 6 : 4;
            if (mUnk1630 != 0 && mUnk1660 == 2) {
                fn_8026C3E0(6, 23);
            } else if (mUnk14CC >= count) {
                if (mUnk1630 == 0) {
                    fn_8026C3E0(2, 24);
                } else if (rand() % 100 < 50 && mUnk1688 >= 5) {
                    fn_8026C3E0(0, 12);
                } else {
                    fn_8026C3E0(2, 9);
                }
                mUnk14CC = 0;
            }
        }
        if (distance <= 35.0f) {
            bool front = direction.fn_801A03E8(fn_8014052C()) >= 0.0f;
            if (front) {
                switch (rand() % 3) {
                case 0:
                    if (mUnk1630 == 0) {
                        fn_8026B008();
                    } else {
                        fn_8026D058();
                    }
                    break;
                case 1:
                    fn_8026B748();
                    break;
                case 2:
                    if (mUnk1630 == 0) {
                        fn_8026B008();
                    } else if (!mUnk14B8->GetStatus()->fn_80267B30() && mUnk1688 >= 5) {
                        fn_8026B9F0();
                    } else {
                        fn_8026D058();
                    }
                    break;
                }
            } else {
                fn_8026B748();
            }
            mUnk14CC++;
        } else if (mUnk14C0 != 1 || mUnk14BC > mUnk1500 * 3) {
            switch (rand() % 5) {
            case 0:
            case 1:
                if (mUnk1630 == 0) {
                    fn_8026C3E0(0, 10);
                } else {
                    fn_8026D058();
                }
                break;
            case 2:
                if (mUnk1630 == 0) {
                    fn_8026C3E0(0, 13);
                } else {
                    fn_8026B118();
                }
                break;
            case 3:
                if (mUnk1630 == 0) {
                    fn_8026C3E0(4, 15);
                } else {
                    fn_8026C3E0(0, 11);
                }
                break;
            default:
                if (mUnk1630 == 0 && mUnk14C0 == 1) {
                    fn_8026CDB4();
                } else if (!mUnk14B8->GetStatus()->fn_80267B30() && mUnk1688 >= 5) {
                    fn_8026C3E0(0, 12);
                } else {
                    fn_8026B118();
                }
                break;
            }
            mUnk14CC++;
        }
    }
}

int Em201ZanGurgFinal::GetAttackedSpecialType(CharaTask* attacker) {
    if (mUnk14C0 == 0 && mActionMode == 20) {
        return 8;
    }
    return 0;
}

void Em201ZanGurgFinal::StartAttackedSpecialType(int type, CharaTask* attacker) {
    if (type == 8) {
        atn::Vector3 direction = mPosition - attacker->mPosition;
        direction.y = 0.0f;
        direction.fn_800F7FF0();
        fn_8026C844(direction);
    }
}

void Em201ZanGurgFinal::SetComboParam(CharaTask* attacker) {
    bool combo = false;
    if (mUnk12A8_80) {
        combo = true;
    } else if (attacker != 0 && attacker->mCtrlMode == 6 && attacker->mUnk560 == 9) {
        combo = true;
    } else if (attacker != mUnkFDC && ((attacker != 0 && attacker->IsPlayer()) || (mUnkFDC != 0 && mUnkFDC->IsPlayer()))) {
        combo = true;
    }
    mUnkFDC = attacker;
    mUnkFE0 = 300;
    if (combo) {
        mUnkFE4++;
    } else {
        mUnkFE4 = 1;
    }
}

void Em201ZanGurgFinal::PlayModelEfp() {
    bool play = mUnk121C && !mUnk12A5_04;
    if (play) {
        atn::EffectManager::GetInstance()->fn_800F7FA8((const atn::Task*)mUnk121C.get(), 0);
        atn::EffectManager::GetInstance()->fn_800F84D0(2);
        atn::EffectManager::GetInstance()->fn_8026607C(*mUnk121C, &mModel, 1);
        atn::EffectManager::GetInstance()->fn_800F84D0(0);
        atn::EffectManager::GetInstance()->fn_800F7FA8((const atn::Task*)&mUnk15A0, 0);
        atn::EffectManager::GetInstance()->fn_800F84D0(2);
        atn::EffectManager::GetInstance()->fn_8026607C(mUnk15A0, &mModel, 1);
        atn::EffectManager::GetInstance()->fn_800F84D0(0);
        mUnk12A5_04 = 1;
    }
}

void Em201ZanGurgFinal::StopModelEfp(unsigned int a) {
    if (mUnk121C && mUnk12A5_04) {
        atn::EffectManager::GetInstance()->GroupClear(mUnk121C.get(), 0, a);
        atn::EffectManager::GetInstance()->GroupClear(&mUnk15A0, 0, a);
        atn::EffectManager::GetInstance()->GroupClear(&mUnk15AC, 0, a);
        mUnk12A5_04 = 0;
    }
    atn::EffectManager::GetInstance()->GroupClear(this, 200, 0);
}

void Em201ZanGurgFinal::fn_80267F88() {
    if ((mCtrlMode < 6 || mCtrlMode > 7) && mUnk14B8 != 0) {
        SetControlMode(3);
        fn_80170A20(mUnk14B8, -1.0f, 0);
    }
    fn_80267134();
    if (mCtrlMode != 6 && mUnk14B8 != 0) {
        atn::Vector3 target = mUnk14B8->GetPosition();
        atn::Vector3 direction = target - mPosition;
        if (direction.fn_8000D3A4() < 30.0f) {
            mRotation.y = atn::fn_80011034(direction).y;
            fn_8026AF24();
            mActionMode = 7;
            SetControlMode(9);
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, mUnk484[25], 0.0f, 1, 0, 0.1f, 1);
            mUnk12A7_20 = 1;
            mUnk164C = 300;
        }
    }
}

void Em201ZanGurgFinal::fn_802682C4() {
    SetControlMode(9);
    fn_80267134();
    if (mModel.mMotionSets[0].mMotionNo == mUnk484[26]) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, mUnk484[25], 0.0f, 1, 0, 0.1f, 1);
        }
    } else if (mUnk14C0 == 0) {
        if (mCtrlMode != 6) {
            atn::Vector3 target = mUnk14B8->GetPosition();
            atn::Vector3 direction = target - mPosition;
            if (direction.fn_8000D3A4() > 35.0f) {
                fn_8026AF78();
            }
        }
    } else {
        mUnk164C--;
        if (mUnk164C <= 0) {
            fn_8026AF78();
        }
    }
}

void Em201ZanGurgFinal::fn_802684C0() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8026AF78();
    } else if (mModel.GetMotionFrame(0) >= 61.0f && mModel.GetMotionFrame(0) <= 66.0f) {
        if (mUnk14EC > 0 && mUnk14BC == 43) {
            fn_8026F9BC("rightwepoint");
        }
        const db::Skill* skill = db::GetSkill(0x60E);
        fn_80144710();
        int hitId = mUnk590;
        BattleTask::GetInstance()->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
    }
}

void Em201ZanGurgFinal::fn_8026860C() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8026AF78();
    } else if (mModel.GetMotionFrame(0) >= 5.0f && mModel.GetMotionFrame(0) <= 20.0f) {
        atn::Vector3 position = mModel.GetNodeMatrix("leftwepoint")->GetTranslation();
        if (mUnk14B8 != 0) {
            atn::Vector3 target = mUnk14B8->mModel.GetNodeMatrix("hips")->GetTranslation();
            mUnk1510 = (target - position).GetNormalize();
            mRotation.y = atn::fn_80011034(mUnk1510).y;
        }
    } else if ((float)__fabs(mModel.GetMotionFrame(0) - 50.0f) < FLT_EPSILON) {
        mUnk12CC = 1.0f;
        atn::Vector3 left = mModel.GetNodeMatrix("ef_locater01")->GetTranslation();
        atn::Vector3 right = mModel.GetNodeMatrix("ef_locater02")->GetTranslation();
        if (mUnk14C0 == 1) {
            HomingParam homing;
            homing.mTarget = mUnk14B8;
            homing.mUnk10 = 0.3f * (float)M_PI;
            homing.mUnk1C = atn::crc32("hips");
            BattleTask* battle = BattleTask::GetInstance();
            battle->Throw(this, db::GetSkill(0x617), left, mUnk1510, &homing, 0, 0, 0.0f, 1.0f);
            // The second one follows a magician.
            CharaTask* target = 0;
            for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
                if (player->IsUnkD() && (player->mParam->mUnk11C == 3 || player->mParam->mUnk11C == 4)) {
                    target = player;
                    break;
                }
            }
            homing.mTarget = target != 0 ? target : mUnk14B8;
            homing.mUnk10 = 0.3f * (float)M_PI;
            homing.mUnk1C = atn::crc32("hips");
            battle = BattleTask::GetInstance();
            battle->Throw(this, db::GetSkill(0x617), right, mUnk1510, &homing, 0, 0, 0.0f, 1.0f);
        } else {
            BattleTask* battle = BattleTask::GetInstance();
            battle->Throw(this, db::GetSkill(0x60F), left, mUnk1510, 0, 0, 0, 0.0f, 1.0f);
            battle = BattleTask::GetInstance();
            battle->Throw(this, db::GetSkill(0x60F), right, mUnk1510, 0, 0, 0, 0.0f, 1.0f);
        }
    }
}

void Em201ZanGurgFinal::fn_80268CB4() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8026AF78();
    } else if (mModel.GetMotionFrame(0) >= 28.0f && mModel.GetMotionFrame(0) <= 30.0f) {
        if (mUnk14EC > 0 && mUnk14BC == 29) {
            fn_8026F9BC("rightwepoint");
        }
        const db::Skill* skill = db::GetSkill(0x610);
        fn_80144710();
        int hitId = mUnk590;
        BattleTask::GetInstance()->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
    } else if (mModel.GetMotionFrame(0) >= 44.0f && mModel.GetMotionFrame(0) <= 46.0f) {
        if (mUnk14EC > 0 && mUnk14BC == 45) {
            fn_8026F9BC("rightwepoint");
        }
        const db::Skill* skill = db::GetSkill(0x611);
        fn_80144710();
        int hitId = mUnk590;
        BattleTask::GetInstance()->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
    } else if (mModel.GetMotionFrame(0) >= 70.0f && mModel.GetMotionFrame(0) <= 73.0f) {
        if (mUnk14EC > 0 && mUnk14BC == 72) {
            fn_8026F9BC("rightwepoint");
        }
        const db::Skill* skill = db::GetSkill(0x612);
        fn_80144710();
        int hitId = mUnk590;
        BattleTask::GetInstance()->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
    }
    int fps = Config::instance_->mUnk030;
    float gravity = -98.1f / (fps * fps);
    atn::Vector3 move(0.0f, gravity, 0.29999998f);
    move.fn_80011410(atn::EulerMatrix(mRotation));
    atn::ColliEntry entry;
    atn::Sphere shape = fn_80176548(mPosition);
    lbl_8087EE98->fn_8004D388(&entry, shape.mCenter, move, shape.mRadius, 0x80000000, &mColliCapsule, 0);
    const atn::Vector3& hit = entry.mPosition;
    atn::Vector3 position = hit;
    position -= mUnk5A4;
    position.y -= shape.mRadius;
    mPosition = position;
}

void Em201ZanGurgFinal::fn_80269168() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8026AF78();
    } else if (mModel.GetMotionFrame(0) >= 14.0f && mModel.GetMotionFrame(0) <= 16.0f) {
        if (mUnk14EC > 0 && mUnk14BC == 15) {
            fn_8026F9BC("leftwepoint");
        }
        const db::Skill* skill = db::GetSkill(0x613);
        fn_80144710();
        int hitId = mUnk590;
        BattleTask::GetInstance()->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
    }
}

void Em201ZanGurgFinal::fn_802692B4() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8026AF78();
    } else if (mUnk14C4 == 0 && mModel.GetMotionFrame(0) >= 34.0f) {
        mUnk14C4++;
        const db::Skill* skill = db::GetSkill(0x61D);
        BattleTask* battle = BattleTask::GetInstance();
        battle->Explode(this, skill, battle->GetHitId(), mPosition, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        atn::static_vector<CharaTask*, 32> targets;
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if (player->IsUnkD() && !player->IsUnkJ() && !fn_8016F3D0(player, 1) && player->mAIData.mUnkC0 != 0) {
                targets.push_back(player);
            }
        }
        int num = MAX(7, targets.size());
        int hitId = BattleTask::GetInstance()->GetHitId();
        for (int i = 0; i < num; i++) {
            atn::Vector3 direction = fn_8014052C() * atn::RotMatrix('y', i * (2.0f * (float)M_PI / num));
            direction.y += 0.4f;
            if (targets.size() != 0) {
                HomingParam homing;
                homing.mTarget = targets[i % targets.size()];
                homing.mUnk10 = 1.25663708f;
                homing.mUnk18 = 0.0f;
                homing.mHitId = hitId;
                battle = BattleTask::GetInstance();
                battle->Throw(this, db::GetSkill(skill->mUnk6C), fn_801781B0(), direction, &homing, 0x2006, 0,
                              0.0f, 1.0f);
            }
        }
    }
}

void Em201ZanGurgFinal::fn_802696F8() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8026AF78();
    } else if ((float)__fabs(mModel.GetMotionFrame(0) - 24.0f) < FLT_EPSILON) {
        mUnk150C = 0;
        float nearest = 1.0e16f;
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            if (player->IsUnkD() && !player->fn_80155D70()) {
                atn::Vector3 direction = player->mPosition - mPosition;
                if (direction.fn_801A03E8(fn_8014052C()) >= (float)cos((float)M_PI / 4)) {
                    float distance = direction.GetSquareLength();
                    if (distance < 1600.0f) {
                        if (player == mUnk14B8) {
                            mUnk150C = player;
                            break;
                        }
                        if (distance < nearest) {
                            mUnk150C = player;
                            nearest = distance;
                        }
                    }
                }
            }
        }
        if (mUnk150C != 0) {
            atn::Vector3 position = mPosition + fn_8014052C() * 20.0f;
            atn::Vector3 direction = -fn_8014052C();
            fn_8015D2A0(mUnk150C, position, direction);
        } else {
            mUnk1508 = 0;
        }
    } else if (mModel.GetMotionFrame(0) >= 31.0f && mModel.GetMotionFrame(0) <= 32.0f) {
        if (mUnk1508 == 0) {
            fn_8026AF78();
        }
    } else if (mModel.GetMotionFrame(0) >= 70.0f && mModel.GetMotionFrame(0) < 95.0f) {
        mRotation.y += 0.125663713f;
    }
    if ((float)__fabs(mModel.GetMotionFrame(0) - 103.0f) < FLT_EPSILON) {
        if (mUnk14EC > 0) {
            fn_8026F9BC("leftwepoint");
        }
        DamageResult result;
        fn_8003EA3C(&result, db::GetSkill(0x61E), this, mUnk150C, 0, &lbl_807C6B90, 0, 0);
        if (mUnk150C->IsUnkI()) {
            mUnk150C->SetDead();
        }
        atn::Vector3 position = mUnk150C->fn_80148B0C(0)->mPosition;
        position += atn::Vector3(0.0f, 15.0f, 0.0f);
        BattleTask::GetInstance()->fn_80108C10(result, position, this, mUnk150C, 0, 0);
    }
}

void Em201ZanGurgFinal::fn_80269CBC() {
    if ((float)__fabs(mModel.GetMotionFrame(0) - 70.0f) < FLT_EPSILON) {
        mModel.mUnk34C = 1;
        mModel.mMotionSets[0].mUnk20 = 1.0f;
        mModel.SetMotion(0, 325, 1.0f, 0, 0, 0.1f, 1);
        mModel.SetMotionSpeed(0, 1.0f);
        mModel.SetMotionFrame(0, 70.0f);
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8026AF78();
    } else if ((float)__fabs(mModel.GetMotionFrame(0) - 24.0f) < FLT_EPSILON) {
        PlayerTask* player = PlayerManager::instance_->GetHead();
        if (player->fn_8017A450() < 5) {
            atn::Vector3 position = mPosition + fn_8014052C() * 20.0f;
            atn::Vector3 direction = -fn_8014052C();
            player->fn_8015D5B0(position, direction);
        } else {
            fn_8015CF98(player, mPosition);
            mUnk1508 = 0;
        }
    } else if (mModel.GetMotionFrame(0) >= 31.0f && mModel.GetMotionFrame(0) <= 32.0f) {
        if (mUnk1508 == 0) {
            fn_8026AF78();
        }
    }
    if (mModel.GetMotionFrame(0) >= 70.0f && mModel.GetMotionFrame(0) <= 95.0f) {
        mRotation.y += 0.125663713f;
    }
}

void Em201ZanGurgFinal::fn_8026A010() {
    float speed = 0.0f;
    if (mUnk14C4 == 0) {
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk14C4 = 1;
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 331, 0.0f, 0, 0, 0.1f, 1);
        }
    } else if (mUnk14C4 == 1) {
        speed = 1.63157892f;
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            mUnk14C4 = 2;
            mModel.mUnk34C = 1;
            mModel.mMotionSets[0].mUnk20 = 1.0f;
            mModel.SetMotionSpeed(0, 1.0f);
            mModel.SetMotion(0, 332, 0.0f, 0, 0, 0.1f, 1);
        }
        const db::Skill* skill = db::GetSkill(0x615);
        fn_80144710();
        int hitId = mUnk590;
        BattleTask::GetInstance()->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
    } else if (mUnk14C4 == 2) {
        speed = 0.966666639f;
        if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
            fn_8026AF78();
        } else if (mModel.GetMotionFrame(0) <= 15.0f) {
            const db::Skill* skill = db::GetSkill(0x615);
            fn_80144710();
            int hitId = mUnk590;
            BattleTask::GetInstance()->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
        }
    }
    atn::Vector3 move = mUnk1530 * speed;
    int fps = Config::instance_->mUnk030;
    move.y += -98.1f / (fps * fps);
    atn::ColliEntry entry;
    atn::Sphere shape = fn_80176548(mPosition);
    lbl_8087EE98->fn_8004D388(&entry, shape.mCenter, move, shape.mRadius, 0x80000000, &mColliCapsule, 0);
    const atn::Vector3& hit = entry.mPosition;
    atn::Vector3 position = hit;
    position -= mUnk5A4;
    position.y -= shape.mRadius;
    mPosition = position;
}

void Em201ZanGurgFinal::fn_8026A34C() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8026AF78();
        mUnk14EC = 900;
    } else if ((float)__fabs(mModel.GetMotionFrame(0) - 80.0f) < FLT_EPSILON) {
        atn::EffectManager::GetInstance()->fn_800F7FA8((const atn::Task*)&mUnk15AC, 0);
        atn::EffectManager::GetInstance()->fn_8026607C(mUnk15AC, &mModel, 1);
    } else if ((float)__fabs(mModel.GetMotionFrame(0) - 60.0f) < FLT_EPSILON) {
        GameTask::GetInstance()->SetShake(35, 0.3f, 0.3f);
        fn_8059C330(SkillEffectManager::instance_, 0);
    }
}

void Em201ZanGurgFinal::fn_8026A4FC() {
    if (mUnk14BC > 10) {
        fn_8026AF24();
        mActionMode = 18;
        SetControlMode(3);
        mPosition = mUnk151C;
        mRotation.y = mUnk1528;
        atn::SE::Play("SE_SP014_001", mPosition, 1.0f, 0, -1);
    }
}

void Em201ZanGurgFinal::fn_8026A5BC() {
    if (mUnk14BC > 10) {
        switch (mUnk152C) {
        case 8:
            fn_8026B008();
            break;
        case 9:
            fn_8026B118();
            break;
        case 10:
            fn_8026B430();
            break;
        case 11:
            fn_8026B748();
            break;
        case 12:
            fn_8026B9F0();
            break;
        case 13:
            fn_8026BB08();
            break;
        case 14:
            fn_8026BE2C();
            break;
        case 15:
            fn_8026C150();
            break;
        case 16:
            fn_8026C2C0();
            break;
        case 23:
            fn_8026CC28();
            break;
        case 24:
            fn_8026CDB4();
            break;
        case 25:
            fn_8026D058();
            break;
        default:
            fn_8026AF78();
            break;
        }
    }
}

void Em201ZanGurgFinal::fn_8026A628() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8026AF78();
    } else if (mModel.GetMotionFrame(0) >= 19.0f && mModel.GetMotionFrame(0) <= 21.0f) {
        if (mUnk14EC > 0 && mUnk14BC == 20) {
            fn_8026F9BC("rightwepoint");
        }
        const db::Skill* skill = db::GetSkill(0x61C);
        fn_80144710();
        int hitId = mUnk590;
        BattleTask::GetInstance()->Attack(0, 0, this, skill, hitId, 0.0f, 30, -1);
    }
}

void Em201ZanGurgFinal::fn_8026A774() {
    SetControlMode(9);
    fn_80267134();
}

void Em201ZanGurgFinal::fn_8026A7AC() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk12A4_02 = 1;
        mColliCapsule.ClearFlags(1);
        GameTask::GetInstance()->SetLocalFlag(230, 1);
    }
}

void Em201ZanGurgFinal::fn_8026A828() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8026AF78();
    }
}

void Em201ZanGurgFinal::fn_8026A8E4() {
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8026AF78();
    }
}

void Em201ZanGurgFinal::fn_8026A9A0() {
    if (mUnk1630 == 0) {
        mRotation.y = atn::fn_80011034(mUnk14B8->GetPosition() - mPosition).y;
        if (mModel.GetMotionFrame(0) > 67.0f) {
            fn_8026D0F8(0);
        }
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        mUnk1648 = !mUnk1648;
        fn_8026AF78();
    }
}

void Em201ZanGurgFinal::fn_8026AC8C() {
    if (mUnk14C4 == 0 && mModel.GetMotionFrame(0) > 35.0f) {
        mUnk14C4 = 1;
        atn::Vector3 position;
        float rotationY;
        fn_8026F38C(0, position, rotationY);
        mPosition = position;
        mRotation.y = rotationY;
    }
    if (mUnk14C4 == 1 && mModel.GetMotionFrame(0) > 54.0f) {
        mUnk14C4 = 2;
        atn::Vector3 position = mPosition + fn_8014052C() * 20.0f;
        atn::EffectManager::GetInstance()->fn_800F7FA8(0, 0);
        atn::EffectManager::GetInstance()->PlayEfp(mUnk160C, position, lbl_807C7030, 3.0f);
        const db::Skill* skill = db::GetSkill(0x619);
        BattleTask* battle = BattleTask::GetInstance();
        battle->Explode(this, skill, battle->GetHitId(), position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
        atn::SE::Play("SE_MB099_003", position, 1.0f, 0, -1);
    }
    if (mModel.GetMotionFrame(0) >= mModel.GetMotionEndFrame(0)) {
        fn_8026AF78();
    }
}

void Em201ZanGurgFinal::fn_8026AF24() {
    mUnk14BC = 0;
    mUnk590 = BattleTask::GetInstance()->GetHitId();
    mUnk14C4 = 0;
    mUnk12A7_20 = 0;
}

void Em201ZanGurgFinal::fn_8026AF78() {
    fn_8026AF24();
    mActionMode = 6;
    SetControlMode(3);
    atn::EffectManager::GetInstance()->GroupClear(this, 100, 0);
    atn::EffectManager::GetInstance()->GroupClear(this, 101, 1);
}

void Em201ZanGurgFinal::fn_8026B008() {
    fn_8026AF24();
    mActionMode = 8;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.5f);
    mModel.SetMotion(0, 342, 0.0f, 0, 0, 0.1f, 1);
    atn::EffectManager::GetInstance()->fn_800F7FA8(this, 101);
    atn::EffectManager::GetInstance()->fn_8026607C(mUnk1594, &mModel, 1);
}

void Em201ZanGurgFinal::fn_8026B118() {
    fn_8026AF24();
    mActionMode = 9;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 319, 0.0f, 0, 0, 0.1f, 1);
    mRotation.y = atn::fn_80011034(mUnk14B8->GetPosition() - mPosition).y;
    atn::EffectManager::GetInstance()->fn_800F7FA8(this, 100);
    atn::EffectManager::GetInstance()->fn_8026607C(mUnk15B8, &mModel, 1);
}

void Em201ZanGurgFinal::fn_8026B430() {
    fn_8026AF24();
    mActionMode = 10;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 320, 0.0f, 0, 0, 0.1f, 1);
    mRotation.y = atn::fn_80011034(mUnk14B8->GetPosition() - mPosition).y;
    atn::EffectManager::GetInstance()->fn_800F7FA8(this, 101);
    atn::EffectManager::GetInstance()->fn_8026607C(mUnk1594, &mModel, 1);
}

void Em201ZanGurgFinal::fn_8026B748() {
    fn_8026AF24();
    mActionMode = 11;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 321, 0.0f, 0, 0, 0.1f, 1);
    mRotation.y = atn::fn_80011034(mUnk14B8->GetPosition() - mPosition).y;
}

void Em201ZanGurgFinal::fn_8026B9F0() {
    fn_8026AF24();
    mActionMode = 12;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 322, 0.0f, 0, 0, 0.1f, 1);
    atn::EffectManager::GetInstance()->fn_800F7FA8(0, 0);
    atn::EffectManager::GetInstance()->fn_8026607C(mUnk1618, &mModel, 1);
    mUnk1688 = 0;
}

void Em201ZanGurgFinal::fn_8026BB08() {
    fn_8026AF24();
    mActionMode = 13;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 325, 0.0f, 0, 0, 0.1f, 1);
    mRotation.y = atn::fn_80011034(mUnk14B8->GetPosition() - mPosition).y;
    mUnk1508 = 1;
    atn::EffectManager::GetInstance()->fn_800F7FA8(this, 101);
    atn::EffectManager::GetInstance()->fn_8026607C(mUnk1594, &mModel, 1);
}

void Em201ZanGurgFinal::fn_8026BE2C() {
    fn_8026AF24();
    mActionMode = 14;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 326, 0.0f, 0, 0, 0.1f, 1);
    mRotation.y = atn::fn_80011034(mUnk14B8->GetPosition() - mPosition).y;
    mUnk1508 = 1;
    atn::EffectManager::GetInstance()->fn_800F7FA8(this, 101);
    atn::EffectManager::GetInstance()->fn_8026607C(mUnk1594, &mModel, 1);
}

void Em201ZanGurgFinal::fn_8026C150() {
    fn_8026AF24();
    mActionMode = 15;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 330, 0.0f, 0, 0, 0.1f, 1);
    mUnk1530 = mUnk14B8->GetPosition() - mPosition;
    mUnk1540 = mUnk1530.fn_8000D3A4();
    mUnk1530.fn_800F7FF0();
    mUnk153C = 0.0f;
    atn::EffectManager::GetInstance()->fn_800F7FA8(this, 101);
    atn::EffectManager::GetInstance()->fn_8026607C(mUnk1594, &mModel, 1);
}

void Em201ZanGurgFinal::fn_8026C2C0() {
    fn_8026AF24();
    mActionMode = 16;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 323, 0.0f, 0, 0, 0.1f, 1);
    atn::EffectManager::GetInstance()->GroupClear(&mUnk15A0, 0, 0);
    atn::EffectManager::GetInstance()->fn_800F7FA8(this, 100);
    atn::EffectManager::GetInstance()->fn_8026607C(mUnk1570, &mModel, 1);
}

void Em201ZanGurgFinal::fn_8026C3E0(int place, int nextAction) {
    fn_8026AF24();
    mActionMode = 17;
    SetControlMode(3);
    mUnk152C = nextAction;
    fn_8026F38C(place, mUnk151C, mUnk1528);
    atn::EffectManager::GetInstance()->fn_800F7FA8(this, 101);
    atn::EffectManager::GetInstance()->fn_8026607C(mUnk1564, &mModel, 1);
}

void Em201ZanGurgFinal::fn_8026C4E8(CharaTask* attacker) {
    fn_8026AF24();
    mActionMode = 19;
    SetControlMode(6);
    mUnk560 = 10;
    mRotation.y = atn::fn_80011034(attacker->mPosition - mPosition).y;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 466, 0.0f, 0, 0, 0.1f, 1);
}

void Em201ZanGurgFinal::fn_8026C7A4() {
    fn_8026AF24();
    mActionMode = 20;
    SetControlMode(9);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 1, 0.0f, 1, 0, 0.1f, 1);
}

void Em201ZanGurgFinal::fn_8026C844(atn::Vector3 direction) {
    ClearConditionEffect();
    fn_80178A6C();
    fn_8015495C(0, 1, 1, 1);
    fn_8016DA4C();
    mActionMode = 21;
    SetControlMode(6);
    mUnk560 = 0x8E;
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 369, 0.0f, 0, 0, 0.05f, 1);
    atn::Vector3 normal = direction.GetNormalize();
    atn::Vector3 move = direction;
    move.y *= 0.3f;
    mUnk6B8 = move;
    mUnk1558 = atn::fn_80011034(-normal);
}

void Em201ZanGurgFinal::fn_8026CB50() {
    fn_8026AF24();
    mActionMode = 22;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 51, 0.0f, 0, 0, 0.1f, 1);
    fn_8026D0F8(1);
    mUnk1644 = 1;
    atn::EffectManager::GetInstance()->GroupClear(this, 100, 0);
    atn::EffectManager::GetInstance()->GroupClear(this, 101, 1);
}

void Em201ZanGurgFinal::fn_8026CC28() {
    if (mUnk1660 != 2) {
        fn_8026AF78();
        return;
    }
    fn_8026AF24();
    mActionMode = 23;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 323, 1.0f, 0, 0, 0.1f, 1);
    mModel.SetMotionFrame(0, mModel.GetMotionEndFrame(0) - 30.0f);
    mUnk1630 = 0;
    for (int i = 0; i < 4; i++) {
        mModel.fn_8009373C(sSwordNodes[i], 1);
    }
    if (mUnk162C != 0 && GameTask::GetInstance()->GetLocalFlag(238) == 0) {
        GameTask::GetInstance()->SetLocalFlag(238, 1);
    }
}

void Em201ZanGurgFinal::fn_8026CDB4() {
    fn_8026AF24();
    mActionMode = 24;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 358, 1.0f, 0, 0, 0.1f, 1);
    mRotation.y = atn::fn_80011034(mUnk14B8->GetPosition() - mPosition).y;
}

void Em201ZanGurgFinal::fn_8026D058() {
    fn_8026AF24();
    mActionMode = 25;
    SetControlMode(3);
    mModel.mUnk34C = 1;
    mModel.mMotionSets[0].mUnk20 = 1.0f;
    mModel.SetMotionSpeed(0, 1.0f);
    mModel.SetMotion(0, 357, 0.0f, 0, 0, 0.1f, 1);
}

void Em201ZanGurgFinal::fn_8026D0F8(int state) {
    mUnk1630 = 1;
    for (int i = 0; i < 4; i++) {
        mModel.fn_8009373C(sSwordNodes[i], 0);
    }
    int prevState = mUnk1660;
    mUnk1660 = state;
    switch (mUnk1660) {
    case 0: {
        mUnk1624->mParentMtx = 0;
        const atn::Matrix3x4* hand = mModel.GetNodeMatrix("rightwepoint");
        Arms* arms = mUnk1624;
        arms->mModel.mUnk008.mMtx = *hand;
        arms->mModel.mUnk054 = GetMaxScale(*hand);
        mUnk1668 = 0.0f;
        mUnk166C = mUnk1624->fn_8026615C()->fn_80266154().GetTranslation();
        atn::Vector3 direction = mUnk14B8->GetPosition() - mUnk166C;
        direction.y = 0.0f;
        direction.fn_800F7FF0();
        mUnk1678 = mUnk14B8->GetPosition() + direction * 3.0f;
        atn::Vector3 start = mUnk1678;
        start.y += 10.0f;
        atn::Vector3 end = start;
        end.y -= 30.0f;
        atn::ColliEntry entry;
        if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
            mUnk1678 = entry.mUnk04;
        }
        mUnk1678.y = mPosition.y;
        mUnk1678.y += 3.0f;
        mUnk1684 = BattleTask::GetInstance()->GetHitId();
        break;
    }
    case 1: {
        PlayerTask* player = PlayerManager::instance_->GetHead();
        mUnk1624->mParentMtx = 0;
        if (prevState == 3) {
            const atn::Matrix3x4* hand = player->GetModel()->GetNodeMatrix("rightwepoint");
            Arms* arms = mUnk1624;
            arms->mModel.mUnk008.mMtx = *hand;
            arms->mModel.mUnk054 = GetMaxScale(*hand);
        } else {
            const atn::Matrix3x4* hand = mModel.GetNodeMatrix("rightwepoint");
            Arms* arms = mUnk1624;
            arms->mModel.mUnk008.mMtx = *hand;
            arms->mModel.mUnk054 = GetMaxScale(*hand);
        }
        mUnk1668 = 0.0f;
        mUnk166C = mUnk1624->fn_8026615C()->fn_80266154().GetTranslation();
        atn::Matrix3x4 matrix = mUnk1624->fn_8026615C()->fn_80266154();
        matrix.fn_8010F668();
        atn::Vector3 axis(0.0f, 0.0f, 1.0f);
        axis.fn_80011410(matrix);
        mUnk1664 = atn::fn_80011034(axis).x - 2.98451304f;
        atn::ColliEntry entry;
        atn::Vector3 start = prevState == 3 ? player->mPosition : mPosition;
        start.y += 10.0f;
        atn::Vector3 end = start;
        atn::Vector3 direction = prevState == 3 ? player->fn_8014052C() : fn_8014052C();
        atn::Vector3 side = (Cross(direction, atn::Vector3(0.0f, 1.0f, 0.0f)) - direction).GetNormalize();
        end += side * 40.0f;
        mUnk1678 = end;
        if (lbl_8087EE98->fn_8004ED34(&entry, start, end, 0x80000000, 0, 0)) {
            mUnk1678 = entry.mUnk04 - side * 5.0f;
        }
        mUnk1678.y = mPosition.y;
        mUnk1678.y += 11.0f;
        break;
    }
    }
}

void Em201ZanGurgFinal::fn_8026DB8C() {
    switch (mUnk1660) {
    case 0: {
        atn::Vector3 difference = mUnk1678 - mUnk166C;
        float step = MIN(1.0f, 15.0f / difference.fn_8000D3A4());
        bool check = false;
        bool landed = mUnk1668 >= 1.0f;
        if (landed) {
            step = 0.1f;
        }
        if (!landed) {
            check = true;
        }
        float prevRate = mUnk1668;
        atn::Vector3 prevPosition = atn::Lerp(mUnk166C, mUnk1678, MIN(1.0f, mUnk1668));
        mUnk1668 += step * atn::RenderConfig::instance_->mFrameStep;
        atn::Vector3 position = atn::Lerp(mUnk166C, mUnk1678, MIN(1.0f, mUnk1668));
        if (mUnk1668 >= 1.0f) {
            if (prevRate < 1.0f) {
                atn::SE::Play("SE_SP015_001", position, 1.0f, 0, -1);
            }
            if (mUnk1668 >= 2.0f) {
                mUnk1660 = 2;
                mUnk1668 = 2.0f;
                int hitId = BattleTask::GetInstance()->GetHitId();
                const db::Skill* skill = db::GetSkill(0x61A);
                atn::EffectManager::GetInstance()->fn_800F7FA8(this, 1000);
                atn::EffectManager::GetInstance()->PlayEfp(mUnk157C, mUnk1678, mRotation, 1.0f);
                BattleTask::GetInstance()->Explode(this, skill, hitId, mUnk1678, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
                atn::SE::Play("SE_SP016_002", position, 1.0f, 0, -1);
            }
        }
        atn::Vector3 swordPosition = atn::Lerp(mUnk166C, mUnk1678, MIN(1.0f, mUnk1668));
        atn::Vector3 rotation = atn::fn_80011034(difference);
        rotation.x = -rotation.x - (float)M_PI / 2;
        rotation.y += (float)M_PI;
        rotation.x = atn::NormalizeAngle(rotation.x);
        rotation.y = atn::NormalizeAngle(rotation.y);
        rotation.z = atn::NormalizeAngle(rotation.z);
        if (mUnk1668 >= 0.8f) {
            rotation.x += atn::NormalizeAngle(-2.98451304f - rotation.x) * MIN(1.0f, 3.5f * (mUnk1668 - 0.8f));
            swordPosition.y += (8.0f + mUnk1678.y - swordPosition.y) * MIN(1.0f, 3.5f * (mUnk1668 - 0.8f));
        }
        atn::Matrix3x4 matrix;
        PSMTXTrans(matrix.m, swordPosition.x, swordPosition.y, swordPosition.z);
        matrix = matrix * atn::EulerMatrixYXZ(rotation);
        Arms* arms = mUnk1624;
        arms->mModel.mUnk008.mMtx = matrix;
        arms->mModel.mUnk054 = GetMaxScale(matrix);
        if (check) {
            atn::ColliEntry entry;
            if (lbl_8087EE98->fn_8004ED34(&entry, prevPosition, position, 2, &mColliCapsule, 0) &&
                entry.mOwner != 0 && (entry.mOwner->GetFlags() & 2) == 2) {
                atn::Vector3 hitPosition = entry.mUnk04;
                CharaTask* chara = (CharaTask*)entry.mOwner->GetOwner();
                const db::Skill* skill = db::GetSkill(0x61B);
                atn::Vector3 direction = difference;
                direction.y = 0.0f;
                direction.fn_800F7FF0();
                int guard = chara->GetMagicGuardType(this, skill, hitPosition, direction);
                if (db::GetPlayerTypeFromCharaId(chara->mCharaId) == 3 && chara->IsUnkD() &&
                    chara->mAIData.mUnkC0 != 0 && rand() % 3 == 0) {
                    guard = 2;
                }
                if (guard != 0) {
                    float power = fn_8010B250(BattleTask::GetInstance(), skill->mUnk3C - chara->mStatus.mUnkE8.mUnk34, 0);
                    atn::Vector3 move = direction * power * 4.0f;
                    fn_8015D8C0(chara, &move, this, 0.1f);
                    atn::SE::Play("SE_BTCOM_015", hitPosition, 2.0f, 0, -1);
                    mUnk1660 = 1;
                    mUnk1644 = 1;
                    mUnk1668 = 0.0f;
                    mUnk166C = mUnk1624->fn_8026615C()->fn_80266154().GetTranslation();
                    atn::Matrix3x4 swordMatrix = mUnk1624->mModel.mUnk008.mMtx;
                    swordMatrix.fn_8010F668();
                    atn::Vector3 axis(0.0f, 0.0f, 1.0f);
                    axis.fn_80011410(swordMatrix);
                    mUnk1664 = atn::fn_80011034(axis).x - 2.98451304f;
                    atn::ColliEntry wall;
                    atn::Vector3 start = chara->mPosition;
                    start.y += 10.0f;
                    atn::Vector3 end = start;
                    atn::Vector3 charaDirection = chara->fn_8014052C();
                    atn::Vector3 cross = Cross(charaDirection, atn::Vector3(0.0f, 1.0f, 0.0f));
                    atn::Vector3 side;
                    side = cross - charaDirection;
                    side.fn_800F7FF0();
                    end += side * 20.0f;
                    mUnk1678 = end;
                    if (lbl_8087EE98->fn_8004ED34(&wall, start, end, 0x80000000, 0, 0)) {
                        mUnk1678 = wall.mUnk04 - side * 5.0f;
                    }
                    mUnk1678.y = mPosition.y;
                    mUnk1678.y += 11.0f;
                } else {
                    float damage = fn_8010B250(BattleTask::GetInstance(), skill->mUnk3C, 0);
                    atn::Vector3 hitDirection = difference.GetNormalize();
                    fn_800FDB20(BattleTask::GetInstance(), this, chara, 0, skill, mUnk1684, &hitPosition, &hitDirection,
                                damage, 0);
                    BattleTask::GetInstance()->fn_80101434(hitPosition, rotation, 0, 0);
                    atn::SE::Play("SE_BTCOM_006", hitPosition, 1.0f, 0, -1);
                }
            }
        }
        break;
    }
    case 1: {
        mUnk1668 += 0.03f * atn::RenderConfig::instance_->mFrameStep;
        if (mUnk1668 >= 1.0f) {
            atn::SE::Play("SE_SP015_001", mUnk1678, 1.0f, 0, -1);
            mUnk1660 = 2;
            mUnk1668 = 1.0f;
        }
        atn::Vector3 position = atn::Lerp(mUnk166C, mUnk1678, MIN(1.0f, mUnk1668));
        float x = -(2.0f * mUnk1668 - 1.0f);
        position.y += atn::Lerp(0.0f, 50.0f, -(x * x - 1.0f));
        float speed = mUnk1668 > 0.95f ? 1.88495576f : 1.25663708f;
        if (mUnk1668 > 0.9f) {
            if ((float)__fabs(mUnk1664) > 0.01f) {
                if (mUnk1664 < 0.0f && mUnk1664 > -speed) {
                    mUnk1664 = 0.0f;
                } else {
                    mUnk1664 += speed;
                }
            }
        } else {
            mUnk1664 += speed;
        }
        mUnk1664 = atn::NormalizeAngle(mUnk1664);
        atn::Matrix3x4 matrix;
        PSMTXTrans(matrix.m, position.x, position.y, position.z);
        matrix = matrix * atn::RotMatrix('x', 2.98451304f + mUnk1664);
        Arms* arms = mUnk1624;
        arms->mModel.mUnk008.mMtx = matrix;
        arms->mModel.mUnk054 = GetMaxScale(matrix);
        break;
    }
    case 2: {
        PlayerTask* player = PlayerManager::instance_->GetHead();
        atn::Vector3 difference = mUnk1624->mModel.mUnk008.mMtx.GetTranslation() - player->mPosition;
        if (difference.fn_801C3910() < 20.0f && player->fn_8016DDB0(0)) {
            if (GameUI::instance_ != 0) {
                GameUI::Unk764 help(6, 14);
                help.mUnk18 = 1;
                GameUI::instance_->mUnk764 = help;
            }
            if (fn_801231D0(&Config::instance_->mUnk48C, 2)) {
                if (GameTask::GetInstance()->GetLocalFlag(241) == 0) {
                    GameTask::GetInstance()->SetLocalFlag(241, 1);
                }
                mUnk1660 = 3;
                PlayerTask* leader = PlayerManager::instance_->GetHead();
                const ArmsParam* param = mUnk1624->mParam;
                fn_8044D104(Inventory::instance_, param->mCategory, param->mNumber, 0, leader->mCharaId);
                Arms* arms = leader->mArms[0];
                arms->fn_80044E0C(1);
                leader->mArms[0] = mUnk1624;
                fn_8014EF48(leader);
                if (leader->mUnk648 == arms) {
                    leader->ChangeArms(0, 0, 0);
                }
                if (mUnk1624 == mUnk1628) {
                    if (mUnk162C == 0) {
                        Inventory::instance_->fn_804438E0(0x18875);
                    }
                    mUnk162C = 1;
                }
                mUnk1624 = arms;
                player->fn_80161570(492, 0, 0, -1.0f, -1.0f);
                atn::SE::Play("SE_BTCOM_102", player->mPosition, 1.0f, 0, -1);
                if (GameUI::instance_ != 0) {
                    fn_803E3384(GameUI::instance_);
                }
                if (mUnk163C == 0) {
                    GameTask::GetInstance()->SetGlobalFlag(918, 1, 0);
                }
            }
        }
        if (GameTask::GetInstance()->GetLocalFlag(237) == 0) {
            GameTask::GetInstance()->SetLocalFlag(237, 1);
        }
        break;
    }
    case 3: {
        if (mUnk163C == 0) {
            GameTask::GetInstance()->SetGlobalFlag(918, 1, 0);
        }
        PlayerTask* player = PlayerManager::instance_->GetHead();
        if (player->mCtrlMode == 6 && (player->mUnk560 == 0x17 || player->mUnk560 == 0x63)) {
            const ArmsParam* param = mUnk1624->mParam;
            fn_8044D104(Inventory::instance_, param->mCategory, param->mNumber, 0, player->mCharaId);
            Arms* arms = player->mArms[0];
            arms->fn_80044E0C(1);
            player->mArms[0] = mUnk1624;
            fn_8014EF48(player);
            if (player->mUnk648 == arms) {
                player->ChangeArms(0, 0, 0);
            }
            if (mUnk1624 == mUnk1628) {
                if (mUnk162C == 0) {
                    Inventory::instance_->fn_804438E0(0x18875);
                }
                mUnk162C = 1;
            }
            mUnk1624 = arms;
            fn_8026D0F8(1);
            GameTask::GetInstance()->SetGlobalFlag(918, 0, 0);
            mUnk1644 = 0;
        }
        break;
    }
    }
    mUnk1624->mModel.fn_800902C0(0, atn::ModelBase::NodeCallback());
}

void Em201ZanGurgFinal::fn_8026F38C(int place, atn::Vector3& position, float& rotationY) {
    if (mUnk14B8 != 0) {
        atn::Vector3 direction = mUnk14B8->GetPosition() - mUnk14F4;
        direction.y = 0.0f;
        if (direction.fn_8000D3A4() > 0.0001f) {
            direction.fn_800F7FF0();
        } else {
            direction = atn::Vector3(0.0f, 0.0f, 1.0f);
        }
        switch (place) {
        case 0:
            position = mUnk14B8->GetPosition() + -direction * 25.0f;
            position.y += 10.0f;
            break;
        case 1:
            position = mUnk14B8->GetPosition() + direction * 25.0f;
            position.y += 10.0f;
            break;
        case 2:
            position = mUnk14F4;
            position.y += 10.0f;
            break;
        case 4:
            position = mUnk14B8->GetPosition() + -direction * 50.0f;
            position.y += 10.0f;
            break;
        case 5:
            position = mUnk14B8->GetPosition() + -direction * 20.0f;
            position.y += 10.0f;
            break;
        case 6:
            position = mUnk1624->fn_8026615C()->fn_80266154().GetTranslation();
            position.y += 10.0f;
            break;
        }
        atn::ColliEntry entry;
        atn::Vector3 end = atn::Vector3(0.0f, -100.0f, 0.0f) + position;
        if (lbl_8087EE98->fn_8004ED34(&entry, position, end, 0x80000000, &mColliCapsule, 0)) {
            position = entry.mPosition;
        }
        rotationY = atn::fn_80011034(mUnk14B8->GetPosition() - position).y;
    }
}

void Em201ZanGurgFinal::fn_8026F9BC(const char* nodeName) {
    atn::Vector3 offset(0.0f, 0.0f, 20.0f);
    offset.fn_80011410(atn::RotMatrix('y', mRotation.y));
    atn::Vector3 position = mPosition + offset;
    atn::ColliEntry entry;
    atn::Vector3 end = atn::Vector3(0.0f, -100.0f, 0.0f) + position;
    if (lbl_8087EE98->fn_8004ED34(&entry, position, end, 0x80000000, &mColliCapsule, 0)) {
        position = entry.mPosition;
    }
    int hitId = BattleTask::GetInstance()->GetHitId();
    const db::Skill* skill = db::GetSkill(0x616);
    atn::EffectManager::GetInstance()->fn_800F7FA8(this, 1000);
    atn::EffectManager::GetInstance()->PlayEfp(mUnk157C, position, mRotation, 1.0f);
    BattleTask::GetInstance()->Explode(this, skill, hitId, position, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
    atn::SE::Play("SE_SP016_002", position, 1.0f, 0, -1);
    mUnk14F0 = 10;
}

int Em201ZanGurgFinal::GetMagicGuardType(CharaTask* attacker, const db::Skill* skill, const atn::Vector3& a,
                                         const atn::Vector3& b) const {
    return mUnk1634 != 0 ? 0 : 3;
}

bool Em201ZanGurgFinal::vfunc55() {
    if (mActionMode == 24 && mModel.GetMotionFrame(0) > 45.0f && mModel.GetMotionFrame(0) < 67.0f) {
        return true;
    }
    return false;
}
