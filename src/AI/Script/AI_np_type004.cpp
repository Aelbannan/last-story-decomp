#include "AI/Script/CharaAiW29.h"

namespace AI {
namespace Script {

class AI_np_type004 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc03();
    virtual int VFunc06();
};

int AI_np_type004::VFunc00() {
    lbl_807C6A40.mValue18 = 0;
    lbl_807C6A40.mFlag0 = 1;
    return 3;
}

int AI_np_type004::VFunc03() {
    int savedValue = lbl_807C6A40.mValue18;
    int args[4];
    args[0] = fn_8001AEBC(0x12);
    args[3] = 0;
    args[2] = 0;
    args[1] = savedValue;
    fn_8001AEDC(0xD, &args[0], &args[1], &args[2], &args[3]);
    lbl_807C6A40.mFlag0 = 1;
    return 6;
}

int AI_np_type004::VFunc06() {
    lbl_807C6A40.mFlag0 = 1;
    return 3;
}

}  // namespace Script
}  // namespace AI
