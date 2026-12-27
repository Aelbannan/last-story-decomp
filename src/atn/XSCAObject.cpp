#include "atn/XSCAObject.h"

#include "MemoryTag.h"
#include "atn/XSCameraAnimation.h"
#include "atn/XSFFile.h"

#include <string.h>

namespace atn {

// Text of a block: its length and the characters without a terminator. The names are descriptive.
static inline void ReadString(const XSFBlock* block, std::string& result) {
    XSFNode node(block);
    char* buffer;
    unsigned int length = *(const unsigned int*)node.GetData();
    const char* text = node.GetData() + 4;
    buffer = new (MEMORY_TAG_6, "", "", 0) char[length + 1];
    buffer[length] = 0;
    for (unsigned int i = 0; i < length; i++) {
        buffer[i] = *text++;
    }
    result = buffer;
    delete[] buffer;
}

static inline void ReadStringSwapped(const XSFBlock* block, std::string& result) {
    XSFNode node(block);
    char* buffer;
    unsigned int length = SwapEndian(*(const unsigned int*)node.GetData());
    const char* text = node.GetData() + 4;
    buffer = new (MEMORY_TAG_6, "", "", 0) char[length + 1];
    buffer[length] = 0;
    for (int i = 0; i < length; i++) {
        buffer[i] = *text++;
    }
    result = buffer;
    delete[] buffer;
}

// Write a float with the other byte order. The name is descriptive.
static inline void SwapEndian(float value, float* result) {
    *(unsigned int*)result = ReverseBytes(*(unsigned int*)&value);
}

// Round a size down to whole words. The name is descriptive.
static inline unsigned int AlignDown(unsigned int size) {
    size &= ~3;
    return size;
}

// 0x805BD4BC
int XSCAObject::fn_805BD4BC() {
    XSFFile file(mBuffer);
    if (file.mIsValid == 0) {
        return 0;
    }
    if (file.mIsSwapped != 0) {
        mIsSwapped = 1;
    }
    XSFNode root = file.mRoot;
    mCount = root.GetChildNum() - 1;
    mInstances.reserve(mCount);
    XSFNode child = root.GetChild();
    XSFNode node = child.GetNext();  // the animations start behind the first child
    for (unsigned int i = 0; i < mCount; i++) {
        mInstances.push_back(Instance((unsigned char*)node.mBlock, 0));
        node = node.GetNext();
    }
    mNames.Reset(new (MEMORY_TAG_6, "", "", 0) std::string[mCount]);
    for (unsigned int i = 0; i < mCount; i++) {
        if (mIsSwapped != 0) {
            ReadStringSwapped((const XSFBlock*)mInstances[i].first, mNames[i]);
        } else {
            ReadString((const XSFBlock*)mInstances[i].first, mNames[i]);
        }
    }
    return 1;
}

// 0x805BDCC0
XSCameraAnimation* XSCAObject::GetInstance(unsigned int index) {
    if (index >= mCount) {
        return 0;
    }
    Instance& instance = mInstances[index];
    if (instance.second != 0) {
        return instance.second;
    }
    const std::string& name = mNames[index];
    if (mIsSwapped != 0) {
        return fn_805BE380(instance, name);
    }
    return fn_805BDE4C(instance, name);
}

// 0x805BDD20
XSCAObject::XSCAObject(char* buffer) : mBuffer(buffer), mCount(0), mUnk08(0), mIsSwapped(0) {
    mUnk08 = fn_805BD4BC();
}

// 0x805BDD78
XSCAObject::~XSCAObject() {
    for (std::vector<Instance>::iterator it = mInstances.begin(); it != mInstances.end(); ++it) {
        if (it->second != 0) {
            delete it->second;
        }
    }
}

// 0x805BDE4C
XSCameraAnimation* XSCAObject::fn_805BDE4C(Instance& instance, const std::string& name) {
    XSFNode node((const XSFBlock*)instance.first);
    unsigned int length = *(const unsigned int*)node.GetData();
    const char* position = node.GetData() + 4;
    position += (length + 3) & ~3;
    const float* data = (const float*)position;
    XSCameraAnimation* animation = new (MEMORY_TAG_6, "", "", 0) XSCameraAnimation(name.c_str());
    instance.second = animation;
    float a = data[1];
    float b = data[2];
    float c = data[3];
    animation->SetUnk04(a, b, c);

    node = node.GetChild();
    fn_805BEA38(node.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_ANGLE_OF_VIEW);
    node = node.GetNext();
    {
        XSFNode child = node.GetChild();
        fn_805BEA38(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_POSITION_X);
        child = child.GetNext();
        fn_805BEA38(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_POSITION_Y);
        child = child.GetNext();
        fn_805BEA38(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_POSITION_Z);
    }
    node = node.GetNext();
    {
        XSFNode child = node.GetChild();
        fn_805BEA38(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_ROTATION_X);
        child = child.GetNext();
        fn_805BEA38(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_ROTATION_Y);
        child = child.GetNext();
        fn_805BEA38(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_ROTATION_Z);
    }
    node = node.GetNext();
    {
        XSFNode child = node.GetChild();
        fn_805BEA38(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_TARGET_X);
        child = child.GetNext();
        fn_805BEA38(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_TARGET_Y);
        child = child.GetNext();
        fn_805BEA38(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_TARGET_Z);
    }
    node = node.GetNext();
    {
        XSFNode child = node.GetChild();
        fn_805BEA38(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_10);
        child = child.GetNext();
        fn_805BEA38(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_11);
        child = child.GetNext();
        fn_805BEA38(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_12);
    }
    animation->fn_805BF664();
    return animation;
}

// 0x805BE380
XSCameraAnimation* XSCAObject::fn_805BE380(Instance& instance, const std::string& name) {
    XSFNode node((const XSFBlock*)instance.first);
    unsigned int length = SwapEndian(*(const unsigned int*)node.GetData());
    const char* position = node.GetData() + 4;
    position += (length + 3) & ~3;
    const float* data = (const float*)position;
    XSCameraAnimation* animation = new (MEMORY_TAG_6, "", "", 0) XSCameraAnimation(name.c_str());
    instance.second = animation;
    float data1 = data[1];
    float data2 = data[2];
    float data3 = data[3];
    float a;
    float b;
    float c;
    SwapEndian(data1, &a);
    SwapEndian(data2, &b);
    SwapEndian(data3, &c);
    animation->SetUnk04(a, b, c);

    node = node.GetChild();
    fn_805BE900(node.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_ANGLE_OF_VIEW);
    node = node.GetNext();
    {
        XSFNode child = node.GetChild();
        fn_805BE900(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_POSITION_X);
        child = child.GetNext();
        fn_805BE900(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_POSITION_Y);
        child = child.GetNext();
        fn_805BE900(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_POSITION_Z);
    }
    node = node.GetNext();
    {
        XSFNode child = node.GetChild();
        fn_805BE900(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_ROTATION_X);
        child = child.GetNext();
        fn_805BE900(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_ROTATION_Y);
        child = child.GetNext();
        fn_805BE900(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_ROTATION_Z);
    }
    node = node.GetNext();
    {
        XSFNode child = node.GetChild();
        fn_805BE900(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_TARGET_X);
        child = child.GetNext();
        fn_805BE900(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_TARGET_Y);
        child = child.GetNext();
        fn_805BE900(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_TARGET_Z);
    }
    node = node.GetNext();
    {
        XSFNode child = node.GetChild();
        fn_805BE900(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_10);
        child = child.GetNext();
        fn_805BE900(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_11);
        child = child.GetNext();
        fn_805BE900(child.GetData(), animation, XSCameraAnimation::ANIM_ELEMENT_12);
    }
    animation->fn_805BF664();
    return animation;
}

// 0x805BE900
void XSCAObject::fn_805BE900(const char* data, XSCameraAnimation* animation, int element) {
    unsigned int num = SwapEndian(((const unsigned int*)data)[0]);
    unsigned int size = SwapEndian(((const unsigned int*)data)[1]);
    const char* position = data + 8;
    for (unsigned int i = 0; i < num; i++) {
        const float* key = (const float*)position;
        float data0 = key[0];
        float data1 = key[1];
        float frame;
        float value;
        SwapEndian(data0, &frame);
        SwapEndian(data1, &value);
        if (size > 8) {
            float data2 = key[2];
            float data3 = key[3];
            float data4 = key[4];
            float data5 = key[5];
            float a;
            float b;
            float c;
            float d;
            SwapEndian(data2, &a);
            SwapEndian(data3, &b);
            SwapEndian(data4, &c);
            SwapEndian(data5, &d);
            animation->fn_805BF4B8((XSCameraAnimation::AnimElement)element, frame, value, a, b, c, d);
        } else {
            animation->fn_805BF594((XSCameraAnimation::AnimElement)element, frame, value);
        }
        position += AlignDown(size);
    }
}

// 0x805BEA38
void XSCAObject::fn_805BEA38(const char* data, XSCameraAnimation* animation, int element) {
    unsigned int size = ((const unsigned int*)data)[1];
    unsigned int num = ((const unsigned int*)data)[0];
    const float* key = (const float*)(data + 8);
    unsigned int step = size / 4;
    for (unsigned int i = 0; i < num; i++) {
        float frame = key[0];
        float value = key[1];
        if (size > 8) {
            animation->fn_805BF4B8((XSCameraAnimation::AnimElement)element, frame, value, key[2], key[3], key[4], key[5]);
        } else {
            animation->fn_805BF594((XSCameraAnimation::AnimElement)element, frame, value);
        }
        key += step;
    }
}

}  // namespace atn
