#include "AI/Script/CharaAiW29.h"

namespace AI {
namespace Script {

class AI_np_tagger_random : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc03();
};

int AI_np_tagger_random::VFunc00() {
    lbl_807C6A40.mFlag0 = 1;
    return 1;
}

int AI_np_tagger_random::VFunc01() {
    int choice = rand() % 3 + 1;
    lbl_807C6A40.mFlag0 = 1;
    lbl_807C6A40.mValue18 = choice;
    if (choice == 1) {
        int args[4];
        lbl_807C6A40.mValue1C = lbl_807C68C0.mValue7C;
        args[3] = 0;
        args[2] = 0;
        args[1] = 10;
        args[0] = lbl_807C68C0.mValue7C;
        fn_8001AEDC(0xC, &args[0], &args[1], &args[2], &args[3]);
        return 3;
    } else if (choice == 2) {
        int args[4];
        lbl_807C6A40.mValue1C = lbl_807C68C0.mValue80;
        args[3] = 0;
        args[2] = 0;
        args[1] = 10;
        args[0] = lbl_807C68C0.mValue80;
        fn_8001AEDC(0xC, &args[0], &args[1], &args[2], &args[3]);
        return 3;
    } else if (choice == 3) {
        int args[4];
        lbl_807C6A40.mValue1C = lbl_807C68C0.mValue84;
        args[3] = 0;
        args[2] = 0;
        args[1] = 10;
        args[0] = lbl_807C68C0.mValue84;
        fn_8001AEDC(0xC, &args[0], &args[1], &args[2], &args[3]);
        return 3;
    } else {
        int args[4];
        lbl_807C6A40.mValue1C = lbl_807C68C0.mValue88;
        args[3] = 0;
        args[2] = 0;
        args[1] = 10;
        args[0] = lbl_807C68C0.mValue88;
        fn_8001AEDC(0xC, &args[0], &args[1], &args[2], &args[3]);
        return 3;
    }
}

int AI_np_tagger_random::VFunc03() {
    if (lbl_807C68C0.mValue8 != 0) {
        lbl_807C6A40.mFlag0 = 1;
        return 1;
    }
    return -1;
}

}  // namespace Script
}  // namespace AI
