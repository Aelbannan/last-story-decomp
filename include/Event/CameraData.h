#ifndef EVENT_CAMERADATA_H
#define EVENT_CAMERADATA_H

#include "Event/CommonData.h"
#include "atn/LH_Xsca.h"

namespace Event {

class CameraData : public CommonData {
public:
    virtual void load();
    virtual void release();
    virtual int check() const;

private:
    atn::LH_Xsca* mCamera;  // vtable 0x80790000
};

}  // namespace Event

#endif  // EVENT_CAMERADATA_H
