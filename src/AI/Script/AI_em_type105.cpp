#include "AI/Script/CharaAiW29.h"

extern "C" float fn_8001BD14(AiVecObject*);
extern "C" int fn_8003CDB0();
extern "C" int fn_80029500();
extern "C" float lbl_80880798;

namespace AI {
namespace Script {

class AI_em_type105 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

int AI_em_type105::VFunc00() {
    lbl_807C6A40.mValue1C = lbl_807C68C0.mValue30;
    lbl_807C6A40.mValue20 = 0;
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_em_type105::VFunc01() {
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
        if (lbl_807C6A40.mValue18 == 0) {
            int state = fn_8003CDB0();
            if (state == 4) {
                lbl_807C6A40.mFlag0 = 1;
                return 4;
            }
            if (state == 6) {
                lbl_807C6A40.mFlag0 = 1;
                return 6;
            }
            if (state == 9) {
                lbl_807C6A40.mFlag0 = 1;
                return 9;
            }
            return -1;
        }
        int inner;
        if (lbl_807C68C0.mValue8 != 0) {
            int inRange = lbl_807C68C0.mFloat1C < lbl_80880798;
            if (inRange != 0) {
                int args[4];
                args[0] = 0;
                args[1] = 0;
                args[2] = 0;
                args[3] = 3;
                fn_8001AEDC(6, &args[3], &args[2], &args[1], &args[0]);
                lbl_807C6A40.mFlag0 = 1;
                inner = 9;
            } else {
                inner = -1;
            }
        } else {
            inner = -1;
        }
        if (inner == 9) {
            lbl_807C6A40.mFlag0 = 1;
            return 9;
        }
        return -1;
    }
    return -1;
}

int AI_em_type105::VFunc04() {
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

int AI_em_type105::VFunc06() {
    if (lbl_807C6A40.mValue18 == 0) {
        lbl_807C6A40.mFlag0 = 1;
        return 9;
    }
    int result;
    if (lbl_807C68C0.mValue8 != 0) {
        int inRange = lbl_807C68C0.mFloat1C < lbl_80880798;
        if (inRange != 0) {
            int args[4];
            args[0] = 0;
            args[1] = 0;
            args[2] = 0;
            args[3] = 3;
            fn_8001AEDC(6, &args[3], &args[2], &args[1], &args[0]);
            lbl_807C6A40.mFlag0 = 1;
            result = 9;
        } else {
            result = -1;
        }
    } else {
        result = -1;
    }
    if (result == 9) {
        lbl_807C6A40.mFlag0 = 1;
        return 9;
    }
    return -1;
}

int AI_em_type105::VFunc07() {
    int result;
    if (lbl_807C6A40.mValue18 == 0) {
        if (lbl_807C68C0.mValue8 != 0) {
            float other = fn_8001BD14(lbl_807C68C0.mObj0);
            if (lbl_807C68C0.mFloat1C > other) {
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
                args[3] = 1;
                fn_8001AEDC(6, &args[3], &args[2], &args[1], &args[0]);
                lbl_807C6A40.mFlag0 = 1;
                result = 9;
            }
        } else {
            result = -1;
        }
        if (result == 6) {
            int state = fn_8003CDB0();
            if (state == 6) {
                lbl_807C6A40.mFlag0 = 1;
                return 6;
            }
            if (state == 4) {
                lbl_807C6A40.mFlag0 = 1;
                return 4;
            }
            if (state == 9) {
                lbl_807C6A40.mFlag0 = 1;
                return 9;
            }
            return -1;
        }
        if (result == 9) {
            lbl_807C6A40.mFlag0 = 1;
            return 9;
        }
        return -1;
    }
    int inner;
    if (lbl_807C68C0.mValue8 != 0) {
        int inRange = lbl_807C68C0.mFloat1C < lbl_80880798;
        if (inRange != 0) {
            int args[4];
            args[0] = 0;
            args[1] = 0;
            args[2] = 0;
            args[3] = 3;
            fn_8001AEDC(6, &args[3], &args[2], &args[1], &args[0]);
            lbl_807C6A40.mFlag0 = 1;
            inner = 9;
        } else {
            inner = -1;
        }
    } else {
        inner = -1;
    }
    if (inner == 9) {
        lbl_807C6A40.mFlag0 = 1;
        return 9;
    }
    return -1;
}

int AI_em_type105::VFunc09() {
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

int AI_em_type105::VFunc14() {
    if (fn_80029500() == 0) {
        lbl_807C6A40.mFlag0 = 1;
        return 0;
    }
    int result;
    if (lbl_807C6A40.mValue10 >= 1) {
        result = -1;
    } else {
        lbl_807C6A40.mFlag0 = 1;
        result = 1;
    }
    if (result == 1) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    return -1;
}

}  // namespace Script
}  // namespace AI
