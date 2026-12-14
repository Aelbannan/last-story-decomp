#include "AI/Script/CharaAiW29.h"

namespace AI {
namespace Script {

class AI_np_follow_player : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc03();
    virtual int VFunc06();
};

int AI_np_follow_player::VFunc00() {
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

int AI_np_follow_player::VFunc03() {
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

int AI_np_follow_player::VFunc06() {
    lbl_807C6A40.mFlag0 = 1;
    return 3;
}

}  // namespace Script
}  // namespace AI
