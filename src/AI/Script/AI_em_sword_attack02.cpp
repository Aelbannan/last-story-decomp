#include "AI/Script/CharaAiW29.h"

extern "C" int fn_8001B634(AiVecObject*);
extern "C" int fn_8001BC38(AiVecObject*, int);
extern "C" int fn_8001BCB4(AiVecObject*, int);
extern "C" int fn_8001BEB0(AiVecObject*);
extern "C" int fn_8003DBA4();
extern "C" float lbl_80880798;

namespace AI {
namespace Script {

class AI_em_sword_attack02 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc14();
};

int AI_em_sword_attack02::VFunc00() {
    int result = 1;
    lbl_807C6A40.mValue18 = 90;
    lbl_807C6A40.mValue1C = 15;
    lbl_807C6A40.mFlag0 = 1;
    if (fn_8001BEB0(lbl_807C68C0.mObj0) != 0) {
        result = 7;
    }
    return result;
}

int AI_em_sword_attack02::VFunc01() {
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
        int state = fn_8003DBA4();
        if (state == 6) {
            lbl_807C6A40.mFlag0 = 1;
            return 6;
        }
        if (state == 4) {
            lbl_807C6A40.mFlag0 = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI_em_sword_attack02::VFunc04() {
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
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = minValue;
        fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
        lbl_807C6A40.mFlag0 = 1;
        return 7;
    }
    return -1;
}

int AI_em_sword_attack02::VFunc05() {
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
        int state = fn_8003DBA4();
        if (state == 4) {
            lbl_807C6A40.mFlag0 = 1;
            return 4;
        }
        if (state == 6) {
            lbl_807C6A40.mFlag0 = 1;
            return 6;
        }
        return -1;
    }
    if (result == 8) {
        if (rand() % 2 == 0) {
            if (fn_8001BCB4(lbl_807C68C0.mObj0, lbl_807C6A40.mValue3C) != 0) {
                if (fn_8001BC38(lbl_807C68C0.mObj0, lbl_807C6A40.mValue3C) != 0) {
                    int args[4];
                    args[3] = 0;
                    args[2] = 0;
                    args[1] = (int)lbl_807C68C0.mObj20;
                    args[0] = lbl_807C6A40.mValue3C;
                    fn_8001AEDC(7, &args[0], &args[1], &args[2], &args[3]);
                    lbl_807C6A40.mFlag0 = 1;
                    lbl_807C6A40.mValue3C = lbl_807C6A40.mValue3C + 1;
                    if (fn_8001BCB4(lbl_807C68C0.mObj0, lbl_807C6A40.mValue3C) != 0) {
                        return 8;
                    }
                    lbl_807C6A40.mValue3C = 0;
                    return 8;
                }
                lbl_807C6A40.mFlag0 = 1;
                return 8;
            }
            lbl_807C6A40.mFlag0 = 1;
            return 8;
        }
        lbl_807C6A40.mFlag0 = 1;
        return 8;
    }
    return -1;
}

int AI_em_sword_attack02::VFunc06() {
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
        if (lbl_807C68C0.mFloat1C > (float)lbl_807C68C0.mValue34) {
            int found;
            int inRange = lbl_807C68C0.mFloat1C < lbl_80880798;
            int id;
            if (inRange != 0 && (id = fn_8001B634(lbl_807C68C0.mObj0)) > 0) {
                lbl_807C68C0.mValue64 = id;
                found = 1;
            } else {
                found = 0;
            }
            if (found != 0) {
                int args[4];
                args[3] = 0;
                args[2] = 0;
                args[1] = 0;
                args[0] = lbl_807C68C0.mValue64;
                fn_8001AEDC(2, &args[0], &args[1], &args[2], &args[3]);
                lbl_807C6A40.mFlag0 = 1;
                return 4;
            }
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

int AI_em_sword_attack02::VFunc07() {
    int result;
    if (lbl_807C68C0.mValue8 != 0) {
        lbl_807C6A40.mFlag0 = 1;
        result = 6;
    } else {
        result = -1;
    }
    if (result == 6) {
        int state = fn_8003DBA4();
        if (state == 6) {
            lbl_807C6A40.mFlag0 = 1;
            return 6;
        }
        if (state == 4) {
            lbl_807C6A40.mFlag0 = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI_em_sword_attack02::VFunc08() {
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

int AI_em_sword_attack02::VFunc14() {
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
