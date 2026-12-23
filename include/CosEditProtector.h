#pragma once
#ifndef COSEDITPROTECTOR_H
#define COSEDITPROTECTOR_H

#include "CosEditBase.h"
#include "Inventory.h"
#include "atn/static_vector.h"
#include "std/vector.h"

struct ParamCommon;

namespace atn {
class D2A_Task;
template <int VAR_MAX, int TEXT_MAX>
class D2A_TaskInstanceBase;
class D3Anime;
class D3AnimeInstance;
}  // namespace atn

// sizeof 0x1CA8. Creator 0x801CFD68, constructor 0x801CFDCC, destructor 0x801D09C0, vtable 0x807827A8.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class CosEditProtector : public CosEditBase {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk1C10;
    struct Unk1C34;
    struct Unk1C58;
    struct Unk1C78 {
        int mUnk00;  // no use found, size unknown
    };
    struct Unk1C84 {
        int mUnk00;  // no use found, size unknown
    };
    struct Unk1C90 {
        int mUnk00;  // no use found, size unknown
    };
    struct Unk1C9C {
        int mUnk00;  // no use found, size unknown
    };

    // sizeof 0x08.
    struct Unk1380 {
        int mUnk00;  // +0x00
        int mUnk04;  // +0x04
    };

    // One item of a list, sizeof 0x18 (0x801E6EF0, 0x801E6FC8, 0x801E07A4).
    struct UnkB4C {
        const ParamCommon* mUnk00;  // +0x00, an ArmsParam in mUnkB4C (0x801E0830), an EquipParam in mUnkB34 (0x801DD26C)
        int mUnk04;          // +0x04, id of the item
        int mUnk08;          // +0x08
        int mCharaId;        // +0x0C
        int mUnk10;          // +0x10
        int mUnk14;          // +0x14, slot of the equipment
    };

    // Icon of a color or an effect, sizeof 0x10.
    struct UnkCF8 {
        UnkCF8() : mUnk00(0), mUnk04(0), mUnk08(0), mUnk0C(0) {}

        atn::D3AnimeInstance* mUnk00;  // +0x00, 0x801CFEA8
        atn::D3AnimeInstance* mUnk04;  // +0x04, 0x801CFE4C, data/d2anime/equip_color_icon_none.d2a
        int mUnk08;                    // +0x08, number for 0x8020BCEC or 0x8020BD14
        int mUnk0C;                    // +0x0C, 1 if the player has it (0x801D70EC)
    };

    // sizeof 0x8.
    struct Unk1BD4 {
        int mUnk00;  // +0x00, index in Inventory::mUnkD940
        int mUnk04;  // +0x04, type of the player
    };

    static CosEditProtector* SetTask(NewCampTask* parent);  // 0x801CFD68

    explicit CosEditProtector(NewCampTask* parent);
    virtual ~CosEditProtector();              // slot 0, 0x801D09C0
    virtual void VFunc05(MapTask* map);       // slot 5, 0x801D0C10
    virtual void VFunc07();                   // slot 7, 0x801D1324
    virtual void VFunc08();                   // slot 8, 0x801D14D4
    virtual void VFunc09();                   // slot 9, 0x801D4700
    virtual void VFunc10();                   // slot 10, 0x801D156C
    virtual void VFunc11(int value);          // slot 11, 0x801D4A0C
    virtual void VFunc16();                   // slot 16, 0x801D162C
    virtual int VFunc17();                    // slot 17, 0x801D0B3C
    virtual void VFunc23();                   // slot 23, 0x801D19F0
    virtual void VFunc25();                   // slot 25, 0x801D52F8
    virtual void VFunc27(int arg1, int arg2);  // slot 27, 0x801D5410

    int fn_801D0BAC();  // 0x801D0BAC: is it waiting for data
    void fn_801D3DF4();  // 0x801D3DF4: draws the cursor
    void fn_801D463C(LayoutPart* part, Unk108* boards, int kind, int no, int motion);  // 0x801D463C: layout of a board
    // 0x801D4E74: name and icon of an equipped item. slot: 0 and 1 weapons, 2 and 3 armor, less than 0 nothing.
    void fn_801D4E74(int playerType, atn::D2A_Task* task, int slot);
    int fn_801D5420(int arg0, int arg1);  // 0x801D5420

    // One step of the page, by mUnk7C.
    void fn_801D54C0();  // 0x801D54C0
    void fn_801D59A8();  // 0x801D59A8
    void fn_801D5AB0();  // 0x801D5AB0
    void fn_801D5F04();  // 0x801D5F04
    void fn_801D6188();  // 0x801D6188
    void fn_801D6390();  // 0x801D6390
    void fn_801D6560();  // 0x801D6560
    void fn_801D6754();  // 0x801D6754
    void fn_801D80BC();  // 0x801D80BC
    void fn_801D8560();  // 0x801D8560
    void fn_801D8CC4();  // 0x801D8CC4
    void fn_801D924C();  // 0x801D924C
    void fn_801D9388();  // 0x801D9388
    void fn_801D94D0();  // 0x801D94D0

    int fn_801D6A88();   // 0x801D6A88: is it one of the pages for colors
    void fn_801D6AB0();  // 0x801D6AB0
    void fn_801D6C1C(int index);  // 0x801D6C1C
    void fn_801D6F84();           // 0x801D6F84
    void fn_801D70EC(atn::D3Anime* anime);  // 0x801D70EC: which colors does the player have
    void fn_801D7354(atn::D3Anime* anime);  // 0x801D7354: which effects does the player have
    // Icons of the chosen colors.
    void fn_801D7560(int playerType, CharaStatus* status, LayoutPart* part, atn::D3Anime* anime);  // 0x801D7560
    void fn_801D77A0(Inventory::UnkD380* colors, atn::D3AnimeInstance** icons, LayoutPart* part,
                     atn::D3AnimeInstance* anime, int playerType);  // 0x801D77A0
    UnkCF8* fn_801D8040();  // 0x801D8040: color under the cursor
    UnkCF8* fn_801D8060();  // 0x801D8060: effect under the cursor

    void fn_801DD26C(int playerType);            // 0x801DD26C: fills mUnkB34
    void fn_801E07A4(int playerType, int slot);  // 0x801E07A4: fills mUnkB4C and mUnkB58
    void fn_801E6714();                          // 0x801E6714
    void fn_801E6B10();                          // 0x801E6B10
    // Place the cursor on the equipped item.
    void fn_801E6EF0(int playerType, int slot, int* cursor, int* scroll, int reset);  // 0x801E6EF0
    void fn_801E6FC8(int playerType, int slot, int* cursor, int* scroll, int reset);  // 0x801E6FC8
    void fn_801E714C(int playerType, atn::D2A_Task* task);  // 0x801E714C: names and icons of the equipment
    void fn_801E75F8(int playerType, CharaStatus* status, int arg2, LayoutPart* part);  // 0x801E75F8

    atn::D3Anime* mUnkACC;                         // +0xACC, data/d2anime/equip_select.d2a
    atn::D3Anime* mUnkAD0;                         // +0xAD0, data/d2anime/protector_list_parts.d2a
    atn::D3Anime* mUnkAD4;                         // +0xAD4, data/d2anime/protector_list_base.d2a
    atn::D3Anime* mUnkAD8;                         // +0xAD8, data/d2anime/equip_color_select.d2a
    atn::D3Anime* mUnkADC;                         // +0xADC, data/d2anime/equip_color_palette.d2a
    atn::D3Anime* mUnkAE0;                         // +0xAE0, data/d2anime/equip_effect_palette.d2a
    atn::D3Anime* mUnkAE4[5];                      // +0xAE4, data/d2anime/weapon_status_up_loop.d2a
    atn::D3Anime* mUnkAF8[5];                      // +0xAF8, data/d2anime/weapon_status_down_loop.d2a
    atn::D3Anime* mUnkB0C;                         // +0xB0C, data/d2anime/equip_status.d2a
    atn::D3Anime* mUnkB10;                         // +0xB10, data/d2anime/camp_status.d2a
    unsigned char mUnkB14[0x4];                    // +0xB14, unknown
    atn::D3Anime* mUnkB18;                         // +0xB18, /data/d2anime/camp_sort.d2a
    atn::D2A_Task* mUnkB1C;                        // +0xB1C, /data/d2anime/camp_chara_select.d2a
    atn::D2A_Task* mUnkB20;                        // +0xB20, /data/d2anime/camp_chara_select2.d2a
    atn::D3Anime* mUnkB24;                         // +0xB24, /data/d2anime/equip_best.d2a
    float mUnkB28;                                 // +0xB28, 0x801D0790
    atn::D2A_Task* mUnkB2C;                        // +0xB2C, /data/d2anime/equip_best.d2a
    atn::D2A_Task* mUnkB30;                        // +0xB30, /data/d2anime/equip_naked.d2a
    std::vector<UnkB4C> mUnkB34[2];                // +0xB34, armor for the two slots
    std::vector<UnkB4C> mUnkB4C;                   // +0xB4C, weapons
    std::vector<UnkB4C> mUnkB58;                   // +0xB58, the same type (cleared together at 0x801E07C4)
    int mUnkB64;                                   // +0xB64, 0x801DD1C8
    int mUnkB68;                                   // +0xB68, 0x801DD1D8
    int mUnkB6C;                                   // +0xB6C, 0x801DD1E4
    int mUnkB70;                                   // +0xB70, 0x801DD1F4
    int mUnkB74;                                   // +0xB74, 0x801DD1FC
    int mUnkB78;                                   // +0xB78, 0x801DD200
    int mUnkB7C;                                   // +0xB7C, 0x801CFE3C
    int mUnkB80;                                   // +0xB80, 0x801CFE40
    atn::D2A_Task* mUnkB84;                        // +0xB84, /data/d2anime/camp_sort.d2a
    atn::D2A_TaskInstanceBase<32, 8>* mUnkB88;     // +0xB88, data/d2anime/equip_face.d2a
    int mUnkB8C;                                   // +0xB8C, 0x801D1C30
    atn::D3Anime* mUnkB90;                         // +0xB90, data/d2anime/equip_color_icon_cursor.d2a
    atn::D3AnimeInstance* mUnkB94[9];              // +0xB94, data/d2anime/equip_color_icon.d2a
    atn::D3AnimeInstance* mUnkBB8[10][8];          // +0xBB8, data/d2anime/equip_color_icon.d2a
    UnkCF8 mUnkCF8[8][8];                          // +0xCF8, colors, by column and row
    UnkCF8 mUnk10F8[8][4];                         // +0x10F8, effects, by column and row
    atn::D3AnimeInstance* mUnk12F8[32];            // +0x12F8, icons of the effects by number
    atn::D3AnimeInstance* mUnk1378;                // +0x1378, data/d2anime/equip_color_icon_none.d2a
    atn::static_vector<Unk1380, 128> mUnk137C[2];  // +0x137C, counts +0x137C and +0x1780, cleared by 0x801D00A8
    atn::Vector3 mUnk1B84;                         // +0x1B84, 0x801D150C
    int mUnk1B90;                                  // +0x1B90, 0x801D0128
    int mUnk1B94;                                  // +0x1B94, 0x801D012C
    int mUnk1B98;                                  // +0x1B98, 0x801D0130
    int mUnk1B9C;                                  // +0x1B9C, 0x801D0134
    int mUnk1BA0;                                  // +0x1BA0, 0x801D0138
    int mUnk1BA4;                                  // +0x1BA4, 0x801D013C
    int mUnk1BA8;                                  // +0x1BA8, 0x801D0140
    int mUnk1BAC;                                  // +0x1BAC, 0x801D0144
    int mUnk1BB0;                                  // +0x1BB0, 0x801D0148
    int mUnk1BB4;                                  // +0x1BB4, 0x801D014C
    int mUnk1BB8;                                  // +0x1BB8, 0x801D0150
    int mUnk1BBC;                                  // +0x1BBC, 0x801D0154
    int mUnk1BC0;                                  // +0x1BC0, 0x801D0158
    unsigned char mUnk1BC4[0x4];                   // +0x1BC4, unknown
    int mUnk1BC8;                                  // +0x1BC8, 0x801D015C
    int mUnk1BCC;                                  // +0x1BCC, 0x801D0160
    atn::static_vector<Unk1BD4, 7> mUnk1BD0;       // +0x1BD0, count and elements of 0x8 bytes
    atn::static_vector<Unk1C10*, 8> mUnk1C0C;      // +0x1C0C, count and items, 0x801D0168; capacity up to the next known member
    atn::static_vector<Unk1C34*, 8> mUnk1C30;      // +0x1C30, count and items, 0x801D016C; the capacity is inferred from the space up to +0x1C54
    atn::static_vector<Unk1C58*, 8> mUnk1C54;      // +0x1C54, count and items, 0x801D0170; capacity up to the next known member
    std::vector<Unk1C78> mUnk1C78;                 // +0x1C78, destroyed at 0x801D0A90, element type unknown
    std::vector<Unk1C84> mUnk1C84;                 // +0x1C84, destroyed at 0x801D0A64, element type unknown
    std::vector<Unk1C90> mUnk1C90;                 // +0x1C90, destroyed at 0x801D0A38, element type unknown
    std::vector<Unk1C9C> mUnk1C9C;                 // +0x1C9C, destroyed at 0x801D0A0C, element type unknown
};

#endif  // COSEDITPROTECTOR_H
