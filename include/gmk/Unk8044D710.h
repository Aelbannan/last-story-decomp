#pragma once
#ifndef GMK_UNK8044D710_H
#define GMK_UNK8044D710_H

#include "atn/Vector3.h"
#include "atn/static_string.h"

namespace atn {
class Task;
}  // namespace atn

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

    ItemSlotAnime* mAnime;                      // +0x00
    int mUnk04;                                 // +0x04
    atn::Vector3 mUnk08;                        // +0x08
    float mUnk14;                               // +0x14, 1
    int mUnk18;                                 // +0x18
    int mUnk1C;                                 // +0x1C
    int mUnk20;                                 // +0x20
    int mUnk24;                                 // +0x24
    unsigned char mUnk28[4];                    // +0x28, unknown
    atn::static_string<32, wchar_t> mUnk2C[3];  // +0x2C
    unsigned int mUnkEC_F8 : 5;                 // +0xEC, all bits set
    unsigned int mUnkEC_07 : 3;                 // +0xEC, 0
    unsigned int mUnkED : 24;                   // +0xED, unknown
    int mUnkF0;                                 // +0xF0
};

}  // namespace gmk

#endif  // GMK_UNK8044D710_H
