#pragma once
#ifndef TACVIEW_H
#define TACVIEW_H

#include <string.h>

#include "AIManager.h"
#include "BattleCharaTask.h"
#include "Config.h"
#include "atn/SoundHandle.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"

class BattleCharaTask;
class CharaTask;
struct SkillEffect;

namespace db {
struct Skill;
}  // namespace db

namespace atn {
class D2A_Task;
template <int VAR_MAX, int TEXT_MAX>
class D2A_TaskInstanceBase;
}  // namespace atn

// View of the battlefield from above, in which the player gives commands. sizeof 0x16C8, vtable 0x807976EC.
// Names of members with "Unk" are unknown; an address names one access.
class TacView : public atn::Task {
public:
    // Selected target, sizeof 0xC. The type name is unknown.
    struct Unk48 {
        Unk48() : mUnk00(2), mUnk04(0), mUnk08(0) {}

        void Clear() {  // inlined at every use, descriptive
            mUnk00 = 2;
            mUnk04 = 0;
            mUnk08 = 0;
        }
        // Both are weak in the game, emitted behind their first user 0x805AA950.
        void fn_805AB1B4(BattleCharaTask* chara) {  // targets a character
            mUnk00 = 0;
            mUnk04 = chara;
        }
        int GetType() const { return mUnk00; }  // inlined in 0x805AC75C, descriptive
        bool fn_805AB1C4() const { return mUnk00 != 2; }                  // is there a target
        SkillEffect* GetUnk08() const { return mUnk08; }  // inlined in 0x805AA950, descriptive
        atn::Vector3 fn_805AE13C() const;          // its position
        // Inlined in 0x805AA950.
        bool operator==(const Unk48& other) const {
            if (mUnk00 == 0 && other.mUnk00 == 0) {
                return mUnk04 == other.mUnk04;
            }
            if (mUnk00 == 1 && other.mUnk00 == 1) {
                return true;
            }
            return false;
        }

        int mUnk00;               // +0x00, 0 = character, 1 = area of a skill, 2 = none
        BattleCharaTask* mUnk04;  // +0x04
        SkillEffect* mUnk08;      // +0x08
    };

    // Command for a character, sizeof 0x98. The arrays have one element for each of the four directions.
    struct UnkF0 {
        UnkF0() { fn_805AE18C(); }  // 0x805A7580

        void fn_805AE18C();  // sets the initial values

        // Skill of the selected direction. Inlined in 0x805A7820, descriptive.
        const db::Skill* GetSkill() const { return mUnk4C >= 0 ? mUnk54[mUnk4C] : 0; }

        BattleCharaTask* mUnk00;     // +0x00, character that acts
        CharaTask* mUnk04;           // +0x04, target
        int mUnk08;                  // +0x08, direction of the current command of the character (0x805AA394)
        CharaTask* mUnk0C;           // +0x0C, CharaTask::mUnkF7C before the command
        const db::Skill* mUnk10;     // +0x10, CharaTask::mSkill before the command
        int mUnk14;                  // +0x14, number of the motion before the command
        AiTarget mUnk18;             // +0x18, target of the AI before the command
        int mUnk4C;                  // +0x4C, selected direction, -1 without one
        bool mUnk50[4];              // +0x50, can it be selected
        const db::Skill* mUnk54[4];  // +0x54
        int mUnk64[4];               // +0x64, kind of the command: a number of 0x80219344 or, from 6 on, a common one
        int mUnk74[4];               // +0x74, index in CharaStatus::mUnk2CC
        int mUnk84[4];               // +0x84, number of the icon
        int mUnk94;                  // +0x94
    };

    // Target that can be selected and the next one in each of the eight directions, sizeof 0x2C.
    struct UnkA8C : public Unk48 {
        UnkA8C() { memset(this, 0, sizeof(*this)); }  // 0x805A7604

        UnkA8C* mNext[8];  // +0x0C
    };

    // Layouts, sizeof 0x24.
    struct Unk15B0 {
        Unk15B0() { memset(this, 0, sizeof(*this)); }

        void SetSelected(atn::D2A_TaskInstanceBase<32, 8>* arrow) {  // inlined, descriptive
            mSelected = arrow;
            mTimer = 0;
        }

        atn::D2A_Task* mSelect;                         // +0x00, /data/d2anime/ui_command_select.d2a
        atn::D2A_Task* mFace;                           // +0x04, /data/d2anime/ui_command_face.d2a
        atn::D2A_Task* mHpFlash;                        // +0x08, /data/d2anime/ui_command_hp_flash.d2a
        atn::D2A_TaskInstanceBase<32, 8>* mArrows[4];   // +0x0C, /data/d2anime/ui_select_4_u.d2a, _l, _r and _d
        atn::D2A_TaskInstanceBase<32, 8>* mSelected;    // +0x1C, one of mArrows
        int mTimer;                                     // +0x20, 0 to 15
    };

    // Command that is carried out, sizeof 0xC.
    struct Unk1600 {
        Unk1600() : mChara(0), mSkill(0), mFlags(0) {}
        Unk1600(const CharaTask* chara, const db::Skill* skill, unsigned int flags)
            : mChara(chara), mSkill(skill), mFlags(flags) {}

        const CharaTask* mChara;   // +0x00
        const db::Skill* mSkill;   // +0x04
        unsigned int mFlags;       // +0x08, 1 = new, 2 = started, 4 = to be removed
    };

    // Area that is selected, sizeof 0x24, written as a whole at 0x801A3A10. Names unknown.
    struct Unk15D8 {
        Unk15D8()
            : mUnk00(0), mUnk04(0.0f, 0.0f, 0.0f), mUnk10(-1.0f), mUnk14(false), mUnk15(false) {}

        // Inlined in 0x805AE038, which keeps the copy on the stack. Descriptive.
        Unk48 GetUnk18() const { return mUnk18; }

        void Clear() {  // inlined in 0x805AA738, descriptive
            mUnk00 = 0;
            mUnk04.x = 0.0f;
            mUnk04.y = 0.0f;
            mUnk04.z = 0.0f;
            mUnk10 = -1.0f;
            mUnk14 = false;
            mUnk15 = false;
            mUnk18.Clear();
        }

        int mUnk00;           // +0x00, 1 = an area is selected, 2 = an enemy (0x805A9EA0)
        atn::Vector3 mUnk04;  // +0x04, position (0x805A9C1C)
        float mUnk10;         // +0x10, radius
        bool mUnk14;          // +0x14, 0x805A7290
        bool mUnk15;          // +0x15, 0x805A7294
        Unk48 mUnk18;         // +0x18, area below the pointer (0x805AE038)
    };

    static TacView* SetTask(atn::Task* parent);  // 0x805A70F4, the name follows ChaseManager

    explicit TacView(atn::Task* parent);
    virtual ~TacView();          // slot 0, 0x805A7650
    virtual bool Query();        // slot 1, 0x805A76E4
    virtual void LoopExecute();  // slot 2, 0x805A7820
    virtual void Draw();         // slot 3, 0x805A96D4

    void fn_805A96D8(BattleCharaTask* chara, int direction);  // gives the command of a direction
    void fn_805AA018(CharaTask* chara, int kind);       // starts the motion for a kind of command
    int fn_805AA394(const BattleCharaTask* chara) const;      // direction of the current motion
    void fn_805AA4CC(SkillEffect* effect);                    // callback of a skill effect, bound at 0x80779AD8
    void fn_805AA4E8();                                       // opens the view
    void fn_805AA738();                                       // closes the view
    int fn_805AA828();                                        // always 0
    void fn_805AA830(atn::Vector3& position);                 // moves the position to mUnk159C
    // Selects the target in the direction of move.
    void fn_805AA950(const atn::Vector3& position, const atn::Vector3& move, int isLimited, int isForced);
    void fn_805AB82C(int mode);  // lists the targets of a mode
    void fn_805ABE78();          // finds the four commands of the selected character
    void fn_805AC75C();          // updates the layouts

    void fn_805ADC04();
    void fn_805ADC14();
    void fn_805ADC24(const CharaTask* chara, const db::Skill* skill);  // adds an element to mUnk15FC
    // Is there an entry of mUnk15FC with this character and skill (0 is any); state 0 looks for new ones only.
    bool fn_805ADCC4(const CharaTask* chara, const db::Skill* skill, int state) const;
    const db::Skill* fn_805ADD40(const CharaTask* chara) const;  // skill of the entry of this character
    void fn_805ADD84(CharaTask* chara, const db::Skill* skill);  // the character has started the skill
    // Both remove the entries of a character, 0 is any.
    void fn_805ADDD8(const CharaTask* chara);
    void fn_805ADF54(const CharaTask* chara);
    void fn_805AE038(SkillEffect* effect);  // stores the area below the pointer

    static TacView* GetInstance();                          // 0x803D7184, weak; the name is descriptive
    const Unk48& GetUnk48() const { return mUnk48; }
    bool IsUnk1598() const { return mUnk1598 != 0 || mUnk15D8.mUnk14; }  // inlined in 0x803DAB4C, descriptive
    int GetUnkA70() const { return mUnkA70; }               // 0x803D718C, weak
    const Unk15D8& GetUnk15D8() const { return mUnk15D8; }  // 0x803D7194, weak

    // Both are inlined in 0x80390A88, the names are descriptive.
    BattleCharaTask* GetUnk15AC() const { return mUnk15AC; }
    int IsUnk15A8() const { return mUnk15D8.mUnk00 == 1 && mUnk15A8 > 0; }

private:
    // The next functions are inlined at every use, their names are descriptive.
    void SetMode(int mode) {
        if (mMode != mode) {
            fn_805AB82C(mode);
        }
        mMode = mode;
        mUnk16C0.Stop(15, 0);
    }
    void SelectTarget(int index) {
        if (index >= 0 && index < (int)mTargets.size()) {
            mUnk48 = mTargets[index];
        } else {
            mUnk48.Clear();
        }
    }
    void SelectTarget(const CharaTask* chara) {
        mUnk48.Clear();
        for (unsigned int i = 0; i < mTargets.size(); i++) {
            const UnkA8C& target = mTargets[i];
            if (target.mUnk00 == 0 && target.mUnk04 == chara) {
                mUnk48 = target;
                break;
            }
        }
    }
    void NextCommand() {
        mUnk158C++;
        SetMode(0);
        if (mUnk158C < (int)mTargets.size()) {
            SelectTarget(mUnk158C);
        } else {
            SetMode(5);
        }
        mUnk15B0.SetSelected(0);
    }
    // Inlined in 0x805A7820, descriptive.
    int GetUnkA7C() const { return mUnkA7C; }
    // Conditions that end the selection of an area with the different settings of the controller.
    bool IsAreaReleased() const { return !mUnk15D8.mUnk14 && !Config::instance_->mUnk48C.fn_801240B4(9); }
    bool IsAreaPressed() const { return mUnk15D8.mUnk14 && Config::instance_->mUnk48C.fn_801231D0(0); }
    bool IsAreaMoved() const { return mUnk1598 != 0 || mUnk15D8.mUnk14; }
    void CancelCommand(BattleCharaTask* chara);

public:
    Unk48 mUnk48;                              // +0x48
    UnkF0 mUnk54;                              // +0x54, current command
    atn::static_vector<UnkF0, 16> mCommands;   // +0xEC
    int mUnkA70;                               // +0xA70, is the view open
    int mUnkA74;                               // +0xA74, wait until the directions are released
    int mMode;                                 // +0xA78, 0 command, 1 target, 4 area, 5 confirmation, 6 none
    int mUnkA7C;                               // +0xA7C, frames until the view is closed
    int mUnkA80;                               // +0xA80, frames until the next target can be selected
    int mUnkA84;                               // +0xA84, frames until the next step
    atn::static_vector<UnkA8C, 64> mTargets;   // +0xA88
    int mUnk158C;                              // +0x158C, index of the character in mTargets
    int mUnk1590;                              // +0x1590, 0 or 1, changed by a button
    int mUnk1594;                              // +0x1594, 0x805A724C
    int mUnk1598;                              // +0x1598, 0x805A7250
    atn::Vector3 mUnk159C;                     // +0x159C, 0x805A7A48
    int mUnk15A8;                              // +0x15A8, 0x805A7254
    BattleCharaTask* mUnk15AC;                 // +0x15AC, 0x805A7258
    Unk15B0 mUnk15B0;                          // +0x15B0
    bool mUnk15D4;                             // +0x15D4, 0x805A7278
    Unk15D8 mUnk15D8;                          // +0x15D8
    atn::static_vector<Unk1600, 16> mUnk15FC;  // +0x15FC
    atn::SoundHandle mUnk16C0;                 // +0x16C0, constructed at 0x805A73A8
};

extern TacView* lbl_8087F9F8;  // the running task, null outside of battles

inline TacView* TacView::GetInstance() { return lbl_8087F9F8; }

#endif  // TACVIEW_H
