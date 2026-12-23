#ifndef ATN_LH_MODEL_H
#define ATN_LH_MODEL_H

#include "atn/LoadHandle.h"
#include "atn/LoadModel.h"

namespace atn {

class LH_Model : public LoadHandle {
public:
    virtual void VFunc01(const char* name);

    int fn_80475DF8() const;  // 0x80475DF8
};

} // namespace atn

#endif // ATN_LH_MODEL_H
