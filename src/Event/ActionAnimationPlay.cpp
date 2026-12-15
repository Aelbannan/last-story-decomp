#include "Event/ActionAnimationPlay.h"

struct AnimationPlayGlobal;

extern "C" void fn_805381A4(Event::AnimationPlayParam* param);
extern "C" Event::AnimationPlayRoot* fn_805381CC(Event::AnimationPlayParam* param);
extern "C" int fn_800A58D0(AnimationPlayGlobal* global, int value);
extern "C" int fn_800DC6B4(const char* value);
extern "C" void fn_801FECE0(Event::AnimationPlaySub* sub, int value, float amount);
extern AnimationPlayGlobal* lbl_8087EF70;
extern char lbl_8075FAF8[];

namespace Event {

static inline AnimationPlayEntry* GetEntry(AnimationPlayParam* param, int index) {
    return param->mCount > index ? &param->mEntries[index] : 0;
}

int ActionAnimationPlay::vfunc0(AnimationPlayParam* param) {
    fn_805381A4(param);
    AnimationPlayRoot* root = fn_805381CC(param);
    int entry0 = GetEntry(param, 0)->mValue;
    AnimationPlayItem* found;
    for (int i = 0; i < root->mItemCount; i++) {
        found = &root->mItems[i];
        if (entry0 != found->mId) {
            continue;
        }
        goto matched;
    }
    found = 0;

matched:
    if (found->mState == 1) {
        AnimationPlayGlobal* global = lbl_8087EF70;
        AnimationPlayObject* obj = found->mObject;
        if (global != 0) {
            int result = fn_800A58D0(global, 0);
            float amount = result == 0 ? lbl_80887EB8 : lbl_80887EB4;
            int id = fn_800DC6B4(lbl_8075FAF8 + 9);
            fn_801FECE0(&obj->mSub, id, amount);
        }
    }
    return 0;
}

int ActionAnimationPlay::vfunc1(AnimationPlayParam* param, int mode) {
    switch (mode) {
    case 0: {
        fn_805381A4(param);
        AnimationPlayRoot* root = fn_805381CC(param);
        int entry0 = GetEntry(param, 0)->mValue;
        float value1 = GetEntry(param, 1)->mFloatValue;
        int entry2 = GetEntry(param, 2)->mValue;
        AnimationPlayItem* found;
        for (int i = 0; i < root->mItemCount; i++) {
            found = &root->mItems[i];
            if (entry0 != found->mId) {
                continue;
            }
            goto matched0;
        }
        found = 0;

    matched0:
        if (found->mState == 1) {
            AnimationPlayObject* obj = found->mObject;
            if ((obj->mFlags & 4) == 4) {
                obj->mFlags &= ~4;
            }
            if (value1 >= lbl_80887EB8) {
                obj->mSub.field100 = lbl_80887EB8;
            } else {
                obj->mSub.field100 = obj->mSub.fieldA0;
            }
            obj->mSub.field104 = value1;
            obj->mSub.fieldFC = (obj->mSub.fieldFC & ~0x10000000) | ((entry2 << 28) & 0x10000000);
        }
        break;
    }
    case 3:
    case 4: {
        fn_805381A4(param);
        AnimationPlayRoot* root = fn_805381CC(param);
        int entry0 = GetEntry(param, 0)->mValue;
        AnimationPlayItem* found;
        for (int i = 0; i < root->mItemCount; i++) {
            found = &root->mItems[i];
            if (entry0 != found->mId) {
                continue;
            }
            goto matched1;
        }
        found = 0;

    matched1:
        if (found->mState == 1) {
            AnimationPlayObject* obj = found->mObject;
            if ((obj->mFlags & 4) != 4) {
                obj->mFlags |= 4;
            }
        }
        break;
    }
    default:
        break;
    }
    return 0;
}
}  // namespace Event
