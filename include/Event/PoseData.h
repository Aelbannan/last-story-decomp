#ifndef EVENT_POSEDATA_H
#define EVENT_POSEDATA_H

#include "Event/CommonData.h"
#include "atn/LH_Binary.h"
#include "atn/ModelNodeVariation.h"
#include "atn/SimpleVector.h"

namespace Event {

class PoseData : public CommonData {
public:
    PoseData(Sequence* owner, const char* name, int id) : CommonData(owner, name, id), mPose(0), mField1C(0) {}

    virtual void load();
    virtual void release();
    virtual int check() const;

    // Reads the elements from the loaded file, once. Called at 0x80540624.
    void fn_80204230();

    const atn::SimpleVector<atn::ModelNodeVariation>& GetElements() const { return *mField1C; }

private:
    atn::LH_Binary* mPose;  // vtable 0x8078FBB0
    atn::SimpleVector<atn::ModelNodeVariation>* mField1C;
};

}  // namespace Event

#endif  // EVENT_POSEDATA_H
