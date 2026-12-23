#include "db/GrowthParseGlobal.h"
#include "db/Growth.h"

namespace db {

GrowthParseGlobal::~GrowthParseGlobal() {}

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
