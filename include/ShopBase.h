#pragma once
#ifndef SHOPBASE_H
#define SHOPBASE_H

#include <string.h>

#include "atn/Task.h"  // before Csv.h (from LoadMotionSet.h): order of the type names at 0x80761290
#include "atn/LH_Binary.h"
#include "atn/LoadMotionSet.h"
#include "atn/MindowsScopePtr.h"
#include "atn/static_vector.h"
#include "std/vector.h"

namespace atn {
class D2A_Task;
template <int VAR_MAX, int TEXT_MAX>
class D2A_TaskInstanceBase;
}  // namespace atn

namespace db {
struct Item;
}  // namespace db

// Own members end at 0x25B68. Constructor 0x8057F284, destructor 0x8057F7AC, vtable 0x807967A8.
// Shared part of the four shop menus. The method names are unknown and numbered by slot.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class ShopBase : public atn::Task {
public:
    // Item that needs another one, sizeof 0x8. Added by 0x805849EC, no reader is known.
    struct Unk25B30 {
        int mUnk00;  // +0x00, id of the item that was bought
        int mUnk04;  // +0x04, UnkFC::mUnk5C
    };

    // What the lines of the lists begin with, sizeof 0x48. A type of its own is inferred from the copies in the sort of
    // ShopUpGrade::Entry (0x8058FAD4, 0x80591508, 0x80593030); the names are descriptive.
    struct ListItem {
        ListItem() : mItemId(0), mPrice(0) { memset(mName, 0, sizeof(mName)); }

        int mItemId;        // +0x00
        int mPrice;         // +0x04
        wchar_t mName[32];  // +0x08, only filled from the .csv (UnkFC)
    };

    // Item that the shop sells, one line of its .csv. sizeof 0x64.
    struct UnkFC : public ListItem {
        UnkFC() {
            mUnk48 = 1.0f;
            mUnk4C = 0;
            mUnk50 = 100;
            mUnk54 = 1;
            mUnk5C = 0;
            mUnk60 = 1;
        }

        float mUnk48;  // +0x48, factor of the price
        int mUnk4C;    // +0x4C
        int mUnk50;    // +0x50, 100
        int mUnk54;    // +0x54, 1: a weapon always succeeds (Inventory::AddItem)
        int mUnk58;    // +0x58, how many are sold together
        int mUnk5C;    // +0x5C
        int mUnk60;    // +0x60, 0: message 5 instead of the sale
    };

    // Item of the player that can be sold. sizeof 0x5C.
    struct Unk3300 : public ListItem {
        int mUnk48;              // +0x48, 1: the item is in the inventory, 0: a lost weapon (Inventory::fn_8044D500)
        int mUnk4C;              // +0x4C, index of the lost weapon, else -1
        int mUnk50;              // +0x50, 0: it cannot be sold (0x80211648)
        const db::Item* mUnk54;  // +0x54
        int mUnk58;              // +0x58, index of the item (0x8021150C)
    };

    ShopBase(atn::Task* parent, int shopType, int arg2, int arg3);
    virtual ~ShopBase();                       // slot 0, 0x8057F7AC
    virtual void VFunc05(int state) = 0;       // slot 5
    virtual void VFunc06(int state) = 0;       // slot 6
    virtual void VFunc07(int state);           // slot 7, 0x8057FDE4
    virtual void VFunc08();                    // slot 8, 0x8057FB6C
    virtual void VFunc09();                    // slot 9, 0x8057FC28
    virtual void VFunc10();                    // slot 10, 0x8057FD00
    virtual void VFunc11();                    // slot 11, 0x8057FDE8
    virtual void VFunc12(const char* text, unsigned int size);  // slot 12, 0x80581A58, reads the .csv of the shop
    virtual int GetShopType();                 // slot 13, 0x8058057C
    virtual void VFunc14();                    // slot 14, 0x80584FD4

    int fn_8057F884();                               // 0x8057F884: 1 while something loads
    void fn_8057F8FC();                              // 0x8057F8FC
    void fn_8057FB24();                              // 0x8057FB24
    void fn_8057FF3C();                              // 0x8057FF3C: state 5
    void fn_80580100();                              // 0x80580100: state 6
    void fn_80580268();                              // 0x80580268
    void fn_80580370();                              // 0x80580370: title of the shop
    void fn_80580584();                              // 0x80580584
    void fn_80580694();                              // 0x80580694
    void fn_805807A8();                              // 0x805807A8
    void fn_80580B54();                              // 0x80580B54: changes the number with the cross and the stick
    void fn_80580DE4();                              // 0x80580DE4
    void fn_8058100C(int id);                        // 0x8058100C
    void fn_805811E0(int id);                        // 0x805811E0
    void fn_80581574(int id, int isKnown);           // 0x80581574: help text
    void fn_80581664(int row);                       // 0x80581664: shows the number in this line
    void fn_80581678();                              // 0x80581678: draws it
    // 0x80581820 and 0x80581968: show or hide a message and a question; no: number of the text
    void ShowMessage(int show, int no, const wchar_t* name);  // 0x80581820, name descriptive
    void ShowQuestion(int show, int no, int cancel);  // 0x80581968, name descriptive
    void fn_80581FDC();                              // 0x80581FDC
    void fn_805846C4(atn::D2A_Task* base, atn::D2A_TaskInstanceBase<32, 8>* list, int cursor, int scroll, int arg);
    void fn_80584754(atn::D2A_Task* base, int scroll, int num, int rowNum);  // 0x80584754: scroll bar
    void fn_805847F0(int loop);                      // 0x805847F0: moves mUnk25B04
    void fn_8058480C(int loop);                      // 0x8058480C: the same with scrolling
    int fn_80584830(UnkFC* item);              // 0x80584830: message why it cannot be bought, or 0
    int fn_805848E4(UnkFC* item);              // 0x805848E4: how many can be bought, at least 1
    void fn_805849EC(UnkFC* item, int num);    // 0x805849EC: buys
    void fn_80584D7C(Unk3300* item, int num);  // 0x80584D7C: sells
    // 0x80584DDC: price at which the shop buys an item. The factors are for all, for normal items and for items of the
    // market; isOwned: 0 for a lost weapon.
    int fn_80584DDC(const db::Item* item, int isOwned, float rate, float itemRate, float marketRate);
    int fn_80584F48(const db::Item* item, float rate);  // 0x80584F48: price of a lost weapon

    atn::Task* mUnk48;                             // +0x48, the parent
    int mUnk4C;                                    // +0x4C, shop type, the second constructor argument
    int mUnk50;                                    // +0x50, 0x8057F2D4
    int mUnk54;                                    // +0x54, 0x8057F2D8
    atn::LH_Binary mUnk58;                         // +0x58, constructed at 0x8057F2DC
    int mUnk60;                                    // +0x60, 0x8057F300
    int mUnk64;                                    // +0x64, 0x8057F30C
    atn::D2A_TaskInstanceBase<32, 8>* mUnk68;      // +0x68, scroll_bar.d2a
    int mUnk6C;                                    // +0x6C, 0x8057F310
    atn::D2A_Task* mUnk70;                         // +0x70, /data/d2anime/shop_logo.d2a
    atn::D2A_Task* mUnk74;                         // +0x74, /data/d2anime/camp_info.d2a
    int mUnk78;                                    // +0x78, 0x8057F314
    int mUnk7C;                                    // +0x7C, 0x8057F318
    atn::D2A_Task* mUnk80;                         // +0x80, /data/d2anime/camp_info2.d2a
    int mUnk84;                                    // +0x84, 0x8057F31C
    int mUnk88;                                    // +0x88, number of the question, -1 for none
    int mUnk8C;                                    // +0x8C, 0x8057F320
    atn::D2A_Task* mUnk90;                         // +0x90, /data/d2anime/shop_material_content2.d2a
    atn::D2A_Task* mUnk94;                         // +0x94, /data/d2anime/shop_material_content3.d2a
    atn::D2A_TaskInstanceBase<32, 8>* mUnk98[2];   // +0x98, loop to 2 at 0x8057F558
    unsigned char mUnkA0[0x8];                     // +0xA0, unknown
    atn::D2A_Task* mUnkA8;                         // +0xA8, /data/d2anime/shop_material_list_base.d2a
    atn::D2A_TaskInstanceBase<32, 8>* mUnkAC[10];  // +0xAC, loop to 10 at 0x8057F5B4
    atn::D2A_Task* mUnkD4;                         // +0xD4, /data/d2anime/shop_material_content.d2a
    atn::D2A_Task* mUnkD8;                         // +0xD8, /data/d2anime/shop_material_noitem.d2a
    int mUnkDC;                                    // +0xDC, 0x8057F324
    int mUnkE0;                                    // +0xE0, 0x8057F328
    int mUnkE4;                                    // +0xE4, 0x8057F32C, the state
    int mUnkE8;                                    // +0xE8, 0x8058BBD0, the state before
    int mUnkEC;                                    // +0xEC, 0x8057F330
    int mUnkF0;                                    // +0xF0, 0x8057F334
    int mUnkF4;                                    // +0xF4, step of VFunc09
    atn::static_vector<UnkFC, 128> mUnkF8;         // +0xF8, count and elements of 0x64 bytes
    atn::static_vector<Unk3300, 1536> mUnk32FC;    // +0x32FC, count and elements of 0x5C bytes
    int mUnk25B00;                                 // +0x25B00, 0x8057F44C
    int mUnk25B04;                                 // +0x25B04, 0x8057F3C0
    int mUnk25B08;                                 // +0x25B08, 0x8057F3D0
    int mUnk25B0C;                                 // +0x25B0C, 0x8057F3D8
    int mUnk25B10;                                 // +0x25B10, 0x8057F3DC
    int mUnk25B14;                                 // +0x25B14, 0x8057F3E0
    int mUnk25B18;                                 // +0x25B18, 0x8057F3E4
    int mUnk25B1C;                                 // +0x25B1C, 0x8057F3E8
    int mUnk25B20;                                 // +0x25B20, 0x8057F3EC
    int mUnk25B24;                                 // +0x25B24, 0x8057F3F0
    int mUnk25B28;                                 // +0x25B28, 0x8057F3F4
    atn::D2A_Task* mUnk25B2C;                      // +0x25B2C, /data/d2anime/shop_material_count.d2a
    std::vector<Unk25B30> mUnk25B30;               // +0x25B30, destroyed at 0x8057F838, element type unknown
    int mUnk25B3C;                                 // +0x25B3C, 0x8057F404
    int mUnk25B40;                                 // +0x25B40, 0x8057F408
    atn::MotionSetRefHolder mUnk25B44;             // +0x25B44, set by 0x80470364, released by 0x80470528
    atn::MindowsScopePtr mUnk25B48;                // +0x25B48, destroyed at 0x8057F7F4
    int mGameChapter;                              // +0x25B4C, debug label "gameChapter"
    int mDisableAppraise;                          // +0x25B50, debug label "disableAppraise"
    int mDisableChapter;                           // +0x25B54, debug label "disableChapter"
    int mDisableGlobalFlag;                        // +0x25B58, debug label "disableGlobalFlag"
    int mUnk25B5C;                                 // +0x25B5C, 0x8057F424
    int mUnk25B60;                                 // +0x25B60, 0x8057F428
    int mUnk25B64;                                 // +0x25B64, 0x8057F42C
};

// Hide a layout and set it back to the first frame. Whether they are static members is unknown.
void HideLayout(atn::D2A_Task* task);  // 0x80580D84, name descriptive
void HideLayout(atn::D2A_TaskInstanceBase<32, 8>* layout);  // 0x80580DB4, name descriptive

#endif  // SHOPBASE_H
