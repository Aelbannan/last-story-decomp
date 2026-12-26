#include "MP/D2AMpMenuResult.h"

#include <stdio.h>
#include <wchar.h>

#include "CharaTask.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "Inventory.h"
#include "MP/D2AMpMenu.h"
#include "MP/D2AMpMenuCockpit.h"
#include "MP/D2AMpMenuRankMark.h"
#include "MP/Manager2.h"
#include "MP/Text.h"
#include "MemoryTag.h"
#include "atn/Crc.h"
#include "atn/D2ARect.h"
#include "atn/DrawHelper.h"
#include "atn/Font.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"
#include "db/Item.h"

extern MP::D2AMpMenuCockpit* lbl_8087F5A8;

extern "C" {
void fn_804B50C0(MP::D2AMpMenuCockpit* menu, int state);
}

namespace MP {

static const unsigned int sCustomDataCrc = atn::crc32("CustomData");

D2AMpMenuResult* D2AMpMenuResult::fn_804C566C(atn::Task* parent) {
    if (lbl_8087F5E4 == 0) {
        lbl_8087F5E4 = new (MEMORY_TAG_1, "", "", 0) D2AMpMenuResult(parent);
    }
    return lbl_8087F5E4;
}

D2AMpMenuResult::D2AMpMenuResult(atn::Task* parent)
    : atn::Task(parent),
      mState(STATE_NONE),
      mPrevState(STATE_NONE),
      mUnkEC(0),
      mResult(0),
      mSkip(0),
      mHideHelp(false),
      mPosing(0),
      mTimeUpTime(0) {
    mRaidBase = atn::D2A_Task::SetTask(this, "/data/d2anime/online_raid_result_base.d2a", 0);
    mLayouts.push_back(mRaidBase);
    mFriendBase = atn::D2A_Task::SetTask(this, "/data/d2anime/online_friend_result_base.d2a", 0);
    mLayouts.push_back(mFriendBase);
    mRankBase = atn::D2A_Task::SetTask(this, "/data/d2anime/online_battlerank_base.d2a", 0);
    mLayouts.push_back(mRankBase);
    mItemBase = atn::D2A_Task::SetTask(this, "/data/d2anime/online_battlerank2_base.d2a", 0);
    mLayouts.push_back(mItemBase);
    mConnect = atn::D2A_Task::SetTask(this, "/data/d2anime/online_connect_base.d2a", 0);
    mLayouts.push_back(mConnect);
    mTimeUp = atn::D2A_Task::SetTask(this, "/data/d2anime/arena_timeup_xx.d2a", 0);
    mLayouts.push_back(mTimeUp);
    mArena[0] = atn::D2A_Task::SetTask(this, "/data/d2anime/arena_win_xx.d2a", 0);
    mLayouts.push_back(mArena[0]);
    mArena[1] = atn::D2A_Task::SetTask(this, "/data/d2anime/arena_lose_xx.d2a", 0);
    mLayouts.push_back(mArena[1]);
    mArena[2] = atn::D2A_Task::SetTask(this, "/data/d2anime/arena_draw_xx.d2a", 0);
    mLayouts.push_back(mArena[2]);
    mArena[3] = atn::D2A_Task::SetTask(this, "/data/d2anime/arena_clear_xx.d2a", 0);
    mLayouts.push_back(mArena[3]);
    mArena[4] = atn::D2A_Task::SetTask(this, "/data/d2anime/arena_failed_xx.d2a", 0);
    mLayouts.push_back(mArena[4]);
    mHelp = atn::D2A_Task::SetTask(this, "/data/d2anime/online_info_check.d2a", 0);
    mLayouts.push_back(mHelp);
    mItemMark = atn::D2A_Task::SetTask(this, "/data/d2anime/online_item_mark.d2a", 0);
    mLayouts.push_back(mItemMark);
    mRankUp = atn::D2A_Task::SetTask(this, "/data/d2anime/online_rankup_info.d2a", 0);
    mLayouts.push_back(mRankUp);
    for (unsigned int i = 0; i < PLAYER_NUM; i++) {
        mPlayers[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/online_result.d2a", 0);
        mLayouts.push_back(mPlayers[i]);
        mPoints[i] = 0;
        mGauges[i] = 1.0f;
    }
    for (int i = 0; i < ROW_NUM; i++) {
        mRankList[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/online_battlerank_list.d2a", 0);
        mLayouts.push_back(mRankList[i]);
        mItemList[i] = atn::D2A_Task::SetTask(this, "/data/d2anime/online_battlerank2_list.d2a", 0);
        mLayouts.push_back(mItemList[i]);
    }
    mLayouts.SetTaskPause(1);
    lbl_8087F5A0->fn_804B4770(-1);
}

D2AMpMenuResult::~D2AMpMenuResult() {
    lbl_8087F5A0->fn_804B4770(-1);
    mLayouts.clear();
    if (lbl_8087F5E4 != 0) {
        lbl_8087F5E4 = 0;
    }
}

bool D2AMpMenuResult::Query() {
    if (IsChildTaskAllQueried()) {
        mHelp->GetVars().SetVariableString("desc0", L"");
        mHelp->GetVars().SetVariableString("string0001(1)", L"");
        return true;
    }
    return false;
}

void D2AMpMenuResult::fn_804C5E1C() {
    mLayouts.SetTaskPause(0);
    fn_804C5E9C(STATE_TIMEUP);
    SetTaskPause(0);
}

void D2AMpMenuResult::fn_804C5E9C(int state) {
    if (mState != state && state >= 0) {
        lbl_8087F610->fn_804EB874();
        mUnkEC = 0;
        mPrevState = mState;
        mState = state;
        fn_804C66D0();
        switch (mState) {
        case STATE_TIMEUP:
            mTimeUpTime = 210;
            if (lbl_8087F610->mUnk534 != 0) {
                atn::D2A_Task::Play(mTimeUp, 1.0f, 0);
            } else {
                mTimeUpTime >>= 1;
            }
            break;
        case STATE_ARENA:
            mResult = lbl_8087F610->mResult.mUnk04;
            atn::D2A_Task::Play(mArena[mResult], 1.0f, 0);
            if (mResult == 0 || mResult == 1 || mResult == 3) {
                if (GameTask::instance_ != 0 && lbl_8087F610->fn_804EB874() != 0 &&
                    lbl_8087F610->fn_804EB874()->mChara != 0) {
                    CharaTask* chara = lbl_8087F610->fn_804EB874()->mChara;
                    chara->fn_804D63AC(1);
                    chara->SetTaskPause(1);
                    GameTask::instance_->fn_803729B4(chara);
                    mPosing = 1;
                }
            }
            fn_804B50C0(lbl_8087F5A8, 3);
            break;
        case STATE_RAID:
        case STATE_RANK_TEAM:
        case STATE_RANK_PLAYER:
            Slot5();
            lbl_8087F5A0->fn_804B4678(0, 1.0f, 0);
            lbl_8087F5A0->fn_804B4700(0);
            if (lbl_8087F610->mMode540 != GAME_MODE_RAID) {
                atn::D2A_Task::Play(mRankBase, 1.0f, 0);
                fn_804C7D7C();
                mHelp->GetVars().SetVariableString("string0003(1)", lbl_8087F86C->GetText(299));
            } else {
                atn::D2A_Task::Play(mRaidBase, 1.0f, 0);
            }
            for (int i = 0; i < PLAYER_NUM; i++) {
                atn::D2A_Task::Play(mPlayers[i], 1.0f, 0);
                mShown[i] = 0;
            }
            atn::D2A_Task::Play(mHelp, 1.0f, 0);
            atn::SE::Play("SE_UI001_010", 1.0f, 0, -1);
            fn_804C76EC();
            fn_804C7408();
            break;
        case STATE_ITEM:
            fn_804C822C();
            atn::D2A_Task::Play(mItemBase, 1.0f, 0);
            atn::D2A_Task::Play(mItemMark, 1.0f, 0);
            mHelp->GetVars().SetVariableString("string0003(1)", lbl_8087F86C->GetText(300));
            if (lbl_8087F610->mResult.mUnk9674 > 0) {
                atn::SE::Play("SE_UI001_011", 1.0f, 0, -1);
                lbl_8087F610->fn_804DA3F8();
            } else {
                atn::SE::Play("SE_UI001_010", 1.0f, 0, -1);
            }
            break;
        case STATE_RANKUP:
            atn::D2A_Task::Play(mRankUp, 1.0f, 0);
            lbl_8087F5A0->fn_804B4700(0);
            atn::SE::Play("SE_UI001_017", 1.0f, 0, -1);
            mRankUpTime = 150;
            break;
        case STATE_CONNECT:
            atn::D2A_Task::Play(mConnect, 1.0f, 1);
            mConnect->GetVars().SetVariableString("cmd01", lbl_8087F86C->GetText(253));
            mConnect->GetVars().SetVariableString("string0003(1)", lbl_8087F86C->GetText(253));
            fn_80117228(10);
            break;
        case STATE_CONNECT_END:
            atn::D2A_Task::Play(mConnect, 0.0f, 0);
            atn::D2A_Task::Play(mHelp, 1.0f, 0);
            mConnect->SetTimer(30.0f);
            mConnect->GetVars().SetVariableString("cmd01", lbl_8087F86C->GetText(254));
            mConnect->GetVars().SetVariableString("string0003(1)", lbl_8087F86C->GetText(254));
            fn_80117228(12);
            break;
        case STATE_FADE:
            Slot6();
            atn::D2A_Task::Play(mRaidBase, -1.0f, 0);
            if (lbl_8087F610->mMode540 != GAME_MODE_RAID) {
                atn::D2A_Task::Play(mRankBase, -1.0f, 0);
                atn::D2A_Task::Play(mItemBase, -1.0f, 0);
                atn::D2A_Task::Play(mItemMark, -1.0f, 0);
                for (int i = 0; i < ROW_NUM; i++) {
                    atn::D2A_Task::Play(mRankList[i], -1.0f, 0);
                    atn::D2A_Task::Play(mItemList[i], -1.0f, 0);
                }
            }
            for (int i = 0; i < PLAYER_NUM; i++) {
                atn::D2A_Task::Play(mPlayers[i], -1.0f, 0);
            }
            break;
        }
    }
}

void D2AMpMenuResult::Slot5() {
}

void D2AMpMenuResult::Slot6() {
}

void D2AMpMenuResult::fn_804C66D0() {
    switch (mPrevState) {
    case STATE_TIMEUP:
        atn::D2A_Task::Stop(mTimeUp);
        break;
    case STATE_RAID:
    case STATE_ITEM:
        for (int i = 0; i < PLAYER_NUM; i++) {
            atn::D2A_Task::Stop(mPlayers[i]);
        }
        lbl_8087F5A0->fn_804B4770(-1);
        break;
    case STATE_RANK_TEAM:
    case STATE_RANK_PLAYER:
        atn::D2A_Task::Stop(mRankBase);
        for (int i = 0; i < ROW_NUM; i++) {
            atn::D2A_Task::Stop(mRankList[i]);
        }
        lbl_8087F5A0->fn_804B4770(-1);
        break;
    case STATE_RANKUP:
        lbl_8087F5A0->fn_804B4770(-1);
        // fall through
    case STATE_CONNECT_END:
        atn::D2A_Task::Play(mHelp, -1.0f, 0);
        break;
    }
}

void D2AMpMenuResult::fn_804C6888(int seconds) {
    mRaidBase->GetVars().SetVariableString("string0002(1)(1)", L"");
}

void D2AMpMenuResult::UpdateRankPlayer() {
    char name[64] = {0};
    atn::D2ARect rect;
    fn_804C7408();
    for (int i = 0; i < ROW_NUM; i++) {
        sprintf(name, "ranking_list%02d", i + 1);
        rect = mRankBase->GetRect(name);
        mRankList[i]->fn_801F4728("pos0030(1)(1)(1)", rect);
    }
}

// The same lines are used for the teams.
void D2AMpMenuResult::UpdateRankTeam() {
    UpdateRankPlayer();
}

void D2AMpMenuResult::UpdateItem() {
    char name[64] = {0};
    atn::D2ARect rect;
    fn_804C7408();
    for (int i = 0; i < ROW_NUM; i++) {
        sprintf(name, "ranking_list%02d", i + 1);
        rect = mItemBase->GetRect(name);
        mItemList[i]->fn_801F4728("pos0030(1)(1)(1)", rect);
    }
    rect = mItemBase->GetRect("item_null");
    mItemMark->fn_801F4728("pos0026(1)", rect);
}

void D2AMpMenuResult::LoopExecute() {
    if (mPosing != 0 && GameTask::instance_ != 0 && GameTask::instance_->GetUnk54E4() != 10) {
        CharaTask* chara = lbl_8087F610->fn_804EB874()->mChara;
        chara->fn_804D63AC(0);
        chara->SetTaskPause(0);
        mPosing = 0;
    }
    if (mSkip != 0) {
        mSkip = 0;
        return;
    }
    switch (mState) {
    case STATE_TIMEUP:
        mTimeUpTime--;
        if (mTimeUpTime <= 0) {
            fn_804C5E9C(STATE_ARENA);
        }
        break;
    case STATE_ARENA:
        if (mArena[mResult]->IsFinished() && mPosing == 0) {
            if (lbl_8087F610->mMode540 == GAME_MODE_RAID) {
                fn_804C5E9C(STATE_ITEM);
                atn::D2A_Task::Play(mHelp, 1.0f, 0);
            } else if (lbl_8087F610->mMode540 == GAME_MODE_TEAM) {
                fn_804C5E9C(STATE_RANK_TEAM);
            } else if (lbl_8087F610->mMode540 == GAME_MODE_PLAYER) {
                fn_804C5E9C(STATE_RANK_PLAYER);
            }
        }
        break;
    case STATE_RAID:
        fn_804C7408();
        break;
    case STATE_RANK_TEAM:
        UpdateRankTeam();
        break;
    case STATE_RANK_PLAYER:
        UpdateRankPlayer();
        break;
    case STATE_ITEM:
        UpdateItem();
        break;
    case STATE_RANKUP:
        mRankUpTime--;
        fn_804C7408();
        break;
    case STATE_CONNECT_END:
        fn_804C5E9C(STATE_FADE);
        lbl_8087F59C->SetUnk299C2(14);
        break;
    case STATE_FADE:
        if (mHelp->GetTimer() == 0.0f && lbl_8087F59C->IsFadeEnd()) {
            fn_804C5E9C(STATE_END);
        }
        break;
    }
}

void D2AMpMenuResult::Draw() {
    mLayouts.SetFlag4();
    switch (mState) {
    case STATE_TIMEUP:
        if (lbl_8087F610->mUnk534 != 0) {
            mTimeUp->ClearFlag4();
        }
        break;
    case STATE_ARENA:
    case STATE_3:
        mArena[mResult]->ClearFlag4();
        break;
    case STATE_RAID:
        mPlayers[0]->ClearFlag4();
        lbl_8087F5A0->fn_804B4700(0);
        if (!mHideHelp) {
            mHelp->ClearFlag4();
        }
        mRaidBase->ClearFlag4();
        break;
    case STATE_RANK_TEAM: {
        mPlayers[0]->ClearFlag4();
        lbl_8087F5A0->fn_804B4700(0);
        if (!mHideHelp) {
            mHelp->ClearFlag4();
        }
        mRankBase->ClearFlag4();
        for (int i = 0; i < ROW_NUM; i++) {
            mRankList[i]->ClearFlag4();
        }
        mRankBase->GetVars().SetVariableString("string0028(1)", L"");
        PlayerInfo* player = lbl_8087F610->fn_804EB874();
        const wchar_t* result;
        if (mResult == 0) {
            result = lbl_8087F86C->GetText(306);
        } else if (mResult == 1) {
            result = lbl_8087F86C->GetText(307);
        } else {
            result = lbl_8087F86C->GetText(308);
        }
        int team = 302;
        if (player->mTeam == 2) {
            team = 301;
        }
        wchar_t text[256];
        atn::swprintf(text, L"%s %s\0", lbl_8087F86C->GetText(team), result);
        float size, y, x;
        x = 319.0f;
        y = 42.0f;
        size = 24.0f;
        float width = atn::Font::instance_->GetFontSizeUnicode(size, text, true, 5, 0.0f);
        atn::DrawHelper::instance_->DrawFontU(x + 1.0f - width * 0.5f, y, -10.0f, 24.0f, 24.0f, text, 0xFF000000, true, 5,
                                              0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
        width = atn::Font::instance_->GetFontSizeUnicode(size, text, true, 4, 0.0f);
        atn::DrawHelper::instance_->DrawFontU(x - width * 0.5f, y, -10.0f, 24.0f, 24.0f, text, 0xFFFFFFFF, true, 4, 0.0f,
                                              false, 0, 0.0f, 0.0f, 0xFF000000);
        break;
    }
    case STATE_RANK_PLAYER:
        mPlayers[0]->ClearFlag4();
        lbl_8087F5A0->fn_804B4700(0);
        if (!mHideHelp) {
            mHelp->ClearFlag4();
        }
        mRankBase->ClearFlag4();
        for (int i = 0; i < ROW_NUM; i++) {
            mRankList[i]->ClearFlag4();
        }
        break;
    case STATE_ITEM:
        if (!mHideHelp) {
            mHelp->ClearFlag4();
        }
        mItemBase->ClearFlag4();
        mItemMark->ClearFlag4();
        for (int i = 0; i < ROW_NUM; i++) {
            mItemList[i]->ClearFlag4();
        }
        break;
    case STATE_RANKUP:
        mRankUp->ClearFlag4();
        break;
    case STATE_CONNECT:
        mConnect->ClearFlag4();
        break;
    case STATE_CONNECT_END:
        mConnect->ClearFlag4();
        mHelp->ClearFlag4();
        break;
    case STATE_FADE:
        Slot6();
        mConnect->ClearFlag4();
        mHelp->ClearFlag4();
        break;
    }
}

void D2AMpMenuResult::fn_804C7408() {
    atn::D2ARect rect;
    if (mState == STATE_RANKUP) {
        rect = mRankUp->GetRect("rank_null");
        rect.mField10 = -20.0f;
        lbl_8087F5A0->fn_804B49C0(rect, 0);
        lbl_8087F5A0->fn_804B49E0(lbl_8087F610->mResult.mUnk9680, 0);
        return;
    }
    if (lbl_8087F610->mMode540 != GAME_MODE_RAID) {
        rect = mRankBase->GetRect("profile_null(1)(1)");
    } else {
        rect = mRaidBase->GetRect("profile_null01");
    }
    mPlayers[0]->fn_801F4728("pos0001(1)(1)(1)", rect);
    rect = mPlayers[0]->GetRect("rank_null");
    rect.mField10 = -1.0f;
    lbl_8087F5A0->fn_804B49C0(rect, 0);
    lbl_8087F5A0->fn_804B49E0(mPoints[0], 0);
    rect = mPlayers[0]->GetRect("lv_b10(1)");
    if (rect.mField0C != 0.0f) {
        rect.mField08 *= mGauges[0];
        mPlayers[0]->GetVars().SetVariablePos("hp_pos(1)", rect.mField08, 2);
        mGauges[0] = 1.0f;
    }
}

void D2AMpMenuResult::fn_804C76EC() {
    unsigned int count = 0;
    char name[64] = {0};
    wchar_t text[256] = {0};
    atn::D2ARect rect;
    PlayerInfo* own = lbl_8087F610->fn_804EB874();
    MatchResult* result = lbl_8087F610->GetResult();
    atn::static_vector<PlayerInfo, PLAYER_MAX>& players = result->mPlayers;
    for (int i = 0; i < (int)players.size(); i++) {
        if (own->mId == players[i].mId && own->mTeam == players[i].mTeam && players[i].mValid == 1) {
            int id1 = lbl_8087F610->fn_804DD284(1);
            int id2 = lbl_8087F610->fn_804DD284(2);
            if (id1 != players[i].mSetting.mChara && id2 != players[i].mSetting.mChara) {
                const atn::net::Manager::Player& console = lbl_8087F610->mUnk354[players[i].mId];
                const CharaIdTable* chara = db::GetCharaIdTableFromCharaId(players[i].mSetting.mChara + 700000);
                const PlayerInfo* player = &players[i];
                int gain = lbl_8087F610->fn_804E4D74(player);
                int exp;
                if (player->mUnk0D0_40000000) {
                    exp = result->mUnk9680;
                } else {
                    exp = console.mUnk30 + gain;
                }
                int max = lbl_8087F610->mRankMarkTable.fn_80507768(exp);
                if (exp > max) {
                    int over = exp - max;
                    exp = max;
                    gain -= over;
                }
                if (lbl_8087F610->fn_804EB404(player->mChara)) {
                    exp = 0;
                    gain = 0;
                }
                mShown[count] = 1;
                mPlayers[count]->GetVars().SetVariableString(
                    "string0027(2)", !lbl_8087F610->fn_804EB484(player) ? console.mName : lbl_8087F86C->GetText(304));
                mPlayers[count]->GetVars().SetVariableString(
                    "string0001(1)(1)",
                    !lbl_8087F610->fn_804EB484(player) ? lbl_8087F610->fn_804FA890(exp - gain) : L"");
                if (chara != 0) {
                    mPlayers[count]->GetVars().SetVariableString("string0007(1)(1)", chara->mName);
                } else {
                    mPlayers[count]->GetVars().SetVariableString("string0007(1)(1)", L"");
                }
                mPlayers[count]->fn_801F4CB4("string0017(1)", players[i].mUnkE0, 0);
                mPlayers[count]->fn_801F4CB4("string0018(1)", players[i].mUnkE4, 0);
                atn::swprintf(text, L"%d\0", exp);
                mPlayers[count]->GetVars().SetVariableString("string0020(1)",
                                                             !lbl_8087F610->fn_804EB484(player) ? text : L"");
                int before = exp - gain;
                lbl_8087F5A0->fn_804B47E0(before, count);
                mPoints[count] = before;
                if (lbl_8087F610->GetTitleRange(before) > 0) {
                    int next = lbl_8087F610->mRankMarkTable.fn_805075C8(before)->mPoint;
                    int range = lbl_8087F610->GetTitleRange(before);
                    int rest = next - exp;
                    mGauges[count] = MIN(MAX(1.0f - (float)rest / (float)range, 0.0f), 1.0f);
                }
                count++;
                if (count >= PLAYER_NUM) {
                    break;
                }
            }
        }
    }
    mHelp->GetVars().SetVariableString("string0001(1)", L"");
}

void D2AMpMenuResult::fn_804C7C34(int exp, int, int) {
    char name[64] = {0};
    wchar_t text[256] = {0};
    lbl_8087F5A0->fn_804B47E0(exp, 0);
    atn::swprintf(text, lbl_8087F1E4->GetText(445), Manager2::Instance()->fn_804FA890(exp));
    mRankUp->GetVars().SetVariableString("check_msg", text);
    mRankUp->GetVars().SetVariableString("string0002(1)", lbl_8087F86C->GetText(303));
}

void D2AMpMenuResult::fn_804C7D7C() {
    char name[64] = {0};
    wchar_t text[256];
    atn::D2ARect rect;
    MatchResult* result = lbl_8087F610->GetResult();
    atn::static_vector<PlayerInfo, PLAYER_MAX>& players = result->mPlayers;
    for (int i = 0; i < ROW_NUM; i++) {
        atn::D2A_Task::Stop(mRankList[i]);
    }
    for (int i = 0; i < (int)players.size(); i++) {
        if (players[i].mValid == 1) {
            const PlayerInfo* player = &players[i];
            const atn::net::Manager::Player& console = lbl_8087F610->mUnk354[player->mId];
            int gain = lbl_8087F610->fn_804E4D74(player);
            int exp;
            if (player->mUnk0D0_40000000) {
                exp = result->mUnk9680;
            } else {
                exp = console.mUnk30 + gain;
            }
            int max = lbl_8087F610->mRankMarkTable.fn_80507768(exp);
            if (exp > max) {
                int over = exp - max;
                exp = max;
                gain -= over;
            }
            if (lbl_8087F610->fn_804EB404(player->mChara)) {
                exp = 0;
                gain = 0;
            }
            if (player != 0) {
                int place = lbl_8087F610->fn_804E4B48(player);
                if (lbl_8087F610->mMode540 == GAME_MODE_RAID || lbl_8087F610->fn_804E4C38() == 0) {
                    mRankList[i]->GetVars().SetVariableString("string0006(1)", L"");
                } else {
                    mRankList[i]->fn_801F4CB4("string0006(1)", place + 1, 0);
                }
                mRankList[i]->GetVars().SetVariableString(
                    "string0028(1)(1)", !lbl_8087F610->fn_804EB484(player) ? console.mName : lbl_8087F86C->GetText(304));
                mRankList[i]->GetVars().SetVariableString(
                    "string0029(1)",
                    !lbl_8087F610->fn_804EB484(player) ? lbl_8087F610->fn_804FA890(exp - gain) : L"");
                int score = players[i].mScore.mScore;
                if (score < 0) {
                    atn::swprintf(text, L"−%d", -score);
                    mRankList[i]->GetVars().SetVariableString("string0027(1)", text);
                } else {
                    mRankList[i]->fn_801F4CB4("string0027(1)", score, 0);
                }
                atn::D2A_Task::Play(mRankList[i], 0.0f, 0);
                if (player->mUnk0D0_40000000 == 1) {
                    mRankList[i]->SetTimer(12.0f);
                } else {
                    mRankList[i]->SetTimer(11.0f);
                }
                sprintf(name, "ranking_list%02d", i + 1);
                rect = mRankBase->GetRect(name);
                mRankList[i]->fn_801F4728("pos0030(1)(1)(1)", rect);
            }
        } else {
            mRankList[i]->GetVars().SetVariableString("string0006(1)", L"");
            mRankList[i]->GetVars().SetVariableString("string0028(1)", L"");
            mRankList[i]->GetVars().SetVariableString("string0029(1)", L"");
            mRankList[i]->GetVars().SetVariableString("string0027(1)", L"");
        }
    }
}

bool D2AMpMenuResult::fn_804C8204() const {
    return mPosing == 0 && mTimeUpTime == 0;
}

void D2AMpMenuResult::fn_804C822C() {
    char name[64] = {0};
    wchar_t text[256] = {0};
    atn::D2ARect rect;
    MatchResult* result = lbl_8087F610->GetResult();
    atn::static_vector<PlayerInfo, PLAYER_MAX>& players = result->mPlayers;
    int i;
    for (i = 0; i < ROW_NUM; i++) {
        atn::D2A_Task::Stop(mItemList[i]);
    }
    rect = mItemBase->GetRect("item_null");
    mItemMark->fn_801F4728("pos0026(1)", rect);
    mItemMark->GetVars().SetVariableString("string0013(1)", lbl_8087F86C->GetText(309));
    for (i = 0; i < (int)players.size(); i++) {
        if (players[i].mValid == 1) {
            const PlayerInfo* player = &players[i];
            const atn::net::Manager::Player& console = lbl_8087F610->mUnk354[players[i].mId];
            if (player != 0) {
                int itemId = result->mUnk9694[player->mId];
                if (players[i].mUnk0D0_40000000 == 1) {
                    itemId = result->mUnk9674;
                }
                int place = lbl_8087F610->fn_804E4B48(player);
                if (lbl_8087F610->mMode540 == GAME_MODE_RAID || lbl_8087F610->fn_804E4C38() == 0) {
                    mItemList[i]->GetVars().SetVariableString("string0006(1)", L"");
                } else {
                    mItemList[i]->fn_801F4CB4("string0006(1)", place + 1, 0);
                }
                mItemList[i]->GetVars().SetVariableString(
                    "string0028(1)(1)", !lbl_8087F610->fn_804EB484(player) ? console.mName : lbl_8087F86C->GetText(304));
                mItemList[i]->SetVString("string0029(1)", "");
                if (!lbl_8087F610->fn_804EB484(player) && itemId > 0) {
                    const db::Item* item = db::GetItem(itemId);
                    int cell = Inventory::instance_->fn_80444BE8(item);
                    if (item != 0) {
                        atn::swprintf(text, L"%s", item->mName);
                        mItemList[i]->GetVars().SetVariableString("string0029(1)", text);
                        if (player->mUnk0D0_40000000 == 1) {
                            mItemMark->GetVars().SetVariableString("string0013(1)", text);
                            mItemMark->SetVariableUv("uv0021(1)(1)(1)", Inventory::instance_->fn_80444C50(cell));
                            mItemMark->SetVariableUv("uv0001(1)(1)", Inventory::instance_->fn_80444C50(cell));
                        }
                    }
                }
                atn::D2A_Task::Play(mItemList[i], 0.0f, 0);
                if (player->mUnk0D0_40000000 == 1) {
                    mItemList[i]->SetTimer(12.0f);
                } else {
                    mItemList[i]->SetTimer(11.0f);
                }
                sprintf(name, "ranking_list%02d", i + 1);
                rect = mItemBase->GetRect(name);
                mItemList[i]->fn_801F4728("pos0030(1)(1)(1)", rect);
            }
        } else {
            mItemList[i]->GetVars().SetVariableString("string0006(1)", L"");
            mItemList[i]->GetVars().SetVariableString("string0028(1)(1)", L"");
            mItemList[i]->GetVars().SetVariableString("string0029(1)", L"");
        }
    }
}

void D2AMpMenuResult::fn_804C8740() {
    lbl_8087F5E4->DeleteTask();
}

}  // namespace MP

MP::D2AMpMenuResult* lbl_8087F5E4;
