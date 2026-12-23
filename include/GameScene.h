#pragma once
#ifndef GAMESCENE_H
#define GAMESCENE_H

#include "atn/LH_Binary.h"
#include "atn/SimpleArray.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/static_vector.h"

class CharaTask;
class GameEventScript;
class MapTask;
struct GameMessage;

// sizeof 0x9B8. Creator 0x803BEBAC, constructor 0x803BEC40, destructor 0x803BF9D4, vtable 0x8078BC48.
// The method and nested type names are from LastWorld_tools.rso, except Point.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class GameScene : public atn::Task {
public:
    // sizeof 0x28.
    struct Point {
        int mId;                     // +0x00
        atn::Vector3 mPosition;      // +0x04
        float mUnk10;                // +0x10
        float mRotationY;            // +0x14, y of the start rotation (0x8036FF8C)
        unsigned char mUnk18[0x10];  // +0x18, unknown
    };

    // Element that 0x803C1560 searches, sizeof 0x30. The type name is unknown.
    struct Unk98 {
        const atn::Vector3& GetPosition() const { return mPosition; }
        int GetUnk10() const { return mUnk10; }

        int mUnk00;                  // +0x00
        atn::Vector3 mPosition;      // +0x04
        int mUnk10;                  // +0x10
        float mRadius;               // +0x14, 0x801285E4
        unsigned char mUnk18[0x14];  // +0x18, unknown
        int mUnk2C;                  // +0x2C, 0 if the point cannot be used (0x801254D4)
    };

    // sizeof 0x08 (0x80128588 and the index at 0x80310654): for one point, the next point on the way to every other
    // point, as runs of the same number. The names are descriptive.
    struct UnkA0 {
        struct Run {
            unsigned short mLength;  // +0x00
            unsigned short mNo;      // +0x02
        };

        unsigned short fn_803CD958(int no) const;  // next point on the way to the point no

        unsigned short mUnk00;  // +0x00
        unsigned short mCount;  // +0x02
        Run* mRuns;             // +0x04
    };

    // Point to hide at, sizeof 0x40 (0x801253F4). The type name is unknown.
    struct UnkAC {
        int mUnk00;                  // +0x00
        atn::Vector3 mPosition;      // +0x04
        unsigned char mUnk10[0x28];  // +0x10, unknown
        int mUnk38;                  // +0x38, 0 if the point cannot be used (0x80125540)
        int mUnk3C;                  // +0x3C, 1 while a character is on the way to it (0x801287C8)
    };

    // Point that characters look at, sizeof 0x40 (0x80175B18). The type name is unknown.
    struct UnkFC {
        int mId;                     // +0x00
        atn::Vector3 mPosition;      // +0x04
        float mUnk10;                // +0x10
        float mRadius;               // +0x14
        int mPriority;               // +0x18, the highest one near the character wins
        unsigned char mUnk1C[0x1C];  // +0x1C, unknown
        int mEnable;                 // +0x38
        int mLinkId;                 // +0x3C, id of the point to look at instead of this one
    };

    // Start point of a character, sizeof 0x148 (0x8011CAE4). The type name is unknown.
    struct Unk80 {
        ~Unk80();  // 0x803BF824

        int mId;                       // +0x000, compared with CharaTask::mUnk58
        atn::Vector3 mPosition;        // +0x004
        float mUnk10;                  // +0x010
        float mRotationY;              // +0x014
        unsigned char mUnk18[0x128];   // +0x018, unknown
        atn::LH_Binary mUnk140;        // +0x140, the size and the pointer that the destructor frees
    };


    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk88;
    struct Unk90;
    struct UnkB4;
    struct UnkBC;
    struct UnkC4;
    struct UnkCC;
    struct UnkD4;
    struct UnkDC;
    struct UnkE4;
    struct UnkEC;
    struct UnkF4;
    struct Unk104;
    struct Unk10C;
    struct Unk114;
    struct Unk11C;
    struct Unk124;
    struct Unk140;
    struct Unk144;
    struct Unk148;
    struct Unk150;
    struct Unk158;
    struct Unk160;
    struct Unk168;
    struct Unk170;
    struct Unk178;
    struct Unk180;
    struct Unk188;
    struct Unk994;

    // sizeof 0x08.
    struct ComEvFreezeParam {
        unsigned char mUnk00[8];  // +0x00, unknown
    };

    GameScene(atn::Task* parent, int map, int sub, int point);
    virtual ~GameScene();        // slot 0, 0x803BF9D4
    virtual bool Query();        // slot 1, 0x803C01C0
    virtual void LoopExecute();  // slot 2, 0x803C1950
    virtual void Draw();         // slot 3, 0x803C221C

    static GameScene* SetTask(atn::Task* parent, int map, int sub, int point);  // 0x803BEBAC
    // Inlined in 0x80183618. The name is descriptive.
    GameMessage* fn_803CC6B4(int id);  // 0x803CC6B4: text of the scene, from the number 10000 of the game
    const Point* FindPoint(int id) const {
        for (unsigned int i = 0; i < mPoints.size(); i++) {
            if (id == mPoints[i].mId) {
                return &mPoints[i];
            }
        }
        return 0;
    }
    // Inlined at 0x8026FCC8, compares the first member; the name is descriptive.
    const Unk98* FindUnk98(int id) const {
        for (unsigned int i = 0; i < mUnk98.size(); i++) {
            if (id == mUnk98[i].mUnk00) {
                return &mUnk98[i];
            }
        }
        return 0;
    }

    // Inlined at 0x80175F14; the name is descriptive.
    const UnkFC* FindUnkFC(int id) const {
        for (unsigned int i = 0; i < mUnkFC.size(); i++) {
            if (id == mUnkFC[i].mId) {
                return &mUnkFC[i];
            }
        }
        return 0;
    }

    // GetMap is named in LastWorld_tools.rso.
    MapTask* GetMap() const { return mMap; }

    // Point of +0x98 by its number, which starts at 1. Weak at 0x8030C190.
    const Unk98* fn_8030C190(int no) const { return &mUnk98[no - 1]; }
    // Can the character climb what is in front of position (0x803CC198 with half its radius)?
    int fn_803CC198(const atn::Vector3& position, const atn::Vector3& direction, const CharaTask* chara);
    int fn_803CC3BC(const atn::Vector3& position, const atn::Vector3& direction, const CharaTask* chara);
    int fn_803C1840(int id) const;  // 0x803C1840: the same for the points of +0xAC
    int fn_803C17FC(int id) const;  // 0x803C17FC: number of the point of +0x98 with this id, 0 if there is none

    atn::Vector3 fn_803C11A4(int no) const;  // position of a point of +0x98
    int fn_803C1560(const atn::Vector3& position, int a, int b, int c, float d, int e);  // nearest point of +0x98
    // Next point on the way from one point to another one, 0 if there is none. The name is descriptive.
    int GetNextPoint(int from, int to) const;

    void fn_803CC718(const atn::Task* chara, int a);  // stores a in the entry of mUnkDC with that character

    int mUnk48;                                         // +0x48, 0x803BEC88
    atn::LH_Binary mUnk4C[3];                           // +0x4C, array built at 0x803BEC98, 0x8-byte elements
    MapTask* mMap;                                      // +0x64, 0x803BF634
    int mUnk68;                                         // +0x68, 0x803BECA0
    int mUnk6C;                                         // +0x6C, 0x803BECA8
    int mDefaultPointId;                                // +0x70, default point id
    int mUnk74;                                         // +0x74, 0x803BECB0
    atn::SimpleArray<Point> mPoints;                    // +0x78, destroyed at 0x803C013C
    atn::SimpleArray<Unk80> mUnk80;                     // +0x80, freed at 0x803C0110, elements destroyed by 0x803BF824
    atn::SimpleArray<Unk80> mUnk88;                     // +0x88, freed at 0x803C00E4, elements destroyed by 0x803BF824
    atn::SimpleArray<Unk80> mUnk90;                     // +0x90, freed at 0x803C00B8, elements destroyed by 0x803BF824
    atn::SimpleArray<Unk98> mUnk98;                     // +0x98, freed at 0x803C008C
    atn::SimpleArray<UnkA0> mUnkA0;                     // +0xA0, freed at 0x803C0060, elements destroyed by 0x803BF898
    int mUnkA8;                                         // +0xA8, 0x803BECE4
    atn::SimpleArray<UnkAC> mUnkAC;                     // +0xAC, freed at 0x803C0034
    atn::SimpleArray<UnkB4> mUnkB4;                     // +0xB4, freed at 0x803C0008
    atn::SimpleArray<UnkBC> mUnkBC;                     // +0xBC, freed at 0x803BFFE4
    atn::SimpleArray<UnkC4> mUnkC4;                     // +0xC4, freed at 0x803BFFB8
    atn::SimpleArray<UnkCC> mUnkCC;                     // +0xCC, freed at 0x803BFF94
    atn::SimpleArray<UnkD4> mUnkD4;                     // +0xD4, freed at 0x803BFF68
    atn::SimpleArray<UnkDC> mUnkDC;                     // +0xDC, freed at 0x803BFF3C
    atn::SimpleArray<UnkE4> mUnkE4;                     // +0xE4, freed at 0x803BFF10, elements destroyed by 0x803BF8EC
    atn::SimpleArray<UnkEC> mUnkEC;                     // +0xEC, freed at 0x803BFEE4, elements destroyed by 0x803BF960
    atn::SimpleArray<UnkF4> mUnkF4;                     // +0xF4, freed at 0x803BFEB8
    atn::SimpleArray<UnkFC> mUnkFC;                     // +0xFC, freed at 0x803BFE8C
    atn::SimpleArray<Unk104> mUnk104;                   // +0x104, freed at 0x803BFE60
    atn::SimpleArray<Unk10C> mUnk10C;                   // +0x10C, freed at 0x803BFE34
    atn::SimpleArray<Unk114> mUnk114;                   // +0x114, freed at 0x803BFE08
    atn::SimpleArray<Unk11C> mUnk11C;                   // +0x11C, freed at 0x803BFDE4
    atn::SimpleArray<Unk124> mUnk124;                   // +0x124, freed at 0x803BFDB8, elements destroyed by 0x80366364
    atn::LH_Binary mUnk12C;                             // +0x12C, constructed at 0x803BED68
    GameEventScript* mEventScript;                      // +0x134, 0x803BF47C
    int mUnk138;                                        // +0x138, 0x803BED94
    float mUnk13C;                                      // +0x13C, 0x803BEDA0
    Unk140* mUnk140;                                    // +0x140, 0x803BEDA4
    Unk144* mUnk144;                                    // +0x144, 0x803BEDA8
    atn::SimpleArray<Unk148> mUnk148;                   // +0x148, freed at 0x803BFD7C
    atn::SimpleArray<Unk150> mUnk150;                   // +0x150, freed at 0x803BFD58
    atn::SimpleArray<Unk158> mUnk158;                   // +0x158, freed at 0x803BFD2C
    atn::SimpleArray<Unk160> mUnk160;                   // +0x160, freed at 0x803BFD00
    atn::SimpleArray<Unk168> mUnk168;                   // +0x168, freed at 0x803BFCD4
    atn::SimpleArray<Unk170> mUnk170;                   // +0x170, freed at 0x803BFCA8
    atn::SimpleArray<Unk178> mUnk178;                   // +0x178, freed at 0x803BFC7C
    atn::SimpleArray<Unk180> mUnk180;                   // +0x180, freed at 0x803BFC58
    atn::SimpleArray<Unk188> mUnk188;                   // +0x188, freed at 0x803BFC34
    atn::static_vector<ComEvFreezeParam, 256> mUnk190;  // +0x190, count cleared at 0x803BEDF4; element type from LastWorld_tools.rso
    Unk994* mUnk994;                                    // +0x994, counted reference to a loaded file, released by 0x80470528
    Unk994* mUnk998[6];                                 // +0x998, counted references, elements destroyed by 0x80117E34
    int mUnk9B0;                                        // +0x9B0, 0x803BEE00
    unsigned char mUnk9B4[0x4];                         // +0x9B4, unknown
};

extern "C" unsigned short fn_803CD958(const GameScene::UnkA0* route, int point);

// Inlined in 0x8028AFD8.
inline int GameScene::GetNextPoint(int from, int to) const {
    return fn_803CD958(&mUnkA0[from - 1], to - 1);
}

#endif  // GAMESCENE_H
