#pragma once
#ifndef GAMEEVENTSCRIPT_H
#define GAMEEVENTSCRIPT_H

#include "atn/LH_Binary.h"
#include "atn/SimpleArray.h"
#include "atn/Task.h"
#include "std/vector.h"

class GameScene;

// sizeof 0x390. Creator 0x80393610, constructor 0x803936A4, destructor 0x80394320, vtable 0x8078B128.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class GameEventScript : public atn::Task {
public:
    struct Script;  // one script of the file, returned by 0x8039CC24; the name is descriptive

    // Reached only through a pointer or stored in a list; real types unknown.
    struct Unk80;
    struct Unk88;
    struct Unk90;
    struct UnkD4;
    struct UnkF4;
    struct UnkFC {  // one for every EventBox of the scene, sizeof 0xC
        int mUnk00;                // +0x00, negative while the box is off (0x803C221C)
        unsigned char mUnk04[8];   // +0x04, unknown
    };
    struct Unk104;
    struct Unk10C {  // one for every EventSphere of the scene, sizeof 0xC
        int mUnk00;                // +0x00, like UnkFC
        unsigned char mUnk04[8];   // +0x04, unknown
    };
    struct Unk114;
    struct Unk11C;
    struct Unk124;
    struct Unk12C;
    struct Unk13C;
    struct Unk144;
    struct Unk14C;
    struct Unk354;
    struct Unk35C;
    struct Unk364;
    struct Unk36C;
    struct Unk374;
    struct Unk384;

    GameEventScript(GameScene* scene, const char* name, int arg2, int arg3);  // the first argument is also kept in +0x88
    virtual ~GameEventScript();  // slot 0, 0x80394320
    virtual bool Query();        // slot 1, 0x80394BA4
    virtual void LoopExecute();  // slot 2, 0x80398704
    virtual void Draw();         // slot 3, 0x8039BC6C

    void fn_803AB37C(CharaTask* chara);  // 0x803AB37C

    atn::LH_Binary mUnk48[3];          // +0x48, array built at 0x803936F4, 0x8-byte elements
    int mUnk60;                        // +0x60, 0x80393708
    int mUnk64[3];                     // +0x64, indexed at 0x803959B0; length up to the next known member
    int mUnk70[4];                     // +0x70, indexed at 0x8039BDF4; length up to the next known member
    Unk80* mUnk80;                     // +0x80, 0x8039371C
    int mUnk84;                        // +0x84, 0x80393720
    Unk88* mUnk88;                     // +0x88, 0x80393724
    int mUnk8C;                        // +0x8C, 0x80393728
    Unk90* mUnk90;                     // +0x90, 0x8039D0B0
    int mUnk94;                        // +0x94, 0x8039CFA8
    int mUnk98;                        // +0x98, 0x80399164
    int mUnk9C;                        // +0x9C, 0x8039372C
    int mUnkA0;                        // +0xA0, 0x80393730
    int mUnkA4;                        // +0xA4, 0x80393734
    unsigned char mUnkA8[0x8];         // +0xA8, unknown
    int mUnkB0;                        // +0xB0, 0x803990F4
    int mUnkB4;                        // +0xB4, set by 0x803CCC70
    unsigned char mUnkB8[0x18];        // +0xB8, unknown
    int mUnkD0;                        // +0xD0, 0x80393738
    UnkD4* mUnkD4;                     // +0xD4, 0x8039373C
    int mUnkD8;                        // +0xD8, 0x80393740
    int mUnkDC;                        // +0xDC, 0x80393744
    int mUnkE0;                        // +0xE0, 0x80393748
    int mUnkE4;                        // +0xE4, 0x8039374C
    int mUnkE8;                        // +0xE8, 0x80393750
    int mUnkEC;                        // +0xEC, 0x80393754
    int mUnkF0;                        // +0xF0, 0x80393758
    UnkF4* mUnkF4;                     // +0xF4, 0x8039375C
    int mUnkF8;                        // +0xF8, 0x80393760
    atn::SimpleArray<UnkFC> mUnkFC;    // +0xFC, freed at 0x803949F0
    atn::SimpleArray<Unk104> mUnk104;  // +0x104, freed at 0x803949C4, elements destroyed by 0x800594DC
    atn::SimpleArray<Unk10C> mUnk10C;  // +0x10C, freed at 0x80394998
    atn::SimpleArray<Unk114> mUnk114;  // +0x114, freed at 0x8039496C
    atn::SimpleArray<Unk11C> mUnk11C;  // +0x11C, freed at 0x80394940
    atn::SimpleArray<Unk124> mUnk124;  // +0x124, freed at 0x80394914
    std::vector<Unk12C> mUnk12C;       // +0x12C, destroyed at 0x80394908, element type unknown (stride 0x14)
    int mUnk138;                       // +0x138, 0x803937A0
    Unk13C* mUnk13C;                   // +0x13C, 0x803937A4
    int mUnk140;                       // +0x140, 0x803937A8
    atn::SimpleArray<Unk144> mUnk144;  // +0x144, freed at 0x80394778, elements destroyed by 0x801360D8
    atn::SimpleArray<Unk14C> mUnk14C;  // +0x14C, freed at 0x8039474C, elements destroyed by 0x801360D8
    unsigned char mUnk154[0x200];      // +0x154, unknown; +0x154: address passed to memset at 0x80393BD0
    atn::SimpleArray<Unk354> mUnk354;  // +0x354, freed at 0x80394720
    atn::SimpleArray<Unk35C> mUnk35C;  // +0x35C, freed at 0x803946F4
    atn::SimpleArray<Unk364> mUnk364;  // +0x364, freed at 0x803946C8
    atn::SimpleArray<Unk36C> mUnk36C;  // +0x36C, freed at 0x8039469C
    atn::SimpleArray<Unk374> mUnk374;  // +0x374, freed at 0x80394670
    int mUnk37C;                       // +0x37C, 0x803937E4
    int mUnk380;                       // +0x380, 0x803937E8
    std::vector<Unk384> mUnk384;       // +0x384, destroyed at 0x80394664, element type unknown
};

#endif  // GAMEEVENTSCRIPT_H
