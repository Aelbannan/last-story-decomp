#ifndef ATN_D2A_LINE_H
#define ATN_D2A_LINE_H

#include "atn/D2A_Common.h"

namespace atn {

class D2A_Line : public D2A_Common {
public:
    virtual ~D2A_Line();
    virtual void Draw();
};

} // namespace atn

#endif // ATN_D2A_LINE_H
