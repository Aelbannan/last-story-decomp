#ifndef ATN_LH_BINARY_H
#define ATN_LH_BINARY_H

#include "atn/LoadHandle.h"

namespace atn {

class LH_Binary : public LoadHandle {
public:
    virtual ~LH_Binary() {}
    virtual void VFunc01(const char* name);

    char* GetBuffer();
    unsigned int GetSize() const;
};

} // namespace atn

#endif // ATN_LH_BINARY_H
