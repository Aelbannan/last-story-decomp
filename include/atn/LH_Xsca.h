#ifndef ATN_LH_XSCA_H
#define ATN_LH_XSCA_H

#include "atn/LoadHandle.h"

namespace atn {

class XSCAObject;

class LH_Xsca : public LoadHandle {
public:
    virtual void VFunc01(const char* name);

    XSCAObject* GetXsca();
};

} // namespace atn

#endif // ATN_LH_XSCA_H
