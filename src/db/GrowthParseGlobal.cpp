// Auto-generated scaffold for db::GrowthParseGlobal
// vtable: 0x80783098
#include "db/GrowthParseGlobal.h"

static const char lbl_8073F940[] = "Level";
extern "C" db::GrowthParseNode* fn_800A68D4(db::GrowthParseGlobal* obj);
extern "C" db::GrowthParseNode* fn_800A686C(db::GrowthParseGlobal* obj);
extern "C" void fn_800A5D6C(db::GrowthParseGlobal* obj, s32 flag);
extern "C" s32 fn_80682428(const char* lhs, const char* rhs);
extern "C" f32 fn_800DC288(const char* text);

namespace db {

GrowthParseGlobal::~GrowthParseGlobal() {
    fn_800A5D6C(this, 0);
}

GrowthParseNode* GrowthParseGlobal::vfunc1(const char* name) {
    if (fn_80682428(name, lbl_8073F940) == 0) {
        GrowthParseNode* node = fn_800A68D4(this);
        node->intValue = defaultValue;
        return node;
    }
    GrowthParseNode* node = fn_800A686C(this);
    node->floatValue = fn_800DC288(name);
    return node;
}

}  // namespace db
