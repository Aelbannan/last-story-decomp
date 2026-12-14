#include "Event/ActionGameSetting.h"

extern Event::GameSettingState* lbl_8087EFA8;
extern float lbl_80887EB4;

namespace Event {
int ActionGameSetting::vfunc0(GameSettingParam* param, int mode) {
    (void)param;
    (void)mode;
    return 0;
}

int ActionGameSetting::vfunc1(GameSettingParam* param, int mode) {
    switch (mode) {
    case 0: {
        GameSettingEntry* entry = param->mCount > 0 ? &param->mEntries[0] : 0;
        GameSettingState* state = lbl_8087EFA8;
        float value = entry->mValue;
        if (state != 0) {
            state->mValue = value;
        }
        break;
    }
    case 3:
    case 4: {
        GameSettingState* state = lbl_8087EFA8;
        if (state != 0) {
            state->mValue = lbl_80887EB4;
        }
        break;
    }
    }
    return 0;
}
}  // namespace Event
