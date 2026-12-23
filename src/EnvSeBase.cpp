#include "EnvSeBase.h"

#include "EnvSeBox.h"
#include "EnvSeGlobal.h"
#include "EnvSeLine.h"
#include "EnvSeManager.h"
#include "EnvSePoint.h"
#include "EnvSeSphere.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/StringUtil.h"

EnvSeBase::~EnvSeBase() {}

void EnvSeBase::vfunc5(atn::Csv* csv) {}

void EnvSeBase::UpdatePlaying() {
    if (EnvSeManager::instance_ == 0) {
        return;
    }
    if (EnvSeManager::instance_->IsLoading() || EnvSeManager::instance_->mUnk078 != 0) {
        return;
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 != 0 && GameTask::instance_->mUnk54E4 != 8) {
        return;
    }
    mActive = 1;
    if (EnvSeManager::instance_->mState != 5) {
        mActive = 0;
    } else if (!vfunc6()) {
        mActive = 0;
    }
    if (mActive != 0 && mParam->mUseFlag != 0 && GameTask::instance_ != 0) {
        int value;
        if (mParam->mFlagIsGlobal == 1) {
            value = GameTask::instance_->GetGlobalFlag(mParam->mFlagIndex);
        } else {
            value = GameTask::instance_->GetLocalFlag(mParam->mFlagIndex);
        }
        if (value == mParam->mFlagValue) {
            mActive = 1;
        } else {
            mActive = 0;
        }
    }
    if (mWait <= 0) {
        if (mActive != 0) {
            if (mPlaying == 0) {
                EnvSeManager::instance_->Play(mIndex);
            }
        } else {
            if (mPlaying != 0) {
                EnvSeManager::instance_->Stop(mIndex, 60);
            }
        }
    } else {
        mWait--;
    }
}

void EnvSeBase::SetPlaying(int playing) {
    mPlaying = playing;
    mWait = 30;
}

EnvSePoint* EnvSePoint::SetTask(atn::Task* parent, int index) {
    return new (MEMORY_TAG_12, "", "", 0) EnvSePoint(parent, index);
}

EnvSePoint::~EnvSePoint() {}

void EnvSePoint::vfunc5(atn::Csv* csv) {
    mParam->mPosition.x = atn::atof(csv->GetNextCell());
    mParam->mPosition.y = atn::atof(csv->GetNextCell());
    mParam->mPosition.z = atn::atof(csv->GetNextCell());
}

bool EnvSePoint::Query() {
    return IsChildTaskAllQueried();
}

void EnvSePoint::LoopExecute() {
    if (mIsLinePoint == 0) {
        UpdatePlaying();
    }
}

EnvSeLine* EnvSeLine::SetTask(atn::Task* parent, int index) {
    return new (MEMORY_TAG_12, "", "", 0) EnvSeLine(parent, index);
}

EnvSeLine::~EnvSeLine() {}

bool EnvSeLine::Query() {
    return IsChildTaskAllQueried();
}

EnvSeSphere* EnvSeSphere::SetTask(atn::Task* parent, int index) {
    return new (MEMORY_TAG_12, "", "", 0) EnvSeSphere(parent, index);
}

EnvSeSphere::~EnvSeSphere() {}

void EnvSeSphere::vfunc5(atn::Csv* csv) {
    mCenter.x = atn::atof(csv->GetNextCell());
    mCenter.y = atn::atof(csv->GetNextCell());
    mCenter.z = atn::atof(csv->GetNextCell());
    mRadius = atn::atof(csv->GetNextCell());
}

bool EnvSeSphere::Query() {
    return IsChildTaskAllQueried();
}

EnvSeBox* EnvSeBox::SetTask(atn::Task* parent, int index) {
    return new (MEMORY_TAG_12, "", "", 0) EnvSeBox(parent, index);
}

EnvSeBox::~EnvSeBox() {}

bool EnvSeBox::Query() {
    return IsChildTaskAllQueried();
}

EnvSeGlobal* EnvSeGlobal::SetTask(atn::Task* parent, int index) {
    return new (MEMORY_TAG_12, "", "", 0) EnvSeGlobal(parent, index);
}

EnvSeGlobal::~EnvSeGlobal() {}

void EnvSeGlobal::vfunc5(atn::Csv* csv) {
    mParam->mPosition.x = atn::atof(csv->GetNextCell());
    mParam->mPosition.y = atn::atof(csv->GetNextCell());
    mParam->mPosition.z = atn::atof(csv->GetNextCell());
}

bool EnvSeGlobal::Query() {
    return IsChildTaskAllQueried();
}

void EnvSeGlobal::LoopExecute() {
    UpdatePlaying();
}

bool EnvSeGlobal::vfunc6() {
    return true;
}
