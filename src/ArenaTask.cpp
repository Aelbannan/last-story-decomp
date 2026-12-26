#include "ArenaTask.h"

#include <stdlib.h>
#include <wchar.h>

#include <macros.h>

#include "BattleCharaTask.h"
#include "BattleTask.h"
#include "CharaTask.h"
#include "GameScene.h"
#include "GameTextMessageWindow.h"
#include "GameUI.h"
#include "atn/DrawHelper.h"
#include "atn/Font.h"
#include "atn/SE.h"

extern "C" {
void fn_803B6970(GameTextMessageWindow* window, GameMessage* message, int a, float b);
void fn_803B78B4(GameTextMessageWindow* window, GameMessage* message);
}

static const char* const sLayoutNames[4] = {
    "/data/d2anime/arena_ready_go_xx.d2a",
    "/data/d2anime/arena_draw_xx.d2a",
    "/data/d2anime/arena_win_xx.d2a",
    "/data/d2anime/arena_lose_xx.d2a",
};

static const char* const sUnk80730DF0[4] = {
    0,
    "SE_DG009_007",
    "SE_DG009_007",
    0,
};

ArenaTask* ArenaTask::instance_;

ArenaTask* ArenaTask::SetTask(atn::Task* parent) {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_12, "", "", 0) ArenaTask(parent);
    }
    return instance_;
}

int ArenaTask::IsArenaScene(int type, int sceneId, int subId) {
    if (type == 2 && sceneId == 9) {
        return 1;
    }
    return 0;
}

ArenaTask::ArenaTask(atn::Task* parent)
    : atn::Task(parent), mState(0), mUnk4C(0), mUnk50(0), mUnk54(0), mRule(0), mUnk5C(0), mUnk2A8(0), mUnk2AC(0),
      mFlashTimer(0), mResult(0), mStartLayout(1), mKillSe(1), mEnableMessage(1) {
    for (int i = 0; i < 4; i++) {
        if (sLayoutNames[i] != 0) {
            mLayouts[i] = atn::D2A_Task::SetTask(this, sLayoutNames[i], 0);
            mLayouts[i]->SetLoop(0);
        } else {
            mLayouts[i] = 0;
        }
    }
}

ArenaTask::~ArenaTask() {
    instance_ = 0;
}

bool ArenaTask::Query() {
    return IsChildTaskAllQueried();
}

void ArenaTask::LoopExecute() {
    if (mState == 1) {
        mUnk2A8 = 0;
        mUnk2AC = 0;
        for (unsigned int i = 0; i < mMembers.size(); i++) {
            Member& member = mMembers[i];
            if (member.mTask->GetType() == 2) {
                mUnk2A8 += member.mUnk08;
            } else {
                mUnk2AC += member.mUnk08;
            }
        }
    }

    if (mFlashTimer > 0) {
        mFlashTimer--;
    }

    if (mRule == 0) {
        for (unsigned int i = 0; i < mMembers.size(); i++) {
            Member& member = mMembers[i];
            if ((member.mFlag & 1) == 1) {
                if (member.mTask->IsUnkC()) {
                    if (mStartPoints.size() != 0) {
                        const gs::WarpPoint** pointIt = &mStartPoints[rand() % mStartPoints.size()];
                        const gs::WarpPoint* point = *pointIt;
                        atn::Vector3 rot = member.mTask->GetDirection();
                        rot.y = point->mRotationY;
                        member.mTask->SetPosition(point->mPosition);
                        member.mTask->SetRotation(rot);
                        member.mStartPoint = point;
                        mStartPoints.erase(pointIt);
                    }
                    member.mFlag &= ~1;
                }
            }

            if (member.mTask->IsUnkD() && member.mStartPoint != 0) {
                mStartPoints.push_back(member.mStartPoint);
                member.mStartPoint = 0;
            }
        }
    }
}

void ArenaTask::Draw() {
    if (mState == 1 && mRule == 0) {
        float rate = MIN((float)mFlashTimer / 5.0f, 1.0f);
        float fontSize = 36.0f * (1.0f + rate);
        wchar_t text[256];
        swprintf(text, 256, L"%d - %d", mUnk2A8, mUnk2AC);
        float width = atn::Font::instance_->GetFontSizeUnicode(fontSize, text, true, 1, 0.0f);
        atn::DrawHelper::instance_->DrawFontU(320.0f - width / 2.0f, 50.0f, 0.0f, fontSize, fontSize, text,
                                              0xFFFFFFAA, true, 1, 0.0f, false, 0, 0.0f, 0.0f, 0xFF000000);
    }

    for (int i = 0; i < 4; i++) {
        if (mLayouts[i] != 0) {
            mLayouts[i]->FreezeTask();
        }
    }

    if (0 <= mResult && mResult < 5) {
        atn::D2A_Task* layout = 0;
        int resultIndex = 0;
        switch (mResult) {
        case 1:
            layout = mLayouts[0];
            resultIndex = -1;
            break;
        case 2:
            layout = mLayouts[2];
            resultIndex = 0;
            break;
        case 3:
            layout = mLayouts[3];
            resultIndex = 2;
            break;
        case 4:
            layout = mLayouts[1];
            resultIndex = 1;
            break;
        }
        if (layout != 0) {
            layout->MeltTask();
            layout->SetVariableFloat("resultIndex", (float)resultIndex);
            if (mStartLayout != 0) {
                layout->SetTimer(0.0f);
                mStartLayout = 0;
            }
        }
    }
}

void ArenaTask::fn_80043A24() {
    mUnk4C = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
    if (mUnk4C == 0) {
        return;
    }
    BattleTask* battle = BattleTask::instance_;
    if (battle == 0) {
        return;
    }
    int charaNum = battle->mCharaNum;
    BattleTask::HateStruct* hate = battle->GetHate();
    for (int i = 0; i < charaNum && !mMembers.full(); i++) {
        Member member;
        member.mTask = hate[i].mChara;
        mMembers.push_back(member);
    }
    mStartPoints.clear();
    const atn::SimpleArray<gs::WarpPoint>& points = mUnk4C->mPoints;
    for (unsigned int i = 0; i < points.size(); i++) {
        const gs::WarpPoint* point = &points[i];
        if (point->mId >= 50000) {
            mStartPoints.push_back(point);
        }
    }
}

void ArenaTask::fn_80043B34() {
    if (mState == 1) {
        return;
    }
    mState = 1;
    if (mRule == 0) {
        for (unsigned int i = 0; i < mMembers.size(); i++) {
            Member& member = mMembers[i];
            if (member.mTask->GetType() == 2) {
                member.mTask->mUnk12A5_01 = 1;
            }
        }
    } else if (mRule == 1) {
        for (unsigned int i = 0; i < mMembers.size(); i++) {
            Member& member = mMembers[i];
            if (member.mTask->GetType() == 2) {
                member.mTask->mUnk12A5_01 = 0;
            }
        }
    }
}

void ArenaTask::Finish() {
    if (mState == 1) {
        mState = 2;
    }
}

void ArenaTask::fn_80043BF4(int type, CharaTask* attacker, CharaTask* target) {
    Member* attackerMember = FindMember(attacker);
    Member* targetMember = FindMember(target);

    if (type == 1) {
        if (mKillSe != 0) {
            atn::SE::Play(sUnk80730DF0[mKillSe], 1.0f, 0, -1);
        }
        if (attackerMember != 0) {
            attackerMember->mKillNum++;
        }
        if (targetMember != 0) {
            targetMember->mUnk08++;
            if (mRule == 0) {
                targetMember->mFlag |= 1;
            }
        }
        mFlashTimer = 15;
    }

    if (target->GetType() == 0 || target->GetType() == 3) {
        fn_80043D58(0);
    } else if (target->GetType() == 2) {
        fn_80043D58(1);
    }
}

void ArenaTask::fn_80043D58(int index) {
    if (mEnableMessage == 0) {
        return;
    }
    GameTextMessageWindow* window = GameUI::instance_->fn_8036EE04();
    if (window == 0 || !window->IsReady(6.0f)) {
        return;
    }
    GameScene* scene = GameTask::instance_ != 0 ? GameTask::instance_->GetScene() : 0;
    if (scene == 0) {
        return;
    }
    atn::static_vector<MessageRange, 8>& list = mMessages[index];
    if (list.size() == 0) {
        return;
    }
    const MessageRange* range = &list[rand() % list.size()];
    GameMessage* message = scene->fn_803CC6B4(range->mFirst);
    if (message != 0) {
        fn_803B6970(window, message, 0, 6.0f);
    }
    window->mUnkB4 = 0;
    if (range->mLast > 0) {
        for (int id = range->mFirst + 1; id <= range->mLast; id++) {
            GameMessage* next = scene->fn_803CC6B4(id);
            if (next != 0) {
                fn_803B78B4(window, next);
            }
        }
    }
}
