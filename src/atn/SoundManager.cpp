#include "atn/SoundManager.h"

#include <stdio.h>
#include <string.h>

#include <boost/bind.hpp>

#include "atn/AudioDevice.h"
#include "atn/DrawHelper.h"
#include "atn/MemoryManager.h"
#include "atn/Mindows.h"
#include "atn/MindowsFolder.h"
#include "atn/RenderManager.h"

namespace atn {

SoundManager* SoundManager::instance_;

// Passed to boost::bind. The type information of the functors has the parameter types; the names are descriptive.
static void SetPauseSound(SoundCore& core, int pause, unsigned int flags, int fadeFrames) {
    core.fn_800CA1D4(pause, flags, fadeFrames);
}

static void StopSound(SoundCore& core, int fadeFrames, int keep) {
    if (keep != 0 && core.mRefCount > 0) {
        return;
    }
    core.Stop(fadeFrames);
}

static void StopStreamSound(SoundCore& core, int fadeFrames) {
    if ((core.mFlags & 8) == 8) {
        core.Stop(fadeFrames);
    }
}

static void UpdateVolume(SoundCore& core, int fadeFrames) {
    core.fn_800CA144(fadeFrames);
}

static void UpdatePitch(SoundCore& core, int fadeFrames) {
    core.fn_800CA514(fadeFrames);
}

static void UpdateLpf(SoundCore& core, int fadeFrames) {
    core.fn_800CA6C4(fadeFrames);
}

static void UpdateFxSend(SoundCore& core) {
    core.fn_800CA3D4();
}

inline void SoundManager::StopCore(const SoundCore* core) {
    for (int i = 0; i < SOUND_MAX; i++) {
        if (core == &mSounds[i]) {
            mSounds[i].mHandle.Stop(0);
            break;
        }
    }
}

void SoundManager::OnChangePlayerParam(MindowsListener* listener, int** value) {
    const SoundParam* param = (const SoundParam*)listener;
    if (GetInstance() != 0) {
        GetInstance()->SetPlayerMute(param->mId, param->mMute);
        GetInstance()->fn_800D0240(param->mId, param->mVolume, 0);
        GetInstance()->SetPlayerPitch(param->mId, param->mPitch);
        GetInstance()->SetPlayerLpf(param->mId, param->mLpf);
        GetInstance()->fn_800D0684(param->mId, param->mFxSend);
    }
}

void SoundManager::OnChangeCategoryParam(MindowsListener* listener, int** value) {
    const SoundParam* param = (const SoundParam*)listener;
    if (GetInstance() != 0) {
        GetInstance()->SetCategoryMute(param->mId, param->mMute);
        GetInstance()->fn_800D03AC(param->mId, param->mVolume, 0);
        GetInstance()->SetCategoryPitch(param->mId, param->mPitch);
        GetInstance()->SetCategoryLpf(param->mId, param->mLpf);
        GetInstance()->SetCategoryFxSend(param->mId, param->mFxSend);
    }
}

void SoundManager::OnChangeScopeParam(MindowsListener* listener, int** value) {
    const SoundParam* param = (const SoundParam*)listener;
    if (GetInstance() != 0) {
        GetInstance()->SetScopeMute(param->mId, param->mMute);
        GetInstance()->fn_800D0518(param->mId, param->mVolume, 0);
        GetInstance()->SetScopePitch(param->mId, param->mPitch);
        GetInstance()->SetScopeLpf(param->mId, param->mLpf);
        GetInstance()->SetScopeFxSend(param->mId, param->mFxSend);
    }
}

void SoundManager::Create() {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_10, "", "", 0) SoundManager();
    }
}

SoundManager::SoundManager()
    : mUnk2A0C(0),
      mUnk2A10(0),
      mUnk2A14(1.0f),
      mUnk3498(1),
      mUnk349C(1),
      mUnk34A0(1),
      mUnk34A4(20.0f),
      mUnk34A8(80.0f),
      mUnk34AC(160.0f),
      mUnk34B0(1),
      mUnk34B4(0),
      mUnk34B8(1),
      mUnk34BC(0),
      mUnk34C0(1),
      mUnk34C4(0.05f),
      mUnk34C8(1),
      mUnk34CC(0.4f),
      mUnk34D0(0),
      mUnk34D8(0),
      mUnk34DC(0) {
    mUnk2A10 = AudioDevice::GetInstance()->fn_800499D0();
    mUnk2A14 = AudioDevice::GetInstance()->fn_80049A28();
    SetPlayerParam(SoundParam(0));
    SetPlayerParam(SoundParam(1));
    SetPlayerParam(SoundParam(2));
    fn_800CFDF0(SoundParam(0));
    fn_800CFFB8(SoundParam(0));
    fn_800D1430();
}

SoundManager::~SoundManager() {
    StopAll(0, 0);
}

void SoundManager::fn_800CDF84() {
    StopAll(0, 0);
    AudioDevice::GetInstance()->mUnk408 = mUnk34B0;
    AudioDevice::GetInstance()->fn_80047C74();
    for (int i = 0; i < PLAYER_MAX; i++) {
        mPlayerParamSave[i] = mPlayerParam[i];
    }
    for (int i = 0; i < CATEGORY_MAX; i++) {
        mCategoryParamSave[i] = mCategoryParam[i];
    }
    for (int i = 0; i < SCOPE_MAX; i++) {
        mScopeParamSave[i] = mScopeParam[i];
    }
}

void SoundManager::fn_800CE368() {
    StopAll(0, 0);
    AudioDevice::GetInstance()->fn_80047D20();
    for (int i = 0; i < PLAYER_MAX; i++) {
        mPlayerParam[i].mId = mPlayerParamSave[i].mId;
        mPlayerParam[i].mVolume = mPlayerParamSave[i].mVolume;
        mPlayerParam[i].mPitch = mPlayerParamSave[i].mPitch;
        mPlayerParam[i].mLpf = mPlayerParamSave[i].mLpf;
        mPlayerParam[i].mFxSend = mPlayerParamSave[i].mFxSend;
    }
    for (int i = 0; i < CATEGORY_MAX; i++) {
        mCategoryParam[i].mId = mCategoryParamSave[i].mId;
        mCategoryParam[i].mVolume = mCategoryParamSave[i].mVolume;
        mCategoryParam[i].mPitch = mCategoryParamSave[i].mPitch;
        mCategoryParam[i].mLpf = mCategoryParamSave[i].mLpf;
        mCategoryParam[i].mFxSend = mCategoryParamSave[i].mFxSend;
    }
    for (int i = 0; i < SCOPE_MAX; i++) {
        mScopeParam[i].mId = mScopeParamSave[i].mId;
        mScopeParam[i].mVolume = mScopeParamSave[i].mVolume;
        mScopeParam[i].mPitch = mScopeParamSave[i].mPitch;
        mScopeParam[i].mLpf = mScopeParamSave[i].mLpf;
        mScopeParam[i].mFxSend = mScopeParamSave[i].mFxSend;
    }
}

void SoundManager::fn_800CE6E0() {
    AudioDevice::GetInstance()->fn_800499F4((nw4r::snd::OutputMode)mUnk2A10);
    AudioDevice::GetInstance()->fn_80049AAC(mUnk2A14);
    AudioDevice::GetInstance()->fn_8004A388(mUnk34BC);
    mListener.mListener.SetMaxVolumeDistance(mUnk34A4);
    mListener.mListener.SetUnitDistance(mUnk34A8);
    mListener.mListener.SetInteriorSize(mUnk34AC);

    for (int i = 0; i < SOUND_MAX; i++) {
        SoundCore& core = mSounds[i];
        core.fn_800C82FC();
        if (!core.fn_800C8278() && core.mRefCount <= 0 && core.mUnkE8 == 0 && core.fn_800CA844() < mUnk34C4) {
            core.mHandle.Stop(0);
        }
    }

    SoundLog* log = mUnk34E0.begin();
    while (log != mUnk34E0.end()) {
        log->mFrame++;
        log->mVolume = log->mCore->fn_800CA844();
        if (log->mFrame >= 120) {
            mUnk34E0.erase(log);
        } else if (log->mCore != 0 && (log->mCore->fn_800C8278() || log->mSoundId != log->mCore->mSoundId)) {
            mUnk34E0.erase(log);
        } else {
            ++log;
        }
    }

    if (mUnk34DC > 0 && mUnk34DC != 7) {
        AudioDevice::GetInstance()->fn_8004A660();
    }
}

// Bar with the fill level of the play buffer and the position in the sound. The name is descriptive.
static void DrawPlayBuffer(SoundCore* core, float x, float y, float z, float width, float height) {
    char text[256];
    if (core->fn_800C8278() || !core->mHandle.IsAttachedSound()) {
        return;
    }
    unsigned int color = 0x66FF8800;
    if (core->mUnkA8 != 0) {
        switch (core->mUnkA8->mId) {
        case 0:
            color = 0x66FF8800;
            break;
        case 1:
            color = 0x660088FF;
            break;
        case 2:
            color = 0x668800FF;
            break;
        default:
            color = 0x668800FF;
            break;
        }
    }
    DrawHelper::GetInstance()->DrawD2Rect(x, y, z, width, height, 0x66888888);
    DrawHelper::GetInstance()->DrawD2Rect(x, y, z, width * core->fn_800CACEC(), height, color);
    sprintf(text, "%.2f%%", 100.0f * core->fn_800CACEC());
    DrawHelper::GetInstance()->DrawFont(x + 2.0f + 1.0f, y + 1.0f, z, height, height, text, 0xCC000000, true, 0, 0.0f, false);
    DrawHelper::GetInstance()->DrawFont(x + 2.0f, y, z, height, height, text, 0xCCFFFFFF, true, 0, 0.0f, false);
    if (core->fn_800CA028()) {
        DrawHelper::GetInstance()->DrawFont(x + width + 5.0f + 1.0f, y + 1.0f, z, height, height, "Loading...", 0xCC000000,
                                        true, 0, 0.0f, false);
        DrawHelper::GetInstance()->DrawFont(x + width + 5.0f, y, z, height, height, "Loading...", 0xCCFFFFFF, true, 0, 0.0f,
                                        false);
    } else {
        sprintf(text, "%6d / %6d\0", core->GetPlayBufferPositionMsec(), core->GetPlayBufferEndPositionMsec());
        DrawHelper::GetInstance()->DrawFont(x + width + 5.0f + 1.0f, y + 1.0f, z, height, height, text, 0xCC000000, true, 0,
                                        0.0f, false);
        DrawHelper::GetInstance()->DrawFont(x + width + 5.0f, y, z, height, height, text, 0xCCFFFFFF, true, 0, 0.0f, false);
    }
}

void SoundManager::fn_800CECF0() {
    if (DrawHelper::instance_ == 0) {
        return;
    }
    float x = 10.0f;
    float y = 20.0f;
    float z = -1000.0f;
    float size = 13.0f;
    char text[256];
    if (mUnk34DC == 1) {
        x = 10.0f;
        y = 20.0f;
        for (SoundLog* log = mUnk34E0.begin(); log != mUnk34E0.end(); ++log) {
            DrawHelper::GetInstance()->DrawFont(x, y, z, size, size, log->mText.c_str(), 0xFFFFFFFF, true, 1, 0.0f,
                                            false);
            y += size;
        }
    }
    if (mUnk34DC == 2 || mUnk34DC == 3) {
        x = 10.0f;
        y = 20.0f;
        for (int i = 0; i < SOUND_MAX; i++) {
            SoundCore& core = mSounds[i];
            if (core.fn_800C8278()) {
                continue;
            }
            if ((core.mFlags & 2) == 2) {
                Vector3 position = core.mActor.GetPosition();
                sprintf(text, "[%s] Pos(%.2f, %.2f, %.2f) Vol:%.2f Pan:%.2f SPan:%.2f", core.fn_800CA834(), position.x,
                        position.y, position.z, core.fn_800CA844(), core.fn_800CA8B0(), core.fn_800CA8E0());
            } else {
                sprintf(text, "[%s] Vol:%.2f", core.fn_800CA834(), core.fn_800CA844());
            }
            DrawHelper::GetInstance()->DrawFont(x, y, z, size, size, text, 0xFFFFFFFF, true, 1, 0.0f, false);
            y += size;
        }
    }
    if (mUnk34DC == 3) {
        float fontSize = 12.0f;
        for (int i = 0; i < SOUND_MAX; i++) {
            SoundCore& core = mSounds[i];
            if (core.fn_800C8278() || (core.mFlags & 2) != 2) {
                continue;
            }
            Vector3 screen = RenderManager::GetInstance()->GetScreenPosition(core.mActor.GetPosition());
            if (screen.z < 0.0f || 1.0f < screen.z) {
                continue;
            }
            unsigned int color = 0xFF00FFFF;
            if (core.mHandle.GetRemainingFadeFrames() > 0) {
                color = 0xFFFFFF00;
            }
            if (!core.mHandle.IsAttachedSound() && core.mRefCount > 0) {
                color = 0xFFFF0000;
            }
            DrawHelper::GetInstance()->DrawLineSphere(core.mActor.GetPosition(), 2.0f, 0.0f, color);
            DrawHelper::GetInstance()->DrawFont(screen.x, screen.y, 0.0f, fontSize, fontSize, core.fn_800CA834(), 0xFFFFFFFF, true,
                                            1, 0.0f, false);
        }
    }
    if (mUnk34DC == 4 || mUnk34DC == 8) {
        x = 10.0f;
        y = 20.0f;
        float offset = 330.0f;
        float width = 60.0f;
        for (int i = 0; i < SOUND_MAX; i++) {
            SoundCore& core = mSounds[i];
            unsigned int color;
            if (core.fn_800C8278()) {
                sprintf(text, "%02d: None\0", i);
                color = 0xCC7F7F7F;
            } else {
                int scope = core.mUnkB0 != 0 ? core.mUnkB0->mId : -1;
                int category = core.mUnkAC != 0 ? core.mUnkAC->mId : -1;
                int player = core.mUnkA8 != 0 ? core.mUnkA8->mId : -1;
                sprintf(text, "%02d: [%s] Vol:%.2f, Ply:%d, Ctg:%d Scp:%d\0", i, core.fn_800CA834(), core.fn_800CA844(),
                        player, category, scope);
                color = 0xCCFFFFFF;
            }
            DrawHelper::GetInstance()->DrawFont(x + 1.0f, y + 1.0f, z, size, size, text, 0xCC000000, true, 1, 0.0f,
                                            false);
            DrawHelper::GetInstance()->DrawFont(x, y, z, size, size, text, color, true, 1, 0.0f, false);
            if (mUnk34DC == 8) {
                DrawPlayBuffer(&core, x + offset, y, z, width, size);
            }
            y += size;
        }
    }
    if (mUnk34DC == 5) {
        x = 10.0f;
        y = 20.0f;
        char text[256];
        unsigned int color = 0xFFFFFFFF;
        const AudioDevice* device = AudioDevice::GetInstance();
        for (unsigned int i = 0; i < device->mGroups.size(); i++) {
            sprintf(text, "%02d: %s\0", i, device->mGroups[i].mName);
            color = 0xFFFFFFFF;
            DrawHelper::GetInstance()->DrawFont(x, y, z, size, size, text, color, true, 1, 0.0f, false);
            y += size;
        }
        sprintf(text, "Reverb:%d <- %d\0", AudioDevice::GetInstance()->mReverbId, AudioDevice::GetInstance()->mLastReverbId);
        DrawHelper::GetInstance()->DrawFont(x, y, z, size, size, text, color, true, 1, 0.0f, false);
    }
    if (mUnk34DC == 6 || mUnk34DC == 7) {
        x = 10.0f;
        y = 20.0f;
        float offset = 180.0f;
        float width = 60.0f;
        for (int i = 0; i < SOUND_MAX; i++) {
            SoundCore& core = mSounds[i];
            if (core.fn_800C8278() || !core.mHandle.IsAttachedSound() || (core.mFlags & 8) != 8) {
                continue;
            }
            if (mUnk34DC == 6) {
                sprintf(text, "[%s] Vol:%.2f", core.fn_800CA834(), core.fn_800CA844());
            } else {
                sprintf(text, "[%d] Vol:%.2f", core.GetSoundId(), core.fn_800CA844());
            }
            DrawHelper::GetInstance()->DrawFont(x + 1.0f, y + 1.0f, z, size, size, text, 0xCC000000, true, 1, 0.0f,
                                            false);
            DrawHelper::GetInstance()->DrawFont(x, y, z, size, size, text, 0xCCFFFFFF, true, 1, 0.0f, false);
            DrawPlayBuffer(&core, x + offset, y, z, width, size);
            y += size;
        }
    }
}

void SoundManager::StopAll(int fadeFrames, int keep) {
    fn_800D123C(boost::bind(StopSound, _1, fadeFrames, keep), -1, -1, -1);
}

void SoundManager::StopCategory(int category, int fadeFrames, int keep) {
    fn_800D0F34(boost::bind(StopSound, _1, fadeFrames, keep), category);
}

void SoundManager::SetPauseAll(int pause, unsigned int flags, int fadeFrames) {
    fn_800D123C(boost::bind(SetPauseSound, _1, pause, flags, fadeFrames), -1, -1, -1);
}

void SoundManager::fn_800CFA28(int player, int pause, unsigned int flags, int fadeFrames) {
    fn_800D0DB0(boost::bind(SetPauseSound, _1, pause, flags, fadeFrames), player);
}

void SoundManager::fn_800CFBA0(int category, int pause, unsigned int flags, int fadeFrames) {
    fn_800D0F34(boost::bind(SetPauseSound, _1, pause, flags, fadeFrames), category);
}

void SoundManager::fn_800CFD18(const void* owner, int fadeFrames) {
    for (int i = 0; i < SOUND_MAX; i++) {
        SoundCore& core = mSounds[i];
        if (core.mHandle.IsAttachedSound() && (owner == 0 || core.mUnkB4 == owner)) {
            core.Stop(fadeFrames);
        }
    }
}

const SoundParam* SoundManager::fn_800CFDA0(int player) const {
    return GetPlayerParam(player);
}

const SoundParam* SoundManager::fn_800CFDC8(int category) const {
    return GetCategoryParam(category);
}

inline void SoundManager::SetPlayerParam(const SoundParam& param) {
    SoundParam* player = GetPlayerParam(param.mId);
    if (player != 0) {
        *player = param;
        fn_800D0240(param.mId, param.mVolume, 0);
    }
}

void SoundManager::fn_800CFDF0(const SoundParam& param) {
    SoundParam* category = GetCategoryParam(param.mId);
    if (category != 0) {
        *category = param;
        fn_800D03AC(param.mId, param.mVolume, 0);
    }
}

void SoundManager::fn_800CFFB8(const SoundParam& param) {
    SoundParam* scope = GetScopeParam(param.mId);
    if (scope != 0) {
        *scope = param;
        fn_800D0518(param.mId, param.mVolume, 0);
    }
}

inline void SoundManager::SetPlayerMute(int player, int mute) {
    SoundParam* param = GetPlayerParam(player);
    if (param != 0) {
        param->mMute = mute;
        fn_800D0DB0(boost::bind(UpdateVolume, _1, 0), player);
    }
}

inline void SoundManager::SetCategoryMute(int category, int mute) {
    SoundParam* param = GetCategoryParam(category);
    if (param != 0) {
        param->mMute = mute;
        fn_800D0F34(boost::bind(UpdateVolume, _1, 0), category);
    }
}

inline void SoundManager::SetScopeMute(int scope, int mute) {
    SoundParam* param = GetScopeParam(scope);
    if (param != 0) {
        param->mMute = mute;
        fn_800D10B8(boost::bind(UpdateVolume, _1, 0), scope);
    }
}

void SoundManager::fn_800D0240(int player, float volume, int fadeFrames) {
    SoundParam* param = GetPlayerParam(player);
    if (param != 0) {
        param->mVolume = volume;
        fn_800D0DB0(boost::bind(UpdateVolume, _1, fadeFrames), player);
    }
}

void SoundManager::fn_800D03AC(int category, float volume, int fadeFrames) {
    SoundParam* param = GetCategoryParam(category);
    if (param != 0) {
        param->mVolume = volume;
        fn_800D0F34(boost::bind(UpdateVolume, _1, fadeFrames), category);
    }
}

void SoundManager::fn_800D0518(int scope, float volume, int fadeFrames) {
    SoundParam* param = GetScopeParam(scope);
    if (param != 0) {
        param->mVolume = volume;
        fn_800D10B8(boost::bind(UpdateVolume, _1, fadeFrames), scope);
    }
}

inline void SoundManager::SetPlayerPitch(int player, float pitch) {
    SoundParam* param = GetPlayerParam(player);
    if (param != 0) {
        param->mPitch = pitch;
        fn_800D0DB0(boost::bind(UpdatePitch, _1, 0), player);
    }
}

inline void SoundManager::SetCategoryPitch(int category, float pitch) {
    SoundParam* param = GetCategoryParam(category);
    if (param != 0) {
        param->mPitch = pitch;
        fn_800D0F34(boost::bind(UpdatePitch, _1, 0), category);
    }
}

inline void SoundManager::SetScopePitch(int scope, float pitch) {
    SoundParam* param = GetScopeParam(scope);
    if (param != 0) {
        param->mPitch = pitch;
        fn_800D10B8(boost::bind(UpdatePitch, _1, 0), scope);
    }
}

inline void SoundManager::SetPlayerLpf(int player, float lpf) {
    SoundParam* param = GetPlayerParam(player);
    if (param != 0) {
        param->mLpf = lpf;
        fn_800D0DB0(boost::bind(UpdateLpf, _1, 0), player);
    }
}

inline void SoundManager::SetCategoryLpf(int category, float lpf) {
    SoundParam* param = GetCategoryParam(category);
    if (param != 0) {
        param->mLpf = lpf;
        fn_800D0F34(boost::bind(UpdateLpf, _1, 0), category);
    }
}

inline void SoundManager::SetScopeLpf(int scope, float lpf) {
    SoundParam* param = GetScopeParam(scope);
    if (param != 0) {
        param->mLpf = lpf;
        fn_800D10B8(boost::bind(UpdateLpf, _1, 0), scope);
    }
}

void SoundManager::fn_800D0684(int player, float fxSend) {
    SoundParam* param = GetPlayerParam(player);
    if (param != 0) {
        param->mFxSend = fxSend;
        fn_800D0DB0(boost::bind(UpdateFxSend, _1), player);
    }
}

inline void SoundManager::SetCategoryFxSend(int category, float fxSend) {
    SoundParam* param = GetCategoryParam(category);
    if (param != 0) {
        param->mFxSend = fxSend;
        fn_800D0F34(boost::bind(UpdateFxSend, _1), category);
    }
}

inline void SoundManager::SetScopeFxSend(int scope, float fxSend) {
    SoundParam* param = GetScopeParam(scope);
    if (param != 0) {
        param->mFxSend = fxSend;
        fn_800D10B8(boost::bind(UpdateFxSend, _1), scope);
    }
}

int SoundManager::fn_800D089C(int category, int active) const {
    const SoundParam* param = GetCategoryParam(category);
    int count = 0;
    for (int i = 0; i < SOUND_MAX; i++) {
        const SoundCore& core = mSounds[i];
        if (core.mHandle.IsAttachedSound() && (core.mFlags & 8) == 8 && (param == 0 || core.mUnkAC == param) &&
            (active == 0 || core.mUnkA0 == 0)) {
            count++;
        }
    }
    return count;
}

void SoundManager::StopSoundStream(int category, int fadeFrames) {
    fn_800D0F34(boost::bind(StopStreamSound, _1, fadeFrames), category);
}

SoundCore* SoundManager::fn_800D0AB0(unsigned int sound) {
    if (!AudioDevice::GetInstance()->IsOpen() || mUnk3498 == 0) {
        return 0;
    }
    if (mUnk349C == 0 && AudioDevice::GetInstance()->fn_80049B2C(sound)) {
        return 0;
    }
    SoundCore* core = 0;
    int index = mUnk2A0C;
    do {
        index = (index + 1) % SOUND_MAX;
        if (mSounds[index].fn_800C8278()) {
            mUnk2A0C = index;
            core = &mSounds[index];
            break;
        }
    } while (index != mUnk2A0C);
    if (core != 0) {
        core->fn_800CA1D4(0, 0xFFFFFFFF, 0);
        core->mUnkAC = GetCategoryParam(mUnk34D0);
        core->mUnkB0 = GetScopeParam(mUnk34D4);
        core->mUnkB4 = mUnk34D8;
        core->mUnkE8 = mUnk34C8 == 0;
    }
    return core;
}

int SoundManager::fn_800D0C1C(SoundCore* core, float volume) {
    if (core == 0 || !AudioDevice::GetInstance()->IsOpen()) {
        return 0;
    }
    if (mUnk34C8 != 0) {
        if (volume < mUnk34C4) {
            return 0;
        }
        unsigned int sound = core->mSoundId;
        if (sound != 0) {
            for (SoundLog* log = mUnk34E0.begin(); log != mUnk34E0.end(); ++log) {
                if (log->mSoundId == sound && log->mFrame <= mUnk34C0) {
                    if (log->mCore->mRefCount <= 0 && log->mVolume < volume) {
                        StopCore(log->mCore);
                        log->mCore = core;
                        log->mSoundId = core->mSoundId;
                        log->mFrame = 0;
                        log->mVolume = volume;
                        return 1;
                    }
                    if (log->mCore != 0 && !log->mCore->fn_800C8278() && sound == log->mCore->mSoundId) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

void SoundManager::fn_800D0DB0(Function function, int player) {
    if (!function) {
        return;
    }
    const SoundParam* param = GetPlayerParam(player);
    for (int i = 0; i < SOUND_MAX; i++) {
        SoundCore& core = mSounds[i];
        if (core.mHandle.IsAttachedSound() && (param == 0 || core.mUnkA8 == param)) {
            function(core);
        }
    }
}

void SoundManager::fn_800D0F34(Function function, int category) {
    if (!function) {
        return;
    }
    const SoundParam* param = GetCategoryParam(category);
    for (int i = 0; i < SOUND_MAX; i++) {
        SoundCore& core = mSounds[i];
        if (core.mHandle.IsAttachedSound() && (param == 0 || core.mUnkAC == param)) {
            function(core);
        }
    }
}

void SoundManager::fn_800D10B8(Function function, int scope) {
    if (!function) {
        return;
    }
    const SoundParam* param = GetScopeParam(scope);
    for (int i = 0; i < SOUND_MAX; i++) {
        SoundCore& core = mSounds[i];
        if (core.mHandle.IsAttachedSound() && (param == 0 || core.mUnkB0 == param)) {
            function(core);
        }
    }
}

void SoundManager::fn_800D123C(Function function, int player, int category, int scope) {
    if (!function) {
        return;
    }
    const SoundParam* playerParam = GetPlayerParam(player);
    const SoundParam* categoryParam = GetCategoryParam(category);
    const SoundParam* scopeParam = GetScopeParam(scope);
    for (int i = 0; i < SOUND_MAX; i++) {
        SoundCore& core = mSounds[i];
        if (core.mHandle.IsAttachedSound() && (playerParam == 0 || core.mUnkA8 == playerParam) &&
            (categoryParam == 0 || core.mUnkAC == categoryParam) && (scopeParam == 0 || core.mUnkB0 == scopeParam)) {
            function(core);
        }
    }
}

void SoundManager::fn_800D1430() {
    MindowsFolder* sound = mMindows.CreateFolder("Sound");
    sound->AddBool("Enabled", &mUnk3498, 0, 0);
    sound->AddBool("StreamEnabled", &mUnk349C, 0, 0);
    sound->AddInt("DebugLevel", &mUnk34DC, 0, 99, 1, 0, 0);
    sound->AddInt("OutputMode", &mUnk2A10, 0, 3, 1, 0, 0);
    sound->AddFloat("MasterVolume", &mUnk2A14, 0.0f, 2.0f, 0.1f, 0, 0);

    MindowsFolder* players = sound->AddFolder("PlayerParam");
    for (int i = 0; i < PLAYER_MAX; i++) {
        char name[32];
        sprintf(name, "Player %d\0", i);
        MindowsFolder* folder = players->AddFolder(name);
        folder->AddBool("Mute", &mPlayerParam[i].mMute, OnChangePlayerParam, (MindowsListener*)&mPlayerParam[i]);
        folder->AddFloat("Volume", &mPlayerParam[i].mVolume, 0.0f, 2.0f, 0.1f, OnChangePlayerParam, (MindowsListener*)&mPlayerParam[i]);
        folder->AddFloat("Pitch", &mPlayerParam[i].mPitch, 0.1f, 10.0f, 0.1f, OnChangePlayerParam, (MindowsListener*)&mPlayerParam[i]);
        folder->AddFloat("LPF", &mPlayerParam[i].mLpf, 0.0f, 1.0f, 0.1f, OnChangePlayerParam, (MindowsListener*)&mPlayerParam[i]);
        folder->AddFloat("FxSendA", &mPlayerParam[i].mFxSend, 0.0f, 1.0f, 0.1f, OnChangePlayerParam, (MindowsListener*)&mPlayerParam[i]);
    }

    MindowsFolder* categories = sound->AddFolder("CategoryParam");
    for (int i = 0; i < CATEGORY_MAX; i++) {
        char name[32];
        sprintf(name, "Category %d\0", i);
        MindowsFolder* folder = categories->AddFolder(name);
        folder->AddBool("Mute", &mCategoryParam[i].mMute, OnChangeCategoryParam, (MindowsListener*)&mCategoryParam[i]);
        folder->AddFloat("Volume", &mCategoryParam[i].mVolume, 0.0f, 2.0f, 0.1f, OnChangeCategoryParam, (MindowsListener*)&mCategoryParam[i]);
        folder->AddFloat("Pitch", &mCategoryParam[i].mPitch, 0.1f, 10.0f, 0.1f, OnChangeCategoryParam, (MindowsListener*)&mCategoryParam[i]);
        folder->AddFloat("LPF", &mCategoryParam[i].mLpf, 0.0f, 1.0f, 0.1f, OnChangeCategoryParam, (MindowsListener*)&mCategoryParam[i]);
        folder->AddFloat("FxSendA", &mCategoryParam[i].mFxSend, 0.0f, 1.0f, 0.1f, OnChangeCategoryParam, (MindowsListener*)&mCategoryParam[i]);
    }

    MindowsFolder* scopes = sound->AddFolder("ScopeParam");
    for (int i = 0; i < SCOPE_MAX; i++) {
        char name[32];
        sprintf(name, "Scope %d\0", i);
        MindowsFolder* folder = scopes->AddFolder(name);
        folder->AddBool("Mute", &mScopeParam[i].mMute, OnChangeScopeParam, (MindowsListener*)&mScopeParam[i]);
        folder->AddFloat("Volume", &mScopeParam[i].mVolume, 0.0f, 2.0f, 0.1f, OnChangeScopeParam, (MindowsListener*)&mScopeParam[i]);
        folder->AddFloat("Pitch", &mScopeParam[i].mPitch, 0.1f, 10.0f, 0.1f, OnChangeScopeParam, (MindowsListener*)&mScopeParam[i]);
        folder->AddFloat("LPF", &mScopeParam[i].mLpf, 0.0f, 1.0f, 0.1f, OnChangeScopeParam, (MindowsListener*)&mScopeParam[i]);
        folder->AddFloat("FxSendA", &mScopeParam[i].mFxSend, 0.0f, 1.0f, 0.1f, OnChangeScopeParam, (MindowsListener*)&mScopeParam[i]);
    }

    MindowsFolder* sound3d = sound->AddFolder("3DSound");
    sound3d->AddBool("Enabled", &mUnk34A0, 0, 0);
    sound3d->AddFloat("MaxVolumeDistance", &mUnk34A4, 0.0f, 9999.0f, 1.0f, 0, 0);
    sound3d->AddFloat("UnitDistance", &mUnk34A8, 0.0f, 9999.0f, 1.0f, 0, 0);
    sound3d->AddFloat("InteriorSize", &mUnk34AC, 0.0f, 9999.0f, 1.0f, 0, 0);

    MindowsFolder* soundFx = sound->AddFolder("SoundFx");
    soundFx->AddBool("Enabled", &mUnk34B0, 0, 0);
    soundFx->AddBool("2D Enabled", &mUnk34B4, 0, 0);

    sound->AddBool("Compressor", &mUnk34BC, 0, 0);
    sound->AddInt("DupLimitFrame", &mUnk34C0, -1, 30, 1, 0, 0);
    sound->AddFloat("MinimumVolume", &mUnk34C4, 0.0f, 2.0f, 0.05f, 0, 0);
    sound->AddFloat("RandomPitch", &mUnk34CC, 0.0f, 2.0f, 0.1f, 0, 0);
}

void SoundManager::fn_800D19FC(SoundCore* core, float volume) {
    if (mUnk34E0.full() || core == 0) {
        return;
    }
    char text[256];
    if (mUnk34DC > 0) {
        if ((core->mFlags & 2) == 2) {
            Vector3 position = core->mActor.GetPosition();
            sprintf(text, "[%s] Pos(%.2f, %.2f, %.2f) Vol:%.2f Pan:%.2f SPan:%.2f", core->fn_800CA834(), position.x,
                    position.y, position.z, volume, core->fn_800CA8B0(), core->fn_800CA8E0());
        } else {
            sprintf(text, "[%s]\0", core->fn_800CA834());
        }
    } else {
        text[0] = '\0';
    }
    for (SoundLog* log = mUnk34E0.begin(); log != mUnk34E0.end(); ++log) {
        if (log->mSoundId == core->mSoundId) {
            log->mText = text;
            log->mFrame = 0;
            log->mVolume = volume;
            return;
        }
    }
    SoundLog log;
    log.mText = text;
    log.mSoundId = core->mSoundId;
    log.mFrame = 0;
    log.mVolume = volume;
    log.mCore = core;
    mUnk34E0.push_back(log);
}

}  // namespace atn
