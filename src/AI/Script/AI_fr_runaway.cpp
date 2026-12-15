#include "AI/Script/CharaAiW29.h"

extern "C" float fn_8001AD80(AiVecObject*, AiVecObject*);
extern "C" int fn_8001B5B4(AiVec3*, int);
extern "C" int fn_8001BA88(AiVecObject*, int, float, float, int, float, int);
extern "C" int fn_8001B634(AiVecObject*);
extern "C" int fn_8001C068(AiVecObject*, int);
extern "C" float lbl_80880798;
extern "C" float lbl_8088079C;
extern "C" float lbl_808807A0;
extern "C" float lbl_808807A4;
extern "C" float lbl_808807A8;
extern "C" unsigned char lbl_807307A0[];

namespace AI {
namespace Script {

class AI_fr_runaway : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc03();
    virtual int VFunc04();
    virtual int VFunc07();
    virtual int VFunc14();
};

int AI_fr_runaway::VFunc00() {
    lbl_807C6A40.mValue18 = lbl_807C68C0.mValue7C;
    lbl_807C6A40.mValue1C = lbl_807C68C0.mValue80;
    lbl_807C6A40.mValue20 = lbl_807C68C0.mValue84;
    lbl_807C6A40.mValue24 = 0;
    lbl_807C6A40.mValue28 = 0;
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_fr_runaway::VFunc01() {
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
        AiVecObject* obj0 = lbl_807C68C0.mObj0;
        AiVecObject* obj20 = lbl_807C68C0.mObj20;
        int distance;
        if (obj0 == 0 || obj20 == 0) {
            distance = 0;
        } else {
            distance = (int)fn_8001AD80(obj0, obj20);
        }
        if (distance < 200) {
            lbl_807C6A40.mFlag0 = 1;
            return 3;
        }
        lbl_807C6A40.mFlag0 = 1;
        return 7;
    }
    return -1;
}

int AI_fr_runaway::VFunc03() {
    AiVec3 position;
    position.mX = lbl_807C68C0.mPosition10.mX;
    position.mY = lbl_807C68C0.mPosition10.mY;
    position.mZ = lbl_807C68C0.mPosition10.mZ;
    int found = fn_8001B5B4(&position, 0);
    int target = fn_8001BA88(lbl_807C68C0.mObj0, found, lbl_8088079C, lbl_808807A0, 1, lbl_80880798, -1);
    if (target <= 0) {
        target = fn_8001BA88(lbl_807C68C0.mObj0, found, lbl_808807A4, lbl_808807A8, 1, lbl_80880798, -1);
        if (target <= 0) {
            target = found;
        }
    }
    int args[4];
    args[3] = 0;
    args[2] = 0;
    args[1] = 0;
    args[0] = target;
    fn_8001AEDC(1, &args[0], &args[1], &args[2], &args[3]);
    lbl_807C6A40.mFlag0 = 1;
    lbl_807C6A40.mValue28 = 1;
    return 4;
}

int AI_fr_runaway::VFunc04() {
    int result = -1;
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
        result = 1;
    }
    return result;
}

int AI_fr_runaway::VFunc07() {
    int inRange = lbl_807C68C0.mFloat1C < lbl_80880798;
    int found;
    if (inRange != 0) {
        int result = fn_8001B634(lbl_807C68C0.mObj0);
        if (result > 0) {
            lbl_807C68C0.mValue64 = result;
            found = 1;
        } else {
            found = 0;
        }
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
    fn_8001C068(lbl_807C68C0.mObj0, (int)(lbl_807307A0 + 0x3E0));
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_fr_runaway::VFunc14() {
    AiVecObject* obj0 = lbl_807C68C0.mObj0;
    AiVecObject* obj20 = lbl_807C68C0.mObj20;
    int distance;
    if (obj0 == 0 || obj20 == 0) {
        distance = 0;
    } else {
        distance = (int)fn_8001AD80(obj0, obj20);
    }
    lbl_807C6A40.mValue38 = distance;
    lbl_807C6A40.mFlag0 = 1;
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
