#ifndef ATN_D2A_REFERENCE_H
#define ATN_D2A_REFERENCE_H

#include "atn/D2A_Common.h"


namespace atn {

struct D2AReferencePart {
    int mField00;                    // +0x00
    Event::PoseExtraOwner* mExtra;   // +0x04

    ~D2AReferencePart() {
        if (mExtra != 0) {
            mExtra->ReleaseExtra();
        }
        mExtra = 0;
        mField00 = 0;
    }
};

class D2A_Reference : public D2A_Common {
public:
    virtual ~D2A_Reference();
    virtual void Draw();

    D2AReferencePart mPart; // +0x12C
};

} // namespace atn

#endif // ATN_D2A_REFERENCE_H
