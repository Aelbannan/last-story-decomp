#pragma once
#ifndef BATTLETASK_H
#define BATTLETASK_H

#include "AttackInfo.h"
#include "Bullet.h"
#include "HomingBullet.h"
#include "atn/Color.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/Texture.h"
#include "atn/MindowsScopePtr.h"
#include "atn/ModelBase.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/static_deque.h"


class AttackResult;  // list of the characters hit, filled by BattleTask::Attack; layout unknown
class CharaTask;
class HomingParam;

namespace atn {
class ColliBase;
class D2A_Task;
}  // namespace atn

namespace db {
struct Skill;

namespace wp {
struct SP;
}
}  // namespace db

// sizeof 0x3E3B0 (0x800F13BC), vtable 0x80779DA0, constructor 0x800F1430. The layout follows the constructor and the
// destructor; ranges that neither they nor the users touch are marked unknown. LastWorld_tools.rso names the nested
// types BetoModel, HateStruct, HateLine, HateLineEff, BattlePower, AttackLog and SITUATION_TYPE, but not their members.
class BattleTask : public atn::Task {
public:
    enum { CHARA_MAX = 72, BULLET_MAX = 256, HOMING_BULLET_MAX = 32 };

    // Which side is winning (0x8010AEF4). The names of the values are descriptive.
    enum SITUATION_TYPE {
        SITUATION_UNK0 = 0,
        SITUATION_ADVANTAGE = 1,
        SITUATION_NONE = 2,  // no battle
        SITUATION_DISADVANTAGE = 3
    };

    // sizeof 0x21C, constructor 0x8010D808, destructor 0x800F1F38 (both inline). The model is ef_neb01o.model.
    struct BetoModel {
        BetoModel() : mUnk000(0), mModel(0x505), mChara(0) {}

        int mUnk000;            // +0x000, is the model in use
        atn::ModelBase mModel;  // +0x004
        const CharaTask* mChara;  // +0x218, character that uses the model (0x80107274)
    };

    // What one enemy thinks of every character, sizeof 0x934. The name is inferred from the size of the array.
    struct HateStruct {
        HateStruct();   // 0x80108090
        ~HateStruct();  // 0x80108150
        void Reset();   // 0x801081D8, descriptive name
        int fn_80108378(const CharaTask* chara);  // number of the character in the BattleTask, -1 if there is none
        int fn_801083D8(int index);               // hate of that character with the modifiers applied

        CharaTask* mChara;             // +0x000
        int mUnk004;                   // +0x004
        int mHate[CHARA_MAX];          // +0x008, by index in mHate of BattleTask (0x801028E4)
        float mUnk128[CHARA_MAX];      // +0x128, 1
        float mUnk248;                 // +0x248, 1
        float mUnk24C[CHARA_MAX];      // +0x24C
        int mUnk36C[CHARA_MAX];        // +0x36C
        int mUnk48C[CHARA_MAX];        // +0x48C
        int mUnk5AC[CHARA_MAX];        // +0x5AC
        int mUnk6CC;                   // +0x6CC, random, 0 to 70
        short* mUnk6D0;                // +0x6D0, mUnk6D8 elements, 0
        short* mUnk6D4;                // +0x6D4, mUnk6D8 elements, -1
        int mUnk6D8;                   // +0x6D8, 5 in the story, 10 in multiplayer
        int mUnk6DC;                   // +0x6DC
        int mUnk6E0;                   // +0x6E0
        float mUnk6E4[CHARA_MAX];      // +0x6E4
        int mUnk804;                   // +0x804
        int mUnk808;                   // +0x808
        int mUnk80C[CHARA_MAX];        // +0x80C
        unsigned char mUnk92C;         // +0x92C, unknown
        bool mUnk92D;                  // +0x92D
        bool mUnk92E;                  // +0x92E
        bool mUnk92F;                  // +0x92F
        int mUnk930;                   // +0x930
    };

    // sizeof 0x78.
    struct HateLine {
        unsigned char mUnk00[0x70];  // +0x00, unknown
        int mUnk70;                  // +0x70
        short mUnk74;                // +0x74
        short mUnk76;                // +0x76
    };

    // sizeof 0x18.
    struct HateLineEff {
        atn::EffFile mUnk00;  // +0x00, ef_*a
        atn::EffFile mUnk0C;  // +0x0C, ef_*b
    };

    // Remaining strength of both sides (0x8010ACCC), sizeof 0x14. The names of the members are descriptive.
    struct BattlePower {
        BattlePower() { Clear(); }

        void Clear() {
            mPlayerHp = 0;
            mEnemyHp = 0;
            mPlayerNum = 0;
            mEnemyNum = 0;
            mUnk10 = false;
        }
        bool IsBattle() const { return mPlayerHp > 0 && mEnemyHp > 0; }

        int mPlayerHp;   // +0x00
        int mEnemyHp;    // +0x04
        int mPlayerNum;  // +0x08
        int mEnemyNum;   // +0x0C
        bool mUnk10;     // +0x10, an enemy has bit 0x00400000 of +0x12A4
    };

    // sizeof 0x28.
    struct AttackLog {
        AttackLog()
            : mType(2),
              mUnk04(0),
              mUnk08(0.0f),
              mUnk0C(0.0f),
              mUnk10(0.0f),
              mUnk14(0.0f),
              mUnk18(0.0f),
              mUnk1C(0.0f),
              mUnk20(0.0f),
              mUnk24(0) {}

        int mType;     // +0x00, the enum TYPE of the RSO
        int mUnk04;    // +0x04
        float mUnk08;  // +0x08
        float mUnk0C;  // +0x0C
        float mUnk10;  // +0x10
        float mUnk14;  // +0x14
        float mUnk18;  // +0x18
        float mUnk1C;  // +0x1C
        float mUnk20;  // +0x20
        int mUnk24;    // +0x24
    };

    // sizeof 8.
    struct UnkCBB0 {
        float mUnk00;  // +0x00
        int mUnk04;    // +0x04
    };

    BattleTask(atn::Task* parent);  // 0x800F1430
    virtual ~BattleTask();          // 0x800F1F94
    virtual bool Query();           // 0x800F26D4
    virtual void LoopExecute();     // 0x800F3EF4
    virtual void Draw();            // 0x800F5314

    static BattleTask* SetTask(atn::Task* parent);  // 0x800F13BC, creates and returns instance_

    static BattleTask* GetInstance() { return instance_; }  // 0x8013A194, descriptive name

    void fn_8013A19C(int a) { mUnk3E390[3] = a; }  // weak function in the game, name unknown
    int GetHitId();  // 0x800F8548
    // Fires db::Skill::mUnk48 bullets, homing ones if homing is set. Returns 0 only without a skill.
    int Throw(CharaTask* owner, const db::Skill* skill, const atn::Vector3& position, const atn::Vector3& direction,
              const HomingParam* homing, unsigned int flags, int arg7, float arg8, float arg9);  // 0x800F8574
    int Attack(AttackResult* result, int arg2, CharaTask* attacker, const db::Skill* skill, int arg5, float arg6,
               int arg7, int arg8);  // 0x800F8C6C
    int Attack(CharaTask* attacker, const db::Skill* skill, int hitId, float arg6, int arg7, int arg8) {  // 0x802F0964
        return Attack(0, 0, attacker, skill, hitId, arg6, arg7, arg8);
    }
    // Shows the damage of a skill that hits without an attack.
    void fn_800FD658(CharaTask* attacker, CharaTask* target, const db::Skill* skill, int hitId, int a, int b);
    void Explode(CharaTask* attacker, const db::Skill* skill, int hitId, const atn::Vector3& position,
                 const atn::Vector3& rotation, float radius, int arg6, int arg7, int arg8, int arg9,
                 float arg10);  // 0x800FAB80

    // Hits the target with the skill 10000 (0x800FDF14).
    int fn_800FDE60(CharaTask* attacker, CharaTask* target, const atn::Vector3& direction);
    int fn_800FDF14(AttackInfo& info);             // carries out one hit
    void fn_80103600(CharaTask* chara);
    void fn_80103FD4();
    // Character near the line that starts at the position. The angle is the largest one between them.
    CharaTask* fn_801002DC(const CharaTask* owner, const atn::Vector3& position, const atn::Vector3& direction,
                           float distance, float angle, int arg5);
    int fn_80100BB8();                             // returns 0
    Bullet* fn_801010A0();                         // first unused bullet or null
    HomingBullet* fn_801010E8();                   // first unused homing bullet or null
    void fn_80101138();                            // moves the bullets that are in use
    void fn_801011B8();                            // ends all bullets
    void fn_8010129C();                            // slot 4 of every bullet
    // Effect of a hit; type counts from 1.
    void fn_80101434(const atn::Vector3& position, const atn::Vector3& rotation, int type, int size);
    // Effects and sounds for the condition flags that have started or ended.
    void fn_80101524(const atn::Vector3& position, const atn::Vector3& rotation, unsigned int condition,
                     unsigned int oldCondition, const CharaTask* chara);
    void fn_801021B4(atn::ColliBase* arg1, int arg2, int arg3);
    void fn_801027A4(CharaTask* chara);            // adds the character to mHate
    void fn_80102824(const CharaTask* chara, CharaTask* newChara);  // replaces a character
    int GetCharaIndex(const CharaTask* chara);     // 0x80102890, descriptive name; -1 if there is none
    // Hate of one character towards another, or of all of them towards it if chara is null.
    void fn_801028E4(const CharaTask* chara, const CharaTask* target, int hate);
    void fn_8010337C(const CharaTask* chara, const CharaTask* target);
    int fn_80103484(const CharaTask* chara, const CharaTask* target);  // HateStruct::fn_801083D8, or the mean of all
    HateStruct* GetHateStruct(const CharaTask* chara);  // 0x80103F60, descriptive name; null if there is none
    void SetHateAttRange(int range);               // 0x80105510, name inferred from LastWorld_tools.rso
    void fn_8010743C(const atn::Vector3* position, int restart, float scale);
    void fn_8010653C(const CharaTask* chara, const atn::ModelBase* model);
    void fn_80107574();
    // Pops up the amount of a damage or a recovery at a position. flags go to the PopupTask; with skipZero an empty
    // damage shows nothing.
    void fn_80108C10(const DamageResult& result, const atn::Vector3& position, const CharaTask* attacker,
                     const CharaTask* target, unsigned int flags, int skipZero);
    // Adds the line of an event of the battle to the LogMessageTask. The kind selects the text and its arguments: a
    // number of an item, a weapon, a skill or a text, or plain numbers.
    void fn_801092C8(int kind, const CharaTask* chara, int a, int b);
    void fn_80109828(const wchar_t* text);           // adds a line to the LogMessageTask
    void fn_80109864(const db::wp::SP* sp, const CharaTask* chara);  // line about a special effect of a weapon
    void fn_80108F38(const atn::Vector3& position, unsigned int condition);  // pops up the text of a condition flag
    atn::Vector3 fn_80109950(const CharaTask* chara);  // where it goes in the fight around its target
    CharaTask* fn_8010C948(const CharaTask* chara);  // the character with the highest value in its row of mUnk391E0
    float fn_8010CCD8(const CharaTask* chara);
    void fn_8010AB34();
    void fn_8010AB94();
    void fn_8010ABF4();  // starts the measurement of the battle power
    void fn_8010AC60();
    void fn_8010ACCC();  // measures the battle power
    void fn_8010AEF4();  // updates the situation
    float fn_8010CA24();
    float fn_8010CA2C();
    float fn_8010CA34();
    float fn_8010CCD0();
    bool fn_8010D770(const db::Skill* skill);
    bool fn_8010D7B4(const db::Skill* skill);

    // Remove the effects of one group whose key (see 0x80232B7C) is the character or its model.
    void fn_801059F8(const CharaTask* chara);
    void fn_80105B3C(const CharaTask* chara);
    void fn_80105F3C(const CharaTask* chara);
    void fn_8010607C(const CharaTask* chara);
    void fn_8010652C(const CharaTask* chara);
    void fn_80107850(const atn::ModelBase* model);
    void fn_801079B0(const atn::ModelBase* model);
    void fn_80107B20(const atn::ModelBase* model);
    void fn_80107BD8(const atn::ModelBase* model);
    void fn_80107CA8(const CharaTask* chara, unsigned int arg2);
    void fn_80107D94(const atn::ModelBase* model);
    void fn_80107E58(const atn::ModelBase* model);
    void fn_80107F10(const atn::ModelBase* model);
    void fn_80107FC8(const atn::ModelBase* model);

    // Start one effect on the model; the key and the number of the group are for the GroupClear function that ends it.
    void fn_80105950(const CharaTask* chara, const atn::ModelBase* model);
    void fn_80105A08(const CharaTask* chara, const atn::ModelBase* model);
    void fn_80105AB0(const CharaTask* chara, const atn::ModelBase* model, const atn::Color& color);
    void fn_80105B4C(const CharaTask* chara, const atn::ModelBase* model, const atn::Color& color);
    void fn_80105BD8(const atn::ModelBase* model);
    void fn_80105C9C(const CharaTask* chara, const atn::ModelBase* model);
    void fn_80105F4C(const CharaTask* chara, const atn::ModelBase* model);
    void fn_8010608C(const CharaTask* chara, const atn::ModelBase* model);
    void fn_80105DCC(const CharaTask* chara, const atn::ModelBase* model, int no);
    void fn_801061BC(const CharaTask* chara, const atn::ModelBase* model, int a);
    void fn_801065E4(const CharaTask* chara);
    void fn_801065F4(const CharaTask* chara, const atn::ModelBase* model, const atn::Color& color);
    void fn_80106680(const CharaTask* chara, const atn::ModelBase* model);
    void fn_80106728(const atn::ModelBase* key, const atn::ModelBase* model);
    void fn_801067D0(const CharaTask* chara, const atn::ModelBase* model);
    void fn_801070C8(int id, const CharaTask* key, int group, const atn::ModelBase* model,
                     const atn::Vector3& position, const atn::Vector3& rotation, float scale, const atn::Color& color);
    void fn_80107168(int id, const CharaTask* key, int group, const atn::ModelBase* model,
                     const atn::Vector3& position, const atn::Vector3& rotation, float scale, const atn::Color& color);
    void fn_80107208(int id, const atn::Vector3& position, float volume);
    // Dust or spray where a character crosses the ground between two positions.
    void fn_8010A308(const atn::Vector3& from, const atn::Vector3& to, float radius);  // 0x8010A308
    bool fn_80107274(const CharaTask* chara);
    void fn_80107380(const CharaTask* chara);
    void fn_801076D0(const atn::ModelBase* key, const atn::ModelBase* model);
    void fn_80107798(const atn::ModelBase* key, unsigned int arg2);
    void fn_801077A8(const atn::ModelBase* key, const atn::ModelBase* model);
    void fn_80107860(const atn::ModelBase* key, const atn::ModelBase* model);
    void fn_80107908(const atn::ModelBase* key, const atn::ModelBase* model);
    void fn_801079C0(const atn::ModelBase* key, const atn::ModelBase* model);
    void fn_80107A68(const atn::ModelBase* key);
    void fn_80107A78(const atn::ModelBase* key, const atn::ModelBase* model);
    void fn_80107B30(const atn::ModelBase* key, const atn::ModelBase* model);
    void fn_80107BE8(const CharaTask* chara, const atn::ModelBase* model);
    void fn_80107CEC(const atn::ModelBase* key, const atn::ModelBase* model, float scale);
    void fn_80107DA4(const atn::ModelBase* key, const atn::ModelBase* model, const atn::Vector3& position, float scale);
    void fn_80107E68(const atn::ModelBase* key, const atn::ModelBase* model);
    void fn_80107F20(const atn::ModelBase* key, const atn::ModelBase* model, float scale);
    void fn_80107FD8(const atn::ModelBase* key, const atn::ModelBase* model);
    void fn_80108080(const atn::ModelBase* key);
    void fn_80103E60(CharaTask* target);
    void fn_801058F8();

    // Character by index, inlined at every use (0x80108424). The name is descriptive.
    CharaTask* GetChara(int index) { return index < 0 || index >= mCharaNum ? 0 : mHate[index].mChara; }
    // Inlined in 0x8010AB34 and 0x8010AB94; name and argument from LastWorld_tools.rso.
    void AddFriendMorale(float value) {
        mMorale = 0.0f > (mMorale + value < mMoraleMax ? mMorale + value : mMoraleMax)
                      ? 0.0f
                      : (mMorale + value < mMoraleMax ? mMorale + value : mMoraleMax);
    }
    void fn_80371664() { mUnkCBAC = 0; }  // 0x80371664, emitted in GameTask.cpp

    static BattleTask* instance_;  // 0x8087F048

    // Public: 0x803748E0 (GameTask), 0x80108424 (HateStruct) and other classes use the members directly.
    int mUnk48;                                            // +0x00048
    unsigned char mUnk4C[0x100];                           // +0x0004C, unknown
    int mHitId;                                            // +0x0014C, last number given out by GetHitId
    Bullet mBullet[BULLET_MAX];                            // +0x00150
    HomingBullet mHomingBullet[HOMING_BULLET_MAX];         // +0x0A150
    BetoModel mBetoModel[8];                               // +0x0BA50
    atn::D2A_Task* mUnkCB30;                               // +0x0CB30
    int mUnkCB34;                                          // +0x0CB34
    float mUnkCB38[8];                                     // +0x0CB38
    int mUnkCB58;                                          // +0x0CB58
    float mUnkCB5C;                                        // +0x0CB5C
    atn::D2A_Task* mUnkCB60;                               // +0x0CB60
    atn::Vector3 mUnkCB64;                                 // +0x0CB64, 0, 0, 1
    atn::Vector3 mUnkCB70;                                 // +0x0CB70, 0, 0, 1
    atn::Texture mIconDamage;                    // +0x0CB7C, icon_damage.texture
    int mUnkCBAC;                                          // +0x0CBAC
    UnkCBB0 mUnkCBB0[8];                                   // +0x0CBB0
    HateStruct mHate[CHARA_MAX];                           // +0x0CBF0
    int mUnk36290[CHARA_MAX];                              // +0x36290
    int mCharaNum;                                         // +0x363B0, used elements of mHate
    int mUnk363B4;                                         // +0x363B4
    int mUnk363B8;                                         // +0x363B8
    int mHateAttRange;                                     // +0x363BC, 40; 20 to 300 or 9999
    atn::EfpFile mUnk363C0;                                // +0x363C0, ef_sp004a2
    atn::EfpFile mUnk363CC;                                // +0x363CC, ef_sp004d2
    atn::EfpFile mUnk363D8;                                // +0x363D8, ef_sp019a
    atn::EfpFile mUnk363E4;                                // +0x363E4, ef_sp019b
    atn::EffFile mUnk363F0[3][7];                          // +0x363F0, by type and size of the hit (0x80101434)
    atn::EfpFile mUnk364EC;                                // +0x364EC, ef_cm007
    atn::EfpFile mUnk364F8[3];                             // +0x364F8
    atn::EffFile mUnk3651C[5];                             // +0x3651C
    atn::EffFile mUnk36558[5];                             // +0x36558
    atn::EffFile mUnk36594[3];                             // +0x36594
    atn::EfpFile mUnk365B8;                                // +0x365B8, ef_sp017h
    atn::EfpFile mUnk365C4;                                // +0x365C4, ef_bs072h
    atn::EfpFile mUnk365D0;                                // +0x365D0
    atn::EfpFile mUnk365DC;                                // +0x365DC, ef_cm008
    atn::EfpFile mUnk365E8[7];                             // +0x365E8
    atn::EfpFile mUnk3663C[31];                            // +0x3663C
    int mUnk367B0;                                         // +0x367B0, 2; GameTask +0x5618 or +0x561C (0x803748E0)
    int mUnk367B4;                                         // +0x367B4
    HateLine mHateLine[CHARA_MAX];                         // +0x367B8
    HateLineEff mUnk38978;                                 // +0x38978, 01a and 01b
    HateLineEff mUnk38990;                                 // +0x38990, 03a and 03b
    HateLineEff mUnk389A8;                                 // +0x389A8, 07a and 07b
    int mUnk389C0;                                         // +0x389C0, 1
    atn::Texture mHateMove;                      // +0x389C4, hatemove.texture
    atn::EffFile mUnk389F4;                                // +0x389F4, ef_ui001; also the key of its effect (0x8010743C)
    int mUnk38A00;                                         // +0x38A00
    float mMorale;                                         // +0x38A04, 0 to mMoraleMax
    int mUnk38A08;                                         // +0x38A08
    float mMoraleMax;                                      // +0x38A0C, 120
    float mUnk38A10;                                       // +0x38A10, 0.333
    float mUnk38A14;                                       // +0x38A14, 80
    float mUnk38A18;                                       // +0x38A18
    float mUnk38A1C;                                       // +0x38A1C, 80
    float mUnk38A20;                                       // +0x38A20, 20
    float mUnk38A24;                                       // +0x38A24, 10
    float mUnk38A28;                                       // +0x38A28, added to mMorale by 0x8010AB34
    float mUnk38A2C;                                       // +0x38A2C, added to mMorale by 0x8010AB94
    float mUnk38A30[2];                                    // +0x38A30
    float mUnk38A38;                                       // +0x38A38, 1.5
    float mUnk38A3C;                                       // +0x38A3C, 1
    float mUnk38A40;                                       // +0x38A40, 1
    float mUnk38A44;                                       // +0x38A44, 0.006
    float mUnk38A48;                                       // +0x38A48, 0.01
    float mUnk38A4C;                                       // +0x38A4C, 0.05
    float mUnk38A50;                                       // +0x38A50, 0.012
    float mUnk38A54;                                       // +0x38A54, 0.005
    atn::MindowsScopePtr mMindows;                         // +0x38A58, folder "Battle"
    AttackInfo mAttackInfo;                                // +0x38A5C
    atn::EfpFile mUnk38AF4;                                // +0x38AF4, ef_sp002a
    atn::EfpFile mUnk38B00;                                // +0x38B00, ef_bu044a
    atn::EfpFile mUnk38B0C[3];                             // +0x38B0C, ef_sp010a, ef_sp011a, ef_sp012a
    atn::EfpFile mUnk38B30;                                // +0x38B30, ef_bu044d
    atn::EfpFile mUnk38B3C;                                // +0x38B3C, ef_sp002d
    atn::EfpFile mUnk38B48;                                // +0x38B48, ef_bu044b
    atn::EfpFile mUnk38B54;                                // +0x38B54, ef_sp002e
    atn::EfpFile mUnk38B60;                                // +0x38B60, ef_bu044e
    atn::EfpFile mUnk38B6C[3];                             // +0x38B6C, ef_sp017a, b, c
    atn::EfpFile mUnk38B90[3];                             // +0x38B90, ef_sp017a, b, c
    atn::EfpFile mUnk38BB4;                                // +0x38BB4, ef_sc003_01a
    atn::EfpFile mUnk38BC0;                                // +0x38BC0, ef_sc004a
    atn::EfpFile mUnk38BCC;                                // +0x38BCC, ef_sc004a
    atn::EfpFile mUnk38BD8;                                // +0x38BD8, ef_sc005a
    atn::EfpFile mUnk38BE4;                                // +0x38BE4, ef_sc035a
    atn::EfpFile mUnk38BF0;                                // +0x38BF0, ef_sc010a
    atn::EfpFile mUnk38BFC;                                // +0x38BFC, ef_sc012
    atn::EfpFile mUnk38C08;                                // +0x38C08, ef_sc015
    atn::EfpFile mUnk38C14;                                // +0x38C14, ef_sc024
    atn::EfpFile mUnk38C20;                                // +0x38C20, ef_sc030
    atn::EfpFile mUnk38C2C;                                // +0x38C2C, ef_sc031
    atn::EfpFile mUnk38C38;                                // +0x38C38, ef_sc038a
    atn::EfpFile mUnk38C44;                                // +0x38C44, ef_sc039
    atn::EfpFile mUnk38C50;                                // +0x38C50, ef_bs007a
    atn::EfpFile mUnk38C5C;                                // +0x38C5C, ef_uc067
    atn::EfpFile mUnk38C68;                                // +0x38C68, ef_sc017
    int mUnk38C74;                                         // +0x38C74
    float mUnk38C78[5];                                    // +0x38C78
    float mUnk38C8C;                                       // +0x38C8C, 1
    BattlePower mBattlePower;                              // +0x38C90
    BattlePower mPrevBattlePower;                          // +0x38CA4, at the previous measurement
    BattlePower mBaseBattlePower;                          // +0x38CB8, at the last change of the situation
    SITUATION_TYPE mSituation;                             // +0x38CCC
    SITUATION_TYPE mPrevSituation;                         // +0x38CD0
    atn::static_deque<AttackLog, 32> mAttackLog;           // +0x38CD4
    int mUnk391DC;                                         // +0x391DC
    int mUnk391E0[CHARA_MAX][CHARA_MAX];                   // +0x391E0, cleared with memset; elements inferred
    atn::Task* mUnk3E2E0;                                  // +0x3E2E0, owner of mUnk3E2E8, if it is a character
    atn::Task* mUnk3E2E4;                                  // +0x3E2E4, owner of mUnk3E2E8, if it is a gimmick
    atn::ColliBase* mUnk3E2E8;                             // +0x3E2E8, compared with a ColliSphere in 0x80459F24
    int mUnk3E2EC;                                         // +0x3E2EC
    int mUnk3E2F0;                                         // +0x3E2F0
    atn::D2A_Task* mUnk3E2F4;                              // +0x3E2F4
    int mUnk3E2F8;                                         // +0x3E2F8
    float mUnk3E2FC;                                       // +0x3E2FC, 0.1
    int mUnk3E300;                                         // +0x3E300, 1 = the effect of 0x8010743C is shown, 2 = ended
    atn::Color mUnk3E304;                                  // +0x3E304, 1, 1, 1, 0
    int mUnk3E314;                                         // +0x3E314
    unsigned char mUnk3E318[0x30];                         // +0x3E318, unknown
    atn::EfpFile mUnk3E348[6];                             // +0x3E348, ef_ui018a, b, c, ef_ui008a, b, c
    int mUnk3E390[4];                                      // +0x3E390
    float mUnk3E3A0;                                       // +0x3E3A0, 4
    float mUnk3E3A4;                                       // +0x3E3A4, 0.1
    float mUnk3E3A8;                                       // +0x3E3A8, 6
    unsigned char mUnk3E3AC[4];                            // +0x3E3AC, unknown
};

#endif  // BATTLETASK_H
