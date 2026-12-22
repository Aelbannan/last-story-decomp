#ifndef ATN_LOADMODEL_H
#define ATN_LOADMODEL_H

#include "atn/LoadCore.h"
#include "atn/SimpleArray.h"

namespace atn {

class LoadModel : public LoadCore {
public:
    // Element of mUnk68. It has a constructor, which shows in the array header; its size is unknown.
    struct Unk68 {
        Unk68() {}

        int mUnk00;  // +0x00
    };

    virtual ~LoadModel();
    virtual void VFunc01();

    unsigned char mPad5C[0x0C];          // +0x5C
    SimpleArray<Unk68> mUnk68;           // +0x68
    SimpleArray<unsigned char> mUnk70;   // +0x70, element type unknown
    unsigned int mPad78;                 // +0x78
    SimpleArray<int> mUnk7C;             // +0x7C, indexes released in the GraphicsDevice (0x80076F88)
    SimpleArray<unsigned char> mUnk84;   // +0x84, element type unknown
};

} // namespace atn

#endif // ATN_LOADMODEL_H
