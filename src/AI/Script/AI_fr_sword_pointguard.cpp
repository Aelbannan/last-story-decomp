#include "AI/Script/CharaAiW29.h"

extern "C" float fn_8001ADE8(int, AiVecObject*);
extern "C" int fn_8001BAA4(AiVecObject*, int);
extern "C" float lbl_80880798;

namespace AI {
namespace Script {

class AI_fr_sword_pointguard : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc05();
    virtual int VFunc08();
    virtual int VFunc14();
};

int AI_fr_sword_pointguard::VFunc00() {
    AiScriptContextB* bContext = &lbl_807C68C0;
    AiScriptContextA* aContext = &lbl_807C6A40;
    int value7C = bContext->mValue7C;
    aContext->mValue18 = 60;
    aContext->mValue1C = value7C;
    aContext->mFlag0 = 1;
    int args[4];
    args[0] = 0;
    args[1] = 0;
    args[2] = 30;
    args[3] = value7C;
    fn_8001AEDC(8, &args[3], &args[2], &args[1], &args[0]);
    return 1;
}

int AI_fr_sword_pointguard::VFunc01() {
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
    int value1C = lbl_807C6A40.mValue1C;
    AiVecObject* obj20 = lbl_807C68C0.mObj20;
    int distance;
    if (value1C <= 0 || obj20 == 0) {
        distance = 0;
    } else {
        distance = (int)fn_8001ADE8(value1C, obj20);
    }
    if (distance < lbl_807C6A40.mValue18) {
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
    return -1;
}

int AI_fr_sword_pointguard::VFunc05() {
    int value1C = lbl_807C6A40.mValue1C;
    AiVecObject* obj20 = lbl_807C68C0.mObj20;
    int distance;
    if (value1C <= 0 || obj20 == 0) {
        distance = 0;
    } else {
        distance = (int)fn_8001ADE8(value1C, obj20);
    }
    if (distance > lbl_807C6A40.mValue18) {
        int args[4];
        args[0] = 0;
        args[1] = 0;
        args[2] = 10;
        args[3] = lbl_807C6A40.mValue1C;
        fn_8001AEDC(8, &args[3], &args[2], &args[1], &args[0]);
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    if (lbl_807C68C0.mValue8 == 0) {
        return -1;
    }
    if (fn_8001BAA4(lbl_807C68C0.mObj0, 2) == 0) {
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

int AI_fr_sword_pointguard::VFunc08() {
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

int AI_fr_sword_pointguard::VFunc14() {
    int result;
    if (lbl_807C6A40.mValue10 >= 1) {
        result = -1;
    } else {
        lbl_807C6A40.mFlag0 = 1;
        result = 1;
    }
    if (result == 1) {
        int args[4];
        args[0] = 0;
        args[1] = 0;
        args[2] = 10;
        args[3] = lbl_807C6A40.mValue1C;
        fn_8001AEDC(8, &args[3], &args[2], &args[1], &args[0]);
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    return -1;
}

}  // namespace Script
}  // namespace AI
