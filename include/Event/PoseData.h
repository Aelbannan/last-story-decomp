#ifndef EVENT_POSEDATA_H
#define EVENT_POSEDATA_H

#include "Event/CommonDataW4.h"

namespace Event {

struct PoseObj : ResourceBase {
    PoseObj() {}
    virtual void Load(const char* name);
};


struct PoseExtraPad {
    char mPad[0x10];
};

struct PoseExtraBase {
    int mField00;
};

struct PoseExtraOwner : PoseExtraPad, PoseExtraBase {
    void ReleaseExtra();
};

struct PoseExtra {
    char mPad0[8];
    PoseExtraBase* mField08;
};

class PoseData : public CommonData {
public:
    virtual void Load();
    virtual void Release();
    virtual int IsLoaded();

private:
    PoseObj* mPose;
    PoseExtra* mField1C;
};

}  // namespace Event

#endif  // EVENT_POSEDATA_H
