#include "atn/Sound3dEngine.h"

extern "C" {
void fn_807157D0(atn::Sound3dEngine* engine);
}  // extern "C"

extern "C" char lbl_807795C0[];
extern "C" atn::Sound3dEngine* fn_800CAD9C(atn::Sound3dEngine* engine) {
    fn_807157D0(engine);
    ((char**)engine)[0] = lbl_807795C0;
    engine->mField14 = 0;
    engine->mField18 = 0;
    return engine;
}

namespace nw4r {
namespace snd {

Sound3DEngine::~Sound3DEngine() {}

}  // namespace snd
}  // namespace nw4r

namespace atn {

Sound3dEngine::~Sound3dEngine() {}

}  // namespace atn
