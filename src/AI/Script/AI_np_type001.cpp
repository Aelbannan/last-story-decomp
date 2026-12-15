#include "AI/Script/CharaAiW29.h"

extern "C" int fn_8001B5B4(AiVec3*, int);
extern "C" int fn_8001BA88(AiVecObject*, int, float, float, int, float, int);
extern "C" float lbl_80880798;
extern "C" float lbl_8088079C;
extern "C" float lbl_808807A0;
extern "C" float lbl_808807A4;
extern "C" float lbl_808807A8;

namespace AI {
namespace Script {

class AI_np_type001 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc03();
};

int AI_np_type001::VFunc00() {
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
    args[3] = target;
    args[2] = 0;
    args[1] = 0;
    args[0] = 0;
    fn_8001AEDC(1, &args[3], &args[2], &args[1], &args[0]);
    lbl_807C6A40.mFlag0 = 1;
    return 3;
}

int AI_np_type001::VFunc01() {
    int result = -1;
    if (lbl_807C68C0.mValue8 != 0) {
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
        args[3] = target;
        args[2] = 0;
        args[1] = 0;
        args[0] = 0;
        fn_8001AEDC(1, &args[3], &args[2], &args[1], &args[0]);
        lbl_807C6A40.mFlag0 = 1;
        result = 3;
    }
    return result;
}

int AI_np_type001::VFunc03() {
    int localResult;
    if (lbl_807C68C0.mValue8 == 0) {
        localResult = -1;
    } else {
        int args[4];
        args[3] = 0;
        args[2] = 0;
        args[1] = 0;
        args[0] = 90;
        fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
        lbl_807C6A40.mFlag0 = 1;
        localResult = 1;
    }
    return localResult;
}

}  // namespace Script
}  // namespace AI
