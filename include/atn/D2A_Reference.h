#ifndef ATN_D2A_REFERENCE_H
#define ATN_D2A_REFERENCE_H

#include "atn/D2A_Common.h"
#include "atn/SimpleArray.h"

namespace atn {

class D2A_Reference : public D2A_Common {
public:
    virtual ~D2A_Reference();
    virtual void Draw();

    SimpleArray<unsigned char> mUnk12C; // +0x12C, element type unknown (no constructor)
};

} // namespace atn

#endif // ATN_D2A_REFERENCE_H
