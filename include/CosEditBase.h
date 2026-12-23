#pragma once
#ifndef COSEDITBASE_H
#define COSEDITBASE_H

#include "NewCampPartsBase.h"
#include "NewCampTask.h"
#include "atn/MindowsScopePtr.h"
#include "atn/static_vector.h"

class CharaTask;
class CostumeEditChara;
struct ArmsParam;
struct EquipParam;

namespace atn {
class D3Anime;
class D3AnimeInstance;
}  // namespace atn

// Own members end at 0xACC. Constructor 0x801CCE50, destructor 0x801CD184, vtable 0x80782608.
// Costume editor page of the camp menu.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class CosEditBase : public NewCampPartsBase {
public:
    // sizeof 0x48.
    struct Unk108 {
        atn::D3AnimeInstance* mUnk00[13];  // +0x00, loop to 13 at 0x801CD090
        atn::D3Anime* mUnk34;              // +0x34, 0x801CCED0
        atn::D3AnimeInstance* mUnk38;      // +0x38, 0x801CCED4
        int mUnk3C;                        // +0x3C, 0x801CCED8
        int mUnk40;                        // +0x40, 0x801CCEDC
        int mUnk44;                        // +0x44, 0x801CCEE0
    };

    // sizeof 0xC.
    struct Unk488 {
        struct Unk4;
        struct Unk8;
        int mUnk00;    // +0x00, 0x801CD270
        Unk4* mUnk04;  // +0x04, 0x801CD27C
        Unk8* mUnk08;  // +0x08, 0x801CD29C
    };

    // One line of the list of weapons, sizeof 0x18 (0x801E07A4). The names are descriptive.
    struct WeaponItem {
        const ArmsParam* mWeapon;  // +0x00
        int mItemId;               // +0x04
        int mLostIndex;            // +0x08, for Inventory::fn_8044D490, -1: it is no lost item (0x801CF5B4)
        int mCharaId;              // +0x0C, the character that has it equipped, -1: nobody
        int mCanEquip;             // +0x10
        int mSlot;                 // +0x14, where it is equipped
    };

    explicit CosEditBase(NewCampTask* parent);
    virtual ~CosEditBase();                            // slot 0, 0x801CD184
    virtual void LoopExecute();                        // slot 2, 0x801CD210
    virtual void Draw();                               // slot 3, 0x801CDD2C
    virtual void VFunc06();                            // slot 6, 0x801CD5A4
    virtual void VFunc09();                            // slot 9, 0x801CFC54
    virtual void VFunc11(int value);                   // slot 11, 0x801CFC4C
    virtual void VFunc14(atn::MindowsFolder* folder);  // slot 14, 0x801CFACC
    virtual void VFunc23();                            // slot 23, 0x801CDD98
    virtual void VFunc24();                            // slot 24, 0x801CD644
    virtual void VFunc25();                            // slot 25, 0x801CE144
    virtual void VFunc26();                            // slot 26, 0x801CFC48
    virtual void VFunc27(int arg1, int arg2);           // slot 27, 0x801CE634

    NewCampTask::Member* fn_801CDD9C(int move);              // 0x801CDD9C: another character of the list
    void fn_801CDE14(NewCampTask::Member* chara, int move);  // 0x801CDE14: changes to it
    void fn_801CE148(NewCampTask::Member* chara);            // 0x801CE148: creates the characters
    int fn_801CE4CC();                                        // 0x801CE4CC: does the character still load its equipment
    void fn_801CE518();                                       // 0x801CE518: deletes the characters
    void fn_801CE5B0(int kind, int isMove);                   // 0x801CE5B0: changes mUnk1E8
    CostumeEditChara* fn_801CF334();                          // 0x801CF334: the one that belongs to mUnk104

    // Dresses the character: number of an armor, kind of the motion. The other arguments are unknown.
    void fn_801CEA98(int playerType, CharaTask* chara, int category, int number, int arg5, int arg6, int hide,
                     int arg8);                                   // 0x801CEA98
    // Equips a weapon. giveBack: the old one goes back to the inventory; take: the new one comes from it.
    int fn_801CF3C0(int playerType, CharaTask* chara, const WeaponItem* item, int slot, int giveBack,
                    int take);                                    // 0x801CF3C0
    const ArmsParam* fn_801CFA5C(int playerType, int slot);       // 0x801CFA5C, the equipped weapon or 0
    const EquipParam* fn_801CFAA8(int playerType, int category);  // 0x801CFAA8, the equipped armor or 0

    CostumeEditChara* mUnkD4;                 // +0xD4, 0x801CCE9C
    CostumeEditChara* mUnkD8;                 // +0xD8, 0x801CCEA0
    CostumeEditChara* mUnkDC;                 // +0xDC, 0x801CCEA4
    float mUnkE0;                             // +0xE0, 0x801CCEA8
    float mUnkE4;                             // +0xE4, 0x801CCEAC
    Unk54* mUnkE8;                            // +0xE8, 0x801CCEB0, motion of the board that appears
    Unk54* mUnkEC;                            // +0xEC, 0x801CCEB4, motion of the board that disappears
    int mUnkF0;                               // +0xF0, 0x801CCEB8
    int mUnkF4;                               // +0xF4, 0x801CCEBC
    float mUnkF8;                             // +0xF8, 0x801CCEC0
    int mUnkFC;                               // +0xFC, 0x801CCEC4
    int mUnk100;                              // +0x100, 0x801CCEC8
    NewCampTask::Member* mUnk104;            // +0x104, 0x801CCECC
    Unk108 mUnk108[3];                        // +0x108, elements of 0x48 bytes
    int mUnk1E0;                              // +0x1E0, 0x801CCF20
    int mUnk1E4;                              // +0x1E4, 0x801CCF2C
    int mUnk1E8;                              // +0x1E8, 0x801CCF34
    int mUnk1EC;                              // +0x1EC, 0x801CCF38
    int mUnk1F0;                              // +0x1F0, 0x801CCF3C
    int mUnk1F4;                              // +0x1F4, 0x801CCF40
    int mUnk1F8;                              // +0x1F8, 0x801CD050
    int mUnk1FC;                              // +0x1FC, 0x801CD054
    int mUnk200;                              // +0x200, 0x801CD058
    int mUnk204;                              // +0x204, 0x801CD05C
    unsigned char mUnk208[0x18];              // +0x208, unknown
    unsigned char mUnk220[0x1F4];             // +0x220, an atn::Camera (0x1F4 bytes, set up like the one of 0x8004B290 at 0x801CCE50)
    float mUnk414;                            // +0x414, 0x801CCFA8
    float mUnk418;                            // +0x418, 0x801CCFB0
    int mUnk41C;                              // +0x41C, 0x801CCFB4
    unsigned char mUnk420[0x4];               // +0x420, unknown
    float mUnk424;                            // +0x424, 0x801CCFB8
    unsigned char mUnk428[0x8];               // +0x428, unknown
    float mUnk430;                            // +0x430, 0x801CCFBC
    float mUnk434;                            // +0x434, 0x801CCFC0
    float mUnk438;                            // +0x438, 0x801CCFC4
    float mUnk43C;                            // +0x43C, 0x801CCFC8
    float mUnk440;                            // +0x440, 0x801CCFCC
    float mUnk444;                            // +0x444, 0x801CCFD0
    float mUnk448;                            // +0x448, 0x801CCFD4
    float mUnk44C;                            // +0x44C, 0x801CCFD8
    float mUnk450;                            // +0x450, 0x801CCFDC
    float mUnk454;                            // +0x454, 0x801CCFE0
    float mUnk458;                            // +0x458, 0x801CCFE4
    float mUnk45C;                            // +0x45C, 0x801CCFE8
    unsigned char mUnk460[0xC];               // +0x460, unknown
    atn::Vector3 mUnk46C;                     // +0x46C, 0x801CCFEC, copied at 0x801D07F0
    atn::Vector3 mUnk478;                     // +0x478, 0x801CD944
    atn::static_vector<Unk488, 128> mUnk484;  // +0x484, count and elements of 0xC bytes
    int mUnkA88;                              // +0xA88, 0x801CD044
    int mUnkA8C;                              // +0xA8C, 0x801CCFFC
    int mUnkA90;                              // +0xA90, 0x801CD048
    int mUnkA94;                              // +0xA94, 0x801CD04C
    int mUnkA98;                              // +0xA98, 0x801CD000
    float mUnkA9C;                            // +0xA9C, 0x801CD004
    atn::MindowsScopePtr mUnkAA0;             // +0xAA0, destroyed at 0x801CD1C8
    float mUnkAA4;                            // +0xAA4, 0x801CD00C
    atn::Vector3 mCharaUpperOfs;              // +0xAA8, debug label "CharaUpperOfs"
    atn::Vector3 mCharaLowerOfs;              // +0xAB4, debug label "CharaLowerOfs"
    atn::Vector3 mCharaZoomOfs;               // +0xAC0, debug label "CharaZoomOfs"
};

#endif  // COSEDITBASE_H
