#include "AI/Script/CharaAiW29.h"

extern "C" int fn_8001BEB0(AiVecObject*);
extern "C" int fn_8003D298(int, int);
extern "C" int fn_8003D3F8();

namespace AI {
namespace Script {

class AI_magic_guard01_2 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

int AI_magic_guard01_2::VFunc00() {
    int result = 1;
    lbl_807C6A40.mValue24 = 60;
    lbl_807C6A40.mValue28 = 100;
    lbl_807C6A40.mFlag0 = 1;
    if (fn_8001BEB0(lbl_807C68C0.mObj0) != 0) {
        result = 7;
    }
    return result;
}

int AI_magic_guard01_2::VFunc01() {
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
    int state = fn_8003D298(lbl_807C6A40.mValue24, lbl_807C6A40.mValue28);
    if (state == 10) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    if (state == 1) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    int state2 = fn_8003D3F8();
    if (state2 == 9) {
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = 1;
        fn_8001AEDC(7, &args[0], &args[1], &args[2], &args[3]);
        lbl_807C6A40.mFlag0 = 1;
        return 9;
    }
    if (state2 == 6) {
        lbl_807C6A40.mFlag0 = 1;
        return 6;
    }
    if (state2 == 4) {
        lbl_807C6A40.mFlag0 = 1;
        return 4;
    }
    return -1;
    }
    return -1;
    }
    return -1;
}

int AI_magic_guard01_2::VFunc04() {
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

int AI_magic_guard01_2::VFunc06() {
    int state = fn_8003D298(lbl_807C6A40.mValue24, lbl_807C6A40.mValue28);
    if (state == 10) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    if (state == 1) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    int argsFn0[4];
    int argsFn7[4];
    int argsResult9[4];
    int argsState9[4];
    int result;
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
    if (result == 9) {
        argsResult9[3] = 0;
        argsResult9[2] = 0;
        argsResult9[1] = 0;
        argsResult9[0] = 1;
        fn_8001AEDC(7, &argsResult9[0], &argsResult9[1], &argsResult9[2], &argsResult9[3]);
        lbl_807C6A40.mFlag0 = 1;
        return 9;
    }
    if (result == 6) {
        int state2 = fn_8003D3F8();
        if (state2 == 9) {
            argsState9[3] = 0;
            argsState9[2] = 0;
            argsState9[1] = 0;
            argsState9[0] = 1;
            fn_8001AEDC(7, &argsState9[0], &argsState9[1], &argsState9[2], &argsState9[3]);
            lbl_807C6A40.mFlag0 = 1;
            return 9;
        }
        if (state2 == 6) {
            lbl_807C6A40.mFlag0 = 1;
            return 6;
        }
        if (state2 == 4) {
            lbl_807C6A40.mFlag0 = 1;
            return 4;
        }
        return -1;
    }
    if (result == 1) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    return -1;
}

int AI_magic_guard01_2::VFunc07() {
    int state = fn_8003D298(lbl_807C6A40.mValue24, lbl_807C6A40.mValue28);
    if (state == 1) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    if (state == 10) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    int result;
    int argsElse[4];
    int argsCond[4];
    if (lbl_807C68C0.mValue8 != 0) {
        if (lbl_807C68C0.mFloat1C > (float)lbl_807C68C0.mPad38[3]) {
            if (lbl_807C68C0.mObj20 != 0) {
                argsCond[0] = 0;
                argsCond[1] = 0;
                argsCond[2] = 30;
                argsCond[3] = (int)lbl_807C68C0.mObj20;
                fn_8001AEDC(3, &argsCond[3], &argsCond[2], &argsCond[1], &argsCond[0]);
            }
            lbl_807C6A40.mFlag0 = 1;
            result = 6;
        } else {
            argsElse[0] = 0;
            argsElse[1] = 0;
            argsElse[2] = 0;
            argsElse[3] = 0;
            fn_8001AEDC(7, &argsElse[3], &argsElse[2], &argsElse[1], &argsElse[0]);
            lbl_807C6A40.mFlag0 = 1;
            result = 9;
        }
    } else {
        result = -1;
    }
    if (result == 9) {
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = 1;
        fn_8001AEDC(7, &args[0], &args[1], &args[2], &args[3]);
        lbl_807C6A40.mFlag0 = 1;
        return 9;
    }
    if (result == 6) {
        int state2 = fn_8003D3F8();
        if (state2 == 4) {
            lbl_807C6A40.mFlag0 = 1;
            return 4;
        }
        if (state2 == 9) {
            int args[4];
            args[3] = 0;
            args[2] = 0;
            args[1] = 0;
            args[0] = 1;
            fn_8001AEDC(7, &args[0], &args[1], &args[2], &args[3]);
            lbl_807C6A40.mFlag0 = 1;
            return 9;
        }
        if (state2 == 6) {
            lbl_807C6A40.mFlag0 = 1;
            return 6;
        }
        return -1;
    }
    return -1;
}

int AI_magic_guard01_2::VFunc09() {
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

int AI_magic_guard01_2::VFunc14() {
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
