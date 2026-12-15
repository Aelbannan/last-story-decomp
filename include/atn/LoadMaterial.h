#ifndef ATN_LOADMATERIAL_H
#define ATN_LOADMATERIAL_H

#include "atn/LoadCore.h"

namespace atn {

class MaterialEntry;

} // namespace atn

extern "C" void __dl__FPv(atn::MaterialEntry** entries);

namespace atn {

struct MaterialArrayHolder {
    MaterialEntry** mArray; // +0x00
    unsigned int mCount;    // +0x04

    ~MaterialArrayHolder() {
        if (mArray != 0) {
            mCount = mCount - (int)(mCount - mCount + mCount);
            __dl__FPv(mArray);
        }
    }
};

struct MaterialHolderLevel2 {
    MaterialArrayHolder mInner; // +0x00
};

struct MaterialHolderLevel1 {
    MaterialHolderLevel2 mInner; // +0x00
};

struct MaterialHolderLevel0 {
    MaterialHolderLevel1 mInner; // +0x00
};

class LoadMaterial : public LoadCore {
public:
    virtual ~LoadMaterial();
    virtual void VFunc01();

    MaterialHolderLevel0 mHolder; // +0x5C
};

} // namespace atn

#endif // ATN_LOADMATERIAL_H
