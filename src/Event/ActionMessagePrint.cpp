#include "Event/ActionMessagePrint.h"

extern "C" Event::MessagePrintChain* fn_805381A4(Event::MessagePrintParam* param);
extern "C" Event::MessagePrintRoot* fn_805381CC(Event::MessagePrintParam* param);
extern "C" int fn_803B3B38(Event::MessagePrintRootSub* sub);
extern "C" void fn_803E3BE8(Event::MessagePrintGlobal490* global, int text, int diff, float value);
extern "C" void fn_8054154C(Event::MessagePrintRoot* root, int entry0, int text, int entry4, int entry5, int entry6, int flags, float posX, float posY, float pointX, float pointY);
extern Event::MessagePrintGlobal540* lbl_8087F540;
extern Event::MessagePrintGlobal490* lbl_8087F490;
extern Event::MessagePrintPoint lbl_807C8AB0[];
extern float lbl_80887ED0;
extern float lbl_80887EB8;

namespace Event {
static inline MessagePrintEntry* GetEntry(MessagePrintParam* param, int index) {
    return param->mCount > index ? &param->mEntries[index] : 0;
}

int ActionMessagePrint::vfunc0(MessagePrintParam* param, int mode) {
    (void)param;
    (void)mode;
    return 0;
}

int ActionMessagePrint::vfunc1(MessagePrintParam* param, int mode) {
    if (mode == 0 && lbl_8087F540->mState <= 0) {
        fn_805381A4(param);
        MessagePrintRoot* root = fn_805381CC(param);
        int entry0 = GetEntry(param, 0)->mValue;
        int entry4 = GetEntry(param, 4)->mValue;
        int entry5 = GetEntry(param, 5)->mValue;
        int entry6 = GetEntry(param, 6)->mValue;
        int entry7 = GetEntry(param, 7)->mValue;
        float pointX = lbl_80887ED0;
        float pointY = pointX;
        if ((unsigned int)entry4 <= 2) {
            pointX = lbl_807C8AB0[entry4].mX;
            pointY = lbl_807C8AB0[entry4].mY;
        }
        int text = fn_803B3B38(&root->mMessage);
        if (entry4 == 0 && entry5 == 0 && root->mStyle == 3) {
            MessagePrintGlobal490* global = lbl_8087F490;
            if (global != 0 && global->mState != 0) {
                fn_803E3BE8(global, text, param->mPosY - param->mPosX, lbl_80887EB8);
                return 0;
            }
        }
        int flags = entry7 == 0 ? 1 : 0x1000001;
        fn_8054154C(root, entry0, text, entry4, entry5, entry6, flags, (float)param->mPosX, (float)(param->mPosY - param->mPosX), pointX, pointY);
    }
    return 0;
}
}  // namespace Event
