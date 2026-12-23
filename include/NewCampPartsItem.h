#pragma once
#ifndef NEWCAMPPARTSITEM_H
#define NEWCAMPPARTSITEM_H

#include "NewCampPartsBase.h"
#include "std/vector.h"

namespace atn {
class D2A_Task;
class D3Anime;
class D3AnimeInstance;
}  // namespace atn

// sizeof 0x138. Creator 0x805169FC, constructor 0x80516A60, destructor 0x80516CA8, vtable 0x80793450.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class NewCampPartsItem : public NewCampPartsBase {
public:
    // Reached only through a pointer or stored in a list; real types unknown.
    struct UnkD4;

    explicit NewCampPartsItem(NewCampTask* parent);
    virtual ~NewCampPartsItem();         // slot 0, 0x80516CA8
    virtual void LoopExecute();          // slot 2, 0x80516DFC
    virtual void Draw();                 // slot 3, 0x80516E0C
    virtual void VFunc05(MapTask* map);  // slot 5, 0x80516D38
    virtual void VFunc06();              // slot 6, 0x80517660
    virtual void VFunc07();              // slot 7, 0x805179A0
    virtual void VFunc08();              // slot 8, 0x805179F4
    virtual void VFunc09();              // slot 9, 0x80517AD4
    virtual void VFunc10();              // slot 10, 0x80517AF8
    virtual void VFunc13(int pause);     // slot 13, 0x80517A60
    virtual void VFunc16();              // slot 16, 0x8051B7CC
    virtual int VFunc17();               // slot 17, 0x80516D30

    std::vector<UnkD4> mUnkD4;         // +0xD4, destroyed at 0x80516CF4, element type unknown (stride 0x18)
    int mUnkE0;                        // +0xE0, 0x80516AB0
    int mUnkE4;                        // +0xE4, 0x80516B20
    int mUnkE8;                        // +0xE8, 0x80516B24
    int mUnkEC;                        // +0xEC, 0x80516AB4
    atn::D2A_Task* mUnkF0;             // +0xF0, /data/d2anime/camp_sort.d2a
    atn::D3AnimeInstance* mUnkF4[10];  // +0xF4, /data/d2anime/item_list.d2a
    atn::D3Anime* mUnk11C;             // +0x11C, /data/d2anime/item_list_base.d2a
    atn::D3Anime* mUnk120;             // +0x120, /data/d2anime/shop_text_noitem.d2a
    atn::D3AnimeInstance* mUnk124;     // +0x124, scroll_bar.d2a
    atn::Vector3 mUnk128;              // +0x128, 0x80516F20
    unsigned char mUnk134[0x4];        // +0x134, unknown
};

#endif  // NEWCAMPPARTSITEM_H
