#ifndef ATN_D2A_DATA_H
#define ATN_D2A_DATA_H

#include "atn/D2A_Common.h"

namespace atn {

struct D2A_DataAnim {
    unsigned char mPad00[4]; // +0x00
    int mField04;            // +0x04
    float mField08;          // +0x08
    float mField0C;          // +0x0C
};

struct D2A_DataChildren {
    unsigned int mCount;      // +0x00
    unsigned int mCapacity;   // +0x04
    D2A_Common** mPtr;        // +0x08
};

class D2A_Data {
public:
    virtual ~D2A_Data();
    virtual void Update();
    virtual void Draw();
    virtual void Release();

private:
    D2A_DataChildren mChildren;   // +0x04
    unsigned char mPad10[0x78];   // +0x10
    unsigned int mCount88;        // +0x88
    D2A_DataAnim* mAnims;         // +0x8C
    unsigned int mField90;        // +0x90
    unsigned int mField94;        // +0x94
    unsigned int mField98;        // +0x98
};

} // namespace atn

#endif // ATN_D2A_DATA_H
