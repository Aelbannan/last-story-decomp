#ifndef ATN_LH_COLLIOBJECT_H
#define ATN_LH_COLLIOBJECT_H

#include "atn/LoadHandle.h"
#include "atn/LoadCore.h"

namespace atn {

struct ColliObjectData;
class Sphere;

class LH_ColliObject : public LoadHandle {
public:
    virtual void LoadRequest(const char* name);

    ColliObjectData* fn_80472A34() const;  // 0x80472A34
    Sphere* fn_80472C90() const;  // 0x80472C90: the bounding sphere
};

} // namespace atn

#endif // ATN_LH_COLLIOBJECT_H
