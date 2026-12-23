#include "gmk/RainDrops.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"

#include <string.h>

extern "C" gmk::RainDropsTask* SetTask__12MapPartsRainFPQ23atn4TaskiRQ23atn6CsvTab(gmk::RainDrops*, int, atn::CsvTab*);
extern "C" void fn_800B2180(unsigned char*);

namespace gmk {

RainDrops* RainDrops::SetTask(atn::Task* parent, int id, int no) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) RainDrops(parent, id, no);
    }
    return 0;
}

RainDrops::~RainDrops() {
}

bool RainDrops::Query() {
    int i;

    if (CheckCommonState() == 0 && IsChildTaskAllQueried()) {
        for (i = 0; i < 9; i++) {
            if (mTasks[i] != 0) {
                mTasks[i]->SetTaskPause(0);
                mTasks[i]->FreezeTask();
            }
        }
        return true;
    }
    return false;
}

void RainDrops::Slot8() {
    if (mUnk58 > 0) {
        ScriptParam param(mUnk58);
        ScriptTrigger(&param);
    }
}

void RainDrops::LoopExecute() {
    if (mState == mPrevState) {
        return;
    }

    atn::EffectManager::instance_->GroupClear(this, mPrevState, 1);
    if (mEfps[mState].mField00 != 0) {
        atn::EffectManager::instance_->mUnkB8 = 1;
        atn::eff::nbEffGroup(this, mState);
        atn::EffectManager::instance_->PlayEfp(mEfps[mState], mPosition, mRotation, mScale.x);
        atn::EffectManager::instance_->mUnkB8 = 0;
    }

    if (mTasks[mState] != 0) {
        mTasks[mState]->MeltTask();
    }
    if (mTasks[mPrevState] != 0) {
        mTasks[mPrevState]->FreezeTask();
    }
    mPrevState = mState;
}

void RainDrops::Draw() {
}

bool RainDrops::Slot5() {
    int i;

    for (i = 0; i < 9; i++) {
        if (mEfps[i].IsLoading()) {
            return true;
        }
    }
    return false;
}

void RainDrops::Slot6() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    int index = 0;
    char* token;

    do {
        token = csv.GetNextCell();
        if (token[0] != ';') {
            if (strcmp(token, "EFP") == 0) {
                index++;
                if (index >= 9) {
                    index = 8;
                }
                mEfps[index].LoadRequest(csv.GetNextCell());
            } else if (strcmp(token, "RAINDROPS") == 0) {
                mTasks[index] = SetTask__12MapPartsRainFPQ23atn4TaskiRQ23atn6CsvTab(this, 8, &csv);
                mTasks[index]->SetTaskPause(1);
                if (mTasks[index]->mField50 != 0) {
                    fn_800B2180(mTasks[index]->mField54);
                }
            }
        }
    } while (csv.NextLine());
}

int RainDrops::ScriptTrigger(ScriptParam* param) {
    int value;

    if (param == 0) {
        return 0;
    }
    value = param->mState;
    mState = value;
    return value;
}

} // namespace gmk
