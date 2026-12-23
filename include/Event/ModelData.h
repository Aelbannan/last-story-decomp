#ifndef EVENT_MODELDATA_H
#define EVENT_MODELDATA_H

#include "Event/CommonData.h"

namespace atn {
class Model;
}

namespace Event {

class ModelData : public CommonData {
public:
    virtual void load();
    virtual void release();
    virtual int check() const;

private:
    int mField18;
    int mField1C;
    int mField20;
    atn::Model* mModel;
};

}  // namespace Event

#endif  // EVENT_MODELDATA_H
