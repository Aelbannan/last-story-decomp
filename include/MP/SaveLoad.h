#pragma once
#ifndef MP_SAVELOAD_H
#define MP_SAVELOAD_H

#include "GameSaveData.h"
#include "atn/Task.h"
#include "atn/static_vector.h"

class GameLoadBackground;
class GameSaveBackground;
struct GameSaveData;

namespace MP {

// sizeof 0x378. Creator 0x80502100, constructor 0x80502154, destructor 0x80502368, vtable 0x80792AA8.
// A member typed int that is only cleared or tested may be a pointer or a flag; addresses name one access.
class SaveLoad : public atn::Task {
public:
    // sizeof 0x10.
    struct Unk68 {
        int mUnk00;  // +0x00, 0x8050221C
        int mUnk04;  // +0x04, 0x805021BC
        int mUnk08;  // +0x08, 0x805021C0
        int mUnk0C;  // +0x0C, 0x805021C4
    };

    explicit SaveLoad(atn::Task* parent);
    virtual ~SaveLoad();         // slot 0, 0x80502368
    virtual void LoopExecute();  // slot 2, 0x80502460

    GameSaveData* GetSaveData() const { return mUnk48; }  // 0x804D610C

    GameSaveData* mUnk48;                  // +0x48, 0x80502198
    int mUnk4C;                            // +0x4C, 0x8050219C
    int mUnk50;                            // +0x50, 0x805021A0
    int mUnk54;                            // +0x54, 0x805021A4
    GameLoadBackground* mUnk58;            // +0x58, 0x805021A8
    GameSaveBackground* mUnk5C;            // +0x5C, 0x805021AC
    int mUnk60;                            // +0x60, 0x805021B0
    atn::static_vector<Unk68, 48> mUnk64;  // +0x64, count and elements of 0x10 bytes
    int mUnk368;                           // +0x368, 0x805022EC
    int mUnk36C;                           // +0x36C, 0x805022FC
    int mUnk370;                           // +0x370, 0x80502304
    unsigned char mUnk374[0x4];            // +0x374, unknown
};

}  // namespace MP

#endif  // MP_SAVELOAD_H
