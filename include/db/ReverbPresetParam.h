#pragma once
#ifndef DB_REVERBPRESETPARAM_H
#define DB_REVERBPRESETPARAM_H

namespace db {

// Record of /boot/reverb_preset_param.csv, sizeof 0x24. The name comes from db::GetReverbPresetParamByIndex in
// LastWorld_tools.rso; the members are used by 0x80049E54.
struct ReverbPresetParam {
    int mId;              // +0x00, column 1
    int mEarlyMode;       // +0x04, index of one of six words ("normal", "metal", ...), or -1
    float mPreDelayMax;   // +0x08
    float mUnk0C;         // +0x0C
    float mFusedTime;     // +0x10
    float mUnk14;         // +0x14
    float mUnk18;         // +0x18
    float mUnk1C;         // +0x1C
    float mUnk20;         // +0x20
};

}  // namespace db

extern "C" void fn_802196D0();  // reads /boot/reverb_preset_param.csv

#endif  // DB_REVERBPRESETPARAM_H
