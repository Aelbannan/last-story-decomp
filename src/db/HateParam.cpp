#include "db/CharaParam.h"

// Reads /boot/hate_param.csv (0x8020FDEC). The file name is descriptive.

static HateParam* sHateParams;
static int sHateParamNum;

const HateParam* fn_80210220(int number) {
    if (number < sHateParamNum) {
        return &sHateParams[number];
    }
    return sHateParams;
}
