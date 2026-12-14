// Auto-generated scaffold for Event::ActionGameSetting
// primary vtable: 0x80795048  (2 virtuals)
// base:    atn::SingletonNoStatic<Event::ActionGameSetting>
#pragma once
#ifndef SCAFFOLD_EVENT_ACTIONGAMESETTING
#define SCAFFOLD_EVENT_ACTIONGAMESETTING

#include "atn/SingletonNoStatic_Event/ActionGameSetting_.h"

namespace Event {
struct GameSettingEntry {
    int mType;
    float mValue;
};
struct GameSettingParam {
    unsigned char mReserved[0x2C];
    GameSettingEntry* mEntries;
    int mCount;
};
struct GameSettingState {
    unsigned char mReserved[0x3A4];
    float mValue;
};
class ActionGameSetting : public atn::SingletonNoStatic_Event::ActionGameSetting_ {
public:
    virtual int vfunc0(GameSettingParam* param, int mode);
    virtual int vfunc1(GameSettingParam* param, int mode);
};
}  // namespace Event

#endif  // SCAFFOLD_EVENT_ACTIONGAMESETTING
