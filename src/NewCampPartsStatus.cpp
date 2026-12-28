#include "NewCampPartsStatus.h"

#include <stdio.h>
#include <string.h>

#include <macros.h>

#include "CharaStatus.h"
#include "CharaTask.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GameUI.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "NewCampTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "TutorialTask.h"
#include "atn/MathConstant.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/D3Anime.h"
#include "atn/D3AnimeInstance.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "db/CharaParam.h"
#include "db/Growth.h"
#include "db/TutorialInfo.h"

static const NewCampPartsBase::PartName sPartNames[NewCampPartsStatus::PART_NUM] = {
    {"option_board01_0001", "status_logo.d2a", false},
    {"option_board03_0002", "", false},
    {"protector_in_board18_8001", "", false},
    {"status_board01_0004", "", true},
    {"status_board01_0003", "", false},
    {"status_board01_0002", "", true},
    {"status_board01_0001", "", true},
    {"status_board01_0005", "", true},
};

static const char* const sLocatorSetName = "status_board";

// Does the part move with the pages.
static const int sIsPagePart[NewCampPartsStatus::PART_NUM] = {0, 0, 0, 1, 1, 1, 1, 1};

// Places of the cursor in the layout of a member, the last one is that of the tension skill.
static const char* const sCursorNames[NewCampPartsStatus::SKILL_NUM] = {
    "lw_list_text_message_0001", "lw_list_text_message_0002", "lw_list_text_message_0003",
    "lw_list_text_message_0004", "lw_list_text_message_0005", "lw_list_text_message_0006",
    "lw_list_text_message_0007", "lw_list_text_message_0008", "lw_list_text_message_0009",
    "lw_list_text_message_0010",
};

// Offset of the parts while the page of the hints is open.
static const atn::Vector3 sHintOffset(500.0f, 0.0f, 0.0f);

// Brings a value back to 0.
static inline void ApproachZero(float& value, float step) {
    if (value > 0.0f) {
        value = MAX(0.0f, value - step);
    } else if (value < 0.0f) {
        value = MIN(0.0f, step + value);
    }
}

NewCampPartsStatus* NewCampPartsStatus::SetTask(NewCampTask* parent) {
    if (parent != 0) {
        return new (MEMORY_TAG_1, "", "", 0) NewCampPartsStatus(parent);
    }
    return 0;
}

NewCampPartsStatus::NewCampPartsStatus(NewCampTask* parent)
    : NewCampPartsBase(parent),
      mUnk110(0.0f),
      mUnk118(0),
      mUnk5D4(0.0f),
      mUnk5D8(0),
      mUnk5E4(0.0f, 0.0f, 0.0f),
      mMoveOffset(292.0f, 0.0f, 0.0f) {
    mUnk98 = "status_board";
    mUnk7C = STATE_MEMBER;
    mUnk4C = PART_NUM;
    if (mUnk4C > 0) {
        mUnk50.reset(new (MEMORY_TAG_1, "", "", 0) LayoutPart[mUnk4C]);
        fn_8050FB3C(mUnk4C, mUnk50.get(), sPartNames, 0, 0);
        fn_8050FC8C(mUnk4C, mUnk50.get(), 1);
    }
    mUnk5C.VFunc01("camera/ui/status_camera.xsca");
    for (int i = 0; i < MEMBER_NUM; i++) {
        mUnkD4[i].mAnime = atn::D3Anime::SetTask(this, "/data/d2anime/status_base.d2a", 1);
        mUnkD4[i].mAnime->SetTaskPause(1);
        mUnkD4[i].mAnimeInstance = atn::D3AnimeInstance::SetTask(this, "/data/d2anime/camp_status.d2a", 1);
        mUnkD4[i].mAnimeInstance->SetTaskPause(1);
    }
    mUnk10C = atn::D2A_Task::SetTask(this, "/data/d2anime/status_select.d2a", 0);
    mUnk10C->SetTaskPause(1);
    mUnk5DC = 0;
    mUnk5E0 = 0;
}

NewCampPartsStatus::~NewCampPartsStatus() {}

int NewCampPartsStatus::VFunc17() {
    return 0;
}

void NewCampPartsStatus::VFunc05(MapTask* map) {
    fn_8050FD3C(map, mUnk50.get(), sPartNames, mUnk4C, sLocatorSetName);
    mUnk58 = -1.0f;
    for (int i = 0; i < MEMBER_NUM; i++) {
        mUnkD4[i].mAnime->SetTaskPause(0);
        mUnkD4[i].mAnimeInstance->SetTaskPause(0);
    }
    VFunc13(0);
}

void NewCampPartsStatus::LoopExecute() {
    VFunc06();
    ApproachZero(mUnk5D4, 0.2f);
    ApproachZero(mUnk110, 0.1f);
}

void NewCampPartsStatus::Draw() {
    int isActive = 0;
    if (IsActivePage() && mUnk48->GetUnk11F8() != 1) {
        isActive = 1;
    }
    VFunc13(isActive);

    atn::Vector3 target = mUnk48->GetPage() == 6 ? sHintOffset : atn::constant::VEC3_ZERO;
    mUnk5E4 = atn::Lerp(mUnk5E4, target, 0.2f);
    atn::Vector3 offset = mMoveOffset * mUnk5D4;
    for (int i = 0; i < mUnk4C; i++) {
        LayoutPart* part = &mUnk50[i];
        VFunc22(part, 0, 7, 0.0f);
        if (part->GetInstance() != 0) {
            atn::Matrix3x4 matrix(part->GetInstance()->mMtx);
            atn::Vector3 position = matrix.GetTranslation() + mUnk5E4;
            if (sIsPagePart[i] != 0) {
                position += offset;
            }
            matrix.SetTranslation(position);
            part->GetInstance()->SetMatrix(matrix);
        }
        VFunc20(part, "reference");
        VFunc19(part, "reference");
        VFunc21(part);
    }

    if (mUnk7C == STATE_SKILL && mUnk5D8 >= 0) {
        Member* member = &mUnk11C[mUnk118];
        if (mUnk5D8 < (int)member->mSkills.size() && member->mSkills[mUnk5D8].mHelp != 0) {
            lbl_8087F580->SetHelp(member->mSkills[mUnk5D8].mHelp, 0);
        }
    }

    LayoutPart* part = &mUnk50[PART_PAGE];
    if (isActive && part->GetModel() != 0 && part->GetInstance() != 0) {
        Page* page = &mUnkD4[mUnk118];
        Member* member = &mUnk11C[mUnk118];
        if (page->mAnime->GetModel() != 0) {
            char name[0x40];
            sprintf(name, "null_cursor");
            atn::D2ARect rect = page->mAnime->GetModel()->GetRect(name);
            fn_805118B8(0, 0, part, &rect, mUnk7C != STATE_MEMBER);
            if (mUnk7C != STATE_MEMBER) {
                int line = mUnk5D8;
                if (line >= 0 && line < (int)member->mSkills.size() && member->mSkills[line].mIsTension != 0) {
                    line = SKILL_NUM - 1;
                }
                sprintf(name, "camp_cursor%d", line + 1);
                atn::D2ARect cursor = page->mAnime->GetModel()->GetRect(name);
                fn_805118B8(page->mAnime->GetModel(), sCursorNames[line], part, &cursor, 0);
            }
        }
    }

    if (mUnk10C != 0 && !mUnk96) {
        if (isActive && mUnk11C.size() >= 2 && mUnk7C == STATE_MEMBER) {
            mUnk10C->SetTimerStep(1.0f);
        } else {
            mUnk10C->SetTimerStep(-1.0f);
        }
        if (mUnk110 > 0.0f) {
            mUnk10C->GetVars().SetVariableFloat("arrowR", mUnk110);
            mUnk10C->GetVars().SetVariableFloat("arrowL", 0.0f);
        } else if (mUnk110 < 0.0f) {
            mUnk10C->GetVars().SetVariableFloat("arrowR", 0.0f);
            mUnk10C->GetVars().SetVariableFloat("arrowL", -mUnk110);
        } else {
            mUnk10C->GetVars().SetVariableFloat("arrowR", 0.0f);
            mUnk10C->GetVars().SetVariableFloat("arrowL", 0.0f);
        }
    }
    fn_80528BF4();
}

void NewCampPartsStatus::VFunc06() {
    if (!mUnk96) {
        return;
    }
    int isLoaded = 1;
    for (int i = 0; i < mUnk4C; i++) {
        if (mUnk50[i].mAnime != 0 && mUnk50[i].mAnime->IsLoading()) {
            isLoaded = 0;
            break;
        }
    }
    for (int i = 0; i < MEMBER_NUM; i++) {
        if (mUnkD4[i].mAnime->IsLoading()) {
            isLoaded = 0;
        }
        if (mUnkD4[i].mAnimeInstance->IsLoading()) {
            isLoaded = 0;
        }
    }
    if (!mUnk10C->IsQueriedTask()) {
        isLoaded = 0;
    }
    if (!isLoaded) {
        return;
    }

    for (int i = 0; i < mUnk4C; i++) {
        StartLayoutAnime(mUnk50[i].mAnime, 1, 0.0f, 0, 1.0f);
    }
    for (int i = 0; i < MEMBER_NUM; i++) {
        StartLayoutAnime(mUnkD4[i].mAnime, 1, 1000.0f, 0, 0.0f);
        StartLayoutAnime(mUnkD4[i].mAnimeInstance, 1, 0.0f, 0, 0.0f);
    }
    StartLayoutAnime(mUnk10C, 1, 0.0f, 0, 1.0f);
    if (mUnk48->mUnk11F0 != this) {
        VFunc13(0);
    }
    VFunc16();
    fn_8052793C();
    mUnk96 = false;
}

void NewCampPartsStatus::VFunc07() {
    VFunc13(0);
    mUnk118 = 0;
    mUnk5D8 = 0;
    mUnk7C = STATE_MEMBER;
    mUnk5E4 = atn::constant::VEC3_ZERO;
    mUnk11C.clear();
    Member member;
    for (int i = 0; i < mUnk48->GetMemberNum(); i++) {
        member.mNo = i;
        member.mPlayerType = mUnk48->GetMember(i).mPlayerType;
        mUnk11C.push_back(member);
    }
    if (mUnk5DC != 0) {
        mUnk5DC->DeleteTask();
        mUnk5DC = 0;
    }
    mUnk5E0 = 0;
    mUnk96 = true;
}

void NewCampPartsStatus::VFunc08() {
    mUnk7C = STATE_MEMBER;
    mUnk58 = -1.0f;
    mUnk95 = false;
    for (int i = 0; i < mUnk4C; i++) {
        if (strcmp(sPartNames[i].mUnk04, "\0") == 0) {
            mUnk50[i].mAnime = 0;
        }
    }
    if (mUnk5DC != 0) {
        mUnk5DC->DeleteTask();
        mUnk5DC = 0;
    }
    mUnk5E0 = 0;
    mUnk96 = false;
}

void NewCampPartsStatus::VFunc09() {
    mUnk95 = false;
    mUnk58 = 1.0f;
    switch (mUnk7C) {
        case STATE_MEMBER:
            fn_805289AC();
            if (IsActivePage() && mUnk48->GetUnk11F8() != 1 && mUnk118 >= 0 && mUnk118 < mUnk11C.size() &&
                !mUnk11C[mUnk118].mSkills.empty()) {
                lbl_8087F580->AddButtonHint(15, atn::constant::VEC3_ZERO, 0);
            }
            break;
        case STATE_SKILL:
            fn_80528A94();
            break;
        case STATE_TUTORIAL:
            if (mUnk5DC == 0) {
                if (--mUnk5E0 <= 0) {
                    SetState(STATE_SKILL);
                }
            } else if (mUnk5DC->IsQueriedTask() && mUnk5DC->mState == TutorialTask::STATE_LOAD) {
                mUnk5DC->Start(mUnk48->mUnk6C);
            } else if (mUnk5DC->mState == TutorialTask::STATE_END) {
                mUnk5DC->DeleteTask();
                mUnk5DC = 0;
                mUnk5E0 = 15;
            }
            break;
    }
}

void NewCampPartsStatus::VFunc10() {
    mUnk95 = true;
    mUnk118 = 0;
    mUnk5D8 = 0;
    mUnk7C = STATE_MEMBER;
    fn_8052793C();
}

void NewCampPartsStatus::fn_8052793C() {
    CharaTask* leader = PlayerManager::Order()->GetPlayerByType(0);
    CharaStatus* leaderStatus = leader != 0 ? leader->GetStatus() : &Inventory::Order()->GetStatus(0);
    for (unsigned int i = 0; i < mUnk11C.size(); i++) {
        Member* member = &mUnk11C[i];
        member->mSkills.clear();
        atn::D2A_Task* task = mUnkD4[i].mAnime->GetModel();
        atn::D2A_TaskInstanceBase<32, 8>* instance = mUnkD4[i].mAnimeInstance->GetModel();
        if (task == 0 || instance == 0) {
            continue;
        }
        CharaTask* chara = PlayerManager::Order()->GetPlayerByType(member->mPlayerType);
        CharaStatus* status =
            chara != 0 ? chara->GetStatus() : &Inventory::Order()->GetStatus(member->mPlayerType);
        const db::CharaIdTable* id = db::GetCharaIdTableFromCharaId(db::GetCharaIdFromPlayerType(member->mPlayerType));
        Inventory::Order()->GetEquipment(member->mPlayerType);
        GameUI::fn_803DD160(task, db::GetCharaParam(id->mParamName));
        task->SetVariableString("name", id->mShortName);
        task->SetVariableString("nameSub", id->mShortName);
        fn_804A4AEC(task, id, 4, 2);
        fn_80511DA0(instance, status, member->mPlayerType, chara == 0);

        CharaParamBase param = status->fn_80134800(member->mPlayerType, 0, 0, 0, 0, 0, 0);
        instance->SetVariableNumber("atk_param", (int)param.mUnk00, 0);
        instance->SetVariableNumber("def_param", (int)param.mUnk08, 0);
        instance->SetVariableNumber("matk_param", (int)param.mUnk04, 0);
        instance->SetVariableNumber("mdef_param", (int)param.mUnk0C, 0);
        instance->SetVariableNumber("agi_param", param.mUnk94, 0);
        instance->SetVariableFloat("atk_updw_disp", 0.0f);
        instance->SetVariableFloat("def_updw_disp", 0.0f);
        instance->SetVariableFloat("matk_updw_disp", 0.0f);
        instance->SetVariableFloat("mdef_updw_disp", 0.0f);
        instance->SetVariableFloat("agi_updw_disp", 0.0f);

        char name[0x20];
        for (int j = 0; j < SKILL_NUM - 1; j++) {
            sprintf(name, "skillOn%02d", j);
            task->SetVariableFloat(name, 0.0f);
        }
        int num = 0;
        int tension = 0;
        int tutorial = -1;
        status->fn_8012CE4C(member->mPlayerType);
        switch (member->mPlayerType) {
            case 0:
                if (leaderStatus->IsLearnedSkill(9, 0)) {
                    fn_80528458(task, &num, member);
                }
                AddSkill(task, status, 10, &num, member, 147);
                if (status->IsLearnedSkill(63, 0)) {
                    AddSkill(task, status, 63, &num, member, 334);
                }
                AddSkill(task, status, 13, &num, member, 147);
                AddSkill(task, status, 9, &num, member, 338);
                AddSkill(task, status, 14, &num, member, 157);
                AddSkill(task, status, 15, &num, member, 164);
                AddSkill(task, status, 16, &num, member, 225);
                AddSkill(task, status, 2, &num, member, 190);
                tension = 28;
                tutorial = 167;
                break;
            case 1:
                if (status->IsLearnedSkill(50, 0)) {
                    AddSkill(task, status, 50, &num, member, -1);
                } else if (status->IsLearnedSkill(49, 0)) {
                    AddSkill(task, status, 49, &num, member, -1);
                }
                if (status->IsLearnedSkill(26, 0)) {
                    AddSkill(task, status, 26, &num, member, -1);
                } else if (status->IsLearnedSkill(25, 0)) {
                    AddSkill(task, status, 25, &num, member, -1);
                }
                tension = 60;
                tutorial = 197;
                break;
            case 2:
                if (leaderStatus->IsLearnedSkill(9, 0)) {
                    fn_80528458(task, &num, member);
                }
                if (status->IsLearnedSkill(34, 0)) {
                    AddSkill(task, status, 34, &num, member, -1);
                } else {
                    AddSkill(task, status, 54, &num, member, -1);
                }
                AddSkill(task, status, 3, &num, member, -1);
                tension = 36;
                tutorial = 192;
                break;
            case 3:
                if (leaderStatus->IsLearnedSkill(9, 0)) {
                    fn_80528578(task, &num, member);
                }
                AddSkill(task, status, 54, &num, member, -1);
                AddSkill(task, status, 3, &num, member, -1);
                tension = 53;
                tutorial = 195;
                break;
            case 4:
                if (status->IsLearnedSkill(19, 0)) {
                    AddSkill(task, status, 19, &num, member, -1);
                } else if (status->IsLearnedSkill(18, 0)) {
                    AddSkill(task, status, 18, &num, member, -1);
                }
                AddSkill(task, status, 59, &num, member, -1);
                tension = 41;
                tutorial = 193;
                break;
            case 5:
                if (status->IsLearnedSkill(26, 0)) {
                    AddSkill(task, status, 26, &num, member, -1);
                } else if (status->IsLearnedSkill(25, 0)) {
                    AddSkill(task, status, 25, &num, member, -1);
                }
                if (status->IsLearnedSkill(57, 0)) {
                    AddSkill(task, status, 57, &num, member, -1);
                } else if (status->IsLearnedSkill(56, 0)) {
                    AddSkill(task, status, 56, &num, member, -1);
                }
                tension = 1;
                tutorial = 194;
                break;
            case 6:
                if (status->IsLearnedSkill(23, 0)) {
                    AddSkill(task, status, 23, &num, member, -1);
                } else if (status->IsLearnedSkill(22, 0)) {
                    AddSkill(task, status, 22, &num, member, -1);
                }
                AddSkill(task, status, 44, &num, member, -1);
                AddSkill(task, status, 3, &num, member, -1);
                tension = 39;
                tutorial = 196;
                break;
        }
        if (status->IsLearnedSkill(tension, 0)) {
            const db::SkillGrowth* skill = db::GetSkillGrowth(tension);
            task->SetVariableString("skill_tension", skill->mName.c_str());
            task->SetVariableFloat("tensionSkillOn", 1.0f);
            SkillLine line;
            line.mNo = num;
            line.mHelp = skill->mHelp.c_str();
            line.mIsTension = 1;
            line.mTutorial = tutorial;
            member->mSkills.push_back(line);
        } else {
            task->SetVariableString("skill_tension", L"-");
            task->SetVariableFloat("tensionSkillOn", 0.0f);
        }
    }
}

void NewCampPartsStatus::AddSkill(atn::D2A_Task* task, CharaStatus* status, int skill, int* num, Member* member,
                                  int tutorial) {
    if (status->IsLearnedSkill(skill, 0)) {
        char name[0x20];
        sprintf(name, "skillOn%02d", *num);
        task->GetVars().SetVariableFloat(name, 1.0f);
        sprintf(name, "skill%02d", *num);
        const db::SkillGrowth* growth = db::GetSkillGrowth(skill);
        task->GetVars().SetVariableString(name, growth->mName.c_str());
        SkillLine line;
        line.mNo = *num;
        line.mHelp = growth->mHelp.c_str();
        line.mIsTension = 0;
        line.mTutorial = tutorial;
        member->mSkills.push_back(line);
        (*num)++;
    }
}

void NewCampPartsStatus::fn_80528458(atn::D2A_Task* task, int* num, Member* member) {
    char name[0x20];
    sprintf(name, "skillOn%02d", *num);
    task->GetVars().SetVariableFloat(name, 1.0f);
    sprintf(name, "skill%02d", *num);
    task->GetVars().SetVariableString(name, GetMenuText(1, 309));
    SkillLine line;
    line.mNo = *num;
    line.mHelp = GetMenuText(1, 317);
    line.mIsTension = 0;
    line.mTutorial = -1;
    member->mSkills.push_back(line);
    (*num)++;
}

void NewCampPartsStatus::fn_80528578(atn::D2A_Task* task, int* num, Member* member) {
    char name[0x20];
    sprintf(name, "skillOn%02d", *num);
    task->GetVars().SetVariableFloat(name, 1.0f);
    sprintf(name, "skill%02d", *num);
    task->GetVars().SetVariableString(name, GetMenuText(1, 310));
    SkillLine line;
    line.mNo = *num;
    line.mHelp = GetMenuText(1, 318);
    line.mIsTension = 0;
    line.mTutorial = -1;
    member->mSkills.push_back(line);
    (*num)++;
}

void NewCampPartsStatus::fn_80528698() {
    atn::Pad* pad = atn::Pad::instance_;
    int member = mUnk118;
    mUnk80 = member;
    mUnk84 = mUnk11C.size();
    fn_80510E98(1, 17);
    mUnk118 = mUnk80;
    if (mUnk118 != member) {
        if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_23) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_2)) {
            mUnk5D4 = -1.0f;
            mUnk110 = -1.0f;
        } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_24) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_3)) {
            mUnk5D4 = 1.0f;
            mUnk110 = 1.0f;
        }
    } else if (pad->IsClassicController(atn::Pad::PORT_0)) {
        if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_11)) {
            mUnk118 = (mUnk118 + 1) % mUnk84;
            if (mUnk118 != member) {
                PlaySystemSe(17);
                mUnk5D4 = 1.0f;
                mUnk110 = 1.0f;
            }
        } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_10)) {
            mUnk118 = (mUnk84 + mUnk118 - 1) % mUnk84;
            if (mUnk118 != member) {
                PlaySystemSe(17);
                mUnk5D4 = -1.0f;
                mUnk110 = -1.0f;
            }
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_6)) {
        mUnk118 = (mUnk118 + 1) % mUnk84;
        if (mUnk118 != member) {
            PlaySystemSe(17);
            mUnk5D4 = 1.0f;
            mUnk110 = 1.0f;
        }
    }
}

void NewCampPartsStatus::SetState(int state) {
    mUnk114 = mUnk7C;
    mUnk7C = state;
    switch (state) {
        case STATE_SKILL:
            if (mUnk114 == STATE_MEMBER) {
                mUnk5D8 = 0;
            }
            break;
        case STATE_TUTORIAL: {
            const db::TutorialInfo* info = db::GetTutorialInfo(mUnk11C[mUnk118].mSkills[mUnk5D8].mTutorial);
            if (info != 0) {
                if (info->mUnk04 != 0) {
                    if (GameTask::instance_ != 0) {
                        GameTask::instance_->fn_803766E4();
                        GameTask::instance_->fn_80376324(info->mNo);
                    }
                    SetState(STATE_SKILL);
                } else {
                    mUnk5DC = TutorialTask::SetTask(this, info->mNo, 0);
                }
            } else {
                SetState(STATE_SKILL);
            }
            break;
        }
    }
}

void NewCampPartsStatus::fn_805289AC() {
    fn_80528698();
    atn::Pad* pad = atn::Pad::instance_;
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        mUnk48->ChangePage(0);
        PlaySystemSe(8);
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        if (mUnk11C[mUnk118].mSkills.empty()) {
            PlaySystemSe(11);
        } else {
            SetState(STATE_SKILL);
            PlaySystemSe(1);
        }
    }
}

void NewCampPartsStatus::fn_80528A94() {
    atn::Pad* pad = atn::Pad::instance_;
    mUnk80 = mUnk5D8;
    mUnk84 = mUnk11C[mUnk118].mSkills.size();
    fn_80510D68(1, 3);
    mUnk5D8 = mUnk80;
    const db::TutorialInfo* info = db::GetTutorialInfo(mUnk11C[mUnk118].mSkills[mUnk5D8].mTutorial);
    if (info != 0) {
        lbl_8087F580->AddButtonHint(8, atn::constant::VEC3_ZERO, 0);
    }
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        if (info != 0) {
            SetState(STATE_TUTORIAL);
            PlaySystemSe(1);
        } else {
            PlaySystemSe(11);
        }
    }
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        SetState(STATE_MEMBER);
        PlaySystemSe(2);
    }
}

void NewCampPartsStatus::fn_80528BF4() {
    int num = mUnk11C.size();
    int previous = mUnk118 - 1;
    if (previous < 0) {
        previous = num - 1;
    }
    int next = mUnk118 + 1;
    if (next >= num) {
        next = 0;
    }
    for (int i = 0; i < (int)mUnk11C.size(); i++) {
        int index;
        if (i == mUnk118) {
            index = PART_PAGE;
        } else if (i == next) {
            index = PART_NEXT;
        } else if (i == previous) {
            index = PART_PREVIOUS;
        } else {
            mUnkD4[i].mAnime->SetVisible(0);
            mUnkD4[i].mAnimeInstance->SetVisible(0);
            continue;
        }
        LayoutPart* part = &mUnk50[index];
        atn::D2ARect rect;
        if (mUnkD4[i].mAnime->GetModel() != 0) {
            rect = mUnkD4[i].mAnime->GetModel()->GetRect("status_point");
        }
        if (mUnkD4[i].mAnimeInstance->GetModel() != 0) {
            mUnkD4[i].mAnimeInstance->GetModel()->SetVariableRect("basePos", rect);
        }
        PlaceAnime(part, mUnkD4[i].mAnime, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f),
                   "reference");
        PlaceAnime(part, mUnkD4[i].mAnimeInstance, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f),
                   "reference");
    }
}

void NewCampPartsStatus::VFunc13(int visible) {
    for (int i = 0; i < mUnk4C; i++) {
        if (mUnk50[i].mUnk3C) {
            if (mUnk50[i].GetAnime() != 0) {
                mUnk50[i].GetAnime()->SetVisible(visible);
            }
            if (mUnk50[i].GetLocator() != 0) {
                mUnk50[i].GetLocator()->mUnk88_31 = visible == 0;
            }
        }
    }
    for (unsigned int i = 0; i < MEMBER_NUM; i++) {
        int isShown = visible;
        if (i == mUnk118 && visible == 0) {
            isShown = 1;
        }
        if (i >= mUnk11C.size()) {
            isShown = 0;
        }
        mUnkD4[i].mAnime->SetVisible(isShown);
        mUnkD4[i].mAnimeInstance->SetVisible(isShown);
    }
}

void NewCampPartsStatus::VFunc14(atn::MindowsFolder* parent) {
    atn::MindowsFolder* folder = parent->AddFolder(mUnk98.c_str());
    folder->AddVector3("MoveOffset", &mMoveOffset, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddVector3("OffsetPos", &mOffsetPos, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddVector3("OffsetScl", &mOffsetScl, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddVector3("LocatorScl", &mLocatorScl, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddVector3("BasePos", &mBasePos, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
}

void NewCampPartsStatus::VFunc16() {
    float frameOn = 0.0f;
    for (int i = 0; i < mUnk4C; i++) {
        if (mUnk50[i].mAnime != 0 && mUnk50[i].mAnime->GetModel() != 0) {
            mUnk50[i].mAnime->GetModel()->GetVars().SetVariableFloat("frameOn", frameOn);
        }
    }
    for (int i = 0; i < MEMBER_NUM; i++) {
        if (mUnkD4[i].mAnime != 0 && mUnkD4[i].mAnime->GetModel() != 0) {
            mUnkD4[i].mAnime->GetModel()->GetVars().SetVariableFloat("frameOn", frameOn);
        }
    }
}
