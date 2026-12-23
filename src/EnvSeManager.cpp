#include "EnvSeManager.h"

#include "Config.h"
#include "EnvSeBase.h"
#include "EnvSeBox.h"
#include "EnvSeGlobal.h"
#include "EnvSeLine.h"
#include "EnvSePoint.h"
#include "EnvSeSphere.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "atn/AudioDevice.h"
#include "atn/ColliUtil.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/SoundManager.h"
#include "atn/Sphere.h"
#include "db/MapEnvSe.h"

#include <stdio.h>
#include <stdlib.h>

extern const atn::Vector3 lbl_807C7030;  // (0, 0, 0)

extern "C" {
void fn_800C3184(const char* group);  // loads the sound group of the loading screen
int fn_800C31E4();                    // is it loading
void fn_800C31EC();                   // releases it
int fn_805A38F4(const char* name, int, int);
}

EnvSeManager* EnvSeManager::SetTask(atn::Task* parent) {
    if (parent != 0 && instance_ == 0) {
        instance_ = new (MEMORY_TAG_12, "", "", 0) EnvSeManager(parent);
    }
    return instance_;
}

EnvSeManager::EnvSeManager(atn::Task* parent)
    : atn::Task(parent),
      mState(0),
      mUnk06C(0),
      mUnk070(0),
      mUnk074(0),
      mUnk078(0),
      mUnk07C(0),
      mUnk080(0),
      mAreaId(0),
      mUnk088(0),
      mUnk0B4(0),
      mUnk0B8(0),
      mUnk0BC(0),
      mUnk180(0),
      mUnk184(1.0f),
      mUnk188(1.0f),
      mUnk18C(0),
      mReduceVolume(0.35f),
      mUnk198(0),
      mUnk19C(0),
      mUnk1A0(0),
      mDebugLevel(0),
      mFolder(0) {
    mFolder = mMindows.CreateFolder("EnvSE");
    if (mFolder != 0) {
        mFolder->AddInt("DebugLevel", &mDebugLevel, 0, 99, 1, 0, 0);
        mFolder->AddFloat("ReduceVolume", &mReduceVolume, 0.0f, 2.0f, 0.1f, 0, 0);
    }
    for (unsigned int i = 0; i < 2; i++) {
        mPlayers[i].mUnk0C = 1;
    }
    SwapPlayers();
}

EnvSeManager::~EnvSeManager() {
    for (unsigned int i = 0; i < mSounds.size(); i++) {
        mSounds[i].mSound.Stop(0, 0);
    }
    for (unsigned int i = 0; i < 2; i++) {
        mPlayers[i].Stop(0);
    }
    mSounds.Destroy();
    mAreas.Destroy();
    instance_ = 0;
}

bool EnvSeManager::Query() {
    int ready = IsChildTaskAllQueried();
    return ready != 0;
}

void EnvSeManager::LoopExecute() {
    if (mUnk19C != 0 && !mUnk194.fn_800CB58C()) {
        mUnk194.Release();
        fn_800C31EC();
        mUnk19C = 0;
    }
    fn_8035EA2C();
    fn_8035ECCC();
}

void EnvSeManager::Draw() {
    if (mDebugLevel > 0) {
        for (unsigned int i = 0; i < mAreas.size(); i++) {
            EnvSeArea& area = mAreas[i];
            int current = mAreaId == area.mId;
            atn::DrawHelper::instance_->fn_800629F0(lbl_807C7030, area.mBox.mHalfSize, 0.0f,
                                                    current ? 0xFFFF80FF : 0xFF7F407F, &area.mBox.mMatrix);
            atn::Vector3 screen =
                atn::RenderManager::instance_->GetScreenPosition(area.mBox.mMatrix.GetTranslation());
            if (0.0f < screen.z && screen.z < 1.0f) {
                char text[0x100];
                sprintf(text, "Area[%d] %s\0", area.mId, area.mParam.mName);
                atn::DrawHelper::instance_->DrawFont(screen.x, screen.y, 0.0f, 12.0f, 12.0f, text,
                                                     current ? 0xFFFFFFFF : 0xFF7F7F7F, true, 1, 0.0f, false);
            }
        }
    }
}

bool EnvSeManager::IsLoading() {
    if (mState == 2) {
        if (mFile.IsLoading()) {
            return true;
        }
        fn_8035F3D4();
        mFile.Release();
        mState = 3;
        return true;
    }
    if (mState == 3) {
        if (!IsChildTaskAllQueried()) {
            return true;
        }
        mState = 4;
        return false;
    }
    return false;
}

void EnvSeManager::Start() {
    if (mUnk074 <= 0) {
        mState = 5;
        for (unsigned int i = 0; i < mSounds.size(); i++) {
            if (mSounds[i].mTask != 0) {
                mSounds[i].mTask->SetTaskPause(0);
            }
        }
        mUnk06C = 1;
    }
}

void EnvSeManager::fn_8035E858() {
    mState = 1;
    for (unsigned int i = 0; i < mSounds.size(); i++) {
        Stop(i, 60);
    }
    mUnk06C = 0;
    SetAreaId(-1);
    if (Config::instance_->mUnk158 == 0) {
        mUnk0B4->Stop(60);
        mUnk0B4->mUnk08.Release();
        int reverbParamId = mCurrent.mReverbParamId;
        mCurrent = EnvSeMusic();
        mCurrent.mReverbParamId = reverbParamId;
    }
    if (mUnk180 == 1 || mUnk180 == 2) {
        if (mUnk0B8 != 0) {
            mUnk0B8->Stop(0);
            mUnk0B8->mUnk08.Release();
        }
        mUnk180 = 0;
    }
}

void EnvSeManager::fn_8035EA2C() {
    if (mUnk074 > 0) {
        mUnk074--;
        Start();
    }
    if (mUnk06C == 1 && (IsMusicIdle() || mUnk180 == 2) && mUnk07C == 0) {
        EnvSeArea* nearest = 0;
        float nearestDistance = 1.0e16f;
        for (unsigned int i = 0; i < mAreas.size(); i++) {
            EnvSeArea& area = mAreas[i];
            if (area.mParam.mUseFlag != 0 && GameTask::instance_ != 0) {
                int value;
                if (area.mParam.mFlagIsGlobal == 1) {
                    value = GameTask::instance_->GetGlobalFlag(area.mParam.mFlagIndex);
                } else {
                    value = GameTask::instance_->GetLocalFlag(area.mParam.mFlagIndex);
                }
                if (value == area.mParam.mFlagValue) {
                    area.mActive = 1;
                } else {
                    area.mActive = 0;
                }
            } else {
                area.mActive = 1;
            }
            if (area.mActive != 0 && atn::SoundManager::instance_ != 0) {
                atn::Vector3 position = atn::SoundManager::instance_->mListener.mPosition;
                atn::Vector3 offset = position - area.mBox.mMatrix.GetTranslation();
                float distance = offset.GetSquareLength();
                if (nearestDistance > distance) {
                    atn::Sphere sphere(position, 2.5f);
                    if (atn::fn_80051CD8(sphere, area.mBox)) {
                        nearestDistance = distance;
                        nearest = &area;
                    }
                }
            }
        }
        if (nearest != 0) {
            if (mAreaId != nearest->mId || (mUnk0B4->mUnk08.GetCore() == 0 && mUnk0B8->mUnk08.GetCore() == 0)) {
                SetMusic(nearest->mId, 60, 1);
            }
        } else if (mAreaId != 0) {
            SetMusic(0, 60, 1);
        }
    }
}

void EnvSeManager::fn_8035ECCC() {
    if (mUnk180 == 1) {
        if (mCurrent.mSoundId != mNext.mSoundId) {
            if (mNext.mSoundId > 0 && mNext.mCrossFade != 0 && mUnk07C == 0) {
                if (fn_805A38F4(mNext.mName, 2, 1) != 0) {
                    mUnk180 = 2;
                    atn::SoundManager::instance_->mUnk34D0 = 2;
                    mUnk0B8->Load(mNext.mName, 0);
                    atn::SoundManager::instance_->mUnk34D0 = 0;
                }
            } else {
                mUnk180 = 3;
                mUnk0B4->Stop(mNext.mFrame);
            }
        } else {
            mUnk180 = 6;
            mUnk0B4->SetVolume(mNext.mVolume, mNext.mFrame);
            mUnk0B4->SetLpf(mNext.mLpf, mNext.mFrame);
            fn_803601E4(mNext.mReverbParamId, mNext.mUnk34);
            mPrevious = mCurrent;
            mCurrent = mNext;
        }
    } else if (mUnk180 == 2) {
        if (!mUnk0B8->fn_8004B0E4()) {
            if (mNext.mCrossFade != 0) {
                mUnk180 = 5;
                mUnk0B4->Stop(mNext.mFrame);
            } else {
                mUnk180 = 4;
            }
            mUnk0B8->Start(mNext.mVolume, mNext.mFrame);
            mUnk0B8->SetLpf(mNext.mLpf, 0);
            fn_803601E4(mNext.mReverbParamId, mNext.mUnk34);
            mPrevious = mCurrent;
            mCurrent = mNext;
            SwapPlayers();
        }
    } else if (mUnk180 == 3) {
        if (mUnk0B4->mUnk08.GetCore() == 0 || !mUnk0B4->mUnk08.fn_800CB538()) {
            mUnk0B4->mUnk08.Release();
            if (mNext.mSoundId > 0 && mUnk07C == 0) {
                if (fn_805A38F4(mNext.mName, 2, 0) != 0) {
                    mUnk180 = 2;
                    atn::SoundManager::instance_->mUnk34D0 = 2;
                    mUnk0B8->Load(mNext.mName, 0);
                    atn::SoundManager::instance_->mUnk34D0 = 0;
                }
            } else {
                mUnk180 = 6;
                fn_803601E4(mNext.mReverbParamId, mNext.mUnk34);
                mPrevious = mCurrent;
                mCurrent = mNext;
                SwapPlayers();
            }
        }
    } else if (mUnk180 == 4) {
        if (!mUnk0B4->mUnk08.fn_800CB538()) {
            mUnk180 = 6;
        }
    } else if (mUnk180 == 5) {
        if (!mUnk0B4->mUnk08.fn_800CB538() && !mUnk0B8->mUnk08.fn_800CB538()) {
            mUnk0B8->mUnk08.Release();
            mUnk180 = 6;
        }
    } else if (mUnk180 == 6) {
        mUnk180 = 0;
    }
}

inline void EnvSeManager::DeleteSounds() {
    for (unsigned int i = 0; i < mSounds.size(); i++) {
        EnvSeBase* task = mSounds[i].mTask;
        if (task != 0) {
            task->DeleteTask();
        }
    }
}

void EnvSeManager::LoadRequest(const char* name) {
    DeleteSounds();
    mState = 2;
    mFile.VFunc01(name);
}

void EnvSeManager::fn_8035F3D4() {
    atn::Csv csv(mFile.GetBuffer(), mFile.GetSize());
    int soundCount = 0;
    int areaCount = 0;
    do {
        std::string name(csv.GetNextCell());
        if (name == "begin") {
            name = csv.GetNextCell();
            if (name == "EnvSePoint") {
                soundCount += atoi(csv.GetNextCell());
            } else if (name == "EnvSeLine") {
                soundCount += atoi(csv.GetNextCell());
            } else if (name == "EnvSeSphere") {
                soundCount += atoi(csv.GetNextCell());
            } else if (name == "EnvSeBox") {
                soundCount += atoi(csv.GetNextCell());
            } else if (name == "EnvSeGlobal") {
                soundCount += atoi(csv.GetNextCell());
            } else if (name == "EnvSeArea") {
                areaCount += atoi(csv.GetNextCell());
            }
        }
    } while (csv.NextLine());
    mSounds.Create(soundCount);
    mAreas.Create(areaCount);

    int index = 0;
    int area = 0;
    csv.SetData(mFile.GetBuffer(), mFile.GetSize());
    do {
        std::string name(csv.GetNextCell());
        if (name == "begin") {
            name = csv.GetNextCell();
            if (name == "Header") {
                while (csv.NextLine()) {
                    name = csv.GetNextCell();
                    if (name == "end") {
                        break;
                    }
                    if (name == "Version") {
                        atoi(csv.GetNextCell());
                    }
                }
            }
            if (name == "EnvSePoint") {
                while (csv.NextLine()) {
                    name = csv.GetNextCell();
                    if (name == "end") {
                        break;
                    }
                    if (name[0] != ';') {
                        EnvSe& slot = mSounds[index];
                        slot.mTask = EnvSePoint::SetTask(this, index);
                        if (slot.mTask != 0) {
                            slot.mTask->Load(&csv);
                            slot.mTask->SetTaskPause(1);
                        }
                        index++;
                    }
                }
            } else if (name == "EnvSeLine") {
                while (csv.NextLine()) {
                    name = csv.GetNextCell();
                    if (name == "end") {
                        break;
                    }
                    if (name[0] != ';') {
                        EnvSe& slot = mSounds[index];
                        slot.mTask = EnvSeLine::SetTask(this, index);
                        if (slot.mTask != 0) {
                            slot.mTask->Load(&csv);
                            slot.mTask->SetTaskPause(1);
                        }
                        index++;
                    }
                }
            } else if (name == "EnvSeSphere") {
                while (csv.NextLine()) {
                    name = csv.GetNextCell();
                    if (name == "end") {
                        break;
                    }
                    if (name[0] != ';') {
                        EnvSe& slot = mSounds[index];
                        slot.mTask = EnvSeSphere::SetTask(this, index);
                        if (slot.mTask != 0) {
                            slot.mTask->Load(&csv);
                            slot.mTask->SetTaskPause(1);
                        }
                        index++;
                    }
                }
            } else if (name == "EnvSeBox") {
                while (csv.NextLine()) {
                    name = csv.GetNextCell();
                    if (name == "end") {
                        break;
                    }
                    if (name[0] != ';') {
                        EnvSe& slot = mSounds[index];
                        slot.mTask = EnvSeBox::SetTask(this, index);
                        if (slot.mTask != 0) {
                            slot.mTask->Load(&csv);
                            slot.mTask->SetTaskPause(1);
                        }
                        index++;
                    }
                }
            } else if (name == "EnvSeGlobal") {
                while (csv.NextLine()) {
                    name = csv.GetNextCell();
                    if (name == "end") {
                        break;
                    }
                    if (name[0] != ';') {
                        EnvSe& slot = mSounds[index];
                        slot.mTask = EnvSeGlobal::SetTask(this, index);
                        if (slot.mTask != 0) {
                            slot.mTask->Load(&csv);
                            slot.mTask->SetTaskPause(1);
                        }
                        index++;
                    }
                }
            } else if (name == "EnvSeArea") {
                while (csv.NextLine()) {
                    name = csv.GetNextCell();
                    if (name == "end") {
                        break;
                    }
                    if (name[0] != ';') {
                        EnvSeArea& entry = mAreas[area++];
                        entry.Load(&csv);
                        if (Config::GetInstance()->GetUnk07C() != 0) {
                            entry.CreateMindows(mFolder);
                        }
                        if (atn::AudioDevice::GetInstance() != 0) {
                            entry.mSoundId = atn::AudioDevice::GetInstance()->fn_80049B74(entry.mParam.mName);
                        } else {
                            entry.mSoundId = 0;
                        }
                    }
                }
            } else if (name == "EnvSeConnection") {
                int count = atoi(csv.GetNextCell());
                int line = 0;
                mLines.Create(count);
                while (csv.NextLine()) {
                    name = csv.GetNextCell();
                    if (name == "end") {
                        break;
                    }
                    if (name[0] != ';') {
                        mLines[line].mStart = atoi(csv.GetCell());
                        mLines[line].mEnd = atoi(csv.GetNextCell());
                        line++;
                    }
                }
            }
        }
    } while (csv.NextLine());

    for (unsigned int i = 0; i < mLines.size(); i++) {
        EnvSeConnection& line = mLines[i];
        EnvSePoint* start = FindPoint(line.mStart);
        EnvSePoint* end = FindPoint(line.mEnd);
        if (start != 0) {
            start->SetIsLinePoint(1);
        }
        if (end != 0) {
            end->SetIsLinePoint(1);
        }
    }
}

EnvSePoint* EnvSeManager::FindPoint(int number) {
    int point = 0;
    for (unsigned int i = 0; i < mSounds.size(); i++) {
        EnvSe& slot = mSounds[i];
        if (slot.mParam.mType == EnvSeParam::ENV_SE_TYPE_POINT) {
            if (point == number) {
                return static_cast<EnvSePoint*>(slot.mTask);
            }
            point++;
        }
    }
    return 0;
}

void EnvSeManager::SetMusic(int areaId, int frame, int crossFade) {
    EnvSeArea* area = FindArea(areaId);
    mNext = EnvSeMusic();
    if (area != 0) {
        sprintf(mNext.mName, "%s\0", area->mParam.mName);
        mNext.mSoundId = area->mSoundId;
        if (mUnk07C != 0 || (mUnk080 != 0 && atn::AudioDevice::GetInstance() != 0 &&
                             atn::AudioDevice::GetInstance()->fn_80049B2C(area->mSoundId))) {
            mNext.mSoundId = 0;
        }
        mNext.mVolume = area->mParam.mVolume;
        mNext.mLpf = area->mParam.mLpf;
        mNext.mReverbParamId = area->mReverbParamId;
        mNext.mUnk34 = area->mUnkA0;
    }
    mNext.mFrame = frame;
    mNext.mCrossFade = crossFade;
    if (areaId != GetAreaId() || mCurrent.mSoundId != mNext.mSoundId) {
        SetAreaId(areaId);
        if (mUnk180 == 2 || mUnk0B8->fn_8004B0E4()) {
            mUnk0B8->Stop(0);
            mUnk0B8->mUnk08.Release();
        } else if (mUnk180 == 5) {
            mUnk0B8->Stop(frame);
            mUnk0B8->mUnk08.Release();
        }
        mUnk180 = 1;
    }
}

void EnvSeManager::fn_803601E4(int reverbParamId, float) {
    if (mCurrent.mReverbParamId != reverbParamId) {
        atn::AudioDevice::GetInstance()->fn_8004A1D4(reverbParamId);
        mCurrent.mReverbParamId = reverbParamId;
    }
}

inline int EnvSeManager::CanPlay(EnvSe& slot) {
    if (atn::AudioDevice::GetInstance() == 0 || atn::SoundManager::instance_ == 0) {
        return 0;
    }
    if (!atn::AudioDevice::GetInstance()->fn_80049B2C(slot.mParam.mSoundId)) {
        return 1;
    }
    if (slot.mParam.mUnk40 == 1) {
        return fn_805A38F4(slot.mParam.mName, 8, 0);
    }
    if (mUnk0B4->mUnk08.GetCore() == 0 && mUnk0B8->mUnk08.GetCore() == 0) {
        return fn_805A38F4(slot.mParam.mName, 2, 0);
    }
    return 0;
}

int EnvSeManager::Play(int index) {
    EnvSe& slot = mSounds[index];
    EnvSeBase* task = slot.mTask;
    atn::SoundHandle& sound = slot.mSound;
    if (CanPlay(slot) == 0) {
        return 0;
    }
    if (slot.mParam.mUnk40 != 1) {
        atn::SoundManager::instance_->mUnk34D0 = 2;
        if (slot.mParam.mType != EnvSeParam::ENV_SE_TYPE_GLOBAL) {
            sound = atn::SE::Play(slot.mParam.mName, slot.mParam.mPosition, slot.mParam.mVolume, 0, -1);
        } else {
            sound = atn::SE::Play(slot.mParam.mName, slot.mParam.mVolume, 0, -1);
        }
        sound.FadeIn(60);
        atn::SoundManager::instance_->mUnk34D0 = 0;
    } else if (fn_805A38F4(slot.mParam.mName, 8, 0) != 0) {
        if (slot.mParam.mType != EnvSeParam::ENV_SE_TYPE_GLOBAL) {
            GameVoice* voice = GameVoice::instance_;
            sound = voice->fn_803E907C(slot.mParam.mName, slot.mParam.mPosition, rand() % 5 * 3000, 0,
                                       slot.mParam.mVolume);
        } else {
            GameVoice* voice = GameVoice::instance_;
            sound = voice->fn_803E9608(slot.mParam.mName, rand() % 5 * 3000, 0, slot.mParam.mVolume);
        }
    }
    sound.fn_800CB69C(slot.mParam.mLpf, 0);
    sound.fn_800CB6B0(slot.mParam.mDistance, 1);
    if (task != 0) {
        task->SetPlaying(sound.GetCore() != 0);
    }
    return sound.GetCore() != 0;
}

void EnvSeManager::Stop(int index, int fadeFrames) {
    EnvSe& slot = mSounds[index];
    EnvSeBase* task = slot.mTask;
    slot.mSound.Stop(fadeFrames, 0);
    if (task != 0) {
        task->SetPlaying(0);
    }
}

void EnvSeManager::UpdatePosition(int index) {
    EnvSe& slot = mSounds[index];
    slot.mSound.SetPosition(slot.mParam.mPosition);
}

void EnvSeManager::UpdateSound(int index) {
    EnvSe& slot = mSounds[index];
    atn::SoundHandle& sound = slot.mSound;
    sound.SetPosition(slot.mParam.mPosition);
    sound.fn_800CB6B0(slot.mParam.mDistance, 1);
    sound.SetVolume(slot.mParam.mVolume, 0);
    sound.fn_800CB69C(slot.mParam.mLpf, 0);
}

void EnvSeManager::fn_803605EC(float volume, int frame) {
    const atn::SoundParam* param = atn::SoundManager::instance_->fn_800CFDC8(2);
    mUnk188 = param != 0 ? param->mVolume : 0.0f;
    if (GameTask::instance_ != 0 && GameTask::instance_->GetCurrentMap() != 0) {
        MapTask* map = GameTask::instance_->GetCurrentMap();
        if (map->mType == 2 && map->mId == 0x28 && 9 <= map->mSubId && map->mSubId <= 12) {
            volume = 1.0f;
        }
    }
    mUnk184 = volume;
    if (frame < 60) {
        frame = 60;
    }
    atn::SoundManager::instance_->fn_800D03AC(2, mUnk184, frame);
}

void EnvSeManager::fn_803606CC(int clear, unsigned int bits, int frame) {
    if (clear != 0) {
        mUnk078 &= ~bits;
    } else {
        mUnk078 |= bits;
    }
    if (clear == 0 && mUnk078 != 0) {
        for (unsigned int i = 0; i < mSounds.size(); i++) {
            Stop(i, frame);
        }
    }
}

void EnvSeManager::fn_80360780(int clear, unsigned int bits, int frame) {
    if (clear != 0) {
        mUnk07C &= ~bits;
    } else {
        mUnk07C |= bits;
    }
    if (clear != 0) {
        if (mUnk07C == 0) {
            fn_8035EA2C();
        }
    } else if (mUnk07C != 0) {
        mUnk0B4->Stop(frame);
        mUnk0B4->mUnk08.Release();
        mCurrent.mSoundId = 0;
        mUnk0B8->Stop(frame);
        mUnk0B8->mUnk08.Release();
        mNext.mSoundId = 0;
    }
}

void EnvSeManager::fn_80360848(int clear, unsigned int bits, int frame) {
    if (clear != 0) {
        mUnk080 &= ~bits;
    } else {
        mUnk080 |= bits;
    }
    if (clear != 0) {
        if (mUnk080 == 0) {
            fn_8035EA2C();
        }
    } else if (mUnk080 != 0) {
        SetMusic(mAreaId, frame, 1);
    }
}

void EnvSeManager::fn_803608A4() {}

void EnvSeManager::fn_803608A8() {
    if (GameTask::instance_ != 0) {
        unsigned int number = 0;
        if (mUnk0B4 != 0 && mUnk0B4->mUnk08.GetCore() != 0) {
            number = mUnk0B4->mUnk08.fn_800CB6F8();
        }
        if (number == 0) {
            for (unsigned int i = 0; i < mSounds.size(); i++) {
                EnvSe& slot = mSounds[i];
                if (slot.mParam.mType == EnvSeParam::ENV_SE_TYPE_GLOBAL && slot.mSound.GetCore() != 0 &&
                    slot.mTask != 0 && slot.mTask->IsPlaying()) {
                    number = slot.mSound.fn_800CB6F8();
                    break;
                }
            }
        }
        GameTask::instance_->SetGlobalFlag(0x393, number, 0);
    }
}

void EnvSeManager::fn_8036097C(int mapType, int mapId, int mapSubId, int pointId, GameSaveData* data) {
    if (GameTask::instance_ != 0) {
        if (mapType == 4) {
            mapType = 3;
        }
        mUnk1A0 = 0;
        if (data != 0) {
            mUnk1A0 = fn_80214F38(GameTask::instance_->GetGlobalFlag(0x393));
        } else {
            mUnk1A0 = fn_80214ED4(mapType, mapId, mapSubId, pointId);
        }
        if (mUnk1A0 != 0) {
            char group[0x100];
            if (fn_80215018(mUnk1A0, group) != 0) {
                fn_800C3184(group);
            }
        }
        mUnk198 = 0;
        mUnk19C = 0;
    }
}

int EnvSeManager::fn_80360A2C() {
    if (mUnk198 != 0) {
        return 0;
    }
    if (fn_800C31E4() == 0) {
        char name[0x100];
        if (mUnk1A0 != 0 && fn_80215084(mUnk1A0, name) != 0) {
            atn::SoundManager::instance_->mUnk34D0 = 2;
            mUnk194 = atn::SE::Play(name, 1.0f, 0, -1);
            atn::SoundManager::instance_->mUnk34D0 = 0;
            mUnk194.FadeIn(60);
        }
        mUnk198 = 1;
        mUnk19C = 0;
        return 0;
    }
    return 1;
}

void EnvSeManager::fn_80360B00() {
    mUnk194.Stop(60, 1);
    mUnk19C = 1;
}
