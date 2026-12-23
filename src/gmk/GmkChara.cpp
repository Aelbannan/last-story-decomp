#include "gmk/GmkChara.h"


namespace gmk {

bool GmkChara::Query() {
    return !IsLoading();
}

void GmkChara::LoopExecute() {
    Update();
}

void GmkChara::Draw() {
    DrawRegister();
}

} // namespace gmk
