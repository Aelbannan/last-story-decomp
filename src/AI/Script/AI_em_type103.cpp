#include "AI/Script/CharaAiW29.h"

extern "C" int fn_8001B5DC(AiVecObject*);
extern "C" int fn_8001B634(AiVecObject*);
extern "C" int fn_8001B714(AiVecObject*);
extern "C" int fn_8003DBA4();
extern "C" int fn_800281A0();
extern "C" float lbl_80880798;

namespace AI {
namespace Script {

class AI_em_type103 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc09();
    virtual int VFunc14();
};

int AI_em_type103::VFunc00() {
    lbl_807C6A40.mValue1C = 30;
    lbl_807C6A40.mValue20 = 90;
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_em_type103::VFunc01() {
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
    CharaAi* self = this;
    int inRange = lbl_807C68C0.mFloat1C < lbl_80880798;
    if (inRange != 0) {
        if (lbl_807C6A40.mValue18 == 0) {
            int found;
            int id;
            if (inRange != 0 && (id = fn_8001B714(lbl_807C68C0.mObj0)) > 0) {
                lbl_807C68C0.mValue64 = id;
                found = 1;
            } else {
                found = 0;
            }
            if (found != 0) {
                self->VFunc04();
                lbl_807C6A40.mFlag0 = 1;
                return 9;
            }
            int found2;
            int inRange2 = lbl_807C68C0.mFloat1C < lbl_80880798;
            if (inRange2 != 0 && (id = fn_8001B5DC(lbl_807C68C0.mObj0)) > 0) {
                lbl_807C68C0.mValue64 = id;
                found2 = 1;
            } else {
                found2 = 0;
            }
            if (found2 != 0) {
                self->VFunc04();
                lbl_807C6A40.mFlag0 = 1;
                return 9;
            }
            return -1;
        }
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
    return -1;
}

int AI_em_type103::VFunc04() {
    if (lbl_807C6A40.mValue18 == 0) {
        if (lbl_807C68C0.mValue8 != 0) {
            int args[4];
            args[3] = 0;
            args[2] = 0;
            args[1] = 0;
            args[0] = 180;
            fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
            lbl_807C6A40.mFlag0 = 1;
            return 9;
        }
        return -1;
    }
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

int AI_em_type103::VFunc05() {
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
        lbl_807C6A40.mFlag0 = 1;
        return 8;
    }
    return -1;
}

int AI_em_type103::VFunc06() {
    if (lbl_807C6A40.mValue18 == 0) {
        if (lbl_807C68C0.mValue8 != 0) {
            int args[4];
            args[3] = 0;
            args[2] = 0;
            args[1] = 0;
            args[0] = 150;
            fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
            lbl_807C6A40.mFlag0 = 1;
            return 9;
        }
        return -1;
    }
    int waitArgs[4];
    int attackArgs[4];
    int result;
    if (fn_8001BE00(lbl_807C68C0.mObj20) != 0) {
        if (lbl_807C68C0.mValue8 != 0) {
            attackArgs[0] = 0;
            attackArgs[1] = 0;
            attackArgs[2] = 0;
            attackArgs[3] = (int)lbl_807C68C0.mObj20;
            fn_8001AEDC(4, &attackArgs[3], &attackArgs[2], &attackArgs[1], &attackArgs[0]);
            lbl_807C6A40.mFlag0 = 1;
            result = 5;
        } else {
            result = -1;
        }
    } else {
        waitArgs[0] = 0;
        waitArgs[1] = 0;
        waitArgs[2] = 0;
        waitArgs[3] = 0;
        fn_8001AEDC(0, &waitArgs[3], &waitArgs[2], &waitArgs[1], &waitArgs[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 1;
    }
    if (result == 5) {
        lbl_807C6A40.mFlag0 = 1;
        return 5;
    }
    if (result == 6) {
        if (lbl_807C68C0.mValue0C < lbl_807C6A40.mValue20) {
            return -1;
        }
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
            VFunc04();
            lbl_807C6A40.mFlag0 = 1;
            return 4;
        }
        return -1;
    }
    if (result == 1) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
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

int AI_em_type103::VFunc07() {
    if (lbl_807C6A40.mValue18 == 0) {
        if (lbl_807C68C0.mValue8 != 0) {
            int args[4];
            args[3] = 0;
            args[2] = 0;
            args[1] = 0;
            args[0] = 180;
            fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
            lbl_807C6A40.mFlag0 = 1;
            return 9;
        }
        return -1;
    }
    int result;
    if (lbl_807C68C0.mValue8 != 0) {
        lbl_807C6A40.mFlag0 = 1;
        result = 6;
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
    return -1;
}

int AI_em_type103::VFunc08() {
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

int AI_em_type103::VFunc09() {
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
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI_em_type103::VFunc14() {
    if (fn_800281A0() == 0) {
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
