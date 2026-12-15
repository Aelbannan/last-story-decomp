#include "Event/ActionMoviePlay.h"

extern "C" Event::MoviePlayRoot* fn_805381CC(Event::MoviePlayParam* param);
extern "C" void fn_8048E9E0(Event::MoviePlayGlobal540* global);
extern "C" void fn_8048E9A4(Event::MoviePlayGlobal540* global, Event::MoviePlayObject* object, int value);
extern "C" void fn_8048EC7C(Event::MoviePlayGlobal540* global);
extern "C" void fn_804881B8(Event::MoviePlayGlobal540* global, Event::MoviePlayRoot* root, float amount, const char* name, int value, int result, int flag0, int flag1, int flag2, int stackFlag0, int stackFlags);
extern "C" int fn_800CB4A4(int* value);
extern "C" int fn_803CE160(int value0, int value1, int value2);
extern "C" void fn_8004B1EC(Event::MoviePlayGlobal448Field* field, int value);
extern "C" void fn_80370B78(Event::MoviePlayGlobal430* global, int value, float amount, int value0, int value1);
extern "C" void fn_8053E8CC(Event::MoviePlayRoot* root, int value);
extern Event::MoviePlayGlobal540* lbl_8087F540;
extern Event::MoviePlayGlobal448* lbl_8087F448;
extern Event::MoviePlayGlobal0A8* lbl_8087F0A8;
extern Event::MoviePlayGlobal430* lbl_8087F430;
extern float lbl_80887EB8;
extern float lbl_80887EB4;
extern char lbl_8075FAF8[];

namespace Event {
static MoviePlayEntry* GetEntry(MoviePlayParam* param, int index) {
    return param->mCount > index ? &param->mEntries[index] : 0;
}

int ActionMoviePlay::vfunc0(MoviePlayParam* param, int mode) {
    (void)mode;
    MoviePlayRoot* root = fn_805381CC(param);
    int entry0 = GetEntry(param, 0)->mValue;
    MoviePlayItem* found;
    for (int i = 0; i < root->mItemCount; i++) {
        MoviePlayItem* item = &root->mItems[i];
        if (entry0 == item->mId) {
            found = item;
            goto matched0;
        }
    }
    found = 0;
matched0:
    MoviePlayGlobal540* global = lbl_8087F540;
    if (((global->mByte2404 >> 7) & 1) == 0) {
        bool greater = global->mFloatValue > lbl_80887EB8;
        if (greater) {
            return 3;
        }
        fn_8048E9E0(global);
        return 0;
    }
    if (found != 0) {
        MoviePlayObject* object = found->mSub->mObject;
        if (object != 0 && object->mState == 2) {
            vfunc1(param, 3);
        }
    }
    return 0;
}

int ActionMoviePlay::vfunc1(MoviePlayParam* param, int mode) {
    switch (mode) {
    case 0: {
        MoviePlayRoot* root = fn_805381CC(param);
        int entry0 = GetEntry(param, 0)->mValue;
        int entry2 = GetEntry(param, 2)->mValue;
        float entry3 = GetEntry(param, 3)->mFloatValue;
        MoviePlayItem* found;
        for (int i = 0; i < root->mItemCount; i++) {
            MoviePlayItem* item = &root->mItems[i];
            if (entry0 == item->mId) {
                found = item;
                goto matched1;
            }
        }
        found = 0;
    matched1:
        MoviePlayObject* object = found != 0 ? found->mSub->mObject : 0;
        if (object != 0) {
            if (entry2 != 0) {
                object->mFieldC = 1;
            } else {
                object->mFieldC = 0;
            }
            object->vfunc13(param->mField18, entry3);
            int result = 1;
            MoviePlayGlobal448* global448 = lbl_8087F448;
            if (global448 != 0) {
                int value = global448->mField84 != 0 ? global448->mFieldC4 : global448->mField8C;
                if (value > 0) {
                    MoviePlayGlobal448Field* field = global448->mField74;
                    if (field != 0 && field->mField8 != 0) {
                        if (fn_800CB4A4(&field->mField8) == 0 && fn_803CE160(0, 0, 0) == 0) {
                            result = 0;
                        }
                    }
                }
            }
            if (root->mField190 == 0x151F) {
                result = 0;
            }
            fn_804881B8(lbl_8087F540, root, lbl_80887EB4, lbl_8075FAF8 + 0x49, 10, result, 1, 1, 1, 1, 0x400000);
            if (root->mField190 == 0x5E6) {
                MoviePlayGlobal448* global448 = lbl_8087F448;
                if (global448 != 0) {
                    if (global448->mField74 != 0) {
                        fn_8004B1EC(global448->mField74, 0);
                    }
                    if (lbl_8087F448->mField78 != 0) {
                        fn_8004B1EC(lbl_8087F448->mField78, 0);
                    }
                }
            }
        }
        fn_8048E9A4(lbl_8087F540, object, 10);
        break;
    }
    case 2: {
        if (param->mField1C > 0) {
            MoviePlayRoot* root = fn_805381CC(param);
            int entry0 = GetEntry(param, 0)->mValue;
            MoviePlayItem* found;
            for (int i = 0; i < root->mItemCount; i++) {
                MoviePlayItem* item = &root->mItems[i];
                if (entry0 == item->mId) {
                    found = item;
                    goto matched2;
                }
            }
            found = 0;
        matched2:
            if (found != 0) {
                MoviePlayObject* object = found->mSub->mObject;
                if (object != 0) {
                    object->vfunc13(param->mField1C, lbl_80887EB8);
                }
            }
        }
        break;
    }
    case 3:
    case 4:
    case 5: {
        MoviePlayRoot* root = fn_805381CC(param);
        int entry0 = GetEntry(param, 0)->mValue;
        MoviePlayItem* found;
        for (int i = 0; i < root->mItemCount; i++) {
            MoviePlayItem* item = &root->mItems[i];
            if (entry0 == item->mId) {
                found = item;
                goto matched3;
            }
        }
        found = 0;
    matched3:
        if (found != 0) {
            MoviePlayObject* object = found->mSub->mObject;
            if (object != 0 && object->mState == 4) {
                object->mState = 1;
            }
        }
        fn_8048EC7C(lbl_8087F540);
        if (lbl_8087F0A8->mField194 != 0 && root->mField190 == 0x19D) {
            fn_80370B78(lbl_8087F430, -1, lbl_80887EB8, 0, 0);
            fn_8053E8CC(root, 11);
        } else {
            fn_8053E8CC(root, 13);
        }
        break;
    }
    default:
        break;
    }
    return 0;
}
}  // namespace Event
