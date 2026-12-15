#include "AI/Script/CharaAiW29.h"

extern "C" int fn_8001BC38(AiVecObject*, int);
extern "C" int fn_8001BC80(AiVecObject*, int);
extern "C" int fn_8001BCB4(AiVecObject*, int);

namespace AI {
namespace Script {

class AI_buffer_attackstable01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc09();
    virtual int VFunc14();
};

int AI_buffer_attackstable01::VFunc00() {
    lbl_807C6A40.mValue24 = 60;
    lbl_807C6A40.mValue28 = 80;
    lbl_807C6A40.mFlag0 = 1;
    int args[4];
    args[3] = 0;
    args[2] = 0;
    args[1] = 0;
    args[0] = 0;
    fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
    return 1;
}

int AI_buffer_attackstable01::VFunc01() {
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
    if (fn_8001BE00(lbl_807C68C0.mObj20) != 0) {
        if (lbl_807C68C0.mValue8 != 0) {
            AiVecObject* obj = lbl_807C68C0.mObj0;
            int next = lbl_807C6A40.mValue18 + 1;
            int check;
            if (next == 0) {
                check = fn_8001BC80(obj, 0);
            } else {
                check = fn_8001BC80(obj, next - 1);
            }
            if (check != 0) {
                int args[4];
                args[3] = 0;
                args[2] = 0;
                args[1] = 0;
                args[0] = 30;
                fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
                lbl_807C6A40.mFlag0 = 1;
                return 1;
            }
            if (fn_8001BC38(lbl_807C68C0.mObj0, lbl_807C6A40.mValue18) != 0) {
                int args[4];
                args[3] = 0;
                args[2] = 0;
                args[1] = (int)lbl_807C68C0.mObj0;
                args[0] = lbl_807C6A40.mValue18;
                fn_8001AEDC(7, &args[0], &args[1], &args[2], &args[3]);
                lbl_807C6A40.mFlag0 = 1;
                lbl_807C6A40.mValue18 = lbl_807C6A40.mValue18 + 1;
                if (fn_8001BCB4(lbl_807C68C0.mObj0, lbl_807C6A40.mValue18) != 0) {
                    return 9;
                }
                lbl_807C6A40.mValue18 = 0;
                return 9;
            }
            int args[4];
            args[3] = 0;
            args[2] = 0;
            args[1] = 0;
            args[0] = 30;
            fn_8001AEDC(0, &args[0], &args[1], &args[2], &args[3]);
            lbl_807C6A40.mFlag0 = 1;
            return 1;
        }
        return -1;
    }
    return -1;
}

int AI_buffer_attackstable01::VFunc09() {
    if (lbl_807C68C0.mValue8 != 0) {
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

int AI_buffer_attackstable01::VFunc14() {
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
