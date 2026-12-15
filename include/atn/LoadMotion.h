#ifndef ATN_LOADMOTION_H
#define ATN_LOADMOTION_H

#include "atn/LoadCore.h"

namespace atn {

class LoadMotion : public LoadCore {
public:
    virtual ~LoadMotion();
    virtual void VFunc01();
};

} // namespace atn

#endif // ATN_LOADMOTION_H
