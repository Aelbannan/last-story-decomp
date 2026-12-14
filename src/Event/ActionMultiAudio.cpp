#include "Event/ActionMultiAudio.h"

extern "C" Event::MultiAudioChain* fn_805381A4(Event::MultiAudioParam* param);
extern "C" Event::MultiAudioRoot* fn_805381CC(Event::MultiAudioParam* param);
extern "C" void fn_80488050(Event::MultiAudioGlobal540* global, Event::MultiAudioRoot* root, Event::MultiAudioParam* param);
extern "C" void fn_80488A74(Event::MultiAudioGlobal540* global, char* name, int value, float amount);
extern "C" void fn_80488D80(Event::MultiAudioGlobal540* global, int value);
extern "C" int fn_8004B0E4(Event::MultiAudioGlobalSub* sub);
extern Event::MultiAudioGlobal540* lbl_8087F540;

namespace Event {
static MultiAudioEntry* GetEntry(MultiAudioParam* param, int index) {
    return param->mCount > index ? &param->mEntries[index] : 0;
}

int ActionMultiAudio::vfunc0(MultiAudioParam* param, int mode) {
    (void)mode;
    int result;
    if (GetEntry(param, 0)->mValue == 0) {
        MultiAudioGlobal540* global = lbl_8087F540;
        result = 0;
        if (global->mSub.mState != 0 && fn_8004B0E4(&global->mSub) != 0) {
            result = 1;
        }
        if (result != 0) {
            return 3;
        }
    }
    return 0;
}

int ActionMultiAudio::vfunc1(MultiAudioParam* param, int mode) {
    switch (mode) {
    case 0: {
        if (GetEntry(param, 0)->mValue == 0) {
            fn_805381A4(param);
            MultiAudioRoot* root = fn_805381CC(param);
            int entry1 = GetEntry(param, 1)->mValue;
            float entry2 = GetEntry(param, 2)->mFloatValue;
            MultiAudioItem* found = 0;
            for (int i = 0; i < root->mItemCount; i++) {
                MultiAudioItem* item = &root->mItems[i];
                if (item->mId == entry1) {
                    found = item;
                    break;
                }
            }
            if (found != 0) {
                MultiAudioGlobal540* global = lbl_8087F540;
                fn_80488050(global, root, param);
                int value = param->mField18 > 0 ? param->mField18 : 0x3C;
                if (global->mFieldC4 == 0) {
                    char* name = found->mName.mFlag >= 0 ? found->mName.mInline : found->mName.mPtr;
                    fn_80488A74(global, name, value, entry2);
                }
            }
        }
        break;
    }
    case 3: {
        if (GetEntry(param, 0)->mValue != 0) {
            fn_80488D80(lbl_8087F540, param->mField1C);
        }
        break;
    }
    default:
        break;
    }
    return 0;
}
}  // namespace Event
