#include "atn/Motion.h"

#include "atn/Crc.h"
#include "atn/MotionBuffer.h"
#include "atn/MotionChunk.h"

namespace atn {

Motion::Motion() : mChunk(0) {}

void Motion::LoadRequest(const char* name) {
    if (mChunk != 0) {
        Release();
    }
    mHandle.VFunc01(name);
}

int Motion::IsLoading() {
    if (mHandle.IsLoading()) {
        return 1;
    }
    if (mChunk == 0) {
        mChunk = mHandle.fn_80476884();
    }
    return 0;
}

int Motion::fn_800A04A0(MotionBuffer* buffer, const char* name, short* lastFrame, float frame) const {
    unsigned int nameCrc = crc32(name);
    for (int i = 0; i < mChunk->mNodeCount; i++) {
        const MotionNode* node = mChunk->mNodes[i];
        if (node->mNameCrc == nameCrc) {
            fn_800A0610(buffer, node, lastFrame, frame);
            return 1;
        }
    }
    return 0;
}

int Motion::fn_800A0548(MotionBuffer* buffer, unsigned int nameCrc, short* lastFrame, float frame) const {
    const MotionChunk* chunk = mChunk;
    for (int i = 0; i < chunk->mNodeCount; i++) {
        const MotionNode* node = chunk->mNodes[i];
        if (node->mNameCrc == nameCrc) {
            fn_800A0610(buffer, node, lastFrame, frame);
            return 1;
        }
    }
    return 0;
}

int Motion::fn_800A05AC(unsigned int nameCrc, int firstNo) const {
    if (mChunk != 0) {
        for (int i = firstNo; i < mChunk->mNodeCount; i++) {
            const MotionNode* node = mChunk->mNodes[i];
            if (node->mNameCrc == nameCrc) {
                return i;
            }
        }
    }
    return -1;
}

void Motion::fn_800A05FC(MotionBuffer* buffer, int curveNo, short* lastFrame, float frame) const {
    fn_800A0610(buffer, mChunk->mNodes[curveNo], lastFrame, frame);
}

void Motion::fn_800A0610(MotionBuffer* buffer, const MotionNode* node, short* lastFrame, float frame) const {
    int curveNo = 0;
    int frameNo = 0;
    if (node->mFlags & MotionNode::HAS_SCALE) {
        buffer->mScale.x = CalcCurveValue(node->GetCurve(curveNo++), &lastFrame[frameNo++], frame);
        buffer->mScale.y = CalcCurveValue(node->GetCurve(curveNo++), &lastFrame[frameNo++], frame);
        buffer->mScale.z = CalcCurveValue(node->GetCurve(curveNo++), &lastFrame[frameNo++], frame);
    }
    if (node->mFlags & MotionNode::HAS_ROTATION) {
        Vector3 rotation;
        rotation.x = CalcCurveValue(node->GetCurve(curveNo++), &lastFrame[frameNo++], frame);
        rotation.y = CalcCurveValue(node->GetCurve(curveNo++), &lastFrame[frameNo++], frame);
        rotation.z = CalcCurveValue(node->GetCurve(curveNo++), &lastFrame[frameNo++], frame);
        buffer->mRotation = EulerQuaternion(rotation);
    }
    if (node->mFlags & MotionNode::HAS_TRANSLATION) {
        buffer->mTranslation.x = CalcCurveValue(node->GetCurve(curveNo++), &lastFrame[frameNo++], frame);
        buffer->mTranslation.y = CalcCurveValue(node->GetCurve(curveNo++), &lastFrame[frameNo++], frame);
        buffer->mTranslation.z = CalcCurveValue(node->GetCurve(curveNo++), &lastFrame[frameNo++], frame);
    }
    buffer->mUnk00 |= node->mFlags;
}

float Motion::GetLastFrame() const {
    return mChunk->mLastFrame;
}

void MotionBuffer::fn_800A08E0() {
    mUnk00 = 0;
    mTranslation.x = 0.0f;
    mTranslation.y = 0.0f;
    mTranslation.z = 0.0f;
    mRotation.x = 0.0f;
    mRotation.y = 0.0f;
    mRotation.z = 0.0f;
    mRotation.w = 0.0f;
    mScale.x = 1.0f;
    mScale.y = 1.0f;
    mScale.z = 1.0f;
}

}  // namespace atn
