#ifndef ATN_LOADCOLLIOBJECT_H
#define ATN_LOADCOLLIOBJECT_H

#include "atn/LoadCore.h"

namespace atn {

struct ColliObjectData;

class LoadColliObject : public LoadCore {
public:
    virtual ~LoadColliObject();
    virtual void VFunc01();

    ColliObjectData* mObjectData; // +0x5C
};

} // namespace atn

#endif // ATN_LOADCOLLIOBJECT_H
