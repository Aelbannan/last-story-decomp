#pragma once
#ifndef MP_CHARA_H
#define MP_CHARA_H

#include "EnemyTask.h"

namespace MP {

// Character that is controlled by another console. The only instance is that for EnemyTask, created in 0x804DE888
// with the constructor inlined: sizeof 0x14B8, vtable 0x80791570.
template <typename T>
class Chara : public T {
public:
    virtual ~Chara() {}          // slot 0, 0x804FC52C
    virtual bool Query();        // slot 1, 0x804FC584
    virtual void LoopExecute();  // slot 2, 0x804FC5AC
    virtual void Draw();         // slot 3, 0x804FC7E0

private:
    int mUnk14B0;  // +0x14B0: 0, 1 after the first LoopExecute
    int mUnk14B4;  // +0x14B4: 0
};

}  // namespace MP

#endif  // MP_CHARA_H
