#include "AI/Script/CharaAiW29.h"

extern "C" float fn_8001AD80(AiVecObject*, AiVecObject*);
extern "C" int fn_8001B5B4(AiVec3*, int);
extern "C" int fn_8001BA88(AiVecObject*, int, float, float, int, float, int);
extern "C" float lbl_80880798;
extern "C" float lbl_8088079C;
extern "C" float lbl_808807A0;
extern "C" float lbl_808807A4;
extern "C" float lbl_808807A8;
extern "C" unsigned char lbl_807307A0[];

namespace AI {
namespace Script {

class AI_np_type002 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc03();
    virtual int VFunc06();
};

int AI_np_type002::VFunc00() {
    lbl_807C6A40.mValue18 = rand() % 570 + 30;
    lbl_807C6A40.mValue1C = 200;
    lbl_807C6A40.mValue20 = 100;
    lbl_807C6A40.mValue24 = 15;
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_np_type002::VFunc01() {
    int result = -1;
    if (lbl_807C68C0.mValue8 != 0) {
        AiVec3 position;
        position.mX = lbl_807C68C0.mPosition10.mX;
        position.mY = lbl_807C68C0.mPosition10.mY;
        position.mZ = lbl_807C68C0.mPosition10.mZ;
        int found = fn_8001B5B4(&position, 0);
        int target = fn_8001BA88(lbl_807C68C0.mObj0, found, lbl_8088079C, lbl_808807A0, 1, lbl_80880798, -1);
        if (target <= 0) {
            target = fn_8001BA88(lbl_807C68C0.mObj0, found, lbl_808807A4, lbl_808807A8, 1, lbl_80880798, -1);
            if (target <= 0) {
                target = found;
            }
        }
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = target;
        fn_8001AEDC(1, &args[0], &args[1], &args[2], &args[3]);
        lbl_807C6A40.mFlag0 = 1;
        result = 3;
    }
    return result;
}

int AI_np_type002::VFunc03() {
    AiScriptContextB* context = &lbl_807C68C0;
    AiScriptContextA* sub = &context->mSub180;
    if (sub->mValue18 < sub->mValue1C) {
        sub->mValue18 += 1;
        sub->mFlag0 = 1;
        if (context->mValue8 == 0) {
            return -1;
        }
        AiVec3 position;
        position = context->mPosition10;
        int found = fn_8001B5B4(&position, 0);
        int target = fn_8001BA88(context->mObj0, found, lbl_8088079C, lbl_808807A0, 1, lbl_80880798, -1);
        if (target <= 0) {
            target = fn_8001BA88(context->mObj0, found, lbl_808807A4, lbl_808807A8, 1, lbl_80880798, -1);
            if (target <= 0) {
                target = found;
            }
        }
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = target;
        fn_8001AEDC(1, &args[0], &args[1], &args[2], &args[3]);
        return 3;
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
        sub->mFlag0 = 1;
        AiVecObject* target = context->mObj270;
        int value24 = sub->mValue24;
        if (target != 0) {
            int args[4];
            args[3] = 0;
            args[2] = 0;
            if (value24 != 0) {
                args[1] = value24;
            } else {
                args[1] = 30;
            }
            args[0] = (int)target;
            fn_8001AEDC(3, &args[0], &args[1], &args[2], &args[3]);
        }
        return 6;
    }
    sub->mValue18 -= 90;
    sub->mFlag0 = 1;
    if (context->mValue8 == 0) {
        return -1;
    }
    AiVec3 position;
    position = context->mPosition10;
    int found = fn_8001B5B4(&position, 0);
    int target = fn_8001BA88(context->mObj0, found, lbl_8088079C, lbl_808807A0, 1, lbl_80880798, -1);
    if (target <= 0) {
        target = fn_8001BA88(context->mObj0, found, lbl_808807A4, lbl_808807A8, 1, lbl_80880798, -1);
        if (target <= 0) {
            target = found;
        }
    }
    int args[4];
    args[3] = 0;
    args[2] = 0;
    args[1] = 0;
    args[0] = target;
    fn_8001AEDC(1, &args[0], &args[1], &args[2], &args[3]);
    return 3;
}

int AI_np_type002::VFunc06() {
    int result = -1;
    if (lbl_807C68C0.mValue8 != 0) {
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = (int)(lbl_807307A0 + 0x43B);
        fn_8001AEDC(0x14, &args[0], &args[1], &args[2], &args[3]);
        lbl_807C6A40.mFlag0 = 1;
        result = 1;
    }
    return result;
}

}  // namespace Script
}  // namespace AI
