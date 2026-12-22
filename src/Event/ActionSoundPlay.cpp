#include "Event/ActionSoundPlay.h"

extern "C" int strlen(const char* str);
extern "C" int memcmp(const char* lhs, const char* rhs, int length);
extern "C" void fn_800CB360(Event::SoundPlayLocal* local);
extern "C" void fn_800CB404(Event::SoundPlayLocal* local, Event::SoundPlayCounter* counter);
extern "C" void fn_800CB440(Event::SoundPlayLocal* local, Event::SoundPlayLocal* other);
extern "C" Event::SoundPlayRoot* fn_805381CC(Event::SoundPlayParam* param);
extern "C" float fn_805393A8(Event::SoundPlayParam* param, int volume);
extern "C" float fn_8053A2EC(Event::SoundPlayParam* param);
extern "C" void fn_800CB5B4(Event::SoundPlayLocal* local, int index, float amount);
extern "C" void DestroyPlayEffectSub__3gmkFPQ23gmk13PlayEffectSubi(Event::SoundPlayLocal* local, int index);
extern "C" void fn_805381A4(Event::SoundPlayParam* param);
extern "C" void fn_805384D0(Event::SoundPlayLocal* local, Event::SoundPlayParam* param, int value);
extern "C" int fn_805A38F4(const char* name, int value0, int value1);
extern "C" void fn_800C344C(Event::SoundPlayLocal* local, const char* name, float amount, Event::SoundPlayLocal* other, int value0, int value1);
extern "C" void fn_800C31F4(Event::SoundPlayLocal* local, const char* name, float amount, int value0, int value1);
extern "C" void fn_800CB654(Event::SoundPlayLocal* local, float amount0, float amount1, float amount2);
extern "C" void fn_800CB518(Event::SoundPlayLocal* local);
extern "C" void fn_800CB668(Event::SoundPlayLocal* local, int value);
extern "C" void fn_800CB688(Event::SoundPlayLocal* local, int value, float amount);
extern "C" void fn_800CB5C8(Event::SoundPlayLocal* local, int value, int flag);
extern "C" unsigned int fn_80049B74(Event::SoundPlayGlobalEE90* global, const char* name);
extern "C" void fn_805A2FD8(Event::SoundPlayGlobalF9F0* global);
extern "C" void fn_80538DC8(Event::SoundPlayParam* param, int value);
extern Event::SoundPlayGlobal540* lbl_8087F540;
extern Event::SoundPlayGlobalF9F0* lbl_8087F9F0;
extern Event::SoundPlayGlobalEE90* instance___Q23atn11AudioDevice;
extern Event::SoundPlayGlobalEFE8* lbl_8087EFE8;
extern float lbl_80887EB8;
extern char lbl_8075FAF8[];

namespace Event {
static SoundPlayEntry* GetEntry(SoundPlayParam* param, int index) {
    return param->mCount > index ? &param->mEntries[index] : 0;
}

static const int& MinLengthValue(const int& a, const int& b) {
    return a < b ? a : b;
}

static inline int CompareName(const SoundPlayString& name, const char* other) {
    int otherLength = strlen(other);
    int thisLength = name.length();
    int minLength = MinLengthValue(thisLength, name.length());
    int result = memcmp(name.c_str(), other, MinLengthValue(otherLength, minLength));
    if (result == 0) {
        if (minLength < otherLength) {
            result = -1;
        } else if (minLength > otherLength) {
            result = 1;
        } else {
            result = 0;
        }
    }
    return result;
}

int ActionSoundPlay::vfunc1(SoundPlayParam* param, int mode) {
    switch (mode) {
    case 0: {
        SoundPlayCounter* result = 0;
        if (lbl_8087F540->mFieldC4 == 0) {
            fn_805381A4(param);
            SoundPlayRoot* root = fn_805381CC(param);
            int entry0 = GetEntry(param, 0)->mValue;
            SoundPlayItem* found;
            for (int i = 0; i < root->mItemCount; i++) {
                found = &root->mItems[i];
                if (entry0 == found->mId) {
                    break;
                }
                found = 0;
            }
            int entry1 = GetEntry(param, 1)->mValue;
            SoundPlayLocal local2;
            fn_805384D0(&local2, param, 2);
            float entry7 = GetEntry(param, 7)->mFloatValue;
            float entry8 = GetEntry(param, 8)->mFloatValue;
            float entry9 = GetEntry(param, 9)->mFloatValue;
            int entry10 = GetEntry(param, 10)->mValue;
            int entry11 = GetEntry(param, 11)->mValue;
            if (found != 0) {
                if (CompareName(found->mName, lbl_8075FAF8 + 0x19) == 0) {
                    if (lbl_8087F9F0 != 0) {
                        lbl_8087F9F0->mFieldF4 = param->mField18;
                        fn_805A2FD8(lbl_8087F9F0);
                        lbl_8087F9F0->mFieldF4 = 0;
                    }
                } else if (CompareName(found->mName, lbl_8075FAF8 + 0x23) == 0) {
                    if (lbl_8087F9F0 != 0) {
                        lbl_8087F9F0->mFieldF4 = param->mField1C;
                        fn_805A2FD8(lbl_8087F9F0);
                        lbl_8087F9F0->mFieldF4 = 0;
                    }
                } else {
                    unsigned int hashValue = 0;
                    if (instance___Q23atn11AudioDevice != 0) {
                        hashValue = fn_80049B74(instance___Q23atn11AudioDevice, found->mName.c_str());
                    }
                    if (hashValue != 0 && fn_80049B74(instance___Q23atn11AudioDevice, lbl_8075FAF8 + 0x2D) == hashValue) {
                        lbl_8087EFE8->mField34D0 = 5;
                    } else if (hashValue != 0 && fn_80049B74(instance___Q23atn11AudioDevice, lbl_8075FAF8 + 0x3B) == hashValue) {
                        lbl_8087EFE8->mField34D0 = 5;
                    } else {
                        lbl_8087EFE8->mField34D0 = 3;
                    }
                    SoundPlayLocal local;
                    fn_800CB360(&local);
                    if (fn_805A38F4(found->mName.c_str(), 3, 0) != 0) {
                        if (entry1 != 0) {
                            SoundPlayLocal tmp;
                            fn_800C344C(&tmp, found->mName.c_str(), entry7, &local2, 0, -1);
                            fn_800CB440(&local, &tmp);
                            DestroyPlayEffectSub__3gmkFPQ23gmk13PlayEffectSubi(&tmp, -1);
                            fn_800CB654(&local, entry8, lbl_80887EB8, lbl_80887EB8);
                        } else {
                            SoundPlayLocal tmp;
                            fn_800C31F4(&tmp, found->mName.c_str(), entry7, 0, -1);
                            fn_800CB440(&local, &tmp);
                            DestroyPlayEffectSub__3gmkFPQ23gmk13PlayEffectSubi(&tmp, -1);
                        }
                    }
                    lbl_8087EFE8->mField34D0 = 0;
                    if (param->mField18 > 0) {
                        fn_800CB518(&local);
                    }
                    if (entry11 != 0) {
                        fn_800CB668(&local, 2);
                    }
                    fn_800CB688(&local, 0, entry9);
                    if (entry10 == 0) {
                        result = local.mCounter;
                        if (result != 0) {
                            result->mCount++;
                        }
                    }
                    DestroyPlayEffectSub__3gmkFPQ23gmk13PlayEffectSubi(&local, -1);
                }
            }
        }
        param->mField38 = result;
        break;
    }
    case 2: {
        int entry10 = GetEntry(param, 10)->mValue;
        int result = 0;
        if (entry10 == 0 && param->mField38 != 0) {
            result = 1;
        }
        if (result != 0) {
            SoundPlayLocal local;
            fn_800CB360(&local);
            fn_800CB404(&local, param->mField38);
            local.mCounter->mCount--;
            fn_800CB5C8(&local, param->mField1C, 0);
            DestroyPlayEffectSub__3gmkFPQ23gmk13PlayEffectSubi(&local, -1);
        }
        break;
    }
    case 6: {
        SoundPlayRoot* root = fn_805381CC(param);
        int entry2 = GetEntry(param, 2)->mValue;
        SoundPlayItem6* found;
        for (int i = 0; i < root->mItemCount168; i++) {
            found = &root->mItems164[i];
            if (entry2 == found->mId) {
                break;
            }
            found = 0;
        }
        if (found->mField20 == 6) {
            fn_80538DC8(param, 4);
        }
        break;
    }
    default:
        break;
    }
    return 0;
}

int ActionSoundPlay::vfunc0(SoundPlayParam* param, int mode) {
    (void)mode;
    if (param->mField38 != 0) {
        SoundPlayLocal local;
        fn_800CB360(&local);
        fn_800CB404(&local, param->mField38);
        local.mCounter->mCount--;
        SoundPlayRoot* root = fn_805381CC(param);
        int volume = (int)root->mFloat198;
        float entry7 = GetEntry(param, 7)->mFloatValue;
        fn_805393A8(param, volume);
        float amount = fn_8053A2EC(param);
        fn_800CB5B4(&local, 0, entry7 * amount);
        DestroyPlayEffectSub__3gmkFPQ23gmk13PlayEffectSubi(&local, -1);
    }
    return 0;
}
}  // namespace Event
