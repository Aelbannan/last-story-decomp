#include "LastCocoonChrysalis.h"

#include <string.h>

#include <boost/tokenizer.hpp>

#include "CopyRobotTask.h"
#include "EnemyManager.h"
#include "Event/CommonData.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/Font.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderManager.h"
#include "db/Skill.h"
#include "gs/NpcSetPoint.h"

typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;

LastCocoonChrysalis::LastCocoonChrysalis(atn::Task* parent, const gs::NpcSetPoint* point)
    : EnemyTask(parent, point->mCharaId), mUnk14B8(0), mUnk14BC(0), mUnk14C0(0), mUnk14C4(0), mDebugDisp(0) {
    mUnk12A5_40 = 1;
    mStatus.mUnk18 |= 0x40;
    mStatus.mUnk18 |= 0x1000000;
    Event::String path("database/chara/special/");
    Event::String name("db_last_cocoon.csv");
    Event::String text(point->mUserData);
    Tokenizer tokens(text, boost::char_separator<char>(";"));
    for (Tokenizer::iterator it = tokens.begin(); it != tokens.end(); ++it) {
        if (strncmp(it->c_str(), "db_name=", 8) == 0) {
            name = it->c_str() + 8;
        }
    }
    Event::String fileName(path + name);
    mParamFile.VFunc01(fileName.c_str());
}

LastCocoonChrysalis::~LastCocoonChrysalis() {}

bool LastCocoonChrysalis::Query() {
    if (!IsLoading() && !mParamFile.IsLoading()) {
        atn::MindowsFolder* folder = mMindows.CreateFolder("LastCocoonChrysalis");
        folder->AddBool("DebugDisp", &mDebugDisp, 0, 0);
        if (mParamFile.GetBuffer() != 0 && GameTask::GetInstance() != 0) {
            if (GameTask::GetInstance()->GetScene() != 0) {
                atn::Csv csv(mParamFile.GetBuffer(), mParamFile.GetSize());
                do {
                    csv.GetNextCell();
                } while (csv.NextLine());
            }
        }
        mUnk14D0 = 2;
        mUnk14D8 = 5;
        mUnk14C8 = 6;
        mUnk14D4 = PlayerManager::GetInstance()->FindByField58(mUnk14D0);
        mUnk14DC = EnemyManager::GetInstance()->FindByField58(mUnk14D8);
        mUnk14CC = static_cast<CopyRobotTask*>(EnemyManager::GetInstance()->FindByField58(mUnk14C8));
        SetUnk14A8_04(0);
        return true;
    }
    return false;
}

void LastCocoonChrysalis::LoopExecute() {
    mUnk14C0++;
    if (mAIData.mUnkC0 == 0) {
        SetControlMode(3);
    }
    if (GameTask::GetInstance()->GetLocalFlag(200) == 1) {
        if (mUnk14CC != 0) {
            mUnk14CC->mUnk14B4 = mUnk14D4;
        }
        GameTask::GetInstance()->SetLocalFlag(200, 2);
    }
    if (GameTask::GetInstance()->GetLocalFlag(230) == 1) {
        PlayerTask* player = PlayerManager::GetInstance()->GetHead();
        player->fn_8016DF3C(0);
        player->fn_80154654(player->mUnkC50, 1);
        player->fn_8015495C(0, 1, 1, 1);
        player->mAIData.mTarget = 0;
        player->fn_8016DF3C(3);
        GameTask::GetInstance()->SetLocalFlag(230, 0);
    } else if (GameTask::GetInstance()->GetLocalFlag(230) == 2) {
        PlayerTask* player = PlayerManager::GetInstance()->GetHead();
        player->fn_8015495C(0, 1, 1, 1);
        player->mAIData.mTarget = 0;
        player->fn_8016DF3C(0);
        GameTask::GetInstance()->SetLocalFlag(230, 0);
    }
    if (GameTask::GetInstance()->GetLocalFlag(231) == 1) {
        mUnk14CC->fn_8016E4C4(1);
        mUnk14CC->mUnk14B8 = mUnk14DC;
        mUnk14CC->fn_801CCD00(2);
        mUnk14DC->mUnk54C |= 8;
        GameTask::GetInstance()->SetLocalFlag(231, 2);
    } else if (GameTask::GetInstance()->GetLocalFlag(231) == 2) {
        mUnk14DC->fn_80178668(db::GetSkill(5013), 0, 2, mUnk14DC, 0);
        atn::Vector3 pos = mUnk14DC->fn_80178164();
        const wchar_t* text = lbl_8087F1E4->GetText(63);
        float fontSize = 12.0f;
        float width = atn::Font::GetInstance()->GetFontSizeUnicode(fontSize, text, true, 1, 0.0f);
        atn::Vector3 screenPos = atn::RenderManager::GetInstance()->GetScreenPosition(pos);
        if (screenPos.z > 0.0f && screenPos.z < 1.0f) {
            atn::DrawHelper::GetInstance()->DrawFontU(
                screenPos.x - width * 0.5f, screenPos.y, 0.0f, fontSize, fontSize,
                text, 0xA000FFFF, true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
        }
        PlayerTask* player = PlayerManager::GetInstance()->GetHead();
        if (player->mCtrlMode == 6 && player->mUnk560 == 10) {
            GameTask::GetInstance()->SetLocalFlag(231, 3);
        }
        if (mUnk14DC->mCtrlMode == 6 && mUnk14DC->mUnk560 == 10 && GameTask::GetInstance()->GetLocalFlag(75) == 0) {
            GameTask::GetInstance()->SetLocalFlag(75, 1);
        }
    } else if (GameTask::GetInstance()->GetLocalFlag(231) == 3) {
        mUnk14DC->fn_80178668(db::GetSkill(5013), 0, 2, mUnk14DC, 0);
        if (PlayerManager::GetInstance()->GetHead()->fn_80158BB4()) {
            GameTask::GetInstance()->SetLocalFlag(91, 1);
        }
    }
}

void LastCocoonChrysalis::Draw() {}

void LastCocoonChrysalis::Damaged(AttackInfo& info, int a) {}

void LastCocoonChrysalis::DamagedSub(AttackInfo& info) {}
