#pragma once
#ifndef GAMEUI_H
#define GAMEUI_H

#include "atn/Color.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/D3AnimeInstance.h"
#include "atn/EffFile.h"
#include "atn/Matrix3x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Task.h"
#include "atn/Texture.h"
#include "atn/Vector2.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"
#include "std/basic_string.h"
#include "std/vector.h"
#include "atn/MathConstant.h"

class CharaTask;
class EnemyTask;
class GameMessageWindow;
class GameTextMessageWindow;
struct CharaParam;
struct GameMessage;
struct SkillEffect;

namespace db {
struct Item;
struct Skill;
struct SkillBase;
struct SkillGrowth;
}  // namespace db

class CharaTask;

// Battle screen task. Primary vtable 0x8078C58C (5 slots). Sizeof 0x28B0 (0x803CE910).
// The names of the nested types with a comment "RSO" are in LastWorld_tools.rso, and so are StartItemGet and Order;
// Order is assigned by elimination. The other names of types are descriptive or unknown.
class GameUI : public atn::Task {
public:
    // Button help of an action, sizeof 0x1C. Built and copied at 0x802ADCDC.
    struct Unk764 {
        // Inlined at 0x8045EE20 and 0x802C5FD0.
        Unk764() : mUnk00(-1), mUnk04(-1), mUnk08(-1), mUnk0C(0), mUnk10(0), mUnk14(0), mUnk18(0) {}
        Unk764(int a, int b) : mUnk08(-1), mUnk0C(0), mUnk10(0), mUnk14(0), mUnk18(0) {
            mUnk00 = a;
            mUnk04 = b;
        }
        explicit Unk764(int a)  // inlined in 0x800E4278
            : mUnk00(a), mUnk04(-1), mUnk08(-1), mUnk0C(0), mUnk10(0), mUnk14(0), mUnk18(0) {}

        // Inlined in 0x803E3384; the name is descriptive.
        void Clear() {
            mUnk00 = -1;
            mUnk04 = -1;
            mUnk08 = -1;
            mUnk0C = 0;
            mUnk10 = 0;
            mUnk14 = 0;
            mUnk18 = 0;
        }

        int mUnk00;  // +0x00, 6: mUnk04 is the number of an action
        int mUnk04;  // +0x04
        int mUnk08;  // +0x08
        CharaTask* mUnk0C;  // +0x0C, target
        const db::Item* mUnk10;  // +0x10, its name is shown
        int mUnk14;  // +0x14
        int mUnk18;  // +0x18
    };

    // Status of one character of the own side. RSO, sizeof 0x60.
    struct PlayerInfo {
        PlayerInfo()
            : mUnk00(0), mVisible(0), mHpmp(0), mTpShine(0), mLv(0), mIconHelpLoop(0), mLast(0), mHeal(0),
              mIconHateLoop(0), mWindShine(0), mUnk30(0), mUnk34(0), mUnk38(0), mUnk3C(0.0f), mUnk40(0), mUnk44(0.0f),
              mUnk48(0), mUnk4C(0), mUnk50(0), mUnk54(0), mUnk58(0), mUnk5C(0) {}

        // Inlined in 0x803E0D4C; the name is descriptive.
        void Clear() {
            mUnk30 = 0;
            mUnk34 = 0;
            mUnk38 = 0;
            mUnk3C = 0.0f;
            mUnk40 = 0;
            mUnk44 = 0.0f;
            mUnk48 = 0;
            mUnk4C = 0;
            mUnk54 = 0;
            mUnk58 = 0;
            mUnk5C = 0;
        }

        int mUnk00;                            // +0x00, frames of the scrolling, 0 to 20
        int mVisible;                          // +0x04
        CharaTask* mChara;                     // +0x08
        atn::D2A_TaskInstance* mHpmp;          // +0x0C
        atn::D2A_TaskInstance* mTpShine;       // +0x10
        atn::D2A_TaskInstance* mLv;            // +0x14
        atn::D2A_TaskInstance* mIconHelpLoop;  // +0x18
        atn::D2A_TaskInstance* mLast;          // +0x1C
        atn::D2A_TaskInstance* mHeal;          // +0x20
        atn::D2A_TaskInstance* mIconHateLoop;  // +0x24, only the player
        atn::D2A_TaskInstance* mWindShine;     // +0x28, only the player
        atn::D2A_TaskInstance* mLvup;          // +0x2C
        int mUnk30;                            // +0x30, HP of the last frame
        int mUnk34;                            // +0x34, maximum HP of the last frame
        int mUnk38;                            // +0x38, HP that are shown
        float mUnk3C;                          // +0x3C, rate of the HP that are shown
        int mUnk40;                            // +0x40
        float mUnk44;                          // +0x44, rate of the experience
        int mUnk48;                            // +0x48, frames
        int mUnk4C;                            // +0x4C, frames
        int mUnk50;                            // +0x50, 1 while the shown HP fall
        int mUnk54;                            // +0x54, level of the last frame
        int mUnk58;                            // +0x58, maximum level of the last frame
        int mUnk5C;                            // +0x5C
    };

    // RSO, sizeof 0x08.
    struct OneshotParam {
        int mType;          // +0x00, index in IconInfo::mAnim
        CharaTask* mChara;  // +0x04
    };

    // Icon next to a character of the own side. RSO, sizeof 0x20.
    struct IconInfo {
        IconInfo() : mMagStart(0), mDefault(0), mCurrent(-1) {}

        atn::D2A_TaskInstance* mAnim[5];   // +0x00, one of the next two or an own one
        atn::D2A_TaskInstance* mMagStart;  // +0x14
        atn::D2A_TaskInstance* mDefault;   // +0x18
        int mCurrent;                      // +0x1C, index in mAnim, -1 for none
    };

    // RSO, sizeof 0x0C.
    struct EnemyHealPopup {
        int mValue;         // +0x00
        int mFrame;         // +0x04
        CharaTask* mChara;  // +0x08
    };

    // RSO, sizeof 0x24.
    struct TargetLockInfo {
        atn::Vector3 mPosition;        // +0x00
        atn::Vector3 mScreenPosition;  // +0x0C
        atn::Vector2 mScale;           // +0x18
        float mDistance;               // +0x20
    };

    // RSO, sizeof 0x20.
    struct AccessPointAnime {
        AccessPointAnime() {}

        atn::D3AnimeInstance* mOpen;         // +0x00
        atn::D3AnimeInstance* mLoop;         // +0x04
        atn::D3AnimeInstance* mHostileOpen;  // +0x08
        atn::D3AnimeInstance* mHostileLoop;  // +0x0C
        atn::D3AnimeInstance* mLargeOpen;    // +0x10
        atn::D3AnimeInstance* mLargeLoop;    // +0x14
        atn::D3AnimeInstance* mEventOpen;    // +0x18
        atn::D3AnimeInstance* mEventLoop;    // +0x1C
    };

    // RSO, sizeof 0x20.
    struct AccessPoint {
        AccessPoint() : mType(0), mPosition(0.0f, 0.0f, 0.0f), mUnk14(0), mUnk18(0), mUnk1C(0.0f) {}

        // Inlined in 0x803CF74C; the name is descriptive.
        void Clear() {
            mType = 0;
            mChara = 0;
            mPosition = atn::constant::VEC3_ZERO;
            mUnk14 = 0;
            mUnk18 = 0;
            mUnk1C = 0.0f;
        }

        int mType;               // +0x00
        atn::Vector3 mPosition;  // +0x04
        CharaTask* mChara;       // +0x10
        int mUnk14;              // +0x14, the player's action starts it, comes before the others
        int mUnk18;              // +0x18, far away
        float mUnk1C;            // +0x1C, alpha
    };

    // RSO, sizeof 0x20.
    struct InfoParam {
        InfoParam() : mUnk00(0), mUnk04(0), mItem(0), mSkill(0), mChara(0) {}

        int mUnk00;              // +0x00
        int mUnk04;              // +0x04, 1: mItem, mSkill and mChara are used, 0: mText
        std::wstring mText;      // +0x08
        const db::SkillBase* mItem;   // +0x14, a skill or an item
        const db::SkillBase* mSkill;  // +0x18, its help is shown
        CharaTask* mChara;       // +0x1C
    };

    // Effect between two characters on the tactics screen. RSO, sizeof 0x7C.
    struct TacViewEffParent {
        TacViewEffParent() : mUnk78(0.0f) {}

        atn::Matrix3x4 mStart;  // +0x00
        atn::Matrix3x4 mEnd;    // +0x30
        atn::Vector3 mUnk60;    // +0x60
        atn::Vector3 mUnk6C;    // +0x6C
        float mUnk78;           // +0x78
    };

    // RSO, sizeof 0x0C.
    struct DiffuseParam {
        DiffuseParam() : mType(-1), mChara(0), mSkill(0) {}
        DiffuseParam(int type, CharaTask* chara, const db::SkillBase* skill)
            : mType(type), mChara(chara), mSkill(skill) {}

        int mType;               // +0x00
        CharaTask* mChara;       // +0x04
        const db::SkillBase* mSkill;  // +0x08
    };

    // Counter on an enemy. RSO, sizeof 0x10.
    struct BarrierParam {
        BarrierParam() : mChara(0), mCount(0), mMax(1), mUnk0C(0) {}
        BarrierParam(const CharaTask* chara, int count, int max, int a)
            : mChara(chara), mCount(count), mMax(max), mUnk0C(a) {}

        const CharaTask* mChara;  // +0x00
        int mCount;               // +0x04
        int mMax;                 // +0x08
        int mUnk0C;               // +0x0C
    };

    // RSO, sizeof 0x08.
    struct CharaSortParam {
        float mDistance;    // +0x00, squared
        CharaTask* mChara;  // +0x04
    };

    // Inlined in 0x803E3C78, the name is descriptive.
    void SetAccessPoint(const AccessPoint& point) {
        mAccessPoint = point;
        mUnkD3C = 1;
    }

    // Inlined in 0x803D2194 and 0x803D83A8, the name is descriptive.
    void FreezeMagicPoints() {
        mUnkA8C = 0;
        for (int i = 0; i < 10; i++) {
            mMagicPoint[i]->FreezeTask();
            if (mMagicSpeed[i]->IsFreezeTask()) {
                mMagicSpeed[i]->SetTimer(0.0f);
            }
            mMagicSpeed[i]->FreezeTask();
            mMagicPointGiga[i]->FreezeTask();
        }
    }

    // Inlined in 0x803DF648, the name is descriptive: the entry of the character, else the first free one.
    PlayerInfo* FindFriend(const CharaTask* chara) {
        for (int i = 0; i < 6; i++) {
            if (mFriends[i].mChara == chara) {
                return &mFriends[i];
            }
        }
        for (int i = 0; i < 6; i++) {
            if (mFriends[i].mChara == 0) {
                return &mFriends[i];
            }
        }
        return 0;
    }

    static GameUI* Order() { return instance_; }  // 0x80151210, weak, name in LastWorld_tools.rso, assigned by elimination
    // Inlined in 0x803EAC3C, the names are descriptive.
    CharaTask* GetUnk2658() const { return mUnk2658; }
    void SetUnk2658(CharaTask* a) { mUnk2658 = a; }
    float GetUnk1100() const { return mUnk1100; }  // inlined in 0x803F53E0, name descriptive
    bool IsUnk2638() const { return mUnk2638 == 0; }    // 0x803D6DE4, weak
    bool IsUnkD8C() const { return mUnkD8C == 1; }      // 0x803D71A8, weak
    // Weak functions in the game, emitted in GameTask.cpp. The names are unknown.
    GameMessageWindow* fn_8036E428() const { return mUnk263C; }      // 0x8036E428
    GameTextMessageWindow* fn_8036EE04() const { return mUnk2640; }  // 0x8036EE04

    // Forgets the character if the access point belongs to it. Inlined at 0x805B9DE4, the name is descriptive.
    void RemoveChara(CharaTask* chara) {
        if (mAccessPoint.mChara == chara) {
            mAccessPoint.Clear();
            mUnkD3C = 0;
        }
    }

    static GameUI* SetTask(atn::Task* parent);  // 0x803CE910, creates the instance when needed

    explicit GameUI(atn::Task* parent);  // 0x803CE980
    virtual ~GameUI();                   // slot 0 0x803CF79C
    virtual bool Query();                // slot 1 0x803CF8F0
    virtual void LoopExecute();          // slot 2 0x803CF938
    virtual void Draw();                 // slot 3 0x803CFC74

    // Weak at 0x803CF740: removes the marks of the access points.
    void fn_803CF740() { mAccessPoints.clear(); }
    // Weak at 0x803CF74C: no access point.
    void fn_803CF74C() {
        mAccessPoint.Clear();
        mUnkD3C = 0;
    }
    void fn_803CFC78();       // 0x803CFC78, fills the debug folder
    void fn_803D022C();       // 0x803D022C, loads the layouts that are always there
    void fn_803D0B20();       // 0x803D0B20, loads the layouts of a battle
    void fn_803D11B4();       // 0x803D11B4, releases them
    int fn_803D1574();        // 0x803D1574, is something still loading
    void fn_803D164C();       // 0x803D164C, stops the layouts of fn_803D022C
    void fn_803D2194();       // 0x803D2194, the same for fn_803D0B20
    void fn_803D2A6C();  // 0x803D2A6C, updates the screen
    // Line between two characters on the tactics screen.
    void fn_803D7850(CharaTask* from, CharaTask* to, int index, int a);
    void fn_803D8344();       // 0x803D8344, removes the lines
    void fn_803D83A8();       // 0x803D83A8, updates the tactics screen
    void fn_803DAB4C(int visible, int a);  // 0x803DAB4C, updates its cursor
    void fn_803DBD44();       // 0x803DBD44, updates the names of the enemies
    void fn_803DCA84(CharaTask* chara, float* scale);                    // 0x803DCA84, draws the ring of an enemy
    void fn_803DCD34(CharaTask* chara, int index, int a, int isTarget);  // 0x803DCD34, writes the name of an enemy
    static void fn_803DD160(atn::D2A_Task* task, const CharaParam* param);      // 0x803DD160, icons of job and attribute
    static void fn_803DD90C(atn::D2A_Task* task, int job);                      // 0x803DD90C, icon of the job
    static void fn_803DDD54(atn::D2A_TaskInstance* task, int icon);             // 0x803DDD54, icon of a job or an attribute
    void fn_803DE648();                                                  // 0x803DE648, names of the areas of the skills
    void fn_803DE89C(SkillEffect* effect, int index);                    // 0x803DE89C, one of them
    void fn_803DEE24(const SkillEffect* effect, atn::Color* color, atn::Color* back);  // 0x803DEE24
    atn::Color fn_803DF138(const SkillEffect* effect);                   // 0x803DF138
    const wchar_t* fn_803DF2DC(const SkillEffect* effect);               // 0x803DF2DC, what it does with a character
    void fn_803DF5B4();                                                  // 0x803DF5B4, looks for the own side again
    void fn_803DF648(int a);                                             // 0x803DF648, finds the characters of the own side
    void fn_803E0D4C();                                                  // 0x803E0D4C, clears the status of the player
    void fn_803E0D84();                                                  // 0x803E0D84, stops the icons
    static void fn_803E0E10(CharaTask* chara, PlayerInfo* info, int index);  // 0x803E0E10, writes the status of a character
    void fn_803E2110(int type, CharaTask* chara);                        // 0x803E2110, plays an icon next to a character
    void fn_80151204(CharaTask* chara) { fn_803E2110(1, chara); }        // 0x80151204, weak in the game
    void fn_803E2410(CharaTask* chara);                                  // 0x803E2410, frames until a skill of an enemy
    void fn_803E2A30(int type, int time, atn::Vector3 position, int count, int a);  // 0x803E2A30, draws them
    // 0x803E3050: adds a mark for a target.
    void fn_803E3050(atn::Vector3 position, atn::Vector3 screenPosition, const atn::Vector2& scale, float distance);
    void fn_803E32EC();                                                  // 0x803E32EC, keeps the help of the last frame
    void ClearButtonHelp();                                              // 0x803E3384, name descriptive, takes over the button help and clears it
    // 0x803E3468: writes a button help.
    void fn_803E3468(atn::D2A_Task* task, atn::D2A_Task* arrow, Unk764* help, int a);
    void OpenMessage(const GameMessage* message, int a, float time);     // 0x803E3BE8, name descriptive, opens the window for texts
    void fn_803E3C78(const AccessPoint& point);                          // 0x803E3C78, adds a mark
    void fn_803E4100();                                                  // 0x803E4100, clears the help of a reaction
    void fn_803E41AC(CharaTask* chara);                                  // 0x803E41AC, starts the message of a new level
    bool fn_803E43A4() const;                                            // 0x803E43A4, are there new skills
    void fn_803E43B8(int a, int no);                                        // 0x803E43B8
    void fn_803E4434(int a, int);                                         // 0x803E4434
    void fn_803E4478();                                                  // 0x803E4478
    void fn_803E44C4(int a, int name, int time);                         // 0x803E44C4, name of the place
    void fn_803E4510();                                                  // 0x803E4510, hides it
    void fn_803E454C();                                                  // 0x803E454C, clears everything
    void fn_803E4950();                                                  // 0x803E4950, hides the message of an item
    void fn_803E4978(const wchar_t* text);                               // 0x803E4978, shows a message
    void fn_803E4A20(const db::SkillBase* item, const db::SkillBase* skill);      // 0x803E4A20, shows a message for them
    float fn_803E4A48() const;                                           // 0x803E4A48
    // 0x803E4A5C: the enemies sorted by their distance to the player.
    void fn_803E4A5C(atn::static_vector<CharaSortParam, 32>* list, bool (*filter)(CharaTask*));
    static bool fn_803E4DD4(CharaTask* chara);                           // 0x803E4DD4, is it weakened
    // 0x803E4E58 and 0x803E5200: mark for the hate of an enemy at a character.
    void fn_803E4E58(atn::D3AnimeInstance* anime, CharaTask* chara, atn::Vector3* offset, int a);
    void fn_803E5200(atn::D3AnimeInstance* anime, CharaTask* chara, const atn::Vector3* offset);
    void fn_803E58CC();                                                  // 0x803E58CC, starts ui_music
    void fn_803E58E4();                                                  // 0x803E58E4, starts arena_clear_xx
    bool fn_803E5940() const;                                            // 0x803E5940, is it still there
    void fn_803E598C(int type, int time, int skillId);                   // 0x803E598C, starts a message in the middle
    void fn_803E5C60(CharaTask* chara);                                  // 0x803E5C60, starts ui_magic_3
    void StartItemGet(int itemId, int num, int a);                       // 0x803E5E64, message for a found item
    void fn_803E627C(int town);                                          // 0x803E627C, loads the pictures of a town
    void fn_803E63D0();                                                  // 0x803E63D0, releases them
    int fn_803E644C();                                                   // 0x803E644C, are they still loading
    void fn_803E64F0();                                                  // 0x803E64F0, stops them
    void fn_803E656C();                                                  // 0x803E656C, opens them
    void fn_803E65F8();                                                  // 0x803E65F8, closes them
    void fn_803E668C();                                                  // 0x803E668C, updates them
    void fn_803E6850(const CharaTask* chara, int count, int max, int a);  // 0x803E6850, adds a counter
    void fn_803E6890(CharaTask* chara, const db::SkillBase* skill);      // 0x803E6890, adds the message of a skill
    void fn_803E6ADC(const atn::Vector3& a, const atn::Vector3& b);      // 0x803E6ADC, starts ui_aspect_event
    void fn_803E6BB4(CharaTask* chara);                                  // 0x803E6BB4, stores the target of the player
    void fn_803E6BF0(CharaTask* chara, int value);                       // 0x803E6BF0, adds the number of a healing
    bool fn_803E6C88(const CharaTask* chara) const;                      // 0x803E6C88, is there one

    // Index in mReplay, layouts of the view of the battlefield. The names follow the files.
    enum {
        REPLAY_OPEN,
        REPLAY_WAIT,
        REPLAY_SHAKE_OPEN,
        REPLAY_SHAKE_WAIT,
        REPLAY_ON,
        REPLAY_LOOP,
        REPLAY_LOOP_OPEN,
        REPLAY_REMAIN,
        REPLAY_REMAIN_LIST,  // and the next three
        REPLAY_MAX = 12
    };

    static GameUI* instance_;  // 0x8087F490

    float mUnk48;                                             // +0x0048
    float mUnk4C;                                             // +0x004C, strength of the effect for damage
    PlayerInfo mPlayer;                                       // +0x0050
    PlayerInfo mFriends[6];                                   // +0x00B0
    atn::static_vector<PlayerInfo*, 6> mUnk2F0;               // +0x02F0, sorted
    std::vector<OneshotParam> mOneshotParams;                 // +0x030C
    IconInfo mIconInfos[6];                                   // +0x0318
    atn::D2A_Task* mBossFrame;                                // +0x03D8
    atn::D2A_TaskInstance* mBossHp[4];                        // +0x03DC
    atn::D2A_Task* mHpHeal;                                   // +0x03EC
    atn::static_vector<EnemyHealPopup, 32> mEnemyHealPopups;  // +0x03F0
    atn::D2A_TaskInstance* mHp[8];                            // +0x0574
    atn::D2A_TaskInstance* mHpShine[8];                       // +0x0594
    int mUnk5B4;                                              // +0x05B4, not used
    atn::D2A_Task* mUnk5B8;                                   // +0x05B8, ui_hp
    atn::D3AnimeInstance* mHate[16][5];                       // +0x05BC
    atn::D2A_TaskInstance* mPointDown[6];                     // +0x06FC
    atn::D2A_Task* mLeverOpen[2];                             // +0x0714
    atn::D2A_Task* mLeverLoop[2];                             // +0x071C
    int mUnk724;                                              // +0x0724
    int mUnk728;                                              // +0x0728, set each frame while a gmk::Trap holds the player
    atn::D2A_Task* mEventButtonLoop;                          // +0x072C
    atn::D2A_Task* mEventButton;                              // +0x0730
    int mUnk734;                                              // +0x0734
    int mUnk738;                                              // +0x0738, set each frame by chr::ControlBreakOpen
    atn::D2A_Task* mButtonROpen;                              // +0x073C
    atn::D2A_Task* mButtonRClose;                             // +0x0740
    atn::D2A_Task* mButtonArrow;                              // +0x0744
    Unk764 mUnk748;                                           // +0x0748, mUnk764 of the last frame
    Unk764 mUnk764;                                           // +0x0764
    Unk764 mUnk780;                                           // +0x0780
    Unk764 mUnk79C;                                           // +0x079C
    atn::D2A_Task* mButtonLOpen;                              // +0x07B8
    atn::D2A_Task* mButtonLClose;                             // +0x07BC
    Unk764 mUnk7C0;                                           // +0x07C0
    Unk764 mUnk7DC;                                           // +0x07DC
    Unk764 mUnk7F8;                                           // +0x07F8, mUnk7C0 of the last frame
    atn::D2A_Task* mReactionOpen[2];                          // +0x0814
    atn::D2A_Task* mReactionLoop[2];                          // +0x081C
    atn::D2A_Task* mReactionShine[2];                         // +0x0824
    atn::D2A_Task* mReactionArrow[2];                         // +0x082C
    int mUnk834;                                              // +0x0834
    int mUnk838;                                              // +0x0838
    atn::D2A_Task* mSeekShineOpen;                            // +0x083C
    atn::D2A_Task* mSeekShine;                                // +0x0840
    atn::D2A_Task* mSlashShine;                               // +0x0844
    atn::D2A_Task* mPointSlash;                               // +0x0848
    atn::D2A_TaskInstance* mPointSlashes[4];                  // +0x084C
    atn::static_vector<EnemyTask*, 4> mUnk85C;                // +0x085C
    atn::D2A_Task* mLeverRotate;                              // +0x0870
    atn::D2A_Task* mUnk874;                                   // +0x0874, ui_point_slash
    atn::D2A_TaskInstance* mUnk878[4];                        // +0x0878, ui_point_slash
    atn::Vector3 mUnk888;                                     // +0x0888
    atn::Vector3 mUnk894;                                     // +0x0894
    atn::D2A_TaskInstance* mObjectLock[12];                   // +0x08A0
    atn::static_vector<TargetLockInfo, 12> mTargetLockInfos;  // +0x08D0
    atn::D2A_Task* mAspectEvent;                              // +0x0A84
    atn::D2A_Task* mObjectLockHit;                            // +0x0A88
    int mUnkA8C;                                              // +0x0A8C, used elements of the next three
    atn::D2A_TaskInstance* mMagicPoint[10];                   // +0x0A90
    atn::D2A_TaskInstanceLittle* mMagicSpeed[10];                           // +0x0AB8
    atn::D2A_TaskInstanceLittle* mMagicPointGiga[10];                       // +0x0AE0
    atn::D2A_Task* mReplay[REPLAY_MAX];                       // +0x0B08, one array: 0x8036AB18 and 0x803731E8 loop over parts of it
    AccessPointAnime mAccessPointAnimes[8];                   // +0x0B38
    atn::static_vector<AccessPoint, 8> mAccessPoints;         // +0x0C38, cleared before the event scripts add theirs (0x80398F98)
    int mUnkD3C;                                              // +0x0D3C, is mAccessPoint used
    AccessPoint mAccessPoint;                                 // +0x0D40
    atn::Vector3 mUnkD60;                                     // +0x0D60, its place on the screen
    int mUnkD6C;                                              // +0x0D6C
    atn::D2A_Task* mNewMapOpen;                               // +0x0D70
    atn::D2A_Task* mNewMapLoop;                               // +0x0D74
    int mNewFlashCount;                                       // +0x0D78, debug label "NewFlashCount"
    int mNewFlashCountMax;                                    // +0x0D7C, debug label "NewFlashCountMax"
    int mNewFlashInfinity;                                    // +0x0D80, debug label "NewFlashInfinity"
    int mUnkD84;                                              // +0x0D84
    int mUnkD88;                                              // +0x0D88
    int mUnkD8C;                                              // +0x0D8C, 2 while a battle can be left with a button (0x8036CC90)
    InfoParam mInfo;                                          // +0x0D90
    int mUnkDB0;                                              // +0x0DB0
    atn::D2A_Task* mInfoBar;                                  // +0x0DB4
    atn::D2A_Task* mItemPop;                                  // +0x0DB8
    atn::D2A_Task* mItemAtari;                                // +0x0DBC
    atn::D2A_Task* mMusic;                                    // +0x0DC0
    atn::D2A_Task* mArenaClear;                               // +0x0DC4
    int mUnkDC8;                                              // +0x0DC8, are the layouts of a battle there
    int mUnkDCC;                                              // +0x0DCC, frames
    float mUnkDD0;                                            // +0x0DD0, angle of the cursor
    atn::Texture mIconMark2;                                  // +0x0DD4
    atn::Texture mIconMark2Shine;                             // +0x0E04
    atn::Texture mIconMark;                                   // +0x0E34
    atn::Texture mIconMarkShine;                              // +0x0E64
    float mUnkE94[32];                                        // +0x0E94, scale of the rings
    atn::D2A_TaskInstanceFBig* mOverlookInfo[32];                        // +0x0F14
    CharaTask* mUnkF94[32];                                   // +0x0F94
    int mUnk1014[32];                                         // +0x1014, order of the next frame
    float mUnk1094[8];                                        // +0x1094
    atn::D2A_TaskInstance* mOverlookSkill[8];                 // +0x10B4
    SkillEffect* mUnk10D4[8];                                 // +0x10D4
    atn::D2A_Task* mCursor;                                   // +0x10F4
    atn::D2A_Task* mRotateRing;                               // +0x10F8
    int mUnk10FC;                                             // +0x10FC
    float mUnk1100;                                           // +0x1100
    atn::D2A_Task* mResultLvUp;                               // +0x1104
    atn::D2A_Task* mResultNewSkill;                           // +0x1108
    CharaTask* mUnk110C;                                      // +0x110C
    atn::D2A_Task* mResultParamOpen;                          // +0x1110
    atn::D2A_Task* mResultParamLoop;                          // +0x1114
    int mUnk1118;                                             // +0x1118
    int mUnk111C;                                             // +0x111C
    int mUnk1120;                                             // +0x1120
    int mUnk1124;                                             // +0x1124
    int mUnk1128;                                             // +0x1128
    int mUnk112C;                                             // +0x112C
    atn::static_vector<const db::SkillGrowth*, 3> mUnk1130;       // +0x1130, new skills
    atn::D2A_Task* mWeakpointOpen;                            // +0x1140
    atn::D2A_Task* mWeakpointLoop;                            // +0x1144
    atn::D2A_Task* mWeakpointText;                            // +0x1148
    CharaTask* mUnk114C;                                      // +0x114C
    int mUnk1150;                                             // +0x1150
    int mUnk1154;                                             // +0x1154
    atn::EffFile mUnk1158;                                    // +0x1158, ef_ui006e
    atn::EffFile mUnk1164;                                    // +0x1164, ef_ui006d
    SkillEffect* mUnk1170;                                     // +0x1170
    TacViewEffParent mUnk1174[8];                             // +0x1174
    atn::EffFile mUnk1554[4];                                 // +0x1554, ef_ui014e to ef_ui017e
    atn::EffFile mUnk1584[4];                                 // +0x1584, ef_ui014d to ef_ui017d
    CharaTask* mUnk15B4;                                      // +0x15B4
    int mUnk15B8;                                             // +0x15B8
    TacViewEffParent mUnk15BC[32];                            // +0x15BC
    int mUnk253C;                                             // +0x253C
    int mUnk2540;                                             // +0x2540
    atn::D2A_Task* mUnk2544;                                  // +0x2544, ui_event_icon_new_map_opcl
    atn::D2A_Task* mUnk2548;                                  // +0x2548, ui_event_icon_new_map_loop
    atn::D2A_Task* mMagic3;                                   // +0x254C
    atn::D2A_Task* mUnk2550[3];                               // +0x2550, ui_in_coming_enemy, ui_strong_enemy, ui_tension_max
    int mUnk255C;                                             // +0x255C, index in mUnk2550
    float mUnk2560;                                           // +0x2560, frames
    atn::D2A_Task* mCircleBreak;                              // +0x2564
    atn::static_vector<DiffuseParam, 8> mDiffuseParams;       // +0x2568
    atn::static_vector<BarrierParam, 4> mBarrierParams;       // +0x25CC
    atn::D2A_TaskInstanceLittle* mShield[4];                                // +0x2610
    CharaTask* mUnk2620;                                      // +0x2620, target of the player
    CharaTask* mUnk2624;                                      // +0x2624, the target before it
    atn::D2A_Task* mLockOn;                                   // +0x2628
    atn::D2A_Task* mTownOpen;                                 // +0x262C, ui_shop_town%02d_op
    atn::D2A_Task* mTownOpen2;                                // +0x2630, the same
    atn::D2A_Task* mTownLoop;                                 // +0x2634, ui_shop_town%02d_loop
    int mUnk2638;                                             // +0x2638 (0x803A7D94)
    GameMessageWindow* mUnk263C;      // +0x263C, messages and answers of the event scripts
    GameTextMessageWindow* mUnk2640;  // +0x2640, texts of the event scripts; if set, event texts also go to 0x803E3BE8
    int mUnk2644;                                             // +0x2644
    int mUnk2648;                                             // +0x2648
    int mUnk264C;                                             // +0x264C
    int mUnk2650;                                             // +0x2650
    atn::D2A_Task* mMapName;                                  // +0x2654
    CharaTask* mUnk2658;                                      // +0x2658, speaker of the text of GameVoice::fn_803EAA7C
    int mUnk265C;                                             // +0x265C
    unsigned int mUnk2660;                                    // +0x2660, sounds to play, one bit for each
    atn::MindowsScopePtr mMindowsFolder;                      // +0x2664
    // The next names are the labels of the debug folder.
    float mAccessIconSizeMin;                                 // +0x2668
    float mAccessIconSizeMax;                                 // +0x266C
    float mAccessIconDistMin;                                 // +0x2670
    float mAccessIconDistMax;                                 // +0x2674
    atn::Color mCommandF;                                     // +0x2678
    atn::Color mCommandB;                                     // +0x2688
    atn::Color mWindF;                                        // +0x2698
    atn::Color mWindB;                                        // +0x26A8
    atn::Color mEnHealF;                                      // +0x26B8
    atn::Color mEnHealB;                                      // +0x26C8
    atn::Color mFrHealB;                                      // +0x26D8
    atn::Color mFrFlameB;                                     // +0x26E8
    atn::Color mFrFreezeB;                                    // +0x26F8
    atn::Color mFrForestB;                                    // +0x2708
    atn::Color mFrHolyB;                                      // +0x2718
    atn::Color mUnk2728;                                      // +0x2728, colours of fn_803E2A30
    atn::Color mUnk2738;                                      // +0x2738
    atn::Color mUnk2748;                                      // +0x2748
    atn::Color mUnk2758;                                      // +0x2758
    atn::Color mUnk2768;                                      // +0x2768
    atn::Color mUnk2778;                                      // +0x2778
    atn::static_vector<CharaSortParam, 32> mCharaSortParams;  // +0x2788
    atn::Color mOnCursor;                                     // +0x288C, debug label "OnCursor"
    atn::Color mOnCursorShadow;                               // +0x289C, debug label "OnCursorShadow"
};

#endif  // GAMEUI_H
