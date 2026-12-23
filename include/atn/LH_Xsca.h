#ifndef ATN_LH_XSCA_H
#define ATN_LH_XSCA_H

#include "atn/LoadHandle.h"

namespace atn {

class XscaData;

class LH_Xsca : public LoadHandle {
public:
    virtual ~LH_Xsca() {}
    virtual void VFunc01(const char* name);

    XscaData* GetXsca();
};

} // namespace atn

#endif // ATN_LH_XSCA_H
