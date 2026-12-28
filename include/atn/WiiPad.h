#pragma once
#ifndef ATN_WIIPAD_H
#define ATN_WIIPAD_H

#include <revolution/KPAD.h>

#include "atn/Vector2.h"

namespace atn {

// Controller state, sizeof 0x40F8. Only the names of the class and of the instance are known, the other names are
// descriptive.
class WiiPad {
public:
    enum Channel { CHANNEL_0, CHANNEL_1, CHANNEL_2, CHANNEL_3, CHANNEL_MAX };
    enum { SAMPLE_MAX = 16, KEY_MAX = 25, ANALOG_MAX = 11, PRESSURE_MAX = 20 };

    // Bits of the channels.
    enum { FLAG_CLASSIC = 1 << 0, FLAG_UNK2 = 1 << 1 };

    // Bits that the update adds to those of the SDK, so that sticks can be used like buttons.
    enum {
        KEY_FS_Z = 13,
        KEY_FS_C = 14,
        KEY_HOME = 15,
        KEY_16 = 16,  // like KEY_FS_C
        KEY_17 = 17,
        KEY_18 = 18,
        KEY_19 = 19,
        KEY_LEFT_STICK_20 = 20,  // negative and positive half of the two axes
        KEY_LEFT_STICK_21 = 21,
        KEY_LEFT_STICK_22 = 22,
        KEY_LEFT_STICK_23 = 23
    };

    int IsConnected(int channel) const { return mConnected[channel]; }  // inlined in 0x80363DBC, name descriptive
    // Both inlined in atn::Pad, names descriptive. The table of Pad has the channels as enumerators: with an int the
    // registers of 0x800A58D0 and 0x800A58F8 differ.
    bool IsClassic(Channel channel) const { return (mFlags[channel] & FLAG_CLASSIC) == FLAG_CLASSIC; }
    bool IsOldVersionClassic(Channel channel) const { return (mFlags[channel] & FLAG_UNK2) == FLAG_UNK2; }  // name descriptive
    static WiiPad* GetInstance() { return instance_; }
    static WiiPad* instance_;  // 0x8087F018

    static void CreateInstance();  // 0x800DDA70, name descriptive: creates the instance

    WiiPad();
    void Update();                                                              // 0x800DDD18, name descriptive: reads the controllers
    void UpdateAxisKeys(int channel, int axis, int negativeKey, int positiveKey);  // 0x800DEB04, name descriptive: makes buttons of an axis
    int IsPress(Channel channel, int key) const;                                    // 0x800DEEDC, name descriptive: is it down since this frame
    int IsRelease(Channel channel, int key) const;                                  // 0x800DEF04, name descriptive: is it up since this frame
    int Repeat(Channel channel, int key) const;                                     // 0x800DEF2C, name descriptive: the first one, or repeating
    int On(Channel channel, int key) const;                                         // 0x800DEF54, name descriptive: is it down
    float GetPressure(Channel channel, int key) const;                              // 0x800DEF7C, name descriptive: how far it is down, 0 to 1
    float Analog(Channel channel, int axis) const;  // 0x800DEF94, name descriptive
    int IsAnalogMoved(Channel channel, int axis, float limit) const;  // 0x800DEFAC, name descriptive: did the axis move by more than the limit
    void SetPointerEnabled(int enable);                         // 0x800DF0F0, name descriptive: turns the pointer on or off
    Vector2 GetPointer(int channel) const;                      // 0x800DF154, name descriptive: position of the pointer
    void SetAutoSleepTime(int minutes);                         // 0x800DF16C, name descriptive: sets the time until the controllers turn off
    int GetBatteryLevel() const;                                // 0x800DF1D0, name descriptive: charge of the battery of the first one, 0 to 4

    KPADStatus mStatus[CHANNEL_MAX][SAMPLE_MAX];   // +0x0000: the first one is the newest
    unsigned int mFlags[CHANNEL_MAX];              // +0x3C00
    int mRepeatDelay;                              // +0x3C10
    int mRepeatInterval;                           // +0x3C14
    unsigned int mHold[CHANNEL_MAX];               // +0x3C18: buttons down, per controller
    unsigned int mTrigger[CHANNEL_MAX];            // +0x3C28: buttons down since this frame
    unsigned int mRelease[CHANNEL_MAX];            // +0x3C38: buttons up since this frame
    unsigned int mRepeat[CHANNEL_MAX];             // +0x3C48
    int mHoldTime[CHANNEL_MAX][KEY_MAX];           // +0x3C58: -1 if the button is up
    float mAnalog[CHANNEL_MAX][ANALOG_MAX];        // +0x3DE8: two sticks, then the acceleration of both parts
    float mPrevAnalog[CHANNEL_MAX][ANALOG_MAX];    // +0x3E98
    float mPressure[CHANNEL_MAX][PRESSURE_MAX];    // +0x3F48
    Vector2 mPointer[CHANNEL_MAX];                 // +0x4088
    int mPointerEnabled;                           // +0x40A8
    int mMotorTime[CHANNEL_MAX];                   // +0x40AC: frames until the motor stops
    int mUnk40BC;                                  // +0x40BC, only set by the constructor
    int mConnected[CHANNEL_MAX];                   // +0x40C0
    int mChannelEnabled[CHANNEL_MAX];              // +0x40D0: a controller is disconnected if it is 0
    int mRequireFreestyle[CHANNEL_MAX];            // +0x40E0: 0 while the home button menu is open
    int mAutoSleepTime;                            // +0x40F0: minutes

private:
    // Inlined in the constructor, the second one also in 0x800DDD18.
    void EnableAimingMode();
    void Read();
    void Press(int channel, int key) {
        unsigned int bit = 1 << key;
        if ((mHold[channel] & bit) != bit) {
            mTrigger[channel] |= bit;
            mRepeat[channel] |= bit;
            mHoldTime[channel][key] = 0;
        }
        if (mHoldTime[channel][key] > mRepeatDelay && mHoldTime[channel][key] % mRepeatInterval == 0) {
            mRepeat[channel] |= bit;
        }
        mHoldTime[channel][key]++;
        mHold[channel] |= bit;
    }
    void Release(int channel, int key) {
        unsigned int bit = 1 << key;
        if ((mHold[channel] & bit) == bit) {
            mRelease[channel] |= bit;
        }
        mHoldTime[channel][key] = -1;
        mHold[channel] &= ~bit;
    }
};

}  // namespace atn

#endif  // ATN_WIIPAD_H
