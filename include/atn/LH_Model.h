#ifndef ATN_LH_MODEL_H
#define ATN_LH_MODEL_H

#include "atn/LoadHandle.h"

namespace atn {

class LH_Model : public LoadHandle {
public:
    virtual ~LH_Model() {}
    virtual void VFunc01(const char* name);
};

} // namespace atn

#endif // ATN_LH_MODEL_H
