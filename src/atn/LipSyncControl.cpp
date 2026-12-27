#include "atn/LipSyncControl.h"

#include <macros.h>
#include <string.h>

#include "atn/Csv.h"
#include "atn/Model.h"
#include "atn/StringUtil.h"

namespace atn {

// Number of a vowel; 5 is a closed mouth. The name is descriptive.
static inline int GetVowelNo(const char* text) {
    if (strcmp(text, "A") == 0) {
        return 0;
    }
    if (strcmp(text, "I") == 0) {
        return 1;
    }
    if (strcmp(text, "U") == 0) {
        return 2;
    }
    if (strcmp(text, "E") == 0) {
        return 3;
    }
    return strcmp(text, "O") != 0 ? 5 : 4;
}

void LipSyncData::Analyze(const char* data, unsigned int size) {
    CsvTab csv(data, size);
    mParams.Create(atoi(csv.GetNextCell()), MEMORY_TAG_4);
    mUnk08 = atoi(csv.GetNextCell());
    int i = 0;
    while (csv.NextLine()) {
        if (strcmp(csv.GetNextCell(), "") == 0) {
            break;
        }
        Param& param = mParams[i];
        param.mUnk00 = GetVowelNo(csv.GetNextCell());
        param.mUnk04 = atof(csv.GetNextCell());
        i++;
    }
}

LipSyncControl::LipSyncControl()
    : mData(0), mUnk04(0.0f), mUnk08(1.0f), mUnk0C(8.0f), mUnk10(6.0f), mUnk2C(0.15f), mUnk30(0) {
    mUnk14[0] = 0.3f;
    mUnk14[1] = 0.2f;
    mUnk14[2] = 0.25f;
    mUnk14[3] = 0.2f;
    mUnk14[4] = 0.25f;
    mUnk14[5] = 0.05f;
}

void LipSyncControl::fn_8007A7BC(Model* model) {
    if (mData == 0 || IsEnd()) {
        model->ClearMotion(5, 0.0f);
        return;
    }
    int index = MIN((int)mData->mParams.size() - 1, (int)(mUnk04 + mUnk10));
    if (index >= 0 && index < (int)mData->mParams.size()) {
        const LipSyncData::Param& param = mData->mParams[index];
        model->SetMotion(5, mUnk30(param.mUnk00), 0.0f, 1, 0, 0.1f, 1);
        float now = model->mMotionSets[5].mBlendMax;
        float diff = param.mUnk04 * mUnk0C - now;
        float blend = now + MAX(-mUnk2C, MIN(mUnk2C, diff));
        model->mMotionSets[5].mBlendMax = MIN(1.0f, MAX(0.0f, blend));
        model->mMotionSets[5].mBlendSpeed = mUnk14[param.mUnk00];
    }
    mUnk04 += mUnk08;
}

}  // namespace atn
