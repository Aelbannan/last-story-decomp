#include "AI/Script/CharaAiW29.h"

extern "C" float fn_8001AD80(AiVecObject*, AiVecObject*);
extern "C" int fn_8001B5B4(AiVec3*);
extern "C" int fn_8001B5DC(AiVecObject*);
extern "C" int fn_8001BA88(AiVecObject*, int, int, float, float, int, float);
extern "C" int fn_8001C068(AiVecObject*, char*);
extern "C" int fn_80024BC0(AiScriptContextB*);
extern "C" char lbl_807307A0[];
extern "C" float lbl_80880798;
extern "C" float lbl_8088079C;
extern "C" float lbl_808807A0;
extern "C" float lbl_808807A4;
extern "C" float lbl_808807A8;

namespace AI {
namespace Script {

class AI_em_scout : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc03();
    virtual int VFunc05();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc09();
    virtual int VFunc14();
};

int AI_em_scout::VFunc00() {
    lbl_807C6A40.mValue18 = lbl_807C68C0.mValue7C;
    lbl_807C6A40.mValue1C = lbl_807C68C0.mValue80;
    lbl_807C6A40.mValue20 = lbl_807C68C0.mValue84;
    lbl_807C6A40.mValue24 = 0;
    lbl_807C6A40.mValue28 = 0;
    lbl_807C6A40.mValue2C = 0;
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_em_scout::VFunc01() {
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
    int inRange = lbl_807C68C0.mFloat1C < lbl_80880798;
    if (inRange != 0) {
        int state = fn_80024BC0(&lbl_807C68C0);
        if (state == 3) {
            lbl_807C6A40.mFlag0 = 1;
            return 3;
        }
        if (state == 7) {
            lbl_807C6A40.mFlag0 = 1;
            return 7;
        }
        if (state == 5) {
            lbl_807C6A40.mFlag0 = 1;
            return 5;
        }
        if (state == 8) {
            lbl_807C6A40.mFlag0 = 1;
            return 8;
        }
        if (state == 1) {
            lbl_807C6A40.mFlag0 = 1;
            return 1;
        }
        return -1;
    }
    return -1;
}

int AI_em_scout::VFunc03() {
    AiVec3 pos;
    pos = lbl_807C68C0.mPosition10;
    int id = fn_8001B5B4(&pos);
    int result = fn_8001BA88(lbl_807C68C0.mObj0, id, 1, lbl_8088079C, lbl_808807A0, -1, lbl_80880798);
    if (result <= 0) {
        result = fn_8001BA88(lbl_807C68C0.mObj0, id, 1, lbl_808807A4, lbl_808807A8, -1, lbl_80880798);
        if (result <= 0) {
            result = id;
        }
    }
    int args[4];
    args[3] = 0;
    args[2] = 0;
    args[1] = 0;
    args[0] = result;
    fn_8001AEDC(1, &args[0], &args[1], &args[2], &args[3]);
    lbl_807C6A40.mFlag0 = 1;
    lbl_807C6A40.mValue28 = 1;
    return 1;
}

int AI_em_scout::VFunc05() {
    int args[4];
    args[3] = 0;
    args[2] = 0;
    args[1] = (int)lbl_807C68C0.mObj20;
    args[0] = 0;
    fn_8001AEDC(7, &args[0], &args[1], &args[2], &args[3]);
    lbl_807C6A40.mFlag0 = 1;
    lbl_807C6A40.mValue24 = 6;
    return 1;
}

int AI_em_scout::VFunc07() {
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
        lbl_807C6A40.mValue24 = 1;
        return 9;
    }
    AiVecObject* obj = lbl_807C68C0.mObj0;
    char* name = lbl_807307A0 + 0x3e0;
    fn_8001C068(obj, name);
    lbl_807C6A40.mFlag0 = 1;
    int args[4];
    args[3] = 0;
    args[2] = 0;
    args[1] = 0;
    args[0] = 1;
    fn_8001AEDC(6, &args[0], &args[1], &args[2], &args[3]);
    lbl_807C6A40.mValue24 = 3;
    return 1;
}

int AI_em_scout::VFunc08() {
    int args[4];
    args[0] = (int)(lbl_807307A0 + 0x40a);
    args[3] = 0;
    args[2] = 0;
    args[1] = 0;
    fn_8001AEDC(20, &args[0], &args[1], &args[2], &args[3]);
    lbl_807C6A40.mFlag0 = 1;
    lbl_807C6A40.mValue24 = 5;
    return 1;
}

int AI_em_scout::VFunc09() {
    if (lbl_807C68C0.mValue8 != 0) {
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = 1;
        fn_8001AEDC(6, &args[0], &args[1], &args[2], &args[3]);
        lbl_807C6A40.mFlag0 = 1;
        lbl_807C6A40.mValue24 = 2;
        return 1;
    }
    fn_8001C068(lbl_807C68C0.mObj0, lbl_807307A0 + 0x3f5);
    lbl_807C6A40.mFlag0 = 1;
    return -1;
}

int AI_em_scout::VFunc14() {
    AiVecObject* obj0 = lbl_807C68C0.mObj0;
    AiVecObject* obj20 = lbl_807C68C0.mObj20;
    int value;
    if (obj0 == 0) {
        value = 0;
    } else if (obj20 == 0) {
        value = 0;
    } else {
        value = (int)fn_8001AD80(obj0, obj20);
    }
    lbl_807C6A40.mFlag0 = 1;
    lbl_807C6A40.mValue3C = value;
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
        return 1;
    }
    return -1;
}

}  // namespace Script
}  // namespace AI
