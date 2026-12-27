#include "EnvSeBase.h"

#include "Config.h"
#include "EnvSePoint.h"
#include "EnvSeLine.h"
#include "EnvSeSphere.h"
#include "EnvSeBox.h"
#include "EnvSeGlobal.h"
#include "EnvSeManager.h"
#include "Event/Manager.h"
#include "GameTask.h"
#include "MemoryTag.h"
#include "atn/AudioDevice.h"
#include "atn/ColliUtil.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/MatrixUtil.h"
#include "atn/RenderManager.h"
#include "atn/SoundManager.h"
#include "atn/Sphere.h"
#include "atn/StringUtil.h"
#include "std/basic_string.h"
#include "std/vector.h"

#include <boost/tokenizer.hpp>
#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern const atn::Vector3 lbl_807C7030;  // (0, 0, 0)

static const char* const sUnk8074B658[] = {
    "Point",
    "Line",
    "Sphere",
    "Box",
    "Global",
    "Area",
};

void EnvSeParam::Load(atn::Csv* csv) {
    strncpy(mName, csv->GetNextCell(), sizeof(mName));
    if (atn::AudioDevice::instance_ != 0) {
        mSoundId = atn::AudioDevice::instance_->fn_80049B74(mName);
    }
    mVolume = atn::atof(csv->GetNextCell());
    mDistance = atn::atof(csv->GetNextCell());
    mLpf = atn::atof(csv->GetNextCell());
    csv->GetNextCell();
    csv->GetNextCell();
    mUnk40 = atoi(csv->GetNextCell());
    csv->GetNextCell();
    csv->GetNextCell();
    mUseFlag = atoi(csv->GetNextCell());
    mFlagIsGlobal = atoi(csv->GetNextCell());
    mFlagIndex = atoi(csv->GetNextCell());
    mFlagValue = atoi(csv->GetNextCell());
    csv->GetNextCell();
    csv->GetNextCell();
    csv->GetNextCell();
}

EnvSeBase::~EnvSeBase() {}

void EnvSeBase::Load(atn::Csv* csv) {
    mUnk4C = atoi(csv->GetNextCell());
    csv->GetNextCell();
    mParam->Load(csv);
    vfunc5(csv);
    if (EnvSeManager::instance_ != 0 && Config::instance_->mUnk07C != 0) {
        atn::MindowsFolder* folder = EnvSeManager::instance_->mFolder;
        if (folder != 0) {
            char name[0x100];
            sprintf(name, "%s[%d] %s\0", sUnk8074B658[mParam->mType], mUnk4C, mParam->mName);
            folder = mMindows.CreateFolder(folder, name);
            folder->AddVector3("Position", &mParam->mPosition, -9999.0f, 9999.0f, 1.0f, fn_80361100,
                               (atn::MindowsListener*)this);
            folder->AddFloat("Distance", &mParam->mDistance, 1.0f, 9999.0f, 1.0f, fn_80361100,
                             (atn::MindowsListener*)this);
            folder->AddFloat("Volume", &mParam->mVolume, 0.0f, 2.0f, 0.1f, fn_80361100,
                             (atn::MindowsListener*)this);
            folder->AddFloat("LPF", &mParam->mLpf, 0.0f, 1.0f, 0.1f, fn_80361100,
                             (atn::MindowsListener*)this);
        }
    }
}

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

bool EnvSeBase::vfunc6() {
    if (atn::SoundManager::instance_ != 0) {
        if (mParam->mUnk40 == 1 && Event::Manager::s_Instance != 0 && Event::Manager::s_Instance->mSequence != 0) {
            return false;
        }
        if (atn::SoundManager::instance_->GetListener().mPosition.GetSquareDistance(mParam->mPosition) <=
            mParam->mDistance * mParam->mDistance) {
            return true;
        }
    }
    return false;
}

void EnvSeBase::fn_80361100(atn::MindowsListener* listener, int** value) {
    if (EnvSeManager::instance_ != 0) {
        EnvSeManager::instance_->UpdateSound(((EnvSeBase*)listener)->mIndex);
    }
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

void EnvSePoint::Draw() {
    if (mIsLinePoint != 0) {
        return;
    }
    if (EnvSeManager::instance_->mDebugLevel < 1) {
        return;
    }
    atn::DrawHelper::instance_->DrawLineSphere(mParam->mPosition, 3.0f, 0.0f,
                                               mPlaying ? 0xFFFF8080 : 0xFF7F4040);
    atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(mParam->mPosition);
    if (0.0f < screen.z && screen.z < 1.0f) {
        char text[0x100];
        sprintf(text, "%s[%d] %s\0", sUnk8074B658[mParam->mType], mUnk4C, mParam->mName);
        atn::DrawHelper::instance_->DrawFont(screen.x, screen.y, 0.0f, 12.0f, 12.0f, text,
                                             mPlaying ? 0xFFFFFFFF : 0xFF7F7F7F, true, 1, 0.0f, false);
    }
}

EnvSeLine* EnvSeLine::SetTask(atn::Task* parent, int index) {
    return new (MEMORY_TAG_12, "", "", 0) EnvSeLine(parent, index);
}

void EnvSeLine::vfunc5(atn::Csv* csv) {
    std::string text(csv->GetNextCell());
    std::vector<int> lines;
    typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;
    Tokenizer tokens(text, boost::char_separator<char>(":"));
    for (Tokenizer::iterator it = tokens.begin(); it != tokens.end(); it++) {
        lines.push_back(atoi(it->c_str()));
    }
    mLines.Create(lines.size(), MEMORY_TAG_0, "");
    for (unsigned int i = 0; i < lines.size(); i++) {
        mLines[i] = lines[i];
    }
}

EnvSeLine::~EnvSeLine() {}

bool EnvSeLine::Query() {
    return IsChildTaskAllQueried();
}

// Inlined in 0x80361D54, the name is descriptive.
static inline atn::Vector3 GetNearestPoint(const atn::Vector3& start, const atn::Vector3& end,
                                           const atn::Vector3& target) {
    atn::Vector3 diff = end - start;
    float lenSq = diff.GetSquareLength();
    if (fabsf(lenSq) < FLT_EPSILON) {
        return start;
    }
    float t = -diff.fn_801A03E8(start - target) / lenSq;
    t = (t > 0.0f ? t : 0.0f) < 1.0f ? (t > 0.0f ? t : 0.0f) : 1.0f;
    return start + diff * t;
}

void EnvSeLine::LoopExecute() {
    if (atn::SoundManager::instance_ == 0) {
        return;
    }
    atn::Vector3 listener;
    listener = atn::SoundManager::instance_->mListener.mPosition;
    atn::Vector3 nearest(0.0f, 0.0f, 0.0f);
    float minDistSq = 10000000000000000.0f;
    atn::SimpleArray<EnvSeConnection>& lines = EnvSeManager::instance_->mLines;
    for (unsigned int i = 0; i < mLines.size(); i++) {
        EnvSeConnection& line = lines[mLines[i]];
        EnvSePoint* startPoint = EnvSeManager::instance_->FindPoint(line.mStart);
        EnvSePoint* endPoint = EnvSeManager::instance_->FindPoint(line.mEnd);
        if (startPoint != 0 && endPoint != 0) {
            atn::Vector3 pos[2];
            pos[0] = startPoint->GetParam()->mPosition;
            pos[1] = endPoint->GetParam()->mPosition;
            atn::Vector3 point = GetNearestPoint(pos[0], pos[1], listener);
            float distSq = (point - listener).GetSquareLength();
            if (minDistSq > distSq) {
                minDistSq = distSq;
                nearest = point;
            }
        }
    }
    mParam->mPosition = nearest;
    if (mPlaying != 0) {
        EnvSeManager::instance_->UpdatePosition(mIndex);
    }
    UpdatePlaying();
}

void EnvSeLine::Draw() {
    if (EnvSeManager::instance_->mDebugLevel < 1) {
        return;
    }
    atn::SimpleArray<EnvSeConnection>& lines = EnvSeManager::instance_->mLines;
    for (unsigned int i = 0; i < mLines.size(); i++) {
        EnvSeConnection& line = lines[mLines[i]];
        EnvSePoint* startPoint = EnvSeManager::instance_->FindPoint(line.mStart);
        EnvSePoint* endPoint = EnvSeManager::instance_->FindPoint(line.mEnd);
        if (startPoint != 0 && endPoint != 0) {
            atn::Vector3 pos[2];
            pos[0] = startPoint->GetParam()->mPosition;
            pos[1] = endPoint->GetParam()->mPosition;
            atn::DrawHelper::instance_->DrawLine(pos[0], pos[1], 0.0f, mPlaying ? 0xFFFFFF80 : 0xFF7F7F40);
            atn::Vector3 center = (pos[0] + pos[1]) * 0.5f;
            atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(center);
            if (0.0f < screen.z && screen.z < 1.0f) {
                char text[0x100];
                sprintf(text, "%s[%d] %s\0", sUnk8074B658[mParam->mType], mUnk4C, mParam->mName);
                atn::DrawHelper::instance_->DrawFont(screen.x, screen.y, 0.0f, 12.0f, 12.0f, text,
                                                     mPlaying ? 0xFFFFFFFF : 0xFF7F7F7F, true, 1, 0.0f, false);
            }
        }
    }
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

void EnvSeSphere::LoopExecute() {
    if (atn::SoundManager::instance_ == 0) {
        return;
    }
    atn::Vector3 listener;
    listener = atn::SoundManager::instance_->mListener.mPosition;
    atn::Vector3 diff = listener - mCenter;
    if (diff.GetSquareLength() > mRadius * mRadius) {
        if (!(fabsf(diff.GetSquareLength()) < FLT_EPSILON)) {
            diff.fn_800F7FF0();
        }
        diff *= mRadius;
        mParam->mPosition = mCenter + diff;
    } else {
        mParam->mPosition = listener;
    }
    if (mPlaying != 0) {
        EnvSeManager::instance_->UpdatePosition(mIndex);
    }
    UpdatePlaying();
}

void EnvSeSphere::Draw() {
    if (EnvSeManager::instance_->mDebugLevel < 1) {
        return;
    }
    atn::DrawHelper::instance_->DrawLineSphere(mCenter, mRadius, 0.0f,
                                               mPlaying ? 0xFF80FF80 : 0xFF407F40);
    atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(mCenter);
    if (0.0f < screen.z && screen.z < 1.0f) {
        char text[0x100];
        sprintf(text, "%s[%d] %s\0", sUnk8074B658[mParam->mType], mUnk4C, mParam->mName);
        atn::DrawHelper::instance_->DrawFont(screen.x, screen.y, 0.0f, 12.0f, 12.0f, text,
                                             mPlaying ? 0xFFFFFFFF : 0xFF7F7F7F, true, 1, 0.0f, false);
    }
}

EnvSeBox* EnvSeBox::SetTask(atn::Task* parent, int index) {
    return new (MEMORY_TAG_12, "", "", 0) EnvSeBox(parent, index);
}

EnvSeBox::~EnvSeBox() {}

void EnvSeBox::vfunc5(atn::Csv* csv) {
    atn::Vector3 pos;
    pos.x = atn::atof(csv->GetNextCell());
    pos.y = atn::atof(csv->GetNextCell());
    pos.z = atn::atof(csv->GetNextCell());
    float rotY = atn::atof(csv->GetNextCell());
    mBox.mHalfSize.x = atn::atof(csv->GetNextCell());
    mBox.mHalfSize.y = atn::atof(csv->GetNextCell());
    mBox.mHalfSize.z = atn::atof(csv->GetNextCell());
    pos.y += mBox.mHalfSize.y;
    mBox.mMatrix = atn::RotMatrixY(rotY);
    mBox.mMatrix.SetTranslation(pos);
    mUnkA0 = mBox.mHalfSize.fn_8000D3A4();
}

bool EnvSeBox::Query() {
    return IsChildTaskAllQueried();
}

void EnvSeBox::LoopExecute() {
    if (atn::SoundManager::instance_ == 0) {
        return;
    }
    atn::Vector3 listener;
    listener = atn::SoundManager::instance_->mListener.mPosition;
    atn::Vector3 diff = listener - mBox.mMatrix.GetTranslation();
    if (diff.GetSquareLength() < (mParam->mDistance + mUnkA0) * (mParam->mDistance + mUnkA0)) {
        atn::Sphere sphere;
        sphere.mCenter = listener;
        sphere.mRadius = 0.0f;
        if (atn::fn_80051CD8(sphere, mBox)) {
            mParam->mPosition = listener;
        } else {
            if (!(fabsf(diff.GetSquareLength()) < FLT_EPSILON)) {
                diff.fn_800F7FF0();
            }
            diff *= mUnkA0;
            atn::ColliSegment segment;
            segment.mStart = mBox.mMatrix.GetTranslation() + diff;
            segment.mEnd = mBox.mMatrix.GetTranslation();
            atn::ColliEntry entry;
            if (atn::fn_8005454C(&entry, segment, mBox)) {
                mParam->mPosition = entry.mPosition;
            } else {
                mParam->mPosition = mBox.mMatrix.GetTranslation();
            }
        }
    } else {
        mParam->mPosition = mBox.mMatrix.GetTranslation();
    }
    if (mPlaying != 0) {
        EnvSeManager::instance_->UpdatePosition(mIndex);
    }
    UpdatePlaying();
}

void EnvSeBox::Draw() {
    if (EnvSeManager::instance_->mDebugLevel < 1) {
        return;
    }
    atn::DrawHelper::instance_->fn_800629F0(lbl_807C7030, mBox.mHalfSize, 0.0f,
                                            mPlaying ? 0xFF80FFFF : 0xFF407F7F, &mBox.mMatrix);
    atn::Vector3 center = mBox.mMatrix.GetTranslation();
    atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(center);
    if (0.0f < screen.z && screen.z < 1.0f) {
        char text[0x100];
        sprintf(text, "%s[%d] %s\0", sUnk8074B658[mParam->mType], mUnk4C, mParam->mName);
        atn::DrawHelper::instance_->DrawFont(screen.x, screen.y, 0.0f, 12.0f, 12.0f, text,
                                             mPlaying ? 0xFFFFFFFF : 0xFF7F7F7F, true, 1, 0.0f, false);
    }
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

void EnvSeGlobal::Draw() {
    if (EnvSeManager::instance_->mDebugLevel < 1) {
        return;
    }
    atn::DrawHelper::instance_->DrawLineSphere(mParam->mPosition, 3.0f, 0.0f,
                                               mPlaying ? 0xFF8080FF : 0xFF40407F);
    atn::Vector3 screen = atn::RenderManager::instance_->GetScreenPosition(mParam->mPosition);
    if (0.0f < screen.z && screen.z < 1.0f) {
        char text[0x100];
        sprintf(text, "%s[%d] %s\0", sUnk8074B658[mParam->mType], mUnk4C, mParam->mName);
        atn::DrawHelper::instance_->DrawFont(screen.x, screen.y, 0.0f, 12.0f, 12.0f, text,
                                             mPlaying ? 0xFFFFFFFF : 0xFF7F7F7F, true, 1, 0.0f, false);
    }
}

void EnvSeArea::Load(atn::Csv* csv) {
    mId = atoi(csv->GetNextCell());
    csv->GetNextCell();
    mParam.Load(csv);
    atn::Vector3 pos;
    pos.x = atn::atof(csv->GetNextCell());
    pos.y = atn::atof(csv->GetNextCell());
    pos.z = atn::atof(csv->GetNextCell());
    float rotY = atn::atof(csv->GetNextCell());
    mBox.mHalfSize.x = atn::atof(csv->GetNextCell());
    mBox.mHalfSize.y = atn::atof(csv->GetNextCell());
    mBox.mHalfSize.z = atn::atof(csv->GetNextCell());
    pos.y += mBox.mHalfSize.y;
    mBox.mMatrix = atn::RotMatrixY(rotY);
    mBox.mMatrix.SetTranslation(pos);
    mReverbParamId = atoi(csv->GetNextCell());
    mUnkA0 = atn::atof(csv->GetNextCell());
}

void EnvSeArea::CreateMindows(atn::MindowsFolder* parent) {
    if (parent != 0) {
        char name[0x100];
        sprintf(name, "Area[%d] %s\0", mId, mParam.mName);
        atn::MindowsFolder* folder = mMindows.CreateFolder(parent, name);
        folder->AddVector3("Position", &mParam.mPosition, -9999.0f, 9999.0f, 1.0f, fn_8036324C,
                           (atn::MindowsListener*)this);
        folder->AddFloat("Volume", &mParam.mVolume, 0.0f, 2.0f, 0.1f, fn_8036324C,
                         (atn::MindowsListener*)this);
        folder->AddFloat("LPF", &mParam.mLpf, 0.0f, 1.0f, 0.1f, fn_8036324C,
                         (atn::MindowsListener*)this);
        folder->AddInt("ReverbParamId", &mReverbParamId, 0, 20, 1, fn_8036324C,
                       (atn::MindowsListener*)this);
    }
}

void EnvSeArea::fn_8036324C(atn::MindowsListener* listener, int** value) {
    if (EnvSeManager::instance_ != 0) {
        EnvSeArea* self = (EnvSeArea*)listener;
        if (self->mId == EnvSeManager::instance_->mAreaId) {
            EnvSeManager::instance_->SetMusic(self->mId, 0, 1);
        }
    }
}

bool EnvSeGlobal::vfunc6() {
    return true;
}
