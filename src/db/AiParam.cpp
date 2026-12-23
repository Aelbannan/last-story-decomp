#include "db/CharaParam.h"

// Reads /boot/ai_table.csv (0x80204958). The file name is descriptive.

static AiParam* sAiParams;
static unsigned int sAiParamNum;

const AiParam* fn_80204E04(int category, int number) {
    if (category == 0) {
        category = 3;
    }
    for (unsigned int i = 0; i < sAiParamNum; i++) {
        const AiParam* param = &sAiParams[i];
        if (param->mCategory == category && param->mNumber == number) {
            return param;
        }
    }
    return 0;
}
