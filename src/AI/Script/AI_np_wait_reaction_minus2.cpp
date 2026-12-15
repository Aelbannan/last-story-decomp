#include "AI/Script/CharaAiW29.h"

extern "C" float fn_8001AD80(AiVecObject*, AiVecObject*);
extern "C" int fn_8001A444(int);
extern "C" int fn_8001B508(AiVecObject*, int);
extern "C" unsigned char lbl_807307A0[];

namespace AI {
namespace Script {

class AI_np_wait_reaction_minus2 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc11();
};

int AI_np_wait_reaction_minus2::VFunc00() {
    lbl_807C6A40.mValue18 = 0;
    lbl_807C6A40.mValue1C = 0;
    lbl_807C6A40.mValue20 = lbl_807C68C0.mValue80;
    lbl_807C6A40.mValue24 = 0;
    lbl_807C6A40.mValue28 = lbl_807C68C0.mValue7C;
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_np_wait_reaction_minus2::VFunc01() {
    AiScriptContextB* context = &lbl_807C68C0;
    AiScriptContextA* sub = &context->mSub180;
    int result = -1;
    if (sub->mValue18 < sub->mValue1C) {
        sub->mValue18 += 1;
        sub->mFlag0 = 1;
        return result;
    }
    if (fn_8001A444(2) < sub->mValue28) {
        return result;
    }
    AiVecObject* obj0 = context->mObj0;
    AiVecObject* obj270 = context->mObj270;
    int distance;
    if (obj0 == 0 || obj270 == 0) {
        distance = 0;
    } else {
        distance = (int)fn_8001AD80(obj0, obj270);
    }
    if (distance < sub->mValue20) {
        sub->mValue18 = 0;
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = 2;
        fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
        if (sub->mValue24 == 0) {
            fn_8001B508(context->mObj270, (int)(lbl_807307A0 + 0x444));
            sub->mValue24 = 1;
        } else {
            fn_8001B508(context->mObj270, (int)(lbl_807307A0 + 0x44C));
            sub->mValue24 = 0;
        }
        sub->mFlag0 = 1;
        result = 11;
    }
    return result;
}

int AI_np_wait_reaction_minus2::VFunc11() {
    AiScriptContextB* context = &lbl_807C68C0;
    AiScriptContextA* sub = &context->mSub180;
    AiVecObject* obj0 = context->mObj0;
    AiVecObject* obj270 = context->mObj270;
    int distance;
    if (obj0 == 0 || obj270 == 0) {
        distance = 0;
    } else {
        distance = (int)fn_8001AD80(obj0, obj270);
    }
    if (distance < sub->mValue20 && fn_8001A444(2) <= sub->mValue28) {
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = 2;
        fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
        if (sub->mValue24 == 0) {
            fn_8001B508(context->mObj270, (int)(lbl_807307A0 + 0x444));
            sub->mValue24 = 1;
        } else {
            fn_8001B508(context->mObj270, (int)(lbl_807307A0 + 0x44C));
            sub->mValue24 = 0;
        }
        sub->mFlag0 = 1;
        return 11;
    }
    int args[4];
    args[3] = 0;
    args[2] = 0;
    args[1] = 0;
    args[0] = 2;
    fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
    int args2[4];
    args2[3] = 0;
    args2[2] = 0;
    args2[1] = 0;
    args2[0] = 10;
    fn_8001AEDC(0x13, &args2[0], &args2[1], &args2[2], &args2[3]);
    sub->mFlag0 = 1;
    return 1;
}

}  // namespace Script
}  // namespace AI
