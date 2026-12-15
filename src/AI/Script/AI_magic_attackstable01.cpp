#include "AI/Script/CharaAiW29.h"

extern "C" int fn_8001BC38(AiVecObject*, int);

namespace AI {
namespace Script {

class AI_magic_attackstable01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc09();
    virtual int VFunc14();
};

int AI_magic_attackstable01::VFunc00() {
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_magic_attackstable01::VFunc01() {
    int result;
    if (lbl_807C6A40.mValue10 >= 1) {
        result = -1;
    } else {
        lbl_807C6A40.mFlag0 = 1;
        result = 1;
    }
    if (result == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mObj20) == 0) {
        return -1;
    }
    if (lbl_807C68C0.mFloat1C >= (float)lbl_807C68C0.mPad34B[4]) {
        return -1;
    }
    if (fn_8001BC38(lbl_807C68C0.mObj0, 0) == 0) {
        return -1;
    }
    int args[4];
    args[3] = 0;
    args[2] = 0;
    args[1] = 0;
    args[0] = 0;
    fn_8001AEDC(7, &args[0], &args[1], &args[2], &args[3]);
    lbl_807C6A40.mFlag0 = 1;
    return 9;
}

int AI_magic_attackstable01::VFunc09() {
    if (lbl_807C68C0.mValue8 != 0) {
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = 15;
        fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    return -1;
}

int AI_magic_attackstable01::VFunc14() {
    int result;
    if (lbl_807C6A40.mValue10 >= 1) {
        result = -1;
    } else {
        lbl_807C6A40.mFlag0 = 1;
        result = 1;
    }
    if (result == 1) {
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = 0;
        fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    return -1;
}

}  // namespace Script
}  // namespace AI
