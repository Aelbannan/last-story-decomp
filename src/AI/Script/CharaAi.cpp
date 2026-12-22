#include "AI/Script/CharaAi.h"

#include <stdlib.h>

// Argument of an order: one word holding a number, a character or a string.
// The original type name is not known.
class ScriptArg {
public:
    ScriptArg(int value) : mInt(value) {}
    ScriptArg(CharaTask* chara) : mChara(chara) {}
    ScriptArg(const char* text) : mText(text) {}

private:
    union {
        int mInt;
        CharaTask* mChara;
        const char* mText;
    };
};

// AI library (previous file). The names of these functions are not known.
extern "C" {
int fn_8001A444(int);
void fn_8001A464(CharaTask** list);
void fn_8001A510(CharaTask** list);
void fn_8001A65C(CharaTask** list);
void fn_8001A788(CharaTask** list);
void fn_8001A8A4(int, int, CharaTask** list);
int fn_8001AC54(CharaTask** list);
float fn_8001AD80(CharaTask* a, CharaTask* b);
float fn_8001ADE8(int point, CharaTask* chara);
CharaTask* fn_8001AEBC(int);
void fn_8001AEDC(int command, ScriptArg a, ScriptArg b, ScriptArg c, ScriptArg d);
int fn_8001B4A4();
void fn_8001B4CC(int);
void fn_8001B508(const char* name, CharaTask* chara);
int fn_8001B5B4(atn::Vector3* position, int);
int fn_8001B5DC(CharaTask* chara);
int fn_8001B634(CharaTask* chara);
int fn_8001B714(CharaTask* chara);
int fn_8001B984(CharaTask* chara);
int fn_8001BA88(CharaTask* chara, int point, float, float, int, float, int);
int fn_8001BAA4(CharaTask* chara, int);
void fn_8001BADC(CharaTask* chara, int);
int fn_8001BB04(CharaTask* chara, int, CharaTask* other);
int fn_8001BC38(CharaTask* chara, int slot);
int fn_8001BC80(CharaTask* chara, int slot);
int fn_8001BCB4(CharaTask* chara, int slot);
float fn_8001BD14(CharaTask* chara);
int fn_8001BE00(CharaTask* chara);
int fn_8001BE90(CharaTask* chara);
int fn_8001BEB0(CharaTask* chara);
int fn_8001BEE0(CharaTask* chara);
int fn_8001BF44(CharaTask* chara, CharaTask* other);
int fn_8001BF4C(CharaTask* chara);
int fn_8001BF58(CharaTask* chara);
int fn_8001BF64(CharaTask* chara);
int fn_8001C01C(CharaTask* chara);
int fn_8001C038(CharaTask* chara);
void fn_8001C068(CharaTask* chara, const char* text);

int fn_8001FB08();
int fn_800209F0();
int fn_80023C84();
int fn_80024BC0();
int fn_800281A0();
int fn_80028D00();
int fn_80029500();
int fn_80029B68();
int fn_8002AD40();
int fn_80030494();
int fn_800314B0();
int fn_800384DC();
int fn_8003BEB0();
int fn_8003CDB0();
int fn_8003D084(CharaTask* chara);
int fn_8003D298(int guardHp, int waitHp);
int fn_8003D3F8();
int fn_8003D6E8();
int fn_8003DBA4();
}

ScriptInput lbl_807C68C0;
ScriptOutput lbl_807C6A40;
ScriptCharas lbl_807C6B30;

ScriptInput* fn_8001C260() { return &lbl_807C68C0; }

ScriptOutput* fn_8001C26C() { return &lbl_807C6A40; }

ScriptCharas* fn_8001C278() { return &lbl_807C6B30; }

// Not written yet, because the repository has no std::map or std::string to write it with:
//   8001C284 fills the map from script name to script (one new AI_... per name),
//   8001E730 deletes the scripts and clears the map,
//   8001EA18 looks a script up by name,
//   and the constructors, map code and static initialiser that belong to them.

// Small steps the scripts share. They are inlined everywhere, so their names are
// descriptions and not the original ones.

inline void Order(int command, ScriptArg a = 0, ScriptArg b = 0, ScriptArg c = 0, ScriptArg d = 0) {
    fn_8001AEDC(command, a, b, c, d);
}

inline int Change(int state) {
    lbl_807C6A40.mChanged = 1;
    return state;
}

inline int EnterStep() {
    if (lbl_807C6A40.mUnk10 >= 1) {
        return -1;
    }
    return Change(1);
}

inline int HasTarget() { return lbl_807C68C0.mTargetDistance < 9999.0f; }

inline int Random(int mean, int width) {
    int min = mean - width / 2;
    int max = mean + width / 2;
    int span = max - min;
    if (span > 0) {
        min += rand() % span;
    }
    return min;
}

inline int WaitTime() { return Random(lbl_807C68C0.mWaitTimeMean, lbl_807C68C0.mWaitTimeWidth); }

inline int AttackTime() { return Random(lbl_807C68C0.mAttackTimeMean, lbl_807C68C0.mAttackTimeWidth); }

inline int Distance(CharaTask* a, CharaTask* b) {
    if (!a || !b) {
        return 0;
    }
    return (int)fn_8001AD80(a, b);
}

inline int PointDistance(int point, CharaTask* chara) {
    if (point <= 0 || !chara) {
        return 0;
    }
    return (int)fn_8001ADE8(point, chara);
}

inline int Select5DC() {
    int skill;
    if (HasTarget() && (skill = fn_8001B5DC(lbl_807C68C0.mSelf)) > 0) {
        lbl_807C68C0.mSkillId = skill;
        return 1;
    }
    return 0;
}

inline int Select634() {
    int skill;
    if (HasTarget() && (skill = fn_8001B634(lbl_807C68C0.mSelf)) > 0) {
        lbl_807C68C0.mSkillId = skill;
        return 1;
    }
    return 0;
}

inline int Select714() {
    int skill;
    if (HasTarget() && (skill = fn_8001B714(lbl_807C68C0.mSelf)) > 0) {
        lbl_807C68C0.mSkillId = skill;
        return 1;
    }
    return 0;
}

inline int Select984() {
    int skill;
    if (HasTarget() && (skill = fn_8001B984(lbl_807C68C0.mSelf)) > 0) {
        lbl_807C68C0.mSkillId = skill;
        return 1;
    }
    return 0;
}

inline int IsReloading(CharaTask* chara, int number) {
    if (number == 0) {
        return fn_8001BC80(chara, 0);
    }
    return fn_8001BC80(chara, number - 1);
}

inline void Approach(CharaTask* chara, int distance = 0) {
    if (!chara) {
        return;
    }
    if (distance) {
        fn_8001AEDC(3, chara, distance, 0, 0);
    } else {
        fn_8001AEDC(3, chara, 30, 0, 0);
    }
}

inline void Follow(CharaTask* chara, int distance = 0) {
    if (!chara) {
        return;
    }
    if (distance) {
        fn_8001AEDC(18, chara, distance, 0, 0);
    } else {
        fn_8001AEDC(18, chara, 30, 0, 0);
    }
}

inline void Swing(CharaTask* chara) { Order(4, chara); }

inline void Accompany(CharaTask* chara, int range) { fn_8001AEDC(13, chara, range, 0, 0); }

inline void Slash() { Order(5, 1); }

inline void Shoot(int count) { Order(6, count); }

inline void ReturnToPoint(int point, int range) { Order(8, point, range); }

inline void MoveToPoint(int point, int range) { Order(12, point, range); }

inline void Guard(int range) { Order(17, range); }

inline int FindEscapePoint() {
    atn::Vector3 position = lbl_807C68C0.mPosition;
    int found = fn_8001B5B4(&position, 0);
    int point = fn_8001BA88(lbl_807C68C0.mSelf, found, 120.0f, 100.0f, 1, 9999.0f, -1);
    if (point <= 0) {
        point = fn_8001BA88(lbl_807C68C0.mSelf, found, -1.0f, 0.0f, 1, 9999.0f, -1);
        if (point <= 0) {
            point = found;
        }
    }
    return point;
}

inline void Escape() { Order(1, FindEscapePoint()); }

inline int Wander() {
    if (lbl_807C68C0.mOrderDone) {
        Escape();
        return 3;
    }
    return -1;
}

inline int SetFound(CharaTask** list) {
    if (list[0]) {
        lbl_807C6B30.mFound = list[0];
        return 1;
    }
    lbl_807C6B30.mFound = 0;
    return 0;
}

inline int FindWeakest() {
    CharaTask** list = lbl_807C6B30.mList;
    fn_8001A65C(list);
    fn_8001A8A4(0, 0, list);
    return SetFound(list);
}

inline int FindFirst() {
    CharaTask** list = lbl_807C6B30.mList;
    fn_8001A65C(list);
    fn_8001A788(list);
    return SetFound(list);
}

inline int GetLowestHp() {
    CharaTask** list = lbl_807C6B30.mList;
    fn_8001A65C(list);
    fn_8001A8A4(0, 0, list);
    return fn_8001AC54(list);
}

inline int FindInjuredAlly() {
    fn_8001A510(lbl_807C6B30.mList);
    return FindWeakest();
}

inline int FindLeader() {
    fn_8001A464(lbl_807C6B30.mList);
    return FindFirst();
}

inline int GetAllyHp() {
    fn_8001A510(lbl_807C6B30.mList);
    return GetLowestHp();
}

inline int CountAttackers(CharaTask* chara) {
    if (fn_8001BF64(chara) > 0) {
        if (fn_8001BF58(chara)) {
            return Change(10);
        }
        return Change(1);
    }
    return -1;
}

inline int Stop() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

inline int Move() {
    if (lbl_807C68C0.mOrderDone) {
        return Change(6);
    }
    return -1;
}

inline int Wait() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, Random(lbl_807C68C0.mWaitTimeMean, lbl_807C68C0.mWaitTimeWidth));
        return Change(7);
    }
    return -1;
}

inline int AttackOrStop() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            Order(6, 1);
            return Change(9);
        }
        return -1;
    }
    Order(0, 0);
    return Change(1);
}

inline int SwingOrStop() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            Order(4, lbl_807C68C0.mTarget);
            return Change(5);
        }
        return -1;
    }
    Order(0, 0);
    return Change(1);
}

inline int CastOrStop() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            Order(7, 0);
            return Change(9);
        }
        return -1;
    }
    Order(0, 0);
    return Change(1);
}

inline int SwingOrWait() {
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
        Order(4, lbl_807C68C0.mTarget);
        return Change(5);
    }
    if (lbl_807C68C0.mOrderDone) {
        Order(0, Random(lbl_807C68C0.mWaitTimeMean, lbl_807C68C0.mWaitTimeWidth));
        return Change(7);
    }
    return -1;
}

inline int SwingAfterWait() {
    if (lbl_807C68C0.mOrderDone) {
        Order(4, lbl_807C68C0.mTarget, Random(lbl_807C68C0.mAttackTimeMean, lbl_807C68C0.mAttackTimeWidth));
        return Change(5);
    }
    return -1;
}

inline int Combo() {
    if (lbl_807C68C0.mTargetDistance > lbl_807C68C0.mUnk30 * 2) {
        return Change(6);
    }
    if (lbl_807C68C0.mOrderDone) {
        Order(5, 1);
        return Change(8);
    }
    return -1;
}

inline int ApproachOrAttack() {
    if (lbl_807C68C0.mOrderDone) {
        if (lbl_807C68C0.mTargetDistance > fn_8001BD14(lbl_807C68C0.mSelf)) {
            Approach(lbl_807C68C0.mTarget);
            return Change(6);
        }
        Order(6, 1);
        return Change(9);
    }
    return -1;
}

inline int ApproachOrCast() {
    if (lbl_807C68C0.mOrderDone) {
        if (lbl_807C68C0.mTargetDistance > lbl_807C68C0.mUnk44) {
            Approach(lbl_807C68C0.mTarget);
            return Change(6);
        }
        Order(7, 0);
        return Change(9);
    }
    return -1;
}

inline int TripleShot() {
    if (lbl_807C68C0.mOrderDone && HasTarget()) {
        Order(6, 3);
        return Change(9);
    }
    return -1;
}

inline int SecondMagic(CharaTask* chara) {
    if (fn_8001BCB4(chara, 1)) {
        if (fn_8001BC80(chara, 1)) {
            return -1;
        }
        if (fn_8001BC38(chara, 1)) {
            return Change(9);
        }
        return -1;
    }
    return -1;
}

inline int UseSkill(CharaTask* chara) {
    int state = fn_8003D084(chara);
    if (state == 4) {
        Order(2, lbl_807C68C0.mSkillId);
        return Change(4);
    }
    if (state == 1) {
        Order(0, 15);
        return Change(1);
    }
    return -1;
}

namespace AI {
namespace Script {

class AI_archer_attack01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_archer_guard01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_arganan01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_buffer_attackstable01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_buffer_guard01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_buffer_guard02 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_buffer_pointguard01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc05();
    virtual int VFunc08();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_em_archer_attack02 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc03();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_em_bridge_archer : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_em_monster_attack01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc08();
    virtual int VFunc14();
};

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

class AI_em_sword_attack01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc14();
};

class AI_em_sword_attack02 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc14();
};

class AI_em_sword_pointguard01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc08();
    virtual int VFunc14();
};

class AI_em_type003 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc05();
    virtual int VFunc08();
    virtual int VFunc14();
};

class AI_em_type010 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc05();
    virtual int VFunc08();
    virtual int VFunc14();
};

class AI_em_type102 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_em_type103 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_em_type104 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_em_type105 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_em_type106 : public CharaAi {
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

class AI_fr_archer_pick01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_fr_buffer_pick01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_fr_follow_player : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc03();
    virtual int VFunc06();
};

class AI_fr_magic_pick01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_fr_magic_pick02 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_fr_runaway : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc03();
    virtual int VFunc04();
    virtual int VFunc07();
    virtual int VFunc14();
};

class AI_fr_sword_attack01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc14();
};

class AI_fr_sword_pick01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc14();
};

class AI_fr_sword_pointguard : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc05();
    virtual int VFunc08();
    virtual int VFunc14();
};

class AI_fr_sword_pointguard01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc08();
    virtual int VFunc14();
};

class AI_fr_type005 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc05();
    virtual int VFunc08();
    virtual int VFunc14();
};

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

class AI_jackal01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_magic_attack01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_magic_attack01_2 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_magic_attack02 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_magic_attackstable01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_magic_cure01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_magic_guard01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_magic_guard01_2 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_magic_guard02 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc09();
    virtual int VFunc14();
};

class AI_np_approach : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc03();
    virtual int VFunc06();
    virtual int VFunc11();
};

class AI_np_approach_plus : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc03();
    virtual int VFunc06();
    virtual int VFunc11();
};

class AI_np_follow_player : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc03();
    virtual int VFunc06();
};

class AI_np_tagger_random : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc03();
};

class AI_np_type001 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc03();
};

class AI_np_type002 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc03();
    virtual int VFunc06();
};

class AI_np_type003 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc03();
    virtual int VFunc06();
};

class AI_np_type004 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc03();
    virtual int VFunc06();
};

class AI_np_type005 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc03();
    virtual int VFunc06();
};

class AI_np_wait_reaction : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc11();
};

class AI_np_wait_reaction_minus : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc11();
};

class AI_np_wait_reaction_minus2 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc11();
};

class AI_np_wait_reaction_plus : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc11();
};

class AI_quark01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc12();
    virtual int VFunc13();
    virtual int VFunc14();
};

class AI_quark02 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc14();
};

class AI_silence_guard01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc07();
    virtual int VFunc14();
};

class AI_sword_guard01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc04();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc07();
    virtual int VFunc08();
    virtual int VFunc12();
    virtual int VFunc14();
};

class AI_sword_leaderguard01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc08();
    virtual int VFunc14();
};

class AI_sword_leaderguard02 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc08();
    virtual int VFunc14();
};

class AI_sword_leaderguard03 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc08();
    virtual int VFunc14();
};

class AI_sword_pointguard01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc05();
    virtual int VFunc06();
    virtual int VFunc08();
    virtual int VFunc14();
};

class AI_return_guard01 : public CharaAi {
public:
    virtual int VFunc00();
    virtual int VFunc01();
    virtual int VFunc13();
    virtual int VFunc14();
};

}  // namespace Script
}  // namespace AI

int fn_8001ECD0(AI::Script::CharaAi* ai, int state) {
    switch (state) {
    case 0:
        return ai->VFunc00();
    case 1:
        return ai->VFunc01();
    case 2:
        return ai->VFunc02();
    case 3:
        return ai->VFunc03();
    case 4:
        return ai->VFunc04();
    case 5:
        return ai->VFunc05();
    case 6:
        return ai->VFunc06();
    case 7:
        return ai->VFunc07();
    case 8:
        return ai->VFunc08();
    case 9:
        return ai->VFunc09();
    case 10:
        return ai->VFunc10();
    case 11:
        return ai->VFunc11();
    case 12:
        return ai->VFunc12();
    case 13:
        return ai->VFunc13();
    case 14:
        return ai->VFunc14();
    default:
        return -1;
    }
}

using namespace AI::Script;

int AI_archer_attack01::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mUnk30;
    lbl_807C6A40.mVar[3] = 90;
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_archer_attack01::VFunc06() {
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = AttackOrStop();
        if (state == 6) {
            int next = fn_8003CDB0();
            if (next == 9) {
                return Change(9);
            }
            if (next == 4) {
                return Change(4);
            }
            return -1;
        }
        if (state == 1) {
            return Change(1);
        }
        if (state == 9) {
            return Change(9);
        }
        return -1;
    }
    int state = SwingOrStop();
    if (state == 5) {
        return Change(5);
    }
    if (state == 1) {
        return Change(1);
    }
    if (state == 6) {
        if (lbl_807C68C0.mStateTime < lbl_807C6A40.mVar[3]) {
            return -1;
        }
        if (Select634()) {
            Order(2, lbl_807C68C0.mSkillId);
            return Change(4);
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
        Order(4, lbl_807C68C0.mTarget);
        return Change(5);
    }
    return -1;
}

int AI_archer_attack01::VFunc04() {
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = Wait();
        if (state == 7) {
            return Change(7);
        }
        return -1;
    }
    int state = SwingOrWait();
    if (state == 5) {
        return Change(5);
    }
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_archer_attack01::VFunc07() {
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = ApproachOrAttack();
        if (state == 9) {
            return Change(9);
        }
        if (state == 6) {
            int next = fn_8003CDB0();
            if (next == 6) {
                return Change(6);
            }
            if (next == 4) {
                return Change(4);
            }
            if (next == 9) {
                return Change(9);
            }
            return -1;
        }
        return -1;
    }
    int state = Move();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_archer_attack01::VFunc14() {
    int state = fn_8001FB08();
    if (state == 0) {
        return Change(0);
    }
    state = EnterStep();
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_archer_attack01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mVar[1] == 0) {
            int next = fn_8003CDB0();
            if (next == 6) {
                return Change(6);
            }
            if (next == 9) {
                return Change(9);
            }
            if (next == 4) {
                return Change(4);
            }
            return -1;
        }
        int next = fn_8003DBA4();
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_archer_attack01::VFunc05() {
    int state = Combo();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    if (state == 8) {
        return Change(8);
    }
    return -1;
}

int AI_archer_attack01::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_archer_attack01::VFunc09() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int fn_8001FB08() {
    if (lbl_807C6A40.mVar[1] == 0) {
        if (lbl_807C68C0.mTargetDistance < lbl_807C6A40.mVar[2]) {
            lbl_807C6A40.mVar[1] = 1;
            lbl_807C6A40.mUnk0C = 1;
            lbl_807C6A40.mChanged = 1;
            Order(0, 0);
            return 0;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDistance >= lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mVar[1] = 0;
        lbl_807C6A40.mUnk0C = 0;
        lbl_807C6A40.mChanged = 1;
        Order(0, 0);
        return 0;
    }
    return -1;
}

int AI_archer_guard01::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mUnk30;
    lbl_807C6A40.mVar[3] = 90;
    lbl_807C6A40.mVar[4] = 60;
    lbl_807C6A40.mVar[5] = 100;
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_archer_guard01::VFunc06() {
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 1) {
        return Change(1);
    }
    if (attacked == 10) {
        return Change(1);
    }
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = AttackOrStop();
        if (state == 9) {
            return Change(9);
        }
        if (state == 6) {
            int next = fn_8003CDB0();
            if (next == 9) {
                return Change(9);
            }
            if (next == 6) {
                return -1;
            }
            if (next == 4) {
                return Change(4);
            }
            return -1;
        }
        if (state == 1) {
            return Change(1);
        }
        return -1;
    }
    int state = SwingOrStop();
    if (state == 5) {
        return Change(5);
    }
    if (state == 1) {
        return Change(1);
    }
    if (state == 6) {
        if (lbl_807C68C0.mStateTime < lbl_807C6A40.mVar[3]) {
            return -1;
        }
        if (Select634()) {
            Order(2, lbl_807C68C0.mSkillId);
            return Change(4);
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
        Order(4, lbl_807C68C0.mTarget);
        return Change(5);
    }
    return -1;
}

int AI_archer_guard01::VFunc04() {
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = Wait();
        if (state == 7) {
            return Change(7);
        }
        return -1;
    }
    int state = SwingOrWait();
    if (state == 5) {
        return Change(5);
    }
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_archer_guard01::VFunc07() {
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 1) {
        return Change(1);
    }
    if (attacked == 10) {
        return Change(1);
    }
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = ApproachOrAttack();
        if (state == 9) {
            return Change(9);
        }
        if (state == 6) {
            int next = fn_8003CDB0();
            if (next == 6) {
                return Change(6);
            }
            if (next == 4) {
                return Change(4);
            }
            return -1;
        }
        return -1;
    }
    int state = Move();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_archer_guard01::VFunc14() {
    int state = fn_800209F0();
    if (state == 0) {
        return Change(0);
    }
    state = EnterStep();
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_archer_guard01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C68C0.mOrderDone) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
            if (attacked == 1) {
                return Change(1);
            }
            if (attacked == 10) {
                return Change(1);
            }
            if (lbl_807C6A40.mVar[1] == 0) {
                int next = fn_8003CDB0();
                if (next == 6) {
                    return Change(6);
                }
                if (next == 4) {
                    return Change(4);
                }
                return -1;
            }
            int next = fn_8003DBA4();
            if (next == 6) {
                return Change(6);
            }
            if (next == 4) {
                return Change(4);
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI_archer_guard01::VFunc05() {
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 10) {
        return Change(1);
    }
    if (attacked == 1) {
        return Change(1);
    }
    int state = Combo();
    if (state == 8) {
        return Change(8);
    }
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_archer_guard01::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_archer_guard01::VFunc09() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int fn_800209F0() {
    if (lbl_807C6A40.mVar[1] == 0) {
        if (lbl_807C68C0.mTargetDistance < lbl_807C6A40.mVar[2]) {
            lbl_807C6A40.mVar[1] = 1;
            lbl_807C6A40.mUnk0C = 1;
            lbl_807C6A40.mChanged = 1;
            Order(0, 0);
            return 0;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDistance >= lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mVar[1] = 0;
        lbl_807C6A40.mUnk0C = 0;
        lbl_807C6A40.mChanged = 1;
        Order(0, 0);
        return 0;
    }
    return -1;
}

int AI_arganan01::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[4] = 80;
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_arganan01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            if (fn_8001BF4C(lbl_807C68C0.mSelf)) {
                Order(16, 0);
                lbl_807C6A40.mChanged = 1;
                fn_8001BADC(lbl_807C68C0.mSelf, 1);
                return 6;
            }
            if (lbl_807C68C0.mHpPercent > lbl_807C6A40.mVar[4]) {
                if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
                    Order(0, 30);
                    return Change(1);
                }
                if (Select5DC()) {
                    Order(2, lbl_807C68C0.mSkillId);
                    return Change(4);
                }
                Order(0, 30);
                return Change(1);
            }
            if (IsReloading(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[1] + 1)) {
                return -1;
            }
            Order(7, lbl_807C6A40.mVar[1], lbl_807C68C0.mSelf);
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[1]++;
            if (fn_8001BCB4(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[1])) {
                return 9;
            }
            lbl_807C6A40.mVar[1] = 0;
            return 9;
        }
        return -1;
    }
    return -1;
}

int AI_arganan01::VFunc04() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_arganan01::VFunc07() {
    if (fn_8001BF4C(lbl_807C68C0.mSelf)) {
        Order(16, 0);
        lbl_807C6A40.mChanged = 1;
        fn_8001BADC(lbl_807C68C0.mSelf, 1);
        return 6;
    }
    int state = Stop();
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_arganan01::VFunc09() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_arganan01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_arganan01::VFunc06() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_buffer_attackstable01::VFunc00() {
    lbl_807C6A40.mVar[4] = 60;
    lbl_807C6A40.mVar[5] = 80;
    lbl_807C6A40.mChanged = 1;
    Order(0, 0);
    return 1;
}

int AI_buffer_attackstable01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            if (IsReloading(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[1] + 1)) {
                Order(0, 30);
                return Change(1);
            }
            if (fn_8001BC38(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[1])) {
                Order(7, lbl_807C6A40.mVar[1], lbl_807C68C0.mSelf);
                lbl_807C6A40.mChanged = 1;
                lbl_807C6A40.mVar[1]++;
                if (fn_8001BCB4(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[1])) {
                    return 9;
                }
                lbl_807C6A40.mVar[1] = 0;
                return 9;
            }
            Order(0, 30);
            return Change(1);
        }
        return -1;
    }
    return -1;
}

int AI_buffer_attackstable01::VFunc09() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_buffer_attackstable01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_buffer_guard01::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[4] = 60;
    lbl_807C6A40.mVar[5] = 80;
    lbl_807C6A40.mChanged = 1;
    Order(0, 0);
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_buffer_guard01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            if (fn_8001BF4C(lbl_807C68C0.mSelf)) {
                Order(16, 0);
                lbl_807C6A40.mChanged = 1;
                fn_8001BADC(lbl_807C68C0.mSelf, 1);
                return 6;
            }
            if (IsReloading(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[1] + 1)) {
                int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
                if (attacked == 1) {
                    return Change(1);
                }
                if (attacked == 10) {
                    return Change(1);
                }
                if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
                    Order(0, 30);
                    return Change(1);
                }
                if (Select5DC()) {
                    Order(2, lbl_807C68C0.mSkillId);
                    return Change(4);
                }
                Order(0, 30);
                return Change(1);
            }
            if (fn_8001BC38(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[1])) {
                Order(7, lbl_807C6A40.mVar[1], lbl_807C68C0.mSelf);
                lbl_807C6A40.mChanged = 1;
                lbl_807C6A40.mVar[1]++;
                if (fn_8001BCB4(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[1])) {
                    return 9;
                }
                lbl_807C6A40.mVar[1] = 0;
                return 9;
            }
            int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
            if (attacked == 1) {
                return Change(1);
            }
            if (attacked == 10) {
                return Change(1);
            }
            if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
                Order(0, 30);
                return Change(1);
            }
            if (Select5DC()) {
                Order(2, lbl_807C68C0.mSkillId);
                return Change(4);
            }
            Order(0, 30);
            return Change(1);
        }
        return -1;
    }
    return -1;
}

int AI_buffer_guard01::VFunc04() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_buffer_guard01::VFunc07() {
    if (fn_8001BF4C(lbl_807C68C0.mSelf)) {
        Order(16, 0);
        lbl_807C6A40.mChanged = 1;
        fn_8001BADC(lbl_807C68C0.mSelf, 1);
        return 6;
    }
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 1) {
        return Change(1);
    }
    if (attacked == 10) {
        return Change(1);
    }
    int state = Stop();
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_buffer_guard01::VFunc09() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_buffer_guard01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_buffer_guard01::VFunc06() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_buffer_guard02::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[4] = 60;
    lbl_807C6A40.mVar[5] = 80;
    lbl_807C6A40.mChanged = 1;
    Order(0, 0);
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_buffer_guard02::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            if (fn_8001BF4C(lbl_807C68C0.mSelf)) {
                Order(16, 0);
                lbl_807C6A40.mChanged = 1;
                fn_8001BADC(lbl_807C68C0.mSelf, 1);
                return 6;
            }
            if (lbl_807C6A40.mVar[1] > 0) {
                if (!fn_8001BC80(lbl_807C68C0.mSelf, 0)) {
                    lbl_807C6A40.mVar[1] = 0;
                    lbl_807C6A40.mChanged = 1;
                }
            }
            if (IsReloading(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[1] + 1)) {
                int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
                if (attacked == 1) {
                    return Change(1);
                }
                if (attacked == 10) {
                    return Change(1);
                }
                if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
                    Order(0, 30);
                    return Change(1);
                }
                if (Select5DC()) {
                    Order(2, lbl_807C68C0.mSkillId);
                    return Change(4);
                }
                Order(0, 30);
                return Change(1);
            }
            if (fn_8001BC38(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[1])) {
                Order(7, lbl_807C6A40.mVar[1], lbl_807C68C0.mSelf);
                lbl_807C6A40.mChanged = 1;
                lbl_807C6A40.mVar[1]++;
                if (fn_8001BCB4(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[1])) {
                    return 9;
                }
                lbl_807C6A40.mVar[1] = 0;
                return 9;
            }
            int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
            if (attacked == 1) {
                return Change(1);
            }
            if (attacked == 10) {
                return Change(1);
            }
            if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
                Order(0, 30);
                return Change(1);
            }
            if (Select5DC()) {
                Order(2, lbl_807C68C0.mSkillId);
                return Change(4);
            }
            Order(0, 30);
            return Change(1);
        }
        return -1;
    }
    return -1;
}

int AI_buffer_guard02::VFunc04() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_buffer_guard02::VFunc07() {
    if (fn_8001BF4C(lbl_807C68C0.mSelf)) {
        Order(16, 0);
        lbl_807C6A40.mChanged = 1;
        fn_8001BADC(lbl_807C68C0.mSelf, 1);
        return 6;
    }
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 1) {
        return Change(1);
    }
    if (attacked == 10) {
        return Change(1);
    }
    int state = Stop();
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_buffer_guard02::VFunc09() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_buffer_guard02::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_buffer_guard02::VFunc06() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_buffer_pointguard01::VFunc00() {
    lbl_807C6A40.mVar[1] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[2];
    lbl_807C6A40.mVar[3] = lbl_807C68C0.mParam[3];
    lbl_807C6A40.mVar[4] = lbl_807C68C0.mParam[4];
    lbl_807C6A40.mVar[15] = 0;
    return Change(1);
}

int AI_buffer_pointguard01::VFunc01() {
    if (EnterStep() == 1) {
        if (lbl_807C6A40.mVar[15] == 0) {
            return -1;
        }
        lbl_807C6A40.mVar[15] = 0;
        lbl_807C6A40.mChanged = 1;
        Order(0, 0);
        return 1;
    }
    if (fn_8001BC38(lbl_807C68C0.mSelf, 0)) {
        if (fn_8001BC80(lbl_807C68C0.mSelf, 0)) {
            if (PointDistance(lbl_807C6A40.mVar[1], lbl_807C68C0.mTarget) < lbl_807C6A40.mVar[2]) {
                lbl_807C6A40.mUnk0C = 1;
                lbl_807C6A40.mChanged = 1;
                lbl_807C6A40.mVar[15] = 0;
                Order(4, lbl_807C68C0.mTarget, AttackTime());
                return 5;
            }
            if (lbl_807C6A40.mVar[15] == 0) {
                lbl_807C6A40.mVar[15] = 1;
                lbl_807C6A40.mChanged = 1;
                Order(8, lbl_807C6A40.mVar[1], lbl_807C6A40.mVar[2]);
                return 1;
            }
            return -1;
        }
        if (lbl_807C6A40.mVar[10] <= 0) {
            Order(7, 0, lbl_807C68C0.mSelf);
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[3];
            return 9;
        }
        if (PointDistance(lbl_807C6A40.mVar[1], lbl_807C68C0.mTarget) < lbl_807C6A40.mVar[2]) {
            lbl_807C6A40.mUnk0C = 1;
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[15] = 0;
            Order(4, lbl_807C68C0.mTarget, AttackTime());
            return 5;
        }
        if (lbl_807C6A40.mVar[15] == 0) {
            lbl_807C6A40.mVar[15] = 1;
            lbl_807C6A40.mChanged = 1;
            Order(8, lbl_807C6A40.mVar[1], lbl_807C6A40.mVar[2]);
            return 1;
        }
        return -1;
    }
    if (PointDistance(lbl_807C6A40.mVar[1], lbl_807C68C0.mTarget) < lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mUnk0C = 1;
        lbl_807C6A40.mChanged = 1;
        lbl_807C6A40.mVar[15] = 0;
        Order(4, lbl_807C68C0.mTarget, AttackTime());
        return 5;
    }
    if (lbl_807C6A40.mVar[15] == 0) {
        lbl_807C6A40.mVar[15] = 1;
        lbl_807C6A40.mChanged = 1;
        Order(8, lbl_807C6A40.mVar[1], lbl_807C6A40.mVar[2]);
        return 1;
    }
    return -1;
}

int AI_buffer_pointguard01::VFunc09() {
    if (lbl_807C68C0.mOrderDone) {
        return Change(1);
    }
    return -1;
}

int AI_buffer_pointguard01::VFunc05() {
    if (PointDistance(lbl_807C6A40.mVar[1], lbl_807C68C0.mTarget) < lbl_807C6A40.mVar[2]) {
        if (fn_8001BC80(lbl_807C68C0.mSelf, 0)) {
            if (lbl_807C68C0.mOrderDone && lbl_807C6A40.mVar[4] == 1) {
                if (fn_8001BE00(lbl_807C68C0.mTarget)) {
                    Order(5, 1);
                    return Change(8);
                }
                return Change(1);
            }
            return -1;
        }
        if (lbl_807C6A40.mVar[10] <= 0) {
            lbl_807C6A40.mUnk0C = 0;
            return Change(1);
        }
        if (lbl_807C68C0.mOrderDone && lbl_807C6A40.mVar[4] == 1) {
            if (fn_8001BE00(lbl_807C68C0.mTarget)) {
                Order(5, 1);
                return Change(8);
            }
            return Change(1);
        }
        return -1;
    }
    lbl_807C6A40.mUnk0C = 0;
    lbl_807C6A40.mChanged = 1;
    if (lbl_807C6A40.mVar[15] == 0) {
        lbl_807C6A40.mVar[15] = 1;
        Order(8, lbl_807C6A40.mVar[1], lbl_807C6A40.mVar[2]);
        return 1;
    }
    return 1;
}

int AI_buffer_pointguard01::VFunc14() {
    if (lbl_807C6A40.mVar[10] > 0) {
        if (fn_8001BC80(lbl_807C68C0.mSelf, 0)) {
            int state = EnterStep();
            if (state == 1) {
                return Change(1);
            }
            return -1;
        }
        lbl_807C6A40.mVar[10]--;
        lbl_807C6A40.mChanged = 1;
        if (EnterStep() == 1) {
            return 1;
        }
        return -1;
    }
    int state = EnterStep();
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_buffer_pointguard01::VFunc08() {
    if (lbl_807C68C0.mOrderDone) {
        return Change(1);
    }
    return -1;
}

int AI_em_archer_attack02::VFunc00() {
    lbl_807C6A40.mVar[2] = 30;
    lbl_807C6A40.mVar[3] = 90;
    lbl_807C6A40.mVar[4] = lbl_807C68C0.mParam[1];
    return Change(1);
}

int AI_em_archer_attack02::VFunc06() {
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = AttackOrStop();
        if (state == 1) {
            return Change(1);
        }
        if (state == 9) {
            return Change(9);
        }
        if (state == 6) {
            int next = fn_8003CDB0();
            if (next == 4) {
                return Change(4);
            }
            if (next == 9) {
                return Change(9);
            }
            return -1;
        }
        return -1;
    }
    int state = SwingOrStop();
    if (state == 5) {
        return Change(5);
    }
    if (state == 1) {
        return Change(1);
    }
    if (state == 6) {
        if (lbl_807C68C0.mStateTime < lbl_807C6A40.mVar[3]) {
            return -1;
        }
        if (Select634()) {
            Order(2, lbl_807C68C0.mSkillId);
            return Change(4);
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
        Order(4, lbl_807C68C0.mTarget);
        return Change(5);
    }
    return -1;
}

int AI_em_archer_attack02::VFunc04() {
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = Wait();
        if (state == 7) {
            return Change(7);
        }
        return -1;
    }
    int state = SwingOrWait();
    if (state == 5) {
        return Change(5);
    }
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_em_archer_attack02::VFunc07() {
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = ApproachOrAttack();
        if (state == 6) {
            int next = fn_8003CDB0();
            if (next == 6) {
                return Change(6);
            }
            if (next == 9) {
                return Change(9);
            }
            if (next == 4) {
                return Change(4);
            }
            return -1;
        }
        if (state == 9) {
            return Change(9);
        }
        return -1;
    }
    int state = Move();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_em_archer_attack02::VFunc14() {
    int state = fn_80023C84();
    if (state == 0) {
        return Change(0);
    }
    state = EnterStep();
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_em_archer_attack02::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mVar[5] == 0) {
            MoveToPoint(lbl_807C6A40.mVar[4], 20);
            lbl_807C6A40.mVar[5] = 1;
            return Change(3);
        }
        if (lbl_807C6A40.mVar[1] == 0) {
            int next = fn_8003CDB0();
            if (next == 4) {
                return Change(4);
            }
            if (next == 9) {
                return Change(9);
            }
            if (next == 6) {
                return Change(6);
            }
            return -1;
        }
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_em_archer_attack02::VFunc05() {
    int state = Combo();
    if (state == 8) {
        return Change(8);
    }
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_em_archer_attack02::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_em_archer_attack02::VFunc09() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_em_archer_attack02::VFunc03() {
    if (lbl_807C68C0.mOrderDone) {
        return Change(7);
    }
    return -1;
}

int fn_80023C84() {
    if (lbl_807C6A40.mVar[1] == 0) {
        if (lbl_807C68C0.mTargetDistance < lbl_807C6A40.mVar[2]) {
            lbl_807C6A40.mVar[1] = 1;
            lbl_807C6A40.mUnk0C = 1;
            lbl_807C6A40.mChanged = 1;
            Order(0, 0);
            return 0;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDistance >= lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mVar[1] = 0;
        lbl_807C6A40.mUnk0C = 0;
        lbl_807C6A40.mChanged = 1;
        Order(0, 0);
        return 0;
    }
    return -1;
}

int AI_em_bridge_archer::VFunc00() {
    lbl_807C6A40.mVar[1] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[2];
    return Change(1);
}

int AI_em_bridge_archer::VFunc09() {
    if (lbl_807C68C0.mOrderDone) {
        if (HasTarget()) {
            Shoot(lbl_807C6A40.mVar[1]);
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_em_bridge_archer::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (Select5DC()) {
        VFunc04();
        return Change(9);
    }
    Order(0, lbl_807C6A40.mVar[2]);
    return Change(9);
}

int AI_em_bridge_archer::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_em_bridge_archer::VFunc04() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, lbl_807C6A40.mVar[2]);
        return Change(9);
    }
    return -1;
}

int AI_em_bridge_archer::VFunc07() {
    if (lbl_807C68C0.mOrderDone) {
        return Change(1);
    }
    return -1;
}

int AI_em_monster_attack01::VFunc00() {
    lbl_807C6A40.mVar[2] = 15;
    return Change(1);
}

int AI_em_monster_attack01::VFunc05() {
    int state = Combo();
    if (state == 6) {
        Approach(lbl_807C68C0.mTarget);
        return Change(6);
    }
    if (state == 8) {
        return Change(8);
    }
    return -1;
}

int AI_em_monster_attack01::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_em_monster_attack01::VFunc06() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            Order(4, lbl_807C68C0.mTarget, lbl_807C6A40.mVar[2]);
            return Change(5);
        }
        if (lbl_807C68C0.mStateTime < lbl_807C6A40.mVar[1]) {
            if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
                Order(4, lbl_807C68C0.mTarget, lbl_807C6A40.mVar[2]);
                return Change(5);
            }
            return -1;
        }
        return -1;
    }
    Order(0, 0);
    return Change(1);
}

int AI_em_monster_attack01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_em_monster_attack01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        Approach(lbl_807C68C0.mTarget);
        return Change(6);
    }
    return -1;
}

int AI_em_scout::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (HasTarget()) {
        int state = fn_80024BC0();
        if (state == 3) {
            return Change(3);
        }
        if (state == 7) {
            return Change(7);
        }
        if (state == 5) {
            return Change(5);
        }
        if (state == 8) {
            return Change(8);
        }
        if (state == 1) {
            return Change(1);
        }
        return -1;
    }
    return -1;
}

int AI_em_scout::VFunc00() {
    lbl_807C6A40.mVar[1] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[2];
    lbl_807C6A40.mVar[3] = lbl_807C68C0.mParam[3];
    lbl_807C6A40.mVar[4] = 0;
    lbl_807C6A40.mVar[5] = 0;
    lbl_807C6A40.mVar[6] = 0;
    return Change(1);
}

int AI_em_scout::VFunc14() {
    lbl_807C6A40.mVar[10] = Distance(lbl_807C68C0.mSelf, lbl_807C68C0.mTarget);
    lbl_807C6A40.mChanged = 1;
    if (EnterStep() == 1) {
        Order(0, 0);
        return 1;
    }
    return -1;
}

int AI_em_scout::VFunc09() {
    if (lbl_807C68C0.mOrderDone) {
        Order(6, 1);
        lbl_807C6A40.mChanged = 1;
        lbl_807C6A40.mVar[4] = 2;
        return 1;
    }
    fn_8001C068(lbl_807C68C0.mSelf, "まだ隠れられていない");
    lbl_807C6A40.mChanged = 1;
    return -1;
}

int AI_em_scout::VFunc07() {
    if (Select5DC()) {
        Order(2, lbl_807C68C0.mSkillId);
        lbl_807C6A40.mChanged = 1;
        lbl_807C6A40.mVar[4] = 1;
        return 9;
    }
    fn_8001C068(lbl_807C68C0.mSelf, "隠れるポイント未発見");
    lbl_807C6A40.mChanged = 1;
    Order(6, 1);
    lbl_807C6A40.mVar[4] = 3;
    return 1;
}

int AI_em_scout::VFunc08() {
    Order(20, "CH_PSN_MEET04C");
    lbl_807C6A40.mChanged = 1;
    lbl_807C6A40.mVar[4] = 5;
    return 1;
}

int AI_em_scout::VFunc03() {
    Order(1, FindEscapePoint());
    lbl_807C6A40.mChanged = 1;
    lbl_807C6A40.mVar[5] = 1;
    return 1;
}

int AI_em_scout::VFunc05() {
    Order(7, 0, lbl_807C68C0.mTarget);
    lbl_807C6A40.mChanged = 1;
    lbl_807C6A40.mVar[4] = 6;
    return 1;
}

int fn_80024BC0() {
    lbl_807C6A40.mChanged = 1;
    lbl_807C6A40.mVar[11]++;
    if (lbl_807C6A40.mVar[5] >= 1) {
        lbl_807C6A40.mVar[5]++;
        if (lbl_807C6A40.mVar[5] >= 90) {
            lbl_807C6A40.mVar[5] = 0;
            return 1;
        }
        return 1;
    }
    lbl_807C6A40.mVar[12]++;
    if (lbl_807C6A40.mVar[4] >= 1) {
        if (lbl_807C68C0.mOrderDone) {
            lbl_807C6A40.mVar[13]++;
            if (lbl_807C6A40.mVar[4] < 5) {
                lbl_807C6A40.mVar[4] = 0;
                lbl_807C6A40.mVar[6] = rand() % 8 + 1;
                if (lbl_807C6A40.mVar[6] <= 4) {
                    return 3;
                }
                return 5;
            }
            lbl_807C6A40.mVar[4] = 0;
            if (Distance(lbl_807C68C0.mSelf, lbl_807C68C0.mTarget) <= lbl_807C6A40.mVar[2]) {
                return 7;
            }
            return 3;
        }
        return 1;
    }
    if (Distance(lbl_807C68C0.mSelf, lbl_807C68C0.mTarget) <= lbl_807C6A40.mVar[2]) {
        return 7;
    }
    return 3;
}

int AI_em_sword_attack01::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[1] = 90;
    lbl_807C6A40.mVar[2] = 15;
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_em_sword_attack01::VFunc07() {
    int state = Move();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_em_sword_attack01::VFunc04() {
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
        Order(4, lbl_807C68C0.mTarget, lbl_807C6A40.mVar[2]);
        return Change(5);
    }
    if (lbl_807C68C0.mOrderDone) {
        Order(0, WaitTime());
        return Change(7);
    }
    return -1;
}

int AI_em_sword_attack01::VFunc05() {
    int state = Combo();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    if (state == 8) {
        return Change(8);
    }
    return -1;
}

int AI_em_sword_attack01::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_em_sword_attack01::VFunc06() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            Order(4, lbl_807C68C0.mTarget, lbl_807C6A40.mVar[2]);
            return Change(5);
        }
        if (lbl_807C68C0.mStateTime < lbl_807C6A40.mVar[1]) {
            if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
                Order(4, lbl_807C68C0.mTarget, lbl_807C6A40.mVar[2]);
                return Change(5);
            }
            return -1;
        }
        if (lbl_807C68C0.mTargetDistance > lbl_807C68C0.mUnk34) {
            if (Select634()) {
                Order(2, lbl_807C68C0.mSkillId);
                return Change(4);
            }
        }
        return -1;
    }
    Order(0, 0);
    return Change(1);
}

int AI_em_sword_attack01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_em_sword_attack01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        int next = fn_8003DBA4();
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_em_sword_attack02::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[1] = 90;
    lbl_807C6A40.mVar[2] = 15;
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_em_sword_attack02::VFunc07() {
    int state = Move();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_em_sword_attack02::VFunc04() {
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
        Order(4, lbl_807C68C0.mTarget, lbl_807C6A40.mVar[2]);
        return Change(5);
    }
    if (lbl_807C68C0.mOrderDone) {
        Order(0, WaitTime());
        return Change(7);
    }
    return -1;
}

int AI_em_sword_attack02::VFunc05() {
    int state = Combo();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    if (state == 8) {
        if (rand() % 2 == 0) {
            if (fn_8001BCB4(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[10])) {
                if (fn_8001BC38(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[10])) {
                    Order(7, lbl_807C6A40.mVar[10], lbl_807C68C0.mTarget);
                    lbl_807C6A40.mChanged = 1;
                    lbl_807C6A40.mVar[10]++;
                    if (fn_8001BCB4(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[10])) {
                        return 8;
                    }
                    lbl_807C6A40.mVar[10] = 0;
                    return 8;
                }
                return Change(8);
            }
            return Change(8);
        }
        return Change(8);
    }
    return -1;
}

int AI_em_sword_attack02::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_em_sword_attack02::VFunc06() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            Order(4, lbl_807C68C0.mTarget, lbl_807C6A40.mVar[2]);
            return Change(5);
        }
        if (lbl_807C68C0.mStateTime < lbl_807C6A40.mVar[1]) {
            if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
                Order(4, lbl_807C68C0.mTarget, lbl_807C6A40.mVar[2]);
                return Change(5);
            }
            return -1;
        }
        if (lbl_807C68C0.mTargetDistance > lbl_807C68C0.mUnk34) {
            if (Select634()) {
                Order(2, lbl_807C68C0.mSkillId);
                return Change(4);
            }
        }
        return -1;
    }
    Order(0, 0);
    return Change(1);
}

int AI_em_sword_attack02::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_em_sword_attack02::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        int next = fn_8003DBA4();
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_em_sword_pointguard01::VFunc00() {
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[3] = lbl_807C68C0.mParam[2];
    lbl_807C6A40.mVar[4] = lbl_807C68C0.mParam[3];
    lbl_807C6A40.mVar[5] = lbl_807C68C0.mParam[4];
    lbl_807C6A40.mUnk78[5] = lbl_807C68C0.mParam[5];
    lbl_807C6A40.mVar[10] = 0;
    return Change(1);
}

int AI_em_sword_pointguard01::VFunc05() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mVar[1] == 4) {
            int state = Combo();
            if (state == 6) {
                Approach(lbl_807C68C0.mTarget, (int)(0.8f * lbl_807C68C0.mUnk30));
                return Change(6);
            }
            if (state == 8) {
                return Change(8);
            }
            return -1;
        }
        if (PointDistance(lbl_807C6A40.mUnk78[5], lbl_807C68C0.mSelf) >= lbl_807C6A40.mVar[4]) {
            lbl_807C6A40.mVar[1] = 0;
            return Change(1);
        }
        if (Distance(lbl_807C68C0.mTarget, lbl_807C68C0.mSelf) < 0.5f * lbl_807C68C0.mUnk30) {
            Order(5, 1);
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
            return 8;
        }
        if (lbl_807C6A40.mVar[10] <= 0) {
            Order(5, 1);
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
            return 8;
        }
        lbl_807C6A40.mVar[10]--;
        return Change(-1);
    }
    lbl_807C6A40.mVar[1] = 0;
    return Change(1);
}

int AI_em_sword_pointguard01::VFunc08() {
    if (PointDistance(lbl_807C6A40.mUnk78[5], lbl_807C68C0.mSelf) >= lbl_807C6A40.mVar[4]) {
        lbl_807C6A40.mVar[1] = 0;
        return Change(1);
    }
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_em_sword_pointguard01::VFunc06() {
    int state = SwingOrStop();
    if (state == 5) {
        return Change(5);
    }
    if (state == 1) {
        return Change(1);
    }
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
        Order(4, lbl_807C68C0.mTarget, AttackTime());
        return Change(5);
    }
    return -1;
}

int AI_em_sword_pointguard01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_em_sword_pointguard01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C6A40.mVar[20] == 0) {
        lbl_807C6A40.mChanged = 1;
        lbl_807C6A40.mVar[20] = lbl_807C68C0.mHpPercent;
        if (lbl_807C6A40.mVar[20] - lbl_807C68C0.mHpPercent > 0) {
            lbl_807C6A40.mVar[20] = lbl_807C68C0.mHpPercent;
            lbl_807C6A40.mVar[1] = 3;
        }
    } else if (lbl_807C6A40.mVar[20] - lbl_807C68C0.mHpPercent > 0) {
        lbl_807C6A40.mVar[20] = lbl_807C68C0.mHpPercent;
        lbl_807C6A40.mChanged = 1;
        lbl_807C6A40.mVar[1] = 3;
    }
    if (lbl_807C6A40.mVar[1] == 0) {
        lbl_807C6A40.mVar[1] = 1;
        return Change(-1);
    }
    if (lbl_807C6A40.mVar[1] == 1) {
        Order(8, lbl_807C6A40.mUnk78[5], lbl_807C6A40.mVar[2]);
        lbl_807C6A40.mChanged = 1;
        lbl_807C6A40.mVar[1] = 2;
        return -1;
    }
    if (lbl_807C6A40.mVar[1] == 2) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            if (PointDistance(lbl_807C6A40.mUnk78[5], lbl_807C68C0.mTarget) < lbl_807C6A40.mVar[3]) {
                lbl_807C6A40.mVar[1] = 3;
                lbl_807C6A40.mChanged = 1;
                Order(4, lbl_807C68C0.mTarget);
                return 5;
            }
            if (Distance(lbl_807C68C0.mTarget, lbl_807C68C0.mSelf) < 0.75 * lbl_807C68C0.mUnk30) {
                Order(5, 1);
                lbl_807C6A40.mChanged = 1;
                lbl_807C6A40.mVar[1] = 3;
                lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
                return 8;
            }
            return -1;
        }
        return -1;
    }
    if (lbl_807C6A40.mVar[1] == 3) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            Approach(lbl_807C68C0.mTarget, (int)(0.8f * lbl_807C68C0.mUnk30));
            return Change(6);
        }
        lbl_807C6A40.mVar[1] = 0;
        return Change(-1);
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            Approach(lbl_807C68C0.mTarget, (int)(0.8f * lbl_807C68C0.mUnk30));
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_em_type003::VFunc00() {
    lbl_807C6A40.mVar[1] = 40;
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mChanged = 1;
    ReturnToPoint(lbl_807C6A40.mVar[2], 10);
    return 1;
}

int AI_em_type003::VFunc05() {
    if (PointDistance(lbl_807C6A40.mVar[2], lbl_807C68C0.mTarget) > lbl_807C6A40.mVar[1]) {
        ReturnToPoint(lbl_807C6A40.mVar[2], 10);
        return Change(1);
    }
    if (lbl_807C68C0.mOrderDone) {
        if (fn_8001BAA4(lbl_807C68C0.mSelf, 2)) {
            return -1;
        }
        Slash();
        return Change(8);
    }
    return -1;
}

int AI_em_type003::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_em_type003::VFunc14() {
    if (EnterStep() == 1) {
        ReturnToPoint(lbl_807C6A40.mVar[2], 10);
        return Change(1);
    }
    return -1;
}

int AI_em_type003::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (HasTarget()) {
        if (PointDistance(lbl_807C6A40.mVar[2], lbl_807C68C0.mTarget) < lbl_807C6A40.mVar[1]) {
            Swing(lbl_807C68C0.mTarget);
            return Change(5);
        }
        return -1;
    }
    return -1;
}

int AI_em_type010::VFunc00() {
    lbl_807C6A40.mVar[1] = 40;
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[3] = lbl_807C68C0.mParam[2];
    lbl_807C6A40.mVar[4] = 0;
    lbl_807C6A40.mVar[5] = lbl_807C68C0.mParam[3];
    lbl_807C6A40.mChanged = 1;
    ReturnToPoint(lbl_807C6A40.mVar[2], 10);
    return 1;
}

int AI_em_type010::VFunc01() {
    if (lbl_807C6A40.mVar[4] == 1) {
        if (lbl_807C68C0.mOrderDone) {
            Order(8, lbl_807C6A40.mVar[3], 5);
            return Change(-1);
        }
        return -1;
    }
    if (EnterStep() == 1) {
        return -1;
    }
    if (HasTarget()) {
        if (PointDistance(lbl_807C6A40.mVar[2], lbl_807C68C0.mTarget) < lbl_807C6A40.mVar[1]) {
            Swing(lbl_807C68C0.mTarget);
            return Change(5);
        }
        return -1;
    }
    return -1;
}

int AI_em_type010::VFunc05() {
    if (PointDistance(lbl_807C6A40.mVar[2], lbl_807C68C0.mTarget) > lbl_807C6A40.mVar[1]) {
        ReturnToPoint(lbl_807C6A40.mVar[2], 10);
        return Change(1);
    }
    if (lbl_807C68C0.mOrderDone) {
        if (fn_8001BAA4(lbl_807C68C0.mSelf, 2)) {
            return -1;
        }
        Slash();
        return Change(8);
    }
    return -1;
}

int AI_em_type010::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_em_type010::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    if (lbl_807C6A40.mVar[4] == 1) {
        if (lbl_807C68C0.mHpPercent == 100) {
            lbl_807C6A40.mVar[4] = 0;
            lbl_807C6A40.mChanged = 1;
            ReturnToPoint(lbl_807C6A40.mVar[2], 10);
            return 1;
        }
        return Change(1);
    }
    if (lbl_807C68C0.mHpPercent < lbl_807C6A40.mVar[5]) {
        lbl_807C6A40.mVar[4] = 1;
        lbl_807C6A40.mChanged = 1;
        Order(12, lbl_807C6A40.mVar[3], 5);
        return 1;
    }
    return -1;
}

int AI_em_type102::VFunc00() {
    return Change(1);
}

int AI_em_type102::VFunc09() {
    if (lbl_807C68C0.mOrderDone) {
        if (HasTarget()) {
            Shoot(10);
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_em_type102::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (Select5DC()) {
        VFunc04();
        return Change(9);
    }
    return -1;
}

int AI_em_type102::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_em_type102::VFunc04() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, 210);
        return Change(9);
    }
    return -1;
}

int AI_em_type102::VFunc07() {
    if (lbl_807C68C0.mOrderDone) {
        return Change(1);
    }
    return -1;
}

int AI_em_type103::VFunc09() {
    if (lbl_807C68C0.mOrderDone) {
        if (HasTarget()) {
            Shoot(3);
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_em_type103::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (HasTarget()) {
        if (lbl_807C6A40.mVar[1] == 0) {
            if (Select714()) {
                VFunc04();
                return Change(9);
            }
            if (Select5DC()) {
                VFunc04();
                return Change(9);
            }
            return -1;
        }
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_em_type103::VFunc04() {
    if (lbl_807C6A40.mVar[1] == 0) {
        if (lbl_807C68C0.mOrderDone) {
            Order(0, 180);
            return Change(9);
        }
        return -1;
    }
    int state = SwingOrWait();
    if (state == 5) {
        return Change(5);
    }
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_em_type103::VFunc14() {
    int state = fn_800281A0();
    if (state == 0) {
        return Change(0);
    }
    state = EnterStep();
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_em_type103::VFunc06() {
    if (lbl_807C6A40.mVar[1] == 0) {
        if (lbl_807C68C0.mOrderDone) {
            Order(0, 150);
            return Change(9);
        }
        return -1;
    }
    int state = SwingOrStop();
    if (state == 5) {
        return Change(5);
    }
    if (state == 6) {
        if (lbl_807C68C0.mStateTime < lbl_807C6A40.mVar[3]) {
            return -1;
        }
        if (Select634()) {
            VFunc04();
            return Change(4);
        }
        return -1;
    }
    if (state == 1) {
        return Change(1);
    }
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
        Swing(lbl_807C68C0.mTarget);
        return Change(5);
    }
    return -1;
}

int AI_em_type103::VFunc05() {
    int state = Combo();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    if (state == 8) {
        return Change(8);
    }
    return -1;
}

int AI_em_type103::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_em_type103::VFunc07() {
    if (lbl_807C6A40.mVar[1] == 0) {
        if (lbl_807C68C0.mOrderDone) {
            Order(0, 180);
            return Change(9);
        }
        return -1;
    }
    int state = Move();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_em_type103::VFunc00() {
    lbl_807C6A40.mVar[2] = 30;
    lbl_807C6A40.mVar[3] = 90;
    return Change(1);
}

int fn_800281A0() {
    if (lbl_807C6A40.mVar[1] == 0) {
        if (lbl_807C68C0.mTargetDistance < lbl_807C6A40.mVar[2]) {
            lbl_807C6A40.mVar[1] = 1;
            lbl_807C6A40.mUnk0C = 1;
            lbl_807C6A40.mChanged = 1;
            Order(0, 0);
            return 0;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDistance > lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mVar[1] = 0;
        lbl_807C6A40.mUnk0C = 0;
        lbl_807C6A40.mChanged = 1;
        Order(0, 0);
        return 0;
    }
    return -1;
}

int AI_em_type104::VFunc09() {
    if (lbl_807C68C0.mOrderDone) {
        if (HasTarget()) {
            Shoot(3);
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_em_type104::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (HasTarget()) {
        if (lbl_807C6A40.mVar[1] == 0) {
            if (Select5DC()) {
                VFunc04();
                return Change(9);
            }
            return -1;
        }
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_em_type104::VFunc04() {
    if (lbl_807C6A40.mVar[1] == 0) {
        if (lbl_807C68C0.mOrderDone) {
            Order(0, 90);
            return Change(9);
        }
        return -1;
    }
    int state = SwingOrWait();
    if (state == 5) {
        return Change(5);
    }
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_em_type104::VFunc14() {
    int state = fn_80028D00();
    if (state == 0) {
        return Change(0);
    }
    state = EnterStep();
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_em_type104::VFunc06() {
    if (lbl_807C6A40.mVar[1] == 0) {
        if (lbl_807C68C0.mOrderDone) {
            Order(0, 90);
            return Change(9);
        }
        return -1;
    }
    int state = SwingOrStop();
    if (state == 5) {
        return Change(5);
    }
    if (state == 6) {
        if (lbl_807C68C0.mStateTime < lbl_807C6A40.mVar[3]) {
            return -1;
        }
        if (Select634()) {
            VFunc04();
            return Change(4);
        }
        return -1;
    }
    if (state == 1) {
        return Change(1);
    }
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
        Swing(lbl_807C68C0.mTarget);
        return Change(5);
    }
    return -1;
}

int AI_em_type104::VFunc05() {
    int state = Combo();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    if (state == 8) {
        return Change(8);
    }
    return -1;
}

int AI_em_type104::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_em_type104::VFunc07() {
    if (lbl_807C6A40.mVar[1] == 0) {
        if (lbl_807C68C0.mOrderDone) {
            Order(0, 90);
            return Change(9);
        }
        return -1;
    }
    int state = Move();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_em_type104::VFunc00() {
    lbl_807C6A40.mVar[2] = 30;
    lbl_807C6A40.mVar[3] = 90;
    return Change(1);
}

int fn_80028D00() {
    if (lbl_807C6A40.mVar[1] == 0) {
        if (lbl_807C68C0.mTargetDistance < lbl_807C6A40.mVar[2]) {
            lbl_807C6A40.mVar[1] = 1;
            lbl_807C6A40.mUnk0C = 1;
            lbl_807C6A40.mChanged = 1;
            Order(0, 0);
            return 0;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDistance > lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mVar[1] = 0;
        lbl_807C6A40.mUnk0C = 0;
        lbl_807C6A40.mChanged = 1;
        Order(0, 0);
        return 0;
    }
    return -1;
}

int AI_em_type105::VFunc00() {
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mUnk30;
    lbl_807C6A40.mVar[3] = 0;
    return Change(1);
}

int AI_em_type105::VFunc06() {
    if (lbl_807C6A40.mVar[1] == 0) {
        return Change(9);
    }
    int state = TripleShot();
    if (state == 9) {
        return Change(9);
    }
    return -1;
}

int AI_em_type105::VFunc04() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_em_type105::VFunc07() {
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = ApproachOrAttack();
        if (state == 6) {
            int next = fn_8003CDB0();
            if (next == 6) {
                return Change(6);
            }
            if (next == 4) {
                return Change(4);
            }
            if (next == 9) {
                return Change(9);
            }
            return -1;
        }
        if (state == 9) {
            return Change(9);
        }
        return -1;
    }
    int state = TripleShot();
    if (state == 9) {
        return Change(9);
    }
    return -1;
}

int AI_em_type105::VFunc14() {
    int state = fn_80029500();
    if (state == 0) {
        return Change(0);
    }
    state = EnterStep();
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_em_type105::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mVar[1] == 0) {
            int next = fn_8003CDB0();
            if (next == 4) {
                return Change(4);
            }
            if (next == 6) {
                return Change(6);
            }
            if (next == 9) {
                return Change(9);
            }
            return -1;
        }
        int state = TripleShot();
        if (state == 9) {
            return Change(9);
        }
        return -1;
    }
    return -1;
}

int AI_em_type105::VFunc09() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int fn_80029500() {
    if (lbl_807C6A40.mVar[1] == 0) {
        if (lbl_807C68C0.mTargetDistance < lbl_807C6A40.mVar[2]) {
            lbl_807C6A40.mVar[1] = 1;
            lbl_807C6A40.mChanged = 1;
            Order(0, 0);
            return 0;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDistance > lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mVar[1] = 0;
        lbl_807C6A40.mChanged = 1;
        Order(0, 0);
        return 0;
    }
    return -1;
}

int AI_em_type106::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (HasTarget()) {
        int state = fn_80029B68();
        if (state == 3) {
            return Change(3);
        }
        if (state == 7) {
            return Change(7);
        }
        if (state == 5) {
            return Change(5);
        }
        if (state == 8) {
            return Change(8);
        }
        if (state == 1) {
            return Change(1);
        }
        return -1;
    }
    return -1;
}

int AI_em_type106::VFunc00() {
    lbl_807C6A40.mVar[1] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[2];
    lbl_807C6A40.mVar[3] = lbl_807C68C0.mParam[3];
    lbl_807C6A40.mVar[4] = 0;
    lbl_807C6A40.mVar[5] = 0;
    lbl_807C6A40.mVar[6] = 0;
    return Change(1);
}

int AI_em_type106::VFunc14() {
    lbl_807C6A40.mVar[10] = Distance(lbl_807C68C0.mSelf, lbl_807C68C0.mTarget);
    lbl_807C6A40.mChanged = 1;
    if (EnterStep() == 1) {
        Order(0, 0);
        return 1;
    }
    return -1;
}

int AI_em_type106::VFunc09() {
    if (lbl_807C68C0.mOrderDone) {
        Order(6, 2);
        lbl_807C6A40.mChanged = 1;
        lbl_807C6A40.mVar[4] = 2;
        return 1;
    }
    fn_8001C068(lbl_807C68C0.mSelf, "まだ隠れられていない");
    lbl_807C6A40.mChanged = 1;
    return -1;
}

int AI_em_type106::VFunc07() {
    if (Select5DC()) {
        Order(2, lbl_807C68C0.mSkillId);
        lbl_807C6A40.mChanged = 1;
        lbl_807C6A40.mVar[4] = 1;
        return 9;
    }
    fn_8001C068(lbl_807C68C0.mSelf, "隠れるポイント未発見");
    lbl_807C6A40.mChanged = 1;
    Order(6, 2);
    lbl_807C6A40.mVar[4] = 3;
    return 1;
}

int AI_em_type106::VFunc08() {
    Order(20, "CH_PSN_MEET04C");
    lbl_807C6A40.mChanged = 1;
    lbl_807C6A40.mVar[4] = 5;
    return 1;
}

int AI_em_type106::VFunc03() {
    Order(12, lbl_807C6A40.mVar[1], 5);
    lbl_807C6A40.mChanged = 1;
    lbl_807C6A40.mVar[5] = 1;
    return 1;
}

int AI_em_type106::VFunc05() {
    Order(7, 0, lbl_807C68C0.mSelf);
    lbl_807C6A40.mChanged = 1;
    lbl_807C6A40.mVar[4] = 6;
    return 1;
}

int fn_80029B68() {
    if (lbl_807C6A40.mVar[5] >= 1) {
        lbl_807C6A40.mVar[5]++;
        lbl_807C6A40.mChanged = 1;
        if (lbl_807C6A40.mVar[5] >= 80) {
            lbl_807C6A40.mVar[5] = 0;
            return 1;
        }
        return 1;
    }
    if (lbl_807C6A40.mVar[4] >= 1) {
        if (lbl_807C68C0.mOrderDone) {
            if (lbl_807C6A40.mVar[4] < 5) {
                lbl_807C6A40.mVar[4] = 0;
                lbl_807C6A40.mChanged = 1;
                lbl_807C6A40.mVar[6] = rand() % 8 + 1;
                if (lbl_807C6A40.mVar[6] <= 6) {
                    return 3;
                }
                return 8;
            }
            lbl_807C6A40.mVar[4] = 0;
            lbl_807C6A40.mChanged = 1;
            if (Distance(lbl_807C68C0.mSelf, lbl_807C68C0.mTarget) <= lbl_807C6A40.mVar[2]) {
                return 7;
            }
            return 3;
        }
        return Change(1);
    }
    if (Distance(lbl_807C68C0.mSelf, lbl_807C68C0.mTarget) <= lbl_807C6A40.mVar[2]) {
        return Change(7);
    }
    return Change(3);
}

int AI_fr_archer_pick01::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mUnk30;
    lbl_807C6A40.mVar[3] = 90;
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_fr_archer_pick01::VFunc06() {
    int skill = UseSkill(lbl_807C68C0.mTarget);
    if (skill == 1) {
        return Change(1);
    }
    if (skill == 4) {
        return Change(4);
    }
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = AttackOrStop();
        if (state == 9) {
            return Change(9);
        }
        if (state == 6) {
            int next = fn_8003CDB0();
            if (next == 9) {
                return Change(9);
            }
            if (next == 6) {
                return -1;
            }
            if (next == 4) {
                return Change(4);
            }
            return -1;
        }
        if (state == 1) {
            return Change(1);
        }
        return -1;
    }
    int state = SwingOrStop();
    if (state == 5) {
        return Change(5);
    }
    if (state == 1) {
        return Change(1);
    }
    if (state == 6) {
        if (lbl_807C68C0.mStateTime < lbl_807C6A40.mVar[3]) {
            return -1;
        }
        if (Select634()) {
            Order(2, lbl_807C68C0.mSkillId);
            return Change(4);
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
        Order(4, lbl_807C68C0.mTarget);
        return Change(5);
    }
    return -1;
}

int AI_fr_archer_pick01::VFunc04() {
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = Wait();
        if (state == 7) {
            return Change(7);
        }
        return -1;
    }
    int state = SwingOrWait();
    if (state == 5) {
        return Change(5);
    }
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_fr_archer_pick01::VFunc07() {
    int skill = UseSkill(lbl_807C68C0.mTarget);
    if (skill == 1) {
        return Change(1);
    }
    if (skill == 4) {
        return Change(4);
    }
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = ApproachOrAttack();
        if (state == 9) {
            return Change(9);
        }
        if (state == 6) {
            int next = fn_8003CDB0();
            if (next == 6) {
                return Change(6);
            }
            if (next == 4) {
                return Change(4);
            }
            return -1;
        }
        return -1;
    }
    int state = Move();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_fr_archer_pick01::VFunc14() {
    int state = fn_8002AD40();
    if (state == 0) {
        return Change(0);
    }
    state = EnterStep();
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_fr_archer_pick01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C68C0.mOrderDone) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int skill = UseSkill(lbl_807C68C0.mTarget);
            if (skill == 1) {
                return Change(1);
            }
            if (skill == 4) {
                return Change(4);
            }
            if (lbl_807C6A40.mVar[1] == 0) {
                int next = fn_8003CDB0();
                if (next == 6) {
                    return Change(6);
                }
                if (next == 4) {
                    return Change(4);
                }
                return -1;
            }
            int next = fn_8003DBA4();
            if (next == 6) {
                return Change(6);
            }
            if (next == 4) {
                return Change(4);
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI_fr_archer_pick01::VFunc05() {
    int skill = UseSkill(lbl_807C68C0.mTarget);
    if (skill == 4) {
        return Change(4);
    }
    if (skill == 1) {
        return Change(1);
    }
    int state = Combo();
    if (state == 8) {
        return Change(8);
    }
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_fr_archer_pick01::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_fr_archer_pick01::VFunc09() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int fn_8002AD40() {
    if (lbl_807C6A40.mVar[1] == 0) {
        if (lbl_807C68C0.mTargetDistance < lbl_807C6A40.mVar[2]) {
            lbl_807C6A40.mVar[1] = 1;
            lbl_807C6A40.mUnk0C = 1;
            lbl_807C6A40.mChanged = 1;
            Order(0, 0);
            return 0;
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDistance >= lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mVar[1] = 0;
        lbl_807C6A40.mUnk0C = 0;
        lbl_807C6A40.mChanged = 1;
        Order(0, 0);
        return 0;
    }
    return -1;
}

int AI_fr_buffer_pick01::VFunc00() {
    lbl_807C6A40.mChara[1] = 0;
    return Change(1);
}

int AI_fr_buffer_pick01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            if (fn_8001BC80(lbl_807C68C0.mSelf, 0)) {
                return -1;
            }
            if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
                int skill = UseSkill(lbl_807C6A40.mChara[1]);
                if (skill == 4) {
                    return Change(4);
                }
                if (skill == 1) {
                    return Change(1);
                }
                Approach(lbl_807C6A40.mChara[1]);
                return Change(6);
            }
            if (GetAllyHp() < 90) {
                if (FindInjuredAlly()) {
                    lbl_807C6A40.mChara[1] = lbl_807C6B30.mFound;
                    lbl_807C6A40.mChanged = 1;
                    return -1;
                }
                if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
                    Order(0, 30);
                    return Change(1);
                }
                if (Select5DC()) {
                    Order(2, lbl_807C68C0.mSkillId);
                    return Change(4);
                }
                Order(0, 30);
                return Change(1);
            }
            if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
                Order(0, 30);
                return Change(1);
            }
            if (Select5DC()) {
                Order(2, lbl_807C68C0.mSkillId);
                return Change(4);
            }
            Order(0, 30);
            return Change(1);
        }
        return -1;
    }
    return -1;
}

int AI_fr_buffer_pick01::VFunc04() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_fr_buffer_pick01::VFunc07() {
    int state = Stop();
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_fr_buffer_pick01::VFunc09() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_fr_buffer_pick01::VFunc06() {
    if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
        int skill = UseSkill(lbl_807C6A40.mChara[1]);
        if (skill == 1) {
            return Change(1);
        }
        if (skill == 4) {
            return Change(4);
        }
        if (fn_8001BB04(lbl_807C68C0.mSelf, 0, lbl_807C6A40.mChara[1])) {
            if (fn_8001BC38(lbl_807C68C0.mSelf, 0)) {
                Order(7, 0, lbl_807C6A40.mChara[1]);
                lbl_807C6A40.mChanged = 1;
                lbl_807C6A40.mChara[1] = 0;
                return 9;
            }
            return -1;
        }
        if (lbl_807C68C0.mOrderDone) {
            Approach(lbl_807C6A40.mChara[1]);
            return Change(6);
        }
        return -1;
    }
    Order(0, 0);
    return Change(1);
}

int AI_fr_buffer_pick01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_fr_follow_player::VFunc00() {
    lbl_807C6A40.mVar[1] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[2] = 1;
    lbl_807C6A40.mChanged = 1;
    Order(0, lbl_807C68C0.mParam[2]);
    return 3;
}

int AI_fr_follow_player::VFunc03() {
    Order(13, lbl_807C6B30.mPlayer, lbl_807C6A40.mVar[1]);
    return Change(6);
}

int AI_fr_follow_player::VFunc06() {
    int state = -1;
    if (lbl_807C68C0.mOrderDone) {
        if (Distance(lbl_807C6B30.mPlayer, lbl_807C68C0.mSelf) > 1.2f * lbl_807C68C0.mParam[1]) {
            state = Change(3);
        }
    }
    return state;
}

int AI_fr_magic_pick01::VFunc00() {
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        return Change(7);
    }
    return Change(1);
}

int AI_fr_magic_pick01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C68C0.mOrderDone) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int skill = UseSkill(lbl_807C68C0.mTarget);
            if (skill == 1) {
                return Change(1);
            }
            if (skill == 4) {
                return Change(4);
            }
            int next = fn_8003D3F8();
            if (next == 9) {
                return Change(9);
            }
            if (next == 4) {
                return Change(4);
            }
            if (next == 6) {
                return Change(6);
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI_fr_magic_pick01::VFunc04() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_fr_magic_pick01::VFunc07() {
    int skill = UseSkill(lbl_807C68C0.mTarget);
    if (skill == 4) {
        return Change(4);
    }
    if (skill == 1) {
        return Change(1);
    }
    int state = ApproachOrCast();
    if (state == 9) {
        return Change(9);
    }
    if (state == 6) {
        int next = fn_8003D3F8();
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        if (next == 9) {
            return Change(9);
        }
        return -1;
    }
    return -1;
}

int AI_fr_magic_pick01::VFunc09() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_fr_magic_pick01::VFunc06() {
    int skill = UseSkill(lbl_807C68C0.mTarget);
    if (skill == 4) {
        return Change(4);
    }
    if (skill == 1) {
        return Change(1);
    }
    int state = CastOrStop();
    if (state == 6) {
        int next = fn_8003D3F8();
        if (next == 9) {
            return Change(9);
        }
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    if (state == 9) {
        return Change(9);
    }
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_fr_magic_pick01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_fr_magic_pick02::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[1] = 0;
    lbl_807C6A40.mVar[2] = 70;
    lbl_807C6A40.mChara[1] = 0;
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_fr_magic_pick02::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C68C0.mOrderDone) {
        if (lbl_807C6A40.mVar[1] == 0) {
            if (fn_8001BE00(lbl_807C68C0.mTarget)) {
                int skill = UseSkill(lbl_807C68C0.mTarget);
                if (skill == 4) {
                    return Change(4);
                }
                if (skill == 1) {
                    return Change(1);
                }
                int next = fn_8003D3F8();
                if (next == 6) {
                    return Change(6);
                }
                if (next == 9) {
                    return Change(9);
                }
                if (next == 4) {
                    return Change(4);
                }
                return -1;
            }
            return -1;
        }
        if (fn_8001BC80(lbl_807C68C0.mSelf, 0)) {
            return -1;
        }
        int skill = UseSkill(lbl_807C6A40.mChara[1]);
        if (skill == 1) {
            return Change(1);
        }
        if (skill == 4) {
            return Change(4);
        }
        Approach(lbl_807C6A40.mChara[1]);
        return Change(6);
    }
    return -1;
}

int AI_fr_magic_pick02::VFunc09() {
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = Wait();
        if (state == 7) {
            return Change(7);
        }
        return -1;
    }
    if (lbl_807C68C0.mOrderDone) {
        Order(0, 0);
        lbl_807C6A40.mChanged = 1;
        lbl_807C6A40.mVar[1] = 0;
        lbl_807C6A40.mChara[1] = 0;
        return 1;
    }
    return -1;
}

int AI_fr_magic_pick02::VFunc06() {
    if (lbl_807C6A40.mVar[1] == 0) {
        int skill = UseSkill(lbl_807C68C0.mTarget);
        if (skill == 4) {
            return Change(4);
        }
        if (skill == 1) {
            return Change(1);
        }
        int state = CastOrStop();
        if (state == 9) {
            return Change(9);
        }
        if (state == 1) {
            return Change(1);
        }
        if (state == 6) {
            int next = fn_8003D3F8();
            if (next == 6) {
                return Change(6);
            }
            if (next == 4) {
                return Change(4);
            }
            if (next == 9) {
                return Change(9);
            }
            return -1;
        }
        return -1;
    }
    if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
        int skill = UseSkill(lbl_807C6A40.mChara[1]);
        if (skill == 1) {
            return Change(1);
        }
        if (skill == 4) {
            return Change(4);
        }
        if (fn_8001BB04(lbl_807C68C0.mSelf, 0, lbl_807C6A40.mChara[1])) {
            if (fn_8001BC38(lbl_807C68C0.mSelf, 0)) {
                Order(7, 1, lbl_807C6A40.mChara[1]);
                return Change(9);
            }
            return -1;
        }
        if (lbl_807C68C0.mOrderDone) {
            Approach(lbl_807C6A40.mChara[1]);
            return Change(6);
        }
        return -1;
    }
    Order(0, 0);
    return Change(1);
}

int AI_fr_magic_pick02::VFunc04() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_fr_magic_pick02::VFunc07() {
    if (lbl_807C6A40.mVar[1] == 0) {
        int skill = UseSkill(lbl_807C68C0.mTarget);
        if (skill == 4) {
            return Change(4);
        }
        if (skill == 1) {
            return Change(1);
        }
        int state = ApproachOrCast();
        if (state == 9) {
            return Change(9);
        }
        if (state == 6) {
            int next = fn_8003D3F8();
            if (next == 4) {
                return Change(4);
            }
            if (next == 9) {
                return Change(9);
            }
            if (next == 6) {
                return Change(6);
            }
            return -1;
        }
        return -1;
    }
    int skill = UseSkill(lbl_807C6A40.mChara[1]);
    if (skill == 1) {
        return Change(1);
    }
    if (skill == 4) {
        return Change(4);
    }
    int state = Stop();
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_fr_magic_pick02::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
        return -1;
    }
    if (FindInjuredAlly()) {
        if (fn_8001BEE0(lbl_807C6B30.mFound) < lbl_807C6A40.mVar[2]) {
            lbl_807C6A40.mChara[1] = lbl_807C6B30.mFound;
            lbl_807C6A40.mVar[1] = 1;
            lbl_807C6A40.mChanged = 1;
            Order(0, 0);
            return 1;
        }
        return -1;
    }
    return -1;
}

int AI_fr_runaway::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (HasTarget()) {
        if (Distance(lbl_807C68C0.mSelf, lbl_807C68C0.mTarget) < 200) {
            return Change(3);
        }
        return Change(7);
    }
    return -1;
}

int AI_fr_runaway::VFunc00() {
    lbl_807C6A40.mVar[1] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[2];
    lbl_807C6A40.mVar[3] = lbl_807C68C0.mParam[3];
    lbl_807C6A40.mVar[4] = 0;
    lbl_807C6A40.mVar[5] = 0;
    return Change(1);
}

int AI_fr_runaway::VFunc14() {
    lbl_807C6A40.mVar[9] = Distance(lbl_807C68C0.mSelf, lbl_807C68C0.mTarget);
    lbl_807C6A40.mChanged = 1;
    if (EnterStep() == 1) {
        Order(0, 0);
        return 1;
    }
    return -1;
}

int AI_fr_runaway::VFunc07() {
    if (Select634()) {
        Order(2, lbl_807C68C0.mSkillId);
        return Change(4);
    }
    fn_8001C068(lbl_807C68C0.mSelf, "隠れるポイント未発見");
    return Change(1);
}

int AI_fr_runaway::VFunc03() {
    Order(1, FindEscapePoint());
    lbl_807C6A40.mChanged = 1;
    lbl_807C6A40.mVar[5] = 1;
    return 4;
}

int AI_fr_runaway::VFunc04() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, WaitTime());
        return Change(1);
    }
    return -1;
}

int AI_fr_sword_attack01::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[1] = 90;
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_fr_sword_attack01::VFunc07() {
    int state = Move();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_fr_sword_attack01::VFunc04() {
    int state = SwingOrWait();
    if (state == 5) {
        return Change(5);
    }
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_fr_sword_attack01::VFunc05() {
    int state = Combo();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    if (state == 8) {
        return Change(8);
    }
    return -1;
}

int AI_fr_sword_attack01::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_fr_sword_attack01::VFunc06() {
    int state = SwingOrStop();
    if (state == 1) {
        return Change(1);
    }
    if (state == 5) {
        return Change(5);
    }
    if (lbl_807C68C0.mStateTime < lbl_807C6A40.mVar[1]) {
        if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
            Order(4, lbl_807C68C0.mTarget);
            return Change(5);
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDistance > lbl_807C68C0.mUnk34) {
        if (Select634()) {
            Order(2, lbl_807C68C0.mSkillId);
            return Change(4);
        }
    }
    return -1;
}

int AI_fr_sword_attack01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_fr_sword_attack01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        int next = fn_8003DBA4();
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_fr_sword_pick01::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[1] = 90;
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_fr_sword_pick01::VFunc07() {
    int state = Move();
    if (state == 6) {
        int skill = UseSkill(lbl_807C68C0.mTarget);
        if (skill == 4) {
            return Change(4);
        }
        if (skill == 1) {
            return Change(1);
        }
        int next = fn_8003DBA4();
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_fr_sword_pick01::VFunc04() {
    int state = SwingOrWait();
    if (state == 5) {
        return Change(5);
    }
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_fr_sword_pick01::VFunc05() {
    int skill = UseSkill(lbl_807C68C0.mTarget);
    if (skill == 1) {
        return Change(1);
    }
    if (skill == 4) {
        return Change(4);
    }
    int state = Combo();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    if (state == 8) {
        return Change(8);
    }
    return -1;
}

int AI_fr_sword_pick01::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_fr_sword_pick01::VFunc06() {
    int skill = UseSkill(lbl_807C68C0.mTarget);
    if (skill == 4) {
        return Change(4);
    }
    if (skill == 1) {
        return Change(1);
    }
    int state = SwingOrStop();
    if (state == 5) {
        return Change(5);
    }
    if (state == 1) {
        return Change(1);
    }
    if (lbl_807C68C0.mStateTime < lbl_807C6A40.mVar[1]) {
        if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
            Order(4, lbl_807C68C0.mTarget);
            return Change(5);
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDistance > lbl_807C68C0.mUnk34) {
        if (Select634()) {
            Order(2, lbl_807C68C0.mSkillId);
            return Change(4);
        }
    }
    return -1;
}

int AI_fr_sword_pick01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_fr_sword_pick01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C68C0.mOrderDone) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk38) {
                int skill = UseSkill(lbl_807C68C0.mTarget);
                if (skill == 1) {
                    return Change(1);
                }
                if (skill == 4) {
                    return Change(4);
                }
                int next = fn_8003DBA4();
                if (next == 6) {
                    return Change(6);
                }
                if (next == 4) {
                    return Change(4);
                }
                return -1;
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI_fr_sword_pointguard::VFunc00() {
    lbl_807C6A40.mVar[1] = 60;
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mChanged = 1;
    ReturnToPoint(lbl_807C6A40.mVar[2], 30);
    return 1;
}

int AI_fr_sword_pointguard::VFunc05() {
    if (PointDistance(lbl_807C6A40.mVar[2], lbl_807C68C0.mTarget) > lbl_807C6A40.mVar[1]) {
        ReturnToPoint(lbl_807C6A40.mVar[2], 10);
        return Change(1);
    }
    if (lbl_807C68C0.mOrderDone) {
        if (fn_8001BAA4(lbl_807C68C0.mSelf, 2)) {
            return -1;
        }
        Slash();
        return Change(8);
    }
    return -1;
}

int AI_fr_sword_pointguard::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_fr_sword_pointguard::VFunc14() {
    if (EnterStep() == 1) {
        ReturnToPoint(lbl_807C6A40.mVar[2], 10);
        return Change(1);
    }
    return -1;
}

int AI_fr_sword_pointguard::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (HasTarget()) {
        if (PointDistance(lbl_807C6A40.mVar[2], lbl_807C68C0.mTarget) < lbl_807C6A40.mVar[1]) {
            Swing(lbl_807C68C0.mTarget);
            return Change(5);
        }
        return -1;
    }
    return -1;
}

int AI_fr_sword_pointguard01::VFunc00() {
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[3] = lbl_807C68C0.mParam[2];
    lbl_807C6A40.mVar[4] = lbl_807C68C0.mParam[3];
    lbl_807C6A40.mVar[5] = lbl_807C68C0.mParam[4];
    lbl_807C6A40.mUnk78[5] = lbl_807C68C0.mParam[5];
    lbl_807C6A40.mVar[10] = 0;
    return Change(1);
}

int AI_fr_sword_pointguard01::VFunc05() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mVar[1] == 4) {
            int state = Combo();
            if (state == 6) {
                Approach(lbl_807C68C0.mTarget, (int)(0.8f * lbl_807C68C0.mUnk30));
                return Change(6);
            }
            if (state == 8) {
                return Change(8);
            }
            return -1;
        }
        if (PointDistance(lbl_807C6A40.mUnk78[5], lbl_807C68C0.mSelf) >= lbl_807C6A40.mVar[4]) {
            lbl_807C6A40.mVar[1] = 0;
            return Change(1);
        }
        if (Distance(lbl_807C68C0.mTarget, lbl_807C68C0.mSelf) < 0.5f * lbl_807C68C0.mUnk30) {
            Order(5, 1);
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
            return 8;
        }
        if (lbl_807C6A40.mVar[10] <= 0) {
            Order(5, 1);
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
            return 8;
        }
        lbl_807C6A40.mVar[10]--;
        return Change(-1);
    }
    lbl_807C6A40.mVar[1] = 0;
    return Change(1);
}

int AI_fr_sword_pointguard01::VFunc08() {
    if (PointDistance(lbl_807C6A40.mUnk78[5], lbl_807C68C0.mSelf) >= lbl_807C6A40.mVar[4]) {
        lbl_807C6A40.mVar[1] = 0;
        return Change(1);
    }
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_fr_sword_pointguard01::VFunc06() {
    int state = SwingOrStop();
    if (state == 5) {
        return Change(5);
    }
    if (state == 1) {
        return Change(1);
    }
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
        Order(4, lbl_807C68C0.mTarget, AttackTime());
        return Change(5);
    }
    return -1;
}

int AI_fr_sword_pointguard01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_fr_sword_pointguard01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C6A40.mVar[20] == 0) {
        lbl_807C6A40.mChanged = 1;
        lbl_807C6A40.mVar[20] = lbl_807C68C0.mHpPercent;
        if (lbl_807C6A40.mVar[20] - lbl_807C68C0.mHpPercent > 0) {
            lbl_807C6A40.mVar[20] = lbl_807C68C0.mHpPercent;
            lbl_807C6A40.mVar[1] = 3;
        }
    } else if (lbl_807C6A40.mVar[20] - lbl_807C68C0.mHpPercent > 0) {
        lbl_807C6A40.mVar[20] = lbl_807C68C0.mHpPercent;
        lbl_807C6A40.mChanged = 1;
        lbl_807C6A40.mVar[1] = 3;
    }
    if (lbl_807C6A40.mVar[1] == 0) {
        lbl_807C6A40.mVar[1] = 1;
        return Change(-1);
    }
    if (lbl_807C6A40.mVar[1] == 1) {
        Order(8, lbl_807C6A40.mUnk78[5], lbl_807C6A40.mVar[2]);
        lbl_807C6A40.mChanged = 1;
        lbl_807C6A40.mVar[1] = 2;
        return -1;
    }
    if (lbl_807C6A40.mVar[1] == 2) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            if (PointDistance(lbl_807C6A40.mUnk78[5], lbl_807C68C0.mTarget) < lbl_807C6A40.mVar[3]) {
                lbl_807C6A40.mVar[1] = 3;
                lbl_807C6A40.mChanged = 1;
                Order(4, lbl_807C68C0.mTarget);
                return 5;
            }
            if (Distance(lbl_807C68C0.mTarget, lbl_807C68C0.mSelf) < 0.75 * lbl_807C68C0.mUnk30) {
                Order(5, 1);
                lbl_807C6A40.mChanged = 1;
                lbl_807C6A40.mVar[1] = 3;
                lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
                return 8;
            }
            return -1;
        }
        return -1;
    }
    if (lbl_807C6A40.mVar[1] == 3) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            Approach(lbl_807C68C0.mTarget, (int)(0.8f * lbl_807C68C0.mUnk30));
            return Change(6);
        }
        lbl_807C6A40.mVar[1] = 0;
        return Change(-1);
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            Approach(lbl_807C68C0.mTarget, (int)(0.8f * lbl_807C68C0.mUnk30));
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_fr_type005::VFunc00() {
    lbl_807C6A40.mVar[1] = 10001;
    lbl_807C6A40.mVar[2] = 50;
    lbl_807C6A40.mChanged = 1;
    Order(8, lbl_807C6A40.mVar[1], lbl_807C6A40.mVar[2]);
    return 1;
}

int AI_fr_type005::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (PointDistance(lbl_807C6A40.mVar[1], lbl_807C68C0.mTarget) < lbl_807C6A40.mVar[2]) {
            Order(4, lbl_807C68C0.mTarget);
            return Change(5);
        }
        return -1;
    }
    return -1;
}

int AI_fr_type005::VFunc08() {
    if (PointDistance(lbl_807C6A40.mVar[1], lbl_807C68C0.mSelf) < lbl_807C6A40.mVar[2]) {
        int state = SwingAfterWait();
        if (state == 5) {
            return Change(5);
        }
        return -1;
    }
    Order(8, lbl_807C6A40.mVar[1], lbl_807C6A40.mVar[2]);
    return Change(1);
}

int AI_fr_type005::VFunc05() {
    if (PointDistance(lbl_807C6A40.mVar[1], lbl_807C68C0.mTarget) < lbl_807C6A40.mVar[2]) {
        if (lbl_807C68C0.mOrderDone) {
            Order(5, 1);
            return Change(8);
        }
        return -1;
    }
    Order(8, lbl_807C6A40.mVar[1], lbl_807C6A40.mVar[2]);
    return Change(1);
}

int AI_fr_type005::VFunc14() {
    int state = EnterStep();
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_fr_warppointescape::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (HasTarget()) {
        int state = fn_80030494();
        if (state == 3) {
            return Change(3);
        }
        return -1;
    }
    return -1;
}

int AI_fr_warppointescape::VFunc00() {
    lbl_807C6A40.mVar[1] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[2];
    lbl_807C6A40.mVar[3] = lbl_807C68C0.mParam[3];
    lbl_807C6A40.mVar[4] = lbl_807C68C0.mParam[4];
    lbl_807C6A40.mVar[5] = lbl_807C68C0.mParam[5];
    lbl_807C6A40.mVar[6] = lbl_807C68C0.mParam[6];
    lbl_807C6A40.mVar[7] = lbl_807C68C0.mParam[7];
    lbl_807C6A40.mVar[8] = lbl_807C68C0.mParam[8];
    lbl_807C6A40.mVar[9] = lbl_807C68C0.mParam[9];
    lbl_807C6A40.mVar[10] = 0;
    return Change(1);
}

int AI_fr_warppointescape::VFunc14() {
    lbl_807C6A40.mVar[15] = Distance(lbl_807C68C0.mSelf, lbl_807C68C0.mTarget);
    lbl_807C6A40.mChanged = 1;
    if (EnterStep() == 1) {
        Order(0, 0);
        return 1;
    }
    return -1;
}

int AI_fr_warppointescape::VFunc03() {
    Order(12, lbl_807C6A40.mVar[10], 10);
    lbl_807C6A40.mChanged = 1;
    lbl_807C6A40.mVar[11]++;
    return 6;
}

int AI_fr_warppointescape::VFunc06() {
    if (lbl_807C68C0.mOrderDone) {
        if (lbl_807C6A40.mVar[15] >= 200) {
            return Change(7);
        }
        return Change(1);
    }
    return -1;
}

int AI_fr_warppointescape::VFunc07() {
    if (Select5DC()) {
        Order(2, lbl_807C68C0.mSkillId);
        lbl_807C6A40.mChanged = 1;
        fn_8001C068(lbl_807C68C0.mSelf, "どこかに隠れる");
        return 4;
    }
    return -1;
}

int AI_fr_warppointescape::VFunc04() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, WaitTime());
        lbl_807C6A40.mChanged = 1;
        fn_8001C068(lbl_807C68C0.mSelf, "隠れて待機");
        return 1;
    }
    return -1;
}

int fn_80030494() {
    if (lbl_807C68C0.mOrderDone) {
        if (lbl_807C6A40.mVar[11] < 1 && lbl_807C6A40.mVar[1]) {
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[1];
            return Change(3);
        }
        if (lbl_807C6A40.mVar[11] < 2 && lbl_807C6A40.mVar[2]) {
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[2];
            return Change(3);
        }
        if (lbl_807C6A40.mVar[11] < 3 && lbl_807C6A40.mVar[3]) {
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[3];
            return Change(3);
        }
        if (lbl_807C6A40.mVar[11] < 4 && lbl_807C6A40.mVar[4]) {
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[4];
            return Change(3);
        }
        if (lbl_807C6A40.mVar[11] < 5 && lbl_807C6A40.mVar[5]) {
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
            return Change(3);
        }
        if (lbl_807C6A40.mVar[11] < 6 && lbl_807C6A40.mVar[6]) {
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[6];
            return Change(3);
        }
        if (lbl_807C6A40.mVar[11] < 7 && lbl_807C6A40.mVar[7]) {
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[7];
            return Change(3);
        }
        if (lbl_807C6A40.mVar[11] < 8 && lbl_807C6A40.mVar[8]) {
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[8];
            return Change(3);
        }
        if (lbl_807C6A40.mVar[11] < 9 && lbl_807C6A40.mVar[9]) {
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[9];
            return Change(3);
        }
        lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[1];
        lbl_807C6A40.mVar[11] = 0;
        return Change(3);
    }
    return -1;
}

int AI_jackal01::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mUnk30;
    lbl_807C6A40.mVar[3] = 90;
    lbl_807C6A40.mVar[4] = 60;
    lbl_807C6A40.mVar[5] = 100;
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_jackal01::VFunc06() {
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 1) {
        return Change(1);
    }
    if (attacked == 10) {
        return Change(1);
    }
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = ApproachOrCast();
        if (state == 6) {
            int next = fn_8003D3F8();
            if (next == 4) {
                return Change(4);
            }
            if (next == 6) {
                return Change(6);
            }
            if (next == 9) {
                return Change(9);
            }
            return -1;
        }
        if (state == 9) {
            return Change(9);
        }
        return -1;
    }
    int state = SwingOrStop();
    if (state == 5) {
        return Change(5);
    }
    if (state == 1) {
        return Change(1);
    }
    if (state == 6) {
        if (lbl_807C68C0.mStateTime < lbl_807C6A40.mVar[3]) {
            return -1;
        }
        if (Select634()) {
            Order(2, lbl_807C68C0.mSkillId);
            return Change(4);
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
        Order(4, lbl_807C68C0.mTarget);
        return Change(5);
    }
    return -1;
}

int AI_jackal01::VFunc04() {
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = Wait();
        if (state == 7) {
            return Change(7);
        }
        return -1;
    }
    int state = SwingOrWait();
    if (state == 5) {
        return Change(5);
    }
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_jackal01::VFunc07() {
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 1) {
        return Change(1);
    }
    if (attacked == 10) {
        return Change(1);
    }
    if (lbl_807C6A40.mVar[1] == 0) {
        int state = ApproachOrCast();
        if (state == 9) {
            return Change(9);
        }
        if (state == 6) {
            int next = fn_8003D3F8();
            if (next == 6) {
                return Change(6);
            }
            if (next == 9) {
                return Change(9);
            }
            if (next == 4) {
                return Change(4);
            }
            return -1;
        }
        return -1;
    }
    int state = Move();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_jackal01::VFunc14() {
    int state = fn_800314B0();
    if (state == 0) {
        return Change(0);
    }
    state = EnterStep();
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_jackal01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C68C0.mOrderDone) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
            if (attacked == 1) {
                return Change(1);
            }
            if (attacked == 10) {
                return Change(1);
            }
            if (lbl_807C6A40.mVar[1] == 0) {
                int next = fn_8003D3F8();
                if (next == 6) {
                    return Change(6);
                }
                if (next == 9) {
                    return Change(9);
                }
                if (next == 4) {
                    return Change(4);
                }
                return -1;
            }
            int next = fn_8003DBA4();
            if (next == 6) {
                return Change(6);
            }
            if (next == 4) {
                return Change(4);
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI_jackal01::VFunc05() {
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 10) {
        return Change(1);
    }
    if (attacked == 1) {
        return Change(1);
    }
    int state = Combo();
    if (state == 8) {
        return Change(8);
    }
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_jackal01::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_jackal01::VFunc09() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int fn_800314B0() {
    if (lbl_807C6A40.mVar[1] == 0) {
        if (!fn_8001C01C(lbl_807C68C0.mSelf) && !fn_8001C038(lbl_807C68C0.mSelf)) {
            if (lbl_807C68C0.mTargetDistance < lbl_807C6A40.mVar[2]) {
                lbl_807C6A40.mVar[1] = 1;
                lbl_807C6A40.mChanged = 1;
                Order(0, 0);
                return 0;
            }
            return -1;
        }
        return -1;
    }
    if (fn_8001C01C(lbl_807C68C0.mSelf) || fn_8001C038(lbl_807C68C0.mSelf)) {
        lbl_807C6A40.mVar[1] = 0;
        lbl_807C6A40.mChanged = 1;
        Order(0, 0);
        return 0;
    }
    if (lbl_807C68C0.mTargetDistance >= lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mVar[1] = 0;
        lbl_807C6A40.mChanged = 1;
        Order(0, 0);
        return 0;
    }
    return -1;
}

int AI_magic_attack01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        int next = fn_8003D3F8();
        if (next == 9) {
            return Change(9);
        }
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_magic_attack01::VFunc00() {
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        return Change(7);
    }
    return Change(1);
}

int AI_magic_attack01::VFunc06() {
    int state = CastOrStop();
    if (state == 1) {
        return Change(1);
    }
    if (state == 6) {
        int next = fn_8003D3F8();
        if (next == 4) {
            return Change(4);
        }
        if (next == 9) {
            return Change(9);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    if (state == 9) {
        return Change(9);
    }
    return -1;
}

int AI_magic_attack01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_magic_attack01::VFunc07() {
    int state = ApproachOrCast();
    if (state == 6) {
        int next = fn_8003D3F8();
        if (next == 9) {
            return Change(9);
        }
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    if (state == 9) {
        return Change(9);
    }
    return -1;
}

int AI_magic_attack01::VFunc09() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_magic_attack01::VFunc04() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_magic_attack01_2::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        int next = fn_8003D3F8();
        if (next == 9) {
            Order(7, 1);
            return Change(9);
        }
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_magic_attack01_2::VFunc00() {
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        return Change(7);
    }
    return Change(1);
}

int AI_magic_attack01_2::VFunc06() {
    int state = CastOrStop();
    if (state == 1) {
        return Change(1);
    }
    if (state == 6) {
        int next = fn_8003D3F8();
        if (next == 4) {
            return Change(4);
        }
        if (next == 9) {
            Order(7, 1);
            return Change(9);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    if (state == 9) {
        Order(7, 1);
        return Change(9);
    }
    return -1;
}

int AI_magic_attack01_2::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_magic_attack01_2::VFunc07() {
    int state = ApproachOrCast();
    if (state == 6) {
        int next = fn_8003D3F8();
        if (next == 9) {
            Order(7, 1);
            return Change(9);
        }
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    if (state == 9) {
        Order(7, 1);
        return Change(9);
    }
    return -1;
}

int AI_magic_attack01_2::VFunc09() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_magic_attack01_2::VFunc04() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_magic_attack02::VFunc00() {
    int state = 1;
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_magic_attack02::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            if (SecondMagic(lbl_807C68C0.mSelf) == 9) {
                if (lbl_807C68C0.mUnk2C) {
                    int next = fn_8003D3F8();
                    if (next == 6) {
                        return Change(6);
                    }
                    if (next == 4) {
                        return Change(4);
                    }
                    if (next == 9) {
                        return Change(9);
                    }
                    return -1;
                }
                Order(7, 1, lbl_807C68C0.mSelf);
                return Change(9);
            }
            int next = fn_8003D3F8();
            if (next == 6) {
                return Change(6);
            }
            if (next == 4) {
                return Change(4);
            }
            if (next == 9) {
                return Change(9);
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI_magic_attack02::VFunc09() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_magic_attack02::VFunc06() {
    int state = CastOrStop();
    if (state == 9) {
        return Change(9);
    }
    if (state == 1) {
        return Change(1);
    }
    if (state == 6) {
        int next = fn_8003D3F8();
        if (next == 9) {
            return Change(9);
        }
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_magic_attack02::VFunc04() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_magic_attack02::VFunc07() {
    if (SecondMagic(lbl_807C68C0.mSelf) == 9) {
        if (lbl_807C68C0.mUnk2C) {
            int state = ApproachOrCast();
            if (state == 9) {
                return Change(9);
            }
            if (state == 6) {
                int next = fn_8003D3F8();
                if (next == 4) {
                    return Change(4);
                }
                if (next == 6) {
                    return Change(6);
                }
                if (next == 9) {
                    return Change(9);
                }
                return -1;
            }
            return -1;
        }
        Order(7, 1, lbl_807C68C0.mSelf);
        return Change(9);
    }
    int state = ApproachOrCast();
    if (state == 9) {
        return Change(9);
    }
    if (state == 6) {
        int next = fn_8003D3F8();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        if (next == 9) {
            return Change(9);
        }
        return -1;
    }
    return -1;
}

int AI_magic_attack02::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_magic_attackstable01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk44) {
            if (fn_8001BC38(lbl_807C68C0.mSelf, 0)) {
                Order(7, 0);
                return Change(9);
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI_magic_attackstable01::VFunc00() {
    return Change(1);
}

int AI_magic_attackstable01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_magic_attackstable01::VFunc09() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, 15);
        return Change(1);
    }
    return -1;
}

int AI_magic_cure01::VFunc00() {
    lbl_807C6A40.mChara[1] = 0;
    return Change(1);
}

int AI_magic_cure01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C68C0.mOrderDone) {
        if (fn_8001BC80(lbl_807C68C0.mSelf, 0)) {
            return -1;
        }
        if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
            Approach(lbl_807C6A40.mChara[1]);
            return Change(6);
        }
        if (GetAllyHp() < 90) {
            if (FindInjuredAlly()) {
                lbl_807C6A40.mChara[1] = lbl_807C6B30.mFound;
                lbl_807C6A40.mChanged = 1;
                return -1;
            }
            if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
                Order(0, 30);
                return Change(1);
            }
            if (Select5DC()) {
                Order(2, lbl_807C68C0.mSkillId);
                return Change(4);
            }
            Order(0, 30);
            return Change(1);
        }
        if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
            Order(0, 30);
            return Change(1);
        }
        if (Select5DC()) {
            Order(2, lbl_807C68C0.mSkillId);
            return Change(4);
        }
        Order(0, 30);
        return Change(1);
    }
    return -1;
}

int AI_magic_cure01::VFunc04() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_magic_cure01::VFunc07() {
    int state = Stop();
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_magic_cure01::VFunc09() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_magic_cure01::VFunc06() {
    if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
        if (fn_8001BB04(lbl_807C68C0.mSelf, 0, lbl_807C6A40.mChara[1])) {
            if (fn_8001BC38(lbl_807C68C0.mSelf, 0)) {
                Order(7, 0, lbl_807C6A40.mChara[1]);
                lbl_807C6A40.mChanged = 1;
                lbl_807C6A40.mChara[1] = 0;
                return 9;
            }
            return -1;
        }
        if (lbl_807C68C0.mOrderDone) {
            Approach(lbl_807C6A40.mChara[1]);
            return Change(6);
        }
        return -1;
    }
    Order(0, 0);
    return Change(1);
}

int AI_magic_cure01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_magic_guard01::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[4] = 60;
    lbl_807C6A40.mVar[5] = 100;
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_magic_guard01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C68C0.mOrderDone) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
            if (attacked == 1) {
                return Change(1);
            }
            if (attacked == 10) {
                return Change(1);
            }
            int next = fn_8003D3F8();
            if (next == 9) {
                return Change(9);
            }
            if (next == 4) {
                return Change(4);
            }
            if (next == 6) {
                return Change(6);
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI_magic_guard01::VFunc04() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_magic_guard01::VFunc07() {
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 10) {
        return Change(1);
    }
    if (attacked == 1) {
        return Change(1);
    }
    int state = ApproachOrCast();
    if (state == 9) {
        return Change(9);
    }
    if (state == 6) {
        int next = fn_8003D3F8();
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        if (next == 9) {
            return Change(9);
        }
        return -1;
    }
    return -1;
}

int AI_magic_guard01::VFunc09() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_magic_guard01::VFunc06() {
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 10) {
        return Change(1);
    }
    if (attacked == 1) {
        return Change(1);
    }
    int state = CastOrStop();
    if (state == 6) {
        int next = fn_8003D3F8();
        if (next == 9) {
            return Change(9);
        }
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    if (state == 9) {
        return Change(9);
    }
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_magic_guard01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_magic_guard01_2::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[4] = 60;
    lbl_807C6A40.mVar[5] = 100;
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_magic_guard01_2::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C68C0.mOrderDone) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
            if (attacked == 10) {
                return Change(1);
            }
            if (attacked == 1) {
                return Change(1);
            }
            int next = fn_8003D3F8();
            if (next == 9) {
                Order(7, 1);
                return Change(9);
            }
            if (next == 6) {
                return Change(6);
            }
            if (next == 4) {
                return Change(4);
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI_magic_guard01_2::VFunc04() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_magic_guard01_2::VFunc07() {
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 1) {
        return Change(1);
    }
    if (attacked == 10) {
        return Change(1);
    }
    int state = ApproachOrCast();
    if (state == 9) {
        Order(7, 1);
        return Change(9);
    }
    if (state == 6) {
        int next = fn_8003D3F8();
        if (next == 4) {
            return Change(4);
        }
        if (next == 9) {
            Order(7, 1);
            return Change(9);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_magic_guard01_2::VFunc09() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_magic_guard01_2::VFunc06() {
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 10) {
        return Change(1);
    }
    if (attacked == 1) {
        return Change(1);
    }
    int state = CastOrStop();
    if (state == 9) {
        Order(7, 1);
        return Change(9);
    }
    if (state == 6) {
        int next = fn_8003D3F8();
        if (next == 9) {
            Order(7, 1);
            return Change(9);
        }
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_magic_guard01_2::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_magic_guard02::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[4] = 60;
    lbl_807C6A40.mVar[5] = 100;
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_magic_guard02::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C68C0.mOrderDone) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            if (SecondMagic(lbl_807C68C0.mSelf) == 9) {
                if (lbl_807C68C0.mUnk2C) {
                    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
                    if (attacked == 10) {
                        return Change(1);
                    }
                    if (attacked == 1) {
                        return Change(1);
                    }
                    int next = fn_8003D3F8();
                    if (next == 9) {
                        return Change(9);
                    }
                    if (next == 6) {
                        return Change(6);
                    }
                    if (next == 4) {
                        return Change(4);
                    }
                    return -1;
                }
                Order(7, 1, lbl_807C68C0.mSelf);
                return Change(9);
            }
            int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
            if (attacked == 10) {
                return Change(1);
            }
            if (attacked == 1) {
                return Change(1);
            }
            int next = fn_8003D3F8();
            if (next == 9) {
                return Change(9);
            }
            if (next == 6) {
                return Change(6);
            }
            if (next == 4) {
                return Change(4);
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI_magic_guard02::VFunc04() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_magic_guard02::VFunc07() {
    if (SecondMagic(lbl_807C68C0.mSelf) == 9) {
        if (lbl_807C68C0.mUnk2C) {
            int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
            if (attacked == 1) {
                return Change(1);
            }
            if (attacked == 10) {
                return Change(1);
            }
            int state = ApproachOrCast();
            if (state == 9) {
                return Change(9);
            }
            if (state == 6) {
                int next = fn_8003D3F8();
                if (next == 4) {
                    return Change(4);
                }
                if (next == 9) {
                    return Change(9);
                }
                if (next == 6) {
                    return Change(6);
                }
                return -1;
            }
            return -1;
        }
        Order(7, 1, lbl_807C68C0.mSelf);
        return Change(9);
    }
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 1) {
        return Change(1);
    }
    if (attacked == 10) {
        return Change(1);
    }
    int state = ApproachOrCast();
    if (state == 9) {
        return Change(9);
    }
    if (state == 6) {
        int next = fn_8003D3F8();
        if (next == 4) {
            return Change(4);
        }
        if (next == 9) {
            return Change(9);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_magic_guard02::VFunc09() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_magic_guard02::VFunc06() {
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 10) {
        return Change(1);
    }
    if (attacked == 1) {
        return Change(1);
    }
    int state = CastOrStop();
    if (state == 9) {
        return Change(9);
    }
    if (state == 6) {
        int next = fn_8003D3F8();
        if (next == 9) {
            return Change(9);
        }
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    if (state == 1) {
        return Change(1);
    }
    return -1;
}

int AI_magic_guard02::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_np_approach::VFunc00() {
    lbl_807C6A40.mVar[1] = 75;
    lbl_807C6A40.mVar[2] = 75;
    lbl_807C6A40.mVar[3] = 100;
    lbl_807C6A40.mVar[4] = 10;
    lbl_807C6A40.mVar[5] = 0;
    lbl_807C6A40.mVar[6] = fn_8001B4A4();
    lbl_807C6A40.mVar[7] = 300;
    return Change(1);
}

int AI_np_approach::VFunc01() {
    int state = -1;
    if (lbl_807C6A40.mVar[1] < lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mVar[1]++;
        lbl_807C6A40.mChanged = 1;
    } else if (fn_8001A444(2) >= lbl_807C6A40.mVar[5] &&
        Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[3]) {
        Follow(lbl_807C6B30.mPlayer, lbl_807C6A40.mVar[4]);
        state = Change(6);
        fn_8001B4CC(80);
        lbl_807C6A40.mVar[1] = 0;
    }
    return state;
}

int AI_np_approach::VFunc03() {
    int state = -1;
    if (lbl_807C68C0.mOrderDone) {
        lbl_807C6A40.mVar[1] = 0;
        state = Change(1);
        Order(0, 1);
    }
    return state;
}

int AI_np_approach::VFunc06() {
    int state = -1;
    if (Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[3] + 20) {
        lbl_807C6A40.mVar[1]++;
        if (lbl_807C68C0.mOrderDone) {
            Order(0, 1);
            fn_8001B508("CH_AI03", lbl_807C6B30.mPlayer);
            state = Change(11);
        }
    } else {
        lbl_807C6A40.mChanged = 1;
        Order(19, lbl_807C6A40.mVar[4]);
        state = 3;
        fn_8001B4CC(lbl_807C6A40.mVar[6]);
    }
    return state;
}

int AI_np_approach::VFunc11() {
    int state;
    if (Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[3]) {
        lbl_807C6A40.mVar[1]++;
        Follow(lbl_807C6B30.mPlayer, lbl_807C6A40.mVar[4]);
        state = Change(6);
    } else {
        lbl_807C6A40.mChanged = 1;
        Order(19, lbl_807C6A40.mVar[4]);
        state = 3;
        fn_8001B4CC(lbl_807C6A40.mVar[6]);
    }
    return state;
}

int AI_np_approach_plus::VFunc00() {
    lbl_807C6A40.mVar[1] = 75;
    lbl_807C6A40.mVar[2] = 0;
    lbl_807C6A40.mVar[3] = 75;
    lbl_807C6A40.mVar[4] = 10;
    lbl_807C6A40.mVar[5] = 0;
    lbl_807C6A40.mVar[6] = fn_8001B4A4();
    lbl_807C6A40.mVar[7] = 300;
    return Change(1);
}

int AI_np_approach_plus::VFunc01() {
    int state = -1;
    if (lbl_807C6A40.mVar[1] < lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mVar[1]++;
        lbl_807C6A40.mChanged = 1;
    } else if (fn_8001A444(2) >= lbl_807C6A40.mVar[5] &&
        Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[3]) {
        Follow(lbl_807C6B30.mPlayer, lbl_807C6A40.mVar[4]);
        state = Change(6);
        fn_8001B4CC(50);
        lbl_807C6A40.mVar[1] = 0;
    }
    return state;
}

int AI_np_approach_plus::VFunc03() {
    int state = -1;
    if (lbl_807C68C0.mOrderDone) {
        lbl_807C6A40.mVar[1] = 0;
        state = Change(1);
        Order(0, 1);
    }
    return state;
}

int AI_np_approach_plus::VFunc06() {
    int state = -1;
    if (Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[3] + 20) {
        lbl_807C6A40.mVar[1]++;
        if (lbl_807C68C0.mOrderDone) {
            Order(0, 1);
            fn_8001B508("CH_AI03", lbl_807C6B30.mPlayer);
            state = Change(11);
        }
    } else {
        lbl_807C6A40.mChanged = 1;
        Order(19, lbl_807C6A40.mVar[4]);
        state = 3;
        fn_8001B4CC(lbl_807C6A40.mVar[6]);
    }
    return state;
}

int AI_np_approach_plus::VFunc11() {
    int state;
    if (Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[3]) {
        lbl_807C6A40.mVar[1]++;
        Follow(lbl_807C6B30.mPlayer, lbl_807C6A40.mVar[4]);
        state = Change(6);
    } else {
        lbl_807C6A40.mChanged = 1;
        Order(19, lbl_807C6A40.mVar[4]);
        state = 3;
        fn_8001B4CC(lbl_807C6A40.mVar[6]);
    }
    return state;
}

int AI_np_follow_player::VFunc00() {
    lbl_807C6A40.mVar[1] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[2] = 1;
    lbl_807C6A40.mChanged = 1;
    Order(0, lbl_807C68C0.mParam[2]);
    return 3;
}

int AI_np_follow_player::VFunc03() {
    Order(13, lbl_807C6B30.mPlayer, lbl_807C6A40.mVar[1]);
    return Change(6);
}

int AI_np_follow_player::VFunc06() {
    return Change(3);
}

int AI_np_tagger_random::VFunc00() {
    return Change(1);
}

int AI_np_tagger_random::VFunc01() {
    lbl_807C6A40.mVar[1] = rand() % 3 + 1;
    lbl_807C6A40.mChanged = 1;
    if (lbl_807C6A40.mVar[1] == 1) {
        lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[1];
        Order(12, lbl_807C6A40.mVar[2], 10);
        return 3;
    }
    if (lbl_807C6A40.mVar[1] == 2) {
        lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[2];
        Order(12, lbl_807C6A40.mVar[2], 10);
        return 3;
    }
    if (lbl_807C6A40.mVar[1] == 3) {
        lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[3];
        Order(12, lbl_807C6A40.mVar[2], 10);
        return 3;
    }
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[4];
    Order(12, lbl_807C6A40.mVar[2], 10);
    return 3;
}

int AI_np_tagger_random::VFunc03() {
    if (lbl_807C68C0.mOrderDone) {
        return Change(1);
    }
    return -1;
}

int AI_np_type001::VFunc00() {
    Escape();
    return Change(3);
}

int AI_np_type001::VFunc03() {
    if (lbl_807C68C0.mOrderDone) {
        Order(0, 90);
        return Change(1);
    }
    return -1;
}

int AI_np_type001::VFunc01() {
    if (lbl_807C68C0.mOrderDone) {
        Escape();
        return Change(3);
    }
    return -1;
}

int AI_np_type002::VFunc00() {
    lbl_807C6A40.mVar[1] = rand() % 570 + 30;
    lbl_807C6A40.mVar[2] = 200;
    lbl_807C6A40.mVar[3] = 100;
    lbl_807C6A40.mVar[4] = 15;
    return Change(1);
}

int AI_np_type002::VFunc01() {
    if (lbl_807C68C0.mOrderDone) {
        Order(1, FindEscapePoint());
        return Change(3);
    }
    return -1;
}

int AI_np_type002::VFunc03() {
    if (lbl_807C6A40.mVar[1] < lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mVar[1]++;
        lbl_807C6A40.mChanged = 1;
        return Wander();
    }
    if (Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[3]) {
        lbl_807C6A40.mVar[1] = 0;
        lbl_807C6A40.mChanged = 1;
        Approach(lbl_807C6B30.mPlayer, lbl_807C6A40.mVar[4]);
        return 6;
    }
    lbl_807C6A40.mVar[1] -= 90;
    lbl_807C6A40.mChanged = 1;
    return Wander();
}

int AI_np_type002::VFunc06() {
    if (lbl_807C68C0.mOrderDone) {
        Order(20, "CH_ITA01");
        return Change(1);
    }
    return -1;
}

int AI_np_type003::VFunc00() {
    lbl_807C6A40.mVar[1] = rand() % 570 + 30;
    lbl_807C6A40.mVar[2] = 200;
    lbl_807C6A40.mVar[3] = 100;
    lbl_807C6A40.mVar[4] = 15;
    lbl_807C6A40.mVar[5] = 0;
    lbl_807C6A40.mVar[6] = 300;
    return Change(1);
}

int AI_np_type003::VFunc01() {
    if (lbl_807C68C0.mOrderDone) {
        Order(1, FindEscapePoint());
        return Change(3);
    }
    return -1;
}

int AI_np_type003::VFunc03() {
    if (lbl_807C6A40.mVar[1] < lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mVar[1]++;
        lbl_807C6A40.mChanged = 1;
        return Wander();
    }
    if (Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[3]) {
        lbl_807C6A40.mVar[1] = 0;
        lbl_807C6A40.mChanged = 1;
        Order(13, lbl_807C6B30.mPlayer, lbl_807C6A40.mVar[4]);
        return 6;
    }
    lbl_807C6A40.mVar[1] -= 90;
    lbl_807C6A40.mChanged = 1;
    return Wander();
}

int AI_np_type003::VFunc06() {
    lbl_807C6A40.mVar[5]++;
    lbl_807C6A40.mChanged = 1;
    if (lbl_807C6A40.mVar[5] < lbl_807C6A40.mVar[6]) {
        return -1;
    }
    Order(0, 5);
    return 1;
}

int AI_np_type004::VFunc00() {
    lbl_807C6A40.mVar[1] = 0;
    return Change(3);
}

int AI_np_type004::VFunc03() {
    Accompany(fn_8001AEBC(18), lbl_807C6A40.mVar[1]);
    return Change(6);
}

int AI_np_type004::VFunc06() {
    return Change(3);
}

int AI_np_type005::VFunc03() {
    if (Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[2]) {
        Order(13, lbl_807C6B30.mPlayer, lbl_807C6A40.mVar[1]);
        return Change(6);
    }
    return -1;
}

int AI_np_type005::VFunc06() {
    if (PointDistance(2, lbl_807C68C0.mSelf) > lbl_807C6A40.mVar[3]) {
        Order(12, 2, 10);
        return Change(3);
    }
    return -1;
}

int AI_np_type005::VFunc00() {
    lbl_807C6A40.mVar[1] = 30;
    lbl_807C6A40.mVar[2] = 100;
    lbl_807C6A40.mVar[3] = 400;
    return Change(3);
}

int AI_np_wait_reaction::VFunc00() {
    lbl_807C6A40.mVar[1] = 0;
    lbl_807C6A40.mVar[2] = 0;
    lbl_807C6A40.mVar[3] = 100;
    lbl_807C6A40.mVar[4] = 0;
    lbl_807C6A40.mVar[5] = 1;
    return Change(1);
}

int AI_np_wait_reaction::VFunc01() {
    int state = -1;
    if (lbl_807C6A40.mVar[1] < lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mVar[1]++;
        lbl_807C6A40.mChanged = 1;
    } else if (fn_8001A444(2) >= lbl_807C6A40.mVar[5] &&
        Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[3]) {
        lbl_807C6A40.mVar[1] = 0;
        Order(0, 2);
        if (lbl_807C6A40.mVar[4] == 0) {
            fn_8001B508("CH_AI01", lbl_807C6B30.mPlayer);
            lbl_807C6A40.mVar[4] = 1;
        } else {
            fn_8001B508("CH_AI02", lbl_807C6B30.mPlayer);
            lbl_807C6A40.mVar[4] = 0;
        }
        state = Change(11);
    }
    return state;
}

int AI_np_wait_reaction::VFunc11() {
    if (Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[3] &&
        fn_8001A444(2) >= lbl_807C6A40.mVar[5]) {
        Order(0, 2);
        if (lbl_807C6A40.mVar[4] == 0) {
            fn_8001B508("CH_AI01", lbl_807C6B30.mPlayer);
            lbl_807C6A40.mVar[4] = 1;
        } else {
            fn_8001B508("CH_AI02", lbl_807C6B30.mPlayer);
            lbl_807C6A40.mVar[4] = 0;
        }
        return Change(11);
    }
    Order(0, 2);
    return Change(1);
}

int AI_np_wait_reaction_minus::VFunc00() {
    lbl_807C6A40.mVar[1] = 0;
    lbl_807C6A40.mVar[2] = 0;
    lbl_807C6A40.mVar[3] = lbl_807C68C0.mParam[2];
    lbl_807C6A40.mVar[4] = 0;
    lbl_807C6A40.mVar[5] = lbl_807C68C0.mParam[1];
    return Change(1);
}

int AI_np_wait_reaction_minus::VFunc01() {
    int state = -1;
    if (lbl_807C6A40.mVar[1] < lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mVar[1]++;
        lbl_807C6A40.mChanged = 1;
    } else if (fn_8001A444(2) <= lbl_807C6A40.mVar[5] &&
        Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[3]) {
        lbl_807C6A40.mVar[1] = 0;
        Order(20, "CH_AI01");
        state = Change(11);
    }
    return state;
}

int AI_np_wait_reaction_minus::VFunc11() {
    if (Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[3] &&
        fn_8001A444(2) <= lbl_807C6A40.mVar[5]) {
        Order(20, "CH_AI01");
        return Change(11);
    }
    Order(0, 2);
    return Change(1);
}

int AI_np_wait_reaction_minus2::VFunc00() {
    lbl_807C6A40.mVar[1] = 0;
    lbl_807C6A40.mVar[2] = 0;
    lbl_807C6A40.mVar[3] = lbl_807C68C0.mParam[2];
    lbl_807C6A40.mVar[4] = 0;
    lbl_807C6A40.mVar[5] = lbl_807C68C0.mParam[1];
    return Change(1);
}

int AI_np_wait_reaction_minus2::VFunc01() {
    int state = -1;
    if (lbl_807C6A40.mVar[1] < lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mVar[1]++;
        lbl_807C6A40.mChanged = 1;
    } else if (fn_8001A444(2) <= lbl_807C6A40.mVar[5] &&
        Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[3]) {
        lbl_807C6A40.mVar[1] = 0;
        Order(0, 2);
        if (lbl_807C6A40.mVar[4] == 0) {
            fn_8001B508("CH_AI01", lbl_807C6B30.mPlayer);
            lbl_807C6A40.mVar[4] = 1;
        } else {
            fn_8001B508("CH_AI02", lbl_807C6B30.mPlayer);
            lbl_807C6A40.mVar[4] = 0;
        }
        state = Change(11);
    }
    return state;
}

int AI_np_wait_reaction_minus2::VFunc11() {
    if (Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[3] &&
        fn_8001A444(2) <= lbl_807C6A40.mVar[5]) {
        Order(0, 2);
        if (lbl_807C6A40.mVar[4] == 0) {
            fn_8001B508("CH_AI01", lbl_807C6B30.mPlayer);
            lbl_807C6A40.mVar[4] = 1;
        } else {
            fn_8001B508("CH_AI02", lbl_807C6B30.mPlayer);
            lbl_807C6A40.mVar[4] = 0;
        }
        return Change(11);
    }
    Order(0, 2);
    Order(19, 10);
    return Change(1);
}

int AI_np_wait_reaction_plus::VFunc00() {
    lbl_807C6A40.mVar[1] = 0;
    lbl_807C6A40.mVar[2] = 0;
    lbl_807C6A40.mVar[3] = lbl_807C68C0.mParam[2];
    lbl_807C6A40.mVar[4] = 0;
    lbl_807C6A40.mVar[5] = lbl_807C68C0.mParam[1];
    return Change(1);
}

int AI_np_wait_reaction_plus::VFunc01() {
    int state = -1;
    if (lbl_807C6A40.mVar[1] < lbl_807C6A40.mVar[2]) {
        lbl_807C6A40.mVar[1]++;
        lbl_807C6A40.mChanged = 1;
    } else if (fn_8001A444(2) >= lbl_807C6A40.mVar[5] &&
        Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[3]) {
        lbl_807C6A40.mVar[1] = 0;
        Order(0, 2);
        if (lbl_807C6A40.mVar[4] == 0) {
            fn_8001B508("CH_AI01", lbl_807C6B30.mPlayer);
            lbl_807C6A40.mVar[4] = 1;
        } else {
            fn_8001B508("CH_AI02", lbl_807C6B30.mPlayer);
            lbl_807C6A40.mVar[4] = 0;
        }
        state = Change(11);
    }
    return state;
}

int AI_np_wait_reaction_plus::VFunc11() {
    if (Distance(lbl_807C68C0.mSelf, lbl_807C6B30.mPlayer) < lbl_807C6A40.mVar[3] &&
        fn_8001A444(2) >= lbl_807C6A40.mVar[5]) {
        if (lbl_807C6A40.mVar[4] == 0) {
            fn_8001B508("CH_AI01", lbl_807C6B30.mPlayer);
            lbl_807C6A40.mVar[4] = 1;
        } else {
            fn_8001B508("CH_AI02", lbl_807C6B30.mPlayer);
            lbl_807C6A40.mVar[4] = 0;
        }
        return Change(11);
    }
    Order(0, 2);
    Order(19, 10);
    return Change(1);
}

int AI_quark01::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[1] = 240;
    lbl_807C6A40.mVar[4] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[5] = 100;
    lbl_807C6A40.mVar[2] = (int)(1.5f * lbl_807C68C0.mUnk30);
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_quark01::VFunc07() {
    int state = Move();
    if (state == 6) {
        int next = fn_800384DC();
        if (next == 12) {
            return Change(12);
        }
        if (next == 13) {
            return Change(13);
        }
        if (next == 1) {
            return Change(1);
        }
        next = fn_8003DBA4();
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_quark01::VFunc04() {
    int state = SwingOrWait();
    if (state == 5) {
        return Change(5);
    }
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_quark01::VFunc05() {
    int next = fn_800384DC();
    if (next == 12) {
        return Change(12);
    }
    if (next == 13) {
        return Change(13);
    }
    if (next == 1) {
        return Change(1);
    }
    int state = Combo();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    if (state == 8) {
        return Change(8);
    }
    return -1;
}

int AI_quark01::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_quark01::VFunc06() {
    int next = fn_800384DC();
    if (next == 1) {
        return Change(1);
    }
    if (next == 12) {
        return Change(12);
    }
    if (next == 13) {
        return Change(13);
    }
    int state = SwingOrStop();
    if (state == 5) {
        return Change(5);
    }
    if (state == 1) {
        return Change(1);
    }
    if (lbl_807C68C0.mStateTime < lbl_807C6A40.mVar[1]) {
        if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
            Order(4, lbl_807C68C0.mTarget);
            return Change(5);
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDistance > lbl_807C68C0.mUnk34) {
        if (Select634()) {
            Order(2, lbl_807C68C0.mSkillId);
            return Change(4);
        }
    }
    return -1;
}

int AI_quark01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_quark01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C68C0.mOrderDone) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int next = fn_800384DC();
            if (next == 1) {
                return Change(1);
            }
            if (next == 13) {
                return Change(13);
            }
            if (next == 12) {
                return Change(12);
            }
            next = fn_8003DBA4();
            if (next == 6) {
                return Change(6);
            }
            if (next == 4) {
                return Change(4);
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI_quark01::VFunc12() {
    if (lbl_807C68C0.mHpPercent >= lbl_807C6A40.mVar[5]) {
        Order(0, 0);
        return Change(1);
    }
    if (CountAttackers(lbl_807C68C0.mSelf) == 1) {
        if (lbl_807C68C0.mStateTime >= 30) {
            if (lbl_807C68C0.mTargetDistance <= lbl_807C68C0.mUnk30) {
                Order(5, 1);
                return Change(8);
            }
            return -1;
        }
        return -1;
    }
    Order(0, 0);
    return Change(1);
}

int AI_quark01::VFunc13() {
    if (fn_8001C01C(lbl_807C68C0.mSelf)) {
        if (Distance(lbl_807C68C0.mUnk28, lbl_807C68C0.mSelf) < lbl_807C6A40.mVar[2]) {
            if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
                Order(4, lbl_807C68C0.mTarget, AttackTime() / 3);
                return Change(5);
            }
            return -1;
        }
        return -1;
    }
    Order(0, 0);
    return Change(1);
}

int fn_800384DC() {
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 10) {
        return Change(1);
    }
    if (attacked == 1) {
        Order(15, 0);
        return Change(12);
    }
    if (fn_8001C01C(lbl_807C68C0.mSelf) &&
        (!fn_8001BE90(lbl_807C68C0.mUnk28) ||
         Distance(lbl_807C68C0.mUnk28, lbl_807C68C0.mSelf) >= 1.5 * lbl_807C6A40.mVar[2])) {
        Order(17, lbl_807C6A40.mVar[2]);
        return Change(13);
    }
    return -1;
}

int AI_quark02::VFunc00() {
    lbl_807C6A40.mVar[1] = 0;
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[3] = lbl_807C68C0.mParam[2];
    lbl_807C6A40.mVar[4] = lbl_807C68C0.mParam[3];
    lbl_807C6A40.mVar[5] = lbl_807C68C0.mParam[4];
    lbl_807C6A40.mVar[10] = 0;
    return Change(1);
}

int AI_quark02::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_quark02::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C6A40.mVar[1] == 0) {
        lbl_807C6A40.mChara[1] = lbl_807C68C0.mSelf;
        lbl_807C6A40.mChanged = 1;
        lbl_807C6A40.mVar[1] = 1;
        return -1;
    } else if (lbl_807C6A40.mVar[1] == 1) {
        if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
            CharaTask* leader = lbl_807C6A40.mChara[1];
            Order(9, leader, lbl_807C6A40.mVar[2]);
            lbl_807C68C0.mUnk28 = leader;
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[1] = 2;
            return -1;
        }
        lbl_807C6A40.mVar[1] = 4;
        lbl_807C6A40.mChanged = 1;
        return -1;
    } else if (lbl_807C6A40.mVar[1] == 2) {
        if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
            fn_8001BE00(lbl_807C68C0.mTarget);
            return -1;
        }
        lbl_807C6A40.mVar[1] = 0;
        lbl_807C6A40.mChanged = 1;
        return -1;
    }
    return -1;
}

int AI_silence_guard01::VFunc00() {
    int state = 1;
    lbl_807C6A40.mVar[4] = 60;
    lbl_807C6A40.mVar[5] = 100;
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_silence_guard01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C68C0.mOrderDone) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
            if (attacked == 1) {
                return Change(1);
            }
            if (attacked == 10) {
                return Change(1);
            }
            int next = fn_8003D6E8();
            if (next == 4) {
                return Change(4);
            }
            if (next == 5) {
                return Change(5);
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI_silence_guard01::VFunc04() {
    int state = Wait();
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_silence_guard01::VFunc07() {
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 10) {
        return Change(1);
    }
    if (attacked == 1) {
        return Change(1);
    }
    int state = Stop();
    if (state == 1) {
        int next = fn_8003D6E8();
        if (next == 5) {
            return Change(5);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_silence_guard01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_silence_guard01::VFunc05() {
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 1) {
        Order(15, 0);
        return Change(12);
    }
    if (attacked == 10) {
        return Change(1);
    }
    if (lbl_807C68C0.mOrderDone) {
        int next = fn_8003D6E8();
        if (next == 4) {
            return Change(4);
        }
        if (next == 5) {
            return Change(5);
        }
        return -1;
    }
    return -1;
}

int AI_sword_guard01::VFunc00() {
    lbl_807C6A40.mVar[1] = 90;
    lbl_807C6A40.mVar[4] = 60;
    lbl_807C6A40.mVar[5] = 100;
    int state = 1;
    lbl_807C6A40.mChanged = 1;
    if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
        state = 7;
    }
    return state;
}

int AI_sword_guard01::VFunc07() {
    int state = Move();
    if (state == 6) {
        int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
        if (attacked == 10) {
            return Change(1);
        }
        if (attacked == 1) {
            return Change(1);
        }
        int next = fn_8003DBA4();
        if (next == 6) {
            return Change(6);
        }
        if (next == 4) {
            return Change(4);
        }
        return -1;
    }
    return -1;
}

int AI_sword_guard01::VFunc04() {
    int state = SwingOrWait();
    if (state == 5) {
        return Change(5);
    }
    if (state == 7) {
        return Change(7);
    }
    return -1;
}

int AI_sword_guard01::VFunc05() {
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 10) {
        return Change(1);
    }
    if (attacked == 1) {
        Order(15, 0);
        return Change(12);
    }
    int state = Combo();
    if (state == 6) {
        int next = fn_8003DBA4();
        if (next == 4) {
            return Change(4);
        }
        if (next == 6) {
            return Change(6);
        }
        return -1;
    }
    if (state == 8) {
        return Change(8);
    }
    return -1;
}

int AI_sword_guard01::VFunc08() {
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_sword_guard01::VFunc06() {
    int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
    if (attacked == 1) {
        Order(15, 0);
        return Change(12);
    }
    if (attacked == 10) {
        return Change(1);
    }
    int state = SwingOrStop();
    if (state == 5) {
        return Change(5);
    }
    if (state == 1) {
        return Change(1);
    }
    if (lbl_807C68C0.mStateTime < lbl_807C6A40.mVar[1]) {
        if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
            Order(4, lbl_807C68C0.mTarget);
            return Change(5);
        }
        return -1;
    }
    if (lbl_807C68C0.mTargetDistance > lbl_807C68C0.mUnk34) {
        if (Select634()) {
            Order(2, lbl_807C68C0.mSkillId);
            return Change(4);
        }
    }
    return -1;
}

int AI_sword_guard01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_sword_guard01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C68C0.mOrderDone) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            int attacked = fn_8003D298(lbl_807C6A40.mVar[4], lbl_807C6A40.mVar[5]);
            if (attacked == 1) {
                Order(15, 0);
                return Change(12);
            }
            if (attacked == 10) {
                return Change(1);
            }
            int next = fn_8003DBA4();
            if (next == 6) {
                return Change(6);
            }
            if (next == 4) {
                return Change(4);
            }
            return -1;
        }
        return -1;
    }
    return -1;
}

int AI_sword_guard01::VFunc12() {
    if (lbl_807C68C0.mHpPercent >= lbl_807C6A40.mVar[5]) {
        Order(0, 0);
        return Change(1);
    }
    if (CountAttackers(lbl_807C68C0.mSelf) == 1) {
        if (lbl_807C68C0.mStateTime >= 30) {
            if (lbl_807C68C0.mTargetDistance <= lbl_807C68C0.mUnk30) {
                Order(5, 1);
                return Change(8);
            }
            return -1;
        }
        return -1;
    }
    Order(0, 0);
    return Change(1);
}

int AI_sword_leaderguard01::VFunc00() {
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[3] = lbl_807C68C0.mParam[2];
    lbl_807C6A40.mVar[4] = lbl_807C68C0.mParam[3];
    lbl_807C6A40.mVar[5] = lbl_807C68C0.mParam[4];
    lbl_807C6A40.mVar[10] = 0;
    return Change(1);
}

int AI_sword_leaderguard01::VFunc05() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mVar[1] == 4) {
            int state = Combo();
            if (state == 6) {
                Approach(lbl_807C68C0.mTarget, (int)(0.8f * lbl_807C68C0.mUnk30));
                return Change(6);
            }
            if (state == 8) {
                return Change(8);
            }
            return -1;
        }
        if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
            if (Distance(lbl_807C68C0.mSelf, lbl_807C6A40.mChara[1]) >= lbl_807C6A40.mVar[4] &&
                lbl_807C68C0.mStateTime > 30) {
                lbl_807C6A40.mVar[1] = 0;
                return Change(1);
            }
            if (Distance(lbl_807C68C0.mTarget, lbl_807C68C0.mSelf) < 0.5f * lbl_807C68C0.mUnk30) {
                Order(5, 1);
                lbl_807C6A40.mChanged = 1;
                lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
                return 8;
            }
            if (lbl_807C6A40.mVar[10] <= 0) {
                Order(5, 1);
                lbl_807C6A40.mChanged = 1;
                lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
                return 8;
            }
            lbl_807C6A40.mVar[10]--;
            return Change(-1);
        }
        lbl_807C6A40.mVar[1] = 0;
        return Change(1);
    }
    lbl_807C6A40.mVar[1] = 0;
    return Change(1);
}

int AI_sword_leaderguard01::VFunc08() {
    if (Distance(lbl_807C68C0.mSelf, lbl_807C6A40.mChara[1]) >= lbl_807C6A40.mVar[4]) {
        lbl_807C6A40.mVar[1] = 0;
        return Change(1);
    }
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_sword_leaderguard01::VFunc06() {
    int state = SwingOrStop();
    if (state == 5) {
        return Change(5);
    }
    if (state == 1) {
        return Change(1);
    }
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
        Order(4, lbl_807C68C0.mTarget, AttackTime());
        return Change(5);
    }
    return -1;
}

int AI_sword_leaderguard01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_sword_leaderguard01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C6A40.mVar[1] == 0) {
        if (FindLeader()) {
            lbl_807C6A40.mChara[1] = lbl_807C6B30.mFound;
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[1] = 1;
            return -1;
        }
        lbl_807C6A40.mVar[1] = 4;
        lbl_807C6A40.mChanged = 1;
        return -1;
    }
    if (lbl_807C6A40.mVar[1] == 1) {
        if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
            CharaTask* leader = lbl_807C6A40.mChara[1];
            Order(9, leader, lbl_807C6A40.mVar[2]);
            lbl_807C68C0.mUnk28 = leader;
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[1] = 2;
            return -1;
        }
        lbl_807C6A40.mVar[1] = 4;
        lbl_807C6A40.mChanged = 1;
        return -1;
    }
    if (lbl_807C6A40.mVar[1] == 2) {
        if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
            if (fn_8001BE00(lbl_807C68C0.mTarget)) {
                if (Distance(lbl_807C68C0.mTarget, lbl_807C6A40.mChara[1]) < lbl_807C6A40.mVar[3] &&
                    lbl_807C68C0.mStateTime > 30) {
                    lbl_807C6A40.mVar[1] = 3;
                    lbl_807C6A40.mChanged = 1;
                    Order(4, lbl_807C68C0.mTarget);
                    return 5;
                }
                if (Distance(lbl_807C68C0.mTarget, lbl_807C68C0.mSelf) < 0.75 * lbl_807C68C0.mUnk30) {
                    Order(5, 1);
                    lbl_807C6A40.mChanged = 1;
                    lbl_807C6A40.mVar[1] = 3;
                    lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
                    return 8;
                }
                return -1;
            }
            return -1;
        }
        lbl_807C6A40.mVar[1] = 0;
        return Change(-1);
    }
    if (lbl_807C6A40.mVar[1] == 3) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            Order(4, lbl_807C68C0.mTarget);
            return Change(5);
        }
        lbl_807C6A40.mVar[1] = 0;
        return Change(-1);
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            Approach(lbl_807C68C0.mTarget, (int)(0.8f * lbl_807C68C0.mUnk30));
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_sword_leaderguard02::VFunc00() {
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[3] = lbl_807C68C0.mParam[2];
    lbl_807C6A40.mVar[4] = lbl_807C68C0.mParam[3];
    lbl_807C6A40.mVar[5] = lbl_807C68C0.mParam[4];
    lbl_807C6A40.mVar[10] = 0;
    return Change(1);
}

int AI_sword_leaderguard02::VFunc05() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mVar[1] == 4) {
            int state = Combo();
            if (state == 6) {
                Approach(lbl_807C68C0.mTarget, (int)(0.8f * lbl_807C68C0.mUnk30));
                return Change(6);
            }
            if (state == 8) {
                return Change(8);
            }
            return -1;
        }
        if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
            if (Distance(lbl_807C68C0.mSelf, lbl_807C6A40.mChara[1]) >= lbl_807C6A40.mVar[4]) {
                lbl_807C6A40.mVar[1] = 0;
                return Change(1);
            }
            if (Distance(lbl_807C68C0.mTarget, lbl_807C68C0.mSelf) < 0.5f * lbl_807C68C0.mUnk30) {
                Order(5, 1);
                lbl_807C6A40.mChanged = 1;
                lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
                return 8;
            }
            if (lbl_807C6A40.mVar[10] <= 0) {
                Order(5, 1);
                lbl_807C6A40.mChanged = 1;
                lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
                return 8;
            }
            lbl_807C6A40.mVar[10]--;
            return Change(-1);
        }
        lbl_807C6A40.mVar[1] = 0;
        return Change(1);
    }
    lbl_807C6A40.mVar[1] = 0;
    return Change(1);
}

int AI_sword_leaderguard02::VFunc08() {
    if (Distance(lbl_807C68C0.mSelf, lbl_807C6A40.mChara[1]) >= lbl_807C6A40.mVar[4]) {
        lbl_807C6A40.mVar[1] = 0;
        return Change(1);
    }
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_sword_leaderguard02::VFunc06() {
    int state = SwingOrStop();
    if (state == 5) {
        return Change(5);
    }
    if (state == 1) {
        return Change(1);
    }
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
        Order(4, lbl_807C68C0.mTarget, AttackTime());
        return Change(5);
    }
    return -1;
}

int AI_sword_leaderguard02::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_sword_leaderguard02::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C6A40.mVar[20] == 0) {
        lbl_807C6A40.mVar[20] = lbl_807C68C0.mHpPercent;
        lbl_807C6A40.mChanged = 1;
        if (lbl_807C6A40.mVar[20] - lbl_807C68C0.mHpPercent > 0) {
            lbl_807C6A40.mVar[20] = lbl_807C68C0.mHpPercent;
            lbl_807C6A40.mVar[1] = 3;
        }
    } else if (lbl_807C6A40.mVar[20] - lbl_807C68C0.mHpPercent > 0) {
        lbl_807C6A40.mVar[20] = lbl_807C68C0.mHpPercent;
        lbl_807C6A40.mChanged = 1;
        lbl_807C6A40.mVar[1] = 3;
    }
    if (lbl_807C6A40.mVar[1] == 0) {
        if (FindLeader()) {
            lbl_807C6A40.mChara[1] = lbl_807C6B30.mFound;
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[1] = 1;
            return -1;
        }
        lbl_807C6A40.mVar[1] = 4;
        lbl_807C6A40.mChanged = 1;
        return -1;
    }
    if (lbl_807C6A40.mVar[1] == 1) {
        if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
            CharaTask* leader = lbl_807C6A40.mChara[1];
            Order(9, leader, lbl_807C6A40.mVar[2]);
            lbl_807C68C0.mUnk28 = leader;
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[1] = 2;
            return -1;
        }
        lbl_807C6A40.mVar[1] = 4;
        lbl_807C6A40.mChanged = 1;
        return -1;
    }
    if (lbl_807C6A40.mVar[1] == 2) {
        if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
            if (fn_8001BE00(lbl_807C68C0.mTarget)) {
                if (Distance(lbl_807C68C0.mTarget, lbl_807C6A40.mChara[1]) < lbl_807C6A40.mVar[3]) {
                    lbl_807C6A40.mVar[1] = 3;
                    lbl_807C6A40.mChanged = 1;
                    Order(4, lbl_807C68C0.mTarget);
                    return 5;
                }
                if (Distance(lbl_807C68C0.mTarget, lbl_807C68C0.mSelf) < 0.75 * lbl_807C68C0.mUnk30) {
                    Order(5, 1);
                    lbl_807C6A40.mChanged = 1;
                    lbl_807C6A40.mVar[1] = 3;
                    lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
                    return 8;
                }
                return -1;
            }
            return -1;
        }
        lbl_807C6A40.mVar[1] = 0;
        return Change(-1);
    }
    if (lbl_807C6A40.mVar[1] == 3) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            Approach(lbl_807C68C0.mTarget, (int)(0.8f * lbl_807C68C0.mUnk30));
            return Change(6);
        }
        lbl_807C6A40.mVar[1] = 0;
        return Change(-1);
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            Approach(lbl_807C68C0.mTarget, (int)(0.8f * lbl_807C68C0.mUnk30));
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_sword_leaderguard03::VFunc00() {
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[3] = lbl_807C68C0.mParam[2];
    lbl_807C6A40.mVar[4] = lbl_807C68C0.mParam[3];
    lbl_807C6A40.mVar[5] = lbl_807C68C0.mParam[4];
    lbl_807C6A40.mVar[7] = lbl_807C68C0.mParam[6];
    lbl_807C6A40.mVar[10] = 0;
    return Change(1);
}

int AI_sword_leaderguard03::VFunc05() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mVar[1] == 4) {
            int state = Combo();
            if (state == 6) {
                Approach(lbl_807C68C0.mTarget, (int)(0.8f * lbl_807C68C0.mUnk30));
                return Change(6);
            }
            if (state == 8) {
                int next = fn_8003BEB0();
                if (next == 8) {
                    next = Change(8);
                }
                return next;
            }
            return -1;
        }
        if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
            if (Distance(lbl_807C68C0.mSelf, lbl_807C6A40.mChara[1]) >= lbl_807C6A40.mVar[4]) {
                lbl_807C6A40.mVar[1] = 0;
                return Change(1);
            }
            if (Distance(lbl_807C68C0.mTarget, lbl_807C68C0.mSelf) < 0.5f * lbl_807C68C0.mUnk30) {
                int next = fn_8003BEB0();
                if (next == 8) {
                    lbl_807C6A40.mChanged = 1;
                    lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
                    next = 8;
                }
                return next;
            }
            if (lbl_807C6A40.mVar[10] <= 0) {
                int next = fn_8003BEB0();
                if (next == 8) {
                    lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
                    next = Change(8);
                }
                return next;
            }
            lbl_807C6A40.mVar[10]--;
            return Change(-1);
        }
        lbl_807C6A40.mVar[1] = 0;
        return Change(1);
    }
    lbl_807C6A40.mVar[1] = 0;
    return Change(1);
}

int AI_sword_leaderguard03::VFunc08() {
    if (Distance(lbl_807C68C0.mSelf, lbl_807C6A40.mChara[1]) >= lbl_807C6A40.mVar[4]) {
        lbl_807C6A40.mVar[1] = 0;
        return Change(1);
    }
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_sword_leaderguard03::VFunc06() {
    int state = SwingOrStop();
    if (state == 5) {
        return Change(5);
    }
    if (state == 1) {
        return Change(1);
    }
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
        Order(4, lbl_807C68C0.mTarget, AttackTime());
        return Change(5);
    }
    return -1;
}

int AI_sword_leaderguard03::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_sword_leaderguard03::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C6A40.mVar[1] == 0) {
        if (FindLeader()) {
            lbl_807C6A40.mChara[1] = lbl_807C6B30.mFound;
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[1] = 1;
            return -1;
        }
        lbl_807C6A40.mVar[1] = 4;
        lbl_807C6A40.mChanged = 1;
        return -1;
    }
    if (lbl_807C6A40.mVar[1] == 1) {
        if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
            CharaTask* leader = lbl_807C6A40.mChara[1];
            Order(9, leader, lbl_807C6A40.mVar[2]);
            lbl_807C68C0.mUnk28 = leader;
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[1] = 2;
            return -1;
        }
        lbl_807C6A40.mVar[1] = 4;
        lbl_807C6A40.mChanged = 1;
        return -1;
    }
    if (lbl_807C6A40.mVar[1] == 2) {
        if (fn_8001BE00(lbl_807C6A40.mChara[1])) {
            if (fn_8001BE00(lbl_807C68C0.mTarget)) {
                if (Distance(lbl_807C68C0.mTarget, lbl_807C6A40.mChara[1]) < lbl_807C6A40.mVar[3]) {
                    lbl_807C6A40.mVar[1] = 3;
                    lbl_807C6A40.mChanged = 1;
                    Order(4, lbl_807C68C0.mTarget);
                    return 5;
                }
                if (Distance(lbl_807C68C0.mTarget, lbl_807C68C0.mSelf) < 0.75 * lbl_807C68C0.mUnk30) {
                    lbl_807C6A40.mVar[1] = 3;
                    lbl_807C6A40.mChanged = 1;
                    int next = fn_8003BEB0();
                    if (next == 8) {
                        lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
                        next = 8;
                    }
                    return next;
                }
                return -1;
            }
            return -1;
        }
        lbl_807C6A40.mVar[1] = 0;
        return Change(-1);
    }
    if (lbl_807C6A40.mVar[1] == 3) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            Order(4, lbl_807C68C0.mTarget);
            return Change(5);
        }
        lbl_807C6A40.mVar[1] = 0;
        return Change(-1);
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            Approach(lbl_807C68C0.mTarget, (int)(0.8f * lbl_807C68C0.mUnk30));
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int fn_8003BEB0() {
    if (rand() % 99 < lbl_807C6A40.mVar[7]) {
        if (fn_8001BCB4(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[20])) {
            if (fn_8001BC38(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[20])) {
                Order(7, lbl_807C6A40.mVar[20], lbl_807C68C0.mTarget);
                lbl_807C6A40.mChanged = 1;
                lbl_807C6A40.mVar[20]++;
                if (fn_8001BCB4(lbl_807C68C0.mSelf, lbl_807C6A40.mVar[20])) {
                    return 8;
                }
                lbl_807C6A40.mVar[20] = 0;
                return 8;
            }
            Order(5, 1);
            return Change(8);
        }
        Order(5, 1);
        return Change(8);
    }
    Order(5, 1);
    return Change(8);
}

int AI_sword_pointguard01::VFunc00() {
    lbl_807C6A40.mVar[2] = lbl_807C68C0.mParam[1];
    lbl_807C6A40.mVar[3] = lbl_807C68C0.mParam[2];
    lbl_807C6A40.mVar[4] = lbl_807C68C0.mParam[3];
    lbl_807C6A40.mVar[5] = lbl_807C68C0.mParam[4];
    lbl_807C6A40.mVar[6] = lbl_807C68C0.mParam[5];
    lbl_807C6A40.mVar[10] = 0;
    return Change(1);
}

int AI_sword_pointguard01::VFunc05() {
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C6A40.mVar[1] == 4) {
            int state = Combo();
            if (state == 6) {
                Approach(lbl_807C68C0.mTarget, (int)(0.8f * lbl_807C68C0.mUnk30));
                return Change(6);
            }
            if (state == 8) {
                return Change(8);
            }
            return -1;
        }
        if (PointDistance(lbl_807C6A40.mVar[6], lbl_807C68C0.mSelf) >= lbl_807C6A40.mVar[4]) {
            lbl_807C6A40.mVar[1] = 0;
            return Change(1);
        }
        if (Distance(lbl_807C68C0.mTarget, lbl_807C68C0.mSelf) < 0.5f * lbl_807C68C0.mUnk30) {
            Order(5, 1);
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
            return 8;
        }
        if (lbl_807C6A40.mVar[10] <= 0) {
            Order(5, 1);
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
            return 8;
        }
        lbl_807C6A40.mVar[10]--;
        return Change(-1);
    }
    lbl_807C6A40.mVar[1] = 0;
    return Change(1);
}

int AI_sword_pointguard01::VFunc08() {
    if (PointDistance(lbl_807C6A40.mVar[6], lbl_807C68C0.mSelf) >= lbl_807C6A40.mVar[4]) {
        lbl_807C6A40.mVar[1] = 0;
        return Change(1);
    }
    int state = SwingAfterWait();
    if (state == 5) {
        return Change(5);
    }
    return -1;
}

int AI_sword_pointguard01::VFunc06() {
    int state = SwingOrStop();
    if (state == 5) {
        return Change(5);
    }
    if (state == 1) {
        return Change(1);
    }
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk30) {
        Order(4, lbl_807C68C0.mTarget, AttackTime());
        return Change(5);
    }
    return -1;
}

int AI_sword_pointguard01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_sword_pointguard01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C6A40.mVar[1] == 0) {
        lbl_807C6A40.mVar[1] = 1;
        return Change(-1);
    }
    if (lbl_807C6A40.mVar[1] == 1) {
        Order(8, lbl_807C6A40.mVar[6], lbl_807C6A40.mVar[2]);
        lbl_807C6A40.mChanged = 1;
        lbl_807C6A40.mVar[1] = 2;
        return -1;
    }
    if (lbl_807C6A40.mVar[1] == 2) {
        if (PointDistance(lbl_807C6A40.mVar[6], lbl_807C68C0.mTarget) < lbl_807C6A40.mVar[3]) {
            lbl_807C6A40.mVar[1] = 3;
            lbl_807C6A40.mChanged = 1;
            Order(4, lbl_807C68C0.mTarget);
            return 5;
        }
        if (Distance(lbl_807C68C0.mTarget, lbl_807C68C0.mSelf) < 0.75 * lbl_807C68C0.mUnk30) {
            Order(5, 1);
            lbl_807C6A40.mChanged = 1;
            lbl_807C6A40.mVar[1] = 3;
            lbl_807C6A40.mVar[10] = lbl_807C6A40.mVar[5];
            return 8;
        }
        return -1;
    }
    if (lbl_807C6A40.mVar[1] == 3) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            Order(4, lbl_807C68C0.mTarget);
            return Change(5);
        }
        lbl_807C6A40.mVar[1] = 0;
        return Change(-1);
    }
    if (fn_8001BE00(lbl_807C68C0.mTarget)) {
        if (lbl_807C68C0.mOrderDone) {
            Approach(lbl_807C68C0.mTarget, (int)(0.8f * lbl_807C68C0.mUnk30));
            return Change(6);
        }
        return -1;
    }
    return -1;
}

int AI_return_guard01::VFunc00() {
    lbl_807C6A40.mVar[2] = (int)(1.5f * lbl_807C68C0.mUnk30);
    return Change(1);
}

int AI_return_guard01::VFunc14() {
    if (EnterStep() == 1) {
        Order(0, 0);
        return Change(1);
    }
    return -1;
}

int AI_return_guard01::VFunc01() {
    if (EnterStep() == 1) {
        return -1;
    }
    if (lbl_807C68C0.mOrderDone) {
        if (fn_8001BE00(lbl_807C68C0.mTarget)) {
            Guard(lbl_807C6A40.mVar[2]);
            return Change(13);
        }
        return -1;
    }
    return -1;
}

int AI_return_guard01::VFunc13() {
    return -1;
}

int fn_8003CDB0() {
    if (lbl_807C68C0.mTargetDistance < fn_8001BD14(lbl_807C68C0.mSelf)) {
        if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
            Order(6, 1);
            return Change(9);
        }
        if (Select714()) {
            Order(2, lbl_807C68C0.mSkillId);
            return Change(4);
        }
        if (Select5DC()) {
            Order(2, lbl_807C68C0.mSkillId);
            return Change(4);
        }
        Order(6, 1);
        return Change(9);
    }
    if (Select634()) {
        Order(2, lbl_807C68C0.mSkillId);
        return Change(4);
    }
    Approach(lbl_807C68C0.mTarget);
    return Change(6);
}

int fn_8003D084(CharaTask* chara) {
    if (fn_8001BF44(lbl_807C68C0.mSelf, lbl_807C68C0.mSelf)) {
        if (Select5DC()) {
            return Change(4);
        }
        if (Select714()) {
            return Change(4);
        }
        return Change(1);
    }
    if (fn_8001BF44(lbl_807C68C0.mSelf, chara)) {
        if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
            return Change(1);
        }
        if (Select5DC()) {
            return Change(4);
        }
        if (Select714()) {
            return Change(4);
        }
        return Change(1);
    }
    return -1;
}

int fn_8003D298(int guardHp, int waitHp) {
    int state = CountAttackers(lbl_807C68C0.mSelf);
    if (state == 10) {
        if (lbl_807C68C0.mHpPercent < guardHp) {
            Order(14, 0);
            return Change(10);
        }
        return -1;
    }
    if (state == 1) {
        if (lbl_807C68C0.mHpPercent < waitHp) {
            Order(0, 15);
            return Change(1);
        }
        return -1;
    }
    return -1;
}

int fn_8003D3F8() {
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk44) {
        if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
            Order(7, 0);
            return Change(9);
        }
        if (Select5DC()) {
            Order(2, lbl_807C68C0.mSkillId);
            return Change(4);
        }
        Order(7, 0);
        return Change(9);
    }
    if (Select634()) {
        Order(2, lbl_807C68C0.mSkillId);
        return Change(4);
    }
    if (Select714()) {
        Order(2, lbl_807C68C0.mSkillId);
        return Change(4);
    }
    Approach(lbl_807C68C0.mTarget);
    return Change(6);
}

int fn_8003D6E8() {
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk44) {
        if (lbl_807C68C0.mTargetDistance >= lbl_807C68C0.mUnk30 * 2) {
            if (fn_8001BEB0(lbl_807C68C0.mSelf)) {
                return -1;
            }
            if (Select5DC()) {
                Order(2, lbl_807C68C0.mSkillId);
                return Change(4);
            }
            return -1;
        }
        if (lbl_807C68C0.mTargetDistance >= lbl_807C68C0.mUnk30) {
            if (Select984()) {
                Order(2, lbl_807C68C0.mSkillId);
                return Change(4);
            }
            if (Select714()) {
                Order(2, lbl_807C68C0.mSkillId);
                return Change(4);
            }
            Order(4, lbl_807C68C0.mTarget, AttackTime() / 2);
            return Change(5);
        }
        Order(4, lbl_807C68C0.mTarget, AttackTime() / 2);
        return Change(5);
    }
    if (Select634()) {
        Order(2, lbl_807C68C0.mSkillId);
        return Change(4);
    }
    if (Select714()) {
        Order(2, lbl_807C68C0.mSkillId);
        return Change(4);
    }
    return -1;
}

int fn_8003DBA4() {
    if (lbl_807C68C0.mTargetDistance < lbl_807C68C0.mUnk34 || fn_8001BEB0(lbl_807C68C0.mSelf)) {
        Approach(lbl_807C68C0.mTarget);
        return Change(6);
    }
    if (Select634()) {
        Order(2, lbl_807C68C0.mSkillId);
        return Change(4);
    }
    Approach(lbl_807C68C0.mTarget);
    return Change(6);
}
