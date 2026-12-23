#include "BattleCharaTask.h"

#include "AIManager.h"
#include "Arms.h"
#include "BattleResult.h"
#include "BattleTask.h"
#include "CharaTaskUnk680.h"
#include "Config.h"
#include "CrossbowMenuTask.h"
#include "GameTask.h"
#include "EnemyManager.h"
#include "EnemyTask.h"
#include "EquipItemData.h"
#include "Event/Manager.h"
#include "EventHookList.h"
#include "GameScene.h"
#include "GameUI.h"
#include "GameVoice.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "HomingBullet.h"
#include "Inventory.h"
#include "MP/Manager2.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "PopupTask.h"
#include "SetConfig.h"
#include "SkillEffectManager.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/MatrixUtil.h"
#include "atn/Pad.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "chr/ControlAttack.h"
#include "chr/ControlAttractHateCharge.h"
#include "chr/ControlBase.h"
#include "chr/ControlCharge.h"
#include "db/CharaParam.h"
#include "db/Database.h"
#include "db/Growth.h"
#include "db/Item.h"
#include "db/Skill.h"
#include "gmk/Item.h"
#include "gmk/ScriptParam.h"
#include "macros.h"


#include <boost/tokenizer.hpp>
#include <math.h>
#include <stdlib.h>
#include <wchar.h>

struct SkillOption;

extern PopupTask* lbl_8087F8A8;  // the instance (0x8054A6EC)

// Functions without a declaration in the shared headers; the names are unknown.
extern "C" {
extern BattleResult* lbl_8087F040;
extern const SkillOption lbl_807C6B90;  // default options
void fn_80122330(ConfigKeyInput* input, int a);
int fn_801237F0(ConfigKeyInput* input, int button);
int fn_80124B60(ConfigKeyInput* input);  // is a menu of the player open
void fn_8037EF30(GameCamera* camera, int a, int b, float c);
int fn_8003EA3C(DamageResult* result, const db::Skill* skill, CharaTask* attacker, CharaTask* target,
                unsigned int flags, const SkillOption* option, int, int);
int fn_8011E81C(CharaFaceControl* face, int motionNo, float a, int b, float c, int d, int e);
int fn_8003F1E4(DamageResult* result, const db::Item* item, CharaTask* user, CharaTask* target, int a);
int fn_80041A28(int a, const CharaTask* attacker, const CharaTask* target);  // kind of an attack from behind
void fn_80097510(atn::Model* model);
void fn_80097A20(atn::Model* model, int motionNo);                           // takes a motion out of the model
void fn_801E97DC(CrossbowMenuTask* menu);
void fn_801E9ECC(CrossbowMenuTask* menu, int step, int a);  // selects another entry
int fn_801EA01C(CrossbowMenuTask* menu);        // id of the selected skill
const bool* fn_802185F4(const CharaTask* chara);  // for every motion, whether it stays loaded
int fn_80211734(const db::Item* item);  // does the item stay when it is used
int fn_8021446C(int a);
int fn_8021921C(const CharaTask* chara, int index);  // id of a skill
void fn_803E2110(GameUI* ui, int type, CharaTask* chara);
void fn_8059B670(SkillEffectManager* manager, const db::Skill* skill, CharaTask* owner, CharaTask* target,
                 const atn::Vector3& position, const atn::Vector3& rotation, float scale,
                 const boost::function<void(SkillEffect*)>& callback);
int fn_804EB1B0(MP::Manager2* manager);
void fn_8054D798(PopupTask* task, int type, const wchar_t* text, const atn::Vector3& position, int a,
                 unsigned int flags, int c, bool d, const CharaTask* attacker, const CharaTask* target, int g, int h, int i);
}

// Covers 0x800E2AF8-0x800EF3EC.

static const char* const SE_NAMES[] = {"SE_BTCOM_009", "SE_BTCOM_009", "SE_BTCOM_023", "SE_BTCOM_078", "SE_BTCOM_101", 0};

// 0x800E2AF8
BattleCharaTask::BattleCharaTask(atn::Task* parent, int type, int charaId)
    : CharaTask(parent, type, charaId), mUnk1424(0), mUnk1428(0), mUnk142C(0), mUnk1430(0), mUnk1434(0),
      mUnk1438(0), mUnk143C(0), mUnk1440(0), mUnk1450(0), mUnk1454(1), mUnk1458(1.0f), mUnk145C(0), mUnk1460(0),
      mUnk1464(0), mUnk146C(0), mUnk149C(0.0f), mUnk14A0(0), mUnk14A4(0), mUnk14A8_80(0), mUnk14A8_40(0),
      mUnk14A8_20(0), mUnk14A8_08(0), mUnk14A8_04(1), mUnk14A8_02(0), mUnk14A8_01(0) {
    if (mParam != 0) {
        for (int i = 0; i < 4; i++) {
            EquipArms(mParam->mUnkD4[i], mParam->mUnkD8[i], i);
        }
        if (charaId == 100101 && GameTask::instance_ != 0 && GameTask::instance_->mSceneNo == 405000) {
            mUnk12A9_02 = 1;
            EquipArms(1, fn_8021446C(4), -1);
        }
    }
    mUnk148C = mColliCapsule.GetStart();
    mUnk1498 = mColliCapsule.GetRadius();
    if (lbl_8087F610 != 0) {
        bool none = true;
        for (unsigned int i = 0; i < mArms.size(); i++) {
            if (mArms[i]->mCategory == 1) {
                none = false;
            }
        }
        if (none) {
            if (mCharaId == 700023) {
                EquipArms(1, 118, -1);
            } else {
                EquipArms(1, 581, -1);
            }
            mUnk12A9_02 = 1;
        }
    }
    if (mCharaId == 700017 || mCharaId == 700018) {
        mUnk12AB_20 = 1;
    }
}

// 0x800E2D4C
BattleCharaTask::~BattleCharaTask() {
    if (mUnk1438 != 0 && GimmickManager::instance_ != 0) {
        mUnk1438->DeleteTask();
    }
}

// 0x800E2DD4
bool BattleCharaTask::Query() {
    bool result = true;
    if (IsLoading()) {
        result = false;
    }
    if (mUnk1438 != 0 && !mUnk1438->IsQueriedTask()) {
        result = false;
    }
    if (result) {
        mUnk14A8_01 = mType == 2 && mUnk146C == 0;
        if (mUnk1438 != 0) {
            mUnk1438->SetTaskPause(0);
            mUnk1438->FreezeTask();
            if ((mUnk137C & 0x400) == 0x400 && lbl_8087F610 == 0) {
                mUnk1438->Slot24(10020, 1);
            } else if (mCharaId == 200404 && GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(283) > 0) {
                mUnk1438->Slot24(10055, 1);
            }
        }
        if (mCharaId == 100701 || mCharaId == 100801 || mCharaId == 201353) {
            SkillPack skill;
            skill.mUnk00[0] = 6021;
            mStatus.mUnk2CC[3] = skill;
            mStatus.mUnk2FC = 2.0f;
        }
        if (fn_80179AB4() == 1 && fn_80179A34() / 10000 == 305) {
            mUnk54C |= 4;
            for (unsigned int i = 0; i < mDamageSpheres.size(); i++) {
                mDamageSpheres[i].mUnk00 |= 8;
            }
        }
    }
    return result;
}

// 0x800E2FE0
void BattleCharaTask::fn_800E2FE0() {
    mUnk14A0--;
    mUnk14A4 = mUnk14A4 - 1 < 0 ? 0 : mUnk14A4 - 1;
    if (mNextAction.mUnk00 != 0 && --mNextAction.mUnk04 < 0) {
        if ((mType == 0 && mCtrlMode == 1) ||
            ((IsUnkL() || IsUnkG()) &&
             (mCtrlMode == 2 || (mCtrlMode == 7 && mAIData.mPick.fn_8011D1FC() && mNextAction.mUnk00 == 12)))) {
            switch (mNextAction.mUnk00) {
            case 0:
            case 3:
                break;
            case 1:
                fn_80155A88(mNextAction.mUnk0C, mNextAction.mUnk02 == 8);
                mNextAction.mUnk00 = 0;
                if (mNextAction.mUnk02 > 0) {
                    NextActionCommand command(mNextAction.mUnk02);
                    command.mUnk0C = mNextAction.mUnk0C;
                    command.mUnk18 = mNextAction.mUnk18;
                    mNextAction = command;
                }
                break;
            case 2:
                fn_80161570(339, 1, 120, -1.0f, -1.0f);
                mNextAction.mUnk00 = 0;
                break;
            case 4:
                mNextAction.mUnk00 = 0;
                break;
            case 5:
                if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 == 0) {
                    Config* config = Config::instance_;
                    const HateParam* hate = fn_80210220(config->mAttractHate.mParamIndex);
                    AttractHateParam param;
                    param.mUnk00 = 1.0f;
                    param.mUnk10 = 0;
                    param.mUnk04 = hate->mUnk48;
                    param.mUnk08 = hate->mUnk4C;
                    param.mUnk0C = config->mPlayer.mHateAttackedDelayFrame;
                    fn_80164B00(param);
                    mUnk14A8_08 = 1;
                    mUnk1428 = this;
                    mUnk1430 = config->mAttractHate.mCoolDownFrame;
                    if (BattleTask::instance_ != 0) {
                        BattleTask::instance_->fn_8010AB94();
                    }
                    BattleTask::instance_->fn_80105DCC(this, &mModel, 1);
                    mNextAction.mUnk00 = 0;
                }
                break;
            case 6: {
                const db::Skill* skill = fn_80219344(this, 1);
                mPrevSkill = mSkill;
                mSkill = skill;
                SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlChargeAttack(this, mNextAction.mUnk0C, 1));
                mNextAction.mUnk00 = 0;
                break;
            }
            case 7:
                if (SkillEffectManager::instance_ != 0) {
                    fn_8059B670(SkillEffectManager::instance_, db::GetSkill(mNextAction.mUnk18), this, this, lbl_807C7030,
                                mRotation, 1.0f, boost::function<void(SkillEffect*)>());
                }
                mNextAction.mUnk00 = 0;
                break;
            case 8:
                if (SkillEffectManager::instance_ != 0) {
                    const db::Skill* skill = db::GetSkill(mNextAction.mUnk18);
                    // Missing: the callback is boost::bind(fn_805AA4CC, lbl_8087F9F8, _1), which needs the placeholders
                    // of boost::bind.
                    fn_8059B670(SkillEffectManager::instance_, skill, this, this, lbl_807C7030, mRotation, 1.0f,
                                boost::function<void(SkillEffect*)>());
                    if (GameVoice::instance_ != 0) {
                        GameVoice::instance_->fn_803EA77C(this, 32, 0, 1.0f, 10.0f);
                    }
                }
                mUnk12A9_01 = 1;
                mUnk138C = GameTask::instance_ != 0 ? GameTask::instance_->mUnk5744 : 0;
                mNextAction.mUnk00 = 0;
                break;
            case 9:
                if (mCtrlMode == 2 && !mUnk12A4_80) {
                    fn_80170A20(PlayerManager::instance_->GetHead(), 30.0f, 0);
                    mNextAction.mUnk00 = 0;
                }
                break;
            case 10:
                if (GameTask::instance_->fn_8036DAA8(this)) {
                    const db::Skill* skill = fn_80219344(this, 5);
                    mPrevSkill = mSkill;
                    mSkill = skill;
                    SetProgramControl(
                        new (MEMORY_TAG_0, "", "", 0) chr::ControlQuarkSeirenAttack(this, mNextAction.mUnk0C, 1, 150.0f));
                    mNextAction.mUnk00 = 0;
                }
                break;
            case 11:
                if (GameTask::instance_->fn_8036DAA8(this)) {
                    const db::Skill* skill = fn_80219344(this, 5);
                    mPrevSkill = mSkill;
                    mSkill = skill;
                    mUnkF6C = mNextAction.mUnk0C;
                    mUnkF7C = this;
                    mPosition.y += 18.0f;
                    atn::Vector3 direction = mUnkF6C - mPosition;
                    if (direction.x * direction.x + direction.z * direction.z > 0.01f) {
                        mRotation.y = atn::fn_80011034(direction).y;
                    }
                    fn_801603CC(1, 1.0f);
                    mNextAction.mUnk00 = 0;
                }
                break;
            case 12:
                if (mAIData.mPick.fn_8011D1FC() && (!mAIData.mPick.fn_8011D21C() || mNextAction.mUnk18 == 1)) {
                    mAIData.mPick.fn_8011CD84(this, mNextAction.mUnk18);
                }
                mNextAction.mUnk00 = 0;
                break;
            }
        } else {
            switch (mNextAction.mUnk00) {
            case 3:
            case 4:
            case 5:
            case 12:
                break;
            default:
                if (--mNextAction.mUnk08 < 0) {
                    mNextAction.mUnk00 = 0;
                }
                break;
            }
        }
    }
    fn_8014C540();
    if (Event::Manager::s_Instance == 0 || Event::Manager::s_Instance->fn_80481668() == 0) {
        fn_800EE5AC(mUnk648);
        if (mUnk64C != 0) {
            fn_800EE5AC(mUnk64C);
        }
    }
    if (lbl_8087F610 != 0 && mActionMode != 2) {
        mUnk1450 = 0;
    }
    if (mType == 0 && !mStatus.fn_8013A16C(0x100)) {
        if (mStatus.fn_8013A16C(0x20) && mActionMode != 2) {
            SetDead();
        }
        if (mUnk648 != 0) {
            fn_800E589C();
        } else if (mActionMode == 2) {
            vfunc57();
        } else {
            ControlAction();
        }
        atn::Vector3 position;
        atn::Vector3 direction;
        fn_800E932C(position, direction, 0);
        mUnkFA4 = direction;
    } else {
        if (mStatus.fn_8013A16C(0x20) && mActionMode != 2) {
            SetDead();
        }
        if (mUnk12A7_04) {
            if (mActionMode == 2) {
                vfunc58();
            }
        } else if (mUnk648 != 0) {
            fn_800E9ED8();
        } else if (mActionMode == 2) {
            vfunc58();
        } else {
            ControlAction();
        }
    }
    if (mType != 2) {
        if (!IsDeletedTask()) {
            Update();
        }
    } else if (!IsDeletedTask() && !mUnk12A4_02) {
        Update();
    } else {
        float length = (atn::RenderManager::instance_->GetCamera().GetPosition() - mPosition).GetSquareLength();
        fn_80148B38(length);
    }
    if (mType == 2 && IsUnkD() && !IsUnkJ() && mAIData.mUnkC0 != 0) {
        PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
        if (player != 0) {
            atn::Vector3 distance = mPosition - player->mPosition;
            if ((float)__fabs(distance.y) >= 400.0f) {
                SetDead();
                fn_8015E7A0(-fn_8014052C(), -1, 0);
            }
        }
    }
}

// 0x800E3F5C
void BattleCharaTask::fn_800E3F5C() {
    if (GameTask::instance_ == 0 || BattleTask::instance_ == 0) {
        return;
    }
    atn::ColliBase* colli = 0;
    int enemy = 0;
    int gimmick = 0;
    GameScene* scene = GameTask::instance_->GetScene();
    if (GameTask::instance_->mCamera.mMode == 3 || GameTask::instance_->mCamera.mMode == 4) {
        const atn::Camera& camera = atn::RenderManager::instance_->GetCamera();
        atn::Vector3 position = fn_8017C9AC();
        atn::Vector3 direction = camera.GetDirection();
        float length = MAX(800.0f, mStatus.mUnkE8.mUnk28);
        atn::Vector3 start = position;
        atn::Vector3 end = position + direction * length;
        atn::ColliEntry entry;
        unsigned int mask = 4;
        if (scene != 0 && scene->mMap != 0 && scene->mMap->mType == 1) {
            mask = 16;
        }
        bool hit = false;
        if (lbl_8087EE98->fn_8004ED34(&entry, start, end, mask, &mColliCapsule, 0) != 0 && entry.mOwner != 0 &&
            (entry.mOwner->GetFlags() & 2) == 2) {
            CharaTask* chara = (CharaTask*)entry.mOwner->GetOwner();
            enemy = 0;
            if (chara->fn_8016F3D0(this, 1) == 0 && !chara->IsUnkF()) {
                enemy = 1;
            }
            if ((chara->mUnk54C & 0x400000) == 0x400000) {
                enemy = !enemy;
            }
            hit = true;
            if (scene != 0 && scene->fn_803CCA4C(chara) != 0 && scene->fn_803CCA64(chara, 0, 80.0f) == 0) {
                hit = false;
                enemy = 0;
            }
        }
        if (!hit && scene != 0) {
            gimmick = scene->fn_803CCA34();
        }
        colli = entry.mOwner;
    }
    BattleTask::instance_->fn_801021B4(colli, enemy, gimmick);
}

// 0x800E41FC
void BattleCharaTask::Draw() {
    DrawRegister();
    if (Config::instance_->mDrawCharaColli != 0) {
        atn::DrawHelper::instance_->fn_80063484(mPosition.x, mPosition.y + 3.0f, mPosition.z, mRotation.y, 0.0f, 12.0f,
                                                (float)M_PI / 2.0f, 20, 0xFFFF0000);
    }
}

// 0x800E426C
void BattleCharaTask::fn_800E426C() {
    BattleTask::instance_->fn_8010220C(0);
}

// 0x800E4278
void BattleCharaTask::fn_800E4278(GameTask* task) {
    int show = 1;
    if (mCtrlMode == 1) {
        show = 0;
    }
    if (mCtrlMode == 6 && ((mUnk560 >= 60 && mUnk560 <= 61) || mUnk560 == 98)) {
        show = 0;
    }
    if (mCtrlMode == 5 && mUnk12A7_40 && Config::instance_->mUnk48C.fn_801240B4(21) != 0) {
        show = 0;
    }
    fn_80122330(&Config::instance_->mUnk48C, show);

    Config* config = Config::instance_;
    GameCamera* camera = &task->mCamera;
    int a = GameUI::instance_->mUnk748.mUnk00;
    int b = GameUI::instance_->mUnk748.mUnk14;
    GameUI::Unk764 help(GameUI::instance_->mUnk764.mUnk00);
    bool done = false;
    if (mUnkFC4 != 0) {
        if (!mUnkFC4->IsUnkD() || mUnk12A4_80 || mUnk12A7_40 || mUnkFC4->IsUnkJ()) {
            fn_8016DC14(0, 0);
        } else if (!mUnk12A7_20 && Config::instance_->mUnk48C.fn_801240B4(17) != 0) {
            fn_8016DC14(0, 0);
        } else if (mCtrlMode == 6 && mUnk560 == 29) {
            fn_8016DC14(0, 0);
        }
    }
    if (mCtrlMode == 1 && !mUnk12AA_02) {
        if (mUnk12A7_40) {
            if (camera->mMode == camera->mPrevMode) {
                atn::Vector3 rotation = mRotation;
                rotation.y = (float)M_PI + camera->mCamera.mUnk2C.y;
                mRotation = rotation;
            }
            if (mUnk12A7_08) {
                fn_80155DAC(0);
            }
            if (mUnk648 != 0 && mUnk648->mCategory == 1) {
                help.mUnk00 = 11;
            }
        } else if (mUnk1208 == 0 && !mUnk12A7_08 && mUnkF54 == 0) {
            if (mUnk12A4_80) {
                if (mUnkC48 != 0) {
                    if (Config::instance_->mUnk48C.fn_801240B4(21) == 0) {
                        fn_80154344();
                    }
                    if (mUnk648 != 0 && mUnk648->mCategory == 1) {
                        help.mUnk00 = 11;
                    }
                } else {
                    mUnk143C--;
                    if (!mUnk12A7_20) {
                        bool found = false;
                        int side = fn_80153B44();
                        atn::Vector3 stick;
                        stick.x = -atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
                        stick.y = 0.0f;
                        stick.z = -atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
                        float length = stick.fn_8000D3A4();
                        atn::Vector3 rotation = fn_80178018();
                        float angle = atn::NormalizeAngle(rotation.y - mRotation.y);
                        if (length > 0.4f) {
                            if (side != 0 && (side != 3 || mUnkC40 == 1) && fn_80179FA8() != 0 && mUnk139C == 0) {
                                BattleTask::LockOnPoint point;
                                bool hit = BattleTask::instance_->fn_8010089C(point, this, rotation, 80.0f, M_PI / 2);
                                if (hit) {
                                    help.mUnk00 = 10;
                                    found = true;
                                    help.mUnk0C = (int)point.mChara;
                                }
                                if (hit && a == 10 &&
                                    Config::instance_->mUnk48C.fn_801231D0(SetConfig::instance_->mUnk28 == 0 ? 2 : 4) != 0) {
                                    int kind = 0;
                                    if (side == 3) {
                                        kind = 2;
                                    }
                                    atn::Vector3 direction(point.mPosition.x - mPosition.x, 0.0f,
                                                           point.mPosition.z - mPosition.z);
                                    if (direction.GetSquareLength() > 0.001f) {
                                        direction.fn_800F7FF0();
                                    } else {
                                        direction = fn_8014052C();
                                    }
                                    if (side == 3) {
                                        if (direction.fn_801A03E8(fn_8014052C()) < 0.0f) {
                                            kind = 0;
                                        }
                                    } else if (side == 2) {
                                        if (direction.fn_801A03E8(fn_8014052C()) > 0.0f) {
                                            mPosition += mUnkC14 * 5.0f;
                                        }
                                    } else if (side == 1) {
                                        if (direction.fn_801A03E8(fn_8014052C()) > 0.0f) {
                                            mPosition += mUnkC14 * -5.0f;
                                        }
                                    }
                                    fn_801539E0();
                                    fn_800E8688(203, 0, point.mChara, &point.mPosition, kind, 0);
                                    done = true;
                                }
                            }
                            int action = -1;
                            atn::Vector3 move;
                            int moveKind;
                            if ((side == 2 && angle > M_PI / 4 && angle < M_PI * 3 / 4) ||
                                (side == 1 && angle < -M_PI / 4 && angle > -M_PI * 3 / 4)) {
                                if (task->fn_8036DB3C(&move, &moveKind, this) != 0) {
                                    action = 3;
                                } else if (mUnk139C == 0) {
                                    action = 2;
                                }
                            }
                            if (action == -1 && mUnk139C == 0 && (side == 1 || side == 2) &&
                                (float)__fabs(angle) < M_PI / 4) {
                                action = 5;
                            }
                            if (action == -1 && mUnk139C == 0 && side == 3 && (float)__fabs(angle) < M_PI / 4 &&
                                mUnkC40 == 1) {
                                action = 4;
                            }
                            if (action != -1) {
                                if (!found) {
                                    help.mUnk00 = action;
                                    if (action == 5) {
                                        help.mUnk00 = 2;
                                    }
                                    found = true;
                                }
                                if (!done && Config::instance_->mUnk48C.fn_801231D0(2) != 0) {
                                    if (action == 4) {
                                        atn::Vector3 up(0.0f, 1.0f, 0.0f);
                                        atn::Vector3 direction;
                                        PSVECCrossProduct((const Vec*)&mUnkC14, (const Vec*)&up, (Vec*)&direction);
                                        StartMountle(direction);
                                    } else if (action == 5) {
                                        fn_801551AC();
                                    } else if (action == 2) {
                                        fn_80155790(fn_80153B44() == 1 ? -mUnkC14 : mUnkC14);
                                    } else if (action == 3) {
                                        fn_80154EC4(move, moveKind);
                                        mUnk143C = 8;
                                    }
                                    done = true;
                                }
                            }
                        }
                        if (!found) {
                            help.mUnk00 = 1;
                            if (Config::instance_->mUnk48C.fn_801231D0(19) != 0) {
                                fn_801539E0();
                                mUnk14A0 = 2;
                                done = true;
                            }
                        }
                    }
                    if (mUnk12A4_80 && mUnk139C == 0 && Config::instance_->mUnk48C.fn_801240B4(21) != 0 &&
                        mUnk143C <= 0) {
                        fn_80153FA0();
                    }
                    if (!mUnk12A7_40 && !IsHideShoot() && mUnk139C == 0 && fn_80153B44() != 0 &&
                        fn_80124B60(&Config::instance_->mUnk48C) == 0 &&
                        GameTask::instance_->GetGlobalFlag(208) == 0) {
                        GameUI::instance_->mUnk7C0 = GameUI::Unk764(13);
                    }
                }
            } else {
                bool found = false;
                if (help.mUnk00 == -1 && mUnk139C == 0) {
                    GimmickCommon* gimmick = task->fn_8036E098();
                    if (gimmick != 0) {
                        int push = 0;
                        if (gimmick->mKind == 16) {
                            found = true;
                            help.mUnk00 = gimmick->mUnkE8;
                            help.mUnk04 = gimmick->mUnkEC;
                            push = Config::instance_->mUnk48C.fn_801231D0(2) != 0 ||
                                   Config::instance_->mUnk48C.fn_801231D0(4) != 0;
                        } else if (gimmick->mKind == 63 || gimmick->mKind == 59 || gimmick->mKind == 60 ||
                                   gimmick->mKind == 39) {
                            found = true;
                            help.mUnk00 = gimmick->mUnkE8;
                            help.mUnk04 = gimmick->mUnkEC;
                            push = Config::instance_->mUnk48C.fn_801231D0(2) != 0 ||
                                   Config::instance_->mUnk48C.fn_801231D0(0) != 0;
                        } else if (gimmick->mKind == 8) {
                            bool enable = !mUnk12A7_20;
                            if (config->mPlayer.mNewDiveMode == 2 && mUnk648 != 0 &&
                                Config::instance_->mUnk48C.fn_801248DC(0) > 0.4f) {
                                enable = false;
                            }
                            if (enable) {
                                static_cast<gmk::Item*>(gimmick)->fn_803FC870();
                                found = true;
                                push = Config::instance_->mUnk48C.fn_801231D0(2);
                            }
                        } else {
                            bool enable = !mUnk12A7_20;
                            if (config->mPlayer.mNewDiveMode == 2 && mUnk648 != 0 &&
                                Config::instance_->mUnk48C.fn_801248DC(0) > 0.4f) {
                                enable = false;
                            }
                            if (enable) {
                                found = true;
                                help.mUnk00 = gimmick->mUnkE8;
                                help.mUnk04 = gimmick->mUnkEC;
                                push = Config::instance_->mUnk48C.fn_801231D0(2);
                            }
                        }
                        if (found && push != 0) {
                            if (gimmick->mKind == 16) {
                                fn_800E8688(200, 0, 0, &gimmick->mPosition, 0, 0);
                            } else {
                                gimmick->Slot17(this);
                            }
                            done = true;
                        }
                    }
                }
                if (!found && b == 0) {
                    GameScene::HideWall hide;
                    if (!mUnk12A7_20 && task->fn_8036DAF4(&hide, this, 1, 0) != 0) {
                        help.mUnk00 = 0;
                        found = true;
                        if (Config::instance_->mUnk48C.fn_801231D0(19) != 0) {
                            fn_80153698(hide, 0);
                            mUnk143C = 8;
                            done = true;
                        }
                    }
                    if (mUnk14A4 <= 0 && (help.mUnk00 == -1 || Config::instance_->mPlayer.mTouchHelp != 0) &&
                        mUnk139C == 0) {
                        CharaTask* target = task->fn_8036DDD4();
                        if (target != 0) {
                            atn::static_vector<const db::Item*, 4> items;
                            if (target->mStatus.fn_8013A16C(0x20) && target->mStatus.mUnk224 > 0) {
                                if (task->fn_803761BC() && db::GetPlayerTypeFromCharaId(mCharaId) == 0 && mUnk12A4_10) {
                                    help.mUnk00 = 9;
                                }
                            } else if (target->mStatus.fn_8013A16C(0x40)) {
                                int num = Inventory::instance_->GetItemNum(400);
                                if (num > 0) {
                                    const db::Item* item = db::GetItem(400);
                                    items.push_back(item);
                                    if (!found) {
                                        help.mUnk00 = 12;
                                        help.mUnk08 = num;
                                        help.mUnk10 = (int)item;
                                    }
                                }
                            }
                            if (Config::instance_->mPlayer.mTouchHelp != 0 ||
                                Config::instance_->mUnk48C.fn_801231D0(2) != 0) {
                                if (help.mUnk00 == 9) {
                                    const db::Skill* skill = db::GetSkill(10001);
                                    if (target->mStatus.fn_8013A16C(0x20)) {
                                        target->mStatus.SetCondition(0x20, 0);
                                    }
                                    DamageResult result;
                                    fn_8003EA3C(&result, skill, this, target, 0, &lbl_807C6B90, 0, 0);
                                    BattleTask::instance_->fn_801092C8(22, target, 0, 0);
                                    const db::Skill* effect = db::GetSkill(20415);
                                    if (effect != 0) {
                                        target->fn_80178668(effect, 0, effect->mUnk5C, this, 0);
                                        if ((target->mType == 0 || target->mType == 3) && lbl_8087F8A8 != 0) {
                                            wchar_t text[2] = {0};
                                            atn::Vector3 position(0.0f, 2.0f, 0.0f);
                                            if (target->mModel.GetNodeMatrix("hips") != 0) {
                                                position += target->mModel.GetNodeMatrix("hips")->GetTranslation();
                                            }
                                            fn_8054D798(lbl_8087F8A8, 7, text, position, 0, 0, 1, false, 0, 0, 1, -1,
                                                        -1);
                                        }
                                    }
                                    done = true;
                                } else if (items.size() != 0) {
                                    for (unsigned int i = 0; i < items.size(); i++) {
                                        if (fn_80211734(items[i]) == 0) {
                                            Inventory::instance_->fn_8044441C(items[i]->mId, 1);
                                        }
                                        DamageResult result;
                                        fn_8003F1E4(&result, items[i], this, target, 0);
                                        if (items[i]->mId != 400) {
                                            BattleTask::instance_->fn_80108C10(
                                                result, target->mPosition + atn::Vector3(0.0f, 15.0f, 0.0f), this, 0, 1,
                                                0);
                                        }
                                    }
                                    mUnk14A4 = 60;
                                    done = true;
                                }
                            }
                        }
                    }
                }
            }
        }
        GameUI* ui = GameUI::instance_;
        if (ui->mUnk7C0.mUnk00 == 13 ||
            (ui->mUnk7C0.mUnk00 == -1 && !mUnk12A7_40 && !IsHideShoot() && !mUnk12A4_80 &&
             fn_80124B60(&Config::instance_->mUnk48C) == 0)) {
            if (GameTask::instance_ != 0 && GameUI::instance_ != 0) {
                GameScene* scene = GameTask::instance_->mUnk10D8;
                if (scene != 0 && scene->fn_803CCC4C() == 0 && scene->fn_803CC77C() > 0 && !mUnk12A7_08) {
                    ui->mUnk7C0.mUnk00 = 17;
                    GameUI::instance_->mUnk7C0 = ui->mUnk7C0;
                }
            }
        }
        if (task->GetGlobalFlag(143) == 1 && task->GetGlobalFlag(169) == 0 &&
            (mUnk12A7_40 || IsHideShoot()) && mModel.mMotionSets[0].mBlend >= 0.99f) {
            GameTask::instance_->SetGlobalFlag(169, 1, 0);
        }
    } else if (mCtrlMode == 6) {
        switch (mUnk560) {
        case 15:
            help.mUnk00 = 10;
            break;
        case 98:
            if (mUnk12A7_40 && camera->mMode == camera->mPrevMode) {
                atn::Vector3 rotation = mRotation;
                rotation.y = (float)M_PI + camera->mCamera.mUnk2C.y;
                mRotation = rotation;
            }
            help.mUnk00 = 11;
            break;
        case 121:
            help.mUnk00 = 16;
            break;
        }
    } else if (mCtrlMode == 2) {
        done = true;
    }
    if (fn_80124B60(&Config::instance_->mUnk48C) == 0) {
        GameUI::instance_->mUnk764 = help;
    }
    if (fn_80124B60(&Config::instance_->mUnk48C) == 0 && (mCtrlMode == 1 || mCtrlMode == 6)) {
        if (mStatus.fn_8013A16C(0x80) || mStatus.fn_8013A16C(0x100) || (mStatus.fn_8013A16C(0x40) && mUnkF94 == 0) ||
            mStatus.fn_8013A16C(0x4000) || mStatus.fn_8013A16C(0x20000)) {
            GameUI::instance_->mUnk728 = 1;
        }
    }
    if (!done) {
        switch (mActionMode) {
        default:
            if (mUnk648 != 0) {
                if (mUnk648->mCategory == 0) {
                    fn_800E62AC(task, a, b);
                } else if (mUnk648->mCategory == 1) {
                    fn_800E7650(task, a, b);
                }
            } else if (mUnk12A7_40) {
                if (Config::instance_->mUnk48C.fn_801240B4(18) == 0) {
                    fn_80155DAC(0);
                }
            } else if (!mUnk12A4_80) {
                mUnk12A7_20 = 0;
                if (Config::instance_->mUnk48C.fn_801231D0(17) != 0) {
                    fn_8037EF30(camera, 0, 1, -1.0f);
                    mUnkFC0 = 0;
                }
                if (Config::instance_->mUnk48C.fn_801240B4(18) != 0) {
                    if (mCtrlMode == 6) {
                        if (mUnk560 == 60 || mUnk560 == 61) {
                            SetControlMode(mPrevCtrlMode);
                            fn_80155DAC(1);
                        }
                    } else if (!mUnk12A7_08) {
                        fn_80155DAC(1);
                    }
                }
            }
            break;
        case 3:
            if (mCtrlMode != 6) {
                fn_80166544();
            }
            break;
        case 4:
            if (mCtrlMode != 6) {
                fn_80166A54();
            }
            break;
        }
    }
}

// 0x800E589C
void BattleCharaTask::fn_800E589C() {
    Config* config = Config::instance_;
    bool wasC = IsUnkC();
    switch (mActionMode) {
    case 0:
        if (mCtrlMode == 1 && mModel.GetMotion(200) != 0) {
            fn_8011E81C(&mFaceControl, 200, 1.0f, 0, 0.0f, 0, 0);
        }
        ControlAction();
        if (wasC && !(mCtrlMode == 6 && mUnk560 == 28) && GameTask::instance_ != 0 && GameTask::instance_->mCamera.mMode == 6) {
            GameTask::instance_->fn_803748E0(1);
            GameTask::instance_->mCamera.mUnk8E0 = 1;
        }
        break;
    case 1: {
        atn::Vector3 rotation = mRotation;
        if (fn_80158BB4()) {
            if (!(mCtrlMode == 6 && (mUnk560 == 13 || mUnk560 == 29))) {
                fn_8016DA4C();
            }
            mUnk1424 = 0;
            mUnk14A8_40 = 0;
            mActionMode = 0;
            if (IsAttackAction()) {
                SetControlMode(1);
            }
        } else if (mUnk560 == 4 || mUnk560 == 5) {
            float limit = 12.0f;
            if (mCharaId == 700022 || mCharaId == 700023) {
                limit = mModel.GetMotionEndFrame(0) - 5.0f;
            }
            if (mUnk1424 > 0 && mModel.GetMotionFrame(0) >= limit) {
                BattleTask::LockOnPoint point;
                mUnk1424--;
                float frame = GetAttackEndFrame();
                if (mUnk560 == 4 && config->mPlayer.mAttackEndWait != 0 && mModel.GetMotionFrame(0) >= frame) {
                    float speed = 4.0f / mSkill->mUnk68;
                    if ((mStatus.mUnk14 & 0x2000) == 0x2000) {
                        speed *= BattleTask::instance_->fn_8010CA34();
                    }
                    mModel.SetMotionSpeed(0, speed);
                }
                int button = fn_800E70EC(1, -1, 0);
                if (mModel.GetMotionFrame(0) > 13.0f && !mUnk12A4_80) {
                    int timer = mUnk1424;
                    mUnk1424 = 0;
                    if (SetConfig::instance_->mUnk28 == 0 || button != 0) {
                        if (fn_800E7214(point, 1) != 0) {
                            mUnk14A8_40 = 1;
                            mUnk1444 = point.mPosition;
                        } else if (button != 0) {
                            mUnk14A8_40 = 1;
                            CharaTask* target = BattleTask::GetInstance()->fn_800FFE68(
                                this, fn_80178018(), 0, 0, config->mPlayer.mBtnAtkCorrectRadius,
                                config->mPlayer.mBtnAtkCorrectTheta * 0.5f);
                            if (target != 0) {
                                point.mChara = target;
                                mUnk1444 = target->mPosition;
                            } else {
                                point.mChara = 0;
                                mUnk1444.Set(0.0f, 0.0f, 10.0f);
                                mUnk1444.fn_80011410(atn::RotMatrixY(fn_80178018().y));
                                mUnk1444 += mPosition;
                            }
                        }
                    }
                    mUnk1424 = timer;
                }
                if (mUnk14A8_20 && config->mPlayer.mAttackGuardWait > 0.0f) {
                    if (mModel.GetMotionNo(0) == 354) {
                        frame = mModel.GetMotionEndFrame(0) - 5.0f;
                    } else {
                        frame = mModel.GetMotionEndFrame(0) - 2.0f;
                    }
                }
                if (SetConfig::instance_->mUnk28 != 0 && lbl_8087F610 != 0) {
                    if (mModel.GetMotionNo(0) == 354) {
                        frame = 18.0f;
                    } else if (mModel.GetMotionNo(0) == 355) {
                        frame = 18.0f;
                    }
                }
                if (mUnk14A8_40 && mModel.GetMotionFrame(0) >= frame &&
                    (button != 0 || Config::instance_->mUnk48C.fn_801240B4(7) == 0)) {
                    fn_800E8688(200, 0, point.mChara, &mUnk1444, 0, 0);
                }
            } else {
                mUnk13B4 = 0.0f;
            }
        }
        UpdateAttackSpeed();
        ControlAction();
        if (BattleTask::instance_ != 0 && fn_80158CA4() && mUnk560 != 11) {
            if (mControl && mControl->VFunc10() > mUnk598) {
                mUnk598 = mControl->VFunc10();
                mUnk594 = 1;
                mUnk590 = BattleTask::instance_->GetHitId();
            }
            if (mUnk594 != 0) {
                fn_80144710();
                AttackResult results[8];
                int num = BattleTask::instance_->Attack(results, 8, this, mSkill, mUnk590,
                                                        mUnk12A4_80 ? (float)M_PI : 0.0f, 30, mUnk594);
                if (num > 0) {
                    if (mUnk594 > 0) {
                        mUnk594 -= num;
                    }
                    bool hit = false;
                    for (int i = 0; i < num; i++) {
                        if ((results[i].mUnk04 & 8) == 8) {
                            hit = true;
                        }
                    }
                    if (hit && (mUnk560 == 4 || mUnk560 == 5)) {
                        mUnk14A8_20 = 1;
                    }
                }
            }
        }
        break;
    }
    case 2:
        vfunc57();
        break;
    case 3:
    case 4:
        ControlAction();
        break;
    }
}

// 0x800E610C
void BattleCharaTask::fn_800E610C() {
    atn::Vector3 stick(0.0f, 0.0f, 1.0f);
    stick.fn_80011410(atn::RotMatrixY(fn_80178018().y));
    atn::Vector3 front = fn_8014052C();
    float limit = cos(atn::math::DegreeToRadian(30.0f));
    if (front.fn_801A03E8(stick) < limit || fn_8016AFE8(front) == 0) {
        int mode = Config::instance_->mSurround.mMode;
        if (!mUnk12A6_04 || mode != 1) {
            atn::Vector3 direction(0.0f, 0.0f, 1.0f);
            direction.fn_80011410(atn::RotMatrixY(fn_80178018().y));
            fn_80155790(direction);
            if (mUnk12A6_04 && mode == 2) {
                if (mUnk12A6_04) {
                    for (SurroundChara* it = mSurroundCharas.begin(); it != mSurroundCharas.end(); ++it) {
                        it->mChara->fn_80155790(direction);
                    }
                }
            }
        }
    }
}

// 0x800E62AC
void BattleCharaTask::fn_800E62AC(GameTask* task, int a, int b) {
    Config* config = Config::instance_;
    bool canCharge = true;
    if (lbl_8087F610 == 0 && GameTask::instance_->fn_80375184() &&
        (float)__fabs(mStatus.GetUnk08Rate() - 1.0f) < FLT_EPSILON && GameTask::instance_->GetGlobalFlag(136) == 0 &&
        Config::instance_->mUnk48C.fn_801231D0(49) != 0) {
        bool start = false;
        if (mCtrlMode == 1) {
            start = true;
        } else if (mCtrlMode == 6 && (mUnk560 == 4 || mUnk560 == 2 || mUnk560 == 97)) {
            if (mControl) {
                mControl->VFunc05();
                boost::function<void()> next = mControl->VFunc02();
                mControl.reset();
                if (next) {
                    next();
                }
            }
            start = true;
        }
        if (mUnk12A7_08 || mUnk139C != 0 || mUnk1208 != 0) {
            start = false;
        }
        if (start) {
            GameTask::instance_->fn_80373FC4();
            return;
        }
    }
    if (mCtrlMode != 1) {
        bool guard = false;
        if (mCtrlMode == 6) {
            if (mUnk560 == 20) {
                guard = true;
            } else if (mUnk560 == 10) {
                guard = true;
                if (mModel.GetMotionFrame(0) > 9.0f && mModel.GetMotionFrame(0) < 12.0f) {
                    static_cast<chr::ControlGuardCounter*>(mControl.get())->SetUnk1C(1);
                    if (fn_8016E484()) {
                        fn_800E8688(fn_8021AF98(2), 0, 0, 0, 0, 0);
                    } else {
                        fn_800E8688(208, 0, 0, 0, 0, 0);
                    }
                }
            }
        }
        mUnk12A7_20 = guard;
        bool release = Config::instance_->mUnk48C.fn_801240B4(7) == 0;
        if (mCtrlMode == 6 && ((mUnk560 >= 20 && mUnk560 <= 23) || (mUnk560 >= 28 && mUnk560 <= 29) || mUnk560 == 59 ||
                               mUnk560 == 15 || mUnk560 == 10)) {
            release = true;
        }
        if (release) {
            mUnkFC0 = 0;
        }
        if (mCtrlMode != 6) {
            return;
        }
        switch (mUnk560) {
        case 4:
        case 5:
        case 9:
            canCharge = mModel.GetMotionFrame(0) >= config->mPlayer.mBtnAtkChargeStart;
            break;
        default:
            return;
        }
    } else {
        if (mUnk1424 > 0) {
            mUnk1424--;
        }
        GameCamera* camera = &task->mCamera;
        if (mUnk12A4_08) {
            mUnkFC0 = 0;
            mUnk12A7_20 = 0;
            canCharge = false;
        } else if (IsHideShoot()) {
            mUnkFC0 = 0;
            mUnk12A7_20 = 0;
            if (fn_800E70EC(0, a, b) != 0) {
                canCharge = false;
            }
        } else if (mUnk12A7_40) {
            mUnkFC0 = 0;
            mUnk12A7_20 = 0;
            if (Config::instance_->mUnk48C.fn_801240B4(18) == 0) {
                fn_80155DAC(0);
            } else if (mCharaId == 700022 || mCharaId == 700023) {
                if (fn_801237F0(&Config::instance_->mUnk48C, 23) != 0) {
                    fn_801E9ECC(lbl_8087F120, -1, 1);
                    atn::SE::Play(SE_NAMES[4], 1.0f, 0, -1);
                } else if (fn_801237F0(&Config::instance_->mUnk48C, 24) != 0) {
                    fn_801E9ECC(lbl_8087F120, 1, 1);
                    atn::SE::Play(SE_NAMES[4], 1.0f, 0, -1);
                } else if (fn_801237F0(&Config::instance_->mUnk48C, 26) != 0) {
                    fn_801E97DC(lbl_8087F120);
                    atn::SE::Play(SE_NAMES[4], 1.0f, 0, -1);
                } else {
                    fn_801237F0(&Config::instance_->mUnk48C, 27);
                }
                if (Config::instance_->mUnk48C.fn_801231D0(6) != 0 && mUnk640 <= 0 && mUnkFB0 <= 0) {
                    mUnk12AA_01 = 0;
                    fn_800E8FB8();
                }
            }
        } else if (mUnk1208 != 0 || mUnk12A7_08 || mUnkF54 != 0 || mUnk139C != 0) {
            mUnkFC0 = 0;
            mUnk12A7_20 = 0;
            canCharge = false;
            if (Config::instance_->mUnk48C.fn_801231D0(17) != 0) {
                fn_8037EF30(camera, 0, 1, -1.0f);
            }
        } else if (mUnk12A7_20) {
            if (Config::instance_->mUnk48C.fn_801231D0(22) != 0) {
                fn_800E610C();
            }
            if (mUnk12A4_80) {
                mUnkFC0 = 0;
            } else if (Config::instance_->mUnk48C.fn_801231D0(30) != 0) {
                if (mUnkFC4 != 0) {
                    fn_8016DC14(BattleTask::GetInstance()->fn_800FFE68(this, fn_80178018(), 0, 1,
                                                                       config->mPlayer.mLockOnLen,
                                                                       config->mPlayer.mLockOnTheta), 0);
                    mUnkFC0 = mUnkFC4;
                } else {
                    fn_8016DC14(mUnkFC0, 0);
                }
            } else {
                BattleTask::instance_->fn_80108A54(this);
            }
            mUnk12A7_20 = 1;
            if (fn_800E70EC(0, a, b) != 0) {
                canCharge = false;
            }
            if (Config::instance_->mUnk48C.fn_801240B4(7) == 0 && !mUnk12A9_01) {
                mUnk12A7_20 = 0;
            }
        } else if (Config::instance_->mUnk48C.fn_801231D0(22) != 0 &&
                   ((b == 0 && a == -1) || Config::instance_->mUnk48C.fn_801231D0(2) == 0)) {
            fn_800E610C();
            canCharge = false;
        } else {
            canCharge = fn_800E73EC(task, a, b);
        }
    }
    bool charge = canCharge && fn_80178078() < 0.3f;
    switch (mParam->mUnk11C) {
    case 0:
    case 1:
    case 2:
        charge = charge && !mUnk12A7_40;
        break;
    case 3:
    case 4:
        charge = charge && !mStatus.fn_8013A16C(4);
        break;
    }
    if (charge) {
        int time = mUnk12A4_80 ? 12 : 6;
        if (Config::instance_->mUnk48C.fn_801240B4(9) != 0 && task->fn_803761AC() && fn_8016DCD4() &&
            mStatus.fn_80134134(46) == 0 && task->mUnk5674 != 0) {
            if (mUnkFB8 >= time) {
                switch (db::GetPlayerTypeFromCharaId(mCharaId)) {
                case 0:
                    if (fn_80219344(this, 1) != 0 && task->fn_80375184() && mStatus.GetUnk08Rate() >= 0.25f &&
                        !mStatus.fn_8013A16C(4)) {
                        if (lbl_8087F610 == 0) {
                            StartCharge(fn_80219344(this, 1), 0, 0);
                        } else {
                            StartCharge(db::GetSkill(mStatus.mUnk2CC[mUnk145C].mUnk00[0]), 0, 0);
                        }
                    }
                    break;
                case 2:
                case 3:
                    if (lbl_8087F610 != 0 && mStatus.mUnk2CC[mUnk145C].mUnk00[0] > 0 && mStatus.GetUnk08Rate() >= 0.25f &&
                        !mStatus.fn_8013A16C(4)) {
                        StartCharge(db::GetSkill(mStatus.mUnk2CC[mUnk145C].mUnk00[0]), 0, 0);
                    }
                    break;
                case 6:
                    if (mStatus.mUnk2CC[mUnk145C].mUnk00[0] != fn_8021921C(this, 4)) {
                        fn_800E9110();
                    }
                    break;
                case 1:
                case 4:
                case 5:
                    fn_800E9110();
                    break;
                default:
                    if (mStatus.mUnk2CC[mUnk145C].mUnk00[0] > 0) {
                        switch (mParam->mUnk11C) {
                        case 0:
                        case 1:
                        case 2:
                            if (mCharaId == 700018) {
                                if (!mStatus.fn_8013A16C(4)) {
                                    fn_800E9110();
                                }
                            } else if (mCharaId == 700022 || mCharaId == 700023) {
                                SetProgramControl(new (MEMORY_TAG_3, "", "", 0) chr::ControlZanTackle(this));
                            } else if (mStatus.GetUnk08Rate() >= 0.25f && !mStatus.fn_8013A16C(4)) {
                                StartCharge(db::GetSkill(mStatus.mUnk2CC[mUnk145C].mUnk00[0]), 0, 0);
                            }
                            break;
                        default:
                            fn_800E9110();
                            break;
                        }
                    }
                    break;
                }
            }
            mUnkFB8 += 1.0f;
        } else {
            charge = false;
        }
    }
    if (!charge && mUnkFB8 > 0.0f) {
        fn_8016DA4C();
    }
    fn_800E7BB0();
}

// 0x800E70EC
int BattleCharaTask::fn_800E70EC(int a, int b, int c) {
    if (mUnk1424 == 0 || a != 0) {
        SetConfig* setConfig = SetConfig::instance_;
        Config* config = Config::instance_;
        if (setConfig->mUnk28 != 0 && !mUnk12A9_01 && c == 0 && config->mUnk48C.fn_801231D0(4) != 0 &&
            !mUnk12A4_80) {
            if (a == 0) {
                CharaTask* target =
                    BattleTask::GetInstance()->fn_800FFE68(this, fn_80178018(), 0, 0, config->mPlayer.mBtnAtkCorrectRadius,
                                                           config->mPlayer.mBtnAtkCorrectTheta);
                if (target != 0) {
                    fn_800E8688(200, 1, target, &target->mPosition, 0, 0);
                } else {
                    fn_800E8688(200, 1, 0, 0, 0, 0);
                }
            }
            return 1;
        }
    }
    return 0;
}

// 0x800E7214
int BattleCharaTask::fn_800E7214(BattleTask::LockOnPoint& point, int a) {
    Config* config = Config::instance_;
    if (mUnk12A4_80 || mUnk12A9_01) {
        return 0;
    }
    if (SetConfig::instance_->mUnk28 == 0) {
        if (fn_80178078() < 0.4f || mUnk1424 > 0) {
            return 0;
        }
    } else {
        return 0;
    }
    float length = config->mPlayer.mUnk04;
    atn::Vector3 rotation = fn_80178018();
    bool front = true;
    if (mUnk12A4_80) {
        front = atn::fn_80013404(atn::NormalizeAngle(rotation.y - mRotation.y)) > (float)M_PI / 2.0f;
    }
    if (a != 0) {
        length *= 1.2f;
    }
    if (front) {
        if (BattleTask::instance_->fn_801004FC(point, this, rotation, length, config->mPlayer.mUnk08)) {
            if (a == 0 || mUnk1440 != point.mChara || SetConfig::instance_->mUnk28 != 0) {
                mUnk1440 = point.mChara;
                return 1;
            }
        }
        if (BattleTask::instance_->fn_80100BB8(point, this, rotation, config->mPlayer.mUnk04, config->mPlayer.mUnk08) !=
            0) {
            return 1;
        }
    }
    return 0;
}

// 0x800E73EC
bool BattleCharaTask::fn_800E73EC(GameTask* task, int a, int b) {
    Config* config = Config::instance_;
    GameCamera* camera = &task->mCamera;
    bool result = true;
    if (config->mUnk48C.fn_801231D0(17) != 0) {
        fn_8037EF30(camera, 0, 1, -1.0f);
        mUnkFC0 = 0;
    }
    if (Config::instance_->mUnk48C.fn_801240B4(18) != 0 && !mUnk12AA_02) {
        if (!mUnk12A4_80) {
            fn_80155DAC(1);
        }
    } else if ((Config::instance_->mUnk48C.fn_801240B4(7) != 0 || mUnk12A9_01) && (!mUnk12A4_80 || !mUnk12A4_40) &&
               !mUnk12AA_02) {
        atn::SE::Play(SE_NAMES[0], mPosition, 1.0f, 0, -1);
        if (GameTask::instance_->GetGlobalFlag(239) == 0 && GameTask::instance_->GetGlobalFlag(238) == 1) {
            GameTask::instance_->SetGlobalFlag(239, 1, 0);
        }
        if (mUnkFC0 == 0) {
            if (mUnkFC4 != 0) {
                mUnkFC0 = mUnkFC4;
            } else {
                mUnkFC0 = BattleTask::GetInstance()->fn_800FFE68(this, fn_80178018(), 0, 1, config->mPlayer.mLockOnLen,
                                                             config->mPlayer.mLockOnTheta);
            }
        }
        mUnk12A7_20 = 1;
    } else if (fn_800E70EC(0, a, b) != 0) {
        result = false;
    } else {
        mUnkFC0 = 0;
        mUnk12A7_20 = 0;
        BattleTask::LockOnPoint point;
        if (fn_800E7214(point, 0) != 0) {
            fn_800E8688(200, 0, point.mChara, &point.mPosition, 0, fn_80041A28(0, this, point.mChara));
        }
    }
    return result;
}

// 0x800E7650
void BattleCharaTask::fn_800E7650(GameTask* task, int, int) {
    Config* config = Config::instance_;
    GameCamera* camera = &task->mCamera;
    mUnk12A7_20 = 0;
    if (mCtrlMode != 1) {
        mUnk12A7_10 = 0;
        mUnkFC0 = 0;
        return;
    }
    if (mUnk12A4_08) {
        mUnkFC0 = 0;
        mUnk12A7_10 = 0;
    } else if (mUnk1208 != 0 || mUnk12A7_08 || mUnkF54 != 0 || mUnk139C != 0) {
        mUnkFC0 = 0;
        mUnk12A7_20 = 0;
        mUnk12A7_10 = 0;
        if (Config::instance_->mUnk48C.fn_801231D0(17) != 0) {
            fn_8037EF30(camera, 0, 1, -1.0f);
        }
    } else if (mUnk12A4_80) {
        mUnkFC0 = 0;
        mUnk12A7_10 = 0;
    } else if (mUnk12A7_40) {
        mUnkFC0 = 0;
        mUnk12A7_10 = 0;
        if (Config::instance_->mUnk48C.fn_801240B4(18) == 0) {
            fn_80155DAC(0);
        }
    } else if (mUnk12A7_10) {
        if (Config::instance_->mUnk48C.fn_801231D0(22) != 0) {
            int mode = Config::instance_->mSurround.mMode;
            if (!mUnk12A6_04 || mode != 1) {
                atn::Vector3 direction(0.0f, 0.0f, 1.0f);
                direction.fn_80011410(atn::RotMatrixY(fn_80178018().y));
                fn_80155790(direction);
                if (mUnk12A6_04 && mode == 2) {
                    if (mUnk12A6_04) {
                        for (SurroundChara* it = mSurroundCharas.begin(); it != mSurroundCharas.end(); ++it) {
                            it->mChara->fn_80155790(direction);
                        }
                    }
                }
            }
        }
        if (mUnk12A4_80) {
            mUnkFC0 = 0;
        } else if (Config::instance_->mUnk48C.fn_801231D0(30) == 0) {
            BattleTask::instance_->fn_80108A54(this);
        }
        mUnk12A7_10 = 1;
        if (Config::instance_->mUnk48C.fn_801240B4(7) == 0) {
            mUnk12A7_10 = 0;
        }
    } else {
        mUnkFC0 = 0;
        mUnk12A7_10 = 0;
        if (Config::instance_->mUnk48C.fn_801231D0(17) != 0) {
            fn_8037EF30(camera, 0, 1, -1.0f);
            mUnkFC0 = 0;
        } else if (Config::instance_->mUnk48C.fn_801240B4(7) != 0) {
            atn::SE::Play(SE_NAMES[0], mPosition, 1.0f, 0, -1);
            if (GameTask::instance_->GetGlobalFlag(239) == 0 && GameTask::instance_->GetGlobalFlag(238) == 1) {
                GameTask::instance_->SetGlobalFlag(239, 1, 0);
            }
            if (mUnkFC0 == 0) {
                mUnkFC0 = BattleTask::GetInstance()->fn_800FFE68(this, fn_80178018(), 0, 1, config->mPlayer.mLockOnLen,
                                                                 config->mPlayer.mLockOnTheta);
            }
            mUnk12A7_10 = 1;
            fn_8037EF30(camera, 0, 1, -1.0f);
        } else if (Config::instance_->mUnk48C.fn_801240B4(18) != 0) {
            fn_80155DAC(1);
        }
    }
    if (fn_801237F0(&Config::instance_->mUnk48C, 23) != 0) {
        fn_801E9ECC(lbl_8087F120, -1, 1);
        atn::SE::Play(SE_NAMES[4], 1.0f, 0, -1);
    } else if (fn_801237F0(&Config::instance_->mUnk48C, 24) != 0) {
        fn_801E9ECC(lbl_8087F120, 1, 1);
        atn::SE::Play(SE_NAMES[4], 1.0f, 0, -1);
    } else if (fn_801237F0(&Config::instance_->mUnk48C, 26) != 0) {
        fn_801E97DC(lbl_8087F120);
        atn::SE::Play(SE_NAMES[4], 1.0f, 0, -1);
    } else {
        fn_801237F0(&Config::instance_->mUnk48C, 27);
    }
    if (Config::instance_->mUnk48C.fn_801231D0(6) != 0 && (!mUnk12A4_80 || mUnkC48 != 0) && mUnk640 <= 0 &&
        mUnkFB0 <= 0) {
        mUnk12AA_01 = 0;
        fn_800E8FB8();
    }
    fn_800E7BB0();
}

// 0x800E7BB0
void BattleCharaTask::fn_800E7BB0() {
    if (mUnk648 == 0) {
        return;
    }
    int skillId = 0;
    if (mType == 0 || mType == 3) {
        if (mStatus.fn_80134134(13) != 0) {
            skillId = 6043;
        } else if (mStatus.fn_80134134(41) != 0) {
            skillId = 6011;
        } else if (mStatus.mUnk228 >= 1.0f && fn_80219344(this, 5) != 0) {
            skillId = mStatus.mUnk2CC[3].mUnk00[0];
        }
    }
    bool start = false;
    if (fn_8016DDB0(0) && skillId > 0) {
        if (skillId == 6004 || skillId == 6005) {
            if (mType == 0 || (mAIData.mUnkC0 > 0 && mAIData.mTarget != 0)) {
                const db::Skill* skill = db::GetSkill(skillId);
                AiTarget* target = lbl_8087EE68 != 0 ? lbl_8087EE68->fn_800185B4(this, skill) : 0;
                if (Config::instance_->mAutoTensionSkillFriend != 0 || target != 0) {
                    start = true;
                }
            }
        } else if (mType == 0 || (mAIData.mUnkC0 > 0 && mAIData.mTarget != 0)) {
            const db::Skill* skill = db::GetSkill(skillId);
            AiTarget* target = lbl_8087EE68 != 0 ? lbl_8087EE68->fn_800185B4(this, skill) : 0;
            if (Config::instance_->mAutoTensionSkillFriend != 0 || target != 0) {
                start = true;
            }
        }
    }
    if (start && skillId > 0) {
        switch (skillId) {
        case 6004:
        case 6005:
            if (GameTask::instance_ != 0 && GameTask::instance_->fn_8036DAA8(this)) {
                SetProgramControl(new (MEMORY_TAG_0, "", "", 0) chr::ControlOverdrive(this, skillId));
            }
            break;
        case 6021:
        case 6022:
        case 6023:
        case 6024:
        case 6033:
        case 6034:
            if (mType != 0) {
                StartCharge(db::GetSkill(skillId), 0, 0);
            }
            break;
        case 6031:
        case 6032:
            fn_8016125C(&mStatus.mUnk2CC[3], this, 371, 0, 10.0f);
            break;
        default:
            if ((mStatus.mUnk0C & 4) != 4) {
                const db::Skill* skill = db::GetSkill(skillId);
                mPrevSkill = mSkill;
                mSkill = skill;
                mUnkF7C = this;
                mUnkF6C = mPosition;
                if (mType != 0) {
                    fn_8015F568(mUnkF6C, this, skill);
                }
            }
            break;
        }
    } else if (mType == 0) {
        int playerType = db::GetPlayerTypeFromCharaId(mCharaId);
        if (playerType == 0 || playerType == 2) {
            fn_800E7F04();
        }
    }
}

// 0x800E7F04
void BattleCharaTask::fn_800E7F04() {
    Config* config = Config::instance_;
    fn_80210220(config->mAttractHate.mParamIndex);
    if (mUnk1428 != 0 && mUnk1428->mUnk12A4_10) {
        if (Config::instance_->mUnk48C.fn_801231D0(8) != 0 && mUnk1430 <= 0 && config->mAttractHate.mButtonReset != 0) {
            const db::Skill* skill = 0;
            int playerType = db::GetPlayerTypeFromCharaId(mCharaId);
            if (config->mAttractHate.mExplosion != 0 && mStatus.fn_801346C8(61, 0) && mStatus.fn_8012F3D8() > 0 &&
                BattleTask::instance_ != 0) {
                int stage = mStatus.fn_8012F3D8();
                if (stage == 1) {
                    skill = db::GetSkill(playerType == 2 ? 513 : 503);
                } else if (stage == 2) {
                    skill = db::GetSkill(playerType == 2 ? 514 : 504);
                } else {
                    skill = db::GetSkill(playerType == 2 ? 515 : 505);
                }
            }
            if (skill != 0) {
                BattleTask* battle = BattleTask::instance_;
                battle->Explode(this, skill, battle->GetHitId(), mPosition, mRotation, 0.0f, 0, 30, -1, -1, 1.0f);
                BattleTask::instance_->fn_80107168(skill->mId, 0, 0, mUnk1428->GetModel(), lbl_807C7030, lbl_807C7030, 1.0f,
                                                   atn::Color(1.0f, 1.0f, 1.0f, 1.0f));
                BattleTask::instance_->fn_80107208(skill->mId, mUnk1428->GetPosition(), 1.0f);
                const db::Skill* bullet = skill->mUnk6C > 0 ? db::GetSkill(skill->mUnk6C) : 0;
                if (bullet != 0) {
                    atn::static_vector<CharaTask*, 32> targets;
                    for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
                        if (enemy->IsUnkD() && !enemy->IsUnkJ() && fn_8016F3D0(enemy, 1) == 0 &&
                            (enemy->mStatus.mUnk0C & 0x800) == 0x800) {
                            targets.push_back(enemy);
                        }
                    }
                    int num = targets.size() < 7 ? 7 : targets.size();
                    int hitId = BattleTask::instance_->GetHitId();
                    for (int i = 0; i < num; i++) {
                        atn::Vector3 direction = fn_8014052C() * atn::RotMatrixY(i * (2.0f * (float)M_PI / num));
                        direction.y += 0.4f;
                        if (targets.size() != 0) {
                            HomingParam homing;
                            homing.mTarget = targets[i % targets.size()];
                            homing.mUnk10 = 0.4f * (float)M_PI;
                            homing.mUnk18 = 0.0f;
                            homing.mHitId = hitId;
                            BattleTask::GetInstance()->Throw(this, bullet, fn_801781B0(), direction, &homing, 0x2006, 0,
                                                             0.0f, 1.0f);
                        } else {
                            BattleTask::GetInstance()->Throw(this, bullet, fn_801781B0(), direction, 0, 2, 0, 0.0f, 1.0f);
                        }
                    }
                }
            }
            mUnk1428->fn_80164DCC(skill == 0);
            mUnk1428 = 0;
            mUnk14A8_08 = 1;
        }
    } else if ((mUnk1428 == 0 || !mUnk1428->mUnk12A4_08) && fn_8016DDB0(1) && mUnk1430 <= 0 &&
               mStatus.fn_801346C8(10, 0) && lbl_8087F610 == 0) {
        bool start = false;
        if (Config::instance_->mUnk48C.fn_801231D0(8) != 0) {
            start = true;
        }
        if (start) {
            mUnk1428 = this;
            if (mUnk1428 != 0) {
                mUnk1428->fn_801647BC();
                mUnk14A8_08 = 1;
                mUnk1430 = config->mAttractHate.mCoolDownFrame;
            }
            BattleTask::instance_->fn_8010AB94();
        }
    }
    if (mUnk1430 > 0) {
        mUnk1430--;
    }
}

// 0x800E854C
void BattleCharaTask::DamagedSub(AttackInfo& info) {
    if (mType == 0) {
        if ((mStatus.mUnk0C & 0x20) == 0x20) {
            fn_80164DCC(1);
            if (mCtrlMode != 6 || (mUnk560 != 23 && mUnk560 != 59 && mUnk560 != 142)) {
                fn_8015E7A0(info.mUnk28 * 5.0f, -1, 0);
            }
            SetDead();
        }
    } else {
        vfunc56(info);
    }
}

// 0x800E8630
void BattleCharaTask::SetDead() {
    CharaTask::SetDead();
    if (!mUnk12A5_01) {
        mUnk1434 = 30;
    }
    if (GameTask::instance_ != 0) {
        GameTask::instance_->fn_80375184();
    }
    mNextAction.mUnk00 = 0;
}

// 0x800E8688
void BattleCharaTask::fn_800E8688(int skillId, int a, CharaTask* target, const atn::Vector3* position, int b, int kind) {
    if (mUnk12A7_40) {
        return;
    }
    mUnk1460 = 0;
    if (target != 0 && skillId == 200) {
        float distance = (target->mPosition - mPosition).fn_8000D3A4() - target->mUnk5B0;
        if (distance < target->GetSpecialAttackLimit()) {
            int type = target->GetAttackedSpecialType(this);
            if (type != 0) {
                target->StartAttackedSpecialType(type, this);
                switch (type) {
                case 8: {
                    atn::Vector3 direction = target->mPosition - mPosition;
                    direction.y = 0.0f;
                    direction.fn_800F7FF0();
                    mUnk590 = BattleTask::instance_->GetHitId();
                    mUnk594 = 1;
                    mUnk598 = 0;
                    mUnk59C = 0;
                    mUnk59D = 0;
                    mUnk59E = 1;
                    mUnk59F = 0;
                    mUnk5A0 = 1.0f;
                    SetProgramControl(new (MEMORY_TAG_3, "", "", 0) chr::ControlAttackLastOne(
                        this, direction, target, 9, db::GetSkill(226)));
                    mUnk12A7_20 = 0;
                    mActionMode = 1;
                    return;
                }
                case 9:
                case 10:
                case 11:
                case 12: {
                    atn::Vector3 direction = target->mPosition - mPosition;
                    direction.y = 0.0f;
                    direction.fn_800F7FF0();
                    mUnk590 = BattleTask::instance_->GetHitId();
                    mUnk594 = 1;
                    mUnk598 = 0;
                    mUnk59C = 0;
                    mUnk59D = 0;
                    mUnk59E = 1;
                    mUnk59F = 0;
                    mUnk5A0 = 1.0f;
                    SetProgramControl(new (MEMORY_TAG_3, "", "", 0) chr::ControlAttackLastOne(
                        this, direction, target, type, db::GetSkill(226)));
                    mUnk12A7_20 = 0;
                    mActionMode = 1;
                    return;
                }
                }
            }
        }
    }
    if (kind == 1) {
        mUnk59E = 1;
    } else {
        mUnk59E = 0;
    }
    Config* config = Config::instance_;
    float radius = 0.0f;
    int jump = 0;
    if (skillId == 203 || skillId == 205) {
        jump = 1;
    }
    bool found = false;
    atn::Vector3 goal;
    if (position != 0) {
        goal = *position;
        found = true;
    }
    if (!found) {
        CharaTask* chara = mUnkFC4 != 0 ? mUnkFC4 : mUnkFC0;
        if (chara != 0) {
            goal = chara->mUnk614;
            found = true;
            goal.y = chara->mPosition.y;
            radius = chara->mUnk620;
        }
    }
    if (!found && mUnk12A4_80) {
        if (mUnkC48 == 1 || mUnkC48 == 2) {
            mPosition += mUnkC48 == 1 ? mUnkC14 * -5.0f : mUnkC14 * 5.0f;
            atn::Vector3 direction = GameTask::instance_->GetCamera().mCamera.GetDirection();
            direction *= 80.0f;
            goal = mPosition + direction;
            found = true;
            jump = 1;
            fn_801539E0();
        } else if (mUnkC48 == 3) {
            atn::Vector3 direction = GameTask::instance_->GetCamera().mCamera.GetDirection();
            direction *= 80.0f;
            goal = mPosition + direction;
            found = true;
            b = 2;
            jump = 1;
            fn_801539E0();
        } else {
            goal.Set(0.0f, 0.0f, 1.0f);
            goal.fn_80011410(atn::RotMatrixY(mRotation.y));
            goal += mPosition;
            found = true;
        }
    }
    atn::Vector3 rotation = fn_80178018();
    if (mUnk12A7_20) {
        rotation = mRotation;
    }
    if (!found) {
        if (jump != 0) {
            goal.Set(0.0f, 0.0f, 80.0f);
        } else {
            goal.Set(0.0f, 0.0f, 1.0f);
        }
        goal.fn_80011410(atn::RotMatrixY(rotation.y));
        goal += mPosition;
    }
    if (mUnk12A4_80) {
        skillId = 201;
    }
    const db::Skill* skill = db::GetSkill(skillId);
    if (skillId == 200 && mUnk648 != 0) {
        skill = mUnk648->fn_80044C30(0);
    }
    mActionMode = 1;
    if (BattleTask::instance_ != 0) {
        mUnk590 = BattleTask::instance_->GetHitId();
    }
    mUnk12A7_20 = 0;
    if (skillId == 208 || skillId == 229) {
        mUnk594 = -1;
        mUnk59D = 0;
        mUnk59C = 0;
        mUnk59F = 1;
        if (mUnk648 != 0) {
            mUnk648->VFunc04(lbl_807C7030, lbl_807C7030, 0, 200);
        }
        mPrevSkill = mSkill;
        mSkill = skill;
    } else if (mUnk14A8_40) {
        mUnk594 = config->mPlayer.mUnk30;
        fn_80157444(skill, goal, radius);
    } else {
        mUnk594 = skillId == 200 ? config->mPlayer.mUnk2C : -1;
        if (kind == 2) {
            fn_8015783C(skill, goal, radius);
        } else if (kind == 4) {
            fn_80157C34(skill, goal, radius);
        } else if (target != 0 && kind == 5) {
            fn_8015802C(skill, target);
        } else {
            fn_801562A0(skill, goal, b, radius, jump, a, 0);
        }
    }
    mUnk598 = 0;
    if (config->mPlayer.mUnkD4 != 0) {
        bool manual = false;
        if (IsPlayer() && SetConfig::instance_->mUnk28 != 0) {
            manual = true;
        }
        if (manual && skillId == 200) {
            mUnk5A0 = config->mPlayer.mManualPower;
        } else {
            mUnk5A0 = 1.0f;
        }
    } else {
        mUnk5A0 = 1.0f;
    }
    mUnk14A8_40 = 0;
    mUnk14A8_20 = 0;
    mUnk1424 = skill != 0 ? skill->mUnk68 : db::GetSkill(200)->mUnk68;
}

// 0x800E8FB8
void BattleCharaTask::fn_800E8FB8() {
    if (mUnk648 == 0) {
        return;
    }
    atn::Vector3 position;
    atn::Vector3 direction;
    fn_800E932C(position, direction, 1);
    int skillId = fn_801EA01C(lbl_8087F120);
    const db::wp::BuffSP* buff = mStatus.fn_80134134(61);
    if (buff != 0 && db::GetSkill(buff->mUnk00->mUnk04) != 0 &&
        lbl_8087F120->mItemIds[lbl_8087F120->mUnk150] == 101) {
        skillId = buff->mUnk00->mUnk04;
    }
    if (lbl_8087F610 != 0 && lbl_8087F120->mItemIds[lbl_8087F120->mUnk150] == 101) {
        if (mParam->mUnk11C == 3 || mCharaId == 700018) {
            const db::Skill* skill = db::GetSkill(mStatus.mUnk2CC[mUnk145C].mUnk00[1]);
            if (skill != 0 && skill->mUnkC8 > 0) {
                skillId = skill->mUnkC8;
            }
        } else if (mCharaId == 700022 || mCharaId == 700023) {
            skillId = mStatus.mUnk2CC[1].mUnk00[1];
        }
    }
    if (skillId > 0) {
        fn_80165C5C(skillId, position, direction);
    }
}

// 0x800E9110
void BattleCharaTask::fn_800E9110() {
    const SkillPack& pack = mStatus.mUnk2CC[mUnk145C];
    const db::Skill* skill = db::GetSkill(pack.mUnk00[0]);
    atn::Vector3 position = mPosition;
    atn::Vector3 offset(0.0f, 0.0f, 50.0f);
    if (mUnk12A4_80 && mUnkC48 != 0) {
        atn::Vector3 start;
        atn::Vector3 direction;
        fn_800E932C(start, direction, 1);
        offset = direction * 50.0f;
    } else {
        offset.fn_80011410(atn::RotMatrixY(mRotation.y));
    }
    position += offset;
    if (skill->mUnk02 == 3 || skill->mUnk02 == 4) {
        position = mPosition + fn_8014052C() * 0.1f;
    }
    if (mUnk12A7_40) {
        GameTask::instance_->mCamera.SetMode(3);
    }
    fn_8015F568(position, 0, skill);
    mUnkFC0 = 0;
    mUnk12A7_10 = 0;
}

// 0x800E932C
void BattleCharaTask::fn_800E932C(atn::Vector3& position, atn::Vector3& direction, int a) {
    atn::Vector3 shot = mPosition;
    if (mUnk648 != 0 && mUnk648->mCategory != 0) {
        shot = mUnk648->fn_80044BD4();
    }
    if (mUnk12A7_40) {
        if (mCharaId == 700022) {
            shot = mModel.GetNodeMatrix("ef_locater01")->GetTranslation();
        } else if (mCharaId == 700023) {
            shot = mModel.GetNodeMatrix("rightwepoint")->GetTranslation();
        }
    }
    if (mUnk12A4_80) {
        if (mUnkC48 == 0) {
            int side = fn_80153B44();
            if (side == 0) {
                atn::Matrix3x4 matrix = atn::RotMatrixY(mRotation.y);
                direction.Set(0.0f, 0.0f, 1.0f);
                direction.fn_80011410(matrix);
                atn::Vector3 offset(-3.0f, 15.0f, 4.0f);
                offset.fn_80011410(matrix);
                position = mPosition;
                position += offset;
            } else {
                direction.Set(0.0f, 0.0f, -1.0f);
                direction.fn_80011410(atn::RotMatrixY(mRotation.y));
                float offset = 0.0f;
                switch (side) {
                case 1:
                    offset = 5.0f;
                    break;
                case 2:
                    offset = -5.0f;
                    break;
                }
                position = mPosition;
                position += direction * (mUnk5B0 + 0.1f);
                position.y += mUnk5B4;
                position.x += offset * cosf(mRotation.y);
                position.z += -offset * sinf(mRotation.y);
            }
        } else {
            atn::Camera& camera = GameTask::instance_->mCamera.mUnk1F4;
            direction = camera.GetDirection();
            position = fn_8017C9AC();
            if (mUnk648 != 0 && mUnk648->mCategory != 0) {
                atn::ColliEntry entry;
                if (lbl_8087EE98->fn_8004ED34(&entry, position, position + direction * 800.0f, 4, &mColliCapsule, 0) !=
                    0) {
                    if (a != 0) {
                        direction = entry.mUnk04 - shot;
                    } else {
                        const atn::Matrix3x4* matrix = mModel.GetNodeMatrix("spine1");
                        direction = entry.mUnk04 - (matrix != 0 ? matrix->GetTranslation() : mUnk648->fn_80044BD4());
                    }
                    if (direction.GetSquareLength() < 0.0001f) {
                        direction = camera.GetDirection();
                    } else {
                        direction.fn_800F7FF0();
                    }
                    if (direction.fn_801A03E8(camera.GetDirection()) < 0.258819f) {
                        direction = camera.GetDirection();
                    }
                }
            }
        }
    } else if (mUnk12A7_40) {
        atn::Camera& camera = GameTask::instance_->mCamera.mUnk1F4;
        direction = camera.GetDirection();
        position = fn_8017C9AC();
        if (mUnk648 != 0) {
            atn::ColliEntry entry;
            if (lbl_8087EE98->fn_8004ED34(&entry, position, position + direction * 800.0f, 4, &mColliCapsule, 0) != 0) {
                if (a != 0) {
                    direction = entry.mUnk04 - shot;
                } else if (mUnk12A9_08) {
                    const atn::Matrix3x4* matrix = mModel.GetNodeMatrix("leftshoulder");
                    direction = entry.mUnk04 - (matrix != 0 ? matrix->GetTranslation() : mUnk648->fn_80044BD4());
                } else {
                    const atn::Matrix3x4* matrix = mModel.GetNodeMatrix("spine1");
                    direction = entry.mUnk04 - (matrix != 0 ? matrix->GetTranslation() : mUnk648->fn_80044BD4());
                }
                if (direction.GetSquareLength() < 0.0001f) {
                    direction = camera.GetDirection();
                } else {
                    direction.fn_800F7FF0();
                }
                if (direction.fn_801A03E8(camera.GetDirection()) < 0.258819f) {
                    direction = camera.GetDirection();
                }
            }
        }
    } else {
        atn::Matrix3x4 matrix = atn::RotMatrixY(mRotation.y);
        direction.Set(0.0f, 0.0f, 1.0f);
        direction.fn_80011410(matrix);
        atn::Vector3 offset(-3.0f, 15.0f, 4.0f);
        offset.fn_80011410(matrix);
        position = mPosition;
        position += offset;
    }
    if ((mUnk648 != 0 && mUnk648->mCategory != 0) || mCharaId == 700022 || mCharaId == 700023) {
        position = shot;
    }
}

// 0x800E9ED8
void BattleCharaTask::fn_800E9ED8() {
    switch (mActionMode) {
    case 0:
        if (mCtrlMode == 6 &&
            (mUnk560 == 2 || mUnk560 == 3 || (mUnk560 >= 17 && mUnk560 < 24 && mUnk560 != 20) || mUnk560 == 39 ||
             mUnk560 == 52 || mUnk560 == 53 || mUnk560 == 65 || mUnk560 == 67 || mUnk560 == 71 || mUnk560 == 99 ||
             (mUnk560 >= 110 && mUnk560 < 120) || (mUnk560 >= 123 && mUnk560 < 128) || mUnk560 == 142)) {
            mAIData.mUnk2B0 = 0;
            ControlAction();
        } else if (mCtrlMode == 6 && mUnk560 == 10) {
            if (mModel.GetMotionFrame(0) > 9.0f && mModel.GetMotionFrame(0) < 12.0f) {
                if (mControl) {
                    chr::ControlGuardCounter* control =
                        static_cast<chr::ControlGuardCounter*>(mControl.get());
                    if (control != 0) {
                        control->SetUnk1C(1);
                        if (fn_8016E484()) {
                            fn_800EB270(fn_8021AF98(2));
                        } else {
                            fn_800EB270(mType == 2 ? 229 : 208);
                        }
                    }
                }
            }
        } else if (mCtrlMode == 7) {
            atn::Vector3 move = mPosition;
            ControlAction();
            move -= mPosition;
            if (mUnk570 > 0.4f && (float)__fabs(move.x) < 0.2f && (float)__fabs(move.y) < 0.2f &&
                (float)__fabs(move.z) < 0.2f) {
                mAIData.mUnk2B0++;
                if (mAIData.mUnk2B0 > 1) {
                    if (fn_8016F67C()) {
                        atn::Vector3 direction(0.0f, 0.0f, 1.0f);
                        direction.fn_80011410(atn::RotMatrixY(mRotation.y));
                        StartMountle(direction);
                        mAIData.mUnk2B0 = 0;
                    } else if (fn_801725EC(mPosition, mUnk574, 0)) {
                        mAIData.mUnk2B0 = 0;
                    }
                }
            } else {
                mAIData.mUnk2B0 = 0;
            }
        } else if (mAIData.mUnkE2 == 5 && mAIData.mUnkE6 == 2) {
            if (mType == 2 && mModel.GetMotion(371) != 0 && Config::instance_->mUnk080 > 0 &&
                !mStatus.mUnkE8.fn_801404E0(0x1000)) {
                mActionMode = 5;
                fn_80158EF0(Config::instance_->mUnk080);
            } else {
                int skillId = 0;
                if (mUnk648 != 0 && mUnk648->mParam != 0) {
                    skillId = mUnk648->mParam->mUnkAC[0];
                }
                fn_800EB270(skillId);
            }
        } else if (mAIData.mUnkE2 == 6 && mAIData.mUnkE6 >= 1) {
            fn_800EB4AC();
        } else {
            atn::Vector3 move = mPosition;
            if (lbl_8087F610 == 0) {
                ControlAction();
            } else if (mType == 3 && PlayerManager::instance_ != 0 && PlayerManager::instance_->GetHead() == this) {
                bool wasC = IsUnkC();
                ControlAction();
                if (wasC && !(mCtrlMode == 6 && mUnk560 == 28) && GameTask::instance_ != 0 && GameTask::instance_->mCamera.mMode == 6) {
                    GameTask::instance_->fn_803748E0(1);
                    GameTask::instance_->mCamera.mUnk8E0 = 1;
                }
            } else {
                ControlAction();
            }
            move -= mPosition;
            if (mUnk570 > 0.4f && (float)__fabs(move.x) < 0.2f && (float)__fabs(move.y) < 0.2f &&
                (float)__fabs(move.z) < 0.2f) {
                mAIData.mUnk2B0++;
                if (mAIData.mUnk2B0 > 1) {
                    CharaTask* guard = 0;
                    if (fn_8016F67C()) {
                        atn::Vector3 direction(0.0f, 0.0f, 1.0f);
                        direction.fn_80011410(atn::RotMatrixY(mRotation.y));
                        StartMountle(direction);
                        mAIData.mUnk2B0 = 0;
                    } else if (!mUnk14A8_02 && fn_801725EC(mPosition, mUnk574, &guard)) {
                        if (mAIData.mUnkE2 == 5 && mAIData.mUnkE6 == 1 && mAIData.mUnkD0 == 0 && mAIData.mTarget != 0) {
                            atn::Vector3 up(0.0f, 1.0f, 0.0f);
                            atn::Vector3 direction(0.0f, 0.0f, 1.0f);
                            direction.fn_80011410(atn::RotMatrixY(mRotation.y));
                            atn::Vector3 side;
                            PSVECCrossProduct((const Vec*)&direction, (const Vec*)&up, (Vec*)&side);
                            mUnkC14 = side;
                            mActionMode = 1;
                            if (BattleTask::instance_ != 0) {
                                mUnk590 = BattleTask::instance_->GetHitId();
                            }
                            mUnk594 = -1;
                            CharaTask* target = mAIData.mTarget;
                            fn_801562A0(db::GetSkill(200), target->mPosition, 1, target->GetUnk5B0(), 1, 0, guard);
                        }
                        mAIData.mUnk2B0 = 0;
                    }
                }
            } else {
                mAIData.mUnk2B0 = 0;
            }
        }
        break;
    case 1:
        if (fn_80158BB4()) {
            mActionMode = 0;
            if (mUnk560 != 21 && mUnk560 != 22 && mUnk560 != 23 && mUnk560 != 71 && mUnk560 != 142 && mCtrlMode != 7) {
                fn_8016EB48(1, 1, 1);
            }
        }
        UpdateAttackSpeed();
        ControlAction();
        if (BattleTask::instance_ != 0 && fn_80158CA4()) {
            if (mControl && mControl->VFunc10() > mUnk598) {
                mUnk598 = mControl->VFunc10();
                mUnk594 = 1;
                mUnk590 = BattleTask::instance_->GetHitId();
            }
            if (mUnk594 != 0) {
                fn_80144710();
                AttackResult results[8];
                int num = BattleTask::instance_->Attack(results, 8, this, mSkill, mUnk590, 0.0f, 30, mUnk594);
                if (num > 0) {
                    if (mUnk594 > 0) {
                        mUnk594 -= num;
                    }
                    bool hit = false;
                    for (int i = 0; i < num; i++) {
                        if ((results[i].mUnk04 & 8) == 8) {
                            hit = true;
                        }
                    }
                    if (hit && (mUnk560 == 4 || mUnk560 == 5)) {
                        mUnk14A8_20 = 1;
                    }
                }
            }
        }
        break;
    case 5:
        if (mCtrlMode != 6 || mUnk560 != 12) {
            mActionMode = 0;
            ControlAction();
        } else {
            ControlAction();
            if (static_cast<chr::ControlAttackSetup*>(mControl.get())->IsEnd()) {
                int skillId = 0;
                if (mUnk648 != 0 && mUnk648->mParam != 0) {
                    skillId = mUnk648->mParam->mUnkAC[0];
                }
                fn_800EB270(skillId);
            }
        }
        break;
    case 2:
        if (lbl_8087F610 == 0) {
            vfunc58();
        } else if (mType == 3 && PlayerManager::instance_ != 0 && PlayerManager::instance_->GetHead() == this) {
            vfunc57();
        } else {
            vfunc58();
        }
        break;
    case 3:
    case 4:
        ControlAction();
        break;
    }
    fn_800E7BB0();
}

// 0x800EA9D4
void BattleCharaTask::vfunc57() {
    if (!fn_8015EB2C()) {
        ControlAction();
        mUnk1450 = 0;
        return;
    }
    if (mUnkF50 == 0 && !fn_80175AEC() && !(mCtrlMode == 6 && mUnk560 == 101)) {
        if (lbl_8087F610 != 0) {
            if (mUnk1450 == 0) {
                EventHookList::Instance().Call(5, this, (gmk::ScriptParam*)0);
                mColliCapsule.ClearFlags(1);
                SetTaskPause(1);
                mUnk1450 = 1;
            }
        } else if (mUnk1450 > 0) {
            mUnk1450--;
            if (mUnk1450 == 0) {
                const db::Skill* skill = db::GetSkill(10001);
                if (!IsUnkI()) {
                    mStatus.SetCondition(0x20, 0);
                }
                DamageResult result;
                fn_8003EA3C(&result, skill, this, this, 0, &lbl_807C6B90, 0, 0);
            }
        } else {
            EventHookList::Instance().Call(5, this, (gmk::ScriptParam*)0);
            mColliCapsule.ClearFlags(1);
            if (mStatus.mUnk224 <= 0) {
                SetTaskPause(1);
                if (GameTask::instance_->GetGlobalFlag(102) == 0) {
                    GameTask::instance_->fn_80370C6C();
                }
            } else {
                mUnk1450 = 30;
            }
        }
    } else {
        ControlAction();
    }
}

// 0x800EACEC
void BattleCharaTask::vfunc58() {
    if (!fn_8015EB2C()) {
        ControlAction();
        mUnk1450 = 0;
        return;
    }
    mColliCapsule.ClearFlags(1);
    if (mUnk12A5_01) {
        if (mUnkF50 == 0 && !fn_80175AEC() && !(mCtrlMode == 6 && mUnk560 == 101)) {
            if (mUnk1450 > 0) {
                if (GameTask::instance_ == 0 || GameTask::instance_->GetGlobalFlag(172) == 0) {
                    mUnk1450--;
                }
                if (mUnk1450 == 0) {
                    const db::Skill* skill = db::GetSkill(10001);
                    if (!IsUnkI()) {
                        mStatus.SetCondition(0x20, 0);
                    }
                    DamageResult result;
                    fn_8003EA3C(&result, skill, this, this, 0, &lbl_807C6B90, 0, 0);
                    if (mType == 3 && GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(5) == 0) {
                        GameTask::instance_->fn_803750E4(439);
                    }
                }
            } else if (mStatus.mUnk224 <= 0) {
                SetTaskPause(1);
            } else {
                mUnk1450 = 600;
            }
        } else {
            ControlAction();
        }
    } else {
        mUnk12A4_02 = 1;
        fn_800EAECC();
    }
}

// 0x800EAECC
void BattleCharaTask::fn_800EAECC() {
    if (mUnk1434 > 0) {
        if (!mUnk12A7_04) {
            if (mUnk1434 == 30) {
                fn_800EB7A0();
            } else if (mUnk1434 == 15) {
                if (mUnk146C != 44) {
                    BattleTask::instance_->fn_80105BD8(&mModel);
                    atn::SE::Play(SE_NAMES[2], mPosition, 1.0f, 0, -1);
                }
                StopModelEfp(1);
            }
        }
        mUnk1434--;
    } else {
        if (!mUnk12A6_80 && !(mCtrlMode == 6 && mUnk560 == 59)) {
            fn_800EE360();
        }
        mUnk12A6_80 = 1;
        fn_801765D8();
    }
}

// 0x800EAFD4
void BattleCharaTask::vfunc56(AttackInfo& info) {
    if (mUnk12A7_04) {
        return;
    }
    if (mCtrlMode != 2 && !(mCtrlMode == 6 && mUnk560 == 29)) {
        fn_8015495C(0, 1, 1, 1);
    }
    if (IsUnkI()) {
        if (mCtrlMode != 6 || (mUnk560 != 23 && mUnk560 != 59 && mUnk560 != 142)) {
            fn_8015E7A0(info.mUnk28 * 5.0f, -1, 0);
        }
        SetDead();
        return;
    }
    if (mType == 3 && info.mUnk64.mAmount > 0) {
        float before = (mStatus.mHP + info.mUnk64.mAmount) / mStatus.mUnkE8.mUnk84;
        float after = mStatus.mHP / mStatus.mUnkE8.mUnk84;
        if (before > 0.3f && after < 0.3f) {
            fn_803E2110(GameUI::instance_, 3, this);
        }
        if (GameTask::instance_->GetGlobalFlag(906) == 1 && info.mAttacker != 0 && info.mAttacker->mType == 0 &&
            GameTask::instance_->GetLocalFlag(250) == 0) {
            GameTask::GetInstance()->SetLocalFlag(250, db::GetPlayerTypeFromCharaId(mCharaId));
        }
    }
    if (mType == 2 && (mStatus.mUnk0C & 0x40) != 0x40 && mAIData.mPick.mState >= 2) {
        if (info.mAttacker != 0 && info.mAttacker->mUnk12A4_10) {
            mAIData.mPick.fn_8011CD84(this, 1);
        } else if (mAIData.mPick.mWarpPointId >= 0 && mAIData.mPick.mState >= 2) {
            if (info.mUnk44 == 1) {
                mAIData.mPick.fn_8011CD84(this, 4);
            } else {
                mAIData.mPick.fn_8011CD84(this, 1);
            }
        }
    }
}

// 0x800EB270
void BattleCharaTask::fn_800EB270(int skillId) {
    Config* config = Config::instance_;
    mActionMode = 1;
    if (BattleTask::instance_ != 0) {
        mUnk590 = BattleTask::instance_->GetHitId();
    }
    mUnk594 = skillId == 200 ? config->mPlayer.mUnk2C : -1;
    mUnk598 = 0;
    mUnk14A8_20 = 0;
    atn::Vector3 position;
    if (skillId == 208 || skillId == 229) {
        mUnk594 = -1;
        mUnk59D = 0;
        mUnk59C = 0;
        mUnk59F = 1;
        if (mUnk648 != 0) {
            mUnk648->VFunc04(lbl_807C7030, lbl_807C7030, 0, 200);
        }
        const db::Skill* skill = db::GetSkill(skillId);
        mPrevSkill = mSkill;
        mSkill = skill;
    } else if (mAIData.mUnkD0 != 0) {
        position = mAIData.mUnkD0->Slot19();
        fn_801562A0(db::GetSkill(skillId), position, 0, 0.0f, 0, 0, 0);
    } else if (mAIData.mTarget != 0) {
        position = mAIData.mTarget->mPosition;
        if (fn_80041A28(0, this, mAIData.mTarget) == 2 && mModel.GetMotion(353) != 0) {
            fn_8015783C(db::GetSkill(skillId), position, mAIData.mTarget->mUnk620);
        } else {
            fn_801562A0(db::GetSkill(skillId), position, 0, mAIData.mTarget->mUnk620, 0, 0, 0);
        }
    } else {
        fn_801561E4(db::GetSkill(skillId));
    }
}

// 0x800EB4AC
void BattleCharaTask::fn_800EB4AC() {
    if (mCtrlMode != 6 && mUnk648 != 0 && mUnk648->mCategory == 1) {
        atn::Vector3 direction = fn_8014052C();
        atn::Vector3 position;
        atn::Vector3 goal;
        atn::Vector3 look = direction;
        position = mUnk648->fn_80044BD4();
        if (mAIData.mUnkD0 != 0) {
            goal = mAIData.mUnkD0->Slot19();
            direction = (goal - position).GetNormalize();
            look = direction;
        } else if (mAIData.mTarget != 0) {
            CharaTask* target = mAIData.mTarget;
            goal = target->mColliCapsule.GetEnd();
            direction = (goal - position).GetNormalize();
            look = (target->mColliCapsule.GetStart() - mColliCapsule.GetStart()).GetNormalize();
        }
        mUnkFA4 = look;
        if (mAIData.mUnkE6 == 2 && mUnk640 <= 0 && mUnkFB0 <= 0) {
            const db::Skill* skill = mUnk648->fn_80044C30(0);
            int skillId = skill != 0 ? skill->mId : 0;
            const db::wp::BuffSP* buff = mStatus.fn_80134134(61);
            if (buff != 0 && db::GetSkill(buff->mUnk00->mUnk04) != 0) {
                skillId = buff->mUnk00->mUnk04;
            }
            fn_80165C5C(skillId, position, direction);
        }
    }
    ControlAction();
}

// 0x800EB7A0
void BattleCharaTask::fn_800EB7A0() {
    if ((GameTask::instance_ == 0 || GameTask::instance_->fn_803754F0() == 0) &&
        Config::instance_->mPlayer.mAddExpImmediately != 0 && lbl_8087F610 == 0 && !mUnk12A5_01 && mType == 2 &&
        (mStatus.mUnk0C & 0x100) != 0x100 && (mStatus.mUnk0C & 0x10000) != 0x10000 &&
        (mUnk13B0 == 0 || mUnk13B0->mType != 2 || (mUnk13B0->mStatus.mUnk0C & 0x10000) == 0x10000)) {
        int level = mStatus.fn_80133BD8(0);
        int exp = mStatus.mUnkE8.mUnk80;
        PlayerTask* player = PlayerManager::instance_->GetHead();
        int first = 0;
        int second = 0;
        int num = 4;
        Inventory::fn_804491F4(first, second, level, exp, 0, 1.0f);
        if (GameTask::instance_ != 0) {
            num = GameTask::instance_->fn_80375D0C();
        }
        if (level > num && Config::instance_->mCurrentLevel == 3) {
            num = level;
        }
        Inventory::fn_80449448(first, second, player->mStatus.mUnk28.mUnk78, num);
        first += second;
        int color = 0;
        float rate = 1.0f;
        atn::Vector3 position = mColliCapsule.GetStart() + atn::Vector3(0.0f, 2.0f * mUnk5B0, 0.0f);
        if ((mAIData.mPick.mFlags & 4) == 4 || (!mAIData.mPick.fn_8011D21C() && (mAIData.mPick.mFlags & 2) == 2)) {
            color = 2;
            rate *= Config::instance_->mPlayer.mPickSucceedBounus;
            if (GameTask::instance_ != 0) {
                GameTask::instance_->fn_803750E4(235);
            }
        }
        if (fn_8017CB2C()) {
            color = 2;
            rate *= Config::instance_->mPlayer.mSummonExpBounus;
        }
        if (lbl_8087F8A8 != 0) {
            wchar_t text[64];
            swprintf(text, 32, L"%d", first);
            fn_8054D798(lbl_8087F8A8, 2, text, position, color, 0, 1, false, 0, 0, 1, -1, -1);
        }
        Inventory::instance_->fn_80449A18(mUnk13B0, level, exp, 0, rate);
    }
}

// 0x800EBA5C
void BattleCharaTask::fn_800EBA5C() {
    fn_801765D8();
    fn_801446F0();
    if (mUnk12A4_80) {
        fn_801539E0();
    }
    if (mUnk12A7_40) {
        fn_80155DAC(0);
    }
    if (IsUnkJ()) {
        mUnk54C &= ~0x2000;
    }
    if (GetUnk12A7_08()) {
        mUnk12A7_08 = 0;
    }
    fn_80164DCC(0);
    mUnk54C &= ~0x200000;
    mActionMode = 0;
    mMoveSpeed = 1.0f;
    mStatus.fn_80133B30(0);
    mStatus.ResetHpMp();
    mStatus.mUnk224 = mStatus.mUnkE8.mUnk98;
    mStatus.mUnk2F4 = 0.0f;
    fn_8016F634();
    mAIData.fn_8011BF94();
    mPointMove.fn_8012539C();
    mModel.mScene = 0;
    mModel.fn_8000D430(atn::Model::MotionCallback());
    fn_80097510(&mModel);
    for (unsigned int i = 0; i < mArms.size(); i++) {
        mArms[i]->mModel.mScene = 0;
    }
    for (unsigned int i = 0; i < 8; i++) {
        if (mUnk680[i] != 0) {
            mUnk680[i]->mModel.mScene = 0;
        }
    }
    for (unsigned int i = 0; i < mProtectors.size(); i++) {
        mProtectors[i]->mModel.mScene = 0;
    }
    mUnk1428 = 0;
    mUnk142C = 0;
    mUnk14A8_08 = 0;
    mUnkFC0 = 0;
    fn_8016DC14(0, 1);
    fn_8017A33C(0, 0);
    mUnk12AA_02 = 0;
    fn_8017AC44(1);
    mUnk1208 = 0;
    mUnk610 = 0;
    mUnk12A9_04 = 0;
    mUnkF1C = 0;
}

// 0x800EBD00
void BattleCharaTask::fn_800EBD00(int kind, int oldKind) {
    if (kind != oldKind) {
        if (kind == 1) {
            PlayerManager::instance_->GetHead()->fn_8014EEC4(0);
            mModel.mUnk34C = 1;
            mModel.SetMotion(0, 2, 1.0f, 1, 0, 0.1f, 1);
            for (int i = 0; i < 570; i++) {
                fn_80097A20(&mModel, i);
            }
            mUnk8C.VFunc01("/database/chara/motion/na000_00_town.mchr");
        } else {
            PlayerManager::instance_->GetHead()->ChangeArms(0, 0, 0);
            for (int i = 0; i < 570; i++) {
                fn_80097A20(&mModel, i);
            }
            mUnk8C.VFunc01("/database/chara/motion/na000_00.mchr");
        }
        fn_80137B78();
        mUnkAC = 2;
    } else if (kind != 1) {
        const bool* used = fn_802185F4(this);
        for (int i = 0; i < 570; i++) {
            if (!used[i]) {
                fn_80097A20(&mModel, i);
            }
        }
        mUnk8C.fn_80477694("/database/chara/motion/na000_00.mchr");
        mUnkAC = 2;
    }
}

// 0x800EBE84
int BattleCharaTask::fn_800EBE84() {
    if (mUnkAC == 2) {
        if (mModel.IsLoading()) {
            return 1;
        }
        if (mUnk8C.IsLoading()) {
            return 1;
        }
        mUnk8C.LoadMotion(mModel);
        if ((mUnk54C & 0x4000) != 0x4000) {
            mUnk98.LoadMotion(mModel);
        }
        mUnkAC = 3;
    }
    return 0;
}

// 0x800EBF1C
void BattleCharaTask::AnalyzePointUserData(const char* data, const GameScene* scene) {
    CharaTask::AnalyzePointUserData(data, scene);

    typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;
    std::string text(data);
    Tokenizer tokens(text, boost::char_separator<char>(";"));
    for (Tokenizer::iterator it = tokens.begin(); it != tokens.end(); ++it) {
        if (strncmp(it->c_str(), "pick=", 5) == 0) {
            std::string option(it->c_str());
            atn::Csv csv(option.c_str() + 5, option.length());
            mAIData.mPick.mState = 2;
            mAIData.mPick.mDetectRadius = atn::atof(csv.GetNextCell());
            mAIData.mPick.mWarnRadius = atn::atof(csv.GetNextCell());
            mAIData.mPick.mWarpPointId = atoi(csv.GetNextCell());
            mAIData.mPick.mSafeAreaId = atoi(csv.GetNextCell());
            mAIData.mPick.mSightRadius = atn::atof(csv.GetNextCell());
            mAIData.mPick.mUnsafeAreaId = atoi(csv.GetNextCell());
            SetUnk14A8_04(0);
        } else if (strncmp(it->c_str(), "magicPointId=", 13) == 0) {
            std::string option(it->c_str());
            atn::Csv csv(option.c_str() + 13, option.length());
            mUnk1464 = scene->FindPoint(atoi(csv.GetNextCell()));
        } else if (strncmp(it->c_str(), "movePointType=", 14) == 0) {
            std::string option(it->c_str());
            atn::Csv csv(option.c_str() + 14, option.length());
            mPointMove.SetUnkA0(atoi(csv.GetNextCell()));
        }
    }
}

// 0x800EE180
bool BattleCharaTask::fn_800EE180() {
    if (!mUnk14A8_04) {
        return false;
    }
    if (!IsUnkD() || (mType != 0 && mAIData.mUnkC0 == 0)) {
        return false;
    }
    if (IsUnkJ() || mUnk12A6_80) {
        return false;
    }
    if (mAIData.mTarget == 0 || !mAIData.mTarget->IsUnkD()) {
        return false;
    }
    if (mAIData.mUnk00 == 14) {
        return false;
    }
    if ((mStatus.mUnk0C & 0x2000) == 0x2000) {
        return false;
    }
    if (GameTask::instance_ != 0 && !GameTask::instance_->fn_803761BC()) {
        return false;
    }
    return true;
}

// 0x800EE360
void BattleCharaTask::fn_800EE360() {
    if (lbl_8087F610 != 0 && fn_804EB1B0(lbl_8087F610) == 0) {
        return;
    }
    if (mUnk12A5_40 != 1 && GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(921) > 0) {
        return;
    }
    if ((mParam->mUnk9C & 0x4000) == 0x4000) {
        if (lbl_8087F040 != 0) {
            lbl_8087F040->AddChara(mParam->mUnkD0);
        }
    } else if (mUnk1438 != 0 && mUnk1438->IsFreezeTask()) {
        mUnk1438->MeltTask();
        gmk::ScriptParam param;
        param.mState = 3;
        param.mUnk10 = this;
        mUnk1438->ScriptTrigger(&param);
    }
}

// 0x800EE494
bool BattleCharaTask::GetMagicApplyPosRot(atn::Vector3& position, atn::Vector3& rotation) {
    if (mUnk1464 != 0) {
        position = mUnk1464->mPosition;
        rotation.Set(0.0f, mUnk1464->mRotationY, 0.0f);
        return true;
    }
    return false;
}

// 0x800EE4D8
bool BattleCharaTask::vfunc55() {
    if (mCtrlMode == 6 && mControl && mControl->VFunc18()) {
        return true;
    }
    return false;
}

// 0x800EE5AC
void BattleCharaTask::fn_800EE5AC(Arms* arms) {
    if (arms == 0 || arms->mParam == 0) {
        return;
    }
    int start = 0;
    if (fn_8014FB60() != 0) {
        start = arms->fn_80044C50(this);
    }
    if (start != 0) {
        arms->fn_80044CCC();
    } else {
        arms->fn_80044E0C(1);
    }
}

// 0x800EE640
bool BattleCharaTask::fn_800EE640(const CharaTask* target) const {
    if (target == 0) {
        return false;
    }
    if (target->IsFreezeTask() || target->IsUnkJ() || (target->mStatus.mUnkE8.mUnk98 > 0 && target->mStatus.mUnk224 <= 0) ||
        target->mParam == 0) {
        return false;
    }
    if (target->mCtrlMode == 6) {
        switch (target->mUnk560) {
        case 17:
        case 18:
        case 82:
        case 83:
        case 88:
        case 89:
        case 109:
        case 110:
        case 111:
        case 112:
        case 113:
        case 114:
        case 115:
        case 116:
        case 117:
        case 118:
        case 119:
        case 122:
            return false;
        }
    }
    if (this != 0) {
        if (target->fn_8016F3D0(this, 1) == 0) {
            return false;
        }
        if (mAIData.mUnkB4 > 0 && target->mAIData.mUnkB4 > 0 && mAIData.mUnkB4 != target->mAIData.mUnkB4) {
            return false;
        }
    }
    return true;
}

// 0x800EE794
int BattleCharaTask::fn_800EE794(SkillEffect* effect) {
    if (!IsUnkD()) {
        return 0;
    }
    atn::Vector3 position(0.0f, 0.0f, 0.0f);
    float radius;
    if (effect == 0 && SkillEffectManager::instance_ != 0) {
        float min = 1e16f;
        for (int i = 0; i < 32; i++) {
            SkillEffect* other = SkillEffectManager::instance_->GetEffect(i);
            if (fn_800EE640(other->mOwner)) {
                const db::Skill* skill = other->mSkill;
                if (skill != 0 && fn_8021A984(skill) && (skill->mUnkAC & 0x1000000) != 0x1000000) {
                    float length = (other->mPosition - mPosition).GetSquareLength();
                    if (length < min) {
                        min = length;
                        effect = other;
                    }
                }
            }
        }
        for (int i = 0; i < 32; i++) {
            SkillEffect* other = SkillEffectManager::instance_->GetEffect(i);
            if (fn_800EE640(other->mOwner)) {
                const db::Skill* skill = other->mSkill;
                if (skill != 0 && fn_8021A984(skill) && (skill->mUnkAC & 0x400000) == 0x400000 &&
                    (skill->mUnkAC & 0x1000000) != 0x1000000) {
                    effect = other;
                    break;
                }
            }
        }
    }
    if (effect != 0) {
        position = effect->mPosition;
        radius = effect->GetRadius();
    } else {
        PlayerTask* target = 0;
        if (PlayerManager::instance_ != 0) {
            float min = 1e16f;
            for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
                if (fn_800EE640(player)) {
                    const db::Skill* skill =
                        player->mStatus.mUnk2CC[0].mUnk00[0] > 0 ? db::GetSkill(player->mStatus.mUnk2CC[0].mUnk00[0]) : 0;
                    if (skill != 0 && fn_8021A984(skill)) {
                        float length = (mPosition - player->mPosition).GetSquareLength();
                        if (length < min) {
                            min = length;
                            target = player;
                        }
                    }
                }
            }
            if (target == 0) {
                int keys[] = {5, 1, 4, 6};
                for (unsigned int i = 0; i < 4; i++) {
                    PlayerTask* player = PlayerManager::instance_->FindByKey(keys[i]);
                    if (fn_800EE640(player)) {
                        target = player;
                        break;
                    }
                }
            }
            if (target == 0) {
                float min = 1e16f;
                for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0;
                     player = player->GetNext()) {
                    if (fn_800EE640(player) && (player->mParam->mUnk122 == 2 || player->mParam->mUnk122 == 3)) {
                        float length = (mPosition - player->mPosition).GetSquareLength();
                        if (length < min) {
                            min = length;
                            target = player;
                        }
                    }
                }
            }
            if (target == 0) {
                target = PlayerManager::instance_->GetHead();
            }
        }
        if (target != 0 && target != this) {
            position = target->mPosition;
            radius = 25.0f;
        } else {
            return 0;
        }
    }
    atn::Vector3 direction = mPosition - position;
    direction.y = 0.0f;
    if (direction.fn_8000D3A4() > radius) {
        direction.fn_800F7FF0();
        NextActionCommand command(1);
        command.mUnk04 = rand() % 10;
        command.mUnk0C = position + direction * radius * 0.7f;
        atn::Vector3 start = command.mUnk0C;
        atn::Vector3 end = start + atn::Vector3(0.0f, -400.0f, 0.0f);
        start.y += 10.0f;
        atn::ColliEntry entry;
        if (atn::ColliList::GetInstance()->fn_8004ED34(&entry, start, end, fn_80179D44() | 0x80000000, 0, 0) != 0) {
            command.mUnk0C = entry.mUnk04;
        }
        start = position;
        end = command.mUnk0C;
        start.y += 10.0f;
        end.y += 10.0f;
        if (atn::ColliList::GetInstance()->fn_8004ED34(&entry, start, end, fn_80179D44() | 0x80000000, 0, 0) != 0) {
            command.mUnk0C = entry.mUnk04;
        }
        start = command.mUnk0C;
        end = command.mUnk0C;
        start.y += 10.0f;
        end.y -= 10.0f;
        if (atn::ColliList::GetInstance()->fn_8004ED34(&entry, start, end, fn_80179D44() | 0x80000000, 0, 0) != 0) {
            command.mUnk0C = entry.mUnk04;
        }
        start = command.mUnk0C;
        start.y += 5.0f;
        if (atn::ColliList::GetInstance()->fn_8004D388(&entry, start, atn::Vector3(0.0f, 0.0f, 0.0f), 5.0f, fn_80179D44() | 0x80000000, 0,
                                      0) != 0) {
            command.mUnk0C = entry.mPosition;
            command.mUnk0C.y -= 5.0f;
        }
        SetNextAction(command);
        mAIData.mUnk110 = effect;
        mAIData.mUnk2B8 = 150;
        return 1;
    }
    return 0;
}

// 0x800EEFDC
bool BattleCharaTask::fn_800EEFDC() {
    if (mCharaId == 100801 && GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0) {
        MapTask* map = GameTask::instance_->GetCurrentMap();
        if (map->mType == 2 && map->mId == 13) {
            return false;
        }
    }
    return !mUnk12A4_10 && !mUnk12A9_01 && lbl_8087F610 == 0;
}
