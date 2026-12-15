#ifndef EVENT_MODELDATA_H
#define EVENT_MODELDATA_H

#include "Event/CommonDataW4.h"

namespace Event {

struct ModelObj : ResourceBase {
    char mPad[0x3C8];
};

class ModelData : public CommonData {
public:
    virtual void Load();
    virtual void Release();
    virtual int IsLoaded() const;

private:
    int mField18;
    int mField1C;
    int mField20;
    ModelObj* mModel;
};

}  // namespace Event

#endif  // EVENT_MODELDATA_H
