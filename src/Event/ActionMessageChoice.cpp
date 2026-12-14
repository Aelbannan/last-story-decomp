#include "Event/ActionMessageChoice.h"

extern "C" Event::MessageChoiceChain* fn_805381A4(Event::MessageChoiceParam* param);
extern "C" Event::MessageChoiceRoot* fn_805381CC(Event::MessageChoiceParam* param);
extern "C" int fn_803B3B38(Event::MessageChoiceRootSub* sub, int value);
extern "C" void fn_803B58D8(Event::MessageChoiceMessage* message, int text);
extern "C" void fn_80541370(Event::MessageChoiceRoot* root, int value);
extern "C" void fn_803B57EC(Event::MessageChoiceMessage* message);
extern "C" int fn_803B4C24(Event::MessageChoiceSub* sub);
extern Event::MessageChoiceGlobal540* lbl_8087F540;

namespace Event {
static MessageChoiceEntry* GetEntry(MessageChoiceParam* param, int index) {
    return param->mCount > index ? &param->mEntries[index] : 0;
}

int ActionMessageChoice::vfunc0(MessageChoiceParam* param, int mode) {
    (void)mode;
    fn_805381A4(param);
    MessageChoiceMessage* message;
    MessageChoiceRoot* root = fn_805381CC(param);
    message = root->mMessage;
    if (fn_803B4C24(message->mSub) != 0) {
        int choices[3];
        choices[0] = GetEntry(param, 1)->mValue;
        choices[1] = GetEntry(param, 2)->mValue;
        choices[2] = GetEntry(param, 3)->mValue;
        int index = message->mSub->mIndex;
        if ((unsigned int)index <= 2) {
            fn_80541370(root, choices[index]);
        }
        fn_803B57EC(message);
    }
    return 0;
}

int ActionMessageChoice::vfunc1(MessageChoiceParam* param, int mode) {
    switch (mode) {
    case 0: {
        if (lbl_8087F540->mState <= 0) {
            fn_805381A4(param);
            MessageChoiceRoot* root = fn_805381CC(param);
            int entry0 = GetEntry(param, 0)->mValue;
            int text = fn_803B3B38(&root->mTextSub, entry0);
            fn_803B58D8(root->mMessage, text);
        }
        break;
    }
    case 3:
    case 4: {
        fn_805381A4(param);
        MessageChoiceRoot* root = fn_805381CC(param);
        int entry4 = GetEntry(param, 4)->mValue;
        fn_80541370(root, entry4);
        fn_803B57EC(root->mMessage);
        break;
    }
    }
    return 0;
}
}  // namespace Event
