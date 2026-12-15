#include "AI/Script/CharaAiW29.h"

extern "C" float fn_8001AD80(AiVecObject*, AiVecObject*);
extern "C" float fn_8001ADE8(int, AiVecObject*);

namespace AI {
namespace Script {

class AI_np_type005 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc03();
    virtual int VFunc06();
};

int AI_np_type005::VFunc00() {
    lbl_807C6A40.mValue18 = 30;
    lbl_807C6A40.mValue1C = 100;
    lbl_807C6A40.mValue20 = 400;
    lbl_807C6A40.mFlag0 = 1;
    return 3;
}

int AI_np_type005::VFunc03() {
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
    if (distance < sub->mValue1C) {
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = sub->mValue18;
        args[0] = (int)context->mObj270;
        fn_8001AEDC(0xD, &args[0], &args[1], &args[2], &args[3]);
        sub->mFlag0 = 1;
        return 6;
    }
    return -1;
}

int AI_np_type005::VFunc06() {
    AiVecObject* obj0 = lbl_807C68C0.mObj0;
    int distance;
    if (obj0 == 0) {
        distance = 0;
    } else {
        distance = (int)fn_8001ADE8(2, obj0);
    }
    if (distance > lbl_807C6A40.mValue20) {
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 10;
        args[0] = 2;
        fn_8001AEDC(0xC, &args[0], &args[1], &args[2], &args[3]);
        lbl_807C6A40.mFlag0 = 1;
        return 3;
    }
    return -1;
}

}  // namespace Script
}  // namespace AI
