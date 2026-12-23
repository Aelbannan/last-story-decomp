#include "MP/D2AMpMenuLobby.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "Config.h"
#include "GameTextList.h"
#include "MP/D2ACommonDialog.h"
#include "MP/D2AMpMenu.h"
#include "MP/D2AMpMenuMessageList.h"
#include "MP/D2AMpMenuSetRule.h"
#include "MP/Manager2.h"
#include "MP/ManagerMP.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "atn/Color.h"
#include "atn/Crc.h"
#include "atn/D2ARect.h"
#include "atn/DrawHelper.h"
#include "atn/Font.h"
#include "atn/Pad.h"
#include "atn/SE.h"
#include "atn/StringUtil.h"
#include "db/CharaParam.h"

// Functions that are not decompiled yet, called through their current symbols.
extern "C" {
int fn_806B3CC0();  // 1 once the connection is ready

// MenuCommonTask
void fn_804A436C(int* cursor, int count, int rows, int, int);

// MP::D2ACommonDialog
int fn_804AC734(MP::D2ACommonDialog* dialog);
int fn_804AC79C(MP::D2ACommonDialog* dialog);
int fn_804AC7EC(MP::D2ACommonDialog* dialog);
void fn_804AC83C(MP::D2ACommonDialog* dialog, int loop, float step, int);
void fn_804AC96C(MP::D2ACommonDialog* dialog, int loop, float step, int, int);
void fn_804ACAF8(MP::D2ACommonDialog* dialog);
void fn_804ACD10(MP::D2ACommonDialog* dialog);
void fn_804ACDBC(MP::D2ACommonDialog* dialog);
void fn_804AD000(MP::D2ACommonDialog* dialog, const wchar_t* text, int);
void fn_804AD1EC(MP::D2ACommonDialog* dialog, const wchar_t* text);
void fn_804AD738(MP::D2ACommonDialog* dialog);

// MP::D2AMpMenuMessageList
void fn_804C35F0(MP::D2AMpMenuMessageList* list, int state);
void fn_804C38C0(MP::D2AMpMenuMessageList* list, int);

// MP::Manager2
void fn_804DBD0C(MP::Manager2* manager, int);
void fn_804DC454(MP::Manager2* manager, int);
void fn_804DD298(MP::Manager2* manager, int, int* chara);  // next character
void fn_804DD340(MP::Manager2* manager, int, int* chara);  // previous character
void fn_804DD9D0(MP::Manager2* manager, MP::PlayerInfo* player, int team);
void fn_804DDA08(MP::Manager2* manager);
void fn_804DDD54(MP::Manager2* manager);
int fn_804DDE38(MP::Manager2* manager, int mode);
void fn_804DE000(MP::Manager2* manager);
void fn_804DE2FC(MP::Manager2* manager, int mode);
int fn_804DE564(MP::Manager2* manager, int, bool*);
int fn_804E4A24(MP::Manager2* manager);
void fn_804E8A84(MP::Manager2* manager, int message);
void fn_804EA538(MP::Manager2* manager, int map, int isHost);
int fn_804EA5E0(MP::Manager2* manager, int mode);  // number of maps
int fn_804EAFD4(MP::Manager2* manager);            // number of players
int fn_804EB270(MP::Manager2* manager, int* count);  // whether all players are ready, and how many
int fn_804EB2DC(MP::Manager2* manager);
int* fn_804F5B0C(MP::Manager2* manager, unsigned char request);
void fn_804F5CA0(MP::Manager2* manager, unsigned char request);
int fn_804F5E3C(MP::Manager2* manager, unsigned char request);
const wchar_t* fn_804FA7CC(MP::Manager2* manager, int mode, int map);  // name of a map
const wchar_t* fn_804FA890(MP::Manager2* manager, int rank);
void fn_804FA94C(MP::Manager2* manager, int chara, int);
bool fn_804FAB44(MP::Manager2* manager, int team, MP::PlayerInfo* player, int* request, int);
void fn_804FB474(MP::Manager2* manager, int, int);
int fn_804FC014(MP::Manager2* manager);

MP::RankData* fn_805075C8(MP::RankTable* table, int value);
void fn_8050A4E4(MP::ManagerMP* manager, int);
void fn_8050A638(MP::ManagerMP* manager, int);
}

namespace MP {

// Numbers of texts, named by value. The game picks between them like between enumerators; two plain numbers that differ
// by one compile to arithmetic (0x804BCA24).
enum TextId {
    TEXT_208 = 208,
    TEXT_209 = 209
};

static const unsigned int sCustomDataCrc = atn::crc32("CustomData");

static inline int IsHost() {
    return lbl_8087F628->GetMyId() == lbl_8087F628->GetHostId();
}

// Whether there is a player for every connected console.
static inline bool AreAllPlayersKnown() {
    for (int i = 0; i < lbl_8087F628->GetMemberNum(); i++) {
        PlayerInfo* player = lbl_8087F610->FindPlayer(lbl_8087F628->GetMemberId(i));
        if (player == 0) {
            return false;
        }
        if (player->mUnk0D0_80 != 1) {
            return false;
        }
    }
    return true;
}

D2AMpMenuLobby* D2AMpMenuLobby::fn_804BBBA0(atn::Task* parent, int arg1, int mode) {
    if (lbl_8087F5C4 == 0) {
        lbl_8087F5C4 = new (MEMORY_TAG_1, "", "", 0) D2AMpMenuLobby(parent, arg1, mode);
    }
    return lbl_8087F5C4;
}

D2AMpMenuLobby::D2AMpMenuLobby(atn::Task* parent, int arg1, int mode)
    : atn::Task(parent),
      mState(0),
      mPrevState(0),
      mNextState(0),
      mUnkD98(0),
      mUnkD9C(0),
      mUnkDA0(0),
      mMapDecided(0),
      mNoVotes(0),
      mNoticeShown(0),
      mWaitTime(0),
      mMapCursor(0),
      mMapTime(0),
      mHelpTime(0),
      mMapPicture(-1),
      mMapVote(0),
      mMySlot(0),
      mTeamRequest(-1),
      mCharaRequest(-1),
      mLastTime(0x7FFFFFFF),
      mTimer(0),
      mUnkF90(0) {
    mMode = mode;
    mRaidBase = atn::D2A_Task::SetTask(this, "/data/d2anime/online_raid_base.d2a", 0);
    mLayouts.push_back(mRaidBase);
    mRaidTime = atn::D2A_Task::SetTask(this, "/data/d2anime/online_raid_time.d2a", 0);
    mLayouts.push_back(mRaidTime);
    mRaidLogo = atn::D2A_Task::SetTask(this, "/data/d2anime/online_raid_logo.d2a", 0);
    mLayouts.push_back(mRaidLogo);
    mVersusLogo = atn::D2A_Task::SetTask(this, "/data/d2anime/online_versus_logo.d2a", 0);
    mLayouts.push_back(mVersusLogo);
    mInfoStart = atn::D2A_Task::SetTask(this, "/data/d2anime/online_info_start.d2a", 0);
    mLayouts.push_back(mInfoStart);
    mMapLogo = atn::D2A_Task::SetTask(this, "/data/d2anime/online_map_logo.d2a", 0);
    mLayouts.push_back(mMapLogo);
    mMapBase = atn::D2A_Task::SetTask(this, "/data/d2anime/online_map_base.d2a", 0);
    mLayouts.push_back(mMapBase);
    mMapList9 = atn::D2A_Task::SetTask(this, "/data/d2anime/online_map_list9_base.d2a", 0);
    mLayouts.push_back(mMapList9);
    mMapList5 = atn::D2A_Task::SetTask(this, "/data/d2anime/online_map_list5_base.d2a", 0);
    mLayouts.push_back(mMapList5);
    mConnect = atn::D2A_Task::SetTask(this, "/data/d2anime/online_connect_base.d2a", 0);
    mLayouts.push_back(mConnect);
    for (int i = 0; i < SLOT_COUNT; i++) {
        mSlots[i].mProfile = atn::D2A_Task::SetTask(this, "/data/d2anime/online_match_profile.d2a", 0);
        mLayouts.push_back(mSlots[i].mProfile);
        mSlots[i].mFace = atn::D2A_Task::SetTask(this, "/data/d2anime/online_face_mark.d2a", 0);
        mLayouts.push_back(mSlots[i].mFace);
        mSlots[i].mWait = atn::D2A_Task::SetTask(this, "/data/d2anime/online_match_wait.d2a", 0);
        mLayouts.push_back(mSlots[i].mWait);
        mSlots[i].mBalloon = atn::D2A_Task::SetTask(this, "/data/d2anime/online_fukidasi.d2a", 0);
        mLayouts.push_back(mSlots[i].mBalloon);
        mSlots[i].mBalloon2 = atn::D2A_Task::SetTask(this, "/data/d2anime/online_fukidasi2.d2a", 0);
        mLayouts.push_back(mSlots[i].mBalloon2);
        mSlots[i].mReady = atn::D2A_Task::SetTask(this, "/data/d2anime/online_player_ok.d2a", 0);
        mLayouts.push_back(mSlots[i].mReady);
    }
    mFaceSelect = atn::D2A_Task::SetTask(this, "/data/d2anime/online_face_select.d2a", 0);
    mLayouts.push_back(mFaceSelect);
    mLayouts.SetTaskPause(1);
    mLayouts.SetTimerStep(0.0f);

    if (arg1 != 0) {
        mChara = 0;
        mUnkE70 = 0;
    } else {
        PlayerInfo* player = fn_804EB874(lbl_8087F610);
        if (player != 0) {
            mChara = player->mCharaId;
            mUnkE70 = player->mCharaId;
        } else {
            mChara = 0;
            mUnkE70 = 0;
        }
    }
    for (int i = 0; i < ARROW_COUNT; i++) {
        mArrowTimes[i] = -1;
    }
    D2AMpMenuSetRule::fn_804CD97C(this);
    mFade = atn::FadeColor::fn_8006A250(lbl_8087F610, 15, 0, 0xFF000000);
    mFade->mDepth = -100.0f;
}

D2AMpMenuLobby::~D2AMpMenuLobby() {
    mLayouts.clear();
    if (lbl_8087F5C4 != 0) {
        lbl_8087F5C4 = 0;
    }
}

bool D2AMpMenuLobby::Query() {
    if (IsChildTaskAllQueried() && AreAllPlayersKnown()) {
        mLayouts.SetTaskPause(0);
        mUnkDA0 = 1;
        mMapBase->GetVars().SetVariableFloat("zoomFrame", 0.0f);
        fn_804BC628(1);
        return true;
    }
    return false;
}

// The rules shown at the top of the lobby.
void D2AMpMenuLobby::ShowRule() {
    wchar_t text[32] = {0};
    int mode = lbl_8087F59C->mUnkC4;
    int timeColor = lbl_8087F610->mUnk564 != -1 ? 255 : 0;

    mRaidBase->GetVars().SetVariableColor("time_color", timeColor, 0);
    mRaidBase->GetVars().SetVariableColor("healer_color", mode == 2 ? 255 : 0, 0);
    mRaidBase->fn_801F4CB4("string0007(1)", lbl_8087F610->mUnk5A4, 0);
    mRaidBase->GetVars().SetVariableString("string0011(1)", lbl_8087F610->mUnk5B0 != 0 ? L"ON" : L"OFF");
    if (lbl_8087F610->mUnk564 != -1) {
        atn::swprintf(text, L"%02d", lbl_8087F610->mUnk564 / 60);
        mRaidBase->GetVars().SetVariableString("string0014(1)", text);
    }
}

// The button that changes the mode.
void D2AMpMenuLobby::ShowModeButton(int mode) {
    if (mode == 2) {
        mInfoStart->GetVars().SetVariableString("string0002(1)", L"");
        mInfoStart->GetVars().SetVariableString("string0001(1)", L"");
    } else {
        mInfoStart->GetVars().SetVariableString("string0002(1)", L"$B+");
        mInfoStart->GetVars().SetVariableString("string0001(1)", lbl_8087F86C->GetText(mode == 1 ? TEXT_208 : TEXT_209));
    }
}

void D2AMpMenuLobby::fn_804BC628(int state) {
    if (mState != state && state >= 0) {
        PlayerInfo* player = fn_804EB874(lbl_8087F610);
        int cursor = mMapCursor;
        int mode = lbl_8087F59C->mUnkC4;
        mMapCursor = 0;
        mPrevState = mState;
        mState = state;
        fn_804BD9B8();
        switch (mState) {
        case 1:
            Slot5();
            fn_804BF550();
            ShowRule();
            lbl_8087F580->fn_804A5CD8(-100.0f);
            if (mode == 2) {
                atn::D2A_Task::Play(mRaidLogo, 1.0f, 0);
            } else {
                atn::D2A_Task::Play(mVersusLogo, 1.0f, 0);
            }
            atn::D2A_Task::Play(mRaidBase, 1.0f, 0);
            atn::D2A_Task::Play(mRaidTime, 1.0f, 0);
            atn::D2A_Task::Play(mInfoStart, 1.0f, 0);
            ShowModeButton(mode);
            for (int i = 0; i < SLOT_COUNT; i++) {
                if (mSlots[i].mEmpty) {
                    atn::D2A_Task::Play(mSlots[i].mWait, 1.0f, 0);
                    atn::D2A_Task::Stop(mSlots[i].mBalloon);
                    atn::D2A_Task::Stop(mSlots[i].mBalloon2);
                }
            }
            if (player != 0) {
                mMapVote = fn_804EA5E0(lbl_8087F610, lbl_8087F610->mMode540);
                if (player->mMapVote > mMapVote) {
                    player->mMapVote = mMapVote;
                } else {
                    mMapVote = player->mMapVote;
                }
            }
            mTimer = 0;
            break;
        case 2:
            fn_804ACAF8(lbl_8087F588);
            fn_804ACDBC(lbl_8087F588);
            fn_804AC96C(lbl_8087F588, 0, 1.0f, 1, 0);
            fn_804ACD10(lbl_8087F588);
            fn_804AD000(lbl_8087F588, lbl_8087F86C->GetText(241), 0);
            break;
        case 3: {
            fn_804ACAF8(lbl_8087F588);
            fn_804ACDBC(lbl_8087F588);
            fn_804AC96C(lbl_8087F588, 0, 1.0f, 0, 0);
            fn_804ACD10(lbl_8087F588);
            wchar_t text[256];
            memset(text, 0, sizeof(text));
            const wchar_t* modeName = lbl_8087F86C->GetText(mode == 1 ? TEXT_208 : TEXT_209);
            atn::swprintf(text, lbl_8087F86C->GetText(207), modeName);
            fn_804AD000(lbl_8087F588, text, 0);
            break;
        }
        case 4:
            atn::D2A_Task::Play(mFaceSelect, 1.0f, 0);
            atn::D2A_Task::Play(mInfoStart, 1.0f, 0);
            ShowModeButton(mode);
            mCharaRequest = -1;
            fn_804C18A8();
            fn_804BFB54();
            mSlots[mMySlot].mProfile->GetVars().SetVariableColor("col0003(1)", 0.0f, 0);
            mSlots[mMySlot].mProfile->GetVars().SetVariableColor("col0004(1)", 0.0f, 0);
            mFaceSelect->GetVars().SetVariableColor("col0001(1)", 0.0f, 0);
            mFaceSelect->GetVars().SetVariableColor("col0004(1)", 0.0f, 0);
            mSlots[mMySlot].mProfile->GetVars().SetVariablePos("pos0010_01(1)(1)", -120.0f, 4);
            mSlots[mMySlot].mProfile->GetVars().SetVariablePos("pos0011_01(1)", -120.0f, 4);
            if (player != 0) {
                player->mUnk0D2 = 1;
                player->mReady = 0;
            }
            mLastTime = 0x7FFFFFFF;
            break;
        case 5:
            lbl_8087F5F0->fn_804CDE1C(1);
            if (IsHost() == 1) {
                fn_804DDD54(lbl_8087F610);
            }
            break;
        case 6:
            mHelpTime = 0;
            mSlots[mMySlot].mProfile->GetVars().SetVariablePos("pos0010_01(1)(1)", 200.0f, 4);
            mSlots[mMySlot].mProfile->GetVars().SetVariablePos("pos0011_01(1)", 200.0f, 4);
            mInfoStart->GetVars().SetVariableString("string0002(1)", L"$Ba");
            mInfoStart->GetVars().SetVariableString("string0001(1)", lbl_8087F86C->GetText(206));
            fn_804BF550();
            if (player != 0) {
                player->mReady = 1;
            }
            mLastTime = 0x7FFFFFFF;
            break;
        case 10:
            lbl_8087F610->mUnk53C = 1;
            fn_8050A638(lbl_8087F628, 1);
            fn_804ACAF8(lbl_8087F588);
            fn_804ACDBC(lbl_8087F588);
            atn::D2A_Task::Play(mConnect, 1.0f, 1);
            mConnect->GetVars().SetVariableString("cmd01", lbl_8087F86C->GetText(258));
            mConnect->GetVars().SetVariableString("string0003(1)", lbl_8087F86C->GetText(258));
            mConnectTime = 30;
            break;
        case 7: {
            fn_804ACAF8(lbl_8087F588);
            fn_804ACDBC(lbl_8087F588);
            int noVotes = 1;
            for (int i = 0; i < lbl_8087F628->GetMemberNum(); i++) {
                PlayerInfo* member = lbl_8087F610->FindPlayer(lbl_8087F628->GetMemberId(i));
                if (member != 0 && member->mUnk0D0_80 == 1) {
                    if (member->mMapVote != fn_804EA5E0(lbl_8087F610, lbl_8087F610->mMode540)) {
                        noVotes = 0;
                        break;
                    }
                }
            }
            mNoVotes = noVotes;
            mMapDecided = 0;
            fn_804C23E4();
            atn::D2A_Task::Play(mMapLogo, 1.0f, 0);
            if (lbl_8087F610->mMode540 != 2) {
                atn::D2A_Task::Play(mMapList9, 1.0f, 0);
                atn::D2A_Task::Stop(mMapList5);
            } else {
                atn::D2A_Task::Stop(mMapList9);
                atn::D2A_Task::Play(mMapList5, 1.0f, 0);
            }
            atn::D2A_Task::Play(mMapBase, 0.0f, 0);
            atn::D2A_Task::Stop(mInfoStart);
            atn::D2A_Task::Stop(mRaidBase);
            atn::D2A_Task::Stop(mRaidTime);
            if (mode == 2) {
                atn::D2A_Task::Stop(mRaidLogo);
            } else {
                atn::D2A_Task::Stop(mVersusLogo);
            }
            for (int i = 0; i < SLOT_COUNT; i++) {
                atn::D2A_Task::Stop(mSlots[i].mProfile);
                atn::D2A_Task::Stop(mSlots[i].mWait);
                atn::D2A_Task::Stop(mSlots[i].mFace);
                atn::D2A_Task::Stop(mSlots[i].mBalloon);
                atn::D2A_Task::Stop(mSlots[i].mBalloon2);
                atn::D2A_Task::Stop(mSlots[i].mReady);
                mSlots[i].mEmpty = 1;
            }
            break;
        }
        case 8:
            mMapCursor = cursor;
            fn_804ACAF8(lbl_8087F588);
            fn_804ACDBC(lbl_8087F588);
            Slot6();
            atn::D2A_Task::Play(mMapBase, 1.0f, 0);
            atn::D2A_Task::Play(mRaidBase, -1.0f, 0);
            if (mNextState != 5) {
                if (mode == 2) {
                    atn::D2A_Task::Play(mRaidLogo, -1.0f, 0);
                } else {
                    atn::D2A_Task::Play(mVersusLogo, -1.0f, 0);
                }
                atn::D2A_Task::Play(mRaidTime, -1.0f, 0);
            }
            for (int i = 0; i < SLOT_COUNT; i++) {
                atn::D2A_Task::Play(mSlots[i].mProfile, -1.0f, 0);
                atn::D2A_Task::Play(mSlots[i].mWait, -1.0f, 0);
                atn::D2A_Task::Play(mSlots[i].mFace, -1.0f, 0);
                atn::D2A_Task::Play(mSlots[i].mBalloon, -1.0f, 0);
                atn::D2A_Task::Play(mSlots[i].mBalloon2, -1.0f, 0);
                atn::D2A_Task::Play(mSlots[i].mReady, -1.0f, 0);
            }
            if (mMapDecided) {
                fn_804DE2FC(lbl_8087F610, lbl_8087F59C->mUnkC4);
                mMapCursor = lbl_8087F610->FindPlayer(lbl_8087F628->GetHostId())->mMapNumber;
            }
            break;
        case 9:
            if (!mMapDecided) {
                fn_804DBD0C(lbl_8087F610, 0);
            } else {
                mMapCursor = lbl_8087F610->FindPlayer(lbl_8087F628->GetHostId())->mMapNumber;
            }
            break;
        }
    }
}

void D2AMpMenuLobby::Slot5() {}

void D2AMpMenuLobby::Slot6() {}

// Leaves the previous state.
void D2AMpMenuLobby::fn_804BD9B8() {
    int mode = lbl_8087F59C->mUnkC4;
    switch (mPrevState) {
    case 2:
        fn_804ACAF8(lbl_8087F588);
        fn_804ACDBC(lbl_8087F588);
        break;
    case 3:
        fn_804ACAF8(lbl_8087F588);
        fn_804ACDBC(lbl_8087F588);
        break;
    case 4:
        atn::D2A_Task::Stop(mFaceSelect);
        break;
    case 5:
        Slot5();
        fn_804BF550();
        atn::D2A_Task::Play(mRaidBase, 1.0f, 0);
        atn::D2A_Task::Play(mRaidTime, 1.0f, 0);
        if (mode == 2) {
            atn::D2A_Task::Play(mRaidLogo, 1.0f, 0);
        } else {
            atn::D2A_Task::Play(mVersusLogo, 1.0f, 0);
        }
        atn::D2A_Task::Play(mInfoStart, 1.0f, 0);
        for (int i = 0; i < SLOT_COUNT; i++) {
            if (mSlots[i].mEmpty) {
                atn::D2A_Task::Play(mSlots[i].mWait, 1.0f, 0);
                atn::D2A_Task::Stop(mSlots[i].mBalloon);
                atn::D2A_Task::Stop(mSlots[i].mBalloon2);
            }
        }
        for (int i = 0; i < SLOT_COUNT; i++) {
            if (mSlots[i].mTextTime > 0) {
                if (mSlots[i].mTextType == 0) {
                    atn::D2A_Task::Play(mSlots[i].mBalloon, 1.0f, 0);
                } else {
                    atn::D2A_Task::Play(mSlots[i].mBalloon2, 1.0f, 0);
                }
            }
        }
        break;
    case 10:
        mConnect->SetFlag4();
        atn::D2A_Task::Stop(mConnect);
        atn::D2A_Task::Stop(mFaceSelect);
        break;
    case 7:
        if (lbl_8087F5D4 != 0 && lbl_8087F5D4->mUnk94 >= 0 && lbl_8087F5D4->mUnk94 <= 2) {
            fn_804C35F0(lbl_8087F5D4, 3);
        }
        mMapTime = 30;
        break;
    }
}

void D2AMpMenuLobby::LoopExecute() {
    mTimer++;
    if (mUnkD98 != 0) {
        fn_804C18A8();
        fn_804BFB54();
        fn_804BF9AC();
        mUnkD98 = 0;
        return;
    }
    switch (mState) {
    case 1:
        fn_804C18A8();
        fn_804BFB54();
        if (mRaidBase->GetTimer() >= 10.0f) {
            fn_804BC628(4);
        }
        break;
    case 2:
        if (lbl_8087F588->mUnk4C != 0) {
            if (fn_804AC79C(lbl_8087F588)) {
                // Twice in the original.
                mNextState = 9;
                fn_804BC628(8);
                mNextState = 9;
                fn_804BC628(8);
                fn_804DC454(lbl_8087F610, 0);
            } else if (fn_804AC7EC(lbl_8087F588)) {
                fn_804BC628(mPrevState);
            } else if (lbl_8087F610->GetUnk508() < 90 && lbl_8087F628->GetMemberNum() != 1) {
                fn_804AD738(lbl_8087F588);
            }
        }
        fn_804C18A8();
        fn_804BFB54();
        fn_804BF9AC();
        break;
    case 3:
        fn_804BE4A4();
        fn_804C18A8();
        fn_804BFB54();
        fn_804BF9AC();
        break;
    case 4:
        fn_804BE610();
        break;
    case 5:
        if (fn_804EB1B0(lbl_8087F610) && lbl_8087F5F0 != 0 && lbl_8087F5F0->GetState() == 5) {
            mUnkF90 = 0;
            ShowRule();
            fn_804BC628(mNextState);
        }
        break;
    case 6:
        fn_804BEDB8();
        break;
    case 10: {
        int connected = fn_806B3CC0();
        if (--mConnectTime < 0 && (connected == 1 || lbl_8087F628->IsOffline())) {
            fn_804DE000(lbl_8087F610);
            fn_804BC628(7);
        }
        break;
    }
    case 7:
        lbl_8087F5C8++;
        if ((unsigned int)lbl_8087F5C8 % 5 == 0 && lbl_8087F5D4 != 0 && lbl_8087F5D4->mUnk94 != 4) {
            fn_804C35F0(lbl_8087F5D4, 8);
        }
        break;
    case 8:
        fn_804C0430();
        if (mMapDecided) {
            PlayerInfo* host = lbl_8087F610->FindPlayer(lbl_8087F628->GetHostId());
            if (host != 0) {
                mMapCursor = host->mMapNumber;
            }
        }
        break;
    case 9:
        if (mMapDecided) {
            PlayerInfo* host = lbl_8087F610->FindPlayer(lbl_8087F628->GetHostId());
            if (host != 0) {
                mMapCursor = host->mMapNumber;
            }
        }
        break;
    }
}

// Common input: 1 to decide, 2 to go back, 0 for neither.
int D2AMpMenuLobby::fn_804BE330(int count) {
    atn::Pad* pad = atn::Pad::instance_;
    int result = 0;
    if (mState == 7) {
        fn_804A436C(&mMapCursor, count, count, 1, 3);
    }
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        fn_80117228(1);
        result = 1;
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        fn_80117228(2);
        result = 2;
    }
    if (result == 0 && lbl_8087F5D4 != 0 && (lbl_8087F610->GetUnk508() == -1 || lbl_8087F610->GetUnk508() > 90) &&
        (lbl_8087F588->mUnk4C == 0 || fn_804AC734(lbl_8087F588)) && Config::instance_->mUnk48C.fn_801231D0(0x34) && (mState == 4 || mState == 6)) {
        fn_80117228(10);
        fn_804C35F0(lbl_8087F5D4, 1);
        fn_804C38C0(lbl_8087F5D4, 0);
    }
    return result;
}

// The question whether to change the mode.
void D2AMpMenuLobby::fn_804BE4A4() {
    if (lbl_8087F588->mUnk4C != 0) {
        if (fn_804AC79C(lbl_8087F588)) {
            if (lbl_8087F610->mMode540 == 0) {
                lbl_8087F610->mMode540 = 1;
                lbl_8087F59C->mUnkC4 = 1;
                if (lbl_8087F628->GetUnk25C() == 1) {
                    fn_804DDA08(lbl_8087F610);
                }
            } else if (lbl_8087F610->mMode540 == 1) {
                lbl_8087F610->mMode540 = 0;
                lbl_8087F59C->mUnkC4 = 3;
                mInfoStart->GetVars().SetVariableColor("col0005", 0.0f, 0);
            }
            fn_804BC628(mPrevState);
        } else if (fn_804AC7EC(lbl_8087F588)) {
            fn_804BC628(mPrevState);
        } else if (lbl_8087F610->GetUnk508() < 90 && lbl_8087F628->GetMemberNum() != 1) {
            fn_804AD738(lbl_8087F588);
        }
    }
}

// Tells the player that the game starts soon.
inline void D2AMpMenuLobby::ShowStartNotice() {
    if (lbl_8087F588->mUnk4C == 0 || fn_804AC734(lbl_8087F588)) {
        fn_804AC83C(lbl_8087F588, 0, 1.0f, 1);
        fn_804ACD10(lbl_8087F588);
        fn_804AD1EC(lbl_8087F588, lbl_8087F86C->GetText(242));
        atn::D2A_Task::Play(mInfoStart, -1.0f, 0);
        mNoticeShown = 1;
    }
}

inline void D2AMpMenuLobby::LeaveBrokenSession() {
    if (fn_804EB874(lbl_8087F610) == 0 || (!fn_804EB874(lbl_8087F610)->mReady && mTimer < 30)) {
        fn_804DBD0C(lbl_8087F610, 0);
        fn_804FB474(lbl_8087F610, 161, 9);
    } else {
        fn_80117228(6);
        fn_804BC628(10);
        if (lbl_8087F5D4 != 0) {
            fn_804C35F0(lbl_8087F5D4, 3);
        }
    }
}

inline bool D2AMpMenuLobby::StartGame() {
    if (!fn_804DDE38(lbl_8087F610, lbl_8087F59C->mUnkC4)) {
        return false;
    }
    lbl_8087F610->mUnk999C = 1;
    fn_8050A4E4(lbl_8087F628, 1);
    return true;
}

// Choice of the character and the map.
void D2AMpMenuLobby::fn_804BE610() {
    atn::Pad* pad = atn::Pad::instance_;
    PlayerInfo* player = fn_804EB874(lbl_8087F610);

    if (!fn_804EB1B0(lbl_8087F610)) {
        if (lbl_8087F610->GetUnk508() > mLastTime && lbl_8087F610->GetUnk508() <= 900 && !fn_804EB2DC(lbl_8087F610)) {
            ShowStartNotice();
        }
        mLastTime = lbl_8087F610->GetUnk508();
    }
    if (!fn_804EB1B0(lbl_8087F610)) {
        fn_804C0094();
    } else if (lbl_8087F610->GetUnk508() == -1 || lbl_8087F610->GetUnk508() > 900 || lbl_8087F628->GetMemberNum() == 1) {
        if (Config::instance_->mUnk48C.fn_801231D0(0x35)) {
            if (lbl_8087F610->mMode540 != 2) {
                fn_804BC628(3);
                fn_80117228(10);
            }
            return;
        }
    }
    if (mFaceSelect->GetTimer() >= 10.0f) {
        atn::D2A_Task::Play(mFaceSelect, 1.0f, 0);
        mFaceSelect->SetTimer(5.0f);
    }
    fn_804C18A8();
    fn_804BFB54();
    fn_804BF550();
    fn_804BF9AC();
    if (mCharaRequest != -1 && mCharaRequest == player->mCharaId) {
        mCharaRequest = -1;
    }
    if (lbl_8087F588->mUnk4C != 0 && fn_804AC734(lbl_8087F588)) {
        fn_804ACAF8(lbl_8087F588);
        fn_804ACDBC(lbl_8087F588);
        atn::D2A_Task::Play(mInfoStart, 1.0f, 0);
    }
    int input = fn_804BE330(0);
    if (lbl_8087F588->mUnk4C != 0 && !fn_804AC734(lbl_8087F588)) {
        input = 0;
    }
    if (input == 1) {
        fn_804BC628(6);
    } else if (input == 2) {
        if (lbl_8087F610->GetUnk508() == -1 || lbl_8087F610->GetUnk508() > 90 || lbl_8087F628->GetMemberNum() == 1) {
            fn_804BC628(2);
            return;
        }
    }
    if (fn_804C2C14()) {
        LeaveBrokenSession();
        return;
    }
    if (lbl_8087F610->mMode540 == 1) {
        fn_804C0548();
    }
    if (player == 0) {
        return;
    }

    int& chara = mChara;
    int lastChara = chara;
    if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_26) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_0)) {
        fn_804DD340(lbl_8087F610, 0, &chara);
        mArrowTimes[0] = 0;
    } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_25) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_1)) {
        fn_804DD298(lbl_8087F610, 0, &chara);
        mArrowTimes[1] = 0;
    } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_24) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_3)) {
        if (lbl_8087F610->GetUnk508() < 0 || lbl_8087F610->GetUnk508() > 90) {
            mMapVote++;
            if (mMapVote > fn_804EA5E0(lbl_8087F610, lbl_8087F610->mMode540)) {
                mMapVote = 0;
            }
            fn_804EB874(lbl_8087F610)->mMapVote = mMapVote;
            mArrowTimes[3] = 0;
            fn_80117228(3);
        }
    } else if (pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_23) || pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_2)) {
        if (lbl_8087F610->GetUnk508() < 0 || lbl_8087F610->GetUnk508() > 90) {
            mMapVote--;
            if (mMapVote < 0) {
                mMapVote = fn_804EA5E0(lbl_8087F610, lbl_8087F610->mMode540);
            }
            fn_804EB874(lbl_8087F610)->mMapVote = mMapVote;
            mArrowTimes[2] = 0;
            fn_80117228(3);
        }
    }
    if (lastChara != chara) {
        if (fn_804EB1B0(lbl_8087F610) == 1) {
            player->mCharaId = chara;
        } else {
            mCharaRequest = chara;
            fn_804FA94C(lbl_8087F610, chara, 1);
        }
        fn_80117228(3);
    }
}

// The player is ready and waits for the others.
void D2AMpMenuLobby::fn_804BEDB8() {
    atn::Pad* pad = atn::Pad::instance_;

    if (!fn_804EB1B0(lbl_8087F610)) {
        fn_804C0094();
    }
    fn_804C18A8();
    fn_804BFB54();
    fn_804BF550();
    fn_804BF9AC();
    fn_804EB270(lbl_8087F610, 0);
    if (lbl_8087F588->mUnk4C != 0 && fn_804AC734(lbl_8087F588)) {
        fn_804ACAF8(lbl_8087F588);
        fn_804ACDBC(lbl_8087F588);
        atn::D2A_Task::Play(mInfoStart, 1.0f, 0);
        if (mNoticeShown) {
            mNoticeShown = 0;
            fn_804BC628(4);
            return;
        }
    }
    int input = fn_804BE330(0);
    if (lbl_8087F588->mUnk4C != 0 && !fn_804AC734(lbl_8087F588)) {
        input = 0;
    }
    if (lbl_8087F610->GetUnk508() == 0) {
        input = 1;
    }
    if (fn_804FC014(lbl_8087F610) && input == 1) {
        input = 0;
    }
    if (!fn_804EB1B0(lbl_8087F610)) {
        if (lbl_8087F610->GetUnk508() > mLastTime && lbl_8087F610->GetUnk508() <= 900 && !fn_804EB2DC(lbl_8087F610)) {
            ShowStartNotice();
        }
        mLastTime = lbl_8087F610->GetUnk508();
    }
    if (input == 1) {
        if (fn_804EB1B0(lbl_8087F610)) {
            bool start = false;
            if (lbl_8087F628->GetMemberNum() > 1 || lbl_8087F628->GetUnkC215()) {
                if (lbl_8087F610->GetUnk508() == 0) {
                    if (!fn_804EB2DC(lbl_8087F610)) {
                        lbl_8087F610->mUnk508 = 900;
                        ShowStartNotice();
                    } else if (StartGame() == true) {
                        start = true;
                    } else {
                        lbl_8087F610->mUnk508 = 900;
                    }
                } else if (fn_804EB2DC(lbl_8087F610) == 1 && fn_804EB270(lbl_8087F610, 0) == 1 &&
                           lbl_8087F628->GetMemberNum() == fn_804EAFD4(lbl_8087F610) && StartGame() == true) {
                    start = true;
                }
            }
            if (start == true) {
                fn_804BC628(10);
            }
        }
    } else if (input == 2) {
        fn_804BC628(4);
    }
    if (lbl_8087F59C->mUnkC4 != 2) {
        if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_2)) {
            fn_804E8A84(lbl_8087F610, 223);
        }
        if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_3)) {
            fn_804E8A84(lbl_8087F610, 224);
        }
    }
    if (fn_804C2C14()) {
        LeaveBrokenSession();
    } else if (lbl_8087F59C->mUnkC4 == 1 && fn_804EB270(lbl_8087F610, 0) && !fn_804EB2DC(lbl_8087F610)) {
        ShowStartNotice();
    }
}

// Colors of the buttons in the start layout.
void D2AMpMenuLobby::fn_804BF550() {
    if (fn_804EB1B0(lbl_8087F610)) {
        if (mState == 6) {
            if (fn_804FC014(lbl_8087F610)) {
                mInfoStart->GetVars().SetVariableColor("col0003", 0.0f, 0);
                mWaitTime = 5;
            } else {
                int count;
                if (fn_804EB270(lbl_8087F610, &count) && mWaitTime <= 0 && count > 1 &&
                    (lbl_8087F628->GetMemberNum() > 1 || lbl_8087F628->GetUnkC215())) {
                    mInfoStart->GetVars().SetVariableColor("col0003", 255.0f, 0);
                } else {
                    mInfoStart->GetVars().SetVariableColor("col0003", 0.0f, 0);
                }
                if (mWaitTime > 0) {
                    mWaitTime--;
                }
            }
        } else {
            bool flag = true;
            if (!fn_804DE564(lbl_8087F610, 0, &flag) && !flag && lbl_8087F628->GetMemberNum() > 1 &&
                lbl_8087F610->mMode540 != 2) {
                mInfoStart->GetVars().SetVariableColor("col0003", 255.0f, 0);
            } else if (lbl_8087F610->mMode540 != 2 &&
                       (lbl_8087F610->GetUnk508() == -1 || lbl_8087F610->GetUnk508() > 900 ||
                        lbl_8087F628->GetMemberNum() == 1)) {
                mInfoStart->GetVars().SetVariableColor("col0003", 255.0f, 0);
            } else {
                mInfoStart->GetVars().SetVariableColor("col0003", 0.0f, 0);
            }
        }
    } else {
        mInfoStart->GetVars().SetVariableColor("col0003", 0.0f, 0);
    }
    mInfoStart->GetVars().SetVariableColor("col0004", 255.0f, 0);
    mInfoStart->GetVars().SetVariableFloat("index", mMySlot);
    if (mState == 4 && lbl_8087F59C->mUnkC4 == 1 && lbl_8087F628->GetUnk25C() == 1) {
        mInfoStart->GetVars().SetVariableColor("col0005", 255.0f, 0);
    } else {
        mInfoStart->GetVars().SetVariableColor("col0005", 0.0f, 0);
    }
}

// Lets the arrows flash.
void D2AMpMenuLobby::fn_804BF9AC() {
    for (int i = 0; i < ARROW_COUNT; i++) {
        if (mArrowTimes[i] != -1) {
            float color = mArrowTimes[i] <= 5 ? mArrowTimes[i] * 51 : 255 - (mArrowTimes[i] - 5) * 51;
            if (i == 0) {
                mFaceSelect->GetVars().SetVariableColor("col0004(1)", color, 0);
            } else if (i == 1) {
                mFaceSelect->GetVars().SetVariableColor("col0001(1)", color, 0);
            } else if (i == 2) {
                mSlots[mMySlot].mProfile->GetVars().SetVariableColor("col0003(1)", color, 0);
            } else if (i == 3) {
                mSlots[mMySlot].mProfile->GetVars().SetVariableColor("col0004(1)", color, 0);
            }
            mArrowTimes[i]++;
            if (mArrowTimes[i] > 10) {
                mArrowTimes[i] = -1;
            }
        }
    }
}

// Moves the slots to their places: first the players, then the empty ones.
void D2AMpMenuLobby::fn_804BFB54() {
    char name[64] = {0};
    atn::D2ARect rect;
    int count = 0;

    for (int i = 0; i < SLOT_COUNT; i++) {
        if (!mSlots[i].mEmpty) {
            sprintf(name, "profile_null0%d", count + 1);
            count++;
            rect = mRaidBase->GetRect(name);
            mSlots[i].SetPosition(rect);
            if (mState == 4 && i == mMySlot) {
                rect = mSlots[i].mProfile->GetRect("rank_null");
                mFaceSelect->fn_801F4728("pos0003(1)", rect);
            }
            if (mSlots[i].mTextTime > 0) {
                mSlots[i].mTextTime--;
                if (mSlots[i].mTextTime <= 0) {
                    mSlots[i].mTextTime = 0;
                    mSlots[i].mScrollTime = 0;
                    atn::D2A_Task::Play(mSlots[i].mBalloon, -1.0f, 0);
                    atn::D2A_Task::Play(mSlots[i].mBalloon2, -1.0f, 0);
                }
            }
        }
    }
    for (int i = count; i < SLOT_COUNT; i++) {
        if (mSlots[i].mEmpty) {
            sprintf(name, "profile_null0%d", count + 1);
            count++;
            rect = mRaidBase->GetRect(name);
            mSlots[i].SetPosition(rect);
        }
    }
}

// Follows a change of the mode by the host.
void D2AMpMenuLobby::fn_804C0094() {
    if (fn_804EB1B0(lbl_8087F610) == 1) {
        return;
    }
    if (mMode != lbl_8087F610->mMode540) {
        if (lbl_8087F610->mMode540 == 0) {
            lbl_8087F59C->mUnkC4 = 3;
            if (lbl_8087F588->mUnk4C != 0 && !fn_804AC734(lbl_8087F588)) {
                fn_804AD738(lbl_8087F588);
            }
            fn_804AC83C(lbl_8087F588, 0, 1.0f, 1);
            fn_804ACD10(lbl_8087F588);
            fn_804AD1EC(lbl_8087F588, lbl_8087F86C->GetText(249));
            fn_804BC628(4);
            atn::D2A_Task::Play(mInfoStart, -1.0f, 0);
        } else if (lbl_8087F610->mMode540 == 1) {
            lbl_8087F59C->mUnkC4 = 1;
            if (lbl_8087F588->mUnk4C != 0 && !fn_804AC734(lbl_8087F588)) {
                fn_804AD738(lbl_8087F588);
            }
            fn_804AC83C(lbl_8087F588, 0, 1.0f, 1);
            fn_804ACD10(lbl_8087F588);
            int number = 244;
            if (lbl_8087F628->GetUnk25C() == 1) {
                number = 243;
            }
            fn_804AD1EC(lbl_8087F588, lbl_8087F86C->GetText(number));
            fn_804BC628(4);
            atn::D2A_Task::Play(mInfoStart, -1.0f, 0);
        }
        mMode = lbl_8087F610->mMode540;
    }
    ShowRule();
}

// Zooms into the chosen map, or waits until the lobby has closed.
void D2AMpMenuLobby::fn_804C0430() {
    if (!mMapDecided) {
        if (mRaidBase->GetTimer() <= 0.0f) {
            int state = mNextState;
            mNextState = mPrevState;
            fn_804BC628(state);
        }
    } else if (mMapTime < 30) {
        mMapBase->GetVars().SetVariableFloat("zoomFrame", 30 - mMapTime);
        if (mMapTime < 29) {
            if (mMapTime == 15) {
                mFade->mHold = 5;
                mFade->mActive = 1;
            }
        } else {
            fn_80117228(8);
        }
    }
}

// Asks the host for another team and waits for the answer.
void D2AMpMenuLobby::fn_804C0548() {
    atn::Pad* pad = atn::Pad::instance_;
    PlayerInfo* player = fn_804EB874(lbl_8087F610);
    int team = player->mTeam;

    if (mTeamRequest == -1) {
        if (lbl_8087F628->GetUnk25C() == 1 && pad->Repeat(atn::Pad::PORT_0, atn::Pad::KEY_6)) {
            team--;
            if (team < 0) {
                team += 3;
            }
            player = fn_804EB874(lbl_8087F610);
            if (fn_804EB1B0(lbl_8087F610) == 1) {
                fn_804DD9D0(lbl_8087F610, player, team);
            } else {
                int request;
                if (fn_804FAB44(lbl_8087F610, team, player, &request, 1) == true) {
                    mTeamRequest = request;
                }
            }
        }
    } else {
        int result = fn_804F5E3C(lbl_8087F610, mTeamRequest);
        if (result == -2) {
            mTeamRequest = -1;
        } else if (result == -1) {
            fn_804F5CA0(lbl_8087F610, mTeamRequest);
            mTeamRequest = -1;
        } else if (result == 1) {
            int* answer = fn_804F5B0C(lbl_8087F610, mTeamRequest);
            if (answer != 0) {
                player->mTeam = *answer;
            }
            fn_804F5CA0(lbl_8087F610, mTeamRequest);
            mTeamRequest = -1;
        }
    }
}

void D2AMpMenuLobby::Draw() {
    for (atn::D2A_Task** it = mLayouts.begin(); it != mLayouts.end(); ++it) {
        if (*it != 0) {
            (*it)->SetFlag4();
        }
    }
    switch (mState) {
    case 2:
        fn_804C0A40();
        fn_804C1634();
        break;
    case 3:
        fn_804C0A40();
        fn_804C1634();
        break;
    case 1:
        fn_804C0A40();
        mRaidBase->GetVars().SetVariableColor("col0005", 128.0f, 0);
        mInfoStart->ClearFlag4();
        break;
    case 4:
        fn_804C0EA4();
        break;
    case 5:
        if (lbl_8087F59C->mUnkC4 == 1 || lbl_8087F59C->mUnkC4 == 3) {
            mVersusLogo->ClearFlag4();
        } else if (lbl_8087F59C->mUnkC4 == 2) {
            mRaidLogo->ClearFlag4();
        }
        mRaidBase->ClearFlag4();
        if (lbl_8087F628->GetMemberNum() >= 2) {
            mRaidTime->ClearFlag4();
        }
        break;
    case 6:
        fn_804C0F88();
        break;
    case 10:
        mConnect->ClearFlag4();
        break;
    case 7:
        fn_804C1370();
        break;
    case 8:
    case 9:
        if (mMapDecided) {
            fn_804C1370();
        } else {
            fn_804C0A40();
        }
        Slot6();
        break;
    }

    if (lbl_8087F610->mUnk5B4 & 4) {
        float size = 16.0f;
        atn::DrawHelper::GetInstance()->DrawFontU(181.0f, 81.0f, 0.0f, size, size, L"全員戦士", 0xFF000000, true, 1, 0.0f,
                                              false, 0, 0.0f, 0.0f, 0xFF000000);
        atn::DrawHelper::GetInstance()->DrawFontU(180.0f, 80.0f, 0.0f, size, size, L"全員戦士", 0xFFFFFF00, true, 1, 0.0f,
                                              false, 0, 0.0f, 0.0f, 0xFF000000);
    } else if (lbl_8087F610->mUnk5B4 & 8) {
        float size = 16.0f;
        atn::DrawHelper::GetInstance()->DrawFontU(181.0f, 81.0f, 0.0f, size, size, L"全員魔法使い", 0xFF000000, true, 1,
                                              0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
        atn::DrawHelper::GetInstance()->DrawFontU(180.0f, 80.0f, 0.0f, size, size, L"全員魔法使い", 0xFFFFFF00, true, 1,
                                              0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
    }
}

// Shows the layouts of the lobby and its players.
void D2AMpMenuLobby::fn_804C0A40() {
    int mode = lbl_8087F59C->mUnkC4;

    mRaidBase->ClearFlag4();
    if (lbl_8087F628->GetMemberNum() >= 2) {
        mRaidTime->ClearFlag4();
    }
    if (mode == 1 || mode == 3) {
        mVersusLogo->ClearFlag4();
    } else if (mode == 2) {
        mRaidLogo->ClearFlag4();
        mRaidBase->GetVars().SetVariableString("string0010(1)", L"");
        mRaidBase->GetVars().SetVariableString("string0011(1)", L"");
    }
    mRaidBase->GetVars().SetVariableString("string0006(1)", L"");
    mRaidBase->GetVars().SetVariableString("string0007(1)", L"");
    if (mState == 5) {
        return;
    }
    for (int i = 0; i < SLOT_COUNT; i++) {
        if (mSlots[i].mEmpty) {
            mSlots[i].mWait->ClearFlag4();
        } else {
            mSlots[i].mProfile->ClearFlag4();
            if (mState != 9 && mState != 8) {
                mSlots[i].mFace->ClearFlag4();
            }
            if (mState != 8 && mState != 9) {
                mSlots[i].mBalloon->ClearFlag4();
                mSlots[i].mBalloon2->ClearFlag4();
            }
            PlayerInfo* player = lbl_8087F610->FindPlayer(lbl_8087F628->GetMemberId(i));
            if (player != 0 && player->mUnk0D0_80 == 1 && player->mReady == 1) {
                mSlots[i].mReady->ClearFlag4();
                atn::Color color = mSlots[i].mFace->GetColor("face1");
                mSlots[i].mReady->SetVColor("col0001", color.ToArgb());
            }
        }
    }
}

void D2AMpMenuLobby::fn_804C0EA4() {
    fn_804C0A40();
    fn_804C1634();
    mInfoStart->ClearFlag4();
    mFaceSelect->ClearFlag4();
    // The texts leave out two characters.
    int chara = mChara;
    if (chara > 21) {
        chara -= 2;
    } else if (chara > 11) {
        chara -= 1;
    }
    if (lbl_8087F588->mUnk4C == 0) {
        if (chara >= 0) {
            lbl_8087F580->fn_804A3C24(lbl_8087F86C->GetText(chara + 179), 0);
        } else {
            lbl_8087F580->fn_804A3C24(lbl_8087F86C->GetText(201), 0);
        }
    }
}

// The help text while the player waits.
void D2AMpMenuLobby::fn_804C0F88() {
    bool isHost = fn_804EB1B0(lbl_8087F610) != 0;

    if (lbl_8087F588->mUnk4C == 0) {
        bool allReady = false;
        if (lbl_8087F628->GetUnkC215()) {
            if (fn_804EB270(lbl_8087F610, 0) == 1) {
                allReady = true;
            }
        } else {
            int count = 0;
            if (fn_804EB270(lbl_8087F610, &count) && lbl_8087F628->GetMemberNum() > 1 &&
                count == lbl_8087F628->GetMemberNum()) {
                allReady = true;
            }
        }
        if (mHelpTime < 120 || lbl_8087F59C->mUnkC4 == 2) {
            if (allReady == true) {
                if (isHost) {
                    if (mWaitTime > 0) {
                        lbl_8087F580->fn_804A5D34(0, lbl_8087F86C->GetText(210), L"", L"");
                    } else {
                        lbl_8087F580->fn_804A5D34(0, lbl_8087F86C->GetText(203), L"", L"");
                        mInfoStart->ClearFlag4();
                    }
                } else if (fn_804FC014(lbl_8087F610)) {
                    lbl_8087F580->fn_804A5D34(0, lbl_8087F86C->GetText(210), L"", L"");
                } else {
                    wchar_t text[256] = {0};
                    const ManagerMP::Player* host = lbl_8087F628->GetMember(lbl_8087F628->GetHostId());
                    if (host != 0) {
                        atn::swprintf(text, lbl_8087F86C->GetText(204), host->mName);
                        lbl_8087F580->fn_804A5D34(0, text, L"", L"");
                    }
                }
            } else {
                lbl_8087F580->fn_804A5D34(0, lbl_8087F86C->GetText(202), L"", L"");
            }
        } else {
            lbl_8087F580->fn_804A3C24(lbl_8087F86C->GetText(225), 0);
        }
        if (!isHost) {
            mHelpTime++;
            if (mHelpTime > 240) {
                mHelpTime = 0;
            }
        }
    } else {
        mHelpTime = 0;
    }
    fn_804C0A40();
    fn_804C1634();
    mInfoStart->ClearFlag4();
}

// The choice of the map.
void D2AMpMenuLobby::fn_804C1370() {
    atn::D2ARect rect;
    char name[64] = {0};
    int count = 0;

    mMapLogo->ClearFlag4();
    mMapBase->ClearFlag4();
    atn::D2A_Task* list = lbl_8087F610->mMode540 != 2 ? mMapList9 : mMapList5;
    list->ClearFlag4();
    mMapBase->GetVars().SetVariableColor("col0005", 128.0f, 0);
    if (lbl_8087F580 == 0) {
        return;
    }
    if (list->GetTimer() < 2.0f) {
        return;
    }
    sprintf(name, "message_list%02d", mMapCursor + 1);
    rect = list->GetRect(name);
    rect.mField08 = 2.56f;
    rect.mField0C = 0.24f;
    rect.mField10 = -10.0f;
    lbl_8087F580->fn_804A53D4(0, 0, &rect, mState == 7);
    for (int i = 0; i < MAP_COUNT; i++) {
        if (mMaps[i] != -1) {
            sprintf(name, "message_list%02d", i + 1);
            rect = list->GetRect(name);
            rect.mField00 += 15.0f;
            rect.mField04 += 6.0f;
            unsigned int color = 0xFF888888;
            if (mMapVoted[i]) {
                color = 0xFFFFFFFF;
            }
            atn::DrawHelper::GetInstance()->DrawFontU(
                rect.mField00, rect.mField04, -10.0f, 17.0f, 17.0f,
                fn_804FA7CC(lbl_8087F610, lbl_8087F610->mMode540, mMaps[i]), color, true, 1, 0.0f, false, 0, 0.0f, 0.0f,
                0xFF000000);
            count++;
        }
    }
    fn_804C28A0(count);
}

// The messages in the balloons.
void D2AMpMenuLobby::fn_804C1634() {
    atn::D2ARect rect;
    float fade = 0.05f;
    float speed = 1.5f;
    float width = 220.0f;

    for (int i = 0; i < SLOT_COUNT; i++) {
        if (mSlots[i].mTextTime) {
            mSlots[i].mScrollTime++;
            float offset = mSlots[i].mScrollTime < 30.0f ? 0.0f : (mSlots[i].mScrollTime - 30.0f) * speed;
            if (mSlots[i].mTextType == 0) {
                rect = mSlots[i].mBalloon->GetRect("message_0007");
            } else {
                rect = mSlots[i].mBalloon2->GetRect("message_0007");
            }
            rect.mField00 += 2.0f;
            atn::DrawHelper::GetInstance()->fn_80061AE4(rect.mField00 - offset, rect.mField04, -10.0f, 14.0f, 12.0f,
                                                    mSlots[i].mText, 0xFFFFFFFF, true, 1, 0.0f, false, 1, 1.0f, 1.0f,
                                                    0xFF000000, rect.mField00 - width * fade, width, fade);
            if (offset > atn::Font::instance_->GetFontSizeUnicode(17.0f, mSlots[i].mText, true, 1, 0.0f)) {
                mSlots[i].mScrollTime = 0;
            }
        }
    }
}

// Fills the slots from the players.
void D2AMpMenuLobby::fn_804C18A8() {
    const ManagerMP::Player* host = lbl_8087F628->GetMember(lbl_8087F628->GetHostId());
    wchar_t text[64] = {0};
    int mode = lbl_8087F59C->mUnkC4;

    for (int i = 0; i < SLOT_COUNT; i++) {
        if (i >= lbl_8087F628->GetMemberNum()) {
            mSlots[i].mEmpty = 1;
            mSlots[i].mTeam = 0;
            mSlots[i].mTextTime = 0;
            mSlots[i].mScrollTime = 0;
            atn::D2A_Task::Play(mSlots[i].mWait, 1.0f, 0);
            atn::D2A_Task::Stop(mSlots[i].mProfile);
            atn::D2A_Task::Stop(mSlots[i].mFace);
            atn::D2A_Task::Stop(mSlots[i].mBalloon);
            atn::D2A_Task::Stop(mSlots[i].mBalloon2);
            atn::D2A_Task::Stop(mSlots[i].mReady);
            continue;
        }
        unsigned char id = lbl_8087F628->GetMemberId(i);
        const ManagerMP::Player* member = lbl_8087F628->GetMember(id);
        PlayerInfo* player = lbl_8087F610->FindPlayer(id);
        // The original does not use the result.
        fn_805075C8(&lbl_8087F610->mUnk610, member != 0 ? member->mUnk30 : 0);
        if (player == 0) {
            mSlots[i].mEmpty = 1;
            mSlots[i].mTeam = 0;
            atn::D2A_Task::Play(mSlots[i].mWait, 1.0f, 0);
            atn::D2A_Task::Stop(mSlots[i].mProfile);
            atn::D2A_Task::Stop(mSlots[i].mFace);
            atn::D2A_Task::Stop(mSlots[i].mBalloon);
            atn::D2A_Task::Stop(mSlots[i].mBalloon2);
            atn::D2A_Task::Stop(mSlots[i].mReady);
            continue;
        }
        if (mode == 2 || mode == 3) {
            mSlots[i].mTeam = 2;
        } else {
            mSlots[i].mTeam = player->mTeam;
        }
        mSlots[i].mEmpty = 0;
        int chara = player->mCharaId;
        int map = player->mMapVote;
        if (map >= fn_804EA5E0(lbl_8087F610, lbl_8087F610->mMode540)) {
            map = fn_804EA5E0(lbl_8087F610, lbl_8087F610->mMode540);
        }
        if (player->mUnk0D0_40 == 1) {
            mMySlot = i;
            chara = mChara;
            map = mMapVote;
            if (mState == 4) {
                mSlots[mMySlot].mProfile->GetVars().SetVariablePos("pos0010_01(1)(1)", 0.0f, 4);
                mSlots[mMySlot].mProfile->GetVars().SetVariablePos("pos0011_01(1)", 0.0f, 4);
            }
        } else {
            mSlots[i].mProfile->GetVars().SetVariablePos("pos0010_01(1)(1)", 200.0f, 4);
            mSlots[i].mProfile->GetVars().SetVariablePos("pos0011_01(1)", 200.0f, 4);
            mSlots[i].mProfile->GetVars().SetVariableColor("col0003(1)", 0.0f, 0);
            mSlots[i].mProfile->GetVars().SetVariableColor("col0004(1)", 0.0f, 0);
        }

        if (wcscmp(member->mName, L"") == 0) {
            mSlots[i].mProfile->GetVars().SetVariableString("string0027(2)", lbl_8087F86C->GetText(205));
            mSlots[i].mProfile->GetVars().SetVariableString("string0007(1)(1)", L"");
            mSlots[i].mProfile->GetVars().SetVariableString("string0001(1)(1)", L"");
            mSlots[i].mProfile->GetVars().SetVariableString("string0001(1)", L"");
            mSlots[i].mFace->GetVars().SetVariableFloat("patternIndex", 0.0f);
        } else {
            mSlots[i].mProfile->GetVars().SetVariableString("string0027(2)", member->mName);
            const CharaIdTable* table = db::GetCharaIdTableFromCharaId(chara + 700000);
            if (chara == -1) {
                atn::swprintf(text, lbl_8087F86C->GetText(42));
            } else if (0 <= chara && chara < 26) {
                atn::swprintf(text, table->mName);
            } else {
                atn::swprintf(text, table != 0 ? table->mName : L"");
            }
            mSlots[i].mProfile->GetVars().SetVariableString("string0007(1)(1)", text);
            mSlots[i].mProfile->GetVars().SetVariableString("string0001(1)(1)",
                                                            fn_804FA890(lbl_8087F610, member->mUnk30));
            mSlots[i].mProfile->GetVars().SetVariableString(
                "string0001(1)", fn_804FA7CC(lbl_8087F610, lbl_8087F610->mMode540, map));
            int pattern = table != 0 ? table->mUnk2C : 0;
            mSlots[i].mFace->GetVars().SetVariableFloat("patternIndex", pattern);
            mSlots[i].mFace->GetVars().SetVariableColor("col0006", pattern == 0 ? 255 : 0, 0);
        }
        if (member == host) {
            mSlots[i].mProfile->GetVars().SetVariableColor("col0001", 180.0f, 3);
            mSlots[i].mProfile->GetVars().SetVariableColor("col0027", 180.0f, 3);
        } else {
            mSlots[i].mProfile->GetVars().SetVariableColor("col0001", 255.0f, 3);
            mSlots[i].mProfile->GetVars().SetVariableColor("col0027", 255.0f, 3);
        }
        mSlots[i].mFace->GetVars().SetVariableFloat("drawFlg1", mode == 1 ? 1 : 0);
        if (mode == 1) {
            unsigned int color = 0xFFFFFFFF;
            if (mSlots[i].mTeam == 2) {
                color = 0xFF0096FF;
            } else if (mSlots[i].mTeam == 1) {
                color = 0xFFFF0000;
            }
            mSlots[i].mFace->SetVColor("col0002(1)", color);
        }
        atn::D2A_Task::Play(mSlots[i].mProfile, 1.0f, 0);
        atn::D2A_Task::Play(mSlots[i].mFace, 1.0f, 0);
        atn::D2A_Task::Play(mSlots[i].mReady, 1.0f, 0);
        mSlots[i].mProfile->SetTimer(mSlots[i].mProfile->GetLastFrame());
        atn::D2A_Task::Stop(mSlots[i].mWait, mSlots[i].mWait->GetLastFrame());
    }
}

void D2AMpMenuLobby::fn_804C2260(int time) {
    mMapTime = time;
}

// Shows the seconds until the start; the last 30 are red.
void D2AMpMenuLobby::fn_804C2268(int seconds) {
    mRaidTime->fn_801F4CB4("string0100(1)", seconds, 0);
    mRaidTime->GetVars().SetVariableColor("col0100", 255.0f, 1);
    mRaidTime->GetVars().SetVariableColor("col0100", seconds <= 30 ? 0 : 255, 2);
    mRaidTime->GetVars().SetVariableColor("col0100", seconds <= 30 ? 0 : 255, 3);
    if (mState != 0) {
        atn::D2A_Task::Play(mRaidTime, seconds == 0 ? -1 : 1, 0);
    }
}

// Collects the maps the players voted for; the host draws one of them.
void D2AMpMenuLobby::fn_804C23E4() {
    int count = 0;
    for (unsigned int i = 0; i < MAP_COUNT; i++) {
        if ((int)i < fn_804EA5E0(lbl_8087F610, lbl_8087F610->mMode540)) {
            mMaps[i] = i;
        } else {
            mMaps[i] = -1;
        }
        mMapVoted[i] = 0;
    }
    for (int i = 0; i < lbl_8087F628->GetMemberNum(); i++) {
        PlayerInfo* player = lbl_8087F610->FindPlayer(lbl_8087F628->GetMemberId(i));
        if (player != 0 && player->mUnk0D0_80 == 1) {
            unsigned int map = player->mMapVote;
            if (map != fn_804EA5E0(lbl_8087F610, lbl_8087F610->mMode540) && mMapVoted[map] == 0) {
                mMapVoted[map] = 1;
                count++;
            }
        }
    }
    if (count <= 0) {
        for (unsigned int i = 0; i < MAP_COUNT; i++) {
            mMapVoted[i] = 1;
        }
        count = fn_804EA5E0(lbl_8087F610, lbl_8087F610->mMode540);
    }

    if (count == 1) {
        mMapTimeEnd = 1;
        for (int i = 0; i < MAP_COUNT; i++) {
            if (mMapVoted[i]) {
                Manager2* manager = lbl_8087F610;
                fn_804EA538(manager, mMaps[i], fn_804EB1B0(manager));
                fn_804EB874(lbl_8087F610)->mMapNumber = mMaps[i];
                fn_804C2994(mMaps[i]);
                break;
            }
        }
    } else {
        mMapTimeEnd = 60;
        int number = 0;
        if (fn_804EB1B0(lbl_8087F610)) {
            int skip = rand() % count;
            for (int i = 0; i < MAP_COUNT; i++) {
                if (mMapVoted[i]) {
                    if (skip <= 0) {
                        number = i;
                        break;
                    }
                    skip--;
                }
            }
            fn_804EB874(lbl_8087F610)->mMapNumber = number;
        } else {
            PlayerInfo* host = lbl_8087F610->FindPlayer(lbl_8087F628->GetHostId());
            if (host != 0) {
                number = host->mMapNumber;
            }
        }
        Manager2* manager = lbl_8087F610;
        fn_804EA538(manager, mMaps[number], fn_804EB1B0(manager));
        fn_804C2994(mMaps[number]);
    }
}

// Runs the cursor over the voted maps until the time is up.
void D2AMpMenuLobby::fn_804C28A0(int count) {
    if (mState == 7) {
        int start = mMapCursor;
        do {
            mMapCursor = (mMapCursor + 1) % count;
        } while (!mMapVoted[mMapCursor] && start != mMapCursor);
        if (mMapTimeEnd <= mMapTime) {
            mMapCursor = lbl_8087F610->mUnk55C;
            fn_804C2994(mMaps[mMapCursor]);
            mMapDecided = 1;
            mNextState = 9;
            fn_80117228(1);
            fn_804BC628(8);
        } else {
            mMapTime++;
            fn_80117228(3);
        }
    }
}

// Shows the picture of a map.
void D2AMpMenuLobby::fn_804C2994(int map) {
    const int pictures[9] = {0, 0, 1, 0, 0, 0, 2, 0, 0};
    const int raidPictures[5] = {0, 0, 0, 0, 2};
    mMapPicture = lbl_8087F59C->mUnkC4 == 2 ? raidPictures[map] : pictures[map];

    const char* names[3] = {"draw1", "draw2", "draw3"};
    for (int i = 0; i < 3; i++) {
        if (i == mMapPicture) {
            mMapBase->GetVars().SetVariableFloat(names[i], 1.0f);
        } else {
            mMapBase->GetVars().SetVariableFloat(names[i], 0.0f);
        }
    }
    if (lbl_8087F610->mUnk514 != 0) {
        int value = fn_804E4A24(lbl_8087F610);
        mMapBase->GetVars().SetVariableColor("col0002(1)", value >= 407000 ? 0 : 255, 0);
        mMapBase->GetVars().SetVariableColor("col0009(1)", value >= 407000 ? 0 : 255, 0);
        mMapBase->GetVars().SetVariableFloat("ruriXposCorrection", value >= 407000 ? -100 : 0);
    }
}

// Whether a player has left the lobby (his two bits are 0); always 0 on the host.
int D2AMpMenuLobby::fn_804C2C14() {
    if (fn_804EB1B0(lbl_8087F610)) {
        return 0;
    }
    for (int i = 0; i < lbl_8087F628->GetMemberNum(); i++) {
        PlayerInfo* player = lbl_8087F610->FindPlayer(lbl_8087F628->GetMemberId(i));
        if (player != 0 && player->mUnk0D0_80 == 1 && player->mUnk0D2 == 0) {
            return 1;
        }
    }
    return 0;
}

// Opens the balloon of a player.
void D2AMpMenuLobby::fn_804C2D5C(const PlayerInfo* player, const wchar_t* text, int time, int type) {
    int index = lbl_8087F628->GetMemberIndex(player->mId);
    if (index < 0 || SLOT_COUNT <= index) {
        return;
    }
    if (type == 0) {
        mSlots[index].mBalloon->GetVars().SetVariableString("string0007(1)", L"");
        mSlots[index].mBalloon->SetTimer(0.0f);
    } else {
        mSlots[index].mBalloon2->GetVars().SetVariableString("string0007(1)", L"");
        mSlots[index].mBalloon2->SetTimer(0.0f);
    }
    mSlots[index].mTextTime = time > 0 ? time + 30 : 90;
    mSlots[index].mScrollTime = 0;
    mSlots[index].mTextType = type;
    atn::swprintf(mSlots[index].mText, text);
    if (type == 0) {
        atn::D2A_Task::Play(mSlots[index].mBalloon, 1.0f, 0);
        atn::D2A_Task::Stop(mSlots[index].mBalloon2);
    } else {
        atn::D2A_Task::Play(mSlots[index].mBalloon2, 1.0f, 0);
        atn::D2A_Task::Stop(mSlots[index].mBalloon);
    }
}

void D2AMpMenuLobby::fn_804C2F98() {
    DeleteTask();
}

// 1 once the start of the game is decided.
int D2AMpMenuLobby::fn_804C2F9C() {
    return mState == 7 || mState == 8 || mState == 10;
}

}  // namespace MP

MP::D2AMpMenuLobby* lbl_8087F5C4;
int lbl_8087F5C8;
