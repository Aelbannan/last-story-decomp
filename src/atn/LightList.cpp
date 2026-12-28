// NearLights and LightList; the names of the file and of the classes are descriptive. It is not a part of Light.cpp:
// its constant 0.0f (0x80880B44) is not the one of that file (0x80880B00).
#include "atn/LightList.h"

#include "MemoryTag.h"

atn::LightList* lbl_8087EEF8;

namespace atn {

NearLights::NearLights() : mCount(0) {
    for (int i = 0; i < 4; i++) {
        mLights[i] = 0;
        mUnk14[i] = 1.0e16f;
    }
}

void NearLights::fn_80079EFC(const Light* light, float distance) {
    int index = -1;
    for (int i = 0; i < mCount; i++) {
        if (distance < mUnk14[i]) {
            index = i;
            break;
        }
    }
    if (index != -1) {
        for (int i = 3; i > index; i--) {
            mLights[i] = mLights[i - 1];
            mUnk14[i] = mUnk14[i - 1];
        }
        mLights[index] = light;
        mUnk14[index] = distance;
        if (mCount < 4) {
            mCount++;
        }
    } else if (mCount < 4) {
        mLights[mCount] = light;
        mUnk14[mCount] = distance;
        mCount++;
    }
}

void LightList::fn_8007A100() {
    lbl_8087EEF8 = new (MEMORY_TAG_6, "", "", 0) LightList;
}

void LightList::fn_8007A154(int index) {
    if (index < 0 || (int)mLights.size() <= index) {
        return;
    }
    mLights.erase(mLights.begin() + index);
}

NearLights LightList::fn_8007A36C(Vector3 center, float radius, const Scene* scene) {
    NearLights result;
    int count = mLights.size() > 4 ? 4 : mLights.size();
    for (int i = 0; i < count; i++) {
        const Light& light = mLights[i];
        if (light.mType != 0) {
            result.fn_80079EFC(&light, 0.0f);
        }
    }
    return result;
}

NearLights LightList::fn_8007A41C() {
    NearLights result;
    int count = mLights.size() > 4 ? 4 : mLights.size();
    for (int i = 0; i < count; i++) {
        const Light& light = mLights[i];
        if (light.mType != 0) {
            result.fn_80079EFC(&light, 0.0f);
        }
    }
    return result;
}

void LightList::fn_8007A4CC() {
    for (unsigned int i = 0; i < mLights.size(); i++) {
        mLights[i].fn_800795DC();
    }
}

}  // namespace atn
