#include "gmk/GmkChara.h"


namespace gmk {

bool GmkChara::Query() {
    return !fn_8013655C();
}

void GmkChara::LoopExecute() {
    fn_80145334();
}

void GmkChara::Draw() {
    fn_80149A30();
}

} // namespace gmk
