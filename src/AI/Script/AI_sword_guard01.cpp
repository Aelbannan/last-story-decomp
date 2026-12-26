#include "AI/Script/CharaAiW29.h"

extern "C" float fn_8001ADE8(int, AiVecObject*);
extern "C" float fn_8001AD80(AiVecObject*, AiVecObject*);
extern "C" int fn_8001B634(AiVecObject*);
extern "C" int fn_8001BEB0(AiVecObject*);
extern "C" int fn_8001BF58(AiVecObject*);
extern "C" int fn_8001BF64(AiVecObject*);
extern "C" int fn_8001C01C(AiVecObject*);
extern "C" int fn_800384DC();
extern "C" int fn_8003D298(int, int);
extern "C" int fn_8003DBA4();
extern "C" float lbl_80880798;

namespace AI {
namespace Script {

class AI_sword_guard01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc12();
    virtual int VFunc14();
};

int AI_sword_guard01::VFunc00() {
    int result;
    lbl_807C6A40.mValue18 = 90;
    lbl_807C6A40.mValue24 = 60;
    lbl_807C6A40.mValue28 = 100;
    result = 1;
    lbl_807C6A40.mFlag0 = 1;
    if (fn_8001BEB0(lbl_807C68C0.mObj0) != 0) {
        result = 7;
    }
    return result;
}

int AI_sword_guard01::VFunc01() {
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
    if (state == 1) {
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = 0;
        fn_8001AEDC(0xF, &args[0], &args[1], &args[2], &args[3]);
        lbl_807C6A40.mFlag0 = 1;
        return 12;
    }
    if (state == 10) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    int state2 = fn_8003DBA4();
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

int AI_sword_guard01::VFunc04() {
    int waitArgs[4];
    int attackArgs[4];
    int result;
    if (lbl_807C68C0.mFloat1C < (float)lbl_807C68C0.mValue30) {
        attackArgs[0] = 0;
        attackArgs[1] = 0;
        attackArgs[2] = 0;
        attackArgs[3] = (int)lbl_807C68C0.mObj20;
        fn_8001AEDC(4, &attackArgs[3], &attackArgs[2], &attackArgs[1], &attackArgs[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 5;
    } else if (lbl_807C68C0.mValue8 != 0) {
        int center = lbl_807C68C0.mValue48;
        int range = lbl_807C68C0.mValue4C;
        int minValue = center - range / 2;
        int maxValue = center + range / 2;
        int span = maxValue - minValue;
        if (span > 0) {
            minValue += rand() % span;
        }
        waitArgs[0] = 0;
        waitArgs[1] = 0;
        waitArgs[2] = 0;
        waitArgs[3] = minValue;
        fn_8001AEDC(0, &waitArgs[3], &waitArgs[2], &waitArgs[1], &waitArgs[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 7;
    } else {
        result = -1;
    }
    if (result == 5) {
        lbl_807C6A40.mFlag0 = 1;
        return 5;
    }
    if (result == 7) {
        lbl_807C6A40.mFlag0 = 1;
        return 7;
    }
    return -1;
}

int AI_sword_guard01::VFunc05() {
    int state = fn_8003D298(lbl_807C6A40.mValue24, lbl_807C6A40.mValue28);
    if (state == 10) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    if (state == 1) {
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = 0;
        fn_8001AEDC(0xF, &args[0], &args[1], &args[2], &args[3]);
        lbl_807C6A40.mFlag0 = 1;
        return 12;
    }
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
        int state2 = fn_8003DBA4();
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
    if (result == 8) {
        lbl_807C6A40.mFlag0 = 1;
        return 8;
    }
    return -1;
}

int AI_sword_guard01::VFunc06() {
    int state = fn_8003D298(lbl_807C6A40.mValue24, lbl_807C6A40.mValue28);
    if (state == 1) {
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = 0;
        fn_8001AEDC(0xF, &args[0], &args[1], &args[2], &args[3]);
        lbl_807C6A40.mFlag0 = 1;
        return 12;
    }
    if (state == 10) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    int result;
    if (fn_8001BE00(lbl_807C68C0.mObj20) == 0) {
        int args[4];
        args[0] = 0;
        args[1] = 0;
        args[2] = 0;
        args[3] = 0;
        fn_8001AEDC(0, &args[3], &args[2], &args[1], &args[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 1;
    } else if (lbl_807C68C0.mValue8 == 0) {
        result = -1;
    } else {
        int args[4];
        args[0] = 0;
        args[1] = 0;
        args[2] = 0;
        args[3] = (int)lbl_807C68C0.mObj20;
        fn_8001AEDC(4, &args[3], &args[2], &args[1], &args[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 5;
    }
    if (result == 5) {
        lbl_807C6A40.mFlag0 = 1;
        return 5;
    }
    if (result == 1) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    if (lbl_807C68C0.mValue0C < lbl_807C6A40.mValue18) {
        if (lbl_807C68C0.mFloat1C < (float)lbl_807C68C0.mValue30) {
            int args[4];
            args[0] = 0;
            args[1] = 0;
            args[2] = 0;
            args[3] = (int)lbl_807C68C0.mObj20;
            fn_8001AEDC(4, &args[3], &args[2], &args[1], &args[0]);
            lbl_807C6A40.mFlag0 = 1;
            return 5;
        }
        return -1;
    }
    if (lbl_807C68C0.mFloat1C <= (float)lbl_807C68C0.mValue34) {
        return -1;
    }
    int inRange = lbl_807C68C0.mFloat1C < lbl_80880798;
    int found;
    if (inRange == 0) {
        found = 0;
    } else {
        int foundResult = fn_8001B634(lbl_807C68C0.mObj0);
        if (foundResult > 0) {
            lbl_807C68C0.mValue64 = foundResult;
            found = 1;
        } else {
            found = 0;
        }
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
    return -1;
}

int AI_sword_guard01::VFunc07() {
    int result;
    if (lbl_807C68C0.mValue8 != 0) {
        lbl_807C6A40.mFlag0 = 1;
        result = 6;
    } else {
        result = -1;
    }
    if (result == 6) {
        int state = fn_8003D298(lbl_807C6A40.mValue24, lbl_807C6A40.mValue28);
        if (state == 10) {
            lbl_807C6A40.mFlag0 = 1;
            return 1;
        }
        if (state == 1) {
            lbl_807C6A40.mFlag0 = 1;
            return 1;
        }
        int state2 = fn_8003DBA4();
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

int AI_sword_guard01::VFunc08() {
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

int AI_sword_guard01::VFunc12() {
    int result;
    if (lbl_807C68C0.mValue58 >= lbl_807C6A40.mValue28) {
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = 0;
        fn_8001AEDC(0, &args[3], &args[2], &args[1], &args[0]);
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    AiVecObject* obj0 = lbl_807C68C0.mObj0;
    if (fn_8001BF64(obj0) <= 0) {
        result = -1;
    } else if (fn_8001BF58(obj0) != 0) {
        lbl_807C6A40.mFlag0 = 1;
        result = 10;
    } else {
        lbl_807C6A40.mFlag0 = 1;
        result = 1;
    }
    if (result == 1) {
        if (lbl_807C68C0.mValue0C < 30) {
            return -1;
        }
        if (lbl_807C68C0.mFloat1C <= (float)lbl_807C68C0.mValue30) {
            int args[4];
            args[0] = 0;
            args[1] = 0;
            args[2] = 0;
            args[3] = 1;
            fn_8001AEDC(5, &args[3], &args[2], &args[1], &args[0]);
            lbl_807C6A40.mFlag0 = 1;
            return 8;
        }
        return -1;
    }
    int args[4];
    args[3] = 0;
    args[2] = 0;
    args[1] = 0;
    args[0] = 0;
    fn_8001AEDC(0, &args[3], &args[2], &args[1], &args[0]);
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_sword_guard01::VFunc14() {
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
