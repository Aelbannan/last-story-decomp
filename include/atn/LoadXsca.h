#ifndef ATN_LOADXSCA_H
#define ATN_LOADXSCA_H

#include "atn/LoadCore.h"

namespace atn {

// Contents of the file, sizeof 0x20. The name is descriptive.
class XscaData {
public:
    explicit XscaData(char* buffer);  // 0x805BDD20
    ~XscaData();                      // 0x805BDD78

    unsigned char mUnk00[0x20];  // +0x00
};

class LoadXsca : public LoadCore {
public:
    explicit LoadXsca(const char* name) : LoadCore(name), mXscaData(0) {}
    virtual ~LoadXsca();
    virtual void VFunc01();

    XscaData* mXscaData; // +0x5C
};

} // namespace atn

#endif // ATN_LOADXSCA_H
