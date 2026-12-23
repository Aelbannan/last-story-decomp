#ifndef EVENT_CAMERADATA_H
#define EVENT_CAMERADATA_H

#include "Event/CommonDataW4.h"
#include "atn/LH_Xsca.h"

namespace Event {

class CameraData : public CommonData {
public:
    virtual void Load();
    virtual void Release();
    virtual int IsLoaded() const;

private:
    atn::LH_Xsca* mCamera;  // vtable 0x80790000
};

}  // namespace Event

#endif  // EVENT_CAMERADATA_H
