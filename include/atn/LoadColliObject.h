#ifndef ATN_LOADCOLLIOBJECT_H
#define ATN_LOADCOLLIOBJECT_H

#include "atn/LoadCore.h"
#include "atn/Sphere.h"

namespace atn {

struct ColliNode;
struct ColliObjectData;
class Matrix3x4;

class LoadColliObject : public LoadCore {
public:
    explicit LoadColliObject(const char* name) : LoadCore(name), mObjectData(0) {
        mBound.mCenter.x = 0.0f;
        mBound.mCenter.y = 0.0f;
        mBound.mCenter.z = 0.0f;
        mBound.mRadius = 0.0f;
    }
    virtual ~LoadColliObject();
    virtual void VFunc01();

private:
    // 0x80472424: extends the bounding sphere by the nodes and their children
    void fn_80472424(const ColliNode* node, const Matrix3x4& matrix, const Vector3& scale);

public:

    ColliObjectData* mObjectData;  // +0x5C
    Sphere mBound;                 // +0x60: calculated by 0x80472424
};

} // namespace atn

#endif // ATN_LOADCOLLIOBJECT_H
