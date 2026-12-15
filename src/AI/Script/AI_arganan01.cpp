#include "AI/Script/CharaAiW29.h"

extern "C" int fn_8001BADC(AiVecObject*, int);
extern "C" int fn_8001BC80(AiVecObject*, int);
extern "C" int fn_8001BCB4(AiVecObject*, int);
extern "C" int fn_8001BEB0(AiVecObject*);
extern "C" int fn_8001BF4C(AiVecObject*);
extern "C" int fn_8001B5DC(AiVecObject*);
extern "C" float lbl_80880798;

namespace AI {
namespace Script {

class AI_arganan01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

int AI_arganan01::VFunc00() {
    int result = 1;
    lbl_807C6A40.mValue24 = 80;
    lbl_807C6A40.mFlag0 = 1;
    if (fn_8001BEB0(lbl_807C68C0.mObj0) != 0) {
        result = 7;
    }
    return result;
}

int AI_arganan01::VFunc01() {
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
        if (lbl_807C68C0.mValue8 != 0) {
            if (fn_8001BF4C(lbl_807C68C0.mObj0) != 0) {
                int args[4];
                args[3] = 0;
                args[2] = 0;
                args[1] = 0;
                args[0] = 0;
                fn_8001AEDC(16, &args[0], &args[1], &args[2], &args[3]);
                lbl_807C6A40.mFlag0 = 1;
                fn_8001BADC(lbl_807C68C0.mObj0, 1);
                return 6;
            }
            if (lbl_807C68C0.mValue58 > lbl_807C6A40.mValue24) {
                if (fn_8001BEB0(lbl_807C68C0.mObj0) != 0) {
                    int args[4];
                    args[3] = 0;
                    args[2] = 0;
                    args[1] = 0;
                    args[0] = 30;
                    fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
                    lbl_807C6A40.mFlag0 = 1;
                    return 1;
                }
                int found;
                int inRange = lbl_807C68C0.mFloat1C < lbl_80880798;
                int id;
                if (inRange != 0 && (id = fn_8001B5DC(lbl_807C68C0.mObj0)) > 0) {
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
                int args[4];
                args[3] = 0;
                args[2] = 0;
                args[1] = 0;
                args[0] = 30;
                fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
                lbl_807C6A40.mFlag0 = 1;
                return 1;
            }
            int next = lbl_807C6A40.mValue18 + 1;
            AiVecObject* obj = lbl_807C68C0.mObj0;
            int check;
            if (next == 0) {
                check = fn_8001BC80(obj, 0);
            } else {
                check = fn_8001BC80(obj, next - 1);
            }
            if (check != 0) {
                return -1;
            }
            int args[4];
            args[3] = 0;
            args[2] = 0;
            args[1] = (int)lbl_807C68C0.mObj0;
            args[0] = lbl_807C6A40.mValue18;
            fn_8001AEDC(7, &args[0], &args[1], &args[2], &args[3]);
            lbl_807C6A40.mFlag0 = 1;
            lbl_807C6A40.mValue18 = lbl_807C6A40.mValue18 + 1;
            if (fn_8001BCB4(lbl_807C68C0.mObj0, lbl_807C6A40.mValue18) != 0) {
                return 9;
            }
            lbl_807C6A40.mValue18 = 0;
            return 9;
        }
        return -1;
    }
    return -1;
}

int AI_arganan01::VFunc04() {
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

int AI_arganan01::VFunc06() {
    if (lbl_807C68C0.mValue8 != 0) {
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

int AI_arganan01::VFunc07() {
    if (fn_8001BF4C(lbl_807C68C0.mObj0) != 0) {
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = 0;
        fn_8001AEDC(16, &args[0], &args[1], &args[2], &args[3]);
        lbl_807C6A40.mFlag0 = 1;
        fn_8001BADC(lbl_807C68C0.mObj0, 1);
        return 6;
    }
    int result;
    if (lbl_807C68C0.mValue8 != 0) {
        int args[4];
        args[0] = 0;
        args[1] = 0;
        args[2] = 0;
        args[3] = 0;
        fn_8001AEDC(0, &args[3], &args[2], &args[1], &args[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 1;
    } else {
        result = -1;
    }
    if (result == 1) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    return -1;
}

int AI_arganan01::VFunc09() {
    if (lbl_807C68C0.mValue8 != 0) {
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

int AI_arganan01::VFunc14() {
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
