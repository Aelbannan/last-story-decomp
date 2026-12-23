#include "GameUI.h"

#include <algorithm>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#include "AIManager.h"
#include "Arms.h"
#include "BattleCharaTask.h"
#include "BattleTask.h"
#include "CharaTask.h"
#include "ChaseManager.h"
#include "Config.h"
#include "EnemyManager.h"
#include "Event/Manager.h"
#include "FriendManager.h"
#include "GameMessageWindow.h"
#include "GameScene.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "GameTextMessageWindow.h"
#include "HomeButtonMenu.h"
#include "Inventory.h"
#include "MP/Manager2.h"
#include "MemoryTag.h"
#include "PlayerManager.h"
#include "SetConfig.h"
#include "SkillEffect.h"
#include "SkillEffectManager.h"
#include "TacView.h"
#include "TeamAIManager.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/Font.h"
#include "atn/GraphicsDevice.h"
#include "atn/MatrixUtil.h"
#include "atn/Mindows.h"
#include "atn/MindowsFolder.h"
#include "atn/Pad.h"
#include "atn/RenderConfig.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/Sphere.h"
#include "atn/StringUtil.h"
#include "chr/ControlWall.h"
#include "db/CharaParam.h"
#include "db/Growth.h"
#include "db/Item.h"
#include "db/Skill.h"
#include "gs/ScenePoint.h"
#include "std/pair.h"

// Creates the window for the texts. The name is unknown.
extern "C" {
GameTextMessageWindow* fn_803B612C(atn::Task* parent);
void fn_803B6970(GameTextMessageWindow* window, GameMessage* message, int a, float b);
void fn_803B6C88(GameTextMessageWindow* window, int a);
void fn_803B78E8(GameTextMessageWindow* window);
const wchar_t* fn_802168BC(int place);  // its name
int fn_80216908(int place);             // its type
// Splits a text into lines.
void fn_800E0000(std::vector<std::wstring>* lines, const wchar_t* text, float width, float size, int a, int b, float c,
                 int d);
}

extern HomeButtonMenu* lbl_8087F4E8;  // its instance, created by 0x804405F8

void fn_803E6D4C(atn::D2A_TaskInstanceFBig* task, const CharaParam* param);
void fn_803E746C(atn::D2A_TaskInstanceFBig* task, int job);

GameUI* GameUI::instance_;

// Debug label "ChantTimeHalf": the times of the spells are shown in seconds of 60 instead of 30 frames.
static int sChantTimeHalf;

// Colours of the icons; the names are the labels of the debug folder.
static atn::Color sJobSoldier(1.0f, 217.0f / 255.0f, 51.0f / 255.0f, 0.0f);
static atn::Color sJobMagic(230.0f / 255.0f, 46.0f / 255.0f, 46.0f / 255.0f, 0.0f);
static atn::Color sJobHealer(125.0f / 255.0f, 125.0f / 255.0f, 125.0f / 255.0f, 0.0f);
static atn::Color sJobReverser(197.0f / 255.0f, 80.0f / 255.0f, 254.0f / 255.0f, 0.0f);
static atn::Color sJobArcher(197.0f / 255.0f, 80.0f / 255.0f, 254.0f / 255.0f, 0.0f);
static atn::Color sJobOthers(153.0f / 255.0f, 153.0f / 255.0f, 153.0f / 255.0f, 0.0f);
static atn::Color sJobGuard(125.0f / 255.0f, 125.0f / 255.0f, 125.0f / 255.0f, 0.0f);
static atn::Color sAttrFire(1.0f, 60.0f / 255.0f, 15.0f / 255.0f, 0.0f);
static atn::Color sAttrIce(10.0f / 255.0f, 10.0f / 255.0f, 1.0f, 0.0f);
static atn::Color sAttrForest(51.0f / 255.0f, 1.0f, 102.0f / 255.0f, 0.0f);
static atn::Color sAttrHoly(250.0f / 255.0f, 240.0f / 255.0f, 130.0f / 255.0f, 0.0f);
static atn::Color sAttrWind(167.0f / 255.0f, 248.0f / 255.0f, 1.0f, 0.0f);
static atn::Color sAttrDark(102.0f / 255.0f, 26.0f / 255.0f, 153.0f / 255.0f, 0.0f);
static atn::Color sAttrStar(153.0f / 255.0f, 27.0f / 255.0f, 27.0f / 255.0f, 0.0f);
static atn::Color sAttrBack(1.0f, 1.0f, 1.0f, 0.0f);
static atn::Color sAttrBack2(25.0f / 255.0f, 25.0f / 255.0f, 25.0f / 255.0f, 0.0f);

// Sounds of the bits of GameUI::mUnk2660.
static const char* const sSoundNames[] = {
    "SE_UI001_012", "SE_UICOM_004", "SE_UICOM_001", "SE_UICOM_021", "SE_UICOM_026", "SE_UICOM_027", "SE_UI001_025",
    "SE_UI001_022", "SE_UI001_023", "SE_UI001_018", "SE_UI001_018", "SE_UI001_018", "SE_UI001_110", "SE_UI001_008",
};

// Seconds that a spell still takes, rounded up. The next two names are descriptive.
int fn_803CE854(int time) {
    if (sChantTimeHalf) {
        return time / 60 + 1;
    }
    return time / 30 + 1;
}

// Frame of the clock for the rest of the second.
int fn_803CE8A8(int time) {
    if (sChantTimeHalf) {
        return time % 60 / 2;
    }
    return time % 30;
}

// Order of the own side: by the type of the player, those without a type come last.
struct ComparePlayerInfo {
    bool operator()(const GameUI::PlayerInfo* a, const GameUI::PlayerInfo* b) const {
        int typeA = db::GetPlayerTypeFromCharaId(a->mChara->mCharaId);
        int typeB = db::GetPlayerTypeFromCharaId(b->mChara->mCharaId);
        if (typeA < 0 && typeB >= 0) {
            return false;
        }
        if (typeA >= 0 && typeB < 0) {
            return true;
        }
        if (typeA < 0 && typeB < 0) {
            return a->mChara->mCharaId < b->mChara->mCharaId;
        }
        return typeA < typeB;
    }
};

GameUI* GameUI::SetTask(atn::Task* parent) {
    if (parent != 0 && instance_ == 0) {
        instance_ = new (MEMORY_TAG_1, "", "", 0) GameUI(parent);
    }
    return instance_;
}

GameUI::GameUI(atn::Task* parent)
    : Task(parent), mUnk48(0.0f), mUnk4C(-1.0f), mUnk834(0), mUnkD84(0), mUnkD88(0), mUnkD8C(0), mUnkDB0(0),
      mUnkDC8(0), mUnk1118(0), mWeakpointOpen(0), mWeakpointLoop(0), mWeakpointText(0), mUnk114C(0), mUnk1150(0),
      mUnk1154(0), mUnk1170(0), mUnk15B4(0), mUnk15B8(0), mUnk253C(0), mUnk2540(0), mMagic3(0), mUnk255C(-1),
      mUnk2560(0.0f), mTownOpen(0), mTownOpen2(0), mTownLoop(0), mUnk2638(0), mUnk2658(0), mUnk265C(0), mUnk2660(0), mAccessIconSizeMin(1.0f),
      mAccessIconSizeMax(0.07f), mAccessIconDistMin(5.0f), mAccessIconDistMax(3000.0f),
      mCommandF(128.0f / 255.0f, 128.0f / 255.0f, 128.0f / 255.0f, 1.0f),
      mCommandB(10.0f / 255.0f, 10.0f / 255.0f, 128.0f / 255.0f, 1.0f),
      mWindF(128.0f / 255.0f, 128.0f / 255.0f, 128.0f / 255.0f, 1.0f),
      mWindB(10.0f / 255.0f, 10.0f / 255.0f, 1.0f, 1.0f),
      mEnHealF(0.0f, 0.0f, 0.0f, 1.0f),
      mEnHealB(19.0f / 255.0f, 59.0f / 255.0f, 23.0f / 255.0f, 1.0f),
      mFrHealB(220.0f / 255.0f, 220.0f / 255.0f, 200.0f / 255.0f, 1.0f),
      mFrFlameB(250.0f / 255.0f, 150.0f / 255.0f, 90.0f / 255.0f, 1.0f),
      mFrFreezeB(140.0f / 255.0f, 170.0f / 255.0f, 220.0f / 255.0f, 1.0f),
      mFrForestB(60.0f / 255.0f, 100.0f / 255.0f, 70.0f / 255.0f, 1.0f),
      mFrHolyB(250.0f / 255.0f, 240.0f / 255.0f, 130.0f / 255.0f, 1.0f),
      mUnk2728(1.0f, 180.0f / 255.0f, 0.0f, 0.0f),
      mUnk2738(0.0f, 180.0f / 255.0f, 80.0f / 255.0f, 0.0f),
      mUnk2748(1.0f, 100.0f / 255.0f, 100.0f / 255.0f, 0.0f),
      mUnk2758(90.0f / 255.0f, 90.0f / 255.0f, 90.0f / 255.0f, 0.0f),
      mUnk2768(50.0f / 255.0f, 20.0f / 255.0f, 90.0f / 255.0f, 0.0f),
      mUnk2778(150.0f / 255.0f, 100.0f / 255.0f, 200.0f / 255.0f, 0.0f),
      mOnCursor(1.0f, 1.0f, 1.0f, 0.0f),
      mOnCursorShadow(85.0f / 255.0f, 112.0f / 255.0f, 206.0f / 255.0f, 1.0f) {
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 5; j++) {
            mIconInfos[i].mAnim[j] = 0;
        }
    }
    mOneshotParams.clear();

    mBossFrame = 0;
    for (int i = 0; i < 4; i++) {
        mBossHp[i] = 0;
    }
    mHpHeal = 0;
    mEnemyHealPopups.clear();
    mUnkDCC = 1;
    mUnkDD0 = 0.0f;
    for (int i = 0; i < 32; i++) {
        mOverlookInfo[i] = 0;
        mUnkF94[i] = 0;
        mUnk1014[i] = i;
    }
    for (int i = 0; i < 8; i++) {
        mOverlookSkill[i] = 0;
        mUnk10D4[i] = 0;
    }
    mCursor = 0;
    for (int i = 0; i < 8; i++) {
        mHp[i] = 0;
        mHpShine[i] = 0;
    }
    mUnk5B8 = 0;
    for (int i = 0; i < 16; i++) {
        for (int j = 0; j < 5; j++) {
            mHate[i][j] = 0;
        }
    }
    for (int i = 0; i < 6; i++) {
        mPointDown[i] = 0;
    }
    for (int i = 0; i < 2; i++) {
        mLeverOpen[i] = 0;
        mLeverLoop[i] = 0;
    }
    mUnk724 = 0;
    mUnk728 = 0;
    mEventButtonLoop = 0;
    mEventButton = 0;
    mUnk734 = 0;
    mUnk738 = 0;
    for (int i = 0; i < 12; i++) {
        mObjectLock[i] = 0;
    }
    mAspectEvent = 0;
    mObjectLockHit = 0;
    mTargetLockInfos.clear();
    mButtonROpen = 0;
    mButtonRClose = 0;
    mButtonArrow = 0;
    mButtonLOpen = 0;
    mButtonLClose = 0;
    for (int i = 0; i < 2; i++) {
        mReactionOpen[i] = 0;
        mReactionLoop[i] = 0;
        mReactionShine[i] = 0;
        mReactionArrow[i] = 0;
    }
    mUnk834 = 0;
    mSlashShine = 0;
    mUnk85C.clear();
    mLeverRotate = 0;
    mPointSlash = 0;
    for (int i = 0; i < 4; i++) {
        mPointSlashes[i] = 0;
    }
    mUnk874 = 0;
    for (int i = 0; i < 4; i++) {
        mUnk878[i] = 0;
    }
    mUnk838 = 0;
    mUnk263C = 0;
    mUnk2640 = 0;
    mNewFlashCount = 0;
    mNewFlashCountMax = 5;
    mNewFlashInfinity = 0;
    mRotateRing = 0;
    mUnk10FC = 0;
    mUnk1100 = 64.0f;
    mReplay[REPLAY_OPEN] = 0;
    mReplay[REPLAY_WAIT] = 0;
    mReplay[REPLAY_SHAKE_OPEN] = 0;
    mReplay[REPLAY_SHAKE_WAIT] = 0;
    mReplay[REPLAY_ON] = 0;
    mReplay[REPLAY_LOOP] = 0;
    mReplay[REPLAY_LOOP_OPEN] = 0;
    mReplay[REPLAY_REMAIN] = 0;
    for (int i = 0; i < 4; i++) {
        mReplay[REPLAY_REMAIN_LIST + i] = 0;
    }
    for (int i = 0; i < 8; i++) {
        mAccessPointAnimes[i].mOpen = 0;
        mAccessPointAnimes[i].mLoop = 0;
    }
    mUnkD6C = 0;
    mMapName = 0;
    mUnk2644 = 0;
    mUnk2648 = 0;
    mUnk264C = 45;
    mUnk2650 = 0;
    mResultLvUp = 0;
    mResultNewSkill = 0;
    mUnk110C = 0;
    mResultParamOpen = 0;
    mResultParamLoop = 0;
    mUnk1120 = 0;
    mUnk1124 = 0;
    mUnk1128 = 0;
    mUnk1130.clear();
    mUnk2544 = 0;
    mUnk2548 = 0;
    mItemPop = 0;
    mItemAtari = 0;
    mUnkA8C = 0;
    for (int i = 0; i < 10; i++) {
        mMagicPoint[i] = 0;
        mMagicSpeed[i] = 0;
        mMagicPointGiga[i] = 0;
    }
    mInfoBar = 0;
    memset(mUnk2550, 0, sizeof(mUnk2550));
    mCircleBreak = 0;
    mDiffuseParams.clear();
    mBarrierParams.clear();
    for (int i = 0; i < 4; i++) {
        mShield[i] = 0;
    }
    mUnk2620 = 0;
    mUnk2624 = 0;
    mLockOn = 0;
    mMusic = 0;
    mArenaClear = 0;
    mAccessPoints.clear();
    fn_803CF74C();
}

void GameUI::fn_803CF740() {
    mAccessPoints.clear();
}

void GameUI::fn_803CF74C() {
    mAccessPoint.Clear();
    mUnkD3C = 0;
}

GameUI::~GameUI() {
    instance_ = 0;
}

bool GameUI::Query() {
    if (IsChildTaskAllQueried()) {
        fn_803CFC78();
        return true;
    }
    return false;
}

void GameUI::LoopExecute() {
    fn_803E668C();

    if (mSeekShine != 0 && !mSeekShine->IsFreezeTask() && GameTask::GetInstance() != 0 &&
        GameTask::GetInstance()->mUnk10D8 != 0 && GameTask::GetInstance()->mUnk10D8->IsQueriedTask() &&
        GameTask::GetInstance()->mUnk10D8->fn_803CC900() > 0) {
        if (mUnk265C == 0) {
            if (mSeekShine->GetTimer() >= 4.0f) {
                atn::SE::Play(sSoundNames[4], 0.6f, 0, -1);
                mUnk265C++;
            }
        } else if (mUnk265C % 2 == 1) {
            if (mSeekShine->GetTimer() < 4.0f) {
                mUnk265C = (mUnk265C + 1) % 14;
            }
        } else if (mUnk265C % 2 == 0) {
            if (mSeekShine->GetTimer() >= 4.0f) {
                mUnk265C = (mUnk265C + 1) % 14;
            }
        }
    } else if (mSeekShineOpen == 0 || mSeekShineOpen->IsFreezeTask()) {
        mUnk265C = 0;
    }

    for (EnemyHealPopup* popup = mEnemyHealPopups.begin(); popup != mEnemyHealPopups.end();) {
        popup->mFrame++;
        if (mHpHeal == 0 || popup->mFrame >= mHpHeal->GetLastFrame()) {
            popup->mValue = 0;
            popup->mChara = 0;
            mEnemyHealPopups.erase(popup);
        } else {
            popup++;
        }
    }

    if (mUnk2660 != 0) {
        for (int i = 0; i < 14; i++) {
            unsigned int mask = 1 << i;
            if ((mUnk2660 & mask) == mask) {
                float volume = 1.0f;
                if (i == 4) {
                    volume = 0.6f;
                } else if (i == 13) {
                    volume = 2.0f;
                }
                atn::SE::Play(sSoundNames[i], volume, 0, -1);
                mUnk2660 &= ~mask;
            }
        }
    }
}

void GameUI::Draw() {}

void GameUI::fn_803CFC78() {
    atn::MindowsFolder* folder = mMindowsFolder.CreateFolder("GameUI");
    folder->AddBool("ChantTimeHalf", &sChantTimeHalf, 0, 0);
    folder->AddColorRGB("Job_Soldier", &sJobSoldier, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddColorRGB("Job_Magic", &sJobMagic, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddColorRGB("Job_Healer", &sJobHealer, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddColorRGB("Job_Reverser", &sJobReverser, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddColorRGB("Job_Archer", &sJobArcher, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddColorRGB("Job_Others", &sJobOthers, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddColorRGB("Job_Guard", &sJobGuard, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddColorRGB("Attr_Fire", &sAttrFire, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddColorRGB("Attr_Ice", &sAttrIce, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddColorRGB("Attr_Forest", &sAttrForest, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddColorRGB("Attr_Wind", &sAttrWind, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddColorRGB("Attr_Holy", &sAttrHoly, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddColorRGB("Attr_Dark", &sAttrDark, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddColorRGB("Attr_Star", &sAttrStar, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddColorRGB("Attr_Back", &sAttrBack, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddColorRGB("Attr_Back2", &sAttrBack2, 0.0f, 1.0f, 1.0f, 0, 0);

    atn::MindowsFolder* cursor = folder->AddFolder("TacviewCursor");
    cursor->AddColorRGB("WindF", &mWindF, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->AddColorRGB("WindB", &mWindB, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->AddColorRGB("CommandF", &mCommandF, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->AddColorRGB("CommandB", &mCommandB, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->AddColorRGB("EnHealF", &mEnHealF, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->AddColorRGB("EnHealB", &mEnHealB, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->AddColorRGB("FrHealB", &mFrHealB, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->AddColorRGB("FrFlameB", &mFrFlameB, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->AddColorRGB("FrFreezeB", &mFrFreezeB, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->AddColorRGB("FrForestB", &mFrForestB, 0.0f, 1.0f, 1.0f, 0, 0);
    cursor->AddColorRGB("FrHolyB", &mFrHolyB, 0.0f, 1.0f, 1.0f, 0, 0);

    folder->AddInt("NewFlashCount", &mNewFlashCount, 0, 999, 1, 0, 0);
    folder->AddInt("NewFlashCountMax", &mNewFlashCountMax, 0, 999, 1, 0, 0);
    folder->AddBool("NewFlashInfinity", &mNewFlashInfinity, 0, 0);
    folder->AddColorRGB("OnCursor", &mOnCursor, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddColorRGB("OnCursorShadow", &mOnCursorShadow, 0.0f, 1.0f, 1.0f, 0, 0);
    folder->AddFloat("AccessIconSizeMin", &mAccessIconSizeMin, 0.0f, 1.0f, 0.01f, 0, 0);
    folder->AddFloat("AccessIconSizeMax", &mAccessIconSizeMax, 0.0f, 1.0f, 0.01f, 0, 0);
    folder->AddFloat("AccessIconDistMin", &mAccessIconDistMin, 0.0f, 100000.0f, 0.01f, 0, 0);
    folder->AddFloat("AccessIconDistMax", &mAccessIconDistMax, 0.0f, 100000.0f, 0.01f, 0, 0);
}

void GameUI::fn_803D022C() {
    mPlayer.mHpmp = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_player_hpmp.d2a");
    mPlayer.mHpmp->SetTaskPause(1);
    mPlayer.mTpShine = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_player_tp_shine.d2a");
    mPlayer.mTpShine->SetTaskPause(1);
    if (MP::Manager2::Instance() != 0 && (MP::Manager2::Instance()->mRule.mUnk5A8 & 0xFF) == 0) {
        mPlayer.mLv = 0;
    } else {
        mPlayer.mLv = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_player_lv.d2a");
        mPlayer.mLv->SetTaskPause(1);
    }
    mPlayer.mIconHelpLoop = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_player_icon_help_loop.d2a");
    mPlayer.mIconHelpLoop->SetTaskPause(1);
    if (MP::Manager2::Instance() != 0 && (MP::Manager2::Instance()->mRule.mUnk5A8 & 0xFF) == 0) {
        mPlayer.mLast = 0;
    } else {
        mPlayer.mLast = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_player_last.d2a");
        mPlayer.mLast->SetTaskPause(1);
    }
    mPlayer.mHeal = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_player_heal.d2a");
    mPlayer.mHeal->SetTaskPause(1);
    mPlayer.mIconHateLoop = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_player_icon_hate_loop.d2a");
    mPlayer.mIconHateLoop->SetTaskPause(1);
    mPlayer.mWindShine = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_player_wind_shine.d2a");
    mPlayer.mWindShine->SetTaskPause(1);
    mPlayer.mLvup = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_player_lvup.d2a");
    mPlayer.mLvup->SetTaskPause(1);

    for (int i = 0; i < 6; i++) {
        mFriends[i].mHpmp = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_friend_hpmp.d2a");
        mFriends[i].mHpmp->SetTaskPause(1);
        mFriends[i].mTpShine = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_friend_tp_shine.d2a");
        mFriends[i].mTpShine->SetTaskPause(1);
        if (MP::Manager2::Instance() != 0 && (MP::Manager2::Instance()->mRule.mUnk5A8 & 0xFF) == 0) {
            mFriends[i].mLv = 0;
        } else {
            mFriends[i].mLv = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_friend_lv.d2a");
            mFriends[i].mLv->SetTaskPause(1);
        }
        mFriends[i].mIconHelpLoop = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_friend_icon_help_loop.d2a");
        mFriends[i].mIconHelpLoop->SetTaskPause(1);
        if (MP::Manager2::Instance() != 0 && (MP::Manager2::Instance()->mRule.mUnk5A8 & 0xFF) == 0) {
            mFriends[i].mLast = 0;
        } else {
            mFriends[i].mLast = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_friend_last.d2a");
            mFriends[i].mLast->SetTaskPause(1);
        }
        mFriends[i].mHeal = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_friend_heal.d2a");
        mFriends[i].mHeal->SetTaskPause(1);
        mFriends[i].mLvup = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_friend_lvup.d2a");
        mFriends[i].mLvup->SetTaskPause(1);
        mIconInfos[i].mMagStart = atn::D2A_TaskInstance::SetTask(this, "data/d2anime/ui_friend_icon_mag_start.d2a");
        mIconInfos[i].mMagStart->SetTaskPause(0);
        mIconInfos[i].mDefault = atn::D2A_TaskInstance::SetTask(this, "data/d2anime/ui_friend_icon_default.d2a");
        mIconInfos[i].mDefault->SetTaskPause(0);
        for (int j = 0; j < 5; j++) {
            if (j == 0) {
                mIconInfos[i].mAnim[j] = mIconInfos[i].mMagStart;
            } else if (j == 1) {
                mIconInfos[i].mAnim[j] = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_friend_icon_mag_broken.d2a");
                mIconInfos[i].mAnim[j]->SetTaskPause(1);
            } else {
                mIconInfos[i].mAnim[j] = mIconInfos[i].mDefault;
            }
        }
    }

    mHpHeal = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_hp_heal.d2a", 0);
    mHpHeal->SetTaskPause(1);
    mHpHeal->SetVisible(0);
    for (int i = 0; i < 8; i++) {
        mHp[i] = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_hp.d2a");
        mHp[i]->SetTaskPause(1);
        mHpShine[i] = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_hp_shine.d2a");
        mHpShine[i]->SetTaskPause(1);
    }
    mUnk5B8 = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_hp.d2a", 0);
    mUnk5B8->SetTaskPause(1);
    mBossFrame = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_boss_frame.d2a", 0);
    mBossFrame->SetTaskPause(1);
    for (int i = 0; i < 4; i++) {
        mBossHp[i] = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_boss_hp.d2a");
        mBossHp[i]->SetTaskPause(1);
    }
    for (int i = 0; i < 6; i++) {
        mPointDown[i] = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_point_down_op.d2a");
        mPointDown[i]->SetTaskPause(1);
    }
    mLeverOpen[0] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_lever_open.d2a", 0);
    mLeverOpen[0]->SetTaskPause(1);
    mLeverLoop[0] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_lever_roop.d2a", 0);
    mLeverLoop[0]->SetTaskPause(1);
    mLeverOpen[1] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_lever_open.d2a", 0);
    mLeverOpen[1]->SetTaskPause(1);
    mLeverLoop[1] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_lever_roop.d2a", 0);
    mLeverLoop[1]->SetTaskPause(1);
    mEventButtonLoop = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_event_button_loop.d2a", 0);
    mEventButtonLoop->SetTaskPause(1);
    mEventButton = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_event_button.d2a", 0);
    mEventButton->SetTaskPause(1);
    for (int i = 0; i < 12; i++) {
        mObjectLock[i] = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_object_lock.d2a");
        mObjectLock[i]->SetTaskPause(1);
    }
    mAspectEvent = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_aspect_event.d2a", 0);
    mAspectEvent->SetTaskPause(1);
    mObjectLockHit = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_object_lock_hit.d2a", 0);
    mObjectLockHit->SetTaskPause(1);
    mButtonROpen = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_abtn_r_op.d2a", 0);
    mButtonROpen->SetTaskPause(1);
    mButtonRClose = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_abtn_r_cl.d2a", 0);
    mButtonRClose->SetTaskPause(1);
    mButtonArrow = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_abtn_arrow_loop.d2a", 0);
    mButtonArrow->SetTaskPause(1);
    mButtonLOpen = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_abtn_l_op.d2a", 0);
    mButtonLOpen->SetTaskPause(1);
    mButtonLClose = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_abtn_l_cl.d2a", 0);
    mButtonLClose->SetTaskPause(1);
    mReactionOpen[0] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_abtn_reaction_opcl.d2a", 0);
    mReactionOpen[0]->SetTaskPause(1);
    mReactionLoop[0] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_abtn_reaction_loop.d2a", 0);
    mReactionLoop[0]->SetTaskPause(1);
    mReactionShine[0] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_abtn_reaction_shine.d2a", 0);
    mReactionShine[0]->SetTaskPause(1);
    mReactionArrow[0] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_abtn_arrow_loop.d2a", 0);
    mReactionArrow[0]->SetTaskPause(1);
    mReactionOpen[1] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_abtn_reaction2_opcl.d2a", 0);
    mReactionOpen[1]->SetTaskPause(1);
    mReactionLoop[1] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_abtn_reaction2_loop.d2a", 0);
    mReactionLoop[1]->SetTaskPause(1);
    mReactionShine[1] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_abtn_reaction2_shine.d2a", 0);
    mReactionShine[1]->SetTaskPause(1);
    mReactionArrow[1] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_abtn_arrow2_loop.d2a", 0);
    mReactionArrow[1]->SetTaskPause(1);
    mSeekShineOpen = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_action_seek_shine_op.d2a", 0);
    mSeekShineOpen->SetTaskPause(1);
    mSeekShine = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_action_seek_shine.d2a", 0);
    mSeekShine->SetTaskPause(1);
    mUnk263C = GameMessageWindow::SetTask(this);
    mUnk2640 = fn_803B612C(this);
    for (int i = 0; i < 8; i++) {
        mAccessPointAnimes[i].mOpen = atn::D3AnimeInstance::SetTask(this, "/data/d2anime/ui_access_point_op.d2a", 1);
        mAccessPointAnimes[i].mOpen->SetTaskPause(1);
        mAccessPointAnimes[i].mLoop = atn::D3AnimeInstance::SetTask(this, "/data/d2anime/ui_access_point_loop.d2a", 1);
        mAccessPointAnimes[i].mLoop->SetTaskPause(1);
        mAccessPointAnimes[i].mHostileOpen = atn::D3AnimeInstance::SetTask(this, "/data/d2anime/ui_event_icon_hostile_opcl.d2a", 1);
        mAccessPointAnimes[i].mHostileOpen->SetTaskPause(1);
        mAccessPointAnimes[i].mHostileLoop = atn::D3AnimeInstance::SetTask(this, "/data/d2anime/ui_event_icon_hostile_loop.d2a", 1);
        mAccessPointAnimes[i].mHostileLoop->SetTaskPause(1);
        mAccessPointAnimes[i].mLargeOpen = atn::D3AnimeInstance::SetTask(this, "/data/d2anime/ui_event_icon_large_opcl.d2a", 1);
        mAccessPointAnimes[i].mLargeOpen->SetTaskPause(1);
        mAccessPointAnimes[i].mLargeLoop = atn::D3AnimeInstance::SetTask(this, "/data/d2anime/ui_event_icon_large_loop.d2a", 1);
        mAccessPointAnimes[i].mLargeLoop->SetTaskPause(1);
        mAccessPointAnimes[i].mEventOpen = atn::D3AnimeInstance::SetTask(this, "/data/d2anime/ui_event_icon_ev_opcl_test.d2a", 1);
        mAccessPointAnimes[i].mEventOpen->SetTaskPause(1);
        mAccessPointAnimes[i].mEventLoop = atn::D3AnimeInstance::SetTask(this, "/data/d2anime/ui_event_icon_ev_loop_test.d2a", 1);
        mAccessPointAnimes[i].mEventLoop->SetTaskPause(1);
    }
    mMapName = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_bashohyouji.d2a", 0);
    mMapName->SetTaskPause(1);
    mNewMapOpen = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_event_icon_new_map_opcl.d2a", 0);
    mNewMapOpen->SetTaskPause(1);
    mNewMapLoop = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_event_icon_new_map_loop.d2a", 0);
    mNewMapLoop->SetTaskPause(1);
    mInfoBar = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_info_bar.d2a", 0);
    mInfoBar->SetTaskPause(1);
    mItemPop = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_item_pop.d2b", 0);
    mItemPop->SetTaskPause(1);
    mItemAtari = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_item_atari.d2b", 0);
    mItemAtari->SetTaskPause(1);
    mMusic = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_music.d2b", 0);
    mMusic->SetTaskPause(1);
}

void GameUI::fn_803D0B20() {
    if (mUnkDC8 != 0) {
        return;
    }
    mUnkDC8 = 1;

    mIconMark2.LoadRequest("data/texture/icon_mark2.texture");
    mIconMark2Shine.LoadRequest("data/texture/icon_mark2_shine.texture");
    mIconMark.LoadRequest("data/texture/icon_mark.texture");
    mIconMarkShine.LoadRequest("data/texture/icon_mark_shine.texture");
    for (int i = 0; i < 16; i++) {
        for (int j = 0; j < 5; j++) {
            mHate[i][j] = atn::D3AnimeInstance::SetTask(this, "/data/d2anime/ui_hate_slow2.d2a", 1);
            mHate[i][j]->SetTaskPause(1);
        }
    }
    for (int i = 0; i < 10; i++) {
        mMagicPoint[i] = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_magic_point.d2a");
        mMagicPoint[i]->SetTaskPause(1);
        mMagicSpeed[i] = atn::D2A_TaskInstanceLittle::SetTask(this, "/data/d2anime/ui_magic_speed.d2a");
        mMagicSpeed[i]->SetTaskPause(1);
        mMagicPointGiga[i] = atn::D2A_TaskInstanceLittle::SetTask(this, "/data/d2anime/ui_magic_point_giga.d2a");
        mMagicPointGiga[i]->SetTaskPause(1);
    }
    for (int i = 0; i < 32; i++) {
        mOverlookInfo[i] = atn::D2A_TaskInstanceFBig::SetTask(this, "data/d2anime/ui_overlook_info.d2a");
        mOverlookInfo[i]->SetTaskPause(1);
        mUnkF94[i] = 0;
        mUnk1014[i] = i;
    }
    for (int i = 0; i < 8; i++) {
        mOverlookSkill[i] = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_overlook_skill.d2a");
        mOverlookSkill[i]->SetTaskPause(1);
        mUnk10D4[i] = 0;
    }
    mCursor = atn::D2A_Task::SetTask(this, "data/d2anime/ui_cursor.d2a", 0);
    mCursor->SetTaskPause(1);
    mRotateRing = atn::D2A_Task::SetTask(this, "/data/d2anime/icon_rotta_ring.d2a", 0);
    mRotateRing->SetTaskPause(1);
    mSlashShine = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_slash_shine.d2a", 0);
    mSlashShine->SetTaskPause(1);
    mLeverRotate = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_lever_rotate.d2a", 0);
    mLeverRotate->SetTaskPause(1);
    mPointSlash = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_point_slash.d2a", 0);
    mPointSlash->SetTaskPause(1);
    for (int i = 0; i < 4; i++) {
        mPointSlashes[i] = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_point_slash.d2a");
        mPointSlashes[i]->SetTaskPause(1);
    }
    mUnk874 = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_point_slash.d2a", 0);
    mUnk874->SetTaskPause(1);
    for (int i = 0; i < 4; i++) {
        mUnk878[i] = atn::D2A_TaskInstance::SetTask(this, "/data/d2anime/ui_point_slash.d2a");
        mUnk878[i]->SetTaskPause(1);
    }
    mReplay[REPLAY_OPEN] = atn::D2A_Task::SetTask(this, "data/d2anime/ui_replay_open.d2a", 0);
    mReplay[REPLAY_OPEN]->SetTaskPause(1);
    mReplay[REPLAY_WAIT] = atn::D2A_Task::SetTask(this, "data/d2anime/ui_replay_wait.d2a", 0);
    mReplay[REPLAY_WAIT]->SetTaskPause(1);
    mReplay[REPLAY_SHAKE_OPEN] = atn::D2A_Task::SetTask(this, "data/d2anime/ui_replay_shake_open.d2a", 0);
    mReplay[REPLAY_SHAKE_OPEN]->SetTaskPause(1);
    mReplay[REPLAY_SHAKE_WAIT] = atn::D2A_Task::SetTask(this, "data/d2anime/ui_replay_shake_wait.d2a", 0);
    mReplay[REPLAY_SHAKE_WAIT]->SetTaskPause(1);
    mReplay[REPLAY_ON] = atn::D2A_Task::SetTask(this, "data/d2anime/ui_replay_on.d2a", 0);
    mReplay[REPLAY_ON]->SetTaskPause(1);
    mReplay[REPLAY_LOOP] = atn::D2A_Task::SetTask(this, "data/d2anime/ui_replay_loop.d2a", 0);
    mReplay[REPLAY_LOOP]->SetTaskPause(1);
    mReplay[REPLAY_LOOP_OPEN] = atn::D2A_Task::SetTask(this, "data/d2anime/ui_replay_loop_open.d2a", 0);
    mReplay[REPLAY_LOOP_OPEN]->SetTaskPause(1);
    mReplay[REPLAY_REMAIN] = atn::D2A_Task::SetTask(this, "data/d2anime/ui_remain.d2a", 0);
    mReplay[REPLAY_REMAIN]->SetTaskPause(1);
    for (int i = 0; i < 4; i++) {
        mReplay[REPLAY_REMAIN_LIST + i] = atn::D2A_Task::SetTask(this, "data/d2anime/ui_remain_list.d2a", 0);
        mReplay[REPLAY_REMAIN_LIST + i]->SetTaskPause(1);
    }
    mResultLvUp = atn::D2A_Task::SetTask(this, "data/d2anime/ui_result_LvUPchara_op_xx.d2a", 0);
    mResultLvUp->SetTaskPause(1);
    mResultNewSkill = atn::D2A_Task::SetTask(this, "data/d2anime/ui_result_newskill.d2a", 0);
    mResultNewSkill->SetTaskPause(1);
    mResultParamOpen = atn::D2A_Task::SetTask(this, "data/d2anime/ui_result_param_op.d2a", 0);
    mResultParamOpen->SetTaskPause(1);
    mResultParamLoop = atn::D2A_Task::SetTask(this, "data/d2anime/ui_result_param_loop.d2a", 0);
    mResultParamLoop->SetTaskPause(1);
    mWeakpointOpen = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_weakpoint_btn_opcl.d2a", 0);
    mWeakpointOpen->SetTaskPause(1);
    mWeakpointLoop = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_weakpoint_btn_loop.d2a", 0);
    mWeakpointLoop->SetTaskPause(1);
    mWeakpointText = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_weakpoint_text.d2a", 0);
    mWeakpointText->SetTaskPause(1);
    mUnk1158.LoadRequest("data/eff/ef_ui006e_01.eff");
    mUnk1164.LoadRequest("data/eff/ef_ui006d_01.eff");
    mUnk1554[0].LoadRequest("data/eff/ef_ui014e_01.eff");
    mUnk1584[0].LoadRequest("data/eff/ef_ui014d_01.eff");
    mUnk1554[1].LoadRequest("data/eff/ef_ui015e_01.eff");
    mUnk1584[1].LoadRequest("data/eff/ef_ui015d_01.eff");
    mUnk1554[2].LoadRequest("data/eff/ef_ui016e_01.eff");
    mUnk1584[2].LoadRequest("data/eff/ef_ui016d_01.eff");
    mUnk1554[3].LoadRequest("data/eff/ef_ui017e_01.eff");
    mUnk1584[3].LoadRequest("data/eff/ef_ui017d_01.eff");
    mUnk2544 = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_event_icon_new_map_opcl.d2a", 0);
    mUnk2544->SetTaskPause(1);
    mUnk2548 = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_event_icon_new_map_loop.d2a", 0);
    mUnk2548->SetTaskPause(1);
    mMagic3 = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_magic_3.d2b", 0);
    mMagic3->SetTaskPause(1);
    mUnk2550[0] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_in_coming_enemy.d2b", 0);
    mUnk2550[1] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_strong_enemy.d2b", 0);
    mUnk2550[2] = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_tension_max.d2b", 0);
    for (int i = 0; i < 3; i++) {
        if (mUnk2550[i] != 0) {
            mUnk2550[i]->SetTaskPause(1);
        }
    }
    mCircleBreak = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_circle_break.d2b", 0);
    mCircleBreak->SetTaskPause(1);
    for (int i = 0; i < 4; i++) {
        mShield[i] = atn::D2A_TaskInstanceLittle::SetTask(this, "/data/d2anime/ui_sield.d2a");
        mShield[i]->SetTaskPause(1);
    }
    mLockOn = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_lockon.d2b", 0);
    mLockOn->SetTaskPause(1);
    mArenaClear = atn::D2A_Task::SetTask(this, "/data/d2anime/arena_clear_xx.d2b", 0);
    mArenaClear->SetTaskPause(1);
}

void GameUI::fn_803D11B4() {
    if (mUnkDC8 == 0) {
        return;
    }
    mUnkDC8 = 0;

    mIconMark2.fn_800D58A4();
    mIconMark2Shine.fn_800D58A4();
    mIconMark.fn_800D58A4();
    mIconMarkShine.fn_800D58A4();
    for (int i = 0; i < 16; i++) {
        for (int j = 0; j < 5; j++) {
            mHate[i][j]->DeleteTask();
            mHate[i][j] = 0;
        }
    }
    for (int i = 0; i < 10; i++) {
        mMagicPoint[i]->DeleteTask();
        mMagicPoint[i] = 0;
        mMagicSpeed[i]->DeleteTask();
        mMagicSpeed[i] = 0;
        mMagicPointGiga[i]->DeleteTask();
        mMagicPointGiga[i] = 0;
    }
    for (int i = 0; i < 32; i++) {
        mOverlookInfo[i]->DeleteTask();
        mOverlookInfo[i] = 0;
        mUnkF94[i] = 0;
        mUnk1014[i] = i;
    }
    for (int i = 0; i < 8; i++) {
        mOverlookSkill[i]->DeleteTask();
        mOverlookSkill[i] = 0;
        mUnk10D4[i] = 0;
    }
    mCursor->DeleteTask();
    mCursor = 0;
    mRotateRing->DeleteTask();
    mRotateRing = 0;
    mSlashShine->DeleteTask();
    mSlashShine = 0;
    mLeverRotate->DeleteTask();
    mLeverRotate = 0;
    mPointSlash->DeleteTask();
    mPointSlash = 0;
    for (int i = 0; i < 4; i++) {
        mPointSlashes[i]->DeleteTask();
        mPointSlashes[i] = 0;
    }
    mUnk874->DeleteTask();
    mUnk874 = 0;
    for (int i = 0; i < 4; i++) {
        mUnk878[i]->DeleteTask();
        mUnk878[i] = 0;
    }
    mReplay[REPLAY_OPEN]->DeleteTask();
    mReplay[REPLAY_OPEN] = 0;
    mReplay[REPLAY_WAIT]->DeleteTask();
    mReplay[REPLAY_WAIT] = 0;
    mReplay[REPLAY_SHAKE_OPEN]->DeleteTask();
    mReplay[REPLAY_SHAKE_OPEN] = 0;
    mReplay[REPLAY_SHAKE_WAIT]->DeleteTask();
    mReplay[REPLAY_SHAKE_WAIT] = 0;
    mReplay[REPLAY_ON]->DeleteTask();
    mReplay[REPLAY_ON] = 0;
    mReplay[REPLAY_LOOP]->DeleteTask();
    mReplay[REPLAY_LOOP] = 0;
    mReplay[REPLAY_LOOP_OPEN]->DeleteTask();
    mReplay[REPLAY_LOOP_OPEN] = 0;
    mReplay[REPLAY_REMAIN]->DeleteTask();
    mReplay[REPLAY_REMAIN] = 0;
    for (int i = 0; i < 4; i++) {
        mReplay[REPLAY_REMAIN_LIST + i]->DeleteTask();
        mReplay[REPLAY_REMAIN_LIST + i] = 0;
    }
    mResultLvUp->DeleteTask();
    mResultLvUp = 0;
    mResultNewSkill->DeleteTask();
    mResultNewSkill = 0;
    mResultParamOpen->DeleteTask();
    mResultParamOpen = 0;
    mResultParamLoop->DeleteTask();
    mResultParamLoop = 0;
    mUnk111C = 0;
    mUnk112C = 0;
    mWeakpointOpen->DeleteTask();
    mWeakpointOpen = 0;
    mWeakpointLoop->DeleteTask();
    mWeakpointLoop = 0;
    mWeakpointText->DeleteTask();
    mWeakpointText = 0;
    mUnk1158.Destroy();
    mUnk1164.Destroy();
    for (int i = 0; i < 4; i++) {
        mUnk1554[i].Destroy();
        mUnk1584[i].Destroy();
    }
    mUnk2544->DeleteTask();
    mUnk2544 = 0;
    mUnk2548->DeleteTask();
    mUnk2548 = 0;
    mMagic3->DeleteTask();
    mMagic3 = 0;
    for (int i = 0; i < 3; i++) {
        if (mUnk2550[i] != 0) {
            mUnk2550[i]->DeleteTask();
            mUnk2550[i] = 0;
        }
    }
    if (mCircleBreak != 0) {
        mCircleBreak->DeleteTask();
        mCircleBreak = 0;
    }
    for (int i = 0; i < 4; i++) {
        if (mShield[i] != 0) {
            mShield[i]->DeleteTask();
            mShield[i] = 0;
        }
    }
    if (mLockOn != 0) {
        mLockOn->DeleteTask();
        mLockOn = 0;
    }
    if (mArenaClear != 0) {
        mArenaClear->DeleteTask();
        mArenaClear = 0;
    }
}

int GameUI::fn_803D1574() {
    int isLoading = 0;
    if (mUnkDC8 != 0) {
        if (mIconMark2.IsLoading() || mIconMark2Shine.IsLoading() || mIconMark.IsLoading() ||
            mIconMarkShine.IsLoading()) {
            isLoading = 1;
        }
        for (int i = 0; i < 4; i++) {
            if (mUnk1554[i].IsLoading() || mUnk1584[i].IsLoading()) {
                isLoading = 1;
            }
        }
    }
    if (!IsChildTaskAllQueried()) {
        isLoading = 1;
    }
    return isLoading;
}

void GameUI::fn_803D164C() {
    mPlayer.mHpmp->SetTaskPause(0);
    mPlayer.mHpmp->FreezeTask();
    mPlayer.mTpShine->SetTaskPause(0);
    mPlayer.mTpShine->FreezeTask();
    if (mPlayer.mLv != 0) {
        mPlayer.mLv->SetTaskPause(0);
        mPlayer.mLv->SetLoop(0);
        mPlayer.mLv->FreezeTask();
    }
    mPlayer.mIconHelpLoop->SetTaskPause(0);
    mPlayer.mIconHelpLoop->FreezeTask();
    if (mPlayer.mLast != 0) {
        mPlayer.mLast->SetTaskPause(0);
        mPlayer.mLast->FreezeTask();
    }
    mPlayer.mHeal->SetTaskPause(0);
    mPlayer.mHeal->SetLoop(0);
    mPlayer.mHeal->FreezeTask();
    mPlayer.mLvup->SetTaskPause(0);
    mPlayer.mLvup->SetLoop(0);
    mPlayer.mLvup->fn_803D215C();
    mPlayer.mLvup->FreezeTask();
    mPlayer.mIconHateLoop->SetTaskPause(0);
    mPlayer.mIconHateLoop->FreezeTask();
    mPlayer.mWindShine->SetTaskPause(0);
    mPlayer.mWindShine->FreezeTask();
    for (int i = 0; i < 6; i++) {
        mFriends[i].mHpmp->SetTaskPause(0);
        mFriends[i].mHpmp->FreezeTask();
        mFriends[i].mTpShine->SetTaskPause(0);
        mFriends[i].mTpShine->FreezeTask();
        if (mFriends[i].mLv != 0) {
            mFriends[i].mLv->SetTaskPause(0);
            mFriends[i].mLv->SetLoop(0);
            mFriends[i].mLv->FreezeTask();
        }
        mFriends[i].mIconHelpLoop->SetTaskPause(0);
        mFriends[i].mIconHelpLoop->FreezeTask();
        if (mFriends[i].mLast != 0) {
            mFriends[i].mLast->SetTaskPause(0);
            mFriends[i].mLast->FreezeTask();
        }
        mFriends[i].mHeal->SetTaskPause(0);
        mFriends[i].mHeal->SetLoop(0);
        mFriends[i].mHeal->FreezeTask();
        mFriends[i].mLvup->SetTaskPause(0);
        mFriends[i].mLvup->SetLoop(0);
        mFriends[i].mLvup->fn_803D215C();
        mFriends[i].mLvup->FreezeTask();
        for (int j = 0; j < 5; j++) {
            mIconInfos[i].mAnim[j]->SetTaskPause(0);
            mIconInfos[i].mAnim[j]->SetLoop(0);
            mIconInfos[i].mAnim[j]->fn_803D215C();
            mIconInfos[i].mAnim[j]->FreezeTask();
        }
        mIconInfos[i].mMagStart->SetTaskPause(0);
        mIconInfos[i].mMagStart->SetLoop(0);
        mIconInfos[i].mMagStart->fn_803D215C();
        mIconInfos[i].mMagStart->FreezeTask();
        mIconInfos[i].mDefault->SetTaskPause(0);
        mIconInfos[i].mDefault->SetLoop(0);
        mIconInfos[i].mDefault->fn_803D215C();
        mIconInfos[i].mDefault->FreezeTask();
    }
    mHpHeal->SetTaskPause(0);
    mHpHeal->SetLoop(0);
    for (int i = 0; i < 8; i++) {
        mHp[i]->SetTaskPause(0);
        mHp[i]->FreezeTask();
        mHpShine[i]->SetTaskPause(0);
        mHpShine[i]->FreezeTask();
    }
    mUnk5B8->SetTaskPause(0);
    mUnk5B8->FreezeTask();
    mBossFrame->SetLoop(0);
    mBossFrame->SetTaskPause(0);
    mBossFrame->FreezeTask();
    for (int i = 0; i < 4; i++) {
        mBossHp[i]->SetTaskPause(0);
        mBossHp[i]->FreezeTask();
        mBossHp[i]->SetVariableFloat("line", i);
    }
    for (int i = 0; i < 6; i++) {
        mPointDown[i]->SetTaskPause(0);
        mPointDown[i]->SetLoop(0);
        mPointDown[i]->FreezeTask();
    }
    mLeverOpen[0]->SetTaskPause(0);
    mLeverOpen[0]->SetLoop(0);
    mLeverOpen[0]->FreezeTask();
    mLeverLoop[0]->SetTaskPause(0);
    mLeverLoop[0]->FreezeTask();
    mLeverOpen[1]->SetTaskPause(0);
    mLeverOpen[1]->SetLoop(0);
    mLeverOpen[1]->FreezeTask();
    mLeverLoop[1]->SetTaskPause(0);
    mLeverLoop[1]->FreezeTask();
    mEventButtonLoop->SetTaskPause(0);
    mEventButtonLoop->SetLoop(0);
    mEventButtonLoop->FreezeTask();
    mEventButton->SetTaskPause(0);
    mEventButton->FreezeTask();
    for (int i = 0; i < 12; i++) {
        mObjectLock[i]->SetTaskPause(0);
        mObjectLock[i]->FreezeTask();
        mObjectLock[i]->SetLoop(0);
        mObjectLock[i]->SetStep(2.0f);
    }
    mAspectEvent->SetTaskPause(0);
    mAspectEvent->FreezeTask();
    mAspectEvent->SetLoop(0);
    mAspectEvent->SetTimerStep(1.0f);
    mAspectEvent->fn_803D213C();
    mObjectLockHit->SetTaskPause(0);
    mObjectLockHit->FreezeTask();
    mObjectLockHit->SetLoop(0);
    mObjectLockHit->SetTimerStep(1.0f);
    mObjectLockHit->fn_803D213C();
    mButtonROpen->SetTaskPause(0);
    mButtonROpen->SetLoop(0);
    mButtonROpen->FreezeTask();
    mButtonRClose->SetTaskPause(0);
    mButtonRClose->SetLoop(0);
    mButtonRClose->FreezeTask();
    mButtonArrow->SetTaskPause(0);
    mButtonArrow->SetLoop(1);
    mButtonArrow->FreezeTask();
    mButtonLOpen->SetTaskPause(0);
    mButtonLOpen->SetLoop(0);
    mButtonLOpen->FreezeTask();
    mButtonLClose->SetTaskPause(0);
    mButtonLClose->SetLoop(0);
    mButtonLClose->FreezeTask();
    for (int i = 0; i < 2; i++) {
        mReactionOpen[i]->SetTaskPause(0);
        mReactionOpen[i]->SetLoop(0);
        mReactionOpen[i]->FreezeTask();
        mReactionLoop[i]->SetTaskPause(0);
        mReactionLoop[i]->FreezeTask();
        mReactionShine[i]->SetTaskPause(0);
        mReactionShine[i]->SetLoop(0);
        mReactionShine[i]->FreezeTask();
        if (mReactionArrow[i] != 0) {
            mReactionArrow[i]->SetTaskPause(0);
            mReactionArrow[i]->SetLoop(1);
            mReactionArrow[i]->FreezeTask();
        }
    }
    mSeekShineOpen->SetTaskPause(0);
    mSeekShineOpen->SetLoop(0);
    mSeekShineOpen->FreezeTask();
    mSeekShine->SetTaskPause(0);
    mSeekShine->SetLoop(1);
    mSeekShine->FreezeTask();
    mUnk838 = 0;
    for (int i = 0; i < 8; i++) {
        mAccessPointAnimes[i].mOpen->SetTaskPause(0);
        mAccessPointAnimes[i].mOpen->FreezeTask();
        mAccessPointAnimes[i].mOpen->GetModel()->SetLoop(0);
        mAccessPointAnimes[i].mLoop->SetTaskPause(0);
        mAccessPointAnimes[i].mLoop->FreezeTask();
        mAccessPointAnimes[i].mHostileOpen->SetTaskPause(0);
        mAccessPointAnimes[i].mHostileOpen->FreezeTask();
        mAccessPointAnimes[i].mHostileOpen->GetModel()->SetLoop(0);
        mAccessPointAnimes[i].mHostileLoop->SetTaskPause(0);
        mAccessPointAnimes[i].mHostileLoop->FreezeTask();
        mAccessPointAnimes[i].mLargeOpen->SetTaskPause(0);
        mAccessPointAnimes[i].mLargeOpen->FreezeTask();
        mAccessPointAnimes[i].mLargeOpen->GetModel()->SetLoop(0);
        mAccessPointAnimes[i].mLargeLoop->SetTaskPause(0);
        mAccessPointAnimes[i].mLargeLoop->FreezeTask();
        mAccessPointAnimes[i].mEventOpen->SetTaskPause(0);
        mAccessPointAnimes[i].mEventOpen->FreezeTask();
        mAccessPointAnimes[i].mEventOpen->GetModel()->SetLoop(0);
        mAccessPointAnimes[i].mEventLoop->SetTaskPause(0);
        mAccessPointAnimes[i].mEventLoop->FreezeTask();
    }
    mMapName->SetTaskPause(0);
    mMapName->FreezeTask();
    mMapName->SetLoop(0);
    mUnk2644 = 0;
    mUnk2648 = 0;
    mUnk264C = 45;
    mUnk2650 = 0;
    mNewMapOpen->SetTaskPause(0);
    mNewMapOpen->FreezeTask();
    mNewMapOpen->SetLoop(0);
    mNewMapLoop->SetTaskPause(0);
    mNewMapLoop->FreezeTask();
    mInfoBar->SetTaskPause(0);
    mInfoBar->SetLoop(0);
    mItemPop->SetTaskPause(0);
    mItemPop->SetLoop(0);
    mItemPop->SetTimerStep(0.75f);
    mItemPop->fn_803D213C();
    mItemPop->FreezeTask();
    mItemAtari->SetTaskPause(0);
    mItemAtari->SetLoop(0);
    mItemAtari->SetTimerStep(0.75f);
    mItemAtari->fn_803D213C();
    mItemAtari->FreezeTask();
    mMusic->SetTaskPause(0);
    mMusic->SetLoop(0);
    mMusic->fn_803D213C();
    mMusic->FreezeTask();
    fn_803DF5B4();
}

void GameUI::fn_803D2194() {
    if (mUnkDC8 == 0) {
        return;
    }

    for (int i = 0; i < 16; i++) {
        for (int j = 0; j < 5; j++) {
            mHate[i][j]->SetTaskPause(0);
            mHate[i][j]->FreezeTask();
        }
    }
    for (int i = 0; i < 10; i++) {
        mMagicPoint[i]->SetTaskPause(0);
        mMagicPoint[i]->SetStep(0.0f);
        mMagicSpeed[i]->SetTaskPause(0);
        mMagicSpeed[i]->SetLoop(0);
        mMagicSpeed[i]->SetStep(1.0f);
        mMagicPointGiga[i]->SetTaskPause(0);
        mMagicPointGiga[i]->SetStep(0.0f);
    }
    mUnkA8C = 0;
    for (int i = 0; i < 10; i++) {
        mMagicPoint[i]->FreezeTask();
        if (mMagicSpeed[i]->IsFreezeTask()) {
            mMagicSpeed[i]->SetTimer(0.0f);
        }
        mMagicSpeed[i]->FreezeTask();
        mMagicPointGiga[i]->FreezeTask();
    }
    for (int i = 0; i < 32; i++) {
        mOverlookInfo[i]->SetTaskPause(0);
        mOverlookInfo[i]->SetLoop(0);
        mOverlookInfo[i]->SetTimer(0.0f);
        mOverlookInfo[i]->FreezeTask();
    }
    for (int i = 0; i < 8; i++) {
        mOverlookSkill[i]->SetTaskPause(0);
        mOverlookSkill[i]->SetLoop(0);
        mOverlookSkill[i]->SetTimer(0.0f);
        mOverlookSkill[i]->FreezeTask();
    }
    mCursor->SetTaskPause(0);
    mCursor->SetLoop(0);
    mCursor->SetTimer(0.0f);
    mCursor->FreezeTask();
    mRotateRing->SetTaskPause(0);
    mRotateRing->SetLoop(0);
    mRotateRing->SetTimer(0.0f);
    mRotateRing->FreezeTask();
    mSlashShine->SetTaskPause(0);
    mSlashShine->SetLoop(1);
    mSlashShine->FreezeTask();
    mLeverRotate->SetTaskPause(0);
    mLeverRotate->SetLoop(0);
    mLeverRotate->FreezeTask();
    mPointSlash->SetTaskPause(0);
    mPointSlash->SetLoop(0);
    mPointSlash->FreezeTask();
    for (int i = 0; i < 4; i++) {
        mPointSlashes[i]->SetTaskPause(0);
        mPointSlashes[i]->SetLoop(0);
        mPointSlashes[i]->FreezeTask();
    }
    mUnk874->SetTaskPause(0);
    mUnk874->SetLoop(0);
    mUnk874->FreezeTask();
    for (int i = 0; i < 4; i++) {
        mUnk878[i]->SetTaskPause(0);
        mUnk878[i]->SetLoop(0);
        mUnk878[i]->FreezeTask();
    }
    mReplay[REPLAY_OPEN]->SetTaskPause(0);
    mReplay[REPLAY_OPEN]->FreezeTask();
    mReplay[REPLAY_OPEN]->SetLoop(0);
    mReplay[REPLAY_WAIT]->SetTaskPause(0);
    mReplay[REPLAY_WAIT]->FreezeTask();
    mReplay[REPLAY_SHAKE_OPEN]->SetTaskPause(0);
    mReplay[REPLAY_SHAKE_OPEN]->FreezeTask();
    mReplay[REPLAY_SHAKE_OPEN]->SetLoop(0);
    mReplay[REPLAY_SHAKE_WAIT]->SetTaskPause(0);
    mReplay[REPLAY_SHAKE_WAIT]->FreezeTask();
    mReplay[REPLAY_ON]->SetTaskPause(0);
    mReplay[REPLAY_ON]->FreezeTask();
    mReplay[REPLAY_ON]->SetLoop(0);
    mReplay[REPLAY_LOOP]->SetTaskPause(0);
    mReplay[REPLAY_LOOP]->FreezeTask();
    mReplay[REPLAY_LOOP_OPEN]->SetTaskPause(0);
    mReplay[REPLAY_LOOP_OPEN]->FreezeTask();
    mReplay[REPLAY_LOOP_OPEN]->SetLoop(0);
    mReplay[REPLAY_REMAIN]->SetTaskPause(0);
    mReplay[REPLAY_REMAIN]->FreezeTask();
    mReplay[REPLAY_REMAIN]->SetLoop(0);
    for (int i = 0; i < 4; i++) {
        mReplay[REPLAY_REMAIN_LIST + i]->SetTaskPause(0);
        mReplay[REPLAY_REMAIN_LIST + i]->FreezeTask();
        mReplay[REPLAY_REMAIN_LIST + i]->SetLoop(0);
    }
    mResultLvUp->SetTaskPause(0);
    mResultLvUp->FreezeTask();
    mResultLvUp->SetLoop(0);
    mResultLvUp->fn_803D213C();
    mResultNewSkill->SetTaskPause(0);
    mResultNewSkill->FreezeTask();
    mResultNewSkill->SetLoop(0);
    mResultNewSkill->fn_803D213C();
    mResultParamOpen->SetTaskPause(0);
    mResultParamOpen->FreezeTask();
    mResultParamOpen->SetLoop(0);
    mResultParamOpen->fn_803D213C();
    mResultParamLoop->SetTaskPause(0);
    mResultParamLoop->FreezeTask();
    mResultParamLoop->SetLoop(0);
    mResultParamLoop->fn_803D213C();
    mWeakpointOpen->SetTaskPause(0);
    mWeakpointOpen->FreezeTask();
    mWeakpointOpen->SetLoop(0);
    mWeakpointLoop->SetTaskPause(0);
    mWeakpointLoop->FreezeTask();
    mWeakpointText->SetTaskPause(0);
    mWeakpointText->FreezeTask();
    mWeakpointText->SetLoop(0);
    mUnk2544->SetTaskPause(0);
    mUnk2544->FreezeTask();
    mUnk2544->SetLoop(0);
    mUnk2548->SetTaskPause(0);
    mUnk2548->FreezeTask();
    mMagic3->SetTaskPause(0);
    mMagic3->FreezeTask();
    mMagic3->SetLoop(0);
    mMagic3->fn_803D213C();
    for (int i = 0; i < 3; i++) {
        if (mUnk2550[i] != 0) {
            mUnk2550[i]->SetTaskPause(0);
            mUnk2550[i]->SetLoop(0);
            mUnk2550[i]->fn_803D213C();
            mUnk2550[i]->FreezeTask();
        }
    }
    if (mCircleBreak != 0) {
        mCircleBreak->SetTaskPause(0);
        mCircleBreak->SetLoop(0);
        mCircleBreak->fn_803D213C();
        mCircleBreak->FreezeTask();
    }
    for (int i = 0; i < 4; i++) {
        if (mShield[i] != 0) {
            mShield[i]->SetTaskPause(0);
            mShield[i]->SetLoop(1);
            mShield[i]->SetTimer(0.0f);
            mShield[i]->FreezeTask();
        }
    }
    if (mLockOn != 0) {
        mLockOn->SetTaskPause(0);
        mLockOn->SetLoop(0);
        mLockOn->SetTimer(0.0f);
        mLockOn->SetTimerStep(-1.0f);
        mLockOn->FreezeTask();
    }
    if (mArenaClear != 0) {
        mArenaClear->SetTaskPause(0);
        mArenaClear->SetLoop(0);
        mArenaClear->fn_803D213C();
        mArenaClear->FreezeTask();
    }
}

// Updates everything on the screen. Every part is frozen first; what is needed in this frame goes on again.
void GameUI::fn_803D2A6C() {
    if (mPlayer.mIconHelpLoop->IsFreezeTask()) {
        mPlayer.mIconHelpLoop->fn_803D2A60();
    }
    if (mPlayer.mLast != 0 && mPlayer.mLast->IsFreezeTask()) {
        mPlayer.mLast->fn_803D2A60();
    }
    if (mPlayer.mHeal->IsFreezeTask()) {
        mPlayer.mHeal->fn_803D2A60();
    }
    mPlayer.mHpmp->FreezeTask();
    mPlayer.mTpShine->FreezeTask();
    if (mPlayer.mLv != 0) {
        mPlayer.mLv->FreezeTask();
    }
    mPlayer.mIconHelpLoop->FreezeTask();
    if (mPlayer.mLast != 0) {
        mPlayer.mLast->FreezeTask();
    }
    mPlayer.mHeal->FreezeTask();
    mPlayer.mIconHateLoop->FreezeTask();
    mPlayer.mWindShine->FreezeTask();
    mPlayer.mLvup->FreezeTask();
    for (int i = 0; i < 6; i++) {
        if (mFriends[i].mIconHelpLoop->IsFreezeTask()) {
            mFriends[i].mIconHelpLoop->fn_803D2A60();
        }
        if (mFriends[i].mLast != 0 && mFriends[i].mLast->IsFreezeTask()) {
            mFriends[i].mLast->fn_803D2A60();
        }
        if (mFriends[i].mHeal->IsFreezeTask()) {
            mFriends[i].mHeal->fn_803D2A60();
        }
        mFriends[i].mHpmp->FreezeTask();
        mFriends[i].mTpShine->FreezeTask();
        if (mFriends[i].mLv != 0) {
            mFriends[i].mLv->FreezeTask();
        }
        mFriends[i].mIconHelpLoop->FreezeTask();
        if (mFriends[i].mLast != 0) {
            mFriends[i].mLast->FreezeTask();
        }
        mFriends[i].mHeal->FreezeTask();
        mFriends[i].mLvup->FreezeTask();
        for (int j = 0; j < 5; j++) {
            mIconInfos[i].mAnim[j]->FreezeTask();
        }
    }
    for (int i = 0; i < 8; i++) {
        mHp[i]->FreezeTask();
        mHpShine[i]->FreezeTask();
    }
    mUnk5B8->FreezeTask();
    mBossFrame->FreezeTask();
    for (int i = 0; i < 4; i++) {
        mBossHp[i]->FreezeTask();
    }
    for (int i = 0; i < 6; i++) {
        if (mPointDown[i]->IsFreezeTask()) {
            mPointDown[i]->fn_803D2A60();
        }
        mPointDown[i]->FreezeTask();
    }
    mLeverOpen[0]->FreezeTask();
    mLeverLoop[0]->FreezeTask();
    mLeverOpen[1]->FreezeTask();
    mLeverLoop[1]->FreezeTask();
    mEventButtonLoop->FreezeTask();
    mEventButton->FreezeTask();
    for (int i = 0; i < 12; i++) {
        if (mObjectLock[i]->IsFreezeTask()) {
            mObjectLock[i]->fn_803D2A60();
        }
        mObjectLock[i]->FreezeTask();
    }
    mAspectEvent->FreezeTask();
    mObjectLockHit->FreezeTask();
    mButtonROpen->FreezeTask();
    mButtonRClose->FreezeTask();
    mButtonArrow->FreezeTask();
    mButtonLOpen->FreezeTask();
    mButtonLClose->FreezeTask();
    for (int i = 0; i < 2; i++) {
        mReactionOpen[i]->FreezeTask();
        mReactionLoop[i]->FreezeTask();
        mReactionShine[i]->FreezeTask();
        if (mReactionArrow[i] != 0) {
            mReactionArrow[i]->FreezeTask();
        }
    }
    mSeekShineOpen->FreezeTask();
    if (mSeekShine->IsFreezeTask()) {
        mSeekShine->fn_803D2A54();
    }
    mSeekShine->FreezeTask();
    mUnk85C.clear();
    if (mSlashShine != 0) {
        mSlashShine->FreezeTask();
    }
    if (mLeverRotate != 0) {
        if (mLeverRotate->IsFreezeTask()) {
            mLeverRotate->fn_803D2A54();
        }
        mLeverRotate->FreezeTask();
    }
    if (mPointSlash != 0) {
        if (mPointSlash->IsFreezeTask()) {
            mPointSlash->fn_803D2A54();
        }
        mPointSlash->FreezeTask();
        for (int i = 0; i < 4; i++) {
            mPointSlashes[i]->fn_803D2A60();
            mPointSlashes[i]->FreezeTask();
        }
        mUnk874->FreezeTask();
        for (int i = 0; i < 4; i++) {
            mUnk878[i]->fn_803D2A60();
            mUnk878[i]->FreezeTask();
        }
    }
    for (int i = 0; i < 8; i++) {
        mAccessPointAnimes[i].mOpen->FreezeTask();
        mAccessPointAnimes[i].mLoop->FreezeTask();
        mAccessPointAnimes[i].mHostileOpen->FreezeTask();
        mAccessPointAnimes[i].mHostileLoop->FreezeTask();
        mAccessPointAnimes[i].mLargeOpen->FreezeTask();
        mAccessPointAnimes[i].mLargeLoop->FreezeTask();
        mAccessPointAnimes[i].mEventOpen->FreezeTask();
        mAccessPointAnimes[i].mEventLoop->FreezeTask();
    }
    mMapName->FreezeTask();
    mNewMapOpen->FreezeTask();
    mNewMapLoop->FreezeTask();
    mInfoBar->FreezeTask();
    mItemPop->FreezeTask();
    mItemAtari->FreezeTask();
    mMusic->FreezeTask();

    if (!IsUnk2638()) {
        return;
    }
    if (MP::Manager2::Instance() != 0 && !MP::Manager2::Instance()->IsUnkA()) {
        return;
    }

    int isEvent = 0;
    if (GameTask::GetInstance()->GetUnk54E4() == 8 && Event::Manager::GetInstance() != 0 &&
        Event::Manager::GetInstance()->fn_80481654()) {
        isEvent = 1;
    }
    int isPlaying = 0;
    if (GameTask::GetInstance()->GetUnk54E4() == 8 &&
        !(Event::Manager::GetInstance() != 0 && Event::Manager::GetInstance()->fn_80481654())) {
        isPlaying = 1;
    }
    PlayerTask* player = PlayerManager::GetInstance()->fn_8000DCF4();
    const GameCamera* camera = &GameTask::GetInstance()->GetCamera();

    if (isEvent) {
        fn_803E4100();
        for (unsigned int i = 0; i < mTargetLockInfos.size(); i++) {
            mObjectLock[i]->MeltTask();
            mObjectLock[i]->SetVariablePos("base_point", mTargetLockInfos[i].mScreenPosition.x, 0);
            mObjectLock[i]->SetVariablePos("base_point", mTargetLockInfos[i].mScreenPosition.y, 1);
            mObjectLock[i]->SetVariablePos("base_scale", 0.01f * mTargetLockInfos[i].mScale.x, 2);
            mObjectLock[i]->SetVariablePos("base_scale", 0.01f * mTargetLockInfos[i].mScale.y, 3);
        }
        mTargetLockInfos.clear();
    } else if (isPlaying || GameTask::GetInstance()->GetUnk54E4() == 0) {
        // Colour of the screen: the fewer HP the player has, the stronger it is.
        if (GameTask::GetInstance()->GetGlobalFlag(0x2B) == 1) {
            atn::RenderConfig::Unk374 param;
            param.mEnabled = 1;
            param.mAngle = 1.0f;
            param.mColor.Set(0.2f, 0.13f, 0.08f, 1.0f);
            param.mZoom = -0.2f;
            param.mScale = 0.0f;
            atn::RenderConfig::GetInstance()->SetUnk374(param);
        } else if (!GameTask::GetInstance()->IsDeletedTask()) {
            float rate = player->GetStatus()->mHP / (float)player->GetStatus()->mUnkE8.mUnk84;
            if (player->GetCtrlMode() == 6 && player->GetUnk560() == 0x1C) {
                rate = 0.0f;
            }
            float diff = atn::Lerp(-0.25f, -1.0f, 0.5f * (rate * rate + rate)) - mUnk4C;
            if (diff > 0.0f) {
                mUnk4C += MIN(diff, 0.05f * atn::RenderConfig::GetInstance()->GetFrameStep());
            } else if (diff < 0.0f) {
                mUnk4C += MAX(diff, -0.04f * atn::RenderConfig::GetInstance()->GetFrameStep());
            }
            mUnk4C = MIN(1.0f, MAX(-1.0f, mUnk4C));
            atn::RenderConfig::Unk374 param = atn::RenderConfig::GetInstance()->GetUnk374();
            param.mEnabled = !(mUnk4C < -0.8f);
            mUnk48 += atn::RenderConfig::GetInstance()->GetFrameStep();
            if (mUnk48 >= 60.0f) {
                mUnk48 -= 60.0f;
            }
            float wave = atn::math::fn_803D6E7C(2.0f * (float)M_PI * (mUnk48 / 60.0f));
            param.mAngle = atn::math::DegreeToRadian(1.6f + 0.05f * wave);
            param.mColor.Set(0.0f, 0.3f, 0.3f, 1.0f);
            param.mZoom = mUnk4C + 0.05f * wave;
            param.mScale = 0.0f;
            atn::RenderConfig::GetInstance()->SetUnk374(param);
        }

        // Enemies that the player can slash.
        float nearest = 1.0e16f;
        int nearestIndex = 0;
        if (player->fn_80179FA8()) {
            for (EnemyTask* enemy = EnemyManager::GetInstance()->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
                if (mUnk85C.full()) {
                    break;
                }
                if (!enemy->GetStatus()->GetUnk0C_20() && enemy->IsUnkD() && !enemy->IsUnkJ() &&
                    enemy->GetUnk12A4_04() && enemy->IsUnkG()) {
                    atn::Vector3 center = player->GetPosition();
                    center.y += player->GetUnk5B0();
                    const atn::SimpleVector<CharaTask::DamageSphere>& spheres = enemy->GetDamageSpheres();
                    float best = 1.0e16f;
                    int bestIndex = -1;
                    for (unsigned int i = 0; i < spheres.size(); i++) {
                        atn::Vector3 offset = spheres[i].mPosition - center;
                        float height = MAX(0.0f, atn::fn_80013404(offset.y) - 60.0f);
                        float distance = atn::Vector3(offset.x, height, offset.z).fn_8000D3A4();
                        distance -= spheres[i].mRadius;
                        if (offset.GetSquareLengthXZ() > 0.001f) {
                            atn::Vector3 direction(offset.x, 0.0f, offset.z);
                            direction.fn_800F7FF0();
                            distance += 6.0f * (1.0f - direction.fn_801A03E8(player->fn_8014052C()));
                        }
                        if (distance < 60.0f) {
                            if (nearest > distance) {
                                nearest = distance;
                                nearestIndex = mUnk85C.size();
                            }
                            if (enemy == mUnk764.mUnk0C) {
                                nearest = 0.0f;
                                nearestIndex = mUnk85C.size();
                            }
                            if (distance < best) {
                                best = distance;
                                bestIndex = i;
                            }
                        }
                    }
                    if (bestIndex >= 0) {
                        mUnk85C.push_back(enemy);
                    }
                }
            }
        }
        if (!mUnk85C.empty()) {
            switch (mUnk764.mUnk00) {
                case 1:
                    mUnk764.mUnk00 = 14;
                case 10:
                    if (mLeverRotate != 0) {
                        mLeverRotate->MeltTask();
                        atn::Vector3 direction = mUnk85C[nearestIndex]->GetPosition() - player->GetPosition();
                        direction.fn_800F7FF0();
                        atn::DirectionToRotation(direction);
                        float angle =
                            GameTask::GetInstance()->GetCamera().GetCamera().fn_80116E6C().y - direction.y;
                        angle = atn::NormalizeDegree(atn::RadToDeg(angle));
                        float now = mLeverRotate->GetVariableFloat("stickRot")->GetValue(0, 0);
                        angle = atn::Lerp(now, angle, 0.25f);
                        mLeverRotate->SetVariableFloat("stickRot", angle);
                    }
                    break;
            }
        }

        // Help for the buttons.
        int isChanged = 0;
        if (mUnk764.mUnk00 != mUnk748.mUnk00) {
            isChanged = 1;
            memcpy(&mUnk780, &mUnk748, sizeof(mUnk780));
            if (mUnk764.mUnk00 == 6 && mUnk764.mUnk04 == 2) {
                mUnk2660 |= 0x20;
            }
        }
        if (mUnk764.mUnk00 >= 0 && mUnk764.mUnk04 != 12 && mUnk764.mUnk04 != 13) {
            fn_803E3468(mButtonROpen, mButtonArrow, &mUnk764, 0);
        }
        if (mUnk780.mUnk00 >= 0 && mUnk780.mUnk04 != 12 && mUnk780.mUnk04 != 13) {
            fn_803E3468(mButtonRClose, 0, &mUnk780, 0);
        }
        if (isChanged) {
            mButtonROpen->fn_803D2A54();
            mButtonRClose->fn_803D2A54();
            if (mReactionOpen[mUnk764.mUnk18]->IsFinished()) {
                mReactionOpen[mUnk764.mUnk18]->fn_803D2A54();
            }
        }
        int isLeftChanged = 0;
        if (mUnk7C0.mUnk00 != mUnk7F8.mUnk00) {
            isLeftChanged = 1;
            memcpy(&mUnk7DC, &mUnk7F8, sizeof(mUnk7DC));
        }
        int isSeek = 0;
        if (mUnk7C0.mUnk00 >= 0) {
            fn_803E3468(mButtonLOpen, 0, &mUnk7C0, 0);
            if (Config::GetInstance()->GetUI().mShowActionIcon && mUnk7C0.mUnk00 == 17) {
                isSeek = 1;
                if (mSeekShineOpen->IsFinished()) {
                    mSeekShine->MeltTask();
                } else {
                    if (mSeekShineOpen->GetTimer() <= 0.0f) {
                        mSeekShineOpen->SetTimer(1.0f);
                        if (GameTask::GetInstance() != 0 && GameTask::GetInstance()->GetScene() != 0 &&
                            GameTask::GetInstance()->GetScene()->IsQueriedTask() &&
                            GameTask::GetInstance()->GetScene()->fn_803CC900() > 0) {
                            mUnk2660 |= 0x10;
                            mUnk265C = 1;
                        }
                    }
                    mSeekShineOpen->MeltTask();
                }
            }
        }
        if (!isSeek) {
            mUnk838--;
            if (mUnk838 < 0) {
                mUnk838 = 0;
                mSeekShineOpen->fn_803D2A54();
            }
        } else {
            mUnk838 = 90;
        }
        if (mUnk7DC.mUnk00 >= 0) {
            fn_803E3468(mButtonLClose, 0, &mUnk7DC, 0);
        }
        if (isLeftChanged) {
            mButtonLOpen->fn_803D2A54();
            mButtonLClose->fn_803D2A54();
        }

        if (camera->GetMode() != 6 && camera->GetMode() != 5) {
            if (mUnk764.mUnk00 == 10 && mSlashShine != 0 && mUnk764.mUnk0C != 0) {
                mSlashShine->MeltTask();
                const atn::Matrix3x4* head = mUnk764.mUnk0C->GetModel()->GetNodeMatrix("head");
                atn::Vector3 position =
                    head != 0 ? head->GetTranslation() : mUnk764.mUnk0C->fn_80198C00()->GetShape().mEnd;
                position.y += 2.0f;
                atn::Vector3 screenPosition = atn::RenderManager::GetInstance()->GetScreenPosition(position);
                if (screenPosition.z >= 0.0f && screenPosition.z <= 1.0f) {
                    mPointSlash->MeltTask();
                    if (mPointSlash->IsFinished()) {
                        mPointSlash->SetTimer(5.0f);
                    }
                    mPointSlash->SetVariablePos("base_point", screenPosition.x, 0);
                    mPointSlash->SetVariablePos("base_point", screenPosition.y, 1);
                }
            }
            if (player->GetUnk12A4_80() && !player->GetUnkC48() && !player->GetUnk12A7_20() &&
                player->GetUnk648() != 0 && player->GetUnk648()->GetCategory() == 0 &&
                GameTask::GetInstance()->fn_803761A4()) {
                for (unsigned int i = 0; i < mUnk85C.size(); i++) {
                    if (mUnk85C[i] != mUnk764.mUnk0C) {
                        const atn::Matrix3x4* head = mUnk85C[i]->GetModel()->GetNodeMatrix("head");
                        atn::Vector3 position =
                            head != 0 ? head->GetTranslation() : mUnk85C[i]->fn_80198C00()->GetShape().mEnd;
                        position.y += 2.0f;
                        atn::Vector3 screenPosition =
                            atn::RenderManager::GetInstance()->GetScreenPosition(position);
                        if (screenPosition.z >= 0.0f && screenPosition.z <= 1.0f) {
                            mPointSlashes[i]->MeltTask();
                            mPointSlashes[i]->SetVariablePos("base_point", screenPosition.x, 0);
                            mPointSlashes[i]->SetVariablePos("base_point", screenPosition.y, 1);
                        }
                    }
                }
            }
            if (player->GetCtrlMode() == 6 && player->GetUnk560() == 15) {
                chr::ControlWallUp* control = static_cast<chr::ControlWallUp*>(player->fn_80318F90());
                control->SetUnk50(0);
                atn::Vector3 from = player->GetUnkF60().mUnk0C;
                atn::static_vector<std::pair<atn::Vector3, EnemyTask*>, 5> targets;
                for (EnemyTask* enemy = EnemyManager::GetInstance()->GetHead(); enemy != 0;
                     enemy = enemy->GetNext()) {
                    if (enemy->IsUnkD()) {
                        atn::Vector3 target;
                        if (enemy->GetWallSlashTarget(target)) {
                            targets.push_back(std::make_pair(target, enemy));
                        }
                        if (targets.full()) {
                            break;
                        }
                    }
                }
                float nearestDistance = 900.0f;
                int index = -1;
                for (unsigned int i = 0; i < targets.size(); i++) {
                    atn::Vector3 position = targets[i].first;
                    float distance = (from - position).GetSquareLengthXZ();
                    float height = from.y - position.y;
                    if (height > -40.0f && height < 80.0f && distance < nearestDistance) {
                        index = i;
                        nearestDistance = distance;
                    }
                }
                if (index >= 0) {
                    mUnk874->MeltTask();
                    atn::Vector3 screenPosition =
                        atn::RenderManager::GetInstance()->GetScreenPosition(targets[index].first);
                    mUnk874->SetVariablePos("base_point", screenPosition.x, 0);
                    mUnk874->SetVariablePos("base_point", screenPosition.y, 1);
                    control->SetUnk50(targets[index].second);
                }
                int count = 0;
                for (unsigned int i = 0; i < targets.size(); i++) {
                    if (index != i) {
                        mUnk878[count]->MeltTask();
                        atn::Vector3 screenPosition =
                            atn::RenderManager::GetInstance()->GetScreenPosition(targets[i].first);
                        mUnk878[count]->SetVariablePos("base_point", screenPosition.x, 0);
                        mUnk878[count]->SetVariablePos("base_point", screenPosition.y, 1);
                        count++;
                    }
                    if (count >= 4) {
                        break;
                    }
                }
            }
        }

        fn_803E0E10(player, &mPlayer, -1);

        if (mUnk728 != 0) {
            Config::GetInstance()->GetPlayer();
            int type = SetConfig::GetInstance()->GetUnk04();
            if (mUnk724 == 0) {
                mLeverOpen[0]->fn_803D213C();
                mLeverLoop[0]->fn_803D2A54();
                mLeverOpen[1]->fn_803D213C();
                mLeverLoop[1]->fn_803D2A54();
                mLeverOpen[type]->fn_803D2A54();
                atn::SE::Play(sSoundNames[0], 1.0f, 0, -1);
            }
            if (!mLeverOpen[type]->IsFinished()) {
                mLeverOpen[type]->MeltTask();
            } else {
                mLeverLoop[type]->MeltTask();
            }
            mUnk724++;
        } else {
            mUnk724 = 0;
        }
        mUnk728 = 0;
        if (mUnk738 != 0) {
            atn::Vector4 uv(0.0f, 0.0f, 0.0f, 0.0f);
            uv = Config::GetInstance()->GetKeyInput().fn_80124C6C(0);
            mEventButtonLoop->SetVariableUv("btnUv", uv);
            mEventButtonLoop->SetVariableUv("btnUvMask", uv);
            mEventButton->SetVariableUv("btnUv", uv);
            mEventButton->SetVariableUv("btnUvMask", uv);
            if (mUnk734 == 0) {
                mEventButton->fn_803D2A54();
                mEventButtonLoop->fn_803D2A54();
                atn::SE::Play(sSoundNames[0], 1.0f, 0, -1);
            }
            if (mEventButtonLoop->GetTimer() < 5.0f) {
                mEventButtonLoop->MeltTask();
            } else {
                mEventButton->MeltTask();
            }
            mUnk734++;
        } else {
            mUnk734 = 0;
        }
        mUnk738 = 0;

        // HP over the player.
        {
            atn::Vector3 position;
            atn::Vector3 screenPosition;
            CharaTask* chara = PlayerManager::GetInstance()->fn_8000DCF4();
            const atn::Matrix3x4* head = chara->GetModel()->GetNodeMatrix("head");
            position = head != 0 ? head->GetTranslation() : chara->fn_80198C00()->GetShape().mEnd;
            position.y += 5.0f;
            screenPosition = atn::RenderManager::GetInstance()->GetScreenPosition(position);
            if ((!chara->GetStatus()->GetUnk0C_20() || chara->IsUnkD()) && chara->HasUnk648() &&
                SetConfig::GetInstance()->GetUnk0C()) {
                mUnk5B8->MeltTask();
                mUnk5B8->SetVariablePos("base_point", screenPosition.x, 0);
                mUnk5B8->SetVariablePos("base_point", screenPosition.y, 1);
                mUnk5B8->SetVariableFloat("hpRate",
                                          chara->GetStatus()->mHP / (float)chara->GetStatus()->mUnkE8.mUnk84);
                mUnk5B8->SetVariableFloat("hpColR", 130.0f);
                mUnk5B8->SetVariableFloat("hpColG", 208.0f);
                mUnk5B8->SetVariableFloat("hpColB", 80.0f);
                unsigned int flags = chara->fn_801799BC();
                if ((flags & 1) == 1 || (flags & 4) == 4 || (flags & 8) == 8) {
                    mUnk5B8->SetVariableFloat("heal", 1.0f);
                } else {
                    mUnk5B8->fn_803D2A54();
                    mUnk5B8->SetVariableFloat("heal", 0.0f);
                }
            }
        }

        // The own side.
        if (camera->GetMode() != 6 || MP::Manager2::Instance() != 0) {
            if (GameTask::GetInstance() != 0 && !GameTask::GetInstance()->GetNextSceneInfo().HasUnk2C()) {
                fn_803DF648(1);
            }
            for (unsigned int i = 0; i < mUnk2F0.size(); i++) {
                int index = i;
                PlayerInfo* info = mUnk2F0[i];
                CharaTask* chara = info->mChara;
                fn_803E0E10(chara, mUnk2F0[i], index);
                if (MP::Manager2::Instance() != 0 &&
                    (MP::Manager2::Instance()->fn_803D6E1C() != 0 || !MP::Manager2::Instance()->fn_803D7060())) {
                    if (mIconInfos[index].mCurrent >= 0) {
                        mIconInfos[index].mAnim[mIconInfos[index].mCurrent]->fn_803D215C();
                        mIconInfos[index].mCurrent = -1;
                    }
                    continue;
                }
                if (chara->GetStatus()->GetUnk0C_20() && mIconInfos[index].mCurrent >= 0) {
                    if (!mIconInfos[index].mAnim[1]->IsFinished()) {
                        mIconInfos[index].mAnim[1]->fn_803D215C();
                        mIconInfos[index].mCurrent = -1;
                    }
                    if (!mIconInfos[index].mAnim[0]->IsFinished()) {
                        mIconInfos[index].mAnim[0]->fn_803D215C();
                        mIconInfos[index].mCurrent = -1;
                    }
                }
                if (Config::GetInstance()->GetUI().mShowPlayerUI) {
                    int current = mIconInfos[index].mCurrent;
                    if (current >= 0) {
                        atn::D2A_TaskInstance* anim = mIconInfos[index].mAnim[current];
                        anim->MeltTask();
                        anim->SetVariableFloat("line", (float)index);
                        if (current == 0) {
                            int time = (int)(chara->GetUnkFBC() - chara->GetUnkFB8());
                            int frame = fn_803CE8A8(time);
                            int seconds = fn_803CE854(time);
                            if (seconds < 0) {
                                seconds = 0;
                            }
                            anim->SetVariableNumber("num", seconds, 0);
                            anim->SetVariableNumber("num01", seconds, 0);
                            anim->SetVariableNumber("num02", seconds, 0);
                            float timer = anim->GetTimer();
                            float last = anim->GetLastFrame();
                            if (chara->GetUnkFB8() <= 0.0f && timer < last) {
                                anim->fn_803D215C();
                            } else if (!(timer < 44.0f)) {
                                anim->SetTimer(75.0f - (float)frame);
                            }
                        }
                        if (anim->IsFinished()) {
                            mIconInfos[index].mCurrent = -1;
                        }
                    }
                    for (unsigned int j = 0; j < mOneshotParams.size(); j++) {
                        if (mOneshotParams[j].mChara == chara) {
                            int type = mOneshotParams[j].mType;
                            mIconInfos[index].mCurrent = type;
                            mIconInfos[index].mAnim[type]->fn_803D2A60();
                            mIconInfos[index].mAnim[type]->SetVariableString(
                                "voiceMsg", GameTextList::GetInstance()->GetText(type + 227));
                            if (type == 1) {
                                mUnk2660 |= 0x40;
                            }
                        }
                    }
                } else {
                    mIconInfos[index].mCurrent = -1;
                }
                if (info->mVisible) {
                    info->mUnk00 = MIN(info->mUnk00 + 1, 20);
                } else {
                    info->mUnk00 = MAX(info->mUnk00 - 1, 0);
                }
                if (!info->mVisible && info->mUnk00 <= 0) {
                    info->mChara = 0;
                }
            }
            mOneshotParams.clear();
        }

        // HP of the bosses.
        if (camera->GetMode() != 6) {
            int count = 0;
            for (EnemyTask* enemy = EnemyManager::GetInstance()->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
                const CharaStatus* status = enemy->GetStatus();
                float rate = status->mHP / (float)status->mUnkE8.mUnk84;
                float mpRate = status->mUnkE8.mUnk88 > 0 ? status->mUnk08 / status->mUnkE8.mUnk88 : 0.0f;
                if (enemy->GetUnk12A5_40()) {
                    int isVisible = 1;
                    if (enemy->IsFreezeTask() || enemy->GetStatus()->GetUnk0C_20() || enemy->IsUnkJ() ||
                        enemy->GetAIData()->mUnkC0 == 0) {
                        isVisible = 0;
                    }
                    if (!isVisible && enemy->GetUnk146C() == 5 && GameTask::GetInstance() != 0) {
                        if (enemy->GetCharaId() == 301701 && (GameTask::GetInstance()->GetGlobalFlag(0x4BA) == 0x1E ||
                                                              GameTask::GetInstance()->GetGlobalFlag(0x4C2) == 0xE)) {
                            isVisible = 1;
                        }
                        if (GameTask::GetInstance()->GetGlobalFlag(0x4BA) == 0x1F ||
                            GameTask::GetInstance()->GetGlobalFlag(0x4C2) == 0xF) {
                            isVisible = 1;
                        }
                    }
                    if (!Config::GetInstance()->GetUI().mShowPlayerUI) {
                        isVisible = 0;
                    }
                    if (isVisible) {
                        if (count == 0) {
                            mBossFrame->MeltTask();
                            mBossFrame->SetVariableString("boss_name", enemy->GetUnk60()->mShortName);
                            mBossFrame->SetVariableFloat("frameOn", 1.0f);
                        }
                        if (count == 1) {
                            mBossFrame->SetVariableFloat("frameOn", 0.0f);
                        }
                        mBossHp[count]->MeltTask();
                        mBossHp[count]->SetVariableFloat("hpRate", rate);
                        if (status->mUnkE8.mUnk8C > 0.0f && rate < 1.0f) {
                            mBossHp[count]->SetVariableFloat("heal", 1.0f);
                        } else {
                            mBossHp[count]->SetVariableFloat("heal", 0.0f);
                        }
                        count++;
                    }
                }
            }
        }

        // Marks of the targets.
        if (!mTargetLockInfos.empty() && BattleTask::GetInstance() != 0) {
            BattleTask::GetInstance()->fn_8010D320(mTargetLockInfos[0].mPosition);
        }
        for (unsigned int i = 0; i < mTargetLockInfos.size(); i++) {
            if (mTargetLockInfos[i].mScreenPosition.x < -200.0f || 1000.0f < mTargetLockInfos[i].mScreenPosition.x ||
                mTargetLockInfos[i].mScreenPosition.y < -200.0f || 1000.0f < mTargetLockInfos[i].mScreenPosition.y ||
                mTargetLockInfos[i].mScreenPosition.z < 0.0f || 1.0f < mTargetLockInfos[i].mScreenPosition.z) {
                continue;
            }
            mObjectLock[i]->MeltTask();
            mObjectLock[i]->SetVariablePos("base_point", mTargetLockInfos[i].mScreenPosition.x, 0);
            mObjectLock[i]->SetVariablePos("base_point", mTargetLockInfos[i].mScreenPosition.y, 1);
            mObjectLock[i]->SetVariablePos("base_scale", 0.01f * mTargetLockInfos[i].mScale.x, 2);
            mObjectLock[i]->SetVariablePos("base_scale", 0.01f * mTargetLockInfos[i].mScale.y, 3);
        }
        mTargetLockInfos.clear();
        if (!mAspectEvent->IsFinished()) {
            mAspectEvent->MeltTask();
        }
        if (!mObjectLockHit->IsFinished()) {
            atn::Vector3 a = mUnk888;
            a = atn::RenderManager::GetInstance()->GetScreenPosition(a);
            atn::Vector3 b = mUnk894;
            b = atn::RenderManager::GetInstance()->GetScreenPosition(b);
            atn::Vector2 center(0.5f * (a.x + b.x), 0.5f * (a.y + b.y));
            atn::Vector2 size(0.5f * atn::fn_80013404(a.x - b.x), 0.5f * atn::fn_80013404(a.y - b.y));
            size.x += 12.0f;
            size.y += 12.0f;
            mObjectLockHit->MeltTask();
            mObjectLockHit->SetVariablePos("base_point", center.x, 0);
            mObjectLockHit->SetVariablePos("base_point", center.y, 1);
            mObjectLockHit->SetVariablePos("base_scale", 0.01f * size.x, 2);
            mObjectLockHit->SetVariablePos("base_scale", 0.01f * size.y, 3);
        }

        // Message that the map is new.
        if (mUnkD8C > 0 && mUnkD84 == 0) {
            mNewMapOpen->fn_803D2A54();
            mNewMapLoop->fn_803D2A54();
            mNewFlashCount = 0;
            mUnkD84 = 1;
            mUnkD88 = mUnkD8C;
        }
        if (mUnkD84 != 0) {
            atn::Vector4 uv(0.0f, 0.0f, 0.0f, 0.0f);
            atn::Pad::GetInstance()->fn_800A58D0(atn::Pad::PORT_0);
            wchar_t text[32];
            memset(text, 0, sizeof(text));
            switch (mUnkD88) {
                case 1:
                    wcscpy(text, GameTextList::GetInstance()->GetText(451));
                    uv = Config::GetInstance()->GetKeyInput().fn_80124C6C(0);
                    break;
                case 2:
                    wcscpy(text, GameTextList::GetInstance()->GetText(452));
                    uv = Config::GetInstance()->GetKeyInput().fn_80124C6C(8);
                    break;
            }
            mNewMapOpen->SetVariableString("string0001(1)", text);
            mNewMapOpen->SetVariableString("string0002(1)", text);
            mNewMapLoop->SetVariableString("string0001(1)", text);
            mNewMapLoop->SetVariableString("string0002(1)", text);
            mNewMapOpen->SetVariableUv("btnUv", uv);
            mNewMapOpen->SetVariableUv("btnUvMask", uv);
            mNewMapLoop->SetVariableUv("btnUv", uv);
            mNewMapLoop->SetVariableUv("btnUvMask", uv);
            float last = mNewMapLoop->GetLastFrame() - 1.0f;
            if (mNewMapLoop->GetTimer() >= last) {
                mNewMapLoop->fn_803D2A54();
                mNewFlashCount++;
            }
            if (mNewFlashCount < mNewFlashCountMax || mNewFlashInfinity) {
                if (mNewMapOpen->GetTimer() <= 7.0f) {
                    mNewMapOpen->MeltTask();
                }
                if (mNewMapOpen->GetTimer() >= 7.0f) {
                    mNewMapLoop->MeltTask();
                }
            } else {
                if (mNewMapOpen->GetTimer() <= 7.0f) {
                    mNewMapOpen->SetTimer(6.0f);
                }
                if (mNewMapOpen->GetTimer() < mNewMapOpen->GetLastFrame()) {
                    mNewMapOpen->MeltTask();
                } else {
                    mUnkD84 = 0;
                    mUnkD88 = 0;
                    mNewFlashInfinity = 0;
                    mNewFlashCount = 0;
                    mNewMapLoop->fn_803D2A54();
                }
                mUnkD8C = 0;
            }
        }

        // Marks of the access points.
        if (camera->GetMode() != 6 && camera->GetMode() != 5) {
            for (int i = 0; i < 8; i++) {
                atn::D3AnimeInstance* open = 0;
                atn::D3AnimeInstance* loop = 0;
                if (i < (int)mAccessPoints.size()) {
                    const AccessPoint& point = mAccessPoints[i];
                    float start = 0.0f;
                    atn::Vector3 direction =
                        GameTask::GetInstance()->GetCamera().GetCamera().GetPosition() - point.mPosition;
                    float distance = direction.fn_8000D3A4();
                    direction.fn_800F7FF0();
                    if (distance < 7.0f) {
                        continue;
                    }
                    switch (point.mType) {
                        case 5:
                            open = mAccessPointAnimes[i].mOpen;
                            loop = mAccessPointAnimes[i].mLoop;
                            start = open->GetModel()->GetLastFrame();
                            break;
                        case 2:
                            open = mAccessPointAnimes[i].mHostileOpen;
                            loop = mAccessPointAnimes[i].mHostileLoop;
                            start = 5.0f;
                            break;
                        case 1:
                        case 3:
                            open = mAccessPointAnimes[i].mEventOpen;
                            loop = mAccessPointAnimes[i].mEventLoop;
                            start = 5.0f;
                            break;
                        case 4:
                            open = mAccessPointAnimes[i].mLargeOpen;
                            loop = mAccessPointAnimes[i].mLargeLoop;
                            start = 5.0f;
                            break;
                    }
                    if (open != 0 && loop != 0) {
                        if (point.mUnk18) {
                            if (point.mType == 5) {
                                loop->GetModel()->SetLoop(0);
                                float last = loop->GetModel()->GetLastFrame();
                                if (loop->GetModel()->GetTimer() < last) {
                                    loop->MeltTask();
                                }
                                open->GetModel()->fn_803D2A60();
                            } else {
                                if (open->GetModel()->GetTimer() < start) {
                                    open->GetModel()->SetTimer(start);
                                }
                                open->MeltTask();
                                loop->GetModel()->fn_803D2A60();
                            }
                        } else if (point.mUnk14) {
                            if (point.mType == 5) {
                                loop->GetModel()->SetLoop(0);
                                float last = loop->GetModel()->GetLastFrame();
                                if (loop->GetModel()->GetTimer() < last) {
                                    loop->MeltTask();
                                }
                            } else {
                                float last = open->GetModel()->GetLastFrame();
                                if (open->GetModel()->GetTimer() < last) {
                                    open->MeltTask();
                                }
                                loop->GetModel()->fn_803D2A60();
                            }
                        } else {
                            if (point.mType != 5 && open->GetModel()->GetTimer() > start) {
                                open->GetModel()->fn_803D2A60();
                            }
                            int count = mAccessPoints.size();
                            for (unsigned int j = 0; j < mAccessPoints.size(); j++) {
                                if (mAccessPoints[j].mUnk18) {
                                    count--;
                                }
                            }
                            if (point.mType == 5 && mUnkD6C > 0 && mUnkD6C >= count &&
                                0.0f == open->GetModel()->GetTimer()) {
                                open->GetModel()->SetTimer(start);
                            }
                            if (open->GetModel()->GetTimer() < start) {
                                if (mReactionOpen[0]->IsFinished() || mReactionOpen[0]->IsFreezeTask()) {
                                    open->MeltTask();
                                }
                            } else if (open->GetModel()->GetTimer() >= start) {
                                loop->GetModel()->SetLoop(1);
                                loop->MeltTask();
                            }
                        }
                    }
                    atn::Vector3 position = point.mPosition + direction * 3.0f;
                    direction.y = 0.0f;
                    direction.fn_800F7FF0();
                    if (loop != 0) {
                        // Turns only slowly to the camera.
                        atn::Vector3 now = atn::Vector3(0.0f, 0.0f, 1.0f).fn_8010F6FC(loop->GetRotation());
                        direction = now + direction;
                        direction.fn_800F7FF0();
                        direction = now + direction;
                        direction.fn_800F7FF0();
                    }
                    atn::Vector3 rotation = atn::fn_80011034(direction);
                    atn::Vector3 scaleMin(mAccessIconSizeMin, mAccessIconSizeMin, mAccessIconSizeMin);
                    atn::Vector3 scaleMax(mAccessIconSizeMax, mAccessIconSizeMax, mAccessIconSizeMax);
                    float range = MAX(mAccessIconDistMin, MIN(mAccessIconDistMax, distance));
                    float rate = range / (mAccessIconDistMax - mAccessIconDistMin);
                    atn::Vector3 scale(1.0f, 1.0f, 1.0f);
                    scale = atn::Lerp(scaleMax, scaleMin, rate);
                    if (open != 0) {
                        open->SetPosition(position);
                        open->SetRotation(atn::RotMatrixY(rotation.y));
                        open->SetScale(scale);
                        open->GetModel()->SetVariablePos("basePos", 0.0f, 0);
                        open->GetModel()->SetVariablePos("basePos", 0.0f, 1);
                        open->GetModel()->SetVariablePos("basePos", range, 4);
                        open->GetModel()->SetVariableFloat("moveU", rotation.y / ((float)M_PI / 2));
                        open->GetModel()->SetVariableFloat("moveV", rotation.y / ((float)M_PI / 2));
                    }
                    if (loop != 0) {
                        loop->SetPosition(position);
                        loop->SetRotation(atn::RotMatrixY(rotation.y));
                        loop->SetScale(scale);
                        loop->GetModel()->SetVariablePos("basePos", 0.0f, 0);
                        loop->GetModel()->SetVariablePos("basePos", 0.0f, 1);
                        loop->GetModel()->SetVariablePos("basePos", range, 4);
                        loop->GetModel()->SetVariableFloat("moveU", rotation.y / ((float)M_PI / 2));
                        loop->GetModel()->SetVariableFloat("moveV", rotation.y / ((float)M_PI / 2));
                    }
                } else {
                    mAccessPointAnimes[i].mOpen->GetModel()->fn_803D2A60();
                    mAccessPointAnimes[i].mLoop->GetModel()->fn_803D2A60();
                    mAccessPointAnimes[i].mHostileOpen->GetModel()->fn_803D2A60();
                    mAccessPointAnimes[i].mHostileLoop->GetModel()->fn_803D2A60();
                    mAccessPointAnimes[i].mEventOpen->GetModel()->fn_803D2A60();
                    mAccessPointAnimes[i].mEventLoop->GetModel()->fn_803D2A60();
                    mAccessPointAnimes[i].mLargeOpen->GetModel()->fn_803D2A60();
                    mAccessPointAnimes[i].mLargeLoop->GetModel()->fn_803D2A60();
                }
            }
        }
        mUnkD6C = mAccessPoints.size();
        for (unsigned int i = 0; i < mAccessPoints.size(); i++) {
            if (mAccessPoints[i].mUnk18) {
                mUnkD6C--;
            }
        }

        // Name of the place.
        if (mUnk2644 != 0) {
            mMapName->MeltTask();
            if (mUnk2650 > mUnk264C) {
                mMapName->SetTimerStep(-1.0f);
                if (mMapName->GetTimer() <= 0.0f) {
                    mUnk2644 = 0;
                }
            } else {
                mMapName->SetTimerStep(1.0f);
                if (mMapName->IsFinished()) {
                    mUnk2650++;
                }
            }
            const wchar_t* name = fn_802168BC(mUnk2648);
            int type = fn_80216908(mUnk2648);
            if (name != 0) {
                float width = atn::Font::GetInstance()->GetFontSizeUnicode(20.0f, name, 1, 1, 0.0f);
                mMapName->SetVariableString("mapName", name);
                mMapName->SetVariableFloat("strLength", width);
                mMapName->SetVariableFloat("type", (float)type);
            }
        }
    }

    // Bar with a help text.
    if (isPlaying || GameTask::GetInstance()->GetUnk54E4() == 0 || GameTask::GetInstance()->GetUnk54E4() == 7 ||
        GameTask::GetInstance()->GetUnk54E4() == 9 || GameTask::GetInstance()->GetUnk54E4() == 10 ||
        GameTask::GetInstance()->GetUnk54E4() == 14) {
        if (mMusic != 0 && !mMusic->IsFinished()) {
            mMusic->MeltTask();
        }
        mInfoBar->MeltTask();
        if (mInfo.mUnk00 != 0) {
            std::vector<std::wstring> lines;
            const wchar_t* help = 0;
            wchar_t text[256];
            memset(text, 0, sizeof(text));
            switch (mInfo.mUnk04) {
                case 0:
                    help = mInfo.mText.c_str();
                    break;
                case 1:
                    if (mInfo.mItem != 0 && mInfo.mSkill != 0) {
                        wchar_t name[256];
                        atn::swprintf(name, L"[%s]\0", mInfo.mItem->mName);
                        lines.push_back(name);
                        help = mInfo.mSkill->mHelp;
                    }
                    break;
                case 2:
                    if (mInfo.mChara != 0) {
                        if (!mInfo.mChara->HasWeakPoint(text)) {
                            atn::swprintf(text, L"??????\0");
                        }
                        help = text;
                    }
                    break;
            }
            if (help != 0) {
                fn_800E0000(&lines, help, 100000.0f, 16.0f, 1, 1, 0.0f, 0);
                while (lines.size() < 3) {
                    lines.push_back(L"\0");
                }
                mInfoBar->SetTimerStep(1.0f);
                mInfoBar->SetVariableString("desc0", lines[0].c_str());
                mInfoBar->SetVariableString("desc1", lines[1].c_str());
                mInfoBar->SetVariableString("desc2", lines[2].c_str());
                mInfoBar->SetVariableString("desc3", L"\0");
            }
            mUnkDB0 = 2;
        } else if (mUnkDB0 > 0) {
            mUnkDB0--;
            mInfoBar->SetTimerStep(1.0f);
        } else {
            mInfoBar->SetTimerStep(-1.0f);
        }
        if (mInfoBar->GetTimer() >= 10.0f) {
            mInfoBar->SetTimer(10.0f);
        }
        mInfo.mUnk00 = 0;
    }

    if (isPlaying || GameTask::GetInstance()->GetUnk54E4() == 0 || GameTask::GetInstance()->GetUnk54E4() == 7 ||
        GameTask::GetInstance()->GetUnk54E4() == 14) {
        // Numbers of the healings of the enemies.
        if (mHpHeal != 0) {
            for (unsigned int i = 0; i < mEnemyHealPopups.size(); i++) {
                const EnemyHealPopup& popup = mEnemyHealPopups[i];
                const atn::Matrix3x4* head = popup.mChara->GetModel()->GetNodeMatrix("head");
                atn::Vector3 position =
                    head != 0 ? head->GetTranslation() : popup.mChara->fn_80198C00()->GetShape().mEnd;
                position.y += 5.0f;
                atn::Vector3 screenPosition = atn::RenderManager::GetInstance()->GetScreenPosition(position);
                if (0.0f < screenPosition.z && screenPosition.z < 1.0f) {
                    mHpHeal->SetTimer((float)popup.mFrame);
                    mHpHeal->SetVariablePos("base_point", screenPosition.x, 0);
                    mHpHeal->SetVariablePos("base_point", screenPosition.y, 1);
                    mHpHeal->fn_801F4CB4("damage", popup.mValue, 0);
                    mHpHeal->fn_801F4CB4("damageSub", popup.mValue, 0);
                    mHpHeal->AdvanceTimer();
                    mHpHeal->fn_801F465C(1);
                }
            }
        }

        // HP over the nearest eight characters.
        if (SetConfig::GetInstance() == 0 || SetConfig::GetInstance()->GetUnk58().mUnk04 != 0) {
            atn::Vector3 center;
            if (PlayerManager::GetInstance()->fn_8000DCF4() != 0) {
                center = PlayerManager::GetInstance()->fn_8000DCF4()->GetPosition();
            }
            float distances[8];
            CharaTask* charas[8];
            float farthest = 1.0e16f;
            int index = 0;
            for (int i = 0; i < 8; i++) {
                distances[i] = farthest;
                charas[i] = 0;
            }
            for (EnemyTask* enemy = EnemyManager::GetInstance()->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
                if (!enemy->GetStatus()->GetUnk0C_20() && enemy->IsUnkD() && !enemy->IsUnkJ() &&
                    enemy->GetAIData()->mUnkC0 != 0 && enemy->GetUnk12A4_04() && !enemy->GetUnk12A5_40() &&
                    !(MP::Manager2::Instance() != 0 && MP::Manager2::Instance()->fn_804EB014(enemy))) {
                    float distance = (center - enemy->GetPosition()).GetSquareLength();
                    distance *= enemy->GetUnk1458();
                    if (fn_803E6C88(enemy)) {
                        distance = 0.01f;
                    }
                    int isVisible = 0;
                    if (TacView::GetInstance() != 0 && TacView::GetInstance()->GetUnkA70()) {
                        if (TacView::GetInstance()->GetUnk15D8().mUnk00 == 1) {
                            isVisible = 1;
                        }
                    } else if (camera->GetMode() != 6 || MP::Manager2::Instance() != 0) {
                        if (distance < 900.0f || (enemy->GetCtrlMode() == 6 && enemy->GetUnk560() == 0x16)) {
                            isVisible = 1;
                        }
                    }
                    if (isVisible && distance < farthest) {
                        distances[index] = distance;
                        charas[index] = enemy;
                        index = 7;
                        for (int i = 6; i >= 0; i--) {
                            if (distances[i] > distances[index]) {
                                index = i;
                            }
                        }
                    }
                }
            }
            for (PlayerTask* chara = PlayerManager::GetInstance()->GetHead(); chara != 0; chara = chara->GetNext()) {
                if (!chara->GetStatus()->GetUnk0C_20() && chara->IsUnkD() && chara->IsVisible() &&
                    chara->GetUnk12A4_04() &&
                    !(MP::Manager2::Instance() != 0 && MP::Manager2::Instance()->fn_804EB014(chara))) {
                    float distance = (center - chara->GetPosition()).GetSquareLength();
                    distance *= chara->GetUnk1458();
                    int isVisible = 0;
                    if (TacView::GetInstance() != 0 && TacView::GetInstance()->GetUnkA70()) {
                        if (TacView::GetInstance()->GetUnk15D8().mUnk00 == 1) {
                            isVisible = 1;
                        }
                    } else if (camera->GetMode() != 6 || MP::Manager2::Instance() != 0) {
                        if (MP::Manager2::Instance() != 0 &&
                            (distance < 900.0f || (chara->GetCtrlMode() == 6 && chara->GetUnk560() == 0x16))) {
                            isVisible = 1;
                        }
                    }
                    if (isVisible && distance < farthest) {
                        distances[index] = distance;
                        charas[index] = chara;
                        index = 7;
                        for (int i = 6; i >= 0; i--) {
                            if (distances[i] > distances[index]) {
                                index = i;
                            }
                        }
                    }
                }
            }
            atn::Vector3 position;
            atn::Vector3 screenPosition;
            for (int i = 0; i < 8; i++) {
                if (charas[i] != 0) {
                    const atn::Matrix3x4* head = charas[i]->GetModel()->GetNodeMatrix("head");
                    position = head != 0 ? head->GetTranslation() : charas[i]->fn_80198C00()->GetShape().mEnd;
                    position.y += 5.0f;
                    screenPosition = atn::RenderManager::GetInstance()->GetScreenPosition(position);
                    if (0.0f < screenPosition.z && screenPosition.z < 1.0f) {
                        mHp[i]->MeltTask();
                        mHp[i]->SetVariablePos("base_point", screenPosition.x, 0);
                        mHp[i]->SetVariablePos("base_point", screenPosition.y, 1);
                        mHp[i]->SetVariableFloat("leaderOn", 0.0f);
                        mHp[i]->SetVariableFloat("hpRate", charas[i]->GetStatus()->mUnk244 /
                                                               (float)charas[i]->GetStatus()->mUnkE8.mUnk84);
                        if (charas[i]->IsPlayer() || charas[i]->IsUnkL()) {
                            mHp[i]->SetVariableFloat("hpColR", 130.0f);
                            mHp[i]->SetVariableFloat("hpColG", 208.0f);
                            mHp[i]->SetVariableFloat("hpColB", 80.0f);
                        } else {
                            mHp[i]->SetVariableFloat("hpColR", 200.0f);
                            mHp[i]->SetVariableFloat("hpColG", 50.0f);
                            mHp[i]->SetVariableFloat("hpColB", 50.0f);
                            if (charas[i]->GetUnk1374_80()) {
                                mHp[i]->SetVariableFloat("leaderOn", 1.0f);
                            }
                        }
                        unsigned int flags = charas[i]->fn_801799BC();
                        if ((flags & 1) == 1 || (flags & 4) == 4) {
                            mHp[i]->SetVariableFloat("heal", 1.0f);
                        } else {
                            mHp[i]->fn_803D2A60();
                            mHp[i]->SetVariableFloat("heal", 0.0f);
                        }
                        if (charas[i]->GetUnk1374_80()) {
                            mHpShine[i]->MeltTask();
                            mHpShine[i]->SetVariablePos("base_point", screenPosition.x, 0);
                            mHpShine[i]->SetVariablePos("base_point", screenPosition.y, 1);
                        }
                    }
                }
            }
        }

        // Characters that are down.
        if (Config::GetInstance()->GetUI().mShowDownIcon) {
            unsigned int count = 0;
            atn::Vector3 position;
            atn::Vector3 screenPosition;
            for (PlayerTask* chara = FriendManager::GetInstance()->GetFriendTop(); chara != 0;
                 chara = chara->GetNext()) {
                if (!chara->IsUnkJ() && chara->GetUnkC54() && !chara->IsFreezeTask()) {
                    position = chara->GetModel()->GetNodeMatrix("hips")->GetTranslation();
                    position.y += 2.0f;
                    screenPosition = atn::RenderManager::GetInstance()->GetScreenPosition(position);
                    if (0.0f < screenPosition.z && screenPosition.z < 1.0f) {
                        mPointDown[count]->SetVariablePos("base_point", screenPosition.x, 0);
                        mPointDown[count]->SetVariablePos("base_point", screenPosition.y, 1);
                        if (chara->GetStatus()->GetUnk0C_20()) {
                            mPointDown[count]->MeltTask();
                            mPointDown[count]->SetStep(1.0f);
                            if (mPointDown[count]->IsFinished()) {
                                mPointDown[count]->SetTimer(50.0f);
                            }
                            if (chara->GetStatus()->mUnk224 > 0) {
                                mPointDown[count]->SetVariableString("string0002",
                                                                     GameTextList::GetInstance()->GetText(232));
                                mPointDown[count]->SetVariableString("string0006(1)",
                                                                     GameTextList::GetInstance()->GetText(232));
                                mPointDown[count]->SetVariableString("string0007(1)",
                                                                     GameTextList::GetInstance()->GetText(232));
                            } else {
                                mPointDown[count]->SetVariableString("string0002",
                                                                     GameTextList::GetInstance()->GetText(233));
                                mPointDown[count]->SetVariableString("string0006(1)",
                                                                     GameTextList::GetInstance()->GetText(233));
                                mPointDown[count]->SetVariableString("string0007(1)",
                                                                     GameTextList::GetInstance()->GetText(233));
                            }
                        }
                    }
                    count++;
                    if (count >= 6) {
                        break;
                    }
                }
            }
            if (MP::Manager2::Instance() != 0) {
                for (EnemyTask* enemy = EnemyManager::GetInstance()->GetHead(); enemy != 0;
                     enemy = enemy->GetNext()) {
                    if (MP::Manager2::Instance()->fn_804EB7C8(enemy) &&
                        MP::Manager2::Instance()->fn_804EB014(enemy) && !enemy->IsUnkJ() && enemy->GetUnkC54() &&
                        !enemy->IsFreezeTask()) {
                        position = enemy->GetModel()->GetNodeMatrix("hips")->GetTranslation();
                        position.y += 2.0f;
                        screenPosition = atn::RenderManager::GetInstance()->GetScreenPosition(position);
                        if (0.0f < screenPosition.z && screenPosition.z < 1.0f) {
                            mPointDown[count]->SetVariablePos("base_point", screenPosition.x, 0);
                            mPointDown[count]->SetVariablePos("base_point", screenPosition.y, 1);
                            if (enemy->GetStatus()->GetUnk0C_20()) {
                                mPointDown[count]->MeltTask();
                                mPointDown[count]->SetStep(1.0f);
                                if (mPointDown[count]->IsFinished()) {
                                    mPointDown[count]->SetTimer(50.0f);
                                }
                                if (enemy->GetStatus()->mUnk224 > 0) {
                                    mPointDown[count]->SetVariableString("string0002",
                                                                         GameTextList::GetInstance()->GetText(232));
                                    mPointDown[count]->SetVariableString("string0006(1)",
                                                                         GameTextList::GetInstance()->GetText(232));
                                    mPointDown[count]->SetVariableString("string0007(1)",
                                                                         GameTextList::GetInstance()->GetText(232));
                                } else {
                                    mPointDown[count]->SetVariableString("string0002",
                                                                         GameTextList::GetInstance()->GetText(233));
                                    mPointDown[count]->SetVariableString("string0006(1)",
                                                                         GameTextList::GetInstance()->GetText(233));
                                    mPointDown[count]->SetVariableString("string0007(1)",
                                                                         GameTextList::GetInstance()->GetText(233));
                                }
                            }
                        }
                        count++;
                        if (count >= 6) {
                            break;
                        }
                    }
                }
            }
        }

        // Help of an action in the middle or at its place.
        if (mUnk834 != 0) {
            fn_803E3468(mReactionShine[mUnk79C.mUnk18], 0, &mUnk79C, 1);
            if (mReactionShine[mUnk79C.mUnk18]->IsFinished()) {
                mUnk834 = 0;
                fn_803CF74C();
            }
        } else {
            if (mUnk764.mUnk00 == 6 && !IsUnkD8C()) {
                if (mReactionOpen[mUnk764.mUnk18]->GetTimer() <= 6.0f) {
                    fn_803E3468(mReactionOpen[mUnk764.mUnk18], 0, &mUnk764, 1);
                }
                if (mReactionOpen[mUnk764.mUnk18]->GetTimer() >= 6.0f) {
                    fn_803E3468(mReactionLoop[mUnk764.mUnk18], mReactionArrow[mUnk764.mUnk18], &mUnk764, 1);
                }
            }
            if (mUnk780.mUnk00 == 6) {
                if (!IsUnkD8C()) {
                    if (mReactionOpen[mUnk780.mUnk18]->GetTimer() <= 6.0f) {
                        mReactionOpen[mUnk780.mUnk18]->SetTimer(7.0f);
                    }
                    if (!IsUnkD8C()) {
                        fn_803E3468(mReactionOpen[mUnk780.mUnk18], 0, &mUnk780, 1);
                    }
                }
                if (mUnk764.mUnk00 != 6 && mReactionOpen[mUnk780.mUnk18]->IsFinished()) {
                    fn_803CF74C();
                }
            }
        }
        mUnkD60.Set(0.0f, 0.0f, 0.0f);
        if (mUnkD3C != 0) {
            atn::Vector3 position = mAccessPoint.mPosition;
            if (mAccessPoint.mChara != 0) {
                const atn::Matrix3x4* head = mAccessPoint.mChara->GetModel()->GetNodeMatrix("head");
                position = head != 0 ? head->GetTranslation() + atn::Vector3(0.0f, 5.0f, 0.0f)
                                     : mAccessPoint.mChara->GetPosition() + atn::Vector3(0.0f, 15.0f, 0.0f);
            }
            mUnkD60 = atn::RenderManager::GetInstance()->GetScreenPosition(position);
        } else {
            mUnkD60.x = atn::GraphicsDevice::GetInstance()->fn_803D71BC() / 2.0f;
            mUnkD60.y = atn::GraphicsDevice::GetInstance()->fn_803D71CC() / 2.0f;
        }
        float offset = 0.0f;
        if (mUnk764.mUnk04 == 12 || mUnk764.mUnk04 == 13) {
            offset = 30.0f;
        }
        mReactionOpen[mUnk764.mUnk18]->SetVariablePos("basePos", mUnkD60.x, 0);
        mReactionOpen[mUnk764.mUnk18]->SetVariablePos("basePos", mUnkD60.y + offset, 1);
        mReactionLoop[mUnk764.mUnk18]->SetVariablePos("basePos", mUnkD60.x, 0);
        mReactionLoop[mUnk764.mUnk18]->SetVariablePos("basePos", mUnkD60.y + offset, 1);
        mReactionShine[mUnk764.mUnk18]->SetVariablePos("basePos", mUnkD60.x, 0);
        mReactionShine[mUnk764.mUnk18]->SetVariablePos("basePos", mUnkD60.y + offset, 1);
        if (mReactionArrow[mUnk764.mUnk18] != 0) {
            mReactionArrow[mUnk764.mUnk18]->SetVariablePos("basePos", mUnkD60.x, 0);
            mReactionArrow[mUnk764.mUnk18]->SetVariablePos("basePos", mUnkD60.y + offset, 1);
        }

        // Marks over the player.
        if (mItemPop != 0 && !mItemPop->IsFinished()) {
            mItemPop->MeltTask();
            CharaTask* chara = PlayerManager::GetInstance() != 0 ? PlayerManager::GetInstance()->fn_8000DCF4() : 0;
            if (chara != 0) {
                atn::Vector3 position = chara->GetPosition() + atn::Vector3(0.0f, 20.0f, 0.0f);
                if (chara->fn_803D71D4() != 0 && chara->GetUnk12A7_40()) {
                    position = chara->GetPosition() + atn::Vector3(0.0f, 13.0f, 0.0f);
                }
                atn::Vector3 screenPosition = atn::RenderManager::GetInstance()->GetScreenPosition(position);
                if (0.0f <= screenPosition.z && screenPosition.z <= 1.0f) {
                    mItemPop->SetVariablePos("pos0001(1)", screenPosition.x, 0);
                    mItemPop->SetVariablePos("pos0001(1)", screenPosition.y, 1);
                }
            }
        }
        if (mItemAtari != 0 && !mItemAtari->IsFinished()) {
            mItemAtari->MeltTask();
            CharaTask* chara = PlayerManager::GetInstance() != 0 ? PlayerManager::GetInstance()->fn_8000DCF4() : 0;
            if (chara != 0) {
                atn::Vector3 screenPosition = atn::RenderManager::GetInstance()->GetScreenPosition(
                    chara->GetPosition() + atn::Vector3(0.0f, 20.0f, 0.0f));
                if (0.0f <= screenPosition.z && screenPosition.z <= 1.0f) {
                    mItemAtari->SetVariablePos("pos0001(1)", screenPosition.x, 0);
                    mItemAtari->SetVariablePos("pos0001(1)", screenPosition.y, 1);
                }
            }
        }
    }
    GameUI::GetInstance()->fn_803CF740();
}

void GameUI::fn_803D7850(CharaTask* from, CharaTask* to, int index, int a) {
    BattleCharaTask* fromChara = static_cast<BattleCharaTask*>(from);
    BattleCharaTask* toChara = static_cast<BattleCharaTask*>(to);
    atn::Vector3 start = fromChara->GetUnk148C();
    atn::Vector3 end = toChara->GetUnk148C();
    atn::Vector3 direction = end - start;
    direction.y = 0.0f;
    float distance = direction.fn_8000D3A4();
    if (!(distance - (fromChara->GetUnk1498() * 1.5f + toChara->GetUnk1498() * 1.5f) > 1.0f)) {
        return;
    }

    TacViewEffParent* effect = &mUnk15BC[index];
    direction.fn_800F7FF0();
    start += direction * fromChara->GetUnk1498() * 1.5f;
    end -= direction * toChara->GetUnk1498() * 1.5f;
    if (mUnk15B8 == 0) {
        effect->mUnk60 = end;
        effect->mUnk78 = 0.0f;
    } else if (a != 0) {
        effect->mUnk78 = 1.0f;
        mUnk2660 |= 0x2000;
    }
    float width = 0.5f;
    if (effect->mUnk78 > 0.0f) {
        end = atn::Lerp(end, effect->mUnk60, effect->mUnk78);
        effect->mUnk78 -= 0.2f;
    } else {
        effect->mUnk60 = end;
    }

    atn::Vector3 target = end - direction * toChara->GetUnk1498();
    direction = target - start;
    atn::Vector3 rotation = atn::fn_80011034(direction);
    float length = direction.fn_8000D3A4() / 50.0f;
    effect->mStart = atn::TransMatrix(start);
    effect->mStart.Rotate(rotation);
    effect->mStart.Scale(width, width, length);
    effect->mEnd = atn::TransMatrix(start + direction);
    effect->mEnd.Rotate(rotation);
    if (mUnk15B8 == 0) {
        int type = 3;
        if (from->mType != 2) {
            type = 0;
        } else if (from->mStatus.fn_80134250()) {
            type = 2;
        } else if (from->mStatus.fn_80134270()) {
            type = 1;
        }
        atn::EffectManager::GetInstance()->PlayEx(&mUnk1554[type], -1, 5, &effect->mStart, 0, 0, 1.0f, 0, 0, -1, 1);
        atn::EffectManager::GetInstance()->PlayEx(&mUnk1584[type], -1, 5, &effect->mEnd, 0, 0, 1.0f, 0, 0, -1, 1);
    }
}

void GameUI::fn_803D8344() {
    if (mUnk15B8 != 0) {
        atn::EffectManager::GetInstance()->mDirector.mUnk6C = 5;
        atn::EffectManager::GetInstance()->GroupClear(mUnk1554, 0, 0);
        atn::EffectManager::GetInstance()->mDirector.mUnk6C = 0;
        mUnk15B8 = 0;
    }
}

// Texts of the messages of DiffuseParam::mType.
static const int sDiffuseTexts[] = {348, 349, 350, 351, 352, 353, 354, 355, 356, 357, 358};

void GameUI::fn_803D83A8() {
    if (mUnkDC8 == 0) {
        return;
    }

    if (GameTask::GetInstance()->GetGlobalFlag(0x6A) == 1) {
        GameTask::GetInstance()->SetGlobalFlag(0x6A, 0, 0);
    }
    mRotateRing->FreezeTask();
    if (mUnk10FC != 0) {
        mRotateRing->MeltTask();
        if (GameTask::GetInstance()->GetGlobalFlag(0x6A) == 0) {
            GameTask::GetInstance()->SetGlobalFlag(0x6A, 1, 0);
        }
    }
    mUnk10FC = 0;
    for (int i = 0; i < 16; i++) {
        for (int j = 0; j < 5; j++) {
            mHate[i][j]->FreezeTask();
        }
    }
    mResultLvUp->FreezeTask();
    mResultNewSkill->FreezeTask();
    mResultParamOpen->FreezeTask();
    mResultParamLoop->FreezeTask();
    mMagic3->FreezeTask();
    for (int i = 0; i < 3; i++) {
        if (mUnk2550[i] != 0) {
            mUnk2550[i]->FreezeTask();
        }
    }
    if (mCircleBreak != 0) {
        mCircleBreak->FreezeTask();
    }
    for (int i = 0; i < 4; i++) {
        if (mShield[i] != 0) {
            mShield[i]->FreezeTask();
        }
    }
    if (mLockOn != 0) {
        mLockOn->FreezeTask();
    }
    mArenaClear->FreezeTask();
    mUnkA8C = 0;
    for (int i = 0; i < 10; i++) {
        mMagicPoint[i]->FreezeTask();
        if (mMagicSpeed[i]->IsFreezeTask()) {
            mMagicSpeed[i]->SetTimer(0.0f);
        }
        mMagicSpeed[i]->FreezeTask();
        mMagicPointGiga[i]->FreezeTask();
    }

    GameTask* game = GameTask::GetInstance();
    bool isEvent = false;
    int hasEvent = 0;
    if (game->mUnk54E4 == 8 && Event::Manager::s_Instance != 0) {
        hasEvent = 1;
    }
    if (hasEvent && Event::Manager::s_Instance->fn_80481654()) {
        isEvent = true;
    }
    int isPlaying = GameTask::GetInstance()->mUnk54E4 == 8 &&
                    (Event::Manager::s_Instance == 0 || !Event::Manager::s_Instance->fn_80481654());

    // Marks for the enemies whose hate is low.
    if (game->mCamera.mMode != 6 && game->mCamera.mMode != 5) {
        fn_803E4A5C(&mCharaSortParams, fn_803E4DD4);
        for (unsigned int i = 0; i < 16; i++) {
            if (i < mCharaSortParams.size() && mCharaSortParams[i].mChara != 0) {
                CharaTask* chara = mCharaSortParams[i].mChara;
                atn::Vector3 offset(0.0f, 1.5f, 0.0f);
                int count = 0;
                if (chara->mStatus.mUnk430 > 0 && (chara->mStatus.mUnk18 & 8) != 8) {
                    fn_803E4E58(mHate[i][count++], mCharaSortParams[i].mChara, &offset, 0);
                    if (chara->mStatus.mUnk434 < 180.0f) {
                        fn_803E4E58(mHate[i][count++], mCharaSortParams[i].mChara, &offset, 0);
                    }
                    if (chara->mStatus.mUnk434 < 90.0f) {
                        fn_803E4E58(mHate[i][count++], mCharaSortParams[i].mChara, &offset, 0);
                    }
                }
                if (chara->mStatus.fn_8013A16C(0x800000)) {
                    fn_803E4E58(mHate[i][count++], mCharaSortParams[i].mChara, &offset, 0);
                }
                if (chara->mStatus.fn_8013A16C(0x1000000)) {
                    fn_803E4E58(mHate[i][count], mCharaSortParams[i].mChara, &offset, 0);
                }
            }
        }
    }

    if (isPlaying || GameTask::GetInstance()->mUnk54E4 == 0 || GameTask::GetInstance()->mUnk54E4 == 14) {
        for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0; player = player->GetNext()) {
            fn_803E2410(player);
        }
        for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
            fn_803E2410(enemy);
        }
    }

    if (lbl_8087EE68 != 0) {
        CharaTask* target = 0;
        atn::static_vector<AiTarget, 16>& orders = lbl_8087EE68->mUnkE0;
        for (AiTarget* order = orders.begin(); order != orders.end(); order++) {
            if (order->mType == 0 && order->mChara != 0 && order->mChara->IsUnkD() && lbl_8087F9F8 != 0 &&
                lbl_8087F9F8->mUnkA70 != 0) {
                target = order->mChara;
            }
        }

        // Lines from the characters to their targets.
        if (TacView::GetInstance() != 0 && TacView::GetInstance()->GetUnkA70() != 0) {
            atn::EffectManager::GetInstance()->mDirector.mUnk6C = 5;
            atn::EffectManager::GetInstance()->fn_800F7FA8(mUnk1554, 0);
            int index = 0;
            if (TacView::GetInstance()->mUnk1590 == 1) {
                for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0;
                     player = player->GetNext()) {
                    if (player->IsUnkD()) {
                        CharaTask* other = player->mAIData.mTarget;
                        if (other != 0 && player->mAIData.mUnk114 != 4) {
                            if (target != 0) {
                                other = target;
                            }
                            if (other != 0 && other->IsUnkF()) {
                                fn_803D7850(player, other, index, target != mUnk15B4);
                                index++;
                            }
                        }
                    }
                }
            } else if (TacView::GetInstance()->mUnk1590 == 0) {
                for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
                    if (enemy->IsUnkD()) {
                        CharaTask* other = enemy->mAIData.mTarget;
                        if (other != 0 && enemy->mAIData.mUnk114 != 4) {
                            if (other != 0 && other->IsUnkF()) {
                                fn_803D7850(enemy, other, index, 0);
                                index++;
                            }
                        }
                    }
                }
            }
            atn::EffectManager::GetInstance()->mDirector.mUnk6C = 0;
            mUnk15B4 = target;
            mUnk15B8 = 1;
        } else {
            fn_803D8344();
        }

        // Lines from the own side to the area of a skill.
        AiTarget* area = &lbl_8087EE68->mUnk458;
        SkillEffect* effect = 0;
        if (area->mType != 4) {
            effect = area->mSkillEffect;
        }
        if (effect != 0) {
            if (mUnk1170 != effect) {
                atn::EffectManager::GetInstance()->mDirector.mUnk6C = 5;
                atn::EffectManager::GetInstance()->fn_800F7FA8(&mUnk1158, 0);
                int index = 0;
                for (PlayerTask* player = PlayerManager::instance_->GetHead(); player != 0;
                     player = player->GetNext()) {
                    if (!player->IsUnkD()) {
                        continue;
                    }
                    atn::Vector3 start = player->GetModel()->GetNodeMatrix("head")->GetTranslation();
                    atn::Vector3 direction = area->fn_8003E950() - start;
                    direction.y = 0.0f;
                    float distance = direction.fn_8000D3A4();
                    if (!(distance - effect->GetRadius() * 0.8f > 10.0f)) {
                        continue;
                    }
                    direction.fn_800F7FF0();
                    atn::Vector3 end = area->fn_8003E950() - direction * (0.7f * effect->GetRadius());
                    end.y += 3.0f;
                    direction = end - start;
                    atn::Vector3 rotation = atn::fn_80011034(direction);
                    float length = direction.fn_8000D3A4() / 50.0f;
                    mUnk1174[index].mStart = atn::TransMatrix(start);
                    mUnk1174[index].mStart.Rotate(rotation);
                    mUnk1174[index].mStart.Scale(1.0f, 1.0f, length);
                    mUnk1174[index].mEnd = atn::TransMatrix(start + direction);
                    mUnk1174[index].mEnd.Rotate(rotation);
                    if (mUnk1170 == 0) {
                        atn::EffectManager::GetInstance()->PlayEx(&mUnk1158, -1, 5, &mUnk1174[index].mStart, 0, 0, 1.0f, 0, 0, -1, 1);
                        atn::EffectManager::GetInstance()->PlayEx(&mUnk1164, -1, 5, &mUnk1174[index].mEnd, 0, 0, 1.0f, 0, 0, -1, 1);
                    }
                    index++;
                }
                atn::EffectManager::GetInstance()->mDirector.mUnk6C = 0;
            }
        } else if (mUnk1170 != 0) {
            atn::EffectManager::GetInstance()->mDirector.mUnk6C = 5;
            atn::EffectManager::GetInstance()->GroupClear(&mUnk1158, 0, 0);
            atn::EffectManager::GetInstance()->mDirector.mUnk6C = 0;
        }
        mUnk1170 = effect;
    }

    if (mMagic3 != 0 && !mMagic3->IsFinished()) {
        mMagic3->MeltTask();
    }
    if (mArenaClear != 0 && !mArenaClear->IsFinished()) {
        mArenaClear->MeltTask();
    }

    if (isEvent) {
        mDiffuseParams.clear();
        mCircleBreak->fn_803D213C();
    } else if (mDiffuseParams.size() != 0) {
        mCircleBreak->MeltTask();
        if (mDiffuseParams.size() >= 2) {
            mCircleBreak->SetTimerStep(2.0f);
        } else {
            mCircleBreak->SetTimerStep(1.0f);
        }
        mCircleBreak->GetVars().SetVariableString("diffuseType",
                                                  lbl_8087F1E4->GetText(sDiffuseTexts[mDiffuseParams[0].mType]));
        switch (mDiffuseParams[0].mType) {
        case 0:
        case 1:
            mCircleBreak->fn_801F4B4C("diffuseColor", mFrFlameB * 0.5f);
            mCircleBreak->fn_801F4B4C("diffuseColorSub", mFrFlameB);
            break;
        case 2:
        case 3:
            mCircleBreak->fn_801F4B4C("diffuseColor", mFrFreezeB * 0.5f);
            mCircleBreak->fn_801F4B4C("diffuseColorSub", mFrFreezeB);
            break;
        case 4:
        case 5:
            mCircleBreak->fn_801F4B4C("diffuseColor", mFrForestB * 0.5f);
            mCircleBreak->fn_801F4B4C("diffuseColorSub", mFrForestB);
            break;
        case 6:
        case 7:
            mCircleBreak->fn_801F4B4C("diffuseColor", mFrHolyB * 0.5f);
            mCircleBreak->fn_801F4B4C("diffuseColorSub", mFrHolyB);
            break;
        case 8:
        case 9:
            mCircleBreak->fn_801F4B4C("diffuseColor", mFrHealB * 0.5f);
            mCircleBreak->fn_801F4B4C("diffuseColorSub", mFrHealB);
            break;
        case 10:
            mCircleBreak->fn_801F4B4C("diffuseColor", mEnHealB * 0.5f);
            mCircleBreak->fn_801F4B4C("diffuseColorSub", mEnHealB);
            break;
        }
        if (mCircleBreak->IsFinished()) {
            mDiffuseParams.erase(mDiffuseParams.begin());
            if (mDiffuseParams.size() != 0) {
                mCircleBreak->SetTimer(0.0f);
                mUnk2660 |= 0x400;
            }
        }
    }

    if (mUnk255C >= 0 && mDiffuseParams.size() == 0) {
        if (mUnk2560 >= 0.0f) {
            mUnk2560 -= atn::RenderConfig::GetInstance()->GetFrameStep();
            if (mUnk2560 <= 0.0f) {
                switch (mUnk255C) {
                case 0:
                    atn::SE::Play(sSoundNames[7], 1.0f, 0, -1);
                    break;
                case 1:
                    atn::SE::Play(sSoundNames[8], 1.0f, 0, -1);
                    break;
                case 2:
                    atn::SE::Play(sSoundNames[9], 1.0f, 0, -1);
                    break;
                }
            }
        } else {
            mUnk2550[mUnk255C]->MeltTask();
            if (mUnk2550[mUnk255C]->IsFinished()) {
                mUnk255C = -1;
            }
        }
    }

    if (mBarrierParams.size() != 0) {
        for (unsigned int i = 0; i < mBarrierParams.size(); i++) {
            if (mShield[i] == 0) {
                continue;
            }
            const BarrierParam& param = mBarrierParams[i];
            if (param.mChara != 0) {
                const atn::Matrix3x4* head = param.mChara->GetModel()->GetNodeMatrix("head");
                atn::Vector3 position =
                    head != 0 ? head->GetTranslation() : param.mChara->mColliCapsule.GetEnd();
                position.y += 5.0f;
                atn::Vector3 screenPosition = atn::RenderManager::instance_->GetScreenPosition(position);
                if (0.0f < screenPosition.z && screenPosition.z < 1.0f) {
                    mShield[i]->MeltTask();
                    mShield[i]->SetVariablePos("base_point", screenPosition.x, 0);
                    mShield[i]->SetVariablePos("base_point", screenPosition.y, 1);
                }
            }
            float rate = 0.0f;
            if (param.mMax > 0) {
                rate = MAX(0.0f, MIN(1.0f, (float)param.mCount / (float)param.mMax));
            }
            mShield[i]->SetVariableFloat("hpRate", rate);
        }
    }
    mBarrierParams.clear();

    int isEnabled = !isEvent;
    if (MP::Manager2::Instance() != 0 && !MP::Manager2::Instance()->IsUnkA()) {
        isEnabled = 0;
    }
    if (!isEnabled) {
        mUnk2620 = 0;
        mUnk2624 = 0;
        mLockOn->SetTimerStep(-1.0f);
        mLockOn->SetTimer(0.0f);
    } else {
        CharaTask* chara = mUnk2620 != 0 ? mUnk2620 : mUnk2624;
        if (chara != 0) {
            const atn::Matrix3x4* spine = chara->GetModel()->GetNodeMatrix("spine");
            atn::Vector3 position = spine != 0 ? spine->GetTranslation() : chara->mColliCapsule.GetEnd();
            if (chara->mCharaId == 700104 || chara->mCharaId == 302301 || chara->mCharaId == 304201) {
                position = chara->mColliCapsule.GetEnd();
            }
            atn::Vector3 screenPosition = atn::RenderManager::instance_->GetScreenPosition(position);
            mLockOn->GetVars().SetVariablePos("basePoint", screenPosition.x, 0);
            mLockOn->GetVars().SetVariablePos("basePoint", screenPosition.y, 1);
        }
        if (mUnk2620 != 0) {
            mLockOn->SetTimerStep(1.0f);
            mLockOn->MeltTask();
        } else {
            mLockOn->SetTimerStep(-1.0f);
            if (mLockOn->GetTimer() > 0.0f) {
                mLockOn->MeltTask();
            }
        }
    }

    if (mUnk110C == 0) {
        return;
    }

    // A character has got a new level.
    mResultLvUp->MeltTask();
    const Inventory::Unk6020* result = 0;
    const atn::static_vector<Inventory::Unk6020, 8>& results = Inventory::GetInstance()->mUnk601C;
    for (unsigned int i = 0; i < results.size(); i++) {
        if (results[i].mPlayer == mUnk110C) {
            result = &results[i];
            break;
        }
    }
    if (Inventory::GetInstance()->mUnkDF30.mPlayer != 0) {
        result = &Inventory::GetInstance()->mUnkDF30;
    }
    if (result != 0) {
        mResultParamOpen->fn_801F4CB4("oldLevel", mUnk110C->mStatus.mUnkE8.mUnk78 - (int)result->mGrowth.mUnk08, 0);
        mResultParamOpen->fn_801F4CB4("nextLevel", mUnk110C->mStatus.mUnkE8.mUnk78, 0);
        mResultParamOpen->fn_801F4CB4("oldHP", mUnk110C->mStatus.mUnkE8.mUnk84 - (int)result->mGrowth.mUnk0C, 0);
        mResultParamOpen->fn_801F4CB4("nextHP", mUnk110C->mStatus.mUnkE8.mUnk84, 0);
        mResultParamOpen->fn_801F4CB4("oldAtk", mUnk110C->mStatus.mUnkE8.mUnk00 - result->mGrowth.mUnk10, 0);
        mResultParamOpen->fn_801F4CB4("nextAtk", mUnk110C->mStatus.mUnkE8.mUnk00, 0);
        mResultParamOpen->fn_801F4CB4("oldMAtk", mUnk110C->mStatus.mUnkE8.mUnk04 - result->mGrowth.mUnk14, 0);
        mResultParamOpen->fn_801F4CB4("nextMAtk", mUnk110C->mStatus.mUnkE8.mUnk04, 0);
        mResultParamOpen->fn_801F4CB4("oldDef", mUnk110C->mStatus.mUnkE8.mUnk08 - result->mGrowth.mUnk18, 0);
        mResultParamOpen->fn_801F4CB4("nextDef", mUnk110C->mStatus.mUnkE8.mUnk08, 0);
        mResultParamOpen->fn_801F4CB4("oldMDef", mUnk110C->mStatus.mUnkE8.mUnk0C - result->mGrowth.mUnk1C, 0);
        mResultParamOpen->fn_801F4CB4("nextMDef", mUnk110C->mStatus.mUnkE8.mUnk0C, 0);
        mResultParamOpen->fn_801F4CB4("oldAgi", mUnk110C->mStatus.mUnkE8.mUnk94 - result->mGrowth.mUnk20, 0);
        mResultParamOpen->fn_801F4CB4("nextAgi", mUnk110C->mStatus.mUnkE8.mUnk94, 0);
        mResultParamLoop->fn_801F4CB4("oldLevel", mUnk110C->mStatus.mUnkE8.mUnk78 - (int)result->mGrowth.mUnk08, 0);
        mResultParamLoop->fn_801F4CB4("nextLevel", mUnk110C->mStatus.mUnkE8.mUnk78, 0);
        mResultParamLoop->fn_801F4CB4("oldHP", mUnk110C->mStatus.mUnkE8.mUnk84 - (int)result->mGrowth.mUnk0C, 0);
        mResultParamLoop->fn_801F4CB4("nextHP", mUnk110C->mStatus.mUnkE8.mUnk84, 0);
        mResultParamLoop->fn_801F4CB4("oldAtk", mUnk110C->mStatus.mUnkE8.mUnk00 - result->mGrowth.mUnk10, 0);
        mResultParamLoop->fn_801F4CB4("nextAtk", mUnk110C->mStatus.mUnkE8.mUnk00, 0);
        mResultParamLoop->fn_801F4CB4("oldMAtk", mUnk110C->mStatus.mUnkE8.mUnk04 - result->mGrowth.mUnk14, 0);
        mResultParamLoop->fn_801F4CB4("nextMAtk", mUnk110C->mStatus.mUnkE8.mUnk04, 0);
        mResultParamLoop->fn_801F4CB4("oldDef", mUnk110C->mStatus.mUnkE8.mUnk08 - result->mGrowth.mUnk18, 0);
        mResultParamLoop->fn_801F4CB4("nextDef", mUnk110C->mStatus.mUnkE8.mUnk08, 0);
        mResultParamLoop->fn_801F4CB4("oldMDef", mUnk110C->mStatus.mUnkE8.mUnk0C - result->mGrowth.mUnk1C, 0);
        mResultParamLoop->fn_801F4CB4("nextMDef", mUnk110C->mStatus.mUnkE8.mUnk0C, 0);
        mResultParamLoop->fn_801F4CB4("oldAgi", mUnk110C->mStatus.mUnkE8.mUnk94 - result->mGrowth.mUnk20, 0);
        mResultParamLoop->fn_801F4CB4("nextAgi", mUnk110C->mStatus.mUnkE8.mUnk94, 0);
        if (mUnk1120 == 0) {
            if (mUnk110C->fn_8016E484()) {
                int type = db::GetPlayerTypeFromCharaId(mUnk110C->mCharaId);
                const PlayerSkillParam* param =
                    fn_80219160(type,
                                mUnk110C->mStatus.mUnk28.mUnk78 - result->mUnk8C);
                if (param != 0 && Config::GetInstance()->mUnk194 == 0) {
                    int count = 0;
                    for (int i = 0; i < 0x80; i++) {
                        if (param->mLearned[i] == 0 && mUnk110C->mStatus.fn_801346C8(i, 0)) {
                            mUnk1130.push_back(db::GetSkillGrowth(i));
                            count++;
                            if (count >= 2) {
                                break;
                            }
                        }
                    }
                }
            }
            if (Inventory::GetInstance()->mUnkDFC0 > 0) {
                const db::SkillGrowth* skill = db::GetSkillGrowth(Inventory::GetInstance()->mUnkDFC0);
                if (skill != 0) {
                    mUnk1130.push_back(skill);
                    mResultLvUp->fn_803D213C();
                }
            }
            mUnk1120 = 1;
        }
        if (mUnk1130.size() != 0 && mUnk1124 < (int)mUnk1130.size() && mResultLvUp->IsFinished()) {
            mUnk1128++;
            if (mUnk1128 >= 30) {
                if (mUnk1128 == 30) {
                    atn::SE::Play("SE_UI001_017", 1.0f, 0, -1);
                }
                mResultNewSkill->MeltTask();
                mResultNewSkill->GetVars().SetVariableString("skillName00", mUnk1130[mUnk1124]->mName.c_str());
                mResultNewSkill->GetVars().SetVariableString("skillName01", mUnk1130[mUnk1124]->mName.c_str());
                mResultNewSkill->GetVars().SetVariableString("skillName02", mUnk1130[mUnk1124]->mName.c_str());
                mResultNewSkill->GetVars().SetVariableString("skillName03", mUnk1130[mUnk1124]->mName.c_str());
                fn_803E4978(mUnk1130[mUnk1124]->mHelp.c_str());
                if (mResultNewSkill->IsFinished() && mUnk1124 + 1 < (int)mUnk1130.size()) {
                    mUnk1128 = 0;
                    mUnk1124++;
                    mResultNewSkill->SetTimer(0.0f);
                }
            }
        }
    } else {
        mUnk110C = 0;
        mUnk1118 = 0;
        mUnk111C = 0;
        mUnk112C = 0;
    }

    if (mUnk112C != 0 && mUnk1118 >= 120) {
        mUnk1118 = 119;
    }
    if (mUnk1118 > 120) {
        mResultParamOpen->MeltTask();
        if (mResultParamOpen->GetTimer() <= 1.0f) {
            mUnk110C = 0;
            mUnk1118 = 0;
        }
    } else if (mUnk1118 == 120) {
        mResultParamOpen->MeltTask();
        mResultParamOpen->SetTimerStep(-1.0f);
        mResultParamOpen->fn_803D213C();
    } else if (mUnk1118 != 0) {
        if (mResultParamOpen->IsFinished()) {
            mResultParamLoop->MeltTask();
            if (mUnk111C == 0) {
                mResultParamLoop->fn_801F465C(1);
                mUnk111C = 1;
            }
        } else {
            mResultParamOpen->MeltTask();
        }
    }
    if (Inventory::GetInstance()->mUnkDFC0 > 0) {
        mResultLvUp->FreezeTask();
        mResultParamOpen->FreezeTask();
        mResultParamLoop->FreezeTask();
    }
    mUnk112C = 0;
    mUnk1118++;
}

void GameUI::fn_803DAB4C(int visible, int a) {
    if (mUnkDC8 == 0) {
        return;
    }

    if (mCursor->IsFreezeTask()) {
        mCursor->SetTimer(0.0f);
    }
    mCursor->FreezeTask();
    mUnk2544->FreezeTask();
    mUnk2548->FreezeTask();
    if (!visible) {
        mUnkDCC = 1;
        if (mReplay[REPLAY_REMAIN] != 0) {
            mReplay[REPLAY_REMAIN]->FreezeTask();
            mReplay[REPLAY_REMAIN]->SetTimer(0.0f);
            for (int i = 0; i < 4; i++) {
                mReplay[REPLAY_REMAIN_LIST + i]->FreezeTask();
                mReplay[REPLAY_REMAIN_LIST + i]->SetTimer(0.0f);
            }
        }
    } else {
        if (mUnkDCC >= 0) {
            mUnkDCC--;
        }
        int isVisible = 0;
        mUnk253C = 0;
        TacView* view = TacView::GetInstance();
        if (view != 0 && view->mUnkA70 != 0) {
            atn::Vector3 center;
            center = GameTask::GetInstance()->mCamera.mUnk8A4;
            if (view->mUnk48.mUnk00 != 2) {
                mUnkDD0 -= 2 * (float)M_PI / 50.0f;
                mUnkDD0 = atn::NormalizeAngle(mUnkDD0);
            } else if (view->mUnk15D8.mUnk00 != 0) {
                mUnkDD0 -= 2 * (float)M_PI / 100.0f;
                mUnkDD0 = atn::NormalizeAngle(mUnkDD0);
            } else {
                mUnkDD0 = 0.0f;
            }
            float size = 20.0f;
            atn::Vector3 scale(size, size, size);
            scale *= 3.5f;
            atn::Vector3 rotation(-(float)M_PI / 2.0f, mUnkDD0, 0.0f);
            center.y += 1.0f;
            atn::Vector3 screenPosition = atn::RenderManager::instance_->GetScreenPosition(center);
            if (TacView::GetInstance()->GetUnk48().mUnk00 != 0 && TacView::GetInstance()->GetUnk15D8().mUnk00 == 0) {
                mCursor->MeltTask();
                mCursor->GetVars().SetVariablePos("base_pos", screenPosition.x, 0);
                mCursor->GetVars().SetVariablePos("base_pos", screenPosition.y, 1);
                if (mCursor->GetTimer() >= 5.0f) {
                    mCursor->SetTimer(5.0f);
                }
            }
            if (TacView::GetInstance()->GetUnk15D8().mUnk00 != 0) {
                atn::Vector3 position;
                position = GameTask::GetInstance()->mCamera.mUnk8A4;
                int isMarked = 1;
                SkillEffect* effect = 0;
                if (TacView::GetInstance()->GetUnk15D8().mUnk00 == 1) {
                    float nearest = 1.0e16f;
                    for (unsigned int i = 0; i < 32; i++) {
                        SkillEffect* other = SkillEffectManager::instance_->GetEffect(i);
                        if (other->mOwner != 0) {
                            atn::Sphere area;
                            area.mCenter = other->mPosition;
                            area.mRadius = other->GetRadius();
                            float radius = 6.0f + area.mRadius;
                            float distance = (area.mCenter - position).GetSquareLength();
                            if (other->GetRadius() > 15.0f && distance < radius * radius && distance < nearest &&
                                (other->mSkill->mUnkAC & 0x100000) != 0x100000) {
                                effect = other;
                                nearest = distance;
                            }
                        }
                    }
                }
                atn::Vector2 uvStart(0.0f, 0.0f);
                atn::Vector2 uvEnd(1.0f, 1.0f);
                if (effect != 0) {
                    const db::SkillBase* skill = effect->mSkill;
                    if (effect->fn_8059A268()) {
                        skill = &effect->mUnk080;
                    }
                    if (skill == 0 || (skill->mUnkAC & 0x40) == 0x40) {
                        isMarked = 0;
                    }
                } else {
                    isMarked = 0;
                }
                bool isSelected = TacView::GetInstance()->IsUnk1598();
                atn::Color color;
                atn::Color back;
                if (!isSelected) {
                    color = mCommandF;
                    back = mCommandB;
                    atn::DrawHelper::instance_->fn_80064AC4(position, rotation, scale, -12.0f, uvStart, uvEnd, back.ToArgb(), 0, &mIconMark2Shine, 0);
                    atn::DrawHelper::instance_->fn_80064AC4(position, rotation, scale, -13.0f, uvStart, uvEnd, color.ToArgb(),
                                                            0, &mIconMark2, 0);
                    TacView::GetInstance()->fn_805AE038(0);
                } else if (isMarked) {
                    fn_803DEE24(effect, &color, &back);
                    atn::DrawHelper::instance_->fn_80064AC4(position, rotation, scale, -12.0f, uvStart, uvEnd, back.ToArgb(), 0, &mIconMark2Shine, 0);
                    atn::DrawHelper::instance_->fn_80064AC4(position, rotation, scale, -13.0f, uvStart, uvEnd, color.ToArgb(),
                                                            0, &mIconMark2, 0);
                    TacView::GetInstance()->fn_805AE038(effect);
                } else {
                    color = mWindF;
                    back = mWindB;
                    atn::DrawHelper::instance_->fn_80064AC4(position, rotation, scale, -12.0f, uvStart, uvEnd, back.ToArgb(), 0, &mIconMark2Shine, 0);
                    atn::DrawHelper::instance_->fn_80064AC4(position, rotation, scale, -13.0f, uvStart, uvEnd, color.ToArgb(),
                                                            0, &mIconMark2, 0);
                    TacView::GetInstance()->fn_805AE038(0);
                }
            }
            if (mReplay[REPLAY_REMAIN] != 0 && view->mUnk48.mUnk00 != 2) {
                isVisible = 1;
                mUnk253C = TacView::GetInstance()->fn_805AA828();
                if (mUnk253C == 0) {
                    isVisible = 0;
                }
            }
        }
        if (TacView::GetInstance() != 0 && TacView::GetInstance()->mUnkA7C > 0) {
            isVisible = 0;
        }

        if (isVisible) {
            if (mUnk2540 == 0) {
                mUnk2540 = 1;
            }
        } else if (mUnk2540 == 2) {
            mUnk2540 = 3;
            mUnk2544->SetTimer(10.0f);
        }
        switch (mUnk2540) {
        case 0:
            mUnk2544->SetTimer(0.0f);
            mUnk2548->SetTimer(0.0f);
            break;
        case 1:
            mUnk2544->MeltTask();
            if (mUnk2544->GetTimer() >= 5.0f) {
                mUnk2540 = 2;
            }
            break;
        case 2:
            mUnk2548->MeltTask();
            break;
        case 3:
            mUnk2544->MeltTask();
            if (mUnk2544->GetTimer() >= mUnk2544->GetLastFrame()) {
                mUnk2540 = 0;
            }
            break;
        }
        if (mUnk2540 != 3) {
            wchar_t text[32];
            wchar_t button[4];
            float x = 15.0f;
            memset(text, 0, sizeof(text));
            memset(button, 0, sizeof(button));
            switch (mUnk253C) {
            case 2:
                wcscpy(text, L"TARGET?");
                wcscpy(button, L"A");
                break;
            case 1:
                wcscpy(text, L"RETURN?");
                wcscpy(button, L"A");
                break;
            case 3:
                wcscpy(text, L"ORDER?");
                wcscpy(button, L"A");
                break;
            }
            mUnk2544->GetVars().SetVariableString("string0001(1)", text);
            mUnk2544->GetVars().SetVariableString("string0002(1)", text);
            mUnk2548->GetVars().SetVariableString("string0001(1)", text);
            mUnk2548->GetVars().SetVariableString("string0002(1)", text);
            mUnk2544->GetVars().SetVariableString("buttonStr(1)(1)", button);
            mUnk2548->GetVars().SetVariableString("buttonStr(1)(1)", button);
            mUnk2544->GetVars().SetVariablePos("pos0001(2)", x, 2);
            mUnk2548->GetVars().SetVariablePos("pos0001(2)", x, 2);
            mUnk2544->GetVars().SetVariablePos("pos0007(2)", 385.0f, 0);
            mUnk2548->GetVars().SetVariablePos("pos0007(2)", 385.0f, 0);
            mUnk2544->GetVars().SetVariablePos("pos0007(2)", 260.0f, 1);
            mUnk2548->GetVars().SetVariablePos("pos0007(2)", 260.0f, 1);
        }
    }

    if (a == 0) {
        fn_803DBD44();
    }
    fn_803DE648();
}

void GameUI::fn_803DBD44() {
    if (mUnkDC8 == 0) {
        return;
    }

    float width = atn::GraphicsDevice::GetInstance()->fn_803D71BC();
    float height = atn::GraphicsDevice::GetInstance()->fn_803D71CC();
    float distances[32];
    for (int i = 0; i < 32; i++) {
        distances[i] = 1.0e16f;
        mUnkF94[i] = 0;
        mUnk1014[i] = -1;
        mOverlookInfo[i]->FreezeTask();
    }
    if (mUnkDCC >= 1) {
        for (int i = 0; i < 32; i++) {
            mUnkE94[i] = 0.0f;
        }
    }
    if (MP::Manager2::Instance() != 0 && !MP::Manager2::Instance()->IsUnkA()) {
        return;
    }

    if (mUnkDCC < 1) {
        int isVisible = 1;
        if (TacView::GetInstance() != 0) {
            if (TacView::GetInstance()->mUnk15D8.mUnk00 == 1 && !TacView::GetInstance()->mUnk15D8.mUnk14) {
                isVisible = 0;
            }
            if (TacView::GetInstance()->GetUnkA70() == 0) {
                isVisible = 0;
            }
        }
        if (isVisible) {
            int count = 0;
            for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
                if (enemy->IsFreezeTask() || enemy->IsUnkJ() || enemy->IsUnkI() || !enemy->IsVisible() ||
                    enemy->mUnkC54 == 0) {
                    continue;
                }
                if (count < 32) {
                    fn_803DCA84(enemy, &mUnkE94[count++]);
                }
            }
        }
    }

    int count = 0;
    for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
        if (count >= 32) {
            break;
        }
        if (enemy->IsFreezeTask() || enemy->IsUnkJ() || enemy->IsUnkI() || !enemy->IsVisible()) {
            continue;
        }
        mUnkF94[count++] = enemy;
    }

    if (mUnkDCC < 1) {
        // The enemies are sorted by the depth from the player.
        atn::Vector3 position;
        atn::Vector3 screenPosition;
        atn::Vector3 offset;
        atn::Vector3 playerPosition = PlayerManager::instance_->GetHead()->GetModel()->fn_80266154().GetTranslation();
        atn::Vector3 center = atn::RenderManager::instance_->GetScreenPosition(playerPosition);
        if (center.z > 1.0f) {
            center *= -1.0f;
        }
        float nearest = 1.0e16f;
        for (int i = 0; i < count; i++) {
            position = mUnkF94[i]->GetModel()->fn_80266154().GetTranslation();
            screenPosition = atn::RenderManager::instance_->GetScreenPosition(position);
            if (screenPosition.z > 1.0f) {
                screenPosition *= -1.0f;
            }
            offset = screenPosition - center;
            distances[i] = offset.y * offset.y;
            for (int j = 0; j < 32; j++) {
                if (mUnk1014[j] < 0 || distances[mUnk1014[j]] > distances[i]) {
                    if (j != 31) {
                        memcpy(&mUnk1014[j + 1], &mUnk1014[j], (31 - j) * sizeof(mUnk1014[0]));
                    }
                    mUnk1014[j] = i;
                    break;
                }
            }
            screenPosition.x -= width * 0.5f;
            screenPosition.y -= height * 0.5f;
            float distance = screenPosition.x * screenPosition.x + screenPosition.y * screenPosition.y;
            if (nearest > distance) {
                nearest = distance;
            }
        }
    } else {
        for (int i = 0; i < 32; i++) {
            mUnk1014[i] = i;
        }
    }

    int isEnabled = 1;
    if (GameTask::GetInstance()->mUnk54E4 == 8 && Event::Manager::s_Instance != 0 &&
        Event::Manager::s_Instance->fn_80481654()) {
        isEnabled = 0;
    }
    if (TacView::GetInstance() != 0 && TacView::GetInstance()->GetUnkA70() != 0 && TacView::GetInstance()->GetUnk15D8().mUnk00 == 1) {
        isEnabled = 0;
    }
    CharaTask* target = 0;
    for (int i = 0; i < count; i++) {
        if (isEnabled) {
            int isTarget = 0;
            int hasTarget = 0;
            if (BattleTask::GetInstance() != 0 && BattleTask::GetInstance()->GetUnk3E2F0() != 0) {
                hasTarget = 1;
            }
            if (hasTarget && BattleTask::GetInstance()->GetUnk3E2E0() == mUnkF94[mUnk1014[i]]) {
                isTarget = 1;
            }
            atn::ColliBase* colli = BattleTask::GetInstance() != 0 ? BattleTask::GetInstance()->GetUnk3E2E8() : 0;
            if (!mUnkF94[mUnk1014[i]]->EnableCharaInfo(colli)) {
                isTarget = 0;
            }
            if (mUnkDCC < 1 || isTarget) {
                if (GameTask::GetInstance()->mUnk54E4 != 1) {
                    int isTacView = 0;
                    if (TacView::GetInstance() != 0 && TacView::GetInstance()->GetUnkA70() != 0) {
                        isTacView = 1;
                    }
                    fn_803DCD34(mUnkF94[mUnk1014[i]], i, isTacView, isTarget);
                }
                if (mUnkF94[mUnk1014[i]] != 0 && isTarget) {
                    target = mUnkF94[mUnk1014[i]];
                }
            }
        }
        atn::D2A_TaskInstanceFBig* info = mOverlookInfo[mUnk1014[i]];
        if (info->IsFreezeTask() && info->GetTimer() > 0.0f) {
            info->SetTimer(0.0f);
        }
    }

    mWeakpointOpen->FreezeTask();
    mWeakpointLoop->FreezeTask();
    mWeakpointText->FreezeTask();
    if (GameTask::GetInstance()->mUnk54E4 == 8 && Event::Manager::s_Instance != 0 &&
        Event::Manager::s_Instance->fn_80481654()) {
        mUnk1150 = 0;
        mWeakpointOpen->SetTimer(0.0f);
        mWeakpointLoop->SetTimer(0.0f);
        return;
    }
    if (GameTask::GetInstance()->mUnk54E4 != 1 && GameTask::GetInstance()->mUnk54E4 != 3 &&
        GameTask::GetInstance()->mUnk54E4 != 4 && GameTask::GetInstance()->mUnk54E4 != 9 &&
        GameTask::GetInstance()->mUnk54E4 != 13 && GameTask::GetInstance()->mUnk54E4 != 14 &&
        GameTask::GetInstance()->mUnk56D4 == 0) {
        if (mUnk1150 != 0) {
            mUnk1154++;
            mWeakpointText->MeltTask();
            if (mUnk1154 < 150) {
                if (lbl_8087F4E8 == 0 || lbl_8087F4E8->mField04.mField80 != 1) {
                    if (Config::GetInstance()->mUnk48C.fn_801231D0(48)) {
                        mUnk1154 = 150;
                    }
                }
            }
            if (mUnk1154 == 150) {
                mWeakpointText->SetTimerStep(-1.0f);
            }
            if (mUnk1154 > 150 && mWeakpointText->GetTimer() <= 1.0f) {
                mUnk1150 = 0;
                mWeakpointOpen->SetTimer(0.0f);
                mWeakpointLoop->SetTimer(0.0f);
            }
            return;
        }

        wchar_t text[256];
        if (target == 0 || !target->HasWeakPoint(text)) {
            mUnk114C = 0;
            mUnk1150 = 0;
            mWeakpointOpen->SetTimer(0.0f);
            mWeakpointLoop->SetTimer(0.0f);
            return;
        }
        mUnk114C = target;
        atn::Vector4 uv = Config::GetInstance()->mUnk48C.fn_80124C6C(48);
        mWeakpointOpen->SetVariableUv("btnUv", uv);
        mWeakpointOpen->SetVariableUv("btnUvMask", uv);
        mWeakpointLoop->SetVariableUv("btnUv", uv);
        mWeakpointLoop->SetVariableUv("btnUvMask", uv);
        if (mWeakpointOpen->IsFinished()) {
            mWeakpointLoop->MeltTask();
        } else {
            mWeakpointOpen->MeltTask();
        }
        if (lbl_8087F4E8 == 0 || lbl_8087F4E8->mField04.mField80 != 1) {
            if (Config::GetInstance()->mUnk48C.fn_801231D0(48)) {
                mUnk1150 = 1;
                mUnk1154 = 0;
                mWeakpointText->SetTimer(0.0f);
                mWeakpointText->SetTimerStep(1.0f);
                std::vector<std::wstring> lines;
                fn_800E0000(&lines, text, 256.0f, 16.0f, 1, 1, 0.0f, 0);
                for (unsigned int i = 0; i < 5; i++) {
                    char name[32];
                    sprintf(name, "text%d", i);
                    if (i < lines.size()) {
                        mWeakpointText->GetVars().SetVariableString(name, lines[i].c_str());
                    } else {
                        mWeakpointText->GetVars().SetVariableString(name, L"");
                    }
                }
            }
        }
    }
}

void GameUI::fn_803DCA84(CharaTask* chara, float* scale) {
    atn::Vector3 position = chara->GetModel()->fn_80266154().GetTranslation();
    atn::Vector3 rotation(-(float)M_PI / 2.0f, 0.0f, 0.0f);
    float size = 3.5f * (2.0f * chara->GetUnk5B0());
    position.y += 6.0f;
    int job = chara->mParam->mUnk122;
    int isCursor = 0;
    if (TacView::GetInstance() != 0 && TacView::GetInstance()->GetUnkA70() != 0 && TacView::GetInstance()->GetUnk48().fn_805AB1C4()) {
        if (TacView::GetInstance()->GetUnk48().mUnk00 == 0 && TacView::GetInstance()->GetUnk48().mUnk04 == chara &&
            TacView::GetInstance()->GetUnk15D8().mUnk00 == 0) {
            isCursor = 1;
        }
    }
    if (isCursor) {
        rotation.y += mUnkDD0;
        *scale += 1.0f;
    } else {
        *scale -= 1.0f;
    }
    *scale = MAX(0.0f, MIN(8.0f, *scale));
    size += *scale;

    unsigned int color = 0xFFFFFF;
    int isMarked = 0;
    if (job == 2 || job == 3 || chara->mUnk12A5_40 == 1 ||
        (chara->mAIData.mUnkD4 != 0 && (chara->mAIData.mUnkD4->mUnk218 != 0 ? chara->mAIData.mUnkD4->mUnk218->mLeader : 0) == chara)) {
        isMarked = 1;
    }
    unsigned int teamColor = 0x0A0AFF;
    if (chara->mType == 2) {
        teamColor = 0xFF3C0A;
    }
    unsigned int shineColor;
    if (isMarked) {
        shineColor = teamColor | 0xFF000000;
        color |= 0xFF000000;
        size *= 1.1f;
    } else {
        shineColor = teamColor | 0x80000000;
        color |= 0x20000000;
    }
    if ((TacView::GetInstance() == 0 || TacView::GetInstance()->GetUnk15D8().mUnk00 == 0) && MP::Manager2::Instance() == 0) {
        atn::Vector2 uvStart(0.0f, 0.0f);
        atn::Vector2 uvEnd(1.0f, 1.0f);
        atn::Vector3 rectScale(size, size, size);
        atn::DrawHelper::instance_->fn_80064AC4(position, rotation, rectScale, -11.0f, uvStart, uvEnd, color, 0,
                                                &mIconMark, 0);
        atn::DrawHelper::instance_->fn_80064AC4(position, rotation, rectScale, -10.0f, uvStart, uvEnd, shineColor, 0,
                                                &mIconMarkShine, 0);
    }
}

void GameUI::fn_803DCD34(CharaTask* chara, int index, int a, int isTarget) {
    if (chara == 0) {
        return;
    }

    atn::D2A_TaskInstanceFBig* info = mOverlookInfo[mUnk1014[index]];
    info->SetVariableFloat("leader", 0.0f);
    info->MeltTask();
    if ((TacView::GetInstance()->GetUnk48().mUnk00 != 2 && TacView::GetInstance()->GetUnk48().mUnk00 == 0 &&
         TacView::GetInstance()->GetUnk48().mUnk04 == chara) ||
        a == 0) {
        info->SetStep(1.0f);
        info->SetVariablePos("basePoint", index + 1, 4);
    } else {
        info->SetStep(-1.0f);
        info->SetVariablePos("basePoint", index + 100, 4);
    }

    if (isTarget == 0) {
        const atn::Matrix3x4* head = chara->GetModel()->GetNodeMatrix("head");
        atn::Vector3 position = head != 0 ? head->GetTranslation() : chara->mColliCapsule.GetEnd();
        atn::Vector3 screenPosition = atn::RenderManager::instance_->GetScreenPosition(position);
        if (screenPosition.z > 1.0f) {
            screenPosition *= -1.0f;
        }
        info->SetVariablePos("basePoint", screenPosition.x, 0);
        info->SetVariablePos("basePoint", screenPosition.y, 1);
    } else {
        float x = atn::GraphicsDevice::instance_->mWidth * 0.5f;
        float y = atn::GraphicsDevice::instance_->mHeight * 0.5f;
        info->SetVariablePos("basePoint", x + 15.0f, 0);
        info->SetVariablePos("basePoint", y - 15.0f, 1);
    }
    fn_803E6D4C(info, chara->mParam);

    int level = chara->mStatus.mUnkE8.mUnk78;
    if (chara->mType == 2) {
        level = chara->mStatus.fn_80133BD8(1);
    }
    if (chara->mStatus.fn_8013A16C(0x400)) {
        level -= 3;
    }
    info->SetVariableString("name", chara->mUnk60->mName);
    if (MP::Manager2::Instance() == 0 || chara->mUnk12A5_40 == 1) {
        info->SetVariableFloat("showLevel", 1.0f);
        info->SetVariableNumber("nowLv", level, 0);
    } else {
        info->SetVariableFloat("showLevel", 0.0f);
        info->SetVariableNumber("nowLv", 0, 0);
    }

    const db::Skill* skill = 0;
    if (MP::Manager2::Instance() == 0) {
        if (chara->mStatus.mUnk2CC[0].mUnk00[0] != 0) {
            skill = db::GetSkill(chara->mStatus.mUnk2CC[0].mUnk00[0]);
        } else if (chara->mUnk648 != 0) {
            skill = chara->mUnk648->fn_80044C30(0);
        }
    }
    if (skill != 0 && skill->mId != 200) {
        info->SetVariableFloat("showSkill", 1.0f);
        info->SetVariableString("jobName", skill->mName);
    } else {
        info->SetVariableFloat("showSkill", 0.0f);
        info->SetVariableString("jobName", L"");
    }
}

void GameUI::fn_803DD160(atn::D2A_Task* task, const CharaParam* param) {
    if (param == 0 || task == 0) {
        return;
    }

    task->SetVariableFloat("job01", 1.0f);
    task->SetVariableFloat("job02", 0.0f);
    fn_803DD90C(task, param->mUnk122);
    if (param->mUnk120 == 2) {
        task->SetVariableFloat("attr01", 1.0f);
        task->SetVariableUv("attrUv01ma", atn::Vector4(0.25f, 0.25f, 0.5f, 0.5f));
        task->SetVariableUv("attrUv01mb", atn::Vector4(0.25f, 0.25f, 0.5f, 0.5f));
        task->fn_801F4B4C("attrCol01a", sAttrFire);
        task->fn_801F4B4C("attrCol01b", sAttrBack);
        task->SetVariableInt("attrBlend", 0);
    } else if (param->mUnk120 == 1) {
        task->SetVariableFloat("attr01", 1.0f);
        task->SetVariableUv("attrUv01ma", atn::Vector4(0.5f, 0.25f, 0.75f, 0.5f));
        task->SetVariableUv("attrUv01mb", atn::Vector4(0.5f, 0.25f, 0.75f, 0.5f));
        task->fn_801F4B4C("attrCol01a", sAttrIce);
        task->fn_801F4B4C("attrCol01b", sAttrBack);
        task->SetVariableInt("attrBlend", 0);
    } else if (param->mUnk120 == 4) {
        task->SetVariableFloat("attr01", 1.0f);
        task->SetVariableUv("attrUv01ma", atn::Vector4(0.75f, 0.25f, 1.0f, 0.5f));
        task->SetVariableUv("attrUv01mb", atn::Vector4(0.75f, 0.25f, 1.0f, 0.5f));
        task->fn_801F4B4C("attrCol01a", sAttrForest);
        task->fn_801F4B4C("attrCol01b", sAttrBack);
        task->SetVariableInt("attrBlend", 0);
    } else if (param->mUnk120 == 3) {
        task->SetVariableFloat("attr01", 1.0f);
        task->SetVariableUv("attrUv01ma", atn::Vector4(0.0f, 0.5f, 0.25f, 0.75f));
        task->SetVariableUv("attrUv01mb", atn::Vector4(0.0f, 0.5f, 0.25f, 0.75f));
        task->fn_801F4B4C("attrCol01a", sAttrWind);
        task->fn_801F4B4C("attrCol01b", sAttrBack);
        task->SetVariableInt("attrBlend", 0);
    } else if (param->mUnk120 == 5) {
        task->SetVariableFloat("attr01", 1.0f);
        task->SetVariableUv("attrUv01ma", atn::Vector4(0.0f, 0.25f, 0.25f, 0.5f));
        task->SetVariableUv("attrUv01mb", atn::Vector4(0.0f, 0.25f, 0.25f, 0.5f));
        task->fn_801F4B4C("attrCol01a", sAttrHoly);
        task->fn_801F4B4C("attrCol01b", sAttrBack);
        task->SetVariableInt("attrBlend", 0);
    } else if (param->mUnk120 == 6) {
        task->SetVariableFloat("attr01", 1.0f);
        task->SetVariableUv("attrUv01ma", atn::Vector4(0.5f, 0.5f, 0.75f, 0.75f));
        task->SetVariableUv("attrUv01mb", atn::Vector4(0.5f, 0.5f, 0.75f, 0.75f));
        task->fn_801F4B4C("attrCol01a", sAttrDark);
        task->fn_801F4B4C("attrCol01b", sAttrBack2);
        task->SetVariableInt("attrBlend", 3);
    } else if (param->mUnk120 == 7) {
        task->SetVariableFloat("attr01", 1.0f);
        task->SetVariableUv("attrUv01ma", atn::Vector4(0.75f, 0.5f, 1.0f, 0.75f));
        task->SetVariableUv("attrUv01mb", atn::Vector4(0.75f, 0.5f, 1.0f, 0.75f));
        task->fn_801F4B4C("attrCol01a", sAttrStar);
        task->fn_801F4B4C("attrCol01b", sAttrBack2);
        task->SetVariableInt("attrBlend", 3);
    } else {
        task->SetVariableFloat("attr01", 0.0f);
    }
}

void GameUI::fn_803DD90C(atn::D2A_Task* task, int job) {
    if (job == 4) {
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.5f, 0.0f, 0.75f, 0.25f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.5f, 0.0f, 0.75f, 0.25f));
        task->fn_801F4B4C("jobCol01a", sJobArcher);
        task->fn_801F4B4C("jobGradation", sJobArcher);
    } else if (job == 2) {
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.0f, 0.0f, 0.25f, 0.25f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.0f, 0.0f, 0.25f, 0.25f));
        task->fn_801F4B4C("jobCol01a", sJobMagic);
        task->fn_801F4B4C("jobGradation", sJobMagic);
    } else if (job == 3) {
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.25f, 0.0f, 0.5f, 0.25f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.25f, 0.0f, 0.5f, 0.25f));
        task->fn_801F4B4C("jobCol01a", sJobHealer);
        task->fn_801F4B4C("jobGradation", sJobHealer);
    } else if (job == 1) {
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.75f, 0.0f, 1.0f, 0.25f));
        task->fn_801F4B4C("jobCol01a", sJobSoldier);
        task->fn_801F4B4C("jobGradation", sJobSoldier);
    } else {
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.75f, 0.0f, 1.0f, 0.25f));
        task->fn_801F4B4C("jobCol01a", sJobOthers);
        task->fn_801F4B4C("jobGradation", sJobOthers);
    }
}

void GameUI::fn_803DDD54(atn::D2A_TaskInstance* task, int icon) {
    switch (icon) {
    case 0:
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetVariableColor("jobCol01a", sJobSoldier);
        task->SetVariableColor("jobGradation", sJobSoldier);
        break;
    case 1:
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.5f, 0.0f, 0.75f, 0.25f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.5f, 0.0f, 0.75f, 0.25f));
        task->SetVariableColor("jobCol01a", sJobArcher);
        task->SetVariableColor("jobGradation", sJobArcher);
        break;
    case 2:
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.25f, 0.5f, 0.5f, 0.75f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.25f, 0.5f, 0.5f, 0.75f));
        task->SetVariableColor("jobCol01a", sJobGuard);
        task->SetVariableColor("jobGradation", sJobGuard);
        break;
    case 3:
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.25f, 0.0f, 0.5f, 0.25f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.25f, 0.0f, 0.5f, 0.25f));
        task->SetVariableColor("jobCol01a", sJobHealer);
        task->SetVariableColor("jobGradation", sJobHealer);
        break;
    case 4:
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.25f, 0.0f, 0.5f, 0.25f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.25f, 0.0f, 0.5f, 0.25f));
        task->SetVariableColor("jobCol01a", sJobReverser);
        task->SetVariableColor("jobGradation", sJobReverser);
        break;
    case 5:
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.25f, 0.25f, 0.5f, 0.5f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.25f, 0.25f, 0.5f, 0.5f));
        task->SetVariableColor("jobCol01a", sAttrFire);
        task->SetVariableColor("jobGradation", sAttrFire);
        break;
    case 6:
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.5f, 0.25f, 0.75f, 0.5f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.5f, 0.25f, 0.75f, 0.5f));
        task->SetVariableColor("jobCol01a", sAttrIce);
        task->SetVariableColor("jobGradation", sAttrIce);
        break;
    case 7:
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.75f, 0.25f, 1.0f, 0.5f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.75f, 0.25f, 1.0f, 0.5f));
        task->SetVariableColor("jobCol01a", sAttrForest);
        task->SetVariableColor("jobGradation", sAttrForest);
        break;
    case 8:
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.0f, 0.5f, 0.25f, 0.75f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.0f, 0.5f, 0.25f, 0.75f));
        task->SetVariableColor("jobCol01a", sAttrWind);
        task->SetVariableColor("jobGradation", sAttrWind);
        break;
    case 9:
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.0f, 0.25f, 0.25f, 0.5f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.0f, 0.25f, 0.25f, 0.5f));
        task->SetVariableColor("jobCol01a", sAttrHoly);
        task->SetVariableColor("jobGradation", sAttrHoly);
        break;
    default:
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetVariableColor("jobCol01a", sJobOthers);
        task->SetVariableColor("jobGradation", sJobOthers);
        break;
    }
}

void GameUI::fn_803DE648() {
    if (mUnkDC8 == 0) {
        return;
    }

    float width = atn::GraphicsDevice::GetInstance()->fn_803D71BC();
    float height = atn::GraphicsDevice::GetInstance()->fn_803D71CC();
    for (int i = 0; i < 8; i++) {
        mUnk10D4[i] = 0;
        mOverlookSkill[i]->FreezeTask();
    }
    if (mUnkDCC >= 1) {
        for (int i = 0; i < 8; i++) {
            mUnk1094[i] = 0.0f;
        }
        return;
    }

    int count = 0;
    for (unsigned int i = 0; i < 32; i++) {
        if (count >= 8) {
            break;
        }
        SkillEffect* effect = SkillEffectManager::instance_->GetEffect(i);
        const db::SkillBase* skill = effect->mSkill;
        if (effect->fn_8059A268()) {
            skill = &effect->mUnk080;
        }
        if (effect->IsActive() && skill != 0 && fn_8021A9CC(skill) && effect->GetRadius() >= 15.0f &&
            skill->mUnk02 != 4 && skill->mUnk02 != 0) {
            mUnk10D4[count++] = effect;
        }
    }
    for (int i = 0; i < count; i++) {
        fn_803DE89C(mUnk10D4[i], i);
    }
}

void GameUI::fn_803DE89C(SkillEffect* effect, int index) {
    if (effect == 0) {
        return;
    }

    int isInside = 0;
    int hasCursor = 0;
    PlayerTask* player = PlayerManager::instance_->GetHead();
    atn::Vector3 cursor(0.0f, 0.0f, 0.0f);
    if (GameTask::GetInstance() != 0) {
        if (lbl_8087F9F8->mUnk15D8.mUnk00 == 1) {
            cursor = GameTask::GetInstance()->mCamera.mUnk8A4;
            hasCursor = 1;
        } else if (GameTask::GetInstance()->mCamera.mMode == 7) {
            cursor = player->mUnkF60.mUnk0C;
            hasCursor = 1;
        } else if (GameTask::GetInstance()->mCamera.mMode == 5) {
            if (MP::Manager2::Instance() != 0 && player->mCtrlMode == 6 && player->mUnk560 == 13) {
                cursor = player->mUnkF60.mUnk0C;
                hasCursor = 1;
            }
        }
    }
    if (hasCursor) {
        atn::Sphere area;
        area.mCenter = effect->mPosition;
        area.mRadius = effect->GetRadius();
        float radius = 6.0f + area.mRadius;
        if ((area.mCenter - cursor).GetSquareLength() < radius * radius) {
            isInside = 1;
        }
    }
    if (isInside) {
        mOverlookSkill[index]->MeltTask();
        mOverlookSkill[index]->SetStep(1.0f);
        mOverlookSkill[index]->SetVariablePos("base_point", index + 1, 4);
    } else {
        mOverlookSkill[index]->MeltTask();
        mOverlookSkill[index]->SetStep(-1.0f);
        mOverlookSkill[index]->SetVariablePos("base_point", index + 100, 4);
    }

    atn::Vector3 position = effect->mPosition;
    const db::SkillBase* skill = effect->GetSkill();
    if (effect->mOwner != 0 && skill != 0 && (skill->mUnkAC & 0x100000) == 0x100000) {
        const atn::Matrix3x4* head = effect->mOwner->GetModel()->GetNodeMatrix("head");
        position = head != 0 ? head->GetTranslation() : effect->mOwner->mColliCapsule.GetEnd();
    }
    atn::Vector3 screenPosition = atn::RenderManager::instance_->GetScreenPosition(position);
    if (screenPosition.x < -200.0f || 1000.0f < screenPosition.x || screenPosition.y < -200.0f ||
        1000.0f < screenPosition.y || screenPosition.z > 1.0f || screenPosition.z < 0.0f) {
        mOverlookSkill[index]->FreezeTask();
        return;
    }
    mOverlookSkill[index]->SetVariablePos("base_point", screenPosition.x, 0);
    mOverlookSkill[index]->SetVariablePos("base_point", screenPosition.y, 1);

    const db::SkillBase* nameSkill = effect->GetSkill();
    if (nameSkill != 0) {
        switch (nameSkill->mId) {
        case 7:
        case 10:
        case 13:
        case 16:
        case 17:
        case 18:
        case 20:
        case 1752:
        case 20216:
            nameSkill = db::GetSkill(30001);
            break;
        case 19:
            break;
        }
        if (nameSkill->mId == 20217) {
            nameSkill = db::GetSkill(30002);
        }
        mOverlookSkill[index]->SetVariableString("skill_name", nameSkill->mName);
    }
    const wchar_t* link = fn_803DF2DC(effect);
    atn::Color color = fn_803DF138(effect);
    mOverlookSkill[index]->SetVariableColor("backColor01", 255.0f * color.r, 255.0f * color.g, 255.0f * color.b);
    mOverlookSkill[index]->SetVariableColor("backColor02", 255.0f * color.r, 255.0f * color.g, 255.0f * color.b);
    mOverlookSkill[index]->SetVariableColor("backColor03", 255.0f * color.r, 255.0f * color.g, 255.0f * color.b);
    mOverlookSkill[index]->SetVariableColor("backColor04", 255.0f * color.r, 255.0f * color.g, 255.0f * color.b);
    mOverlookSkill[index]->SetVariableString("link_name", link);
}

void GameUI::fn_803DEE24(const SkillEffect* effect, atn::Color* color, atn::Color* back) {
    *color = atn::Color(0.0f, 0.0f, 0.0f, 1.0f);
    *back = atn::Color(100.0f / 255.0f, 100.0f / 255.0f, 100.0f / 255.0f, 1.0f);
    if (effect == 0) {
        return;
    }
    if (effect->mOwner == 0) {
        return;
    }

    const db::SkillBase* skill = effect->GetSkill();
    if (effect->mOwner->mType == 2) {
        if (!fn_8021A984(skill)) {
            return;
        }
        *back = mEnHealB;
        *color = mEnHealF;
    } else if (fn_8021A984(skill)) {
        *back = mFrHealB;
        *color = atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
    } else if (skill->mUnk74[0] > 0.0f) {
        *back = mFrFlameB;
        *color = atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
    } else if (skill->mUnk74[1] > 0.0f) {
        *back = mFrFreezeB;
        *color = atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
    } else if (skill->mUnk74[3] > 0.0f) {
        *back = mFrForestB;
        *color = atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
    } else if (skill->mUnk74[4] > 0.0f) {
        *back = mFrHolyB;
        *color = atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
    } else {
        *back = atn::Color(250.0f / 255.0f, 150.0f / 255.0f, 90.0f / 255.0f, 1.0f);
        *color = atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
    }
}

atn::Color GameUI::fn_803DF138(const SkillEffect* effect) {
    if (effect != 0 && effect->mOwner != 0 && effect->mOwner->mType != 2) {
        const db::SkillBase* skill = effect->GetSkill();
        if (fn_8021A984(skill)) {
            return atn::Color(220.0f / 255.0f, 220.0f / 255.0f, 200.0f / 255.0f, 1.0f);
        }
        if (skill->mUnk74[0] > 0.0f) {
            return atn::Color(250.0f / 255.0f, 150.0f / 255.0f, 90.0f / 255.0f, 1.0f);
        }
        if (skill->mUnk74[1] > 0.0f) {
            return atn::Color(140.0f / 255.0f, 170.0f / 255.0f, 220.0f / 255.0f, 1.0f);
        }
        if (skill->mUnk74[3] > 0.0f) {
            return atn::Color(60.0f / 255.0f, 100.0f / 255.0f, 70.0f / 255.0f, 1.0f);
        }
        if (skill->mUnk74[4] > 0.0f) {
            return atn::Color(250.0f / 255.0f, 240.0f / 255.0f, 130.0f / 255.0f, 1.0f);
        }
        return atn::Color(250.0f / 255.0f, 150.0f / 255.0f, 90.0f / 255.0f, 1.0f);
    }
    return atn::Color(40.0f / 255.0f, 40.0f / 255.0f, 40.0f / 255.0f, 1.0f);
}

const wchar_t* GameUI::fn_803DF2DC(const SkillEffect* effect) {
    const db::SkillBase* skill = 0;
    if (effect != 0) {
        skill = effect->GetSkill();
    }
    if (effect != 0 && effect->mOwner != 0 && effect->mOwner->mType != 2) {
        switch (skill->mId) {
        case 20204:
            return lbl_8087F1E4->GetText(297);
        case 20205:
            return lbl_8087F1E4->GetText(302);
        case 20207:
            return lbl_8087F1E4->GetText(298);
        case 20208:
            return lbl_8087F1E4->GetText(303);
        case 20210:
            return lbl_8087F1E4->GetText(299);
        case 20211:
        case 20432:
            return lbl_8087F1E4->GetText(304);
        case 20201:
            return lbl_8087F1E4->GetText(300);
        case 20202:
        case 20425:
            return lbl_8087F1E4->GetText(305);
        case 20216:
            return lbl_8087F1E4->GetText(296);
        case 20217:
            return lbl_8087F1E4->GetText(301);
        default:
            if (fn_8021A984(skill)) {
                return lbl_8087F1E4->GetText(296);
            }
            break;
        }
    }
    if (effect != 0 && skill != 0 && (skill->mUnkAC & 0x40) == 0x40) {
        return lbl_8087F1E4->GetText(306);
    }
    if (skill != 0 && (skill->mUnkAC & 0x100000) == 0x100000) {
        return lbl_8087F1E4->GetText(308);
    }
    return lbl_8087F1E4->GetText(307);
}

void GameUI::fn_803DF5B4() {
    mUnk2F0.clear();
    for (int i = 0; i < 6; i++) {
        PlayerInfo& target = mFriends[i];
        target.mUnk00 = 0;
        target.mChara = 0;
    }
    fn_803DF648(0);
    for (unsigned int i = 0; i < mUnk2F0.size(); i++) {
        PlayerInfo* target = mUnk2F0[i];
        target->mUnk00 = 20;
    }
}

void GameUI::fn_803DF648(int) {
    atn::static_vector<CharaTask*, 6> charas;
    for (PlayerTask* chara = FriendManager::instance_->GetFriendTop(); chara != 0; chara = chara->GetNext()) {
        if (chara->IsFreezeTask() && chara->mCtrlMode != 8) {
            continue;
        }
        if (chara->IsUnkJ() || chara->mUnkC54 == 0) {
            continue;
        }
        if (0 < chara->mUnk60->mUnk2C && chara->mUnk60->mUnk2C <= 26) {
            charas.push_back(chara);
            if (charas.full()) {
                break;
            }
        }
    }
    if (MP::Manager2::Instance() != 0) {
        for (int i = 0; i < MP::Manager2::Instance()->GetPlayerNum(); i++) {
            MP::PlayerInfo* player = MP::Manager2::Instance()->GetPlayer(i);
            if (player != MP::Manager2::Instance()->fn_804EB874() && player->mChara != 0 && player->mValid == 1 &&
                PlayerManager::instance_ != 0 && PlayerManager::instance_->GetHead() != 0 &&
                PlayerManager::instance_->GetHead()->fn_8016F3D0(player->mChara, 1)) {
                charas.push_back(player->mChara);
            }
        }
    }

    for (unsigned int i = 0; i < mUnk2F0.size(); i++) {
        PlayerInfo* info = mUnk2F0[i];
        info->mVisible = 0;
        for (unsigned int j = 0; j < charas.size(); j++) {
            if (charas[j] == info->mChara) {
                info->mVisible = 1;
            }
        }
    }
    for (unsigned int i = 0; i < charas.size(); i++) {
        CharaTask* chara = charas[i];
        PlayerInfo* info = FindFriend(chara);
        if (info != 0) {
            info->mChara = chara;
            info->mVisible = 1;
        }
    }
    mUnk2F0.clear();
    for (int i = 0; i < 6; i++) {
        if (mFriends[i].mChara != 0) {
            mUnk2F0.push_back(&mFriends[i]);
        }
    }
    std::sort(mUnk2F0.begin(), mUnk2F0.end(), ComparePlayerInfo());
}

void GameUI::fn_803E0D4C() {
    mPlayer.Clear();
}

void GameUI::fn_803E0D84() {
    for (int i = 0; i < 6; i++) {
        mIconInfos[i].mCurrent = -1;
        for (int j = 0; j < 5; j++) {
            if (&mIconInfos[i] != 0) {
                mIconInfos[i].mAnim[j]->SetTimer(0.0f);
            }
        }
    }
    mOneshotParams.clear();
}

void GameUI::fn_803E0E10(CharaTask* chara, PlayerInfo* info, int index) {
    if (MP::Manager2::Instance() != 0 && (MP::Manager2::Instance()->mUnk50C != 0 || MP::Manager2::Instance()->mState != 30)) {
        return;
    }

    GameTask* game = GameTask::GetInstance();
    int isShown = 1;
    int mode = game->GetGlobalFlag(0x69);
    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    int isBattle = GameTask::GetInstance()->mUnk5660;
    int isHidden = GameTask::GetInstance()->GetGlobalFlag(0x25);
    if (mode == 1) {
        if (index != -1 && player != 0) {
            isShown = isShown && (isBattle != 0 || (player->HasUnk648() && !isHidden));
        }
    } else if (mode != 2) {
        if (ChaseManager::sInstance == 0 || ChaseManager::sInstance->GetState() == ChaseManager::STATE_0) {
            if (player != 0) {
                isShown = isShown && (isBattle != 0 || (player->HasUnk648() && !isHidden) || MP::Manager2::Instance() != 0);
            }
        }
    }
    int type = chara->mUnk60->mUnk2C;
    isShown = isShown && 0 < type && type <= 26;
    isShown = isShown && (game->GetCamera().GetMode() != 6 || MP::Manager2::Instance() != 0);
    isShown = isShown && Config::GetInstance()->mUI.mShowPlayerUI != 0;

    int time = chara->mStatus.mUnk300;
    if (chara->mStatus.mHP == 0.0f) {
        time--;
        if (time <= 0) {
            time = 0;
        }
    }

    int hp = chara->mStatus.mHP;
    if (info->mUnk34 != chara->mStatus.mUnkE8.mUnk84) {
        info->mUnk50 = 0;
        info->mUnk48 = 0;
    } else if (chara->mStatus.mUnkE8.mUnk8C >= 0.0f && (float)(info->mUnk30 - hp) >= 1.0f) {
        info->mUnk50 = 1;
        info->mUnk48 = 20;
        info->mHpmp->SetTimer(0.0f);
    } else if (chara->mStatus.mUnkE8.mUnk8C <= 0.0f && (float)(hp - info->mUnk30) >= 1.0f) {
        info->mUnk50 = 0;
        info->mUnk48 = 20;
        info->mHpmp->SetTimer(0.0f);
    }
    info->mUnk34 = chara->mStatus.mUnkE8.mUnk84;
    info->mUnk30 = hp;
    if (info->mUnk48 > 0) {
        info->mUnk48--;
        info->mUnk38 = atn::Lerp((float)hp, (float)info->mUnk38, 0.15f);
    } else {
        info->mUnk38 = hp;
    }
    info->mUnk3C = (float)info->mUnk38 / (float)chara->mStatus.mUnkE8.mUnk84;

    if (info->mLv != 0) {
        int frames = 15;
        if (time <= 0) {
            frames = 20;
        }
        int life = chara->mStatus.mUnk224;
        if (info->mUnk40 > life) {
            if (info->mUnk40 - life != 1) {
                info->mUnk4C = 0;
            } else {
                info->mUnk4C = frames;
            }
        } else if (info->mUnk5C > time) {
            info->mUnk4C = frames;
        } else if (info->mUnk4C <= 0) {
            info->mUnk4C = 0;
        }
        info->mUnk40 = chara->mStatus.mUnk224;
        info->mUnk5C = time;
    }

    const db::Skill* skill;
    if (chara->fn_8016E484()) {
        skill = fn_80219344(chara, 5);
    } else {
        skill = chara->mStatus.mUnk2CC[3].mUnk00[0] > 0 ? db::GetSkill(chara->mStatus.mUnk2CC[3].mUnk00[0]) : 0;
    }
    float tension = MIN(1.0f, chara->mStatus.mUnk228);
    if (isShown && (tension >= 1.0f || chara->mStatus.HasUnk2F4())) {
        info->mTpShine->MeltTask();
    }
    info->mUnk44 = tension;
    int life = MAX(0, MIN(5, chara->mStatus.mUnk224));

    int exp = chara->mStatus.mGrowth.mUnk04;
    int next = chara->mStatus.fn_8012B028();
    float expRate = (float)exp / (float)(exp + next);
    float slide = info->mUnk00 / 20.0f;
    int hasMagic = fn_80219344(chara, 1) != 0;
    int isEnabled = 1;
    if (GameTask::GetInstance() != 0 && GameTask::GetInstance()->GetGlobalFlag(0x88)) {
        isEnabled = 0;
    }
    hasMagic |= isEnabled;
    float chantRate = 0.0f;
    if (chara->mCtrlMode == 6 && (chara->GetUnk560() == 0x1D || chara->GetUnk560() == 0x1E)) {
        chantRate = chara->GetUnkFB8() / chara->GetUnkFBC();
    }
    chantRate = MIN(1.0f, chantRate);
    if (!isShown) {
        return;
    }

    atn::D2ARect rect;
    if (info->mHpmp != 0) {
        info->mHpmp->SetVariableFloat("line", index);
        info->mHpmp->SetVariableFloat("join", slide);
        rect = info->mHpmp->GetRect("base_point");
        info->mHpmp->MeltTask();
        info->mHpmp->SetVariableString("chara_name", chara->mUnk60->mShortName);
        info->mHpmp->SetVariableFloat("hpRate", info->mUnk3C);
        info->mHpmp->SetVariableFloat("expRate", expRate);
        info->mHpmp->SetVariableNumber("nowLv", chara->mStatus.mUnkE8.mUnk78, 0);
        info->mHpmp->SetVariableNumber("maxLv", chara->mStatus.mUnk28.mUnk78, 0);
        info->mHpmp->SetVariableNumber("nowHP", info->mUnk38, 0);
        info->mHpmp->SetVariableNumber("maxHP", chara->mStatus.mUnkE8.mUnk84, 0);
        if (MP::Manager2::Instance() != 0) {
            info->mHpmp->SetVariableString("nowLv", L"");
            info->mHpmp->SetVariableString("string0016", L"");
        }
        if (chara->mStatus.mUnkE8.mUnk8C > 0.0f && info->mUnk3C < 1.0f) {
            info->mHpmp->SetVariableFloat("heal", 1.0f);
            info->mHpmp->SetVariableColor("flashColor", 255.0f, 255.0f, 255.0f);
        } else {
            if (info->mUnk48 > 0) {
                info->mHpmp->SetVariableFloat("heal", 1.0f);
            } else {
                info->mHpmp->SetVariableFloat("heal", 0.0f);
            }
            if (info->mUnk50 != 0) {
                info->mHpmp->SetVariableColor("flashColor", 255.0f, 0.0f, 0.0f);
            } else {
                info->mHpmp->SetVariableColor("flashColor", 0.0f, 255.0f, 0.0f);
            }
        }
        if (chara->IsUnkI()) {
            info->mHpmp->SetVariableColor("faceColor", 0xFFC83C14u);
        } else {
            info->mHpmp->SetVariableColor("faceColor", 0xFFFFFFFFu);
        }

        atn::Vector4 uv(0.0f, 0.0f, 0.125f, 0.25f);
        if (0 < type && type <= 26) {
            int x = type % 8;
            int y = type / 8;
            uv = atn::Vector4(0.125f * x, 0.25f * y, 0.125f * (x + 1), 0.25f * (y + 1));
        }
        info->mHpmp->SetVariableUv("faceUV", uv);
        info->mHpmp->SetVariableUv("faceMUV", uv);
        if (skill != 0 && skill->mId > 0 && MP::Manager2::Instance() == 0) {
            info->mHpmp->SetVariableFloat("tpBarOn", 1.0f);
            if (chara->mStatus.HasUnk2F4()) {
                info->mHpmp->SetVariableFloat("tpRate", chara->mStatus.GetUnk2F4() / (chara->mStatus.mUnk2F8 + 0.00001f));
            } else {
                info->mHpmp->SetVariableFloat("tpRate", tension);
            }
        } else {
            info->mHpmp->SetVariableFloat("tpBarOn", 0.0f);
        }
        if (hasMagic) {
            float mpRate = chara->mStatus.mUnkE8.mUnk88 > 0 ? chara->mStatus.mUnk08 / chara->mStatus.mUnkE8.mUnk88 : 0.0f;
            info->mHpmp->SetVariableFloat("mpBarOn", 1.0f);
            info->mHpmp->SetVariableFloat("mpRate", mpRate);
            info->mHpmp->SetVariableFloat("mpMax01", mpRate < 0.25f ? 0.0f : 1.0f);
            info->mHpmp->SetVariableFloat("mpMax02", mpRate < 0.5f ? 0.0f : 1.0f);
            info->mHpmp->SetVariableFloat("mpMax03", mpRate < 0.75f ? 0.0f : 1.0f);
            info->mHpmp->SetVariableFloat("mpMax04", mpRate < 1.0f ? 0.0f : 1.0f);
        } else {
            info->mHpmp->SetVariableFloat("mpBarOn", 0.0f);
        }
    }

    if (info->mTpShine != 0) {
        info->mTpShine->SetVariableRect("base_pos", rect);
        if (skill != 0 && skill->mId > 0) {
            info->mTpShine->SetVariableFloat("faceU", 0.125f * (type % 8));
            info->mTpShine->SetVariableFloat("faceV", 0.25f * (type / 8));
            if (chara->mStatus.HasUnk2F4()) {
                info->mTpShine->SetVariableFloat("tpRate",
                                                 chara->mStatus.GetUnk2F4() / (chara->mStatus.mUnk2F8 + 0.00001f));
            } else {
                info->mTpShine->SetVariableFloat("tpRate", 1.0f);
            }
        }
    }

    if (info->mLv != 0) {
        info->mLv->SetVariableRect("base_pos", rect);
        info->mLv->MeltTask();
        if (info->mUnk4C > 0) {
            info->mUnk4C--;
            info->mLv->SetStep(1.0f);
            info->mLv->SetVariableNumber("beforeLife", time + 1, 0);
            info->mLv->SetVariableNumber("afterLife", time, 0);
        } else {
            info->mLv->SetStep(0.0f);
            if (time <= 0) {
                info->mLv->SetTimer(20.0f * (5 - chara->mStatus.mUnk224) + 30.0f);
            } else {
                float timer = MAX(0.0f, 15.0f * (2 - time));
                info->mLv->SetTimer(timer);
            }
            info->mLv->SetVariableNumber("beforeLife", time, 0);
            info->mLv->SetVariableNumber("afterLife", time, 0);
        }
        if (time <= 0) {
            info->mLv->SetVariableFloat("colOn", 1.0f);
        } else {
            info->mLv->SetVariableFloat("colOn", 0.0f);
        }
        if (life <= 1) {
            info->mLv->SetVariableFloat("colR", 255.0f);
            info->mLv->SetVariableFloat("colG", 0.0f);
            info->mLv->SetVariableFloat("colB", 0.0f);
        } else if (life <= 2) {
            info->mLv->SetVariableFloat("colR", 255.0f);
            info->mLv->SetVariableFloat("colG", 180.0f);
            info->mLv->SetVariableFloat("colB", 0.0f);
        } else {
            info->mLv->SetVariableFloat("colR", 0.0f);
            info->mLv->SetVariableFloat("colG", 255.0f);
            info->mLv->SetVariableFloat("colB", 100.0f);
        }
    }

    if (info->mIconHelpLoop != 0) {
        info->mIconHelpLoop->SetVariableRect("base_pos", rect);
        if (chara->IsUnkI()) {
            info->mIconHelpLoop->MeltTask();
            info->mIconHelpLoop->SetStep(1.0f);
        }
        if (chara->mStatus.mUnk224 == 1 && info->mUnk4C == 0) {
            info->mIconHelpLoop->MeltTask();
            info->mIconHelpLoop->SetStep(1.4f);
        }
        if (0 < type && type <= 26) {
            info->mIconHelpLoop->SetVariableFloat("faceU", 0.125f * (type % 8));
            info->mIconHelpLoop->SetVariableFloat("faceV", 0.25f * (type / 8));
        } else {
            info->mIconHelpLoop->SetVariableFloat("faceU", 0.0f);
            info->mIconHelpLoop->SetVariableFloat("faceV", 0.0f);
        }
        info->mIconHelpLoop->SetVariableString("chara_name", chara->mUnk60->mShortName);
        info->mIconHelpLoop->SetVariableNumber("nowLv", chara->mStatus.mUnkE8.mUnk78, 0);
    }

    if (info->mIconHateLoop != 0) {
        info->mIconHateLoop->SetVariableRect("base_pos", rect);
        if (chara->GetUnk12A4_10()) {
            info->mIconHateLoop->MeltTask();
        }
        if (0 < type && type <= 26) {
            info->mIconHateLoop->SetVariableFloat("faceU", 0.125f * (type % 8));
            info->mIconHateLoop->SetVariableFloat("faceV", 0.25f * (type / 8));
        } else {
            info->mIconHateLoop->SetVariableFloat("faceU", 0.0f);
            info->mIconHateLoop->SetVariableFloat("faceV", 0.0f);
        }
    }

    if (info->mWindShine != 0 && hasMagic) {
        info->mWindShine->SetVariableRect("base_pos", rect);
        float mpRate = chara->mStatus.mUnkE8.mUnk88 > 0 ? chara->mStatus.mUnk08 / chara->mStatus.mUnkE8.mUnk88 : 0.0f;
        if (mpRate >= 1.0f) {
            info->mWindShine->MeltTask();
        }
    }

    if (info->mLast != 0) {
        info->mLast->SetVariableRect("base_pos", rect);
        info->mLast->SetStep(1.4f);
        if (chara->mStatus.mUnk224 == 1 && info->mUnk4C == 0) {
            info->mLast->MeltTask();
        }
    }

    int level = chara->mStatus.mUnkE8.mUnk78;
    if (info->mUnk54 == 0) {
        info->mUnk54 = level;
    }
    if (info->mUnk58 == 0) {
        info->mUnk58 = chara->mStatus.mUnk28.mUnk78;
    }
    if (info->mHeal != 0) {
        info->mHeal->SetVariableRect("base_pos", rect);
        if ((info->mUnk54 < level && chara->mUnk648 != 0 && info->mUnk58 == chara->mStatus.mUnk28.mUnk78) ||
            (info->mHeal->GetTimer() > 0.0f && info->mHeal->GetTimer() < info->mHeal->GetLastFrame())) {
            info->mHeal->SetVariableNumber("nowLv", level, 0);
            info->mHeal->MeltTask();
        }
    }
    if (info->mLvup != 0) {
        info->mLvup->SetVariableRect("base_pos", rect);
        if (info->mUnk58 < chara->mStatus.mUnk28.mUnk78) {
            info->mLvup->SetTimer(0.0f);
        }
        if (!info->mLvup->IsFinished()) {
            info->mLvup->MeltTask();
        }
    }
    info->mUnk54 = level;
    info->mUnk58 = chara->mStatus.mUnk28.mUnk78;
}

void GameUI::fn_803E2110(int type, CharaTask* chara) {
    if (chara->mType == 3) {
        mOneshotParams.push_back(OneshotParam(type, chara));
    }
}

void GameUI::fn_803E2410(CharaTask* chara) {
    if (chara->mUnk12AA_20) {
        chara->DrawCountDownUI(this);
        return;
    }
    if (!chara->IsUnkD()) {
        return;
    }
    if (chara->GetType() != 0 && chara->mAIData.mUnkC0 == 0) {
        return;
    }
    if (chara->mUnk12A4_04 != 1) {
        return;
    }
    if (MP::Manager2::Instance() != 0 && chara->GetType() != 0 && MP::Manager2::Instance()->mMode540 != 2) {
        return;
    }

    if (chara->IsUnkE()) {
        const db::Skill* skill = chara->mSkill;
        if (skill != 0) {
            int hasFlag = (skill->mUnkAC >> 5) & 1;
            atn::Vector3 center = chara->vfunc20();
            atn::Vector3 position = atn::RenderManager::instance_->GetScreenPosition(center);
            if (chara->mType == 0) {
                position = atn::Vector3(320.0f, 170.0f, 0.5f);
            }
            if (0.0f < position.z && position.z < 1.0f) {
                int time = chara->fn_8016DAB0();
                if (chara->mType == 2) {
                    if (fn_8021A888(skill)) {
                        fn_803E2A30(2, time, position, 1, hasFlag);
                    } else {
                        fn_803E2A30(3, time, position, 1, 0);
                    }
                } else {
                    int count = 1;
                    PlayerTask* player = PlayerManager::instance_->GetHead();
                    if (player != 0 && player->mUnk12A4_10) {
                        count = 2;
                    }
                    if (chara->fn_801789D8(20415, 0)) {
                        count *= 2;
                    }
                    if ((chara->mStatus.mUnk14 & 0x2000) == 0x2000) {
                        count *= 2;
                    }
                    if (fn_8021A888(skill)) {
                        fn_803E2A30(0, time, position, count, 0);
                    } else {
                        fn_803E2A30(1, time, position, count, 0);
                    }
                }
            }
        }
    } else if (lbl_8087F9F8 != 0 && lbl_8087F9F8->mUnkA70 != 0) {
        atn::Vector3 center = chara->vfunc20();
        atn::Vector3 position = atn::RenderManager::instance_->GetScreenPosition(center);
        if (0.0f < position.z && position.z < 1.0f && chara->mType != 2) {
            int count = 1;
            PlayerTask* player = PlayerManager::instance_->GetHead();
            if (player != 0 && player->mUnk12A4_10) {
                count = 2;
            }
            if (chara->fn_801789D8(20415, 0)) {
                count *= 2;
            }
            if ((chara->mStatus.mUnk14 & 0x2000) == 0x2000) {
                count *= 2;
            }
            const db::Skill* skill = lbl_8087F9F8->fn_805ADD40(chara);
            if (skill != 0) {
                int time = chara->fn_8016DAB0();
                if (fn_8021A888(skill)) {
                    fn_803E2A30(0, time, position, count, 0);
                } else {
                    fn_803E2A30(1, time, position, count, 0);
                }
            }
        }
    } else if (chara->mStatus.fn_8013A16C(1)) {
        atn::Vector3 center = chara->mPosition + atn::Vector3(0.0f, 20.0f, 0.0f);
        atn::Vector3 position = atn::RenderManager::instance_->GetScreenPosition(center);
        int isVisible = 1;
        if (MP::Manager2::Instance() != 0 && chara->mType != 0) {
            isVisible = 0;
        }
        if (isVisible && 0.0f < position.z && position.z < 1.0f) {
            int time = chara->mStatus.fn_801333A4(1);
            if (time < 0) {
                time = 0;
            }
            fn_803E2A30(4, time, position, 1, 0);
        }
    } else if (chara->mStatus.fn_8013A16C(0x80000000)) {
        atn::Vector3 center = chara->mPosition + atn::Vector3(0.0f, 15.0f, 0.0f);
        atn::Vector3 position = atn::RenderManager::instance_->GetScreenPosition(center);
        if (0.0f < position.z && position.z < 1.0f) {
            int time = chara->mStatus.fn_801333A4(0x80000000);
            if (time < 0) {
                time = 0;
            }
            fn_803E2A30(5, time, position, 1, 0);
        }
    }
}

void GameUI::fn_803E2A30(int type, int time, atn::Vector3 position, int count, int a) {
    if (mUnkA8C >= 10) {
        return;
    }

    int seconds = fn_803CE854(time);
    int frame = fn_803CE8A8(time);
    atn::D2A_TaskInstance* point = mMagicPoint[mUnkA8C];
    atn::D2A_TaskInstanceLittle* speed = mMagicSpeed[mUnkA8C];
    atn::D2A_TaskInstanceLittle* giga = mMagicPointGiga[mUnkA8C];
    point->MeltTask();
    point->SetVariablePos("basePoint", position.x, 0);
    point->SetVariablePos("basePoint", position.y, 1);
    speed->SetVariablePos("basePoint", position.x, 0);
    speed->SetVariablePos("basePoint", position.y, 1);
    giga->SetVariablePos("basePoint", position.x, 0);
    giga->SetVariablePos("basePoint", position.y, 1);
    if (time == 0) {
        point->SetVariableString("damage", L"0");
    } else {
        point->SetVariableNumber("damage", seconds, 0);
    }

    int hasPoints = 0;
    int hasSpeed = 0;
    int pointNum = MAX(0, MIN(12, seconds));
    atn::Color color;
    if (type == 0) {
        hasPoints = 1;
        if (count > 1) {
            hasSpeed = 1;
        }
        color = mUnk2728;
    } else if (type == 1) {
        hasPoints = 1;
        if (count > 1) {
            hasSpeed = 1;
        }
        color = mUnk2738;
    } else if (type == 2) {
        hasPoints = 1;
        if (a != 0) {
            color = mUnk2768;
        } else {
            color = mUnk2748;
        }
    } else if (type == 3) {
        hasPoints = 1;
        color = mUnk2758;
    } else if (type == 4) {
        color = mUnk2778;
    } else if (type == 5) {
        color = atn::Color(240.0f / 255.0f, 0.0f, 0.0f, 1.0f);
    } else {
        color = atn::Color(240.0f / 255.0f, 170.0f / 255.0f, 0.0f, 1.0f);
    }
    point->SetVariableColor("baseColor", color);
    point->SetVariableFloat("colOn", 0.0f);
    point->SetVariableFloat("colR", 255.0f * color.r);
    point->SetVariableFloat("colG", 255.0f * color.g);
    point->SetVariableFloat("colB", 255.0f * color.b);
    for (int i = 0; i < 12; i++) {
        char name[64];
        sprintf(name, "pointCol%02d", i + 1);
        point->SetVariableColor(name, hasPoints && i < pointNum ? 255.0f : 0.0f, 0);
    }
    point->SetVariableColor("hateCol", hasSpeed ? 255.0f : 0.0f, 0);
    if (hasSpeed) {
        speed->MeltTask();
        speed->SetVariableFloat("colOn", 0.0f);
        speed->SetVariableFloat("colR", 255.0f * color.r);
        speed->SetVariableFloat("colG", 255.0f * color.g);
        speed->SetVariableFloat("colB", 255.0f * color.b);
        speed->SetVariableNumber("string0003(1)", count, 0);
    }
    if (time == 0) {
        point->SetTimer(15.0f);
        giga->SetTimer(15.0f);
    } else {
        point->SetTimer(frame);
        giga->SetTimer(frame);
    }
    if (speed->GetTimer() >= 15.0f) {
        speed->SetTimer(14.0f);
    }
    if (a != 0) {
        giga->MeltTask();
        giga->SetVariableFloat("colOn", 0.0f);
        giga->SetVariableFloat("colR", 50.0f);
        giga->SetVariableFloat("colG", 20.0f);
        giga->SetVariableFloat("colB", 90.0f);
    }
    mUnkA8C++;
}

void GameUI::fn_803E3050(atn::Vector3 position, atn::Vector3 screenPosition, const atn::Vector2& scale,
                         float distance) {
    for (TargetLockInfo* i = mTargetLockInfos.begin(); i != mTargetLockInfos.end(); i++) {
        if (distance < i->mDistance) {
            if (mTargetLockInfos.full()) {
                mTargetLockInfos.pop_back();
            }
            TargetLockInfo info;
            info.mPosition = position;
            info.mScreenPosition = screenPosition;
            info.mScale = scale;
            info.mDistance = distance;
            mTargetLockInfos.insert(i, info);
            return;
        }
    }
    if (!mTargetLockInfos.full()) {
        TargetLockInfo info;
        info.mPosition = position;
        info.mScreenPosition = screenPosition;
        info.mScale = scale;
        info.mDistance = distance;
        mTargetLockInfos.push_back(info);
    }
}

void GameUI::fn_803E32EC() {
    memcpy(&mUnk748, &mUnk764, sizeof(mUnk748));
    mUnk764.Clear();
    memcpy(&mUnk7F8, &mUnk7C0, sizeof(mUnk7F8));
    mUnk7C0.Clear();
}

void GameUI::fn_803E3384() {
    mUnk834 = 1;
    mUnk79C = mUnk764;
    mReactionOpen[0]->fn_803D213C();
    mReactionLoop[0]->fn_803D213C();
    mReactionShine[0]->fn_803D2A54();
    mReactionOpen[1]->fn_803D213C();
    mReactionLoop[1]->fn_803D213C();
    mReactionShine[1]->fn_803D2A54();
    mUnk748.Clear();
    mUnk764.Clear();
    mUnk780.Clear();
}

// Picture of a button of the controllers. The names of the types and members are descriptive.
struct ButtonIcon {
    wchar_t mName[4];   // +0x00
    atn::Vector4 mUv;  // +0x08
};

static ButtonIcon sButtonIcons[] = {
    {L"A", atn::Vector4(0.0f, 0.0f, 0.25f, 0.25f)},
    {L"B", atn::Vector4(0.25f, 0.0f, 0.5f, 0.25f)},
    {L"C", atn::Vector4(0.0f, 0.25f, 0.25f, 0.5f)},
    {L"Z", atn::Vector4(0.75f, 0.0f, 1.0f, 0.25f)},
    {L"1", atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"2", atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"+", atn::Vector4(0.5f, 0.25f, 0.75f, 0.5f)},
    {L"-", atn::Vector4(0.5f, 0.0f, 0.75f, 0.25f)},
    {L"", atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},  // the cross, shown by an own layout
    {L"", atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"", atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"", atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {L"a", atn::Vector4(0.0f, 0.5f, 0.25f, 0.75f)},
    {L"b", atn::Vector4(0.25f, 0.25f, 0.5f, 0.5f)},
    {L"x", atn::Vector4(0.5f, 0.75f, 0.75f, 1.0f)},
    {L"y", atn::Vector4(0.5f, 0.5f, 0.75f, 0.75f)},
    {L"L", atn::Vector4(0.0f, 0.75f, 0.25f, 1.0f)},
    {L"R", atn::Vector4(0.25f, 0.75f, 0.5f, 1.0f)},
    {L"ZL", atn::Vector4(0.75f, 0.5f, 1.0f, 0.75f)},
    {L"ZR", atn::Vector4(0.25f, 0.5f, 0.5f, 0.75f)},
};

// Button, name and picture of an action. The names of the type and members are descriptive.
struct ActionIcon {
    int mHasItem;       // +0x00, the name of an item is shown
    int mButton;        // +0x04, 0 to 8, see 0x803E3468
    int mText;          // +0x08, number of the name
    atn::Vector4 mUv;  // +0x0C
};

// Index is Unk764::mUnk00.
static ActionIcon sActionIcons[] = {
    {0, 1, 181, atn::Vector4(0.0f, 0.0f, 0.25f, 0.125f)},
    {0, 1, 182, atn::Vector4(0.25f, 0.125f, 0.5f, 0.25f)},
    {0, 0, 183, atn::Vector4(0.5f, 0.0f, 0.75f, 0.125f)},
    {0, 0, 184, atn::Vector4(0.25f, 0.0f, 0.5f, 0.125f)},
    {0, 0, 185, atn::Vector4(0.75f, 0.0f, 1.0f, 0.125f)},
    {0, 0, 186, atn::Vector4(0.5f, 0.0f, 0.75f, 0.125f)},
    {0, 6, 187, atn::Vector4(0.0f, 0.125f, 0.25f, 0.25f)},
    {0, 0, 188, atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 7, 189, atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 0, 191, atn::Vector4(0.25f, 0.375f, 0.5f, 0.5f)},
    {0, 4, 192, atn::Vector4(0.5f, 0.125f, 0.75f, 0.25f)},
    {0, 4, 194, atn::Vector4(0.5f, 0.25f, 0.75f, 0.375f)},
    {1, 5, 196, atn::Vector4(0.25f, 0.375f, 0.5f, 0.5f)},
    {0, 3, 200, atn::Vector4(0.75f, 0.25f, 1.0f, 0.375f)},
    {0, 4, 201, atn::Vector4(0.5f, 0.125f, 0.75f, 0.25f)},
    {0, 2, 202, atn::Vector4(0.5f, 0.5f, 0.75f, 0.625f)},
    {0, 6, 203, atn::Vector4(0.75f, 0.5f, 1.0f, 0.625f)},
    {0, 3, 204, atn::Vector4(0.75f, 0.25f, 1.0f, 0.375f)},
};

// Index is Unk764::mUnk04, used when Unk764::mUnk00 is 6.
static ActionIcon sGimmickActionIcons[] = {
    {0, 0, 205, atn::Vector4(0.0f, 0.125f, 0.25f, 0.25f)},
    {0, 6, 206, atn::Vector4(0.75f, 0.125f, 1.0f, 0.25f)},
    {0, 6, 207, atn::Vector4(0.0f, 0.125f, 0.25f, 0.25f)},
    {0, 5, 208, atn::Vector4(0.75f, 0.375f, 1.0f, 0.5f)},
    {0, 6, 209, atn::Vector4(0.25f, 0.375f, 0.5f, 0.5f)},
    {0, 7, 210, atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 211, atn::Vector4(0.0f, 0.5f, 0.25f, 0.625f)},
    {0, 6, 212, atn::Vector4(0.25f, 0.5f, 0.5f, 0.625f)},
    {0, 6, 213, atn::Vector4(0.0f, 0.25f, 0.25f, 0.375f)},
    {0, 6, 214, atn::Vector4(0.0f, 0.375f, 0.25f, 0.5f)},
    {0, 6, 215, atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 216, atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 217, atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 218, atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 8, 219, atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 220, atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 221, atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 222, atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 223, atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 5, 224, atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 5, 225, atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 226, atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
    {0, 6, 186, atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f)},
};

void GameUI::fn_803E3468(atn::D2A_Task* task, atn::D2A_Task* arrow, const Unk764* help, int a) {
    if (Config::GetInstance()->mUI.mShowActionIcon == 0) {
        return;
    }
    if (a == 0 && (help->mUnk00 == 6 || help->mUnk00 == 12 || help->mUnk00 == 9)) {
        return;
    }

    task->ClearFlag4();
    int type = help->mUnk00;
    int action = help->mUnk04;
    float hasItem = sActionIcons[type].mHasItem == 1 ? 1.0f : 0.0f;
    task->GetVars().SetVariableFloat("item", hasItem);
    char num[64];
    // This text and the two of fn_803E627C have a second terminator in the string pool.
    sprintf(num, "%d\0", help->mUnk08);
    task->SetVString("item_num", num);
    const db::Item* item = help->mUnk10;
    if (item != 0) {
        task->GetVars().SetVariableString("item_name", item->mName);
    }

    int button;
    int icon = 0;
    if (help->mUnk00 == 6) {
        button = sGimmickActionIcons[action].mButton;
    } else {
        button = sActionIcons[type].mButton;
    }

    int controller = atn::Pad::instance_->fn_800A58D0(atn::Pad::PORT_0);
    int isUnk30 = SetConfig::GetInstance()->mUnk24.mUnk0C == 0;
    int isUnk34 = SetConfig::GetInstance()->mUnk24.mUnk10 == 0;
    if (controller == 0) {
        if (SetConfig::GetInstance()->mUnk24.mUnk04 == 0) {
            switch (button) {
            case 0:
                icon = 0;
                break;
            case 1:
                icon = 0;
                break;
            case 2:
                icon = 3;
                if (isUnk34) {
                    icon = 2;
                }
                break;
            case 3:
                icon = 2;
                if (isUnk34) {
                    icon = 3;
                }
                break;
            case 4:
                icon = 0;
                break;
            case 5:
                icon = 0;
                break;
            case 6:
                icon = 0;
                break;
            case 7:
                icon = 1;
                break;
            case 8:
                icon = 0;
                break;
            }
        } else {
            switch (button) {
            case 0:
                icon = 8;
                if (isUnk30) {
                    icon = 9;
                }
                break;
            case 1:
                icon = 8;
                if (isUnk30) {
                    icon = 9;
                }
                break;
            case 2:
                icon = 3;
                if (isUnk34) {
                    icon = 2;
                }
                break;
            case 3:
                icon = 2;
                if (isUnk34) {
                    icon = 3;
                }
                break;
            case 4:
                icon = 0;
                break;
            case 5:
                icon = 8;
                if (isUnk30) {
                    icon = 9;
                }
                break;
            case 6:
                icon = 0;
                break;
            case 7:
                icon = 1;
                break;
            case 8:
                icon = 8;
                if (isUnk30) {
                    icon = 9;
                }
                break;
            }
        }
    } else {
        if (SetConfig::GetInstance()->mUnk24.mUnk04 == 0) {
            switch (button) {
            case 0:
                icon = 12;
                break;
            case 1:
                icon = 12;
                break;
            case 2:
                icon = 18;
                if (isUnk34) {
                    icon = 16;
                }
                break;
            case 3:
                icon = 16;
                if (isUnk34) {
                    icon = 18;
                }
                break;
            case 4:
                icon = 12;
                break;
            case 5:
                icon = 12;
                break;
            case 6:
                icon = 12;
                break;
            case 7:
                icon = 17;
                break;
            case 8:
                icon = 12;
                break;
            }
        } else {
            switch (button) {
            case 0:
                icon = 15;
                break;
            case 1:
                icon = 15;
                break;
            case 2:
                icon = 18;
                if (isUnk34) {
                    icon = 16;
                }
                break;
            case 3:
                icon = 16;
                if (isUnk34) {
                    icon = 18;
                }
                break;
            case 4:
                icon = 12;
                break;
            case 5:
                icon = 15;
                break;
            case 6:
                icon = 12;
                break;
            case 7:
                icon = 17;
                break;
            case 8:
                icon = 15;
                break;
            }
        }
    }

    task->SetVariableUv("btnUv", sButtonIcons[icon].mUv);
    task->SetVariableUv("btnUvMask", sButtonIcons[icon].mUv);
    task->GetVars().SetVariableFloat("crossOn", 0.0f);
    if (icon >= 8 && icon <= 11) {
        task->GetVars().SetVariableFloat("crossOn", 1.0f);
        if (arrow != 0) {
            arrow->ClearFlag4();
            arrow->GetVars().SetVariableFloat("arrowU", 0.0f);
            arrow->GetVars().SetVariableFloat("arrowD", 0.0f);
            arrow->GetVars().SetVariableFloat("arrowL", 0.0f);
            arrow->GetVars().SetVariableFloat("arrowR", 0.0f);
            switch (icon) {
            case 8:
                arrow->GetVars().SetVariableFloat("arrowU", 1.0f);
                break;
            case 9:
                arrow->GetVars().SetVariableFloat("arrowD", 1.0f);
                break;
            case 10:
                arrow->GetVars().SetVariableFloat("arrowL", 1.0f);
                break;
            case 11:
                arrow->GetVars().SetVariableFloat("arrowR", 1.0f);
                break;
            }
        }
    }

    if (help->mUnk00 == 6) {
        int text = sGimmickActionIcons[action].mText;
        task->GetVars().SetVariableString("action_name", lbl_8087F1E4->GetText(text));
        task->GetVars().SetVariableString("action_name_sub", lbl_8087F1E4->GetText(text));
        task->SetVariableUv("icon_uv", sGimmickActionIcons[action].mUv);
        task->SetVariableUv("icon_mk_uv", sGimmickActionIcons[action].mUv);
    } else {
        int text = sActionIcons[type].mText;
        task->GetVars().SetVariableString("action_name", lbl_8087F1E4->GetText(text));
        task->GetVars().SetVariableString("action_name_sub", lbl_8087F1E4->GetText(text));
        task->SetVariableUv("icon_uv", sActionIcons[type].mUv);
        task->SetVariableUv("icon_mk_uv", sActionIcons[type].mUv);
    }
}

void GameUI::fn_803E3BE8(GameMessage* message, int a, float time) {
    if (message != 0 && mUnk2640 != 0) {
        mUnk2640->mUnkB4 = 0;
        fn_803B78E8(mUnk2640);
        fn_803B6970(mUnk2640, message, a, time);
        mUnk2658 = 0;
    }
}

void GameUI::fn_803E3C78(const AccessPoint& point) {
    if (point.mType == 0) {
        if (point.mUnk14 != 0) {
            fn_803CF74C();
        }
        return;
    }

    PlayerTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    if (player == 0) {
        return;
    }

    int index = -1;
    float distance = (point.mPosition - player->mPosition).GetSquareLength();
    for (unsigned int i = 0; i < mAccessPoints.size(); i++) {
        if (distance < (mAccessPoints[i].mPosition - player->mPosition).GetSquareLength()) {
            if (mAccessPoints.full()) {
                mAccessPoints.pop_back();
            }
            mAccessPoints.insert(&mAccessPoints[i], point);
            index = i;
            break;
        }
    }
    if (index < 0 && !mAccessPoints.full()) {
        mAccessPoints.push_back(point);
        index = mAccessPoints.size() - 1;
    }

    if (index >= 0 && point.mUnk14 != 0) {
        for (int i = 0; i < index; i++) {
            if (mAccessPoints[i].mUnk14 != 0) {
                mAccessPoints[index].mUnk14 = 0;
                break;
            }
        }
        for (unsigned int i = index + 1; i < mAccessPoints.size(); i++) {
            AccessPoint& other = mAccessPoints[i];
            if (other.mUnk14 != 0) {
                other.mUnk14 = 0;
            }
        }
    }
    for (unsigned int i = 0; i < mAccessPoints.size(); i++) {
        if (mAccessPoints[i].mUnk14 != 0) {
            mAccessPoint = mAccessPoints[i];
            mUnkD3C = 1;
            break;
        }
    }
}

void GameUI::fn_803E4100() {
    mUnk748.Clear();
    mUnk764.Clear();
    mUnk780.Clear();
    mReactionOpen[0]->fn_803D213C();
    mReactionLoop[0]->fn_803D213C();
    mReactionShine[0]->fn_803D213C();
    mReactionOpen[1]->fn_803D213C();
    mReactionLoop[1]->fn_803D213C();
    mReactionShine[1]->fn_803D213C();
    mUnk834 = 0;
}

void GameUI::fn_803E41AC(CharaTask* chara) {
    if (mResultLvUp == 0) {
        return;
    }

    mResultLvUp->SetTimer(0.0f);
    mResultLvUp->SetTimerStep(1.0f);
    mResultNewSkill->SetTimer(0.0f);
    mResultNewSkill->SetTimerStep(1.0f);
    mResultParamOpen->SetTimer(0.0f);
    mResultParamOpen->SetTimerStep(1.0f);
    mResultParamLoop->SetTimer(0.0f);
    mResultParamLoop->SetTimerStep(1.0f);
    mUnk110C = chara;
    mUnk1118 = 0;
    mUnk111C = 0;
    mUnk112C = 0;
    mUnk1120 = 0;
    mUnk1124 = 0;
    mUnk1128 = 0;
    mUnk1130.clear();
    if (chara != 0) {
        atn::SE::Play("SE_UI001_011", 1.0f, 0, -1);
        atn::Vector3 position = mUnk110C->GetModel()->GetNodeMatrix("head")->GetTranslation();
        position.y += 2.0f;
        atn::Vector3 screenPosition = atn::RenderManager::instance_->GetScreenPosition(position);
        mResultLvUp->GetVars().SetVariablePos("base_point", screenPosition.x, 0);
        mResultLvUp->GetVars().SetVariablePos("base_point", screenPosition.y, 1);
        mResultNewSkill->GetVars().SetVariablePos("base_point", screenPosition.x, 0);
        mResultNewSkill->GetVars().SetVariablePos("base_point", screenPosition.y, 1);
    }
}

bool GameUI::fn_803E43A4() const {
    return mUnk1130.size() != 0;
}

void GameUI::fn_803E43B8(int a, int) {
    if (a != 0) {
        mUnkD8C = 1;
        mUnkD84 = 0;
        mNewFlashCountMax = 8;
        atn::SE::Play(sSoundNames[3], 0.5f, 0, -1);
    } else {
        mUnkD8C = 0;
        mUnkD88 = 0;
        mUnkD84 = 0;
    }
}

void GameUI::fn_803E4434(int a, int) {
    if (a != 0) {
        mUnkD8C = 2;
        mUnkD84 = 0;
        mNewFlashInfinity = 1;
        mNewFlashCountMax = 5;
    } else {
        mUnkD8C = 0;
        mUnkD88 = 0;
        mNewFlashInfinity = 0;
        mUnkD84 = 0;
    }
}

void GameUI::fn_803E4478() {
    mNewFlashCount = 0;
    mUnkD8C = 0;
    mUnkD88 = 0;
    mUnkD84 = 0;
    mNewFlashInfinity = 0;
    if (mNewMapOpen != 0) {
        mNewMapOpen->FreezeTask();
    }
    if (mNewMapLoop != 0) {
        mNewMapLoop->FreezeTask();
    }
}

void GameUI::fn_803E44C4(int a, int name, int time) {
    if (a != 0) {
        mUnk2644 = 1;
        mUnk2648 = name;
        mUnk264C = time;
        mUnk2650 = 0;
    } else if (mUnk2644 != 0 && mUnk2648 == name) {
        mUnk2650 = mUnk264C + 1;
    }
}

void GameUI::fn_803E4510() {
    mUnk2644 = 0;
    mUnk2648 = 0;
    mUnk264C = 45;
    mUnk2650 = 0;
    if (mMapName != 0) {
        mMapName->SetTimerStep(-1.0f);
        mMapName->SetTimer(0.0f);
    }
}

void GameUI::fn_803E454C() {
    fn_803E41AC(0);
    mUnk263C->Close(1);
    fn_803B6C88(mUnk2640, 1);
    mUnk114C = 0;
    mUnk110C = 0;
    mUnk1170 = 0;
    mUnk15B4 = 0;
    mUnk2658 = 0;
    fn_803E4100();
    fn_803E0D4C();
    for (int i = 0; i < 6; i++) {
        mFriends[i].Clear();
    }
    mInfo.mUnk00 = 0;
    mInfo.mItem = 0;
    mInfo.mSkill = 0;
    mInfo.mChara = 0;
    mBarrierParams.clear();
    mDiffuseParams.clear();
    fn_803E32EC();
    mOneshotParams.clear();
    mUnk85C.clear();
    mUnk1150 = 0;
    if (mWeakpointOpen != 0) {
        mWeakpointOpen->SetTimer(0.0f);
    }
    if (mWeakpointLoop != 0) {
        mWeakpointLoop->SetTimer(0.0f);
    }
    for (int i = 0; i < 32; i++) {
        mUnkF94[i] = 0;
        mUnk1014[i] = -1;
    }
    for (int i = 0; i < 8; i++) {
        mUnk10D4[i] = 0;
    }
    mUnk2620 = 0;
    mUnk2624 = 0;
    mEnemyHealPopups.clear();
    fn_803CF740();
    fn_803CF74C();
    fn_803E4510();
    if (mUnkD8C == 1) {
        fn_803E43B8(0, -1);
    }
    if (mUnkD8C == 2) {
        fn_803E4434(0, -1);
    }
}

void GameUI::fn_803E4950() {
    mInfo.mUnk00 = 0;
    mUnkDB0 = 0;
    mInfoBar->SetTimer(0.0f);
    mInfoBar->SetTimerStep(-1.0f);
}

void GameUI::fn_803E4978(const wchar_t* text) {
    if (text != 0) {
        mInfo.mUnk00 = 1;
        mInfo.mUnk04 = 0;
        mInfo.mText = text;
        mUnkDB0 = 2;
    }
}

void GameUI::fn_803E4A20(const db::SkillBase* item, const db::SkillBase* skill) {
    if (item != 0) {
        mInfo.mUnk00 = 1;
        mInfo.mUnk04 = 1;
        mInfo.mItem = item;
        mInfo.mSkill = skill;
        mUnkDB0 = 2;
    }
}

float GameUI::fn_803E4A48() const {
    return mInfoBar->GetTimer() / 10.0f;
}

void GameUI::fn_803E4A5C(atn::static_vector<CharaSortParam, 32>* list, bool (*filter)(CharaTask*)) {
    atn::Vector3 position;
    PlayerTask* player = PlayerManager::instance_->GetHead();
    if (player != 0) {
        position = player->mPosition;
    }
    list->clear();
    for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
        if (!enemy->IsUnkD() || enemy->IsUnkJ() || enemy->mAIData.mUnkC0 == 0 || enemy->mUnk12A4_04 != 1) {
            continue;
        }
        float distance = (position - enemy->mPosition).GetSquareLength();
        int isListed = 0;
        if (filter != 0 && filter(enemy)) {
            isListed = 1;
        }
        if (isListed) {
            CharaSortParam param;
            param.mDistance = distance;
            param.mChara = enemy;
            int isInserted = 0;
            // The size of the member is used, although another list may be given.
            for (unsigned int i = 0; i < mCharaSortParams.size(); i++) {
                if ((*list)[i].mDistance < distance) {
                    if (list->full()) {
                        list->pop_back();
                    }
                    list->insert(&(*list)[i], param);
                    isInserted = 1;
                    break;
                }
            }
            if (!isInserted && !list->full()) {
                list->push_back(param);
            }
        }
    }
}

bool GameUI::fn_803E4DD4(CharaTask* chara) {
    if (chara != 0 && chara->mStatus.fn_80316F74()) {
        return true;
    }
    if (chara != 0 && chara->mStatus.mUnk430 > 0) {
        return true;
    }
    if (chara != 0 && chara->mStatus.fn_8013A16C(0x800000)) {
        return true;
    }
    return false;
}

void GameUI::fn_803E4E58(atn::D3AnimeInstance* anime, CharaTask* chara, atn::Vector3* offset, int a) {
    if (anime == 0 || chara == 0) {
        return;
    }

    fn_803E5200(anime, chara, offset);
    atn::Color color;
    if (a != 0) {
        color = atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
    } else if (chara->mStatus.fn_80134270()) {
        color = atn::Color(Config::GetInstance()->mHate.mLineColorMagic);
    } else if (chara->mStatus.fn_80134250()) {
        color = atn::Color(Config::GetInstance()->mHate.mLineColorArcher);
    } else {
        color = atn::Color(Config::GetInstance()->mHate.mLineColorSword);
    }
    anime->GetModel()->SetVariableColor("iconColor00", color);
    anime->GetModel()->SetVariableColor("iconColor01", color);
    anime->GetModel()->SetVariableColor("iconColor02", color);
    anime->GetModel()->SetVariableColor("iconColorSdw00", color);
    float start = 0.0f;
    float end = 40.0f;
    if (start > anime->GetModel()->GetTimer()) {
        anime->GetModel()->SetTimer(start);
    }
    if (end <= anime->GetModel()->GetTimer()) {
        anime->GetModel()->SetTimer(start);
    }
    offset->y += 1.5f;
}

void GameUI::fn_803E5200(atn::D3AnimeInstance* anime, CharaTask* chara, atn::Vector3* offset) {
    const atn::Vector3& camera = GameTask::GetInstance()->mCamera.mCamera.mPosition;
    const atn::Matrix3x4* head = chara->GetModel()->GetNodeMatrix("head");
    const atn::Matrix3x4* neck = chara->GetModel()->GetNodeMatrix("neck");
    atn::Vector3 position = head != 0   ? head->GetTranslation()
                            : neck != 0 ? neck->GetTranslation()
                                        : chara->mColliCapsule.GetEnd();
    position.y += 5.0f;
    position.y += static_cast<BattleCharaTask*>(chara)->mUnk149C;
    atn::Vector3 direction = camera - position;
    float distance = direction.fn_8000D3A4();
    direction.fn_800F7FF0();
    atn::Vector3 base = position + direction * 3.0f;
    direction.y = 0.0f;
    direction.fn_800F7FF0();
    atn::Vector3 front = atn::Vector3(0.0f, 0.0f, 1.0f) * anime->GetRotation();
    direction = front + direction;
    direction.fn_800F7FF0();
    direction = front + direction;
    direction.fn_800F7FF0();
    atn::Vector3 rotation = atn::fn_80011034(direction);

    atn::Vector3 sizeMin(mAccessIconSizeMin, mAccessIconSizeMin, mAccessIconSizeMin);
    atn::Vector3 sizeMax(mAccessIconSizeMax, mAccessIconSizeMax, mAccessIconSizeMax);
    float iconDistance = MAX(mAccessIconDistMin, MIN(mAccessIconDistMax, distance));
    float rate = iconDistance / (mAccessIconDistMax - mAccessIconDistMin);
    atn::Vector3 scale(1.0f, 1.0f, 1.0f);
    scale = atn::Lerp(sizeMax, sizeMin, rate);
    anime->MeltTask();
    anime->SetPosition(base + *offset);
    anime->SetRotation(atn::RotMatrixY(rotation.y));
    anime->SetScale(scale);
    anime->GetModel()->SetVariablePos("pos0003", 0.0f, 0);
    anime->GetModel()->SetVariablePos("pos0003", 0.0f, 1);
    anime->GetModel()->SetVariablePos("pos0003", iconDistance, 4);
}

void GameUI::fn_803E58CC() {
    if (mMusic != 0) {
        mMusic->SetTimer(0.0f);
    }
}

void GameUI::fn_803E58E4() {
    if (mArenaClear != 0) {
        mArenaClear->SetTimer(0.0f);
        atn::SE::Play(sSoundNames[12], 1.0f, 0, -1);
    }
}

bool GameUI::fn_803E5940() const {
    if (mArenaClear != 0) {
        return !mArenaClear->IsFreezeTask() && !mArenaClear->IsFinished();
    }
    return false;
}

void GameUI::fn_803E598C(int type, int time, int skillId) {
    if (type < 0) {
        return;
    }
    if (type >= 3 || mUnk2550[type] == 0) {
        return;
    }

    mUnk255C = -1;
    mUnk2560 = 0.0f;
    for (int i = 0; i < 3; i++) {
        if (mUnk2550[i] != 0) {
            mUnk2550[i]->fn_803D213C();
        }
    }
    mUnk255C = type;
    mUnk2560 = time;
    mUnk2550[type]->SetTimer(0.0f);
    if (type == 2) {
        const db::Skill* skill = skillId > 0 ? db::GetSkill(skillId) : 0;
        if (skill != 0) {
            const wchar_t* text;
            switch (skill->mId) {
            case 6004:
                text = lbl_8087F1E4->GetText(359);
                break;
            case 6042:
                text = lbl_8087F1E4->GetText(360);
                break;
            case 6043:
                text = lbl_8087F1E4->GetText(361);
                break;
            case 6015:
                text = lbl_8087F1E4->GetText(362);
                break;
            case 6044:
                text = lbl_8087F1E4->GetText(456);
                break;
            case 6047:
                text = lbl_8087F1E4->GetText(457);
                break;
            case 6033:
                text = lbl_8087F1E4->GetText(458);
                break;
            case 6024:
                text = lbl_8087F1E4->GetText(459);
                break;
            case 1730:
                text = lbl_8087F1E4->GetText(464);
                break;
            default:
                text = skill->mName;
                break;
            }
            if (text != 0) {
                mUnk2550[type]->GetVars().SetVariableString("string0007", text);
                mUnk2550[type]->GetVars().SetVariableString("string0002(1)", text);
            }
        }
    }
    if (MP::Manager2::Instance() != 0) {
        MP::Manager2::Instance()->fn_804DA47C();
    }
}

void GameUI::fn_803E5C60(CharaTask* chara) {
    if (chara == 0 || mMagic3 == 0) {
        return;
    }

    atn::Vector3 center = chara->vfunc20();
    atn::Vector3 position = atn::RenderManager::instance_->GetScreenPosition(center);
    if (0.0f < position.z && position.z < 1.0f) {
        atn::D2A_Task* task = mMagic3;
        task->fn_801F4CB4("string0001(1)", fn_803CE854(chara->fn_8016DAB0()), 0);
        task->fn_801F4CB4("string0002(1)", fn_803CE854(chara->fn_8016DAB0()), 0);
        task->GetVars().SetVariablePos("basePoint", position.x, 0);
        task->GetVars().SetVariablePos("basePoint", position.y, 1);
        task->SetTimer(0.0f);
        atn::SE::Play(sSoundNames[9], 0.5f, 0, -1);
    }
}

void GameUI::fn_803E5E64(int itemId, int num, int a) {
    const db::Item* item = itemId > 0 ? db::GetItem(itemId) : 0;
    if (item == 0) {
        return;
    }
    if (num == 0) {
        return;
    }

    wchar_t text[256];
    int isUnk64 = item->mEffect.mUnk50 == 2;
    if (item->mDoping.mUnk00 != 0) {
        int value = item->mDoping.mUnk04;
        switch (item->mDoping.mUnk00) {
        case 0:
            break;
        case 1:
            if (isUnk64) {
                atn::swprintf(text, lbl_8087F1E4->GetText(250), value);
            } else {
                atn::swprintf(text, lbl_8087F1E4->GetText(244), value);
            }
            break;
        case 2:
            if (isUnk64) {
                atn::swprintf(text, lbl_8087F1E4->GetText(251), value);
            } else {
                atn::swprintf(text, lbl_8087F1E4->GetText(245), value);
            }
            break;
        case 3:
            if (isUnk64) {
                atn::swprintf(text, lbl_8087F1E4->GetText(252), value);
            } else {
                atn::swprintf(text, lbl_8087F1E4->GetText(246), value);
            }
            break;
        case 4:
            if (isUnk64) {
                atn::swprintf(text, lbl_8087F1E4->GetText(253), value);
            } else {
                atn::swprintf(text, lbl_8087F1E4->GetText(247), value);
            }
            break;
        case 5:
            if (isUnk64) {
                atn::swprintf(text, lbl_8087F1E4->GetText(254), value);
            } else {
                atn::swprintf(text, lbl_8087F1E4->GetText(248), value);
            }
            break;
        case 6:
            if (isUnk64) {
                atn::swprintf(text, lbl_8087F1E4->GetText(249), value);
            } else {
                atn::swprintf(text, lbl_8087F1E4->GetText(243), value);
            }
            break;
        case 8:
            atn::swprintf(text, lbl_8087F1E4->GetText(255), value);
            break;
        case 9:
            atn::swprintf(text, lbl_8087F1E4->GetText(256), value);
            break;
        case 11:
            atn::swprintf(text, lbl_8087F1E4->GetText(257), value / 10.0f);
            break;
        }
    } else {
        Inventory::fn_80444CF8(text, itemId, num, a);
    }

    mItemPop->SetTimer(0.0f);
    mItemPop->GetVars().SetVariableString("arrowName02", text);
    mItemPop->GetVars().SetVariableString("string0006(1)", text);
    mItemPop->GetVars().SetVariableString("string0003(1)", text);
    if (item->mUnkC2 > 0 && (item->mUnkBC == 2 || item->mUnkBC == 3)) {
        mItemAtari->SetTimer(0.0f);
    }
}

void GameUI::fn_803E627C(int town) {
    char name[256];
    if (mTownOpen == 0) {
        sprintf(name, "/data/d2anime/ui_shop_town%02d_op.d2a\0", town - 1);
        mTownOpen = atn::D2A_Task::SetTask(this, name, 0);
        mTownOpen->SetTaskPause(1);
        mTownOpen->SetLoop(0);
        mTownOpen->SetField108(18);
    }
    if (mTownOpen2 == 0) {
        sprintf(name, "/data/d2anime/ui_shop_town%02d_op.d2a\0", town - 1);
        mTownOpen2 = atn::D2A_Task::SetTask(this, name, 0);
        mTownOpen2->SetTaskPause(1);
        mTownOpen2->SetLoop(0);
        mTownOpen2->SetField108(15);
    }
    if (mTownLoop == 0) {
        sprintf(name, "/data/d2anime/ui_shop_town%02d_loop.d2a\0", town - 1);
        mTownLoop = atn::D2A_Task::SetTask(this, name, 0);
        mTownLoop->SetTaskPause(1);
        mTownLoop->SetLoop(1);
        mTownLoop->SetField108(15);
    }
}

void GameUI::fn_803E63D0() {
    if (mTownOpen != 0) {
        mTownOpen->DeleteTask();
        mTownOpen = 0;
    }
    if (mTownOpen2 != 0) {
        mTownOpen2->DeleteTask();
        mTownOpen2 = 0;
    }
    if (mTownLoop != 0) {
        mTownLoop->DeleteTask();
        mTownLoop = 0;
    }
    mUnk2638 = 0;
}

int GameUI::fn_803E644C() {
    if (mTownOpen != 0 && !mTownOpen->IsQueriedTask()) {
        return 1;
    }
    if (mTownOpen2 != 0 && !mTownOpen2->IsQueriedTask()) {
        return 1;
    }
    if (mTownLoop != 0 && !mTownLoop->IsQueriedTask()) {
        return 1;
    }
    if (!GameTask::GetInstance()->fn_80370C2C()) {
        return 1;
    }
    return 0;
}

void GameUI::fn_803E64F0() {
    mTownOpen->SetTaskPause(0);
    mTownOpen->FreezeTask();
    mTownOpen2->SetTaskPause(0);
    mTownOpen2->FreezeTask();
    mTownLoop->SetTaskPause(0);
    mTownLoop->FreezeTask();
}

void GameUI::fn_803E656C() {
    if (mTownOpen == 0 || mTownOpen2 == 0 || mTownLoop == 0) {
        return;
    }
    if (mUnk2638 == 1 || mUnk2638 == 2) {
        return;
    }

    mTownOpen->SetTimer(0.0f);
    mTownOpen->SetTimerStep(1.0f);
    mTownOpen2->SetTimer(0.0f);
    mTownOpen2->SetTimerStep(1.0f);
    mTownLoop->SetTimer(0.0f);
    mUnk2638 = 1;
    if (GameTask::GetInstance() != 0) {
        GameTask::GetInstance()->fn_80370BD0(30, 0, 0.00001f);
    }
}

void GameUI::fn_803E65F8() {
    if (mTownOpen == 0 || mTownOpen2 == 0 || mTownLoop == 0) {
        return;
    }
    if (mUnk2638 == 3 || mUnk2638 == 0) {
        return;
    }

    mTownOpen->fn_803D213C();
    mTownOpen->SetTimerStep(-1.0f);
    mTownOpen2->fn_803D213C();
    mTownOpen2->SetTimerStep(-1.0f);
    mUnk2638 = 3;
    if (GameTask::GetInstance() != 0) {
        GameTask::GetInstance()->fn_80370B78(0xFF000000, 30, 0, 0.0001f);
    }
}

void GameUI::fn_803E668C() {
    if (mTownOpen == 0 || mTownOpen2 == 0 || mTownLoop == 0) {
        return;
    }
    if (!mTownOpen->IsQueriedTask() || !mTownOpen2->IsQueriedTask() || !mTownLoop->IsQueriedTask()) {
        return;
    }

    mTownOpen->FreezeTask();
    mTownOpen2->FreezeTask();
    mTownLoop->FreezeTask();
    if (mUnk2638 == 1) {
        mTownOpen->MeltTask();
        mTownOpen2->MeltTask();
        if (mTownOpen->IsFinished()) {
            mUnk2638 = 2;
        }
    } else if (mUnk2638 == 2) {
        mTownLoop->MeltTask();
    } else if (mUnk2638 == 3) {
        mTownOpen->MeltTask();
        mTownOpen2->MeltTask();
        if (mTownOpen->GetTimer() <= 0.0f) {
            mUnk2638 = 0;
        }
    }
    float rate = (mTownOpen->GetLastFrame() - mTownOpen->GetTimer()) / 7.0f;
    rate = 1.0f < rate ? 1.0f : rate;
    mTownOpen->SetVariableFloat("alpha", rate);
}

void GameUI::fn_803E6850(const CharaTask* chara, int count, int max, int a) {
    if (!mBarrierParams.full()) {
        mBarrierParams.push_back(BarrierParam(chara, count, max, a));
    }
}

void GameUI::fn_803E6890(CharaTask* chara, const db::SkillBase* skill) {
    if (mDiffuseParams.full() || skill == 0) {
        return;
    }

    int isFirst = 0;
    if (mDiffuseParams.size() == 0) {
        isFirst = 1;
    }
    int type = -1;
    if (chara == 0 || chara->mType == 2) {
        if (skill->mId == 138) {
            type = 10;
        }
    } else {
        switch (skill->mId) {
        case 130:
        case 136:
            type = 0;
            break;
        case 131:
        case 143:
            type = 1;
            break;
        case 133:
        case 137:
            type = 2;
            break;
        case 134:
        case 144:
            type = 3;
            break;
        case 153:
        case 157:
            type = 4;
            break;
        case 154:
        case 161:
        case 20433:
        case 20434:
            type = 5;
            break;
        case 150:
        case 156:
            type = 6;
            break;
        case 151:
        case 160:
        case 20426:
        case 20427:
            type = 7;
            break;
        case 12:
            type = 8;
            break;
        case 19:
            type = 9;
            break;
        }
    }
    if (type < 0) {
        return;
    }
    for (unsigned int i = 0; i < mDiffuseParams.size(); i++) {
        if (type == mDiffuseParams[i].mType) {
            return;
        }
    }
    mDiffuseParams.push_back(DiffuseParam(type, chara, skill));
    if (isFirst && mCircleBreak != 0) {
        mCircleBreak->SetTimer(0.0f);
        atn::SE::Play(sSoundNames[10], 1.0f, 0, -1);
    }
}

void GameUI::fn_803E6ADC(const atn::Vector3& a, const atn::Vector3& b) {
    if (mAspectEvent != 0) {
        mAspectEvent->SetTimer(0.0f);
        mAspectEvent->GetVars().SetVariablePos("basePos", 320.0f, 0);
        mAspectEvent->GetVars().SetVariablePos("basePos", 224.0f, 1);
    }
    if (mObjectLockHit != 0) {
        mObjectLockHit->SetTimer(0.0f);
    }
    mUnk888 = a;
    mUnk894 = b;
}

void GameUI::fn_803E6BB4(CharaTask* chara) {
    mUnk2624 = mUnk2620;
    mUnk2620 = chara;
    if (mUnk2620 != 0 && mUnk2624 != 0 && mUnk2620 != mUnk2624 && mLockOn != 0) {
        mLockOn->SetTimer(0.0f);
    }
}

void GameUI::fn_803E6BF0(CharaTask* chara, int value) {
    for (unsigned int i = 0; i < mEnemyHealPopups.size(); i++) {
        if (mEnemyHealPopups[i].mChara == chara) {
            mEnemyHealPopups[i].mFrame = 0;
            mEnemyHealPopups[i].mValue = value;
            return;
        }
    }
    if (!mEnemyHealPopups.full()) {
        EnemyHealPopup popup = {value, 0, chara};
        mEnemyHealPopups.push_back(popup);
    }
}

bool GameUI::fn_803E6C88(const CharaTask* chara) const {
    for (unsigned int i = 0; i < mEnemyHealPopups.size(); i++) {
        if (mEnemyHealPopups[i].mChara == chara) {
            return true;
        }
    }
    return false;
}

// The same as GameUI::fn_803DD160 for an instance.
void fn_803E6D4C(atn::D2A_TaskInstanceFBig* task, const CharaParam* param) {
    if (param == 0 || task == 0) {
        return;
    }

    task->SetVariableFloat("job01", 1.0f);
    task->SetVariableFloat("job02", 0.0f);
    fn_803E746C(task, param->mUnk122);
    if (param->mUnk120 == 2) {
        task->SetVariableFloat("attr01", 1.0f);
        task->SetVariableUv("attrUv01ma", atn::Vector4(0.25f, 0.25f, 0.5f, 0.5f));
        task->SetVariableUv("attrUv01mb", atn::Vector4(0.25f, 0.25f, 0.5f, 0.5f));
        task->SetVariableColor("attrCol01a", sAttrFire);
        task->SetVariableColor("attrCol01b", sAttrBack);
        task->SetVariableInt("attrBlend", 0);
    } else if (param->mUnk120 == 1) {
        task->SetVariableFloat("attr01", 1.0f);
        task->SetVariableUv("attrUv01ma", atn::Vector4(0.5f, 0.25f, 0.75f, 0.5f));
        task->SetVariableUv("attrUv01mb", atn::Vector4(0.5f, 0.25f, 0.75f, 0.5f));
        task->SetVariableColor("attrCol01a", sAttrIce);
        task->SetVariableColor("attrCol01b", sAttrBack);
        task->SetVariableInt("attrBlend", 0);
    } else if (param->mUnk120 == 4) {
        task->SetVariableFloat("attr01", 1.0f);
        task->SetVariableUv("attrUv01ma", atn::Vector4(0.75f, 0.25f, 1.0f, 0.5f));
        task->SetVariableUv("attrUv01mb", atn::Vector4(0.75f, 0.25f, 1.0f, 0.5f));
        task->SetVariableColor("attrCol01a", sAttrForest);
        task->SetVariableColor("attrCol01b", sAttrBack);
        task->SetVariableInt("attrBlend", 0);
    } else if (param->mUnk120 == 3) {
        task->SetVariableFloat("attr01", 1.0f);
        task->SetVariableUv("attrUv01ma", atn::Vector4(0.0f, 0.5f, 0.25f, 0.75f));
        task->SetVariableUv("attrUv01mb", atn::Vector4(0.0f, 0.5f, 0.25f, 0.75f));
        task->SetVariableColor("attrCol01a", sAttrWind);
        task->SetVariableColor("attrCol01b", sAttrBack);
        task->SetVariableInt("attrBlend", 0);
    } else if (param->mUnk120 == 5) {
        task->SetVariableFloat("attr01", 1.0f);
        task->SetVariableUv("attrUv01ma", atn::Vector4(0.0f, 0.25f, 0.25f, 0.5f));
        task->SetVariableUv("attrUv01mb", atn::Vector4(0.0f, 0.25f, 0.25f, 0.5f));
        task->SetVariableColor("attrCol01a", sAttrHoly);
        task->SetVariableColor("attrCol01b", sAttrBack);
        task->SetVariableInt("attrBlend", 0);
    } else if (param->mUnk120 == 6) {
        task->SetVariableFloat("attr01", 1.0f);
        task->SetVariableUv("attrUv01ma", atn::Vector4(0.5f, 0.5f, 0.75f, 0.75f));
        task->SetVariableUv("attrUv01mb", atn::Vector4(0.5f, 0.5f, 0.75f, 0.75f));
        task->SetVariableColor("attrCol01a", sAttrDark);
        task->SetVariableColor("attrCol01b", sAttrBack2);
        task->SetVariableInt("attrBlend", 3);
    } else if (param->mUnk120 == 7) {
        task->SetVariableFloat("attr01", 1.0f);
        task->SetVariableUv("attrUv01ma", atn::Vector4(0.75f, 0.5f, 1.0f, 0.75f));
        task->SetVariableUv("attrUv01mb", atn::Vector4(0.75f, 0.5f, 1.0f, 0.75f));
        task->SetVariableColor("attrCol01a", sAttrStar);
        task->SetVariableColor("attrCol01b", sAttrBack2);
        task->SetVariableInt("attrBlend", 3);
    } else {
        task->SetVariableFloat("attr01", 0.0f);
    }
}

void fn_803E746C(atn::D2A_TaskInstanceFBig* task, int job) {
    if (job == 4) {
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.5f, 0.0f, 0.75f, 0.25f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.5f, 0.0f, 0.75f, 0.25f));
        task->SetVariableColor("jobCol01a", sJobArcher);
        task->SetVariableColor("jobGradation", sJobArcher);
    } else if (job == 2) {
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.0f, 0.0f, 0.25f, 0.25f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.0f, 0.0f, 0.25f, 0.25f));
        task->SetVariableColor("jobCol01a", sJobMagic);
        task->SetVariableColor("jobGradation", sJobMagic);
    } else if (job == 3) {
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.25f, 0.0f, 0.5f, 0.25f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.25f, 0.0f, 0.5f, 0.25f));
        task->SetVariableColor("jobCol01a", sJobHealer);
        task->SetVariableColor("jobGradation", sJobHealer);
    } else if (job == 1) {
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetVariableColor("jobCol01a", sJobSoldier);
        task->SetVariableColor("jobGradation", sJobSoldier);
    } else {
        task->SetVariableUv("jobUv01ma", atn::Vector4(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetVariableUv("jobUv01mb", atn::Vector4(0.75f, 0.0f, 1.0f, 0.25f));
        task->SetVariableColor("jobCol01a", sJobOthers);
        task->SetVariableColor("jobGradation", sJobOthers);
    }
}
