#include "AI/Script/CharaAiW29.h"

extern "C" float fn_8001AD80(AiVecObject*, AiVecObject*);
extern "C" int fn_8001B5DC(AiVecObject*);
extern "C" int fn_8001C068(AiVecObject*, int);
extern "C" int fn_80030494();
extern "C" float lbl_80880798;
extern "C" unsigned char lbl_807307A0[];

namespace AI {
namespace Script {

class AI_fr_warppointescape : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc03();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc14();
};

int AI_fr_warppointescape::VFunc00() {
    lbl_807C6A40.mValue18 = lbl_807C68C0.mValue7C;
    lbl_807C6A40.mValue1C = lbl_807C68C0.mValue80;
    lbl_807C6A40.mValue20 = lbl_807C68C0.mValue84;
    lbl_807C6A40.mValue24 = lbl_807C68C0.mValue88;
    lbl_807C6A40.mValue28 = lbl_807C68C0.mValue8C;
    lbl_807C6A40.mValue2C = lbl_807C68C0.mValue90;
    lbl_807C6A40.mValue30 = lbl_807C68C0.mValue94;
    lbl_807C6A40.mValue34 = lbl_807C68C0.mValue98;
    lbl_807C6A40.mValue38 = lbl_807C68C0.mValue9C;
    lbl_807C6A40.mValue3C = 0;
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_fr_warppointescape::VFunc01() {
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
        if (fn_80030494() == 3) {
            lbl_807C6A40.mFlag0 = 1;
            return 3;
        }
        return -1;
    }
    return -1;
}

int AI_fr_warppointescape::VFunc03() {
    int args[4];
    args[3] = 0;
    args[2] = 0;
    args[1] = 10;
    args[0] = lbl_807C6A40.mValue3C;
    fn_8001AEDC(0xC, &args[0], &args[1], &args[2], &args[3]);
    lbl_807C6A40.mFlag0 = 1;
    lbl_807C6A40.mValue40 += 1;
    return 6;
}

int AI_fr_warppointescape::VFunc04() {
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
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = minValue;
        fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
        lbl_807C6A40.mFlag0 = 1;
        AiScriptContextB* warpContext = &lbl_807C68C0;
        fn_8001C068(warpContext->mObj0, (int)lbl_807307A0 + 0x428);
        result = 1;
    } else {
        result = -1;
    }
    return result;
}

int AI_fr_warppointescape::VFunc06() {
    if (lbl_807C68C0.mValue8 != 0) {
        if (lbl_807C6A40.mValue50 >= 200) {
            lbl_807C6A40.mFlag0 = 1;
            return 7;
        }
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    return -1;
}

int AI_fr_warppointescape::VFunc07() {
    int inRange = lbl_807C68C0.mFloat1C < lbl_80880798;
    int found;
    if (inRange != 0) {
        int result = fn_8001B5DC(lbl_807C68C0.mObj0);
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
        int warpTable = (int)(lbl_807307A0 + 0x419);
        fn_8001C068(lbl_807C68C0.mObj0, warpTable);
        return 4;
    }
    return -1;
}

int AI_fr_warppointescape::VFunc14() {
    AiVecObject* obj0 = lbl_807C68C0.mObj0;
    AiVecObject* obj20 = lbl_807C68C0.mObj20;
    int distance;
    if (obj0 == 0 || obj20 == 0) {
        distance = 0;
    } else {
        distance = (int)fn_8001AD80(obj0, obj20);
    }
    lbl_807C6A40.mValue50 = distance;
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
