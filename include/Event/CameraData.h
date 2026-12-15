#ifndef EVENT_CAMERADATA_H
#define EVENT_CAMERADATA_H

#include "Event/CommonDataW4.h"

namespace Event {

struct CameraObj : ResourceBase {
    CameraObj() {}
    virtual void Load(const char* name);
};


class CameraData : public CommonData {
public:
    virtual void Load();
    virtual void Release();
    virtual int IsLoaded() const;

private:
    CameraObj* mCamera;
};

}  // namespace Event

#endif  // EVENT_CAMERADATA_H
