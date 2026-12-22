#ifndef ATN_LH_EFP_H
#define ATN_LH_EFP_H

#include "atn/LoadHandle.h"

namespace atn {

class LH_Efp : public LoadHandle {
public:
    virtual ~LH_Efp() {}
    virtual void VFunc01(const char* name);
};

} // namespace atn

#endif // ATN_LH_EFP_H
