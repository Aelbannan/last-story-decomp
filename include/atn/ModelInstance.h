#pragma once
#ifndef ATN_MODELINSTANCE_H
#define ATN_MODELINSTANCE_H

#include "atn/IRender.h"

namespace atn {

class ModelInstance;


struct ModelInstanceVec4 {
    __vec2x32float__ mPair;
    float mZ;
    float mW;
};

// One 0x30-byte matrix block copied between the instance and the model.
struct ModelInstanceMatrix {
    __vec2x32float__ m0;
    __vec2x32float__ m1;
    __vec2x32float__ m2;
    __vec2x32float__ m3;
    __vec2x32float__ m4;
    __vec2x32float__ m5;
};

// Sub-object at offset +0x18 in ModelInstance (passed to the model helper
// from VFunc04).
struct ModelInstanceSubData {
    unsigned char pad0[0x18];
};

// Type word at Inner+0x20C: signed 8-bit type over signed 9-bit subtype.
struct ModelInstanceTypeWord {
    signed int mType : 8;
    signed int mSubType : 8;
    unsigned int mPad : 16;
};
typedef int (*ModelInstanceCallbackFn)(ModelInstance* pInstance, struct ModelInstanceInner* pInner);

// Sub-object of the pointee at +4, located at pointee+0x10. It is itself an
// IRender (its vtable slot 4 is called from ModelInstance::Render).
struct ModelInstanceInner : public IRender {
    unsigned int mFlags;             // +0x04
    ModelInstanceMatrix mMtx;        // +0x08
    int mEntryCount;                 // +0x38
    ModelInstanceMatrix* mEntries;   // +0x3C
    unsigned char pad0[0x10];        // +0x40
    int mDrawCount;                  // +0x50
    unsigned char pad1[0x188];       // +0x54
    ModelInstanceMatrix* mMatrixPtr;   // +0x1DC
    unsigned char pad2[0x10];        // +0x1E0
    ModelInstanceCallbackFn mCallbackPfn[2]; // +0x1F0
    ModelInstance* mCallbackInstance; // +0x1F8
    ModelInstanceInner* mCallbackInner; // +0x1FC
    unsigned char pad3[0x0C];        // +0x200
    ModelInstanceTypeWord mTypeWord; // +0x20C
};

// Pointee stored at ModelInstance+4 (the model being instanced).
struct ModelInstanceTarget {
    unsigned char pad0[0x10];
    ModelInstanceInner mInner;       // +0x10
    unsigned char pad1[8];           // +0x220
    int mRefCount;                   // +0x228
};

// Global singleton struct reached through the sda pointer at 0x8087EFB4.
struct ModelInstanceGlobal {
    unsigned char pad0[0x10C];
    float mPosX;                     // +0x10C
    float mPosY;                     // +0x110
    float mPosZ;                     // +0x114
    unsigned char pad1[0x204 - 0x118];
    unsigned char* mBandData;        // +0x204 (passed to fn_8004FF58)
    unsigned char pad2[0x2FC - 0x208];
    ModelInstanceMatrix* mDefaultMatrixPtr; // +0x2FC
};

struct ModelInstanceCallbackBlock {
    ModelInstanceCallbackFn mPfn1;
    ModelInstanceCallbackFn mPfn2;
    ModelInstance* mInstance;
    ModelInstanceInner* mInner;
    unsigned int mPad[4];
};
struct ModelInstanceFlagByte {
    unsigned char mBit7 : 1;
    unsigned char mBit6 : 1;
    unsigned char mBit5 : 1;
    unsigned char mRest : 5;
};



class ModelInstance : public IRender {
public:
    virtual ~ModelInstance();
    virtual int VFunc01();
    virtual void Render(RenderParam* pParam);
    virtual int VFunc03();
    virtual void VFunc04(RenderParam* pParam);
    virtual void VFunc05();

    ModelInstanceTarget* m_pTarget;  // +0x04
    ModelInstanceVec4 mPosVec;       // +0x08
    ModelInstanceSubData mSubData;   // +0x18
    ModelInstanceMatrix mMtx;        // +0x30
    int mDrawNum;                    // +0x60
    ModelInstanceMatrix* mMatrixPtr2;  // +0x64
    ModelInstanceMatrix* mMatrixPtr3;  // +0x68
    unsigned int mFlags;             // +0x6C
    float mScale;                    // +0x70
    float mVec[2];                   // +0x74
    int mMode;                       // +0x7C
    unsigned char pad0[4];           // +0x80
    ModelInstanceFlagByte mFlagByte; // +0x84
};

}  // namespace atn

#endif  // ATN_MODELINSTANCE_H
