#include "atn/WiiPad.h"

#include <math.h>
#include <string.h>

#include <revolution/WPAD.h>

#include "MemoryTag.h"
#include "atn/GraphicsDevice.h"
#include "atn/MemoryManager.h"


extern "C" {
// Not in the SDK headers here.
void WPADResetAutoSleepTimeCount(s32 channel);
s32 WPADGetInfo(s32 channel, WPADInfo* info);
}

namespace atn {

WiiPad* WiiPad::instance_;

static void ConnectCallback(s32 channel, s32 result) {
    if (WiiPad::instance_ != 0) {
        if (result == WPAD_ERR_OK) {
            WiiPad::instance_->mConnected[channel] = 1;
        } else {
            WiiPad::instance_->mConnected[channel] = 0;
        }
    }
}

void WiiPad::fn_800DDA70() {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_1, "", "", 0) WiiPad();
    }
}

static void* AllocCallback(u32 size) {
    return MemoryManager::Instance()->AllocFromMem2(size, 0x20, MEMORY_TAG_1, "", "", 0, 0);
}

static BOOL FreeCallback(void* block) {
    MemoryManager::Instance()->Free(block);
    return TRUE;
}

inline void WiiPad::EnableAimingMode() {
    for (int i = 0; i < CHANNEL_MAX; i++) {
        KPADEnableAimingMode(i);
    }
}

inline void WiiPad::Read() {
    for (int i = 0; i < CHANNEL_MAX; i++) {
        KPADRead(i, mStatus[i], SAMPLE_MAX);
    }
}

WiiPad::WiiPad() : mRepeatDelay(15), mRepeatInterval(5), mPointerEnabled(0), mUnk40BC(0), mAutoSleepTime(5) {
    WPADRegisterAllocator(AllocCallback, FreeCallback);
    KPADInit();
    for (int i = 0; i < CHANNEL_MAX; i++) {
        KPADSetConnectCallback(i, ConnectCallback);
        KPADDisableDPD(i);
    }
    WPADSetAutoSleepTime((unsigned char)mAutoSleepTime);
    memset(mFlags, 0, sizeof(mFlags));
    memset(mHold, 0, sizeof(mHold));
    memset(mTrigger, 0, sizeof(mTrigger));
    memset(mRelease, 0, sizeof(mRelease));
    memset(mRepeat, 0, sizeof(mRepeat));
    memset(mHoldTime, 0, sizeof(mHoldTime));
    memset(mAnalog, 0, sizeof(mAnalog));
    memset(mPrevAnalog, 0, sizeof(mPrevAnalog));
    memset(mPressure, 0, sizeof(mPressure));
    memset(mMotorTime, 0, sizeof(mMotorTime));
    memset(mConnected, 0, sizeof(mConnected));
    for (int i = 0; i < CHANNEL_MAX; i++) {
        mUnk40D0[i] = 1;
    }
    memset(mUnk40E0, 0, sizeof(mUnk40E0));
    memset(mStatus, 0, sizeof(mStatus));
    EnableAimingMode();
    Read();
}

static inline float CutDeadZone(const float& value) {
    float length = MAX(0.0f, fabsf(value) - 0.1f);
    float sign = value > 0.0f ? 1.0f : -1.0f;
    return sign * (length / 0.9f);
}

void WiiPad::fn_800DDD18() {
    bool connected[CHANNEL_MAX];
    for (int i = 0; i < CHANNEL_MAX; i++) {
        connected[i] = mConnected[i] != 0;
    }
    memset(mTrigger, 0, sizeof(mTrigger));
    memset(mRelease, 0, sizeof(mRelease));
    memset(mRepeat, 0, sizeof(mRepeat));
    memcpy(mPrevAnalog, mAnalog, sizeof(mPrevAnalog));
    Read();

    for (int i = 0; i < CHANNEL_MAX; i++) {
        mFlags[i] &= ~FLAG_CLASSIC;
        if (!connected[i] && mStatus[i][0].wpad_err == WPAD_ERR_OK) {
            if (i == 0) {
                for (int key = 0; key < KEY_MAX; key++) {
                    Release(i, key);
                }
                for (int axis = 0; axis < ANALOG_MAX; axis++) {
                    mAnalog[i][axis] = 0.0f;
                }
                for (int key = 0; key < PRESSURE_MAX; key++) {
                    mPressure[i][key] = 0.0f;
                }
            }
            continue;
        }

        if (mStatus[i][0].dev_type == WPAD_DEV_CLASSIC) {
            mFlags[i] |= FLAG_CLASSIC;
            mAnalog[i][0] = mStatus[i][0].ex_status.cl.lstick.x;
            mAnalog[i][1] = mStatus[i][0].ex_status.cl.lstick.y;
            mAnalog[i][2] = mStatus[i][0].ex_status.cl.rstick.x;
            mAnalog[i][3] = mStatus[i][0].ex_status.cl.rstick.y;
            mAnalog[i][4] = 0.0f;
            mAnalog[i][5] = 0.0f;
            mAnalog[i][6] = 0.0f;
            mAnalog[i][7] = 0.0f;
            mAnalog[i][8] = 0.0f;
            mAnalog[i][9] = 0.0f;
            for (int key = 0; key < PRESSURE_MAX; key++) {
                unsigned int button;
                switch (key) {
                    case 0:
                        button = WPAD_BUTTON_CL_LEFT;
                        break;
                    case 1:
                        button = WPAD_BUTTON_CL_RIGHT;
                        break;
                    case 2:
                        button = WPAD_BUTTON_CL_DOWN;
                        break;
                    case 3:
                        button = WPAD_BUTTON_CL_UP;
                        break;
                    case 4:
                        button = WPAD_BUTTON_CL_X;
                        break;
                    case 8:
                        button = WPAD_BUTTON_CL_PLUS;
                        break;
                    case 9:
                        button = WPAD_BUTTON_CL_MINUS;
                        break;
                    case 10:
                        button = WPAD_BUTTON_CL_B;
                        break;
                    case 11:
                        button = WPAD_BUTTON_CL_A;
                        break;
                    case 12:
                        button = WPAD_BUTTON_CL_Y;
                        break;
                    case 13:
                        button = WPAD_BUTTON_CL_ZL;
                        break;
                    case KEY_HOME:
                        button = WPAD_BUTTON_CL_HOME;
                        break;
                    case KEY_16:
                        button = WPAD_BUTTON_CL_L;
                        break;
                    case KEY_17:
                        button = WPAD_BUTTON_CL_R;
                        break;
                    case KEY_18:
                        button = WPAD_BUTTON_CL_ZL;
                        break;
                    case KEY_19:
                        button = WPAD_BUTTON_CL_ZR;
                        break;
                    default:
                        continue;
                }
                if (key == KEY_HOME) {
                    // The button of the controller itself counts too.
                    if ((mStatus[i][0].ex_status.cl.hold & button) == button ||
                        (mStatus[i][0].hold & (1 << key)) == (1 << key)) {
                        Press(i, key);
                    } else {
                        Release(i, key);
                    }
                } else {
                    if ((mStatus[i][0].ex_status.cl.hold & button) == button) {
                        Press(i, key);
                    } else {
                        Release(i, key);
                    }
                }
            }
            mPressure[i][KEY_16] = fn_800DEF54((Channel)i, KEY_16) ? 1.0f : 0.0f;
            mPressure[i][KEY_17] = fn_800DEF54((Channel)i, KEY_17) ? 1.0f : 0.0f;
            mPressure[i][KEY_18] = fn_800DEF54((Channel)i, KEY_18) ? 1.0f : 0.0f;
            mPressure[i][KEY_19] = fn_800DEF54((Channel)i, KEY_19) ? 1.0f : 0.0f;
            if (mPressure[i][KEY_16] > 0.5f) {
                Press(i, KEY_16);
                Press(i, KEY_FS_C);
            } else {
                Release(i, KEY_16);
                Release(i, KEY_FS_C);
            }
            if (mPressure[i][KEY_17] > 0.5f) {
                Press(i, KEY_17);
            } else {
                Release(i, KEY_17);
            }
        } else {
            mFlags[i] &= ~FLAG_UNK2;
            if (mStatus[i][0].dev_type == WPAD_DEV_FREESTYLE) {
                mAnalog[i][0] = mStatus[i][0].ex_status.fs.stick.x;
                mAnalog[i][1] = mStatus[i][0].ex_status.fs.stick.y;
                mAnalog[i][7] = mStatus[i][0].ex_status.fs.acc.x;
                mAnalog[i][8] = mStatus[i][0].ex_status.fs.acc.y;
                mAnalog[i][9] = mStatus[i][0].ex_status.fs.acc.z;
            } else {
                mAnalog[i][0] = 0.0f;
                mAnalog[i][1] = 0.0f;
                mAnalog[i][7] = 0.0f;
                mAnalog[i][8] = 0.0f;
                mAnalog[i][9] = 0.0f;
            }
            mAnalog[i][2] = 0.0f;
            mAnalog[i][3] = 0.0f;
            mAnalog[i][4] = mStatus[i][0].acc.x;
            mAnalog[i][5] = mStatus[i][0].acc.y;
            mAnalog[i][6] = mStatus[i][0].acc.z;
            if (mStatus[i][0].dev_type == WPAD_DEV_FREESTYLE || mUnk40E0[i] == 0) {
                for (int key = 0; key < PRESSURE_MAX; key++) {
                    unsigned int button = 1 << key;
                    if (key >= KEY_16) {
                        Release(i, key);
                    } else if ((mStatus[i][0].hold & button) == button) {
                        Press(i, key);
                    } else {
                        Release(i, key);
                    }
                }
            } else {
                if ((mStatus[i][0].hold & (1 << KEY_HOME)) == (1 << KEY_HOME)) {
                    Press(i, KEY_HOME);
                } else {
                    Release(i, KEY_HOME);
                }
            }
            mPressure[i][9] = fn_800DEF54((Channel)i, 9) ? 1.0f : 0.0f;
            mPressure[i][8] = fn_800DEF54((Channel)i, 8) ? 1.0f : 0.0f;
        }

        // The sticks have a dead zone.
        mAnalog[i][0] = CutDeadZone(mAnalog[i][0]);
        mAnalog[i][1] = CutDeadZone(mAnalog[i][1]);
        mAnalog[i][2] = CutDeadZone(mAnalog[i][2]);
        mAnalog[i][3] = CutDeadZone(mAnalog[i][3]);
        fn_800DEB04(i, 0, KEY_LEFT_STICK_20, KEY_LEFT_STICK_21);
        fn_800DEB04(i, 1, KEY_LEFT_STICK_22, KEY_LEFT_STICK_23);

        // The game reads the sample with the number of the channel here and not the first one.
        if (mStatus[i][i].dpd_valid_fg >= 2) {
            float width = GraphicsDevice::instance_->GetWidth();
            float height = GraphicsDevice::instance_->GetHeight();
            mPointer[i].x = MAX(0.0f, MIN(width, width * (1.1f * mStatus[i][0].pos.x + 1.0f) * 0.5f));
            mPointer[i].y = MAX(0.0f, MIN(height, height * (1.1f * mStatus[i][0].pos.y + 1.0f) * 0.5f));
        } else {
            mPointer[i].x = -999.0f;
        }
        if (mMotorTime[i] > 0) {
            mMotorTime[i]--;
            if (mMotorTime[i] <= 0) {
                WPADControlMotor(i, WPAD_MOTOR_STOP);
            }
        }
    }

    for (int i = 0; i < CHANNEL_MAX; i++) {
        if (mUnk40D0[i] == 0 && mConnected[i] != 0) {
            WPADDisconnect(i);
        }
    }
}

void WiiPad::fn_800DEB04(int channel, int axis, int negativeKey, int positiveKey) {
    float value = mAnalog[channel][axis];
    // The test of the held buttons uses the number of the button and not its bit.
    if (value < -0.5f) {
        if ((mHold[channel] & negativeKey) == negativeKey || value < -0.8f) {
            Press(channel, negativeKey);
            Release(channel, positiveKey);
        } else {
            Release(channel, negativeKey);
            Release(channel, positiveKey);
        }
    } else if (value > 0.5f) {
        if ((mHold[channel] & positiveKey) == positiveKey || value > 0.8f) {
            Release(channel, negativeKey);
            Press(channel, positiveKey);
        } else {
            Release(channel, negativeKey);
            Release(channel, positiveKey);
        }
    } else {
        Release(channel, negativeKey);
        Release(channel, positiveKey);
    }
}

int WiiPad::fn_800DEEDC(Channel channel, int key) const {
    unsigned int bit = 1 << key;
    return (mTrigger[channel] & bit) == bit;
}

int WiiPad::fn_800DEF04(Channel channel, int key) const {
    unsigned int bit = 1 << key;
    return (mRelease[channel] & bit) == bit;
}

int WiiPad::fn_800DEF2C(Channel channel, int key) const {
    unsigned int bit = 1 << key;
    return (mRepeat[channel] & bit) == bit;
}

int WiiPad::fn_800DEF54(Channel channel, int key) const {
    unsigned int bit = 1 << key;
    return (mHold[channel] & bit) == bit;
}

float WiiPad::fn_800DEF7C(Channel channel, int key) const {
    return mPressure[channel][key];
}

float WiiPad::fn_800DEF94(Channel channel, int axis) const {
    return mAnalog[channel][axis];
}

int WiiPad::fn_800DEFAC(Channel channel, int axis, float limit) const {
    if (0 <= axis && axis <= 3) {
        // Both axes of the stick together.
        float scale = 3.0f;
        Vector2 stick;
        Vector2 prev;
        if (axis == 0 || axis == 1) {
            stick.Set(scale * mAnalog[channel][0], scale * mAnalog[channel][1]);
            prev.Set(scale * mPrevAnalog[channel][0], scale * mPrevAnalog[channel][1]);
        } else {
            stick.Set(scale * mAnalog[channel][2], scale * mAnalog[channel][3]);
            prev.Set(scale * mPrevAnalog[channel][2], scale * mPrevAnalog[channel][3]);
        }
        if ((stick - prev).GetLength() > limit) {
            return 1;
        }
    } else {
        if (fabsf(mAnalog[channel][axis]) > limit && mAnalog[channel][axis] * mPrevAnalog[channel][axis] < 0.0f) {
            return 1;
        }
    }
    return 0;
}

void WiiPad::fn_800DF0F0(int enable) {
    mPointerEnabled = enable;
    if (enable) {
        for (int i = 0; i < CHANNEL_MAX; i++) {
            KPADEnableDPD(i);
        }
    } else {
        for (int i = 0; i < CHANNEL_MAX; i++) {
            KPADDisableDPD(i);
        }
    }
}

Vector2 WiiPad::fn_800DF154(int channel) const {
    return mPointer[channel];
}

void WiiPad::fn_800DF16C(int minutes) {
    if (mAutoSleepTime != minutes) {
        mAutoSleepTime = minutes;
        for (int i = 0; i < CHANNEL_MAX; i++) {
            WPADResetAutoSleepTimeCount(i);
        }
        WPADSetAutoSleepTime((unsigned char)mAutoSleepTime);
    }
}

int WiiPad::fn_800DF1D0() const {
    if (mConnected[0] == 0 && mStatus[0][0].wpad_err == WPAD_ERR_OK) {
        return 4;
    }
    WPADInfo info;
    if (WPADGetInfo(WPAD_CHAN0, &info) == WPAD_ERR_OK) {
        return info.battery;
    }
    return 4;
}

}  // namespace atn
