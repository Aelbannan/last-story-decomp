#ifndef ATN_LH_EFP_H
#define ATN_LH_EFP_H

#include "atn/LoadHandle.h"
#include "atn/LoadEfp.h"

namespace atn {

class LH_Efp : public LoadHandle {
public:
    virtual void VFunc01(const char* name);

    EfpData* fn_80473C20() const;  // 0x80473C20
};

} // namespace atn

#endif // ATN_LH_EFP_H
