#ifndef ATN_LH_EFP_H
#define ATN_LH_EFP_H

#include "atn/LoadHandle.h"

namespace atn {

class EfpData;

class LH_Efp : public LoadHandle {
public:
    virtual void LoadRequest(const char* name);

    EfpData* fn_80473C20() const;  // 0x80473C20
};

} // namespace atn

#endif // ATN_LH_EFP_H
