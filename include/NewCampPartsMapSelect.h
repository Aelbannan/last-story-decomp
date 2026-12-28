#pragma once
#ifndef NEWCAMPPARTSMAPSELECT_H
#define NEWCAMPPARTSMAPSELECT_H

#include <string.h>

#include "CharaTask.h"
#include "NewCampPartsBase.h"
#include "SelectMember.h"
#include "atn/Color.h"
#include "atn/EffFile.h"
#include "atn/EfpFile.h"
#include "atn/LH_Binary.h"
#include "atn/Matrix3x4.h"
#include "atn/Vector2.h"
#include "atn/static_vector.h"

namespace atn {
class D2A_Task;
class D3Anime;
class D3AnimeInstance;
}  // namespace atn

// sizeof 0x48C0. Creator 0x8051B924, constructor 0x8051B988, destructor 0x8051C2AC, vtable 0x80793508.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class NewCampPartsMapSelect : public NewCampPartsBase {
public:
    enum State {
        STATE_NORMAL = 0,         // the cursor moves (0x8051FD24)
        STATE_SELECT_MEMBER = 1,  // SelectMember is open
        STATE_CONFIRM = 2,        // the dialog of MenuCommonTask is open
        STATE_LEAVE = 3,          // fades out, then changes the map
        STATE_OPEN = 4,
        STATE_CLOSE = 5
    };

    enum { NAME_SIZE = 0x20, PART_NUM = 32, AREA_MAP_ID = 500, AREA_MAP_NUM = 5 };

    // Cell of a town map, sizeof 0x8.
    struct Cell {
        Cell() : mX(-1), mY(-1) {}
        int mX;  // +0x00
        int mY;  // +0x04
    };

    // Movement of one background, sizeof 0x14.
    struct Unk1914 {
        atn::Vector3 mUnk00;  // +0x00, offset
        float mUnk0C;         // +0x0C
        int mUnk10;           // +0x10
    };

    // One line of database/camp/mapSelect/map_param.csv, sizeof 0x94.
    struct Unk19D0 {
        Unk19D0() { Clear(); }
        // Inlined at 0x8052075C; the name is descriptive.
        void Clear() {
            mUnk10 = -1;
            mUnk14 = 0;
            mUnk18 = 0;
            mUnk1C = 0;
            mUnk20 = 0;
            mUnk24 = 0;
            mUnk28 = 0.0f;
        }

        int mUnk00;              // +0x00, number of the place
        int mUnk04;              // +0x04, global flag that opens the place
        int mUnk08;              // +0x08, not 0 for a battle map
        int mUnk0C;              // +0x0C, 0 to 4, decides which places are open together (0x80520DEC)
        int mUnk10;              // +0x10, board: 0 "MAIN", 1 "VOLNO", 2 "GURG"
        int mUnk14;              // +0x14, number in the name of the part
        LayoutPart* mUnk18;      // +0x18, in mUnk50
        LayoutPart* mUnk1C;      // +0x1C, in mUnkE0
        LayoutPart* mUnk20;      // +0x20, in mUnk8E0
        LayoutPart* mUnk24;      // +0x24, in mUnk10E0
        float mUnk28;            // +0x28, scale
        char mThumbnail[0x40];   // +0x2C, name of the picture
        Cell mCells[5];          // +0x6C, cells of the town map
    };

    // One place that is shown, sizeof 0x1C.
    struct Unk3ED4 {
        Unk3ED4() : mUnk00(0) {}

        Unk19D0* mUnk00;  // +0x00
        int mUnk04;       // +0x04, number of the place
        int mUnk08;       // +0x08, 0 hidden, 1 shown, 2 can be entered
        int mUnk0C;       // +0x0C, map type
        int mUnk10;       // +0x10, map number
        int mUnk14;       // +0x14, map sub number
        int mUnk18;       // +0x18, point of the map
    };

    // Numbers of the places, sizeof 0x104. Name and methods are descriptive.
    class IdList {
    public:
        IdList() { Clear(); }
        void Clear() {
            memset(mItems, 0, sizeof(mItems));
            mSize = 0;
        }
        void Add(int id) {
            mItems[mSize] = id;
            mSize++;
        }
        int GetSize() const { return mSize; }

    private:
        int mItems[64];  // +0x00
        int mSize;       // +0x100
    };

    static NewCampPartsMapSelect* SetTask(NewCampTask* parent);  // 0x8051B924, name descriptive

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

    void SetState(int state);     // 0x8051FB80, name descriptive: changes the state
    void fn_8051FD24();           // STATE_NORMAL
    void fn_8052009C();           // goes to the selected map
    int fn_805201F0(int* id);     // number of the place where the player is
    void fn_80520638();           // reads mUnk19C4
    void fn_80520B08();           // fills mUnk3ED0
    // Adds the way to another board to mUnk3ED0; inlined in 0x80520B08, the name is descriptive.
    void AddWay(int no, int sceneNo);
    int fn_80521014();            // true while the places are not ready
    void fn_805212C0();           // moves the cursor
    void fn_8052190C(int reset);  // sets the backgrounds back
    void fn_80521A04(int board);  // starts the effects at the ways to the other boards
    void UpdateClose();           // STATE_CLOSE; inlined in 0x8051F7D4, the name is descriptive
    void UpdateConfirm();         // STATE_CONFIRM; inlined in 0x8051F7D4, the name is descriptive

    // Inlined everywhere; the names are descriptive.
    Unk19D0* FindParam(int id) {
        for (unsigned int i = 0; i < mUnk19CC.size(); i++) {
            if (id == mUnk19CC[i].mUnk00) {
                return &mUnk19CC[i];
            }
        }
        return 0;
    }
    int FindPlaceIndex(int id) {
        for (unsigned int i = 0; i < mUnk3ED0.size(); i++) {
            if (id == mUnk3ED0[i].mUnk04) {
                return i;
            }
        }
        return -1;
    }
    Unk3ED4* FindPlace(int id) {
        for (unsigned int i = 0; i < mUnk3ED0.size(); i++) {
            if (id == mUnk3ED0[i].mUnk04) {
                return &mUnk3ED0[i];
            }
        }
        return 0;
    }
    Unk3ED4* FindPlace(int x, int y) {
        for (unsigned int i = 0; i < mUnk3ED0.size(); i++) {
            for (int j = 0; j < 5; j++) {
                if (mUnk3ED0[i].mUnk00 == 0 || mUnk3ED0[i].mUnk00->mCells[j].mX < 0 || mUnk3ED0[i].mUnk00->mCells[j].mY < 0) {
                    break;
                }
                if (x == mUnk3ED0[i].mUnk00->mCells[j].mX && y == mUnk3ED0[i].mUnk00->mCells[j].mY) {
                    return &mUnk3ED0[i];
                }
            }
        }
        return 0;
    }
    void SetCursor(int id) {
        mUnk19A4 = id;
        Unk19D0* param = FindParam(mUnk19A4);
        if (param != 0) {
            mUnk480C = param->mUnk18->mUnk0C.GetTranslation();
            mUnk480C -= mUnk4800;
            mUnk19B0 = mUnk19A8 = param->mUnk10;
        } else {
            mUnk480C = atn::constant::VEC3_ZERO;
        }
    }
    void ResetUnkE0() {
        ResetParts(mUnkE0);
        for (unsigned int i = 0; i < mUnk19CC.size(); i++) {
            mUnk19CC[i].mUnk1C = 0;
        }
    }
    void ResetUnk8E0() {
        ResetParts(mUnk8E0);
        for (unsigned int i = 0; i < mUnk19CC.size(); i++) {
            mUnk19CC[i].mUnk20 = 0;
        }
    }
    void ResetUnk10E0() {
        ResetParts(mUnk10E0);
        for (unsigned int i = 0; i < mUnk19CC.size(); i++) {
            mUnk19CC[i].mUnk24 = 0;
        }
    }
    static void ResetParts(LayoutPart* parts) {
        for (int i = 0; i < PART_NUM; i++) {
            LayoutPart& part = parts[i];
            part.mUnk08 = 0;
            part.mUnk0C.SetIdentity();
            part.mUnk3C = false;
        }
    }
    void DeleteSelectMember() {
        if (mUnk1908 != 0) {
            mUnk1908->DeleteTask();
            mUnk1908 = 0;
        }
    }
    void DeleteNames() {
        if (mUnk198C != 0) {
            delete[] mUnk198C;
            delete[] mUnk1990;
            mUnk198C = 0;
            mUnk1990 = 0;
        }
    }

    bool mUnkD4;                               // +0xD4, 0x8051B9DC
    bool mUnkD5;                               // +0xD5, 0x8051B9E4
    bool mUnkD6;                               // +0xD6, 0x8051B9E8
    bool mUnkD7;                               // +0xD7, 0x8051B9EC
    int mUnkD8;                                // +0xD8, 0x8051B9F0
    int mUnkDC;                                // +0xDC, zoom step, 0 to 2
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
    int mUnk190C;                              // +0x190C, number of parts in +0x1910
    boost::scoped_array<LayoutPart> mUnk1910;           // +0x1910, the backgrounds
    Unk1914 mUnk1914[6];                       // +0x1914, elements of 0x14 bytes
    PartName* mUnk198C;                        // +0x198C, owned, names of the parts in mUnk50
    char* mUnk1990;                            // +0x1990, owned, buffers of NAME_SIZE for the two names
    atn::D2A_Task* mUnk1994;                   // +0x1994, /data/d2anime/ui_cursor.d2a
    int mUnk1998;                              // +0x1998, State
    int mUnk199C;                              // +0x199C, previous State
    int mUnk19A0;                              // +0x19A0, 0x8051BB28
    int mUnk19A4;                              // +0x19A4, selected place, -1 if there is none
    int mUnk19A8;                              // +0x19A8, shown board
    unsigned char mUnk19AC[0x4];               // +0x19AC, unknown
    int mUnk19B0;                              // +0x19B0, next board
    int mUnk19B4;                              // +0x19B4, 0x8051BB34
    float mUnk19B8;                            // +0x19B8, 0x8051BB38
    float mUnk19BC;                            // +0x19BC, 0x8051BB3C
    float mUnk19C0;                            // +0x19C0, 0x8051BB40
    atn::LH_Binary mUnk19C4;                   // +0x19C4, constructed at 0x8051BB44
    atn::static_vector<Unk19D0, 64> mUnk19CC;  // +0x19CC, count and elements of 0x94 bytes
    atn::static_vector<Unk3ED4, 64> mUnk3ED0;  // +0x3ED0, count and elements of 0x1C bytes
    IdList mUnk45D4;                           // +0x45D4, filled at 0x80521078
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
    // Rotations of the effects at the ways to the other boards; debug labels "Ruri to Volno", "Volno to Ruri",
    // "Volno to Grug", "Grug to Volno" and "Volno to Volno".
    atn::Vector3 mEffectRot[AREA_MAP_NUM];     // +0x4828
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
