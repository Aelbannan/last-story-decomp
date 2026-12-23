// Auto-generated scaffold for db::GrowthParseGlobal
// vtable: 0x80783098
#include "db/GrowthParseGlobal.h"
#include "db/Growth.h"

#include "atn/StringUtil.h"

static const char lbl_8073F940[] = "Level";
extern "C" db::GrowthParseNode* fn_800A68D4(db::GrowthParseGlobal* obj);
extern "C" db::GrowthParseNode* fn_800A686C(db::GrowthParseGlobal* obj);
extern "C" void fn_800A5D6C(db::GrowthParseGlobal* obj, s32 flag);
extern "C" s32 fn_80682428(const char* lhs, const char* rhs);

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
    node->floatValue = atn::atof(name);
    return node;
}

static GrowthCurve* sGrowthCurves;
static int sGrowthCurveNum;

GrowthCurve* GetGrowthCurve(int id) {
    for (int i = 0; i < sGrowthCurveNum; i++) {
        if (id == sGrowthCurves[i].mId) {
            return &sGrowthCurves[i];
        }
    }
    return 0;
}

}  // namespace db
