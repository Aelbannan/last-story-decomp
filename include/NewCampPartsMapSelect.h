#pragma once
#ifndef NEWCAMPPARTSMAPSELECT_H
#define NEWCAMPPARTSMAPSELECT_H

#include "NewCampPartsBase.h"
#include "atn/Color.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/Matrix3x4.h"
#include "atn/Vector2.h"
#include "atn/static_vector.h"

class SelectMember;

namespace atn {
class D2A_Task;
class D3Anime;
class D3AnimeInstance;
}  // namespace atn

// sizeof 0x48C0. Creator 0x8051B924, constructor 0x8051B988, destructor 0x8051C2AC, vtable 0x80793508.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class NewCampPartsMapSelect : public NewCampPartsBase {
public:
    // sizeof 0x14.
    struct Unk1914 {
        float mUnk00;               // +0x00, 0x8051DF24
        float mUnk04;               // +0x04, 0x8051DF1C
        float mUnk08;               // +0x08, 0x8051DF18
        unsigned char mUnk0C[0x8];  // +0x0C, unknown
    };

    // sizeof 0x94.
    struct Unk19D0 {
        struct Unk18;
        struct Unk1C;
        struct Unk20;
        struct Unk24;
        int mUnk00;                  // +0x00, 0x8052098C
        int mUnk04;                  // +0x04, 0x805209A0
        int mUnk08;                  // +0x08, 0x805209A8
        int mUnk0C;                  // +0x0C, 0x805209B0
        int mUnk10;                  // +0x10, 0x8051BBA0
        int mUnk14;                  // +0x14, 0x8051BBA4
        Unk18* mUnk18;               // +0x18, 0x8051BBA8
        Unk1C* mUnk1C;               // +0x1C, 0x8051BBAC
        Unk20* mUnk20;               // +0x20, 0x8051BBB0
        Unk24* mUnk24;               // +0x24, 0x8051BBB4
        float mUnk28;                // +0x28, 0x8051BBB8
        int mUnk2C[20];              // +0x2C, 0x805209F4, one by one
        unsigned char mUnk7C[0x18];  // +0x7C, unknown
    };

    // sizeof 0x1C.
    struct Unk3ED4 {
        int mUnk00;  // +0x00, 0x8051BC34
        int mUnk04;  // +0x04, 0x80520CD0
        int mUnk08;  // +0x08, 0x80520CD4
        int mUnk0C;  // +0x0C, 0x80520CD8
        int mUnk10;  // +0x10, 0x80520CDC
        int mUnk14;  // +0x14, 0x80520CE0
        int mUnk18;  // +0x18, 0x80520CE4
    };

    explicit NewCampPartsMapSelect(NewCampTask* parent);
    virtual ~NewCampPartsMapSelect();                  // slot 0, 0x8051C2AC
    virtual void LoopExecute();                        // slot 2, 0x8051CF7C
    virtual void Draw();                               // slot 3, 0x8051D868
    virtual void VFunc05(MapTask* map);                // slot 5, 0x8051CA78
    virtual void VFunc06();                            // slot 6, 0x8051EC54
    virtual void VFunc07();                            // slot 7, 0x8051EF24
    virtual void VFunc08();                            // slot 8, 0x8051F13C
    virtual void VFunc09();                            // slot 9, 0x8051F7D4
    virtual void VFunc10();                            // slot 10, 0x8051FF60
    virtual void VFunc14(atn::MindowsFolder* folder);  // slot 14, 0x8051C3E0
    virtual void VFunc15();                            // slot 15, 0x80521CA0
    virtual void VFunc16();                            // slot 16, 0x80521D48
    virtual int VFunc17();                             // slot 17, 0x8051C754

    bool mUnkD4;                               // +0xD4, 0x8051B9DC
    bool mUnkD5;                               // +0xD5, 0x8051B9E4
    bool mUnkD6;                               // +0xD6, 0x8051B9E8
    bool mUnkD7;                               // +0xD7, 0x8051B9EC
    int mUnkD8;                                // +0xD8, 0x8051B9F0
    int mUnkDC;                                // +0xDC, 0x8051B9F4
    LayoutPart mUnkE0[32];                     // +0xE0, elements of 0x40 bytes
    LayoutPart mUnk8E0[32];                    // +0x8E0, elements of 0x40 bytes
    LayoutPart mUnk10E0[32];                   // +0x10E0, elements of 0x40 bytes
    atn::D3Anime* mUnk18E0;                    // +0x18E0, 0x8051C124
    atn::D3Anime* mUnk18E4;                    // +0x18E4, 0x8051C140
    atn::D2A_Task* mUnk18E8;                   // +0x18E8, map_board01_battle.d2a
    atn::D2A_Task* mUnk18EC;                   // +0x18EC, map_logo.d2a
    atn::Vector3 mUnk18F0;                     // +0x18F0, 0x8051C1B4
    float mUnk18FC;                            // +0x18FC, 0x8051C1BC
    float mUnk1900;                            // +0x1900, 0x8051C1D8
    atn::D2A_Task* mUnk1904;                   // +0x1904, /data/d2anime/map_name.d2a
    SelectMember* mUnk1908;                    // +0x1908, 0x8051C268
    int mUnk190C;                              // +0x190C, 0x8051BFF0
    int mUnk1910;                              // +0x1910, 0x8051BB10
    Unk1914 mUnk1914[6];                       // +0x1914, elements of 0x14 bytes
    int mUnk198C;                              // +0x198C, 0x8051BB18
    int mUnk1990;                              // +0x1990, 0x8051BB1C
    atn::D2A_Task* mUnk1994;                   // +0x1994, /data/d2anime/ui_cursor.d2a
    int mUnk1998;                              // +0x1998, 0x8051BB20
    int mUnk199C;                              // +0x199C, 0x8051BB24
    int mUnk19A0;                              // +0x19A0, 0x8051BB28
    int mUnk19A4;                              // +0x19A4, 0x8051BB2C
    int mUnk19A8;                              // +0x19A8, 0x8051BB30
    unsigned char mUnk19AC[0x4];               // +0x19AC, unknown
    int mUnk19B0;                              // +0x19B0, 0x8051ED98
    int mUnk19B4;                              // +0x19B4, 0x8051BB34
    float mUnk19B8;                            // +0x19B8, 0x8051BB38
    float mUnk19BC;                            // +0x19BC, 0x8051BB3C
    float mUnk19C0;                            // +0x19C0, 0x8051BB40
    atn::LH_Binary mUnk19C4;                   // +0x19C4, constructed at 0x8051BB44
    atn::static_vector<Unk19D0, 64> mUnk19CC;  // +0x19CC, count and elements of 0x94 bytes
    atn::static_vector<Unk3ED4, 64> mUnk3ED0;  // +0x3ED0, count and elements of 0x1C bytes
    int mUnk45D4[64];                          // +0x45D4, cleared with memset, filled at 0x80521078
    int mUnk46D4;                              // +0x46D4, number of items in +0x45D4
    atn::static_vector<int, 64> mUnk46D8;      // +0x46D8, count and items, 0x8051C9B4
    atn::EfpFile mUnk47DC;                     // +0x47DC, constructed at 0x8051BCA8
    atn::EfpFile mUnk47E8;                     // +0x47E8, constructed at 0x8051BCB0
    atn::EffFile mUnk47F4;                     // +0x47F4, constructed at 0x8051BCB8
    atn::Vector3 mUnk4800;                     // +0x4800, 0x8051BD00
    atn::Vector3 mUnk480C;                     // +0x480C, 0x8051E9B0
    float mMoveSpeed;                          // +0x4818, debug label "MoveSpeed"
    float mLockLength;                         // +0x481C, debug label "LockLength"
    float mLockSpeed;                          // +0x4820, debug label "LockSpeed"
    float mLockRate;                           // +0x4824, debug label "LockRate"
    atn::Vector3 mRuriToVolno;                 // +0x4828, debug label "Ruri to Volno"
    atn::Vector3 mVolnoToRuri;                 // +0x4834, debug label "Volno to Ruri"
    atn::Vector3 mVolnoToGrug;                 // +0x4840, debug label "Volno to Grug"
    atn::Vector3 mGrugToVolno;                 // +0x484C, debug label "Grug to Volno"
    atn::Vector3 mVolnoToVolno;                // +0x4858, debug label "Volno to Volno"
    atn::Vector3 mZoomOffset;                  // +0x4864, debug label "ZoomOffset"
    atn::Vector3 mZoomOffset2;                 // +0x4870, debug label "ZoomOffset2"
    atn::Vector3 mBackOffset;                  // +0x487C, debug label "BackOffset"
    atn::Color mType0;                         // +0x4888, debug label "Type0"
    atn::Color mType1;                         // +0x4898, debug label "Type1"
    int mCursorDebug;                          // +0x48A8, debug label "CursorDebug"
    atn::Vector2 mCursorMin;                   // +0x48AC, debug label "CursorMin"
    atn::Vector2 mCursorMax;                   // +0x48B4, debug label "CursorMax"
    unsigned char mUnk48BC[0x4];               // +0x48BC, unknown
};

#endif  // NEWCAMPPARTSMAPSELECT_H
