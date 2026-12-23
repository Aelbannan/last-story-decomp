#include "TacView.h"
#include <math.h>
#include <stdlib.h>
#include "AIManager.h"
#include "Config.h"
#include "EnemyManager.h"
#include "EnemyTask.h"
#include "GameCamera.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GameUI.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "SetConfig.h"
#include "SkillEffect.h"
#include "SkillEffectManager.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/Font.h"
#include "atn/MatrixUtil.h"
#include "atn/Pad.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/SimpleVector.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "db/Skill.h"
#include "std/basic_string.h"
#include "std/vector.h"

TacView* lbl_8087F9F8;

// Functions of other files that are not decompiled yet.
extern "C" {
const db::Skill* fn_80219344(const CharaTask* chara, int index);  // skill of a player character by its number from 1 on
void fn_803DDD54(atn::D2A_TaskInstanceBase<32, 8>* task, int icon);  // selects the icon of a command
}

namespace {

// The common commands, which are not skills of a character.
enum { COMMON_SKILL_NUM = 6 };

const int COMMON_SKILL_ID[COMMON_SKILL_NUM] = {20414, 20416, -1, -1, -1, -1};
const int COMMON_SKILL_NAME[COMMON_SKILL_NUM] = {426, 427, 428, 429, 430, 431};
const int COMMON_SKILL_HELP[COMMON_SKILL_NUM] = {432, 433, 434, 435, 436, 437};
// Replace the texts above where they are set.
const int COMMON_SKILL_NAME2[COMMON_SKILL_NUM] = {309, 310, 311, 312, -1, -1};
const int COMMON_SKILL_HELP2[COMMON_SKILL_NUM] = {313, 314, 315, 316, -1, -1};

// Guests that can get commands.
const int GUEST_ID[] = {202241, 202242, 202243, 202244, 202245, 202246, 202247, 202248, 202249, -1};

db::Skill sCommonSkill[COMMON_SKILL_NUM];

}  // namespace

// The next helpers are inlined at every use, their names are descriptive.
static inline int PressKey(atn::Pad::Key key) {
    if (atn::Pad::instance_ == 0) {
        return 0;
    }
    return atn::Pad::instance_->Press(atn::Pad::PORT_0, key);
}

static inline bool PressKey(atn::Pad::Key a, atn::Pad::Key b) {
    bool isPressed = PressKey(a) != 0;
    if (!isPressed) {
        isPressed = PressKey(b) != 0;
    }
    return isPressed;
}

static inline void ShowHint(int no) {
    float offset = 0.0f;
    if (GameUI::instance_ != 0) {
        offset = 60.0f * GameUI::instance_->fn_803E4A48();
    }
    lbl_8087F580->fn_804A5E40(no, atn::Vector3(0.0f, -offset, 0.0f), 0);
}

static inline bool IsMagicFull(const CharaTask* chara) {
    return chara->mType != 0 || fabsf(chara->mStatus.GetUnk08Rate() - 1.0f) < FLT_EPSILON;
}

static inline bool CanUseMagic(const CharaTask* chara) {
    return !chara->mStatus.fn_8013A16C(4) && IsMagicFull(chara);
}

// Sector of 45 degrees that a direction points into, 0 to 7.
int fn_805A6D24(const atn::Vector3 direction) {
    atn::Vector3 rotation = atn::fn_80011034(direction);
    float angle = atn::NormalizeAngle(rotation.y);
    float step = (float)M_PI / 8.0f;
    int sector = 8;
    if (8.0f * -step <= angle && angle < 7.0f * -step) {
        sector = 4;
    } else if (7.0f * -step <= angle && angle < 5.0f * -step) {
        sector = 3;
    } else if (5.0f * -step <= angle && angle < 3.0f * -step) {
        sector = 2;
    } else if (3.0f * -step <= angle && angle < -step) {
        sector = 1;
    } else if (-step <= angle && angle < step) {
        sector = 0;
    } else if (step <= angle && angle < 3.0f * step) {
        sector = 7;
    } else if (3.0f * step <= angle && angle < 5.0f * step) {
        sector = 6;
    } else if (5.0f * step <= angle && angle < 7.0f * step) {
        sector = 5;
    } else if (7.0f * step <= angle && angle <= 8.0f * step) {
        sector = 4;
    }
    return sector;
}

atn::SoundHandle fn_805A70D8(int no, float volume) {
    static const char* const NAMES[] = {
        "SE_UICOM_004", "SE_UICOM_001", "SE_UICOM_002", "SE_UICOM_045", "SE_UICOM_027",
        "SE_UICOM_013", "SE_UICOM_030", "SE_UICOM_032", "SE_UICOM_033", "SE_UICOM_024",
    };
    return atn::SE::Play(NAMES[no], volume, 0, -1);
}

TacView* TacView::SetTask(atn::Task* parent) {
    if (lbl_8087F9F8 == 0) {
        lbl_8087F9F8 = new (MEMORY_TAG_3, "", "", 0) TacView(parent);
    }
    return lbl_8087F9F8;
}

TacView::TacView(atn::Task* parent)
    : atn::Task(parent),
      mUnkA70(0),
      mUnkA74(0),
      mMode(6),
      mUnkA7C(0),
      mUnkA80(0),
      mUnkA84(0),
      mUnk158C(0),
      mUnk1590(0),
      mUnk1594(0),
      mUnk1598(0),
      mUnk15A8(0),
      mUnk15AC(0),
      mUnk15D4(false) {
    mUnk15B0.mSelect = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_command_select.d2a", 0);
    mUnk15B0.mSelect->SetTaskPause(1);
    mUnk15B0.mHpFlash = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_command_hp_flash.d2a", 0);
    mUnk15B0.mHpFlash->SetTaskPause(1);
    mUnk15B0.mFace = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_command_face.d2a", 0);
    mUnk15B0.mFace->SetTaskPause(1);
    mUnk15B0.mArrows[0] = atn::D2A_TaskInstanceBase<32, 8>::SetTask(this, "/data/d2anime/ui_select_4_u.d2a");
    mUnk15B0.mArrows[0]->SetTaskPause(1);
    mUnk15B0.mArrows[3] = atn::D2A_TaskInstanceBase<32, 8>::SetTask(this, "/data/d2anime/ui_select_4_d.d2a");
    mUnk15B0.mArrows[3]->SetTaskPause(1);
    mUnk15B0.mArrows[1] = atn::D2A_TaskInstanceBase<32, 8>::SetTask(this, "/data/d2anime/ui_select_4_l.d2a");
    mUnk15B0.mArrows[1]->SetTaskPause(1);
    mUnk15B0.mArrows[2] = atn::D2A_TaskInstanceBase<32, 8>::SetTask(this, "/data/d2anime/ui_select_4_r.d2a");
    mUnk15B0.mArrows[2]->SetTaskPause(1);
    for (int i = 0; i < COMMON_SKILL_NUM; i++) {
        sCommonSkill[i].mId = COMMON_SKILL_ID[i];
        sCommonSkill[i].mEffect.mUnk50 = 0;
        if (COMMON_SKILL_NAME2[i] < 0) {
            sCommonSkill[i].mName = lbl_8087F1E4->GetText(COMMON_SKILL_NAME[i]);
        } else {
            sCommonSkill[i].mName = lbl_8087F1E4->GetText(COMMON_SKILL_NAME2[i]);
        }
        if (COMMON_SKILL_HELP2[i] < 0) {
            sCommonSkill[i].mHelp = lbl_8087F1E4->GetText(COMMON_SKILL_HELP[i]);
        } else {
            sCommonSkill[i].mHelp = lbl_8087F1E4->GetText(COMMON_SKILL_HELP2[i]);
        }
    }
}

TacView::~TacView() {
    lbl_8087F9F8 = 0;
}

bool TacView::Query() {
    if (IsChildTaskAllQueried()) {
        mUnk15B0.mSelect->SetTaskPause(0);
        mUnk15B0.mSelect->SetLoop(0);
        mUnk15B0.mSelect->SetTimerStep(0.0f);
        mUnk15B0.mSelect->FreezeTask();
        mUnk15B0.mHpFlash->SetTaskPause(0);
        mUnk15B0.mHpFlash->FreezeTask();
        mUnk15B0.mFace->SetTaskPause(0);
        mUnk15B0.mFace->SetLoop(0);
        mUnk15B0.mFace->SetTimerStep(1.0f);
        mUnk15B0.mFace->FreezeTask();
        for (int i = 0; i < 4; i++) {
            mUnk15B0.mArrows[i]->SetTaskPause(0);
            mUnk15B0.mArrows[i]->SetTimer(0.0f);
            mUnk15B0.mArrows[i]->SetLoop(false);
            mUnk15B0.mArrows[i]->SetStep(0.0f);
            mUnk15B0.mArrows[i]->FreezeTask();
        }
        return true;
    }
    return false;
}

// Takes back the last command, which was for this character.
inline void TacView::CancelCommand(BattleCharaTask* chara) {
    if (!mCommands.empty()) {
        if (mCommands[mCommands.size() - 1].mUnk4C >= 0) {
            AIManager::Instance()->fn_80018608(chara, 0);
            chara->mNextAction.mUnk00 = 0;
            fn_805ADF54(chara);
            if (mCommands[mCommands.size() - 1].mUnk0C != 0 || mCommands[mCommands.size() - 1].mUnk10 != 0) {
                chara->fn_80160170(mCommands[mCommands.size() - 1].mUnk10, mCommands[mCommands.size() - 1].mUnk0C);
            }
            chara->fn_8017ABD4(mCommands[mCommands.size() - 1].mUnk14);
            if (mCommands[mCommands.size() - 1].mUnk18.mType != 4) {
                AIManager::Instance()->fn_800184F4(mCommands[mCommands.size() - 1].mUnk18);
            }
            chara->mStatus.fn_8012D180();
        }
        mCommands.pop_back();
    }
}

void TacView::LoopExecute() {
    mUnk15B0.mSelect->FreezeTask();
    mUnk15B0.mHpFlash->FreezeTask();
    mUnk15B0.mFace->FreezeTask();
    for (int i = 0; i < 4; i++) {
        mUnk15B0.mArrows[i]->FreezeTask();
    }
    if (mUnkA70 == 0) {
        return;
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 == 13) {
        return;
    }
    if (mUnkA7C > 0) {
        mUnkA7C--;
        if (mUnkA7C <= 0) {
            fn_805AA738();
        }
        return;
    }
    GameCamera& camera = GameTask::instance_->mCamera;
    if (mUnkA84 > 0) {
        fn_805AC75C();
        mUnkA84--;
        if (mUnkA84 <= 0) {
            if (mUnk15D8.mUnk00 == 1) {
                BattleCharaTask* chara = mUnk48.mUnk04;
                mUnk15A8 = 1;
                if (mUnk15AC != chara) {
                    mUnk15AC = chara;
                    mUnk159C = camera.mUnk8A4;
                }
                SetMode(4);
            } else if (mUnk15D8.mUnk00 == 2) {
                CharaTask* target = mUnk48.mUnk00 == 0 ? mUnk48.mUnk04->mAIData.mTarget : 0;
                SetMode(1);
                if (target != 0) {
                    SelectTarget(target);
                } else {
                    SelectTarget(0);
                }
                fn_805A70D8(8, 1.0f);
            } else {
                NextCommand();
            }
        }
        return;
    }
    GameUI::Unk764 help;
    if (GameUI::instance_ != 0) {
        GameUI::instance_->mUnk764 = help;
    }
    if (mMode == 0) {
        camera.fn_80390A88();
        GameCamera::Param param = camera.mBirdViewParam;
        param.mAngleOfView *= 0.7f;
        camera.mUnk4B4.Start(1, param, 0.0f);
        camera.Update();
        fn_805ABE78();
        fn_805AC75C();
        if (mUnk48.mUnk00 == 0) {
            BattleCharaTask* chara = mUnk48.mUnk04;
            int isDecided = 0;
            int isCanceled = 0;
            int direction = -1;
            if (mUnkA74 == 0 && PressKey(atn::Pad::KEY_0, atn::Pad::KEY_26) && mUnk54.mUnk50[0]) {
                direction = 0;
            } else if (mUnkA74 == 0 && PressKey(atn::Pad::KEY_2, atn::Pad::KEY_23) && mUnk54.mUnk50[1]) {
                direction = 1;
            } else if (mUnkA74 == 0 && PressKey(atn::Pad::KEY_3, atn::Pad::KEY_24) && mUnk54.mUnk50[2]) {
                direction = 2;
            } else if (mUnkA74 == 0 && PressKey(atn::Pad::KEY_1, atn::Pad::KEY_25) && mUnk54.mUnk50[3]) {
                direction = 3;
            }
            if (direction >= 0) {
                fn_805A96D8(chara, direction);
                isDecided = 1;
            }
            if (PressKey(atn::Pad::KEY_4)) {
                isDecided = 1;
            }
            if (PressKey(atn::Pad::KEY_5)) {
                isCanceled = 1;
            }
            if (isDecided) {
                if (!mCommands.full()) {
                    mCommands.push_back(mUnk54);
                }
                mUnk15B0.SetSelected(direction >= 0 ? mUnk15B0.mArrows[direction] : 0);
                if (mUnk15B0.mSelected != 0) {
                    mUnkA84 = 15;
                    fn_805A70D8(1, 1.0f);
                } else {
                    mUnkA84 = 1;
                    fn_805A70D8(4, 1.0f);
                }
            } else if (isCanceled) {
                if (--mUnk158C >= 0) {
                    SelectTarget(mUnk158C);
                    CancelCommand(mUnk48.mUnk04);
                    fn_805ABE78();
                    mUnk15B0.SetSelected(0);
                    fn_805AC75C();
                } else {
                    fn_805AA738();
                }
                fn_805A70D8(2, 1.0f);
            }
            float offset = 0.0f;
            if (GameUI::instance_ != 0) {
                offset = 60.0f * GameUI::instance_->fn_803E4A48();
            }
            lbl_8087F580->fn_804A5E40(10, atn::Vector3(0.0f, -offset, 0.0f), 0);
            lbl_8087F580->fn_804A5E40(11, atn::Vector3(0.0f, -offset, 0.0f), 0);
        }
    } else if (mMode == 1) {
        camera.fn_80390A88();
        if (mUnk1598 == 0 && (mUnk159C - camera.mUnk8A4).fn_801C3910() > 2.0f && !IsUnk15A8()) {
            mUnk1598 = 1;
        }
        GameCamera::Param param = camera.mBirdViewParam;
        camera.mUnk4B4.End();
        camera.Update();
        if (Config::instance_->mUnk48C.fn_801231D0(0)) {
            AIManager::Instance()->fn_800183E0(mUnk54.mUnk00, mUnk48.mUnk04, mUnk54.mUnk54[mUnk54.mUnk4C], 0);
            mUnk15D8.mUnk00 = 0;
            NextCommand();
            fn_805A70D8(1, 1.0f);
        } else if (Config::instance_->mUnk48C.fn_801231D0(1)) {
            mUnk15D8.mUnk00 = 0;
            SetMode(0);
            SelectTarget(mUnk158C);
            CancelCommand(mUnk48.mUnk04);
            mUnk15B0.SetSelected(0);
            fn_805A70D8(2, 1.0f);
        }
    } else if (mMode == 4) {
        camera.fn_80390A88();
        mUnk1598 = 1;
        GameCamera::Param param = camera.mBirdViewParam;
        camera.mUnk4B4.End();
        camera.Update();
        if (mUnk1598 != 0 && mUnk16C0.GetCore() == 0) {
            mUnk16C0 = fn_805A70D8(6, 1.0f);
        }
        float offset = 0.0f;
        if (GameUI::instance_ != 0) {
            offset = 60.0f * GameUI::instance_->fn_803E4A48();
        }
        if (mUnk48.mUnk04 == 0) {
            lbl_8087F580->fn_804A5E40(9, atn::Vector3(0.0f, -offset, 0.0f), 0);
        } else {
            const db::Skill* skill = mUnk54.GetSkill();
            switch (db::GetPlayerTypeFromCharaId(mUnk48.mUnk04->mCharaId)) {
                case 0:
                    lbl_8087F580->fn_804A5E40(9, atn::Vector3(0.0f, -offset, 0.0f), 0);
                    break;
                case 2:
                case 3:
                    if (skill == 0 || fn_8021A77C(skill)) {
                        lbl_8087F580->fn_804A5E40(12, atn::Vector3(0.0f, -offset, 0.0f), 0);
                    } else {
                        lbl_8087F580->fn_804A5E40(13, atn::Vector3(0.0f, -offset, 0.0f), 0);
                    }
                    break;
                case 4:
                case 6:
                    lbl_8087F580->fn_804A5E40(12, atn::Vector3(0.0f, -offset, 0.0f), 0);
                    break;
            }
        }
        int isDecided = 0;
        switch (SetConfig::instance_->mUnk20) {
            case 0:
                isDecided = IsAreaReleased() || IsAreaPressed();
                break;
            case 1:
                isDecided = IsAreaMoved() && Config::instance_->mUnk48C.fn_801231D0(0);
                break;
            case 2:
                isDecided = Config::instance_->mUnk48C.fn_801231D0(0);
                break;
        }
        if (isDecided) {
            atn::Vector3 position = camera.mUnk8A4;
            BattleCharaTask::NextActionCommand command(6);
            command.mUnk0C = position;
            if (!mUnk15D8.mUnk14) {
                PlayerTask* player = PlayerManager::instance_->GetHead();
                command.mUnk0C.y = player->mPosition.y;
                player->mNextAction = command;
                fn_805AA738();
                fn_805A70D8(5, 1.0f);
                mUnk1594++;
            } else {
                const db::Skill* skill = mUnk54.GetSkill();
                switch (db::GetPlayerTypeFromCharaId(mUnk48.mUnk04->mCharaId)) {
                    case 0:
                        command.mUnk0C.y = mUnk48.mUnk04->mPosition.y;
                        break;
                    case 2:
                    case 3:
                        if (skill == 0 || fn_8021A77C(skill)) {
                            command.mUnk00 = 10;
                        } else {
                            command.mUnk00 = 1;
                            command.mUnk18 = skill->mId;
                            command.mUnk02 = 8;
                        }
                        break;
                    case 4:
                    case 6:
                        command.mUnk00 = 11;
                        break;
                }
                mUnk48.mUnk04->mNextAction = command;
                mUnk15D8.mUnk00 = 0;
                fn_805A70D8(1, 1.0f);
                NextCommand();
            }
            mUnk159C = camera.mUnk8A4;
        } else if (Config::instance_->mUnk48C.fn_801231D0(1)) {
            if (!mUnk15D8.mUnk14) {
                fn_805AA738();
                GameTask::instance_->mUnk5674 = 0;
            } else {
                mUnk15D8.mUnk00 = 0;
                SetMode(0);
                SelectTarget(mUnk158C);
                mUnk15B0.SetSelected(0);
                fn_805A70D8(2, 1.0f);
                mUnk159C = camera.mUnk8A4;
            }
        }
    } else if (mMode == 5) {
        GameUI::Unk764 help(6, 12);
        if (GameTask::instance_ != 0 && GameTask::instance_->fn_80375184()) {
            help.mUnk04 = 13;
        }
        if (GameUI::instance_ != 0) {
            GameUI::instance_->mUnk764 = help;
        }
        if (atn::Pad::instance_ != 0 ? atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_4) : 0) {
            mUnkA7C = 20;
            fn_805A70D8(3, 1.0f);
            mUnk1594++;
            fn_805ADDD8(0);
            int hasCommand = 0;
            for (unsigned int i = 0; i < mCommands.size(); i++) {
                UnkF0& command = mCommands[i];
                if (command.mUnk00 != 0 && command.mUnk4C >= 0) {
                    hasCommand = 1;
                    if (command.mUnk64[command.mUnk4C] == 8 && command.mUnk00->fn_800EE794(0) && command.mUnk00->IsUnkE()) {
                        command.mUnk00->fn_8016034C();
                    }
                    if (command.mUnk00->IsUnkE() && command.mUnk00->mNextAction.mUnk00 != 0) {
                        command.mUnk00->fn_8016034C();
                    }
                    if (command.mUnk94 != 0 && SkillEffectManager::instance_ != 0) {
                        for (int j = 0; j < 4; j++) {
                            if (command.mUnk64[j] == 4 && command.mUnk54[j] != 0) {
                                SkillEffectManager::instance_->fn_8059C2AC(command.mUnk00, command.mUnk54[j]);
                            }
                        }
                        for (int j = 0; j < COMMON_SKILL_NUM; j++) {
                            if (COMMON_SKILL_ID[j] > 0) {
                                SkillEffectManager::instance_->fn_8059C2AC(command.mUnk00, db::GetSkill(COMMON_SKILL_ID[j]));
                            }
                        }
                    }
                }
            }
            if (hasCommand) {
                PlayerManager::instance_->GetHead()->mStatus.mUnk08 = 0.0f;
            }
        } else if (atn::Pad::instance_ != 0 ? atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_5) : 0) {
            SetMode(0);
            if (mUnk158C < 0) {
                mUnk158C++;
            } else {
                mUnk158C--;
            }
            SelectTarget(mUnk158C);
            CancelCommand(mUnk48.mUnk04);
            fn_805A70D8(2, 1.0f);
        }
    }
    if (Config::instance_->mUnk48C.fn_801231D0(46)) {
        mUnk1590 = (mUnk1590 + 1) % 2;
        GameUI::instance_->fn_803D8344();
    }
    if (mUnkA74 != 0 && atn::Pad::instance_->fn_800A55FC(atn::Pad::PORT_0, atn::Pad::KEY_0) &&
        atn::Pad::instance_->fn_800A55FC(atn::Pad::PORT_0, atn::Pad::KEY_1) &&
        atn::Pad::instance_->fn_800A55FC(atn::Pad::PORT_0, atn::Pad::KEY_2) &&
        atn::Pad::instance_->fn_800A55FC(atn::Pad::PORT_0, atn::Pad::KEY_3) &&
        atn::Pad::instance_->fn_800A55FC(atn::Pad::PORT_0, atn::Pad::KEY_26) &&
        atn::Pad::instance_->fn_800A55FC(atn::Pad::PORT_0, atn::Pad::KEY_25) &&
        atn::Pad::instance_->fn_800A55FC(atn::Pad::PORT_0, atn::Pad::KEY_23) &&
        atn::Pad::instance_->fn_800A55FC(atn::Pad::PORT_0, atn::Pad::KEY_24)) {
        mUnkA74 = 0;
    }
}

void TacView::Draw() {}

void TacView::fn_805A96D8(BattleCharaTask* chara, int direction) {
    mUnk54.mUnk4C = direction;
    mUnk54.mUnk00 = chara;
    const db::Skill* skill = mUnk54.mUnk54[direction];
    if (skill != 0) {
        if (skill->mEffect.mUnk50 == 0) {
            mUnk54.mUnk04 = chara;
        } else if (fn_8021A77C(skill) || fn_8021A888(skill)) {
            mUnk54.mUnk04 = chara->mAIData.mTarget;
        } else {
            mUnk54.mUnk04 = chara;
        }
    }
    if (chara->IsUnkE()) {
        mUnk54.mUnk0C = chara->mUnkF7C;
        mUnk54.mUnk10 = chara->mSkill;
    }
    mUnk54.mUnk14 = chara->fn_8017AC08();
    if (AIManager::Instance() != 0 && AIManager::Instance()->fn_800185B4(chara, 0) != 0) {
        mUnk54.mUnk18 = *AIManager::Instance()->fn_800185B4(chara, 0);
    } else {
        mUnk54.mUnk18.fn_8003E918();
    }
    mUnk54.mUnk94 = 1;

    BattleCharaTask* owner = mUnk54.mUnk00;
    CharaTask* target = mUnk54.mUnk04;
    int type = db::GetPlayerTypeFromCharaId(owner->mCharaId);
    int time = 0;
    int kind = mUnk54.mUnk64[mUnk54.mUnk4C];
    if (kind < 6) {
        switch (type) {
            case 2:
            case 3:
                if (kind == 4) {
                    time = skill->mEffect.mUnk48 + 30;
                }
                break;
            case 1:
            case 5:
            case 9:
            case 10:
                if (owner->mType == 0 && kind == 5) {
                    BattleCharaTask::NextActionCommand command(11);
                    command.mUnk0C = owner->mPosition;
                    chara->mNextAction = command;
                } else {
                    if (owner->IsUnkE() && skill != 0) {
                        owner->fn_80160170(skill, target);
                    }
                    fn_805ADC24(owner, skill);
                    if (GameUI::instance_ != 0) {
                        GameUI::instance_->fn_803E5C60(owner);
                    }
                }
                break;
            case 4:
                if (owner->mType == 0 && kind == 5) {
                    break;
                }
                if (kind == 4) {
                    target = owner;
                }
                if (owner->IsUnkE() && skill != 0) {
                    owner->fn_80160170(skill, target);
                }
                fn_805ADC24(owner, skill);
                if (GameUI::instance_ != 0) {
                    GameUI::instance_->fn_803E5C60(owner);
                }
                break;
            case 6:
                if (kind == 4) {
                    BattleCharaTask::NextActionCommand command(7);
                    command.mUnk18 = skill->mId;
                    chara->mNextAction = command;
                } else {
                    if (owner->mType == 0 && kind == 5) {
                        break;
                    }
                    fn_805ADC24(owner, skill);
                    if (GameUI::instance_ != 0) {
                        GameUI::instance_->fn_803E5C60(owner);
                    }
                }
                break;
        }
        AIManager::Instance()->fn_800183E0(owner, target, skill, time);
    } else {
        int no = kind - 6;
        if (no == 0 || no == 1) {
            AIManager::Instance()->fn_80018608(owner, 0);
            BattleCharaTask::NextActionCommand command(7);
            command.mUnk18 = skill->mId;
            chara->mNextAction = command;
        } else if (no == 2) {
            AiTarget* aiTarget = AIManager::Instance() != 0 ? AIManager::Instance()->fn_800185B4(owner, 0) : 0;
            if (aiTarget != 0 && aiTarget->mUnk28 != 0 && aiTarget->mUnk28->mId == 20413) {
                mUnk54.mUnk94 = 0;
            }
        } else if (no == 3) {
            AIManager::Instance()->fn_800183E0(owner, target, skill, 0);
        } else if (no == 4 || no == 5) {
            AIManager::Instance()->fn_800183E0(owner, target, skill, 0);
        }
    }

    if (skill == 0) {
        return;
    }
    if (mUnk54.mUnk94 != 0) {
        fn_805AA018(owner, kind);
    }
    owner->mStatus.fn_8012D180();
    if (skill->mEffect.mUnk5C > 0) {
        if (db::GetSkill(skill->mEffect.mUnk5C)->mUnk02 == 7) {
            Unk15D8 area;
            area.mUnk00 = 1;
            area.mUnk04 = chara->mPosition;
            area.mUnk10 = 100.0f;
            area.mUnk14 = true;
            mUnk15D8 = area;
        }
    } else if (owner->mType == 0) {
        switch (skill->mId) {
            case 6024:
            case 6033: {
                Unk15D8 area;
                area.mUnk00 = 1;
                area.mUnk04 = chara->mPosition;
                area.mUnk10 = skill->mEffect.mUnk44;
                area.mUnk14 = true;
                mUnk15D8 = area;
                break;
            }
            case 6042:
            case 6043:
            case 6044: {
                Unk15D8 area;
                area.mUnk00 = 1;
                area.mUnk04 = chara->mPosition;
                area.mUnk10 = skill->mEffect.mUnk44;
                area.mUnk14 = true;
                area.mUnk15 = true;
                mUnk15D8 = area;
                break;
            }
            case 20411:
            case 6025: {
                Unk15D8 area;
                area.mUnk00 = 1;
                area.mUnk04 = chara->mPosition;
                area.mUnk10 = skill->mEffect.mUnk44;
                area.mUnk14 = true;
                mUnk15D8 = area;
                break;
            }
        }
    } else if (skill->mId == 20411 || skill->mId == 6025) {
        Unk15D8 area;
        area.mUnk00 = 1;
        area.mUnk04 = chara->mPosition;
        area.mUnk10 = skill->mEffect.mUnk44;
        area.mUnk14 = true;
        mUnk15D8 = area;
    } else if (fn_8021A888(skill) || skill->mId == 6024 || skill->mId == 6033) {
        if (chara->mType != 2) {
            int enemyNum = 0;
            for (EnemyTask* enemy = EnemyManager::instance_ != 0 ? EnemyManager::instance_->GetHead() : 0; enemy != 0;
                 enemy = enemy->GetNext()) {
                if (enemy->IsUnkD() && !enemy->IsUnkJ() && enemy->mAIData.mUnkC0 != 0 && enemy->mUnk146C != 41) {
                    enemyNum++;
                }
            }
            if (enemyNum > 0) {
                Unk15D8 area;
                area.mUnk00 = 2;
                area.mUnk04 = lbl_807C7030;
                area.mUnk10 = 0.0f;
                area.mUnk14 = true;
                mUnk15D8 = area;
            }
        }
    }
}

void TacView::fn_805AA018(BattleCharaTask* chara, int kind) {
    switch (db::GetPlayerTypeFromCharaId(chara->mCharaId)) {
        case 1:
        case 5:
        case 9:
        case 10:
            if (kind == 3 || kind == 4 || kind == 5) {
                chara->fn_8017ABD4(9104);
            } else if (kind == 9) {
                chara->fn_8017ABD4(rand() % 2 == 0 ? 10213 : 10214);
            } else if (chara->mUnk12AA_02) {
                chara->fn_8017ABD4(10217);
            } else {
                chara->fn_8017ABD4(9103);
            }
            break;
        case 2:
        case 3:
            if (kind == 4) {
                chara->fn_8017ABD4(9106);
            } else if (kind == 9) {
                chara->fn_8017ABD4(rand() % 2 == 0 ? 10213 : 10214);
            } else {
                chara->fn_8017ABD4(9101);
            }
            break;
        case 4:
            if (kind == 3 || kind == 4) {
                chara->fn_8017ABD4(9104);
            } else if (kind == 9) {
                chara->fn_8017ABD4(rand() % 2 == 0 ? 10213 : 10214);
            } else if (chara->mUnk12AA_02) {
                chara->fn_8017ABD4(10217);
            } else {
                chara->fn_8017ABD4(9103);
            }
            break;
        case 6:
            if (kind == 4) {
                chara->fn_8017ABD4(9001);
            } else if (kind == 9) {
                chara->fn_8017ABD4(rand() % 2 == 0 ? 10213 : 10214);
            } else if (chara->mUnk12AA_02) {
                chara->fn_8017ABD4(10217);
            } else {
                chara->fn_8017ABD4(9103);
            }
            break;
        case 11:
            if (kind == 9) {
                chara->fn_8017ABD4(rand() % 2 == 0 ? 10213 : 10214);
            } else {
                chara->fn_8017ABD4(9101);
            }
            break;
        case 14:
            if (kind == 9) {
                chara->fn_8017ABD4(rand() % 2 == 0 ? 10213 : 10214);
            } else if (kind == 11) {
                chara->fn_8017ABD4(9102);
                chara->ChangeArms(0, 0, 0);
            } else if (kind == 10) {
                chara->fn_8017ABD4(9101);
                chara->ChangeArms(1, 0, 0);
            }
            break;
        default:
            if (chara->mParam->mUnk122 == 4) {
                if (kind == 11) {
                    chara->fn_8017ABD4(9102);
                    chara->ChangeArms(0, 0, 0);
                } else if (kind == 10) {
                    chara->fn_8017ABD4(9101);
                    chara->ChangeArms(1, 0, 0);
                }
            }
            break;
    }
    chara->mStatus.fn_8012D180();
}

int TacView::fn_805AA394(const BattleCharaTask* chara) const {
    int motion = chara->fn_8017AC08();
    switch (db::GetPlayerTypeFromCharaId(chara->mCharaId)) {
        case 1:
        case 5:
        case 9:
        case 10:
            if (motion == 9103) {
                return 2;
            } else if (motion == 10213 || motion == 10214) {
                return 3;
            }
            return 1;
        case 2:
        case 3:
            if (motion == 9106) {
                return 2;
            } else if (motion == 10213 || motion == 10214) {
                return 3;
            }
            return 1;
        case 4:
            if (motion == 9104) {
                return 2;
            } else if (motion == 10213 || motion == 10214) {
                return 3;
            }
            return 1;
        case 6:
            if (motion == 9001) {
                return 2;
            } else if (motion == 10213 || motion == 10214) {
                return 3;
            }
            return 1;
        case 11:
            return 1;
        case 14:
            if (motion == 9102) {
                return 2;
            } else if (motion == 10213 || motion == 10214) {
                return 3;
            }
            return 1;
    }
    return 1;
}

void TacView::fn_805AA4CC(SkillEffect* effect) {
    CharaTask* chara = effect->mTarget;
    chara->mUnk12A9_01 = 0;
    chara->fn_80178864(effect->mSkill, chara);
}

void TacView::fn_805AA4E8() {
    if (mUnkA70 != 0) {
        return;
    }
    mUnkA70 = 1;
    mUnkA74 = 0;
    mUnkA7C = 0;
    mUnkA84 = 0;
    mUnk158C = 0;
    mUnk1598 = 0;
    mUnk15A8 = 1;
    mUnk159C = GameTask::instance_->mCamera.mUnk8A4;
    mUnk15AC = 0;
    mCommands.clear();
    if (mUnk15D8.mUnk00 == 1) {
        SetMode(4);
    } else {
        SetMode(0);
    }
    for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
        player->mStatus.fn_8012D180();
    }
    SelectTarget(mUnk158C);
    fn_805ADDD8(0);
    if (GameTask::instance_ != 0) {
        GameTask::instance_->fn_803750E4(187);
        GameTask::instance_->fn_803750E4(188);
    }
    if (atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_0) ||
        atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_1) ||
        atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_2) ||
        atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_3) ||
        atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_26) ||
        atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_25) ||
        atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_23) ||
        atn::Pad::instance_->On(atn::Pad::PORT_0, atn::Pad::KEY_24)) {
        mUnkA74 = 1;
    }
}

void TacView::fn_805AA738() {
    if (mUnkA70 != 0) {
        mUnkA70 = 0;
        SetMode(6);
        mUnk48.Clear();
        mUnk15D8.Clear();
        mUnk16C0.Stop(15, 0);
        mUnk15B0.SetSelected(0);
        for (int i = 0; i < 4; i++) {
            mUnk15B0.mArrows[i]->SetTimer(0.0f);
        }
    }
}

int TacView::fn_805AA828() {
    return 0;
}

void TacView::fn_805AA830(atn::Vector3& position) {
    atn::Vector3 move = mUnk159C - position;
    move.y = 0.0f;
    if (move.GetSquareLength() > 4.0f) {
        move *= 0.3f;
        if (move.GetSquareLength() < 4.0f) {
            move.fn_800F7FF0();
            move *= 2.0f;
        }
    } else {
        mUnk15A8--;
    }
    position += move;
}

void TacView::fn_805AA950(const atn::Vector3& position, const atn::Vector3& move, int isLimited, int isForced) {
    if (mMode == 0 || mMode == 4) {
        if (SetConfig::instance_->mUnk14 != 0 && isLimited != 0 && GameUI::instance_->mInfo.mUnk00 == 0) {
            Unk48 target;
            float nearest = 1e16f;
            PlayerTask* player = PlayerManager::instance_->GetHead();
            for (unsigned int i = 0; SkillEffectManager::instance_->GetEffect(i) != 0; i++) {
                SkillEffect* effect = SkillEffectManager::instance_->GetEffect(i);
                if (effect->mOwner != 0 && effect->mOwner->mAIData.mUnkB4 > 0 && player->mAIData.mUnkB4 > 0 &&
                    effect->mOwner->mAIData.mUnkB4 != player->mAIData.mUnkB4) {
                    continue;
                }
                atn::Vector3 center = effect->mPosition;
                float length = (position - center).GetSquareLengthXZ();
                float radius = effect->GetRadius();
                if (radius >= 15.0f && length < radius * radius && length < nearest) {
                    nearest = length;
                    target.mUnk04 = 0;
                    target.mUnk00 = 1;
                    target.mUnk08 = effect;
                }
            }
            for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
                if (enemy->IsFreezeTask() || enemy->IsUnkI() || enemy->IsUnkJ() || enemy->mUnk146C == 41) {
                    continue;
                }
                atn::Vector3 center = enemy->mPosition;
                float radius = 2.2f * enemy->mUnk5B0;
                float length = (position - center).GetSquareLengthXZ();
                if (length < radius * radius && length < nearest) {
                    nearest = length;
                    target.mUnk08 = 0;
                    target.mUnk00 = 0;
                    target.mUnk04 = enemy;
                }
            }
            if (target.mUnk00 != 2 && target.mUnk00 != 0) {
                SkillEffect* effect = target.mUnk08;
                const db::SkillBase* skill = effect->GetSkill();
                if (skill != 0) {
                    switch (skill->mId) {
                        case 7:
                        case 10:
                        case 13:
                        case 16:
                        case 17:
                        case 18:
                        case 20:
                        case 1752:
                        case 20216:
                            skill = db::GetSkill(30001);
                            break;
                    }
                    if (skill->mId == 20217) {
                        skill = db::GetSkill(30002);
                    }
                    if ((skill->mId == 20204 || skill->mId == 20205) && target.mUnk08->mOwner != 0 &&
                        target.mUnk08->mOwner->mType == 2) {
                        skill = db::GetSkill(3007);
                    }
                    if (skill->mUnk02 == 4 || skill->mUnk02 == 0) {
                        skill = 0;
                    }
                }
                if (skill != 0) {
                    const db::SkillBase* nameSkill = effect->GetSkill();
                    if (nameSkill != 0 && (nameSkill->mId == 20216 || nameSkill->mId == 20217)) {
                        nameSkill = db::GetSkill(30000);
                    }
                    if ((nameSkill->mId == 20204 || nameSkill->mId == 20205) && effect->mOwner != 0 &&
                        effect->mOwner->mType == 2) {
                        nameSkill = db::GetSkill(3007);
                    }
                    GameUI::instance_->fn_803E4A20(skill, nameSkill);
                    mUnk15D4 = true;
                }
            }
        }
    } else if (mMode == 1) {
        if (mUnkA80 > 0) {
            mUnkA80--;
        }
        Unk48 current = mUnk48;
        if ((move.GetSquareLength() > 0.0f && mUnkA80 <= 0) || isForced != 0) {
            atn::Vector3 direction = move;
            if (direction.GetSquareLength() < 0.09f) {
                direction *= 0.0f;
            } else {
                direction.fn_800F7FF0();
            }
            direction.fn_80011410(atn::RotMatrixY(-GameTask::instance_->mCamera.mUnk8A0));
            int sector = fn_805A6D24(direction);
            if (sector == 8) {
                return;
            }
            if (current.mUnk00 == 2) {
                UnkA8C* targets[8];
                memset(targets, 0, sizeof(targets));
                float lengths[8];
                for (int j = 0; j < 8; j++) {
                    lengths[j] = 1e16f;
                }
                for (unsigned int i = 0; i < mTargets.size(); i++) {
                    UnkA8C& target = mTargets[i];
                    if (target.mUnk00 == 2) {
                        continue;
                    }
                    if (mMode == 1 && target.mUnk00 == 0 && mUnk54.mUnk00->fn_8016F3D0(target.mUnk04, 1)) {
                        continue;
                    }
                    atn::Vector3 offset = target.fn_805AE13C() - position;
                    float length = offset.GetSquareLengthXZ();
                    if (length > 0.0f) {
                        offset.fn_800F7FF0();
                    }
                    int no = fn_805A6D24(offset);
                    if (no != 8 && length < lengths[no]) {
                        targets[no] = &target;
                        lengths[no] = length;
                    }
                }
                if (targets[sector] != 0) {
                    mUnk48 = *targets[sector];
                    mUnkA80 = 10;
                    fn_805A70D8(8, 1.0f);
                }
            } else {
                for (unsigned int i = 0; i < mTargets.size(); i++) {
                    UnkA8C& target = mTargets[i];
                    if (target == current) {
                        int sectors[3] = {sector, (sector + 1) % 8, sector > 0 ? sector - 1 : 7};
                        for (int j = 0; j < 3; j++) {
                            UnkA8C* next = target.mNext[sectors[j]];
                            if (next == 0) {
                                continue;
                            }
                            if (mMode == 1 && next->mUnk00 == 0 && mUnk54.mUnk00->fn_8016F3D0(next->mUnk04, 1)) {
                                continue;
                            }
                            mUnk48 = *next;
                            mUnkA80 = 10;
                            fn_805A70D8(8, 1.0f);
                            return;
                        }
                        return;
                    }
                }
            }
        }
    }
}

void TacView::Unk48::fn_805AB1B4(BattleCharaTask* chara) {
    mUnk00 = 0;
    mUnk04 = chara;
}

bool TacView::Unk48::fn_805AB1C4() const {
    return mUnk00 != 2;
}

// Adds a player that exists and is not the leader.
static void fn_805AB1DC(atn::SimpleVector<BattleCharaTask*>& list, BattleCharaTask* chara) {
    if (chara != 0 && chara->mType != 0) {
        list.push_back(chara);
    }
}

void TacView::fn_805AB82C(int mode) {
    mTargets.clear();
    if (mode == 3) {
        mode = 0;
    }
    BattleCharaTask* leader = PlayerManager::GetInstance() != 0 ? PlayerManager::GetInstance()->fn_8000DCF4() : 0;
    if (mode == 0) {
        atn::SimpleVector<BattleCharaTask*> list;
        if (PlayerManager::GetInstance() != 0) {
            list.push_back(leader);
            fn_805AB1DC(list, PlayerManager::GetInstance()->fn_8054A340(0));
            fn_805AB1DC(list, PlayerManager::GetInstance()->fn_8054A340(2));
            fn_805AB1DC(list, PlayerManager::GetInstance()->fn_8054A340(3));
            fn_805AB1DC(list, PlayerManager::GetInstance()->fn_8054A340(6));
            fn_805AB1DC(list, PlayerManager::GetInstance()->fn_8054A340(1));
            fn_805AB1DC(list, PlayerManager::GetInstance()->fn_8054A340(9));
            fn_805AB1DC(list, PlayerManager::GetInstance()->fn_8054A340(10));
            fn_805AB1DC(list, PlayerManager::GetInstance()->fn_8054A340(4));
            fn_805AB1DC(list, PlayerManager::GetInstance()->fn_8054A340(5));
            fn_805AB1DC(list, PlayerManager::GetInstance()->fn_8054A340(11));
            fn_805AB1DC(list, PlayerManager::GetInstance()->fn_8054A340(14));
        }
        for (PlayerTask* player = PlayerManager::GetInstance()->GetHead(); player != 0; player = player->GetNext()) {
            for (const int* id = GUEST_ID; *id > 0; id++) {
                if (*id == player->GetCharaId()) {
                    list.push_back(player);
                    break;
                }
            }
        }
        for (unsigned int i = 0; i < list.size(); i++) {
            BattleCharaTask* chara = list[i];
            if (chara != 0 && !chara->IsFreezeTask() && !chara->GetUnk54C_2000() && chara->GetUnkC54() &&
                (!chara->GetStatus()->GetUnk0C_20() || chara->GetStatus()->mUnk224 > 0) &&
                !chara->GetStatus()->fn_8013A16C(0x100) && !chara->GetStatus()->fn_8013A16C(0x10000) &&
                (!chara->GetStatus()->fn_8013A16C(0x40) || chara->GetUnkF94()) &&
                (leader == 0 || leader->GetAIData()->mUnkB4 <= 0 || chara->GetAIData()->mUnkB4 <= 0 ||
                 leader->GetAIData()->mUnkB4 == chara->GetAIData()->mUnkB4)) {
                UnkA8C target;
                target.fn_805AB1B4(chara);
                mTargets.push_back(target);
            }
        }
    } else if (mode == 1) {
        for (EnemyTask* enemy = EnemyManager::GetInstance() != 0 ? EnemyManager::GetInstance()->GetHead() : 0; enemy != 0;
             enemy = enemy->GetNext()) {
            if (enemy->IsUnkD() && !enemy->GetUnk54C_2000() && enemy->GetAIData()->mUnkC0 != 0 && enemy->GetUnk146C() != 41) {
                UnkA8C target;
                target.fn_805AB1B4(enemy);
                mTargets.push_back(target);
            }
        }
    }
    for (unsigned int i = 0; i < mTargets.size(); i++) {
        UnkA8C& target = mTargets[i];
        float lengths[8];
        for (int j = 0; j < 8; j++) {
            lengths[j] = 1e16f;
        }
        for (unsigned int j = 0; j < mTargets.size(); j++) {
            UnkA8C& other = mTargets[j];
            if (j == i || !other.fn_805AB1C4()) {
                continue;
            }
            atn::Vector3 offset = other.fn_805AE13C() - target.fn_805AE13C();
            float length = offset.GetSquareLengthXZ();
            if (length > 0.0f) {
                offset.fn_800F7FF0();
            }
            int sector = fn_805A6D24(offset);
            if (sector != 8 && length < lengths[sector]) {
                lengths[sector] = length;
                target.mNext[sector] = &other;
            }
        }
    }
}

// Does an enemy carry out the action 34. Inlined in 0x805ABE78, the name is descriptive.
static inline int HasEnemyAction34() {
    for (EnemyTask* enemy = EnemyManager::instance_ != 0 ? EnemyManager::instance_->GetHead() : 0; enemy != 0;
         enemy = enemy->GetNext()) {
        if (enemy->IsUnkD() && enemy->mAIData.mUnkC0 > 0 && enemy->mUnk146C == 34) {
            return 1;
        }
    }
    return 0;
}

void TacView::fn_805ABE78() {
    if (mUnk48.mUnk00 != 0) {
        return;
    }
    BattleCharaTask* chara = mUnk48.mUnk04;
    if (chara->mType == 2) {
        return;
    }
    mUnk54.fn_805AE18C();
    int type = db::GetPlayerTypeFromCharaId(chara->mCharaId);
    if (0 <= type && type < 7) {
        mUnk54.mUnk64[0] = 5;
        mUnk54.mUnk74[0] = chara->mStatus.mUnk2CC.size() - 1;
    }
    if (chara->mStatus.mUnk228 < 1.0f) {
        mUnk54.mUnk50[0] = false;
    }
    mUnk54.mUnk08 = fn_805AA394(chara);
    switch (type) {
        case 0:
            mUnk54.mUnk64[1] = 6;
            mUnk54.mUnk64[2] = 1;
            mUnk54.mUnk50[2] = CanUseMagic(chara);
            mUnk54.mUnk84[0] = 8;
            mUnk54.mUnk84[1] = 0;
            mUnk54.mUnk84[2] = 8;
            break;
        case 1:
        case 9:
        case 10:
            mUnk54.mUnk64[1] = 1;
            mUnk54.mUnk64[2] = 3;
            if (mUnk54.mUnk50[0]) {
                mUnk54.mUnk50[0] = CanUseMagic(chara);
            }
            mUnk54.mUnk50[1] = !chara->mStatus.fn_8013A16C(4);
            mUnk54.mUnk50[2] = !chara->mStatus.fn_8013A16C(4);
            mUnk54.mUnk84[0] = 2;
            mUnk54.mUnk84[1] = 9;
            mUnk54.mUnk84[2] = 3;
            break;
        case 2:
        case 3:
            if (type == 2) {
                mUnk54.mUnk64[1] = 6;
            } else {
                mUnk54.mUnk64[1] = 7;
            }
            mUnk54.mUnk64[2] = 4;
            mUnk54.mUnk84[0] = 0;
            mUnk54.mUnk84[1] = 0;
            mUnk54.mUnk84[2] = 2;
            break;
        case 4:
            mUnk54.mUnk64[1] = 1;
            mUnk54.mUnk64[2] = 4;
            if (mUnk54.mUnk50[0]) {
                mUnk54.mUnk50[0] = CanUseMagic(chara);
            }
            mUnk54.mUnk50[1] = !chara->mStatus.fn_8013A16C(4);
            mUnk54.mUnk50[2] = !chara->mStatus.fn_8013A16C(4);
            mUnk54.mUnk84[0] = 5;
            mUnk54.mUnk84[1] = 5;
            mUnk54.mUnk84[2] = 4;
            break;
        case 5:
            mUnk54.mUnk64[1] = 3;
            mUnk54.mUnk64[2] = 1;
            if (mUnk54.mUnk50[0]) {
                mUnk54.mUnk50[0] = CanUseMagic(chara);
            }
            mUnk54.mUnk50[1] = !chara->mStatus.fn_8013A16C(4);
            mUnk54.mUnk50[2] = !chara->mStatus.fn_8013A16C(4);
            mUnk54.mUnk84[0] = 3;
            mUnk54.mUnk84[1] = 3;
            mUnk54.mUnk84[2] = 7;
            break;
        case 6:
            mUnk54.mUnk64[1] = 1;
            mUnk54.mUnk64[2] = 4;
            if (mUnk54.mUnk50[0]) {
                mUnk54.mUnk50[0] = CanUseMagic(chara);
            }
            mUnk54.mUnk50[1] = !chara->mStatus.fn_8013A16C(4);
            mUnk54.mUnk84[0] = 6;
            mUnk54.mUnk84[1] = 6;
            mUnk54.mUnk84[2] = 0;
            break;
        case 11:
            mUnk54.mUnk64[1] = 7;
            mUnk54.mUnk84[1] = 0;
            mUnk54.mUnk50[2] = false;
            break;
        default:
            switch (chara->mParam->mUnk122) {
                case 1:
                    mUnk54.mUnk64[1] = 6;
                    mUnk54.mUnk84[1] = 0;
                    mUnk54.mUnk50[2] = false;
                    break;
                case 2: {
                    mUnk54.mUnk64[1] = 1;
                    mUnk54.mUnk74[1] = 0;
                    mUnk54.mUnk50[1] = !chara->mStatus.fn_8013A16C(4);
                    const db::Skill* skill = db::GetSkill(chara->mStatus.mUnk2CC[0].mUnk00[0]);
                    if (skill != 0 && skill->mUnk74[1] > 0.0f) {
                        mUnk54.mUnk84[1] = 6;
                    } else {
                        mUnk54.mUnk84[1] = 5;
                    }
                    mUnk54.mUnk50[2] = false;
                    break;
                }
                case 3:
                    mUnk54.mUnk64[1] = 3;
                    mUnk54.mUnk74[1] = 0;
                    mUnk54.mUnk50[1] = !chara->mStatus.fn_8013A16C(4);
                    mUnk54.mUnk84[1] = 3;
                    mUnk54.mUnk50[2] = false;
                    break;
                case 4:
                    mUnk54.mUnk64[1] = 11;
                    mUnk54.mUnk64[2] = 10;
                    mUnk54.mUnk84[1] = 1;
                    mUnk54.mUnk84[2] = 0;
                    break;
            }
            break;
    }
    if (HasEnemyAction34()) {
        mUnk54.mUnk64[3] = 9;
        if (chara->mType == 0) {
            mUnk54.mUnk50[3] = false;
        }
    } else {
        mUnk54.mUnk64[3] = 8;
        bool canSelect = false;
        if (SkillEffectManager::instance_ != 0 && SkillEffectManager::instance_->fn_8059D310(chara) > 0) {
            canSelect = true;
        }
        for (PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0; player != 0;
             player = player->GetNext()) {
            if (!player->IsFreezeTask() && !player->IsUnkJ() && player->mParam != 0 &&
                (player->mParam->mUnk122 == 2 || player->mParam->mUnk122 == 3)) {
                canSelect = true;
                break;
            }
        }
        mUnk54.mUnk50[3] = canSelect;
    }
    for (int i = 0; i < 4; i++) {
        int kind = mUnk54.mUnk64[i];
        if (kind < 0) {
            continue;
        }
        if (kind < 6) {
            if (0 <= type && type < 7) {
                if (mUnk54.mUnk74[i] >= 0) {
                    int id = chara->mStatus.mUnk2CC[mUnk54.mUnk74[i]].mUnk00[0];
                    mUnk54.mUnk54[i] = id > 0 ? db::GetSkill(id) : 0;
                } else {
                    mUnk54.mUnk54[i] = fn_80219344(chara, kind);
                }
            } else {
                if (mUnk54.mUnk74[i] >= 0) {
                    mUnk54.mUnk54[i] = db::GetSkill(chara->mStatus.mUnk2CC[mUnk54.mUnk74[i]].mUnk00[0]);
                } else {
                    mUnk54.mUnk54[i] = db::GetSkill(chara->mStatus.mUnk2CC[i].mUnk00[0]);
                }
            }
        } else {
            mUnk54.mUnk54[i] = &sCommonSkill[kind - 6];
        }
        if (mUnk54.mUnk54[i] == 0) {
            mUnk54.mUnk50[i] = false;
        }
    }
}

void TacView::fn_805AC75C() {
    if (mUnk48.mUnk00 == 0) {
        BattleCharaTask* chara = mUnk48.mUnk04;
        if (chara->mType != 2) {
            // Not used: 0x805AC7AC compares PlayerManager::instance_ with 0 and does nothing with the result.
            const PlayerTask* player = PlayerManager::GetInstance() != 0 ? PlayerManager::GetInstance()->GetHead() : 0;
            atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(mUnk48.fn_805AE13C());
            mUnk15B0.mSelect->MeltTask();
            mUnk15B0.mSelect->SetTimer(15.0f);
            mUnk15B0.mSelect->GetVars().SetVariablePos("basePoint", 320.0f, 0);
            mUnk15B0.mSelect->GetVars().SetVariablePos("basePoint", 220.0f, 1);
            atn::D2ARect rect;
            rect = mUnk15B0.mSelect->GetRect("select_center");
            mUnk15B0.mHpFlash->fn_801F4818("basePoint", rect);
            rect = mUnk15B0.mSelect->GetRect("select_left");
            mUnk15B0.mArrows[1]->SetVariablePosNoScale("basePoint", rect);
            rect = mUnk15B0.mSelect->GetRect("select_right");
            mUnk15B0.mArrows[2]->SetVariablePosNoScale("basePoint", rect);
            rect = mUnk15B0.mSelect->GetRect("select_up");
            mUnk15B0.mArrows[0]->SetVariablePosNoScale("basePoint", rect);
            rect = mUnk15B0.mSelect->GetRect("select_down");
            mUnk15B0.mArrows[3]->SetVariablePosNoScale("basePoint", rect);
            if (chara->mStatus.mUnk228 < 1.0f) {
                mUnk15B0.mArrows[0]->SetVariableFloat("tensionOn", 0.3f);
            } else {
                mUnk15B0.mArrows[0]->SetVariableFloat("tensionOn", 1.0f);
            }

            float fade = MAX(0.0f, MIN(1.0f, mUnk15B0.mTimer / 12.0f));
            if (mUnk15B0.mSelected == 0) {
                mUnk15B0.mSelect->GetVars().SetVariableFloat("fade", fade);
                mUnk15B0.mHpFlash->GetVars().SetVariableFloat("fade", fade);
            } else {
                fade = 1.0f - fade;
                mUnk15B0.mSelect->GetVars().SetVariableFloat("fade", fade);
                mUnk15B0.mHpFlash->GetVars().SetVariableFloat("fade", fade);
            }

            const CharaIdTable* table = chara->mUnk60;
            if (table != 0) {
                mUnk15B0.mFace->MeltTask();
                mUnk15B0.mFace->GetVars().SetVariableString("chara_name", table->mShortName);
                fn_804A4AEC(mUnk15B0.mFace, table, 4, 2);
            }

            float rate = chara->mStatus.mHP / chara->mStatus.mUnkE8.mUnk84;
            int life = chara->mStatus.mUnk224;
            int count = chara->mStatus.mUnk300;
            mUnk15B0.mSelect->fn_801F4CB4("nowHP", chara->mStatus.mHP, 0);
            mUnk15B0.mSelect->GetVars().SetVariableFloat("hpRate", rate);
            if (rate < 0.3f) {
                mUnk15B0.mHpFlash->MeltTask();
                mUnk15B0.mSelect->SetVColorRGB("barColor", 255.0f, 0.0f, 0.0f);
                mUnk15B0.mHpFlash->SetVColorRGB("flashColor", 255.0f, 0.0f, 0.0f);
            } else if (rate < 0.6f) {
                mUnk15B0.mHpFlash->MeltTask();
                mUnk15B0.mSelect->SetVColorRGB("barColor", 255.0f, 180.0f, 20.0f);
                mUnk15B0.mHpFlash->SetVColorRGB("flashColor", 255.0f, 180.0f, 20.0f);
            } else {
                mUnk15B0.mSelect->SetVColorRGB("barColor", 255.0f, 255.0f, 255.0f);
                mUnk15B0.mHpFlash->SetVColorRGB("flashColor", 255.0f, 255.0f, 255.0f);
            }
            if (count <= 0) {
                mUnk15B0.mSelect->GetVars().SetVariableFloat("colOn", 1.0f);
                mUnk15B0.mSelect->SetTimer(20.0f * (5 - life) + 30.0f);
            } else {
                mUnk15B0.mSelect->GetVars().SetVariableFloat("colOn", 0.0f);
                mUnk15B0.mSelect->SetTimer(MAX(0.0f, 15.0f * (2 - count)));
            }
            if (life <= 1) {
                mUnk15B0.mSelect->GetVars().SetVariableFloat("colR", 255.0f);
                mUnk15B0.mSelect->GetVars().SetVariableFloat("colG", 0.0f);
                mUnk15B0.mSelect->GetVars().SetVariableFloat("colB", 0.0f);
            } else if (life <= 2) {
                mUnk15B0.mSelect->GetVars().SetVariableFloat("colR", 255.0f);
                mUnk15B0.mSelect->GetVars().SetVariableFloat("colG", 180.0f);
                mUnk15B0.mSelect->GetVars().SetVariableFloat("colB", 0.0f);
            } else {
                mUnk15B0.mSelect->GetVars().SetVariableFloat("colR", 0.0f);
                mUnk15B0.mSelect->GetVars().SetVariableFloat("colG", 255.0f);
                mUnk15B0.mSelect->GetVars().SetVariableFloat("colB", 100.0f);
            }

            for (int i = 0; i < 4; i++) {
                if (mUnk54.mUnk54[i] == 0) {
                    continue;
                }
                mUnk15B0.mArrows[i]->MeltTask();
                atn::D2ARect text = mUnk15B0.mArrows[i]->GetRect("TextMain");
                float length =
                    atn::Font::instance_->GetFontSizeUnicode(text.mField08, mUnk54.mUnk54[i]->mName, true, 1, 0.0f);
                mUnk15B0.mArrows[i]->SetVariableFloat("msgLen", length);
                mUnk15B0.mArrows[i]->SetVariableString("text", mUnk54.mUnk54[i]->mName);
                mUnk15B0.mArrows[i]->SetVariableString("textSub", mUnk54.mUnk54[i]->mName);
                if (i == mUnk54.mUnk08) {
                    mUnk15B0.mArrows[i]->SetVariableFloat("skipSelect", 1.0f);
                } else {
                    mUnk15B0.mArrows[i]->SetVariableFloat("skipSelect", 0.0f);
                }
                if (mUnk54.mUnk84[i] < 0) {
                    mUnk15B0.mArrows[i]->SetVariableFloat("iconOn", 0.0f);
                } else {
                    mUnk15B0.mArrows[i]->SetVariableFloat("iconOn", 1.0f);
                    fn_803DDD54(mUnk15B0.mArrows[i], mUnk54.mUnk84[i]);
                }
                mUnk15B0.mArrows[i]->SetVariableFloat("canSelect", mUnk54.mUnk50[i]);
                if (mUnk15B0.mSelected == 0) {
                    mUnk15B0.mArrows[i]->SetTimer(mUnk15B0.mTimer);
                } else if (mUnk15B0.mArrows[i] == mUnk15B0.mSelected) {
                    mUnk15B0.mArrows[i]->SetTimer(mUnk15B0.mTimer + 16);
                } else {
                    mUnk15B0.mArrows[i]->SetTimer(mUnk15B0.mTimer + 31);
                }
            }

            if (SetConfig::instance_->mUnk14 != 0) {
                std::vector<std::wstring> lines;
                for (int i = 0; i < 4; i++) {
                    if (mUnk54.mUnk54[i] != 0) {
                        wchar_t buffer[256];
                        atn::swprintf(buffer, L"%s\xFF1A%s\n", mUnk54.mUnk54[i]->mName, mUnk54.mUnk54[i]->mHelp);
                        lines.push_back(buffer);
                    }
                }
                for (; lines.size() < 3;) {
                    lines.push_back(L"\n");
                }
                std::wstring text = lines[0] + lines[1] + lines[2];
                GameUI::instance_->fn_803E4978(text.c_str());
            }
        }
    }
    mUnk15B0.mTimer = MIN(MAX(mUnk15B0.mTimer + 1, 0), 15);
}

void TacView::fn_805ADC04() {
    mUnk1594 = 0;
    mUnk15FC.clear();
}

void TacView::fn_805ADC14() {
    mUnk1594 = 0;
    mUnk15FC.clear();
}

void TacView::fn_805ADC24(const CharaTask* chara, const db::Skill* skill) {
    if (chara == 0 || skill == 0) {
        return;
    }
    for (unsigned int i = 0; i < mUnk15FC.size(); i++) {
        Unk1600& entry = mUnk15FC[i];
        if (entry.mChara == chara && entry.mFlags != 0) {
            entry.mSkill = skill;
            if ((entry.mFlags & 2) == 2) {
                entry.mFlags |= 1;
                entry.mFlags &= ~2;
            }
            return;
        }
    }
    mUnk15FC.push_back(Unk1600(chara, skill, 1));
}

bool TacView::fn_805ADCC4(const CharaTask* chara, const db::Skill* skill, int state) const {
    for (unsigned int i = 0; i < mUnk15FC.size(); i++) {
        const Unk1600& entry = mUnk15FC[i];
        if (entry.mChara == chara && (skill == 0 || entry.mSkill == skill)) {
            if (state != 0 && entry.mFlags <= 1) {
                return true;
            }
            if (state == 0 && entry.mFlags == 0) {
                return true;
            }
        }
    }
    return false;
}

const db::Skill* TacView::fn_805ADD40(const CharaTask* chara) const {
    for (unsigned int i = 0; i < mUnk15FC.size(); i++) {
        const Unk1600& entry = mUnk15FC[i];
        if (entry.mChara == chara && entry.mFlags <= 1) {
            return entry.mSkill;
        }
    }
    return 0;
}

void TacView::fn_805ADD84(CharaTask* chara, const db::Skill* skill) {
    for (unsigned int i = 0; i < mUnk15FC.size(); i++) {
        Unk1600& entry = mUnk15FC[i];
        if (entry.mChara == chara && entry.mSkill == skill && (entry.mFlags & 2) != 2) {
            entry.mFlags = 0;
            entry.mFlags |= 2;
        }
    }
}

void TacView::fn_805ADDD8(const CharaTask* chara) {
    for (unsigned int i = 0; i < mUnk15FC.size(); i++) {
        Unk1600& entry = mUnk15FC[i];
        if (chara != 0 && entry.mChara != chara) {
            continue;
        }
        if ((entry.mFlags & 1) == 1) {
            for (unsigned int j = 0; j < mUnk15FC.size(); j++) {
                Unk1600& other = mUnk15FC[j];
                if (other.mChara == entry.mChara && other.mFlags == 0) {
                    other.mSkill = entry.mSkill;
                    entry.mFlags |= 4;
                    break;
                }
            }
        } else if ((entry.mFlags & 2) == 2) {
            entry.mFlags |= 4;
        }
    }
    for (Unk1600* it = mUnk15FC.begin(); it != mUnk15FC.end();) {
        if ((it->mFlags & 4) == 4) {
            mUnk15FC.erase(it);
        } else {
            it++;
        }
    }
    for (Unk1600* it = mUnk15FC.begin(); it != mUnk15FC.end(); it++) {
        if (it->mFlags != 0) {
            it->mFlags = 0;
        }
    }
}

void TacView::fn_805ADF54(const CharaTask* chara) {
    for (unsigned int i = 0; i < mUnk15FC.size(); i++) {
        Unk1600& entry = mUnk15FC[i];
        if (chara != 0 && entry.mChara != chara) {
            continue;
        }
        if (entry.mFlags != 0) {
            entry.mFlags |= 4;
        }
    }
    for (Unk1600* it = mUnk15FC.begin(); it != mUnk15FC.end();) {
        if ((it->mFlags & 4) == 4) {
            mUnk15FC.erase(it);
        } else {
            it++;
        }
    }
}

void TacView::fn_805AE038(SkillEffect* effect) {
    if (effect != 0) {
        Unk48 current = mUnk15D8.mUnk18;
        if (!current.fn_805AB1C4() || (current.mUnk00 == 1 && current.mUnk08 != effect)) {
            if (effect->mOwner->mType == 2) {
                fn_805A70D8(8, 1.0f);
            } else {
                fn_805A70D8(7, 1.0f);
            }
        }
        mUnk15D8.mUnk18.mUnk00 = 1;
        mUnk15D8.mUnk18.mUnk08 = effect;
    } else {
        if (mUnk15D8.mUnk18.mUnk00 != 2) {
            fn_805A70D8(9, 1.0f);
        }
        mUnk15D8.mUnk18.Clear();
    }
}

atn::Vector3 TacView::Unk48::fn_805AE13C() const {
    if (mUnk00 == 0) {
        return mUnk04->fn_801781B0();
    }
    if (mUnk00 == 1) {
        return mUnk08->mPosition;
    }
    return lbl_807C7030;
}

void TacView::UnkF0::fn_805AE18C() {
    mUnk00 = 0;
    mUnk04 = 0;
    mUnk08 = 1;
    mUnk0C = 0;
    mUnk10 = 0;
    mUnk14 = 0;
    mUnk18.fn_8003E918();
    mUnk4C = -1;
    memset(mUnk54, 0, sizeof(mUnk54));
    for (int i = 0; i < 4; i++) {
        mUnk64[i] = -1;
        mUnk74[i] = -1;
        mUnk50[i] = true;
        mUnk84[i] = -1;
    }
    mUnk94 = 0;
}
