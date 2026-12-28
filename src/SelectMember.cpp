#include "SelectMember.h"

#include <stdio.h>

#include <macros.h>

#include "CharaStatus.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "MenuSaveTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "db/CharaParam.h"
#include "db/MapLink.h"
#include "db/MapTable.h"
#include "db/MemberTable.h"

SelectMember* SelectMember::SetTask(atn::Task* parent, int arg1, bool arg2) {
    if (parent != 0) {
        return new (MEMORY_TAG_1, "", "", 0) SelectMember(parent, arg1, arg2);
    }
    return 0;
}

SelectMember::SelectMember(atn::Task* parent, int arg1, bool arg2)
    : atn::Task(parent), mUnkAC(0), mUnkB0(0), mUnkB4(arg2), mUnkB8(arg1), mUnkC4(0), mUnkC8(0) {
    mUnk48 = atn::D2A_Task::SetTask(this, "/data/d2anime/member_select_base.d2a", 0);
    mUnk48->SetTaskPause(1);
    for (int i = 0; i < 7; i++) {
        atn::D2A_TaskInstanceBase<32, 8>* task =
            atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/member_select_list.d2a");
        mUnk4C[i] = task;
        task->SetTaskPause(1);
    }
    mUnk68 = atn::D2A_Task::SetTask(this, "/data/d2anime/member_select_info.d2a", 0);
    mUnk68->SetTaskPause(1);
    mUnkA8 = 0;
    mUnkBC = 0;
}

SelectMember::~SelectMember() {}

bool SelectMember::Query() {
    if (IsChildTaskAllQueried()) {
        mUnk48->SetTaskPause(0);
        mUnk48->SetLoop(0);
        mUnk48->FreezeTask();
        mUnk48->mData.mVars.fn_801FEF40(0);

        for (int i = 0; i < 7; i++) {
            mUnk4C[i]->SetTaskPause(0);
            mUnk4C[i]->SetLoop(0);
            mUnk4C[i]->FreezeTask();
        }

        mUnk68->SetTaskPause(0);
        mUnk68->SetLoop(0);
        mUnk68->FreezeTask();

        fn_80571C68(0);
        fn_80117228(30);
        return true;
    }
    return false;
}

void SelectMember::LoopExecute() {
    switch (mUnkBC) {
        case 0:
            fn_80572294();
            fn_80571C68(2);
            break;
        case 2:
            fn_80571DBC();
            break;
        case 3:
            fn_80571FDC();
            break;
        case 4:
            fn_80572198();
            break;
        case 5:
            if (MenuSaveTask::instance_ != 0 && MenuSaveTask::instance_->mUnk13C == CampSaveLoad::STATE_CLOSE) {
                MenuSaveTask::instance_->DeleteTask();
                fn_80571C68(1);
            }
            break;
    }
}

void SelectMember::Draw() {
    mUnk48->FreezeTask();
    for (int i = 0; i < 7; i++) {
        mUnk4C[i]->FreezeTask();
    }
    mUnk68->FreezeTask();

    switch (mUnkBC) {
        case 0:
            fn_80572454();
            break;
        case 2: {
            fn_80572454();
            char name[0x40];
            if (mUnkAC >= (int)mUnk6C.size()) {
                sprintf(name, "end_cursor");
            } else {
                sprintf(name, "cursur_point%d", mUnkAC);
            }
            atn::D2ARect rect = mUnk48->GetRect(name);
            lbl_8087F580->fn_804A53D4(0, 0, &rect, 0);
            break;
        }
        case 3: {
            fn_80572454();
            mUnk68->MeltTask();
            char name[0x40];
            sprintf(name, "cursor_point%d", mUnkC4 + 1);
            atn::D2ARect rect = mUnk68->GetRect(name);
            lbl_8087F580->fn_804A53D4(0, 0, &rect, 0);
            break;
        }
        case 4: {
            fn_80572454();
            mUnk68->MeltTask();
            char name[0x40];
            sprintf(name, "cursor_point%d", mUnkC4 + 1);
            atn::D2ARect rect = mUnk68->GetRect(name);
            lbl_8087F580->fn_804A53D4(0, 0, &rect, 0);
            break;
        }
    }
}

void SelectMember::fn_80571C68(int state) {
    mUnkC0 = mUnkBC;
    mUnkBC = state;
    switch (state) {
        case 3:
            mUnkC4 = 0;
            if (mUnkB8 == 0x13A) {
                mUnk68->GetVars().SetVariableString("check_msg", fn_80116FC0(0, 9000152));
            } else {
                mUnk68->GetVars().SetVariableString("check_msg", lbl_8087F1E4->GetText(440));
            }
            break;
        case 4:
            mUnkC4 = 0;
            mUnk68->GetVars().SetVariableString("check_msg", lbl_8087F1E4->GetText(441));
            break;
        case 5:
            MenuSaveTask::SetTask(this);
            if (MenuSaveTask::instance_ != 0) {
                MenuSaveTask::instance_->mUnk4B0 = 1;
            }
            break;
    }
}

void SelectMember::fn_80571DBC() {
    atn::Pad* pad = atn::Pad::instance_;
    fn_804A436C(&mUnkAC, mUnk6C.size() + 1, mUnk6C.size() + 1, 1, 3);
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80571C68(1);
        fn_80117228(2);
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        int count = 0;
        for (unsigned int i = 0; i < mUnk6C.size(); i++) {
            if (mUnk6C[i].mUnk04) {
                count++;
            }
        }
        if (mUnkAC >= (int)mUnk6C.size()) {
            if (mUnkA8 <= count || (int)mUnk6C.size() <= count) {
                fn_80571C68(3);
                fn_80117228(1);
                mUnk68->SetTimerStep(1.0f);
            } else {
                fn_80117228(11);
            }
        } else {
            if (mUnk6C[mUnkAC].mUnk05) {
                fn_80117228(11);
            } else if (!mUnk6C[mUnkAC].mUnk04) {
                if (mUnkA8 <= count || (int)mUnk6C.size() <= count) {
                    fn_80117228(11);
                } else {
                    mUnk6C[mUnkAC].mUnk04 = 1;
                    fn_80117228(1);
                    if (mUnkA8 <= count + 1 || (int)mUnk6C.size() <= count + 1) {
                        mUnkAC = mUnk6C.size();
                        mUnkC4 = mUnk6C.size();
                    }
                }
            } else {
                mUnk6C[mUnkAC].mUnk04 = 0;
                fn_80117228(1);
            }
        }
    }
}

void SelectMember::fn_80571FDC() {
    atn::Pad* pad = atn::Pad::instance_;
    fn_804A436C(&mUnkC4, 2, 2, 1, 3);
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80571C68(2);
        fn_80117228(2);
        mUnk48->SetTimerStep(1.0f);
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        if (mUnkC4 == 0) {
            unsigned int i = 0;
            int front = 0;
            int back = 6;
            for (; i < 7; i++) {
                bool selected = false;
                for (unsigned int j = 0; j < mUnk6C.size(); j++) {
                    if (mUnk6C[j].mUnk00 == i && mUnk6C[j].mUnk04) {
                        selected = true;
                        break;
                    }
                }
                if (selected) {
                    Inventory::instance_->mUnk64A0[front] = i;
                    front++;
                } else {
                    Inventory::instance_->mUnk64A0[back] = i;
                    back--;
                }
            }
            mUnkB0 = 1;
            if (mUnkB4) {
                fn_80571C68(4);
            } else {
                fn_80571C68(1);
            }
            fn_80117228(1);
        } else {
            fn_80571C68(2);
            fn_80117228(2);
            mUnk48->SetTimerStep(1.0f);
        }
    }
}

void SelectMember::fn_80572198() {
    atn::Pad* pad = atn::Pad::instance_;
    fn_804A436C(&mUnkC4, 2, 2, 1, 3);
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80571C68(1);
        fn_80117228(2);
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        if (mUnkC4 == 0) {
            fn_80571C68(5);
            fn_80117228(1);
        } else {
            fn_80571C68(1);
            fn_80117228(2);
        }
    }
}

void SelectMember::fn_80572294() {
    mUnk6C.clear();
    mUnkA8 = 1;

    int sceneNo = 0;
    int flag = 0;
    if (GameTask::instance_ != 0) {
        sceneNo = GameTask::instance_->mSceneNo;
        flag = GameTask::instance_->GetGlobalFlag(99);
    }

    db::MemberTable* member = db::GetMember(sceneNo);
    if (member != 0) {
        mUnk6C.push_back(Unk70(0, true, true));
        for (int i = 1; i < db::NUM_MEMBERS; i++) {
            if (member->mMembers[i] != 0) {
                mUnk6C.push_back(Unk70(i, false, false));
            }
        }
    }

    const db::MapLinkJump* jump = fn_80216544(mUnkB8, sceneNo, flag);
    if (jump != 0) {
        const MapIdTable* table = db::GetMapIdTableFromId(jump->mMapType, jump->mMapNo, jump->mSubNo);
        if (table != 0) {
            mUnkA8 = table->mUnk54;
        }
    }
}

void SelectMember::fn_80572454() {
    mUnk48->MeltTask();

    int count = 0;
    for (unsigned int i = 0; i < mUnk6C.size(); i++) {
        if (mUnk6C[i].mUnk04) {
            count++;
        }
    }

    mUnk48->fn_801F4CB4("memberNum(1)", count, 0);
    mUnk48->fn_801F4CB4("memberMax(1)", mUnkA8, 0);
    if (count >= mUnkA8) {
        mUnk48->SetVColorRGB("memberNumCol", 20.0f, 100.0f, 200.0f);
        mUnk48->SetTimer(10.0f);
    } else {
        mUnk48->SetVColorRGB("memberNumCol", 255.0f, 255.0f, 255.0f);
        mUnk48->SetTimer(9.0f);
    }

    atn::D2ARect rect;
    for (int i = 0; i < 7; i++) {
        if (i < (int)mUnk6C.size()) {
            char name[0x40];
            sprintf(name, "member%02d", i);
            rect = mUnk48->GetRect(name);
            mUnk4C[i]->SetVariableRect("base_pos", rect);

            const Unk70& member = mUnk6C[i];
            const CharaIdTable* table = db::GetCharaIdTableFromCharaId(db::GetCharaIdFromPlayerType(member.mUnk00));
            mUnk4C[i]->MeltTask();
            mUnk4C[i]->SetVariableString("name(1)", table->mShortName);

            PlayerTask* player = PlayerManager::instance_->fn_8054A340(member.mUnk00);
            CharaStatus* status = player != 0 ? &player->mStatus : &Inventory::instance_->mStatus[member.mUnk00];

            CharaParamBase param = status->fn_80134800(member.mUnk00, 0, 0, 0, 0, 0, 0);
            mUnk4C[i]->SetVariableNumber("nowLv", param.mUnk78, 0);

            float expRate =
                status->mGrowth.mUnk04 / MAX(1.0f, (float)(status->mGrowth.mUnk04 + status->fn_8012B028()));
            if (param.mUnk78 >= 99) {
                expRate = 0.0f;
            }
            mUnk4C[i]->SetVariableFloat("expRate", expRate);

            if (member.mUnk04) {
                mUnk4C[i]->SetStep(2.0f);
            } else {
                mUnk4C[i]->SetStep(-2.0f);
            }
        }
    }
}
