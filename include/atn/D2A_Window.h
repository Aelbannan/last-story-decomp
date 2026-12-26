#ifndef ATN_D2A_WINDOW_H
#define ATN_D2A_WINDOW_H

#include "atn/D2A_Common.h"

namespace atn {

struct D2AWindowResource;

class D2A_Window : public D2A_Common {
public:
    D2A_Window(D2A_Data* data, int index);  // 0x801FF1B8
    virtual ~D2A_Window();
    virtual void Draw();

    D2AWindowResource* mResource; // +0x12C
    float mField130;              // +0x130
    float mField134;              // +0x134
    float mField138;              // +0x138
    float mField13C;              // +0x13C
};

} // namespace atn

#endif // ATN_D2A_WINDOW_H
