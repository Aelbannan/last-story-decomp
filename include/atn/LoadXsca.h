#ifndef ATN_LOADXSCA_H
#define ATN_LOADXSCA_H

#include "atn/LoadCore.h"

namespace atn {

class XscaData {
public:
    ~XscaData();
};

class LoadXsca : public LoadCore {
public:
    virtual ~LoadXsca();
    virtual void VFunc01();

    XscaData* mXscaData; // +0x5C
};

} // namespace atn

#endif // ATN_LOADXSCA_H
