#pragma once
#ifndef NEWCAMPPARTSSTATUS_H
#define NEWCAMPPARTSSTATUS_H

#include "NewCampPartsBase.h"
#include "atn/static_vector.h"

class TutorialTask;

namespace atn {
class D2A_Task;
class D3Anime;
class D3AnimeInstance;
}  // namespace atn

// sizeof 0x600. Creator 0x805268CC, constructor 0x80526930, destructor 0x80526BC0, vtable 0x80793698.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class NewCampPartsStatus : public NewCampPartsBase {
public:
    // sizeof 0x8.
    struct UnkD4 {
        atn::D3Anime* mUnk00;          // +0x00, 0x80526988
        atn::D3AnimeInstance* mUnk04;  // +0x04, 0x8052696C
    };

    // sizeof 0xAC.
    struct Unk120 {
        int mUnk00;                  // +0x00, 0x80527678
        int mUnk04;                  // +0x04, 0x80527688
        int mUnk08;                  // +0x08, 0x805269B8
        int mUnk0C;                  // +0x0C, 0x805276A0
        int mUnk10;                  // +0x10, 0x805276A4
        unsigned char mUnk14[0x98];  // +0x14, unknown
    };

    explicit NewCampPartsStatus(NewCampTask* parent);
    virtual ~NewCampPartsStatus();                     // slot 0, 0x80526BC0
    virtual void LoopExecute();                        // slot 2, 0x80526CC0
    virtual void Draw();                               // slot 3, 0x80526D98
    virtual void VFunc05(MapTask* map);                // slot 5, 0x80526C20
    virtual void VFunc06();                            // slot 6, 0x80527414
    virtual void VFunc07();                            // slot 7, 0x805275EC
    virtual void VFunc08();                            // slot 8, 0x8052770C
    virtual void VFunc09();                            // slot 9, 0x805277C4
    virtual void VFunc10();                            // slot 10, 0x80527920
    virtual void VFunc13(int pause);                   // slot 13, 0x80528DFC
    virtual void VFunc14(atn::MindowsFolder* folder);  // slot 14, 0x80528ED8
    virtual void VFunc16();                            // slot 16, 0x80528FEC
    virtual int VFunc17();                             // slot 17, 0x80526C18

    UnkD4 mUnkD4[7];                        // +0xD4, elements of 0x8 bytes
    atn::D2A_Task* mUnk10C;                 // +0x10C, /data/d2anime/status_select.d2a
    float mUnk110;                          // +0x110, 0x805269AC
    int mUnk114;                            // +0x114, 0x805288E0
    int mUnk118;                            // +0x118, 0x805269B0
    atn::static_vector<Unk120, 7> mUnk11C;  // +0x11C, count and elements of 0xAC bytes
    float mUnk5D4;                          // +0x5D4, 0x80526A00
    int mUnk5D8;                            // +0x5D8, 0x80526A08
    TutorialTask* mUnk5DC;                  // +0x5DC, 0x80526B9C
    int mUnk5E0;                            // +0x5E0, 0x80526BA8
    atn::Vector3 mUnk5E4;                   // +0x5E4, 0x80526EF0
    atn::Vector3 mMoveOffset;               // +0x5F0, debug label "MoveOffset"
    unsigned char mUnk5FC[0x4];             // +0x5FC, unknown
};

#endif  // NEWCAMPPARTSSTATUS_H
