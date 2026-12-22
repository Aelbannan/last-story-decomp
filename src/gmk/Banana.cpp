#include "gmk/Banana.h"
#include "Config.h"
#include "EventHookList.h"
#include "MemoryTag.h"
#include "Random.h"
#include "atn/Csv.h"
#include "atn/IRender.h"

#include <string.h>

extern "C" char* fn_8005B9CC(atn::CsvTab* csv);     // next cell
extern "C" int fn_8005BBF8(atn::CsvTab* csv);       // next line
extern "C" float fn_800DC288(const char* str);      // string to float
extern "C" void fn_80092F1C(atn::ModelBase* model, const char* name, const char* arg2, float distance);  // add a LOD
extern "C" atn::RenderParam* lbl_8087EFB4;          // atn::RenderManager::instance_

namespace gmk {

Banana* Banana::SetTask(atn::Task* parent, const gs::GimmickPoint* point) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) Banana(parent, point);
    }
    return 0;
}

Banana::~Banana() {}

bool Banana::Slot5() {
    return mModel.IsLoading() != 0;
}

void Banana::Slot6() {
    char name[256];
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());

    do {
        char* token = fn_8005B9CC(&csv);
        if (token[0] != ';') {
            if (strcmp(token, "MODEL") == 0) {
                mModel.LoadRequest(fn_8005B9CC(&csv), 0);
            } else if (strcmp(token, "MODEL_LOD") == 0) {
                strcpy(name, fn_8005B9CC(&csv));
                float distance = fn_800DC288(fn_8005B9CC(&csv));
                fn_80092F1C(&mModel, name, 0, distance);
            }
        }
    } while (fn_8005BBF8(&csv));
}

void Banana::Slot7() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());

    do {
        fn_8005B9CC(&csv);
    } while (fn_8005BBF8(&csv));
}

bool Banana::Query() {
    if (CheckCommonState() == 0) {
        mState = 2;
        return true;
    }
    return false;
}

void Banana::Slot8() {
    mPosition = mPoint->mPosition;
    mRotation.Set(0.0f, mPoint->mRotationY, 0.0f);
}

void Banana::LoopExecute() {
    if (mState == 1 || mPoint->mUnk7C == 0) {
        return;
    }
    atn::Vector3 diff = lbl_8087EFB4->mUnk10C - mPosition;
    if (diff.GetSquareLength() > 250000.0f && mState == 2) {
        return;
    }
    switch (mState) {
    case 3:
        mPosition += mVelocity;
        mRotation += mRotVelocity;
        mVelocity.y += -98.1f / (Config::instance_->mUnk030 * Config::instance_->mUnk030);
        mTimer++;
        if (mTimer > 45) {
            mState = 4;
            mTimer = 0;
        }
        break;
    case 4:
        mTimer++;
        if (mTimer > mPoint->mIntParams[0]) {
            mState = 2;
            mTimer = 0;
            Banana::Slot8();
        }
        break;
    }
    Update(mModel, 1);
}

void Banana::Draw() {
    if (mState == 1 || mState == 4 || mPoint->mUnk7C == 0) {
        return;
    }
    mModel.DrawRegister();
}

int Banana::ScriptTrigger(ScriptParam* param) {
    if (param == 0) {
        return 0;
    }
    mState = param->mState;
    if (mState == 3) {
        mVelocity.x = 2.0f * RANDOM_RATE() - 1.0f;
        mVelocity.z = 2.0f * RANDOM_RATE() - 1.0f;
        mVelocity.y = 1.0f;
        mRotVelocity.x = 0.62831855f * RANDOM_RATE();
        mRotVelocity.y = 0.62831855f * RANDOM_RATE();
        mRotVelocity.z = 0.62831855f * RANDOM_RATE();
    }
    EventHookList::Instance().Call(11, this, param);
    return mState;
}

bool Banana::Slot22() {
    bool result = false;
    if (mState == 2 && mPoint->mUnk7C != 0) {
        result = true;
    }
    return result;
}

atn::Model* Banana::GetCurrentModel() {
    return &mModel;
}

}  // namespace gmk
