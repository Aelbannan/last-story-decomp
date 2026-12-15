#ifndef AI_SCRIPT_CHARA_AI_H
#define AI_SCRIPT_CHARA_AI_H

// Shared state used by the AI::Script::* script steps.
//
// The script steps ignore `this`: they operate on a shared character
// context (the .bss object at 0x807C6A40) and on a second context block
// at 0x807C68C0, issuing commands through fn_8001AEDC.  Only the fields
// actually touched by the landed steps are named; the rest is padding.

struct AiVecObject;

struct AiScriptContextA {
    int mFlag0;
    int mPad04[3];
    int mValue10;
    int mValue14;
    int mValue18;
    int mValue1C;
    int mValue20;
    int mValue24;
    int mValue28;
    int mValue2C;
    int mValue30;
    int mValue34;
    int mValue38;
    int mValue3C;
    int mValue40;
    int mPad44[3];
    int mValue50;
    int mPad54[0x23];
    AiVecObject* mValueE0;
};

struct AiVec3 {
    float mX;
    float mY;
    float mZ;
} __declspec(align(8));

struct AiVecObject {
    int mPad0[0x14A];
    float mX528;
    float mY52C;
    float mZ530;
};

struct AiScriptContextB {
    AiVecObject* mObj0;
    int mPad04;
    int mValue8;
    int mValue0C;
    AiVec3 mPosition10;
    float mFloat1C;
    AiVecObject* mObj20;
    int mPad24;
    int mValue28;
    int mPad2C;
    int mValue30;
    int mValue34;
    int mPad38[4];
    int mValue48;
    int mValue4C;
    int mValue50;
    int mValue54;
    int mValue58;
    int mPad5C[2];
    int mValue64;
    int mPad68[5];
    int mValue7C;
    int mValue80;
    int mValue84;
    int mValue88;
    int mValue8C;
    int mValue90;
    int mValue94;
    int mValue98;
    int mValue9C;
    int mPadA0[0x38];
    AiScriptContextA mSub180;
    int mPad1A4[3];
    AiVecObject* mObj270;
} __declspec(align(8));

struct AiScriptContextC {
    int mValue0;
    int mPad04[0x11];
};

extern AiScriptContextA lbl_807C6A40;
extern AiScriptContextB lbl_807C68C0;
extern AiScriptContextC lbl_807C6B30;

extern "C" int fn_8001AEBC(int);
extern "C" int fn_8001AEDC(int, int*, int*, int*, int*);
extern "C" int rand();
extern "C" int fn_8001BE00(AiVecObject*);

// Guard used at the top of several steps: when the shared context is not
// yet entered (field at +0x10 < 1) mark it entered and report 1, else -1.
inline int AiScriptEnterStep() {
    int result;
    if (lbl_807C6A40.mValue10 >= 1) {
        result = -1;
    } else {
        lbl_807C6A40.mFlag0 = 1;
        result = 1;
    }
    return result;
}

namespace AI {
namespace Script {
class CharaAi {
public:
    virtual int VFunc00() = 0;
    virtual int VFunc01();
    virtual int VFunc02();
    virtual int VFunc03();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc09();
    virtual int VFunc10();
    virtual int VFunc11();
    virtual int VFunc12();
    virtual int VFunc13();
    virtual int VFunc14();
};

}  // namespace Script
}  // namespace AI

#endif  // AI_SCRIPT_CHARA_AI_H
