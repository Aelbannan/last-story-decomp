#include "atn/XSCameraAnimation.h"

#include "atn/MatrixUtil.h"

#include <algorithm>
#include <float.h>
#include <string.h>

// Cubic curve between two keys, sizeof 0x28. The names are unknown.
struct Unk80507794 {
    struct Key {
        Key(float frame, float value, float tangentX, float tangentY)
            : mUnk00(frame), mUnk04(value), mUnk08(tangentX), mUnk0C(tangentY) {}

        float mUnk00;  // +0x00
        float mUnk04;  // +0x04
        float mUnk08;  // +0x08
        float mUnk0C;  // +0x0C
    };

    Unk80507794(float frame, const Key& a, const Key& b, bool arg3);  // 0x80507794
    float fn_805077F4() const;                                        // 0x805077F4: value at the frame

    float mUnk00[8];  // +0x00
    float mUnk20;     // +0x20, frame
    bool mUnk24;      // +0x24
};

namespace atn {

// 0x805BEEC8
XSCameraAnimation::XSCameraAnimation(const char* name)
    : mLength(0.0f), mUnk04(0.0f), mUnk08(0.0f), mUnk0C(0.0f), mUnk10(0.0f), mUnk14(0.0f),
      mName(name != 0 ? name : "") {}

// 0x805BF168
XSCameraAnimation::~XSCameraAnimation() {}

// 0x805BF1EC
bool XSCameraAnimation::IsAnimation(AnimElement element) const {
    return !mKeys[element].empty();
}

// 0x805BF208
float XSCameraAnimation::GetKeyAnim(AnimElement element, float frame) const {
    return fn_805BF218(mKeys[element], frame);
}

// 0x805BF218
float XSCameraAnimation::fn_805BF218(const KeyAnimMap& keys, float frame) const {
    if (keys.empty()) {
        return 0.0f;
    }
    if (frame < keys.begin()->first) {
        return keys.begin()->second.mValue;
    }
    KeyAnimMap::const_iterator next = keys.lower_bound(frame);
    if (next == keys.end()) {
        float value = 0.0f;
        for (KeyAnimMap::const_iterator it = keys.begin(); it != keys.end(); ++it) {
            value = it->second.mValue;
        }
        return value;
    }
    if (frame == next->first) {
        return next->second.mValue;
    }
    KeyAnimMap::const_iterator prev = next;
    --prev;
    float prevFrame = prev->first;
    float nextFrame = next->first;
    float prevValue = prev->second.mValue;
    float nextValue = next->second.mValue;
    if (!prev->second.mIsCurve || !next->second.mIsCurve) {
        return Lerp(prevValue, nextValue, (frame - prevFrame) / (nextFrame - prevFrame));
    }
    if (0.0f == prev->second.mUnk0C && 0.0f == prev->second.mUnk10) {
        return prevValue;
    }
    Unk80507794::Key a(prevFrame, prevValue, prev->second.mUnk0C, prev->second.mUnk10);
    Unk80507794::Key b(nextFrame, nextValue, next->second.mUnk04, next->second.mUnk08);
    Unk80507794 curve(frame, a, b, true);
    return curve.fn_805077F4();
}

// 0x805BF414
void XSCameraAnimation::GetKeyAnimVectorValue(Vector3& result, AnimElement x, AnimElement y, AnimElement z,
                                              float frame) const {
    result.x = GetKeyAnim(x, frame);
    result.y = GetKeyAnim(y, frame);
    result.z = GetKeyAnim(z, frame);
}

// 0x805BF4B8
bool XSCameraAnimation::fn_805BF4B8(AnimElement element, float frame, float value, float a, float b, float c, float d) {
    return mKeys[element].insert(KeyAnimMap::value_type(frame, KeyAnimData(value, a, b, c, d))).second;
}

// 0x805BF594
bool XSCameraAnimation::fn_805BF594(AnimElement element, float frame, float value) {
    return mKeys[element].insert(KeyAnimMap::value_type(frame, KeyAnimData(value))).second;
}

// 0x805BF664
void XSCameraAnimation::fn_805BF664() {
    float start = FLT_MAX;
    float end = FLT_MIN;
    for (AnimElement i = ANIM_ELEMENT_ANGLE_OF_VIEW; i < ANIM_ELEMENT_NUM; i = (AnimElement)(i + 1)) {
        const KeyAnimMap& keys = mKeys[i];
        if (!IsAnimation(i)) {
            continue;
        }
        if (keys.size() == 0) {
            continue;
        }
        if (keys.size() == 1) {
            start = std::min(keys.begin()->first, start);
            end = std::max(keys.begin()->first, end);
        } else {
            KeyAnimMap::const_iterator last = keys.end();
            KeyAnimMap::const_iterator first = keys.begin();
            --last;
            start = std::min(first->first, start);
            end = std::max(last->first, end);
        }
    }
    mUnk10 = start;
    mUnk14 = end;
    mLength = mUnk14 - mUnk10;
}

}  // namespace atn
