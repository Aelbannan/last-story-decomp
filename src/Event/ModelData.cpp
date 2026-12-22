#include "Event/ModelData.h"

extern "C" Event::ModelObj* __nw__FUl9MemoryTagPCcPCci(unsigned int, int, const char*, const char*, int);
extern "C" Event::ModelObj* fn_80096E94(Event::ModelObj*, int, int);
extern "C" void fn_8008AD4C(Event::ModelObj*, const char*, int);
namespace atn {
class Task;
}
namespace gmk {
int CheckEffectActive(atn::Task* obj);
}

extern const char lbl_8073E780[];

namespace Event {

void ModelData::Load() {
    ModelObj* obj = __nw__FUl9MemoryTagPCcPCci(0x3D0, 4, lbl_8073E780, lbl_8073E780, 0);
    if (obj != 0) {
        obj = fn_80096E94(obj, 0x100, 0x28);
    }
    mModel = obj;
    fn_8008AD4C(obj, GetName(), 0);
}

void ModelData::Release() {
    if (mModel != 0) {
        delete mModel;
        mModel = 0;
    }
}

int ModelData::IsLoaded() const {
    return gmk::CheckEffectActive((atn::Task*)mModel) == 0;
}

}  // namespace Event
