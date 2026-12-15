#include "AI/Script/CharaAiW29.h"

extern "C" float fn_8001AD80(AiVecObject*, AiVecObject*);

namespace AI {
namespace Script {

class AI_fr_follow_player : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc03();
    virtual int VFunc06();
};

int AI_fr_follow_player::VFunc00() {
    int value80 = lbl_807C68C0.mValue80;
    int args[4];
    lbl_807C6A40.mValue18 = lbl_807C68C0.mValue7C;
    lbl_807C6A40.mValue1C = 1;
    lbl_807C6A40.mFlag0 = 1;
    args[3] = 0;
    args[2] = 0;
    args[1] = 0;
    args[0] = value80;
    fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
    return 3;
}

int AI_fr_follow_player::VFunc03() {
    int savedValue = lbl_807C6A40.mValue18;
    int args[4];
    args[3] = 0;
    args[2] = 0;
    args[1] = savedValue;
    args[0] = lbl_807C6B30.mValue0;
    fn_8001AEDC(0xD, &args[0], &args[1], &args[2], &args[3]);
    lbl_807C6A40.mFlag0 = 1;
    return 6;
}

int AI_fr_follow_player::VFunc06() {
    AiScriptContextB* context = &lbl_807C68C0;
    int result = -1;
    if (context->mValue8 != 0) {
        AiVecObject* obj270 = context->mObj270;
        AiVecObject* obj0 = context->mObj0;
        int distance;
        if (obj270 == 0 || obj0 == 0) {
            distance = 0;
        } else {
            distance = (int)fn_8001AD80(obj270, obj0);
        }
        if ((float)distance > (float)context->mValue7C * 1.2f) {
            context->mSub180.mFlag0 = 1;
            result = 3;
        }
    }
    return result;
}

}  // namespace Script
}  // namespace AI
