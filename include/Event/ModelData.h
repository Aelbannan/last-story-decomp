#ifndef EVENT_MODELDATA_H
#define EVENT_MODELDATA_H

#include "Event/CommonData.h"

namespace atn {
class Model;
}

namespace Event {

class ModelData : public CommonData {
public:
    ModelData(Sequence* owner, const char* name, int id) : CommonData(owner, name, id), mModel(0) {}

    virtual void load();
    virtual void release();
    virtual int check() const;

    atn::Model* GetModel() const { return mModel; }  // inlined at 0x8000E6B0, the name is descriptive
    void SetUnk18(const String& text) { mUnk18 = text; }  // inlined at 0x80578E1C

private:
    String mUnk18;       // +0x18: string of the chunk MDMA
    atn::Model* mModel;  // +0x24
};

}  // namespace Event

#endif  // EVENT_MODELDATA_H
