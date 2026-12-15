#include "Event/ActionMultiAudio.h"

extern "C" Event::MultiAudioChain* fn_805381A4(Event::MultiAudioParam* param);
extern "C" Event::MultiAudioRoot* fn_805381CC(Event::MultiAudioParam* param);
extern "C" void fn_80488050(Event::MultiAudioGlobal540* global, Event::MultiAudioRoot* root, Event::MultiAudioParam* param);
extern "C" void fn_80488A74(Event::MultiAudioGlobal540* global, char* name, int value, float amount);
extern "C" void fn_80488D80(Event::MultiAudioGlobal540* global, int value);
extern "C" int fn_8004B0E4(Event::MultiAudioGlobalSub* sub);
extern Event::MultiAudioGlobal540* lbl_8087F540;

namespace Event {
static inline MultiAudioItem* FindItem(MultiAudioRoot* root, int id) {
    for (int i = 0; i < root->mItemCount; i++) {
        MultiAudioItem* item = &root->mItems[i];
        if (id == item->mId) {
            return item;
        }
    }
    return 0;
}

int ActionMultiAudio::vfunc1(MultiAudioParam* param, int mode) {
    switch (mode) {
    case 0: {
        if ((param->mCount > 0 ? &param->mEntries[0] : 0)->mValue == 0) {
            fn_805381A4(param);
            MultiAudioRoot* root = fn_805381CC(param);
            int entry1 = (param->mCount > 1 ? &param->mEntries[1] : 0)->mValue;
            float entry2 = (param->mCount > 2 ? &param->mEntries[2] : 0)->mFloatValue;
            MultiAudioItem* found = FindItem(root, entry1);
            if (found != 0) {
                fn_80488050(lbl_8087F540, root, param);
                int value = param->mField18 > 0 ? param->mField18 : 0x3C;
                if (lbl_8087F540->mFieldC4 == 0) {
                    char* name = (found->mName.mName.mFlags >> 31) == 0 ? found->mName.mName.mInline.mInline : found->mName.mPtr;
                    fn_80488A74(lbl_8087F540, name, value, entry2);
                }
            }
        }
        break;
    }
    case 3: {
        if ((param->mCount > 0 ? &param->mEntries[0] : 0)->mValue != 0) {
            fn_80488D80(lbl_8087F540, param->mField1C);
        }
        break;
    }
    default:
        break;
    }
    return 0;
}

int ActionMultiAudio::vfunc0(MultiAudioParam* param, int mode) {
    (void)mode;
    int result;
    if ((param->mCount > 0 ? &param->mEntries[0] : 0)->mValue == 0) {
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
}  // namespace Event
