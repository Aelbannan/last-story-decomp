#pragma once
#ifndef GMK_UNK8044D710_H
#define GMK_UNK8044D710_H

#include "atn/Vector3.h"
#include "atn/static_string.h"

namespace atn {
class Task;
template <int VAR_MAX, int TEXT_MAX>
class D2A_TaskInstanceBase;
}  // namespace atn

namespace db {
struct Item;
}

namespace gmk {

struct ItemSlotAnime;

// Item slot shown over a treasure or an item, sizeof 0xF4. The real class is unknown and the name is the address of
// the constructor. Used by gmk::DropItem (0x80409438), gmk::TreasureBox, gmk::RandomItem and gmk::WindyItem. The
// constructor and the destructor give the animation back to the ItemSlotAnimeBuffer.
class Unk8044D710 {
public:
    Unk8044D710();   // 0x8044D710
    ~Unk8044D710();  // 0x8044D884

    // Creates the ItemSlotAnimeBuffer if there is none and takes an animation from it.
    void fn_8044D9BC(atn::Task* parent);
    int fn_8044E1BC();  // is the animation loading
    // Shows an item at the position. num: number of the item; tableId: treasure table of the items that roll by.
    void fn_8044E418(const atn::Vector3& position, int slotTime, int slotTime2, const db::Item* item, int num, int showName,
                     int tableId);
    int fn_8044E610();   // is there an item to give
    void fn_8044E644();  // starts the slot
    void fn_8044E88C();  // the second part of the slot
    void fn_8044EA34(int skip);  // stops the slot at the item
    int fn_8044EEC0() const;   // has it finished
    void fn_8044F14C();  // shows the item without the slot
    void fn_8044F2D4();  // shows the item that was taken
    void fn_8044F434();  // called every frame
    void fn_8044F96C();  // passes the position, the texts and the colours on to the layouts
    void fn_80450590();  // makes the texts
    void fn_80450778();  // gives the item to the player
    int fn_80450A5C() const;  // id of the item, 0 without one
    int fn_80450A78() const;  // is the item rare
    static void fn_80450B28();  // freezes all layouts
    static void fn_80450B44();  // melts them again
    static int fn_80450B60(int id);  // is it one of the numbers that stand for a random item
    // Is there more than one item in the treasure table that can be drawn?
    static int fn_80450B84(int tableId, int itemId, int a);
    int fn_804515A8(wchar_t* text);  // text of a random item for the slot

    bool IsUnkA() const { return 3 <= mUnk04 && mUnk04 < 5; }  // inlined at 0x8043A38C; the name is descriptive
    bool IsUnkB() const { return IsUnkA() || mUnk04 == 7; }    // inlined at 0x8043A38C; the name is descriptive
    bool IsUnkD() const { return mUnk04 == 5 || mUnk04 == 6; }  // inlined at 0x804354C4; the name is descriptive
    // Inlined at 0x8044F96C; the name is descriptive.
    bool IsUnkC() const { return mUnk04 == 1 || mUnk04 == 2; }
    int GetUnkEC_04() const { return mUnkEC_04; }  // inlined at 0x8040A3A8; the name is descriptive

    ItemSlotAnime* mAnime;                      // +0x00
    int mUnk04;                                 // +0x04, state, 0 to 7
    atn::Vector3 mUnk08;                        // +0x08, position
    float mUnk14;                               // +0x14, 1, scale
    int mUnk18;                                 // +0x18, frames until 0x8044E88C
    int mUnk1C;                                 // +0x1C, frames until 0x8044EA34
    const db::Item* mItem;                      // +0x20
    int mNum;                                   // +0x24, number of the item
    int mTableId;                               // +0x28, treasure table, 0: any items
    atn::static_string<32, wchar_t> mUnk2C[3];  // +0x2C, texts of the slot, the second one is that of the item
    unsigned int mUnkEC_80 : 1;                 // +0xEC, 1: with the slot
    unsigned int mUnkEC_40 : 1;                 // 1: show the name of the item
    unsigned int mUnkEC_20 : 1;                 // 1
    unsigned int mUnkEC_10 : 1;                 // 1
    unsigned int mUnkEC_08 : 1;                 // 1
    unsigned int mUnkEC_04 : 1;                 // 0
    unsigned int mUnkEC_02 : 1;                 // 0
    unsigned int mUnkEC_01 : 1;                 // 0
    unsigned int mUnkED : 24;                   // +0xED, unknown
    int mUnkF0;                                 // +0xF0, 1 after 0x8044F2D4

private:
    // Inlined in all of the functions that need the layouts; the names are descriptive.
    void TakeAnime();
    void ReleaseAnime();
    atn::D2A_TaskInstanceBase<32, 8>* GetSlotOk() const;
    atn::D2A_TaskInstanceBase<32, 8>* GetItemPop() const;
    int IsRare() const;
    void EndItemPop();
    void MakeText(wchar_t* text) const;
};

}  // namespace gmk

#endif  // GMK_UNK8044D710_H
