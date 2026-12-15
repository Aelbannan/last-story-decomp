#include "AI/Script/CharaAiW29.h"

extern "C" float fn_8001AD80(AiVecObject*, AiVecObject*);
extern "C" int fn_8001A444(int);
extern "C" int fn_8001B4A4();
extern "C" int fn_8001B4CC(int);
extern "C" int fn_8001B508(AiVecObject*, int);
extern "C" unsigned char lbl_807307A0[];

namespace AI {
namespace Script {

class AI_np_approach_plus : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc03();
    virtual int VFunc06();
    virtual int VFunc11();
};

int AI_np_approach_plus::VFunc00() {
    lbl_807C6A40.mValue18 = 75;
    lbl_807C6A40.mValue1C = 0;
    lbl_807C6A40.mValue20 = 100;
    lbl_807C6A40.mValue24 = 10;
    lbl_807C6A40.mValue28 = 0;
    lbl_807C6A40.mValue2C = fn_8001B4A4();
    lbl_807C6A40.mValue30 = 300;
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_np_approach_plus::VFunc01() {
    AiScriptContextB* context = &lbl_807C68C0;
    AiScriptContextA* sub = &lbl_807C68C0.mSub180;
    int result = -1;
    if (sub->mValue18 < sub->mValue1C) {
        sub->mValue18 += 1;
        sub->mFlag0 = 1;
    } else if (fn_8001A444(2) >= sub->mValue28) {
        AiVecObject* obj0 = context->mObj0;
        AiVecObject* obj270 = context->mObj270;
        int distance;
        if (obj0 == 0 || obj270 == 0) {
            distance = 0;
        } else {
            distance = (int)fn_8001AD80(obj0, obj270);
        }
        if (distance < sub->mValue20) {
            AiVecObject* target = context->mObj270;
            int value24 = sub->mValue24;
            if (target != 0) {
                if (value24 != 0) {
                    int args[4];
                    args[0] = (int)target;
                    args[1] = value24;
                    args[2] = 0;
                    args[3] = 0;
                    fn_8001AEDC(0x12, &args[0], &args[1], &args[2], &args[3]);
                } else {
                    int args[4];
                    args[0] = (int)target;
                    args[1] = 30;
                    args[2] = 0;
                    args[3] = 0;
                    fn_8001AEDC(0x12, &args[0], &args[1], &args[2], &args[3]);
                }
            }
            sub->mFlag0 = 1;
            result = 6;
            fn_8001B4CC(0x32);
            sub->mValue18 = 0;
        }
    }
    return result;
}

int AI_np_approach_plus::VFunc03() {
    int result = -1;
    if (lbl_807C68C0.mValue8 != 0) {
        lbl_807C6A40.mValue18 = 0;
        lbl_807C6A40.mFlag0 = 1;
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = 1;
        result = 1;
        fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
    }
    return result;
}

int AI_np_approach_plus::VFunc06() {
    AiScriptContextB* context = &lbl_807C68C0;
    AiScriptContextA* sub = &lbl_807C68C0.mSub180;
    AiVecObject* obj0 = context->mObj0;
    AiVecObject* obj270 = context->mObj270;
    int distance;
    if (obj0 == 0 || obj270 == 0) {
        distance = 0;
    } else {
        distance = (int)fn_8001AD80(obj0, obj270);
    }
    int result = -1;
    if (distance < sub->mValue20 + 20) {
        sub->mValue18 += 1;
        if (context->mValue8 != 0) {
            int args[4];
            args[3] = 0;
            args[2] = 0;
            args[1] = 0;
            args[0] = 1;
            fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
            fn_8001B508(context->mObj270, (int)(lbl_807307A0 + 0x433));
            sub->mFlag0 = 1;
            result = 11;
        }
        return result;
    }
    sub->mFlag0 = 1;
    int args[4];
    args[3] = 0;
    args[2] = 0;
    args[1] = 0;
    args[0] = sub->mValue24;
    fn_8001AEDC(0x13, &args[0], &args[1], &args[2], &args[3]);
    result = 3;
    fn_8001B4CC(sub->mValue2C);
    return result;
}

int AI_np_approach_plus::VFunc11() {
    AiScriptContextA* sub = &lbl_807C68C0.mSub180;
    AiScriptContextB* context = &lbl_807C68C0;
    AiVecObject* obj0 = context->mObj0;
    AiVecObject* obj270 = context->mObj270;
    int distance;
    if (obj0 == 0 || obj270 == 0) {
        distance = 0;
    } else {
        distance = (int)fn_8001AD80(obj0, obj270);
    }
    int result;
    if (distance < sub->mValue20) {
        AiVecObject* target = context->mObj270;
        int value24 = sub->mValue24;
        sub->mValue18 += 1;
        if (target != 0) {
            if (value24 != 0) {
                int args[4];
                args[0] = (int)target;
                args[1] = value24;
                args[2] = 0;
                args[3] = 0;
                fn_8001AEDC(0x12, &args[0], &args[1], &args[2], &args[3]);
            } else {
                int args[4];
                args[0] = (int)target;
                args[1] = 30;
                args[2] = 0;
                args[3] = 0;
                fn_8001AEDC(0x12, &args[0], &args[1], &args[2], &args[3]);
            }
        }
        sub->mFlag0 = 1;
        result = 6;
        return result;
    }
    int args[4];
    args[0] = sub->mValue24;
    args[1] = 0;
    args[2] = 0;
    args[3] = 0;
    fn_8001AEDC(0x13, &args[0], &args[1], &args[2], &args[3]);
    sub->mFlag0 = 1;
    result = 3;
    fn_8001B4CC(sub->mValue2C);
    return result;
}

}  // namespace Script
}  // namespace AI
