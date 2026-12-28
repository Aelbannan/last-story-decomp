#include "gmk/TodomeCountUp.h"

#include "EnemyManager.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "NpcManager.h"
#include "PlayerManager.h"
#include "atn/Csv.h"
#include "atn/MindowsFolder.h"
#include "atn/SE.h"

#include <string.h>

namespace gmk {

TodomeCountUp* TodomeCountUp::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) TodomeCountUp(parent, point);
    }
    return 0;
}

TodomeCountUp::TodomeCountUp(atn::Task* parent, const gs::GimmickPoint* point)
    : GimmickCommon(parent, point->mGimmickId, point->mNo), mPoint(point) {
    mState = 0;
    switch (mPoint->mIntParams[0]) {
    case 0:
        mUnkFC = -1;
        mUnk108.VFunc01("/database/chara/special/db_pc_todome.csv");
        break;
    case 1:
        mUnkFC = mPoint->mIntParams[1];
        break;
    case 2:
        mUnkFC = mPoint->mIntParams[1];
        break;
    case 3:
        mUnkFC = mPoint->mIntParams[1];
        mUnk108.VFunc01("/database/chara/special/db_fr_todome.csv");
        break;
    }
}

TodomeCountUp::~TodomeCountUp() {}

bool TodomeCountUp::Slot5() {
    return mUnk108.IsLoading();
}

void TodomeCountUp::Slot7() {
    if (mUnk108.GetBuffer() == 0) {
        return;
    }
    atn::Csv csv(mUnk108.GetBuffer(), mUnk108.GetSize());
    do {
        char* token = csv.GetNextCell();
        if (token[0] != ';' && token[0] != '\0') {
            SeName name;
            strcpy(name.mName, token);
            mUnk110.push_back(name);
        }
    } while (csv.NextLine());
}

bool TodomeCountUp::Query() {
    if (CheckCommonState() == 0) {
        mState = 0;
        return true;
    }
    return false;
}

void TodomeCountUp::Slot8() {
    mPosition = mPoint->mPosition;
    mRotation.y = mPoint->mRotationY;
    switch (mPoint->mIntParams[0]) {
    case 0:
        mUnkF8 = PlayerManager::instance_->GetCharaTop();
        break;
    case 1:
        mUnkFC = mPoint->mIntParams[1];
        mUnkF8 = NpcManager::instance_->FindByField58(mUnkFC);
        break;
    case 2:
        mUnkF8 = EnemyManager::instance_->FindByField58(mUnkFC);
        break;
    case 3:
        mUnkF8 = PlayerManager::instance_->FindByField58(mUnkFC);
        break;
    }
    mUnk104 = mPoint->mIntParams[2];
    mUnk100 = 0;
    ScriptParam param(1);
    ScriptTrigger(&param);
}

void TodomeCountUp::LoopExecute() {
    if (mState == 0) {
        Slot8();
    }
    if (mState == 1) {
        return;
    }
}

void TodomeCountUp::Draw() {}

int TodomeCountUp::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    switch (param->mState) {
    case 1:
        mUnk100 = 0;
        mState = param->mState;
        break;
    case 2:
        mUnk100 = 0;
        mState = param->mState;
        break;
    case 3:
        if (param->mUnk10 == mUnkF8 && mState == 2) {
            atn::SE::Play(mUnk110[mUnk100].mName, param->mUnk10->mPosition, 1.0f, 0, -1);
            mUnk100++;
            if (GameTask::instance_ != 0 && mUnk104 > 0) {
                GameTask::instance_->SetLocalFlag(mUnk104, mUnk100);
            }
        }
        break;
    }
    return mState;
}

bool TodomeCountUp::Slot22() {
    return mState >= 2 && mPoint->mUnk7C != 0;
}

void TodomeCountUp::Slot25(atn::MindowsFolder* folder) {
    char name[32];
    MakeNameKey(name);
    atn::MindowsFolder* sub = mFolder.CreateFolder(folder, name);
    sub->AddInt("state", &mState, 0, 99, 1, 0, 0);
}

} // namespace gmk
