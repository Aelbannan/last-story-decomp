#include "AI/Script/CharaAiW29.h"

extern "C" int fn_8001BEB0(AiVecObject*);
extern "C" int fn_8003D084(AiVecObject*);
extern "C" int fn_8003D3F8();

namespace AI {
namespace Script {

class AI_fr_magic_pick01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

int AI_fr_magic_pick01::VFunc00() {
    if (fn_8001BEB0(lbl_807C68C0.mObj0) != 0) {
        lbl_807C6A40.mFlag0 = 1;
        return 7;
    }
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_fr_magic_pick01::VFunc01() {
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
    if (lbl_807C68C0.mValue8 != 0) {
    if (fn_8001BE00(lbl_807C68C0.mObj20) != 0) {
    int argsSecond[4];
    int argsFirst[4];
    int state = fn_8003D084(lbl_807C68C0.mObj20);
    if (state == 4) {
        argsFirst[0] = 0;
        argsFirst[1] = 0;
        argsFirst[2] = 0;
        argsFirst[3] = lbl_807C68C0.mValue64;
        fn_8001AEDC(2, &argsFirst[3], &argsFirst[2], &argsFirst[1], &argsFirst[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 4;
    } else if (state == 1) {
        argsSecond[0] = 0;
        argsSecond[1] = 0;
        argsSecond[2] = 0;
        argsSecond[3] = 15;
        fn_8001AEDC(0, &argsSecond[3], &argsSecond[2], &argsSecond[1], &argsSecond[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 1;
    } else {
        result = -1;
    }
    if (result == 1) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    if (result == 4) {
        lbl_807C6A40.mFlag0 = 1;
        return 4;
    }
    int state2 = fn_8003D3F8();
    if (state2 == 9) {
        lbl_807C6A40.mFlag0 = 1;
        return 9;
    }
    if (state2 == 4) {
        lbl_807C6A40.mFlag0 = 1;
        return 4;
    }
    if (state2 == 6) {
        lbl_807C6A40.mFlag0 = 1;
        return 6;
    }
    return -1;
    }
    return -1;
    }
    return -1;
}

int AI_fr_magic_pick01::VFunc04() {
    int result;
    if (lbl_807C68C0.mValue8 != 0) {
        int center = lbl_807C68C0.mValue48;
        int range = lbl_807C68C0.mValue4C;
        int minValue = center - range / 2;
        int maxValue = center + range / 2;
        int span = maxValue - minValue;
        if (span > 0) {
            minValue += rand() % span;
        }
        int args[4];
        args[0] = 0;
        args[1] = 0;
        args[2] = 0;
        args[3] = minValue;
        fn_8001AEDC(0, &args[3], &args[2], &args[1], &args[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 7;
    } else {
        result = -1;
    }
    if (result == 7) {
        lbl_807C6A40.mFlag0 = 1;
        return 7;
    }
    return -1;
}

int AI_fr_magic_pick01::VFunc06() {
    int argsState1[4];
    int argsState4[4];
    int argsFn0[4];
    int argsFn7[4];
    int result;
    int state = fn_8003D084(lbl_807C68C0.mObj20);
    if (state == 4) {
        argsState4[0] = 0;
        argsState4[1] = 0;
        argsState4[2] = 0;
        argsState4[3] = lbl_807C68C0.mValue64;
        fn_8001AEDC(2, &argsState4[3], &argsState4[2], &argsState4[1], &argsState4[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 4;
    } else if (state == 1) {
        argsState1[0] = 0;
        argsState1[1] = 0;
        argsState1[2] = 0;
        argsState1[3] = 15;
        fn_8001AEDC(0, &argsState1[3], &argsState1[2], &argsState1[1], &argsState1[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 1;
    } else {
        result = -1;
    }
    if (result == 4) {
        lbl_807C6A40.mFlag0 = 1;
        return 4;
    }
    if (result == 1) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    if (fn_8001BE00(lbl_807C68C0.mObj20) != 0) {
        if (lbl_807C68C0.mValue8 != 0) {
            argsFn7[0] = 0;
            argsFn7[1] = 0;
            argsFn7[2] = 0;
            argsFn7[3] = 0;
            fn_8001AEDC(7, &argsFn7[3], &argsFn7[2], &argsFn7[1], &argsFn7[0]);
            lbl_807C6A40.mFlag0 = 1;
            result = 9;
        } else {
            result = -1;
        }
    } else {
        argsFn0[0] = 0;
        argsFn0[1] = 0;
        argsFn0[2] = 0;
        argsFn0[3] = 0;
        fn_8001AEDC(0, &argsFn0[3], &argsFn0[2], &argsFn0[1], &argsFn0[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 1;
    }
    if (result == 6) {
        int state2 = fn_8003D3F8();
        if (state2 == 9) {
            lbl_807C6A40.mFlag0 = 1;
            return 9;
        }
        if (state2 == 4) {
            lbl_807C6A40.mFlag0 = 1;
            return 4;
        }
        if (state2 == 6) {
            lbl_807C6A40.mFlag0 = 1;
            return 6;
        }
        return -1;
    }
    if (result == 9) {
        lbl_807C6A40.mFlag0 = 1;
        return 9;
    }
    if (result == 1) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    return -1;
}

int AI_fr_magic_pick01::VFunc07() {
    int result;
    int state = fn_8003D084(lbl_807C68C0.mObj20);
    if (state == 4) {
        int args[4];
        args[0] = 0;
        args[1] = 0;
        args[2] = 0;
        args[3] = lbl_807C68C0.mValue64;
        fn_8001AEDC(2, &args[3], &args[2], &args[1], &args[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 4;
    } else if (state == 1) {
        int args[4];
        args[0] = 0;
        args[1] = 0;
        args[2] = 0;
        args[3] = 15;
        fn_8001AEDC(0, &args[3], &args[2], &args[1], &args[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 1;
    } else {
        result = -1;
    }
    if (result == 4) {
        lbl_807C6A40.mFlag0 = 1;
        return 4;
    }
    if (result == 1) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    if (lbl_807C68C0.mValue8 == 0) {
        result = -1;
    } else if (lbl_807C68C0.mFloat1C > (float)lbl_807C68C0.mPad38[3]) {
        if (lbl_807C68C0.mObj20 != 0) {
            int args[4];
            args[0] = 0;
            args[1] = 0;
            args[2] = 30;
            args[3] = (int)lbl_807C68C0.mObj20;
            fn_8001AEDC(3, &args[3], &args[2], &args[1], &args[0]);
        }
        lbl_807C6A40.mFlag0 = 1;
        result = 6;
    } else {
        int args[4];
        args[0] = 0;
        args[1] = 0;
        args[2] = 0;
        args[3] = 0;
        fn_8001AEDC(7, &args[3], &args[2], &args[1], &args[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 9;
    }
    if (result == 9) {
        lbl_807C6A40.mFlag0 = 1;
        return 9;
    }
    if (result == 6) {
        int state2 = fn_8003D3F8();
        if (state2 == 6) {
            lbl_807C6A40.mFlag0 = 1;
            return 6;
        }
        if (state2 == 4) {
            lbl_807C6A40.mFlag0 = 1;
            return 4;
        }
        if (state2 == 9) {
            lbl_807C6A40.mFlag0 = 1;
            return 9;
        }
        return -1;
    }
    return -1;
}

int AI_fr_magic_pick01::VFunc09() {
    int result;
    if (lbl_807C68C0.mValue8 != 0) {
        int center = lbl_807C68C0.mValue48;
        int range = lbl_807C68C0.mValue4C;
        int minValue = center - range / 2;
        int maxValue = center + range / 2;
        int span = maxValue - minValue;
        if (span > 0) {
            minValue += rand() % span;
        }
        int args[4];
        args[0] = 0;
        args[1] = 0;
        args[2] = 0;
        args[3] = minValue;
        fn_8001AEDC(0, &args[3], &args[2], &args[1], &args[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 7;
    } else {
        result = -1;
    }
    if (result == 7) {
        lbl_807C6A40.mFlag0 = 1;
        return 7;
    }
    return -1;
}

int AI_fr_magic_pick01::VFunc14() {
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
