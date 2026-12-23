#ifndef ATN_LOADMOTION_H
#define ATN_LOADMOTION_H

#include "atn/LoadCore.h"

namespace atn {

class LoadMotion : public LoadCore {
public:
    explicit LoadMotion(const char* name);  // 0x80476220
    virtual ~LoadMotion();
    virtual void VFunc01();

    int mUnk5C;  // +0x5C
    int mUnk60;  // +0x60
};

} // namespace atn

#endif // ATN_LOADMOTION_H
