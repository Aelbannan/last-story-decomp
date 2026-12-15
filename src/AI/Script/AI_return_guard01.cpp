#include "AI/Script/CharaAiW29.h"

extern "C" float lbl_808807B8;

namespace AI {
namespace Script {

class AI_return_guard01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc13();
    virtual int VFunc14();
};

int AI_return_guard01::VFunc00() {
    int value30 = lbl_807C68C0.mValue30;
    lbl_807C6A40.mValue1C = (int)(lbl_808807B8 * (float)value30);
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_return_guard01::VFunc01() {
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
            int args[4];
            args[0] = 0;
            args[1] = 0;
            args[2] = 0;
            args[3] = lbl_807C6A40.mValue1C;
            fn_8001AEDC(0x11, &args[3], &args[2], &args[1], &args[0]);
            lbl_807C6A40.mFlag0 = 1;
            return 0xD;
        }
        return -1;
    }
    return -1;
}

int AI_return_guard01::VFunc13() {
    return -1;
}

int AI_return_guard01::VFunc14() {
    if (AiScriptEnterStep() == 1) {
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
