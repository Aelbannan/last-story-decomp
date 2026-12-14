#include "AI/Script/CharaAiW29.h"

extern "C" int fn_8001B5DC(AiVecObject*);
extern "C" float lbl_80880798;

namespace AI {
namespace Script {

class AI_em_bridge_archer : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

int AI_em_bridge_archer::VFunc00() {
    lbl_807C6A40.mValue18 = lbl_807C68C0.mValue7C;
    lbl_807C6A40.mValue1C = lbl_807C68C0.mValue80;
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_em_bridge_archer::VFunc01() {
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
        VFunc04();
        lbl_807C6A40.mFlag0 = 1;
        return 9;
    }
    int args[4];
    args[3] = 0;
    args[2] = 0;
    args[1] = 0;
    args[0] = lbl_807C6A40.mValue1C;
    fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
    lbl_807C6A40.mFlag0 = 1;
    return 9;
}

int AI_em_bridge_archer::VFunc04() {
    if (lbl_807C68C0.mValue8 != 0) {
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = lbl_807C6A40.mValue1C;
        fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
        lbl_807C6A40.mFlag0 = 1;
        return 9;
    }
    return -1;
}

int AI_em_bridge_archer::VFunc07() {
    if (lbl_807C68C0.mValue8 != 0) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    return -1;
}

int AI_em_bridge_archer::VFunc09() {
    if (lbl_807C68C0.mValue8 != 0) {
        int inRange = lbl_807C68C0.mFloat1C < lbl_80880798;
        if (inRange != 0) {
            int args[4];
            args[0] = 0;
            args[1] = 0;
            args[2] = 0;
            args[3] = lbl_807C6A40.mValue18;
            fn_8001AEDC(6, &args[3], &args[2], &args[1], &args[0]);
            lbl_807C6A40.mFlag0 = 1;
            return 4;
        }
        return -1;
    }
    return -1;
}

int AI_em_bridge_archer::VFunc14() {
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
