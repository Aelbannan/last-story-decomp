#include "Event/ActionSoundPlay.h"

extern "C" void fn_800CB360(Event::SoundPlayLocal* local, Event::SoundPlayParam* param);
extern "C" void fn_800CB404(Event::SoundPlayLocal* local, int value);
extern "C" Event::SoundPlayRoot* fn_805381CC(Event::SoundPlayParam* param);
extern "C" float fn_805393A8(Event::SoundPlayParam* param, int volume);
extern "C" float fn_8053A2EC(Event::SoundPlayParam* param);
extern "C" void fn_800CB5B4(Event::SoundPlayLocal* local, int index, float amount);
extern "C" void fn_800CB3A0(Event::SoundPlayLocal* local, int index);

namespace Event {
static SoundPlayEntry* GetEntry(SoundPlayParam* param, int index) {
    return param->mCount > index ? &param->mEntries[index] : 0;
}

int ActionSoundPlay::vfunc0(SoundPlayParam* param, int mode) {
    (void)mode;
    if (param->mField38 != 0) {
        SoundPlayLocal local;
        fn_800CB360(&local, param);
        fn_800CB404(&local, param->mField38);
        local.mCounter->mCount--;
        SoundPlayRoot* root = fn_805381CC(param);
        int volume = (int)root->mFloat198;
        float entry7 = GetEntry(param, 7)->mFloatValue;
        fn_805393A8(param, volume);
        float amount = fn_8053A2EC(param);
        fn_800CB5B4(&local, 0, entry7 * amount);
        fn_800CB3A0(&local, -1);
    }
    return 0;
}

int ActionSoundPlay::vfunc1(SoundPlayParam* param, int mode) {
    (void)param;
    (void)mode;
    return 0;
}
}  // namespace Event
