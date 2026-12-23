#pragma once
#ifndef TACVIEW_H
#define TACVIEW_H

#include "atn/SoundHandle.h"
#include "atn/Task.h"
#include "atn/Vector3.h"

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

// sizeof 0x16C8. Creator 0x805A70F4, constructor 0x805A715C, destructor 0x805A7650, vtable 0x807976EC.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class TacView : public atn::Task {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk54;

    // Target that is not a character, partial.
    struct Unk50 {
        unsigned char mUnk00[0x10];  // +0x00, unknown
        atn::Vector3 mPosition;      // +0x10, 0x80391728
    };

    // Selected target, copied as a whole at 0x80390C74, sizeof 0xC. The type name is unknown.
    struct Unk48 {
        int mUnk00;               // +0x00, 0x805A71A4, 0 = character, 1 = mUnk08
        BattleCharaTask* mUnk04;  // +0x04, 0x805A71A8
        Unk50* mUnk08;            // +0x08, 0x805A71AC
    };

    // Task that mUnk15AC points to, partial.
    struct Unk15AC {
        // Inlined in 0x80390A88, the name is descriptive.
        int IsUnk48() const { return mUnk48 == 0; }

        unsigned char mUnk00[0x48];  // +0x00, unknown
        int mUnk48;                  // +0x48, 0x80391338
    };

    // sizeof 0x98, constructor 0x805A7580, destructor 0x805A75C4.
    struct UnkF0 {
        unsigned char mUnk00[0x98];  // +0x00, unknown
    };

    // sizeof 0x2C.
    struct UnkA8C {
        int mUnk00;                  // +0x00, 0x805A720C
        int mUnk04;                  // +0x04, 0x805A721C
        int mUnk08;                  // +0x08, 0x805A7220
        unsigned char mUnk0C[0x20];  // +0x0C, unknown
    };

    // sizeof 0xC.
    struct Unk1600 {
        int mUnk00;           // +0x00, 0x805A7308
        int mUnk04;           // +0x04, 0x805A72AC
        unsigned int mUnk08;  // +0x08, 0x805A72B0, bit flags
    };

    // sizeof 0x24, written as a whole at 0x801A3A10. Names unknown.
    struct Unk15D8 {
        Unk15D8() : mUnk04(0.0f, 0.0f, 0.0f), mUnk10(-1.0f), mUnk15(false), mUnk18(2), mUnk1C(0), mUnk20(0) {}

        int mUnk00;           // +0x00, 0x805A727C
        atn::Vector3 mUnk04;  // +0x04, position (0x805A9C1C)
        float mUnk10;         // +0x10, 0x805A728C
        bool mUnk14;          // +0x14, 0x805A7290
        bool mUnk15;          // +0x15, 0x805A7294
        int mUnk18;           // +0x18, 0x805A7298
        int mUnk1C;           // +0x1C, 0x805A729C
        int mUnk20;           // +0x20, 0x805A72A0
    };

    explicit TacView(atn::Task* parent);
    virtual ~TacView();          // slot 0, 0x805A7650
    virtual bool Query();        // slot 1, 0x805A76E4
    virtual void LoopExecute();  // slot 2, 0x805A7820
    virtual void Draw();         // slot 3, 0x805A96D4

    // Is there an entry of mUnk1600 with this character and skill (0 is any); state 0 looks for new ones only.
    bool fn_805ADCC4(const CharaTask* chara, const db::Skill* skill, int state) const;
    int fn_805AA828() const;                      // 0x805AA828: always 0
    void fn_805AE038(SkillEffect* effect);        // 0x805AE038: marks the area under the cursor, 0 for none
    const db::Skill* fn_805ADD40(const CharaTask* chara) const;  // skill of the entry of this character
    void fn_805ADD84(CharaTask* chara, const db::Skill* skill);

    void fn_805AA830(const atn::Vector3& position);  // 0x805AA830
    // Moves the position with the camera of the bird view (0x80390A88).
    void fn_805AA950(const atn::Vector3& position, const atn::Vector3& move, int arg3, int arg4);  // 0x805AA950

    static TacView* GetInstance();                          // 0x803D7184, weak; the name is descriptive
    int GetUnkA70() const { return mUnkA70; }               // 0x803D718C, weak
    const Unk15D8& GetUnk15D8() const { return mUnk15D8; }  // 0x803D7194, weak

    // Inlined in 0x80390A88, the name is descriptive.
    int IsUnk15A8() const { return mUnk15D8.mUnk00 == 1 && mUnk15A8 > 0; }

    Unk48 mUnk48;                                   // +0x48
    Unk54* mUnk54;                                  // +0x54, 0x805A96FC
    int mUnk58;                                     // +0x58, 0x805A971C
    int mUnk5C;                                     // +0x5C, 0x805ABF18
    int mUnk60;                                     // +0x60, 0x805A9768
    int mUnk64;                                     // +0x64, 0x805A9770
    int mUnk68;                                     // +0x68, 0x805A977C
    int mUnk6C;                                     // +0x6C, 0x805A71B0
    int mUnk70;                                     // +0x70, 0x805A97B4
    int mUnk74;                                     // +0x74, 0x805A97BC
    int mUnk78;                                     // +0x78, 0x805A97C4
    atn::Vector3 mUnk7C;                            // +0x7C, 0x805A80F0
    atn::Vector3 mUnk88;                            // +0x88, 0x805A8100
    int mUnk94;                                     // +0x94, 0x805A97EC
    int mUnk98;                                     // +0x98, 0x805A97F4
    int mUnk9C;                                     // +0x9C, 0x805A97FC
    int mUnkA0;                                     // +0xA0, 0x805A96F0
    unsigned char mUnkA4[4];                        // +0xA4, loop to 4 at 0x805AC72C
    const db::Skill* mUnkA8[4];                     // +0xA8, loop to 4 at 0x805AC6BC
    int mUnkB8[4];                                  // +0xB8, loop to 4 at 0x805AC66C
    int mUnkC8[4];                                  // +0xC8, loop to 4 at 0x805AC690
    int mUnkD8[4];                                  // +0xD8, loop to 4 at 0x805AD040
    int mUnkE8;                                     // +0xE8, 0x805A9814
    int mUnkEC;                                     // +0xEC, 0x805A71C8
    UnkF0 mUnkF0[16];                               // +0xF0, array built at 0x805A71E0, 0x98-byte elements
    int mUnkA70;                                    // +0xA70, 0x805A71E8
    int mUnkA74;                                    // +0xA74, 0x805A71F4
    int mUnkA78;                                    // +0xA78, 0x805A71F8
    int mUnkA7C;                                    // +0xA7C, 0x805A71FC
    int mUnkA80;                                    // +0xA80, 0x805A7200
    int mUnkA84;                                    // +0xA84, 0x805A7204
    int mUnkA88;                                    // +0xA88, 0x805A7208
    UnkA8C mUnkA8C[64];                             // +0xA8C, elements of 0x2C bytes
    int mUnk158C;                                   // +0x158C, 0x805A7238
    int mUnk1590;                                   // +0x1590, 0x805A7244
    int mUnk1594;                                   // +0x1594, 0x805A724C
    int mUnk1598;                                   // +0x1598, 0x805A7250
    atn::Vector3 mUnk159C;                          // +0x159C, 0x805A7A48
    int mUnk15A8;                                   // +0x15A8, 0x805A7254
    Unk15AC* mUnk15AC;                              // +0x15AC, 0x805A7258
    atn::D2A_Task* mUnk15B0;                        // +0x15B0, /data/d2anime/ui_command_select.d2a
    atn::D2A_Task* mUnk15B4;                        // +0x15B4, /data/d2anime/ui_command_face.d2a
    atn::D2A_Task* mUnk15B8;                        // +0x15B8, /data/d2anime/ui_command_hp_flash.d2a
    atn::D2A_TaskInstanceBase<32, 8>* mUnk15BC[4];  // +0x15BC, /data/d2anime/ui_select_4_u.d2a
    int mUnk15CC;                                   // +0x15CC, 0x805A79B0
    int mUnk15D0;                                   // +0x15D0, 0x805A79B8
    bool mUnk15D4;                                  // +0x15D4, 0x805A7278
    Unk15D8 mUnk15D8;                               // +0x15D8
    int mUnk15FC;                                   // +0x15FC, 0x805A72A4
    Unk1600 mUnk1600[16];                           // +0x1600, elements of 0xC bytes
    atn::SoundHandle mUnk16C0;                      // +0x16C0, constructed at 0x805A73A8
    unsigned char mUnk16C4[0x4];                    // +0x16C4, unknown
};

extern TacView* lbl_8087F9F8;  // the running task, null outside of battles

inline TacView* TacView::GetInstance() { return lbl_8087F9F8; }

#endif  // TACVIEW_H
