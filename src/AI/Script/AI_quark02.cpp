#include "AI/Script/CharaAiW29.h"

namespace AI {
namespace Script {

class AI_quark02 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc14();
};

int AI_quark02::VFunc00() {
    lbl_807C6A40.mValue18 = 0;
    lbl_807C6A40.mValue1C = lbl_807C68C0.mValue7C;
    lbl_807C6A40.mValue20 = lbl_807C68C0.mValue80;
    lbl_807C6A40.mValue24 = lbl_807C68C0.mValue84;
    lbl_807C6A40.mValue28 = lbl_807C68C0.mValue88;
    lbl_807C6A40.mValue3C = 0;
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_quark02::VFunc14() {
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

int AI_quark02::VFunc01() {
    if (AiScriptEnterStep() == 1) {
        return -1;
    }
    int state = lbl_807C6A40.mValue18;
    if (state == 0) {
        lbl_807C6A40.mValueE0 = lbl_807C68C0.mObj0;
        lbl_807C6A40.mFlag0 = 1;
        lbl_807C6A40.mValue18 = 1;
        return -1;
    } else if (state == 1) {
        if (fn_8001BE00(lbl_807C6A40.mValueE0) != 0) {
            int saved = (int)lbl_807C6A40.mValueE0;
            int args[4];
            args[3] = 0;
            args[2] = 0;
            args[1] = lbl_807C6A40.mValue1C;
            args[0] = saved;
            fn_8001AEDC(9, &args[0], &args[1], &args[2], &args[3]);
            lbl_807C68C0.mValue28 = saved;
            lbl_807C6A40.mFlag0 = 1;
            lbl_807C6A40.mValue18 = 2;
            return -1;
        }
        lbl_807C6A40.mValue18 = 4;
        lbl_807C6A40.mFlag0 = 1;
        return -1;
    } else if (state == 2) {
        if (fn_8001BE00(lbl_807C6A40.mValueE0) != 0) {
            fn_8001BE00(lbl_807C68C0.mObj20);
            return -1;
        }
        lbl_807C6A40.mValue18 = 0;
        lbl_807C6A40.mFlag0 = 1;
        return -1;
    }
    return -1;
}

}  // namespace Script
}  // namespace AI
