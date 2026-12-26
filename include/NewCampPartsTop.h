#pragma once
#ifndef NEWCAMPPARTSTOP_H
#define NEWCAMPPARTSTOP_H

#include "NewCampPartsBase.h"
#include "atn/static_vector.h"

class GameLoadTask;

namespace atn {
class D2A_Task;
class D3AnimeInstance;
}  // namespace atn

// sizeof 0x1D8. Creator 0x8052911C, constructor 0x80529180, destructor 0x80529374, vtable 0x80793740.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class NewCampPartsTop : public NewCampPartsBase {
public:
    // sizeof 0x18.
    struct UnkD4 {
        int mUnk00;                    // +0x00, 0x80529308
        int mUnk04;                    // +0x04, 0x80529318
        int mUnk08;                    // +0x08, 0x80529324
        int mUnk0C;                    // +0x0C, 0x80529330
        atn::D3AnimeInstance* mUnk10;  // +0x10, 0x805292E0
        atn::D3AnimeInstance* mUnk14;  // +0x14, 0x805292FC
    };

    static NewCampPartsTop* SetTask(NewCampTask* parent);  // 0x8052911C

    explicit NewCampPartsTop(NewCampTask* parent);
    virtual ~NewCampPartsTop();          // slot 0, 0x80529374
    virtual void LoopExecute();          // slot 2, 0x805294FC
    virtual void Draw();                 // slot 3, 0x80529528
    virtual void VFunc05(MapTask* map);  // slot 5, 0x805293CC
    virtual void VFunc06();              // slot 6, 0x80529B48
    virtual void VFunc07();              // slot 7, 0x80529B4C
    virtual void VFunc08();              // slot 8, 0x80529C14
    virtual void VFunc09();              // slot 9, 0x80529C74
    virtual void VFunc10();              // slot 10, 0x8052A66C

    bool fn_805294E8();  // 0x805294E8, is a dialog open

    UnkD4 mUnkD4[8];                        // +0xD4, elements of 0x18 bytes
    atn::static_vector<UnkD4*, 8> mUnk194;  // +0x194, count and items, 0x805291AC; capacity up to the next known member
    atn::D2A_Task* mUnk1B8;                  // +0x1B8, /data/d2anime/camp_info3.d2b
    int mUnk1BC;                             // +0x1BC, 0x8052922C
    int mUnk1C0;                             // +0x1C0, 0x805291C4
    unsigned char mUnk1C4[0x4];              // +0x1C4, unknown
    GameLoadTask* mUnk1C8;                   // +0x1C8, 0x805291C8
    int mUnk1CC;                             // +0x1CC, 0x805291CC
    int mUnk1D0;                             // +0x1D0, 0x805291D0
    unsigned char mUnk1D4[0x4];              // +0x1D4, unknown
};

#endif  // NEWCAMPPARTSTOP_H
