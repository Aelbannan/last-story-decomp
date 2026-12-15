#include "AI/Script/CharaAiW29.h"

namespace AI {
namespace Script {

class AI_em_monster_attack01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc08();
    virtual int VFunc14();
};

int AI_em_monster_attack01::VFunc00() {
    lbl_807C6A40.mValue1C = 15;
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_em_monster_attack01::VFunc01() {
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
    if (fn_8001BE00(lbl_807C68C0.mObj20) != 0) {
        if (lbl_807C68C0.mObj20 != 0) {
            int args[4];
            args[3] = 0;
            args[2] = 0;
            args[1] = 30;
            args[0] = (int)lbl_807C68C0.mObj20;
            fn_8001AEDC(3, &args[0], &args[1], &args[2], &args[3]);
        }
        lbl_807C6A40.mFlag0 = 1;
        return 6;
    }
    return -1;
}

int AI_em_monster_attack01::VFunc05() {
    int result;
    if (lbl_807C68C0.mFloat1C > (float)(lbl_807C68C0.mValue30 * 2)) {
        lbl_807C6A40.mFlag0 = 1;
        result = 6;
    } else if (lbl_807C68C0.mValue8 != 0) {
        int args[4];
        args[0] = 0;
        args[1] = 0;
        args[2] = 0;
        args[3] = 1;
        fn_8001AEDC(5, &args[3], &args[2], &args[1], &args[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 8;
    } else {
        result = -1;
    }
    if (result == 6) {
        if (lbl_807C68C0.mObj20 != 0) {
            int args[4];
            args[3] = 0;
            args[2] = 0;
            args[1] = 30;
            args[0] = (int)lbl_807C68C0.mObj20;
            fn_8001AEDC(3, &args[0], &args[1], &args[2], &args[3]);
        }
        lbl_807C6A40.mFlag0 = 1;
        return 6;
    }
    if (result == 8) {
        lbl_807C6A40.mFlag0 = 1;
        return 8;
    }
    return -1;
}

int AI_em_monster_attack01::VFunc06() {
    if (fn_8001BE00(lbl_807C68C0.mObj20) != 0) {
        if (lbl_807C68C0.mValue8 != 0) {
            int args[4];
            args[3] = 0;
            args[2] = 0;
            args[1] = lbl_807C6A40.mValue1C;
            args[0] = (int)lbl_807C68C0.mObj20;
            fn_8001AEDC(4, &args[0], &args[1], &args[2], &args[3]);
            lbl_807C6A40.mFlag0 = 1;
            return 5;
        }
        if (lbl_807C68C0.mValue0C < lbl_807C6A40.mValue18) {
            if (lbl_807C68C0.mFloat1C < (float)lbl_807C68C0.mValue30) {
                int args[4];
                args[3] = 0;
                args[2] = 0;
                args[1] = lbl_807C6A40.mValue1C;
                args[0] = (int)lbl_807C68C0.mObj20;
                fn_8001AEDC(4, &args[0], &args[1], &args[2], &args[3]);
                lbl_807C6A40.mFlag0 = 1;
                return 5;
            }
            return -1;
        }
        return -1;
    }
    int args[4];
    args[3] = 0;
    args[2] = 0;
    args[1] = 0;
    args[0] = 0;
    fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_em_monster_attack01::VFunc08() {
    int result;
    if (lbl_807C68C0.mValue8 != 0) {
        int center = lbl_807C68C0.mValue50;
        int range = lbl_807C68C0.mValue54;
        int minValue = center - range / 2;
        int maxValue = center + range / 2;
        int span = maxValue - minValue;
        if (span > 0) {
            minValue += rand() % span;
        }
        int args[4];
        args[0] = 0;
        args[1] = 0;
        args[2] = minValue;
        args[3] = (int)lbl_807C68C0.mObj20;
        fn_8001AEDC(4, &args[3], &args[2], &args[1], &args[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 5;
    } else {
        result = -1;
    }
    if (result == 5) {
        lbl_807C6A40.mFlag0 = 1;
        return 5;
    }
    return -1;
}

int AI_em_monster_attack01::VFunc14() {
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
