#pragma once
#ifndef POPUPTASK_H
#define POPUPTASK_H

#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/static_string.h"
#include "atn/static_vector.h"

class CharaTask;

namespace atn {
class D2A_Task;
class Matrix3x4;
}  // namespace atn

class PopupTask;

extern PopupTask* lbl_8087F8A8;

// sizeof 0x17D8. Creator 0x8054A6EC, constructor 0x8054A754, destructor 0x8054A924, vtable 0x80794A84.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class PopupTask : public atn::Task {
public:
    static PopupTask* GetInstance() { return lbl_8087F8A8; }  // 0x8036635C, weak
    static PopupTask* SetTask(atn::Task* parent);  // 0x8054A6EC, creates and returns the instance

    // A layout that several texts share. sizeof 0xC. The name is descriptive.
    struct Layout {
        int mUnk00;            // +0x00, never used in this file
        atn::D2A_Task* mTask;  // +0x04, 0x8054A7C8
        int mUnk08;            // +0x08, never used in this file
    };

    // sizeof 0xB4, constructor 0x8054A858, destructor 0x8054A8E4.
    struct Unk50 {
        Unk50()
            : mUnk00(0), mUnk04(0.0f), mUnk08(0.0f), mUnk0C(0), mUnk10(0), mUnk14(0), mUnk18(0), mUnk1C(1),
              mUnk60(0.0f, 0.0f, 0.0f), mUnk6C(0.0f, 0.0f, 0.0f), mUnk78(0), mUnk7C(-1), mUnk80(-1), mUnk84(0),
              mUnk88(0), mUnk8C(0), mUnk90(0), mUnk94(0), mUnk98(0), mUnk9C(0), mUnkA0(0), mUnkA4(0), mUnkA8(0),
              mUnkAC(0), mUnkB0(0) {}

        int mUnk00;           // +0x00, 0x8054B0F4
        float mUnk04;         // +0x04, 0x8054B1E0
        float mUnk08;         // +0x08, 0x8054B1E8
        int mUnk0C;           // +0x0C, 0x8054B1F0
        int mUnk10;           // +0x10, 0x8054B1F8
        unsigned int mUnk14;  // +0x14, 0x8054B200: flags, see fn_8054D798
        int mUnk18;           // +0x18, 0x8054B208
        int mUnk1C;           // +0x1C, 0x8054B210
        atn::static_string<32, wchar_t> mUnk20;  // +0x20, text
        atn::Vector3 mUnk60;  // +0x60, 0x8054B23C
        atn::Vector3 mUnk6C;  // +0x6C, 0x8054B250
        int mUnk78;           // +0x78, 0x8054B260: a number (8, 0x8054BDA8) or the color of the text (5, 0x8054BD10)
        int mUnk7C;           // +0x7C, 0x8054B268
        int mUnk80;           // +0x80, 0x8054B270: selects the color of mUnkA8 (0x8054C830)
        int mUnk84;           // +0x84, 0x8054B278: number of hits of the combo (0x8054C5EC)
        const CharaTask* mUnk88;  // +0x88, 0x8054B280: who hits (0x8054D9A0)
        const CharaTask* mUnk8C;  // +0x8C, 0x8054B288: who is hit
        // Layouts that belong to the text, null without them.
        Layout* mUnk90;       // +0x90, 0x8054B128: critical
        Layout* mUnk94;       // +0x94, 0x8054B118: combo
        Layout* mUnk98;       // +0x98, 0x8054B138: weapon skill or steal
        Layout* mUnk9C;       // +0x9C, 0x8054B148: damage
        Layout* mUnkA0;       // +0xA0, 0x8054B158: experience
        Layout* mUnkA4;       // +0xA4, 0x8054B168: boost or power
        Layout* mUnkA8;       // +0xA8, 0x8054B178: element
        Layout* mUnkAC;       // +0xAC, 0x8054B188: headshot
        const atn::Matrix3x4* mUnkB0;  // +0xB0, 0x8054B2D0, node that the text follows
    };

    explicit PopupTask(atn::Task* parent);
    virtual ~PopupTask();        // slot 0, 0x8054A924
    virtual bool Query();        // slot 1, 0x8054B048
    virtual void LoopExecute();  // slot 2, 0x8054B0A0
    virtual void Draw();         // slot 3, 0x8054B328

    void fn_8054A9AC();  // 0x8054A9AC, loads the layouts
    void fn_8054AF0C();  // 0x8054AF0C, deletes them
    // Adds a text of a type. flags select the layouts, combo is the number of hits, element 0 to 6 or -1.
    void fn_8054D798(int type, const wchar_t* text, const atn::Vector3& position, int value, unsigned int flags,
                     int combo, bool arg6, const CharaTask* attacker, const CharaTask* target, int arg9, int element,
                     int arg11);
    void fn_8054E100(Unk50& param);  // 0x8054E100, adds a text
    void fn_8054E520();              // 0x8054E520, removes all texts
    Layout* fn_8054E52C(const CharaTask* target, int combo);  // 0x8054E52C, takes the layout of the combo from the texts of a target

private:
    // Inlined in 0x8054D798, the names are descriptive. Null if the layout is not loaded.
    static Layout* GetLayout(Layout& layout) {
        if (layout.mTask == 0) {
            return 0;
        }
        return &layout;
    }
    Layout* GetSkillLayout(int no, const CharaTask* attacker, const CharaTask* target);
    Layout* GetCriticalLayout(const CharaTask* attacker, const CharaTask* target);
    Layout* GetBoostLayout();

    int mUnk48;                            // +0x48, 0x8054A790, 1 when the layouts are loaded
    atn::static_vector<Unk50, 32> mUnk4C;  // +0x4C, count and elements of 0xB4 bytes
    Layout mCombo;                         // +0x16D0, ui_combo
    Layout mCritical;                      // +0x16DC, ui_critical
    Layout mSkill[3];                      // +0x16E8, ui_weapon_skill, ui_headshot, ui_steal
    Layout mDamage[11];                    // +0x170C, ui_damage and the other kinds
    Layout mExp[3];                        // +0x1790, ui_exp, ui_exp_summon, ui_exp_bonus
    Layout mBoost;                         // +0x17B4, ui_boost
    Layout mPowered;                       // +0x17C0, ui_point_powered
    Layout mElement;                       // +0x17CC, ui_element_hit
};

#endif  // POPUPTASK_H
