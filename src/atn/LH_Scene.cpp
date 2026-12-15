#include "atn/LH_Scene.h"

namespace atn {
class Loader;
} // namespace atn

extern "C" atn::LoadCore* fn_80477DB8(atn::Loader* loader, const char* name, int flag);
extern "C" atn::Loader* lbl_8087F518;

namespace atn {

void LH_Scene::VFunc01(const char* name) {
    Release();
    mCore = fn_80477DB8(lbl_8087F518, name, 1);
}

} // namespace atn
