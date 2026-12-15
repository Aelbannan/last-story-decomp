#ifndef ATN_D2A_FRAME_H
#define ATN_D2A_FRAME_H

#include "atn/D2A_Common.h"

namespace atn {

class D2A_Frame : public D2A_Common {
public:
    virtual ~D2A_Frame();
    virtual void Draw();
};

} // namespace atn

#endif // ATN_D2A_FRAME_H
