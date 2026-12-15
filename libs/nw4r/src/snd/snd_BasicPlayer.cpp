#include <nw4r/snd.h>
// Retail .sdata2 pool slots for 1.0f / 0.0f used by PlayerParamSet::Init.
extern const f32 lbl_80889070;
extern const f32 lbl_80889074;

namespace nw4r {
namespace snd {
namespace detail {

BasicPlayer::BasicPlayer() : mId(BasicSound::INVALID_ID) {
    mParam.Init();
}

void PlayerParamSet::Init() {
    mVolume = lbl_80889070;
    mPitch = lbl_80889070;
    mPan = lbl_80889074;
    mSurroundPan = lbl_80889074;
    mLpfFreq = lbl_80889074;
    mBiquadType = 0;
    mBiquadFreq = lbl_80889074;
    mRemoteFilter = 0;
    mOutputLine = OUTPUT_LINE_MAIN;
    mMainOutVolume = lbl_80889070;
    mMainSend = lbl_80889074;
    mPanMode = PAN_MODE_DUAL;
    mPanCurve = PAN_CURVE_SQRT;

    for (int i = 0; i < AUX_BUS_NUM; i++) {
        mFxSend[i] = lbl_80889074;
    }

    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        mRemoteOutVolume[i] = lbl_80889070;
    }

    for (int i = 0; i < WPAD_MAX_CONTROLLERS; i++) {
        mVoiceOutParam[i].volume = lbl_80889070;
        mVoiceOutParam[i].pitch = lbl_80889070;
        mVoiceOutParam[i].pan = lbl_80889074;
        mVoiceOutParam[i].surroundPan = lbl_80889074;
        mVoiceOutParam[i].fxSend = lbl_80889074;
        mVoiceOutParam[i].lpfFreq = lbl_80889074;
    }
}

void BasicPlayer::InitParam() {
    mParam.Init();
}

void BasicPlayer::SetFxSend(AuxBus bus, f32 send) {
    mParam.mFxSend[bus] = send;
}

f32 BasicPlayer::GetFxSend(AuxBus bus) const {
    return mParam.mFxSend[bus];
}

void BasicPlayer::SetRemoteOutVolume(int remote, f32 volume) {
    mParam.mRemoteOutVolume[remote] = volume;
}

f32 BasicPlayer::GetRemoteOutVolume(int remote) const {
    return mParam.mRemoteOutVolume[remote];
}

f32 BasicPlayer::GetRemoteSend(int remote) const {
    return mParam.mRemoteSend[remote];
}

f32 BasicPlayer::GetRemoteFxSend(int remote) const {
    return mParam.mRemoteFxSend[remote];
}

void BasicPlayer::SetRemoteFilter(int filter) {
    mParam.mRemoteFilter = filter;
}

void BasicPlayer::SetBiquadFilter(int filter, f32 value) {
    mParam.mBiquadType = filter;
    mParam.mBiquadFreq = value;
}

} // namespace detail
} // namespace snd
} // namespace nw4r
