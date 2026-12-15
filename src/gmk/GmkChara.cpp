#include "gmk/GmkChara.h"

extern "C" int fn_8013655C(atn::Task* task);
extern "C" void fn_80145334(atn::Task* task);
extern "C" void fn_80149A30(atn::Task* task);

namespace gmk {

bool GmkChara::Query() {
    return !fn_8013655C(this);
}

void GmkChara::LoopExecute() {
    fn_80145334(this);
}

void GmkChara::Draw() {
    fn_80149A30(this);
}

} // namespace gmk
