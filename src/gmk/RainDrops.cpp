#include "gmk/RainDrops.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"

#include <string.h>

extern "C" char* fn_8005B9CC(atn::CsvTab*);
extern "C" int fn_8005BBF8(atn::CsvTab*);
extern "C" bool CheckCommonTask__13GimmickCommonFv(atn::Task* task);  // atn::Task::IsChildTaskAllQueried
extern "C" gmk::RainDropsTask* fn_8049CDBC(gmk::RainDrops*, int, atn::CsvTab*);
extern "C" void fn_800B2180(unsigned char*);
extern "C" void fn_80232B7C(const atn::Task* key, int group);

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

    if (CheckCommonState() == 0 && CheckCommonTask__13GimmickCommonFv(this)) {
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
        fn_80232B7C(this, mState);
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
        token = fn_8005B9CC(&csv);
        if (token[0] != ';') {
            if (strcmp(token, "EFP") == 0) {
                index++;
                if (index >= 9) {
                    index = 8;
                }
                mEfps[index].LoadRequest(fn_8005B9CC(&csv));
            } else if (strcmp(token, "RAINDROPS") == 0) {
                mTasks[index] = fn_8049CDBC(this, 8, &csv);
                mTasks[index]->SetTaskPause(1);
                if (mTasks[index]->mField50 != 0) {
                    fn_800B2180(mTasks[index]->mField54);
                }
            }
        }
    } while (fn_8005BBF8(&csv));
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
