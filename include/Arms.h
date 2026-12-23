#pragma once
#ifndef ARMS_H
#define ARMS_H

struct ArmsVec3 {
    float mX;
    float mY;
    float mZ;
    ArmsVec3(float x, float y, float z) : mX(x), mY(y), mZ(z) {}
};

struct ArmsCollisionEntry {
    unsigned char mPad0[0x0C];
    float mX;
    unsigned char mPad1[0x0C];
    float mY;
    unsigned char mPad2[0x0C];
    float mZ;
};

struct ArmsCheckable {
    int mField0;
    int mField4;
    int mKind;
    int mFieldC;
    int mField10;
};

struct ArmsContext;

struct ArmsOwner {
    unsigned char mPad0[0x55C];
    int mField55C;
    int mField560;
    unsigned char mPad1[0x7E0 - 0x564];
    unsigned int mField7E0;
    unsigned char mPad2[0xFDC - 0x7E4];
    unsigned int* mFieldFDC;
    int mFieldFE0;
    unsigned char mPad3[0x12A4 - 0xFE4];
    unsigned int mField12A4;
};

struct ArmsOther {
    unsigned char mPad0[0x7EC];
    unsigned int mField7EC;
    unsigned char mPad1[0x12A4 - 0x7F0];
    unsigned int mField12A4;
};

struct ArmsParam {
    unsigned char mPad0[4];
    int mField04;
};

struct ArmsPart {
    unsigned char mPad0[0xC4];
    ArmsCheckable mEntries[2];
};

struct ArmsSource {
    unsigned char mPad0[8];
    unsigned int mField08;
    unsigned int mField0C;
    unsigned int mField10;
};

struct Arms {
    char* mVtable;
    int mField04;
    int mField08;
    int mField0C;
    unsigned char mField10;
    unsigned char mPad14[0x24 - 0x11];
    float mField24;
    unsigned char mPad28[0x34 - 0x28];
    float mField34;
    unsigned char mPad38[0x44 - 0x38];
    float mField44;
    unsigned char mPad48[4];
    ArmsCollisionEntry* mEntries4C;
    unsigned char mPad50[0x17C - 0x50];
    int mField17C;
    unsigned char mPad180[0x274 - 0x180];
    ArmsPart* mPart274;
    int mIndex278;
    unsigned char mPad27C[8];
    int mState284;
    unsigned char mPad288[8];
    char* mArray290[3];
    char* mField29C;
    int mField2A0;
    ArmsSource* mSource2A4;
};

extern "C" {
char* fn_80044394(Arms* arms);
void fn_80044BB0(Arms* arms);
void fn_80044E0C(Arms* arms, int arg);  // stops the effects of the weapon; the argument goes to GroupClear
ArmsVec3 fn_80044BD4(Arms* arms);
char* fn_80044C30(Arms* arms, int index);
int fn_80044C50(Arms* arms, ArmsContext* context);
int fn_80044E98(Arms* arms, int index, int arg0, int arg1, int arg2,
                ArmsOwner* owner, ArmsOther* other, ArmsParam* param);
int fn_80044F54(Arms* arms, int index, ArmsContext* context);
void fn_800457A0();
void DrawRegister__Q23atn9ModelBaseFv(unsigned char* task);
int fn_80044FBC(ArmsCheckable* entry, int arg0, int arg1, int arg2,
                ArmsOwner* owner, ArmsOther* other, ArmsParam* param);
int fn_80045510(ArmsCheckable* entry, ArmsContext* context);
ArmsCheckable* fn_80045694(Arms* arms, int kind, int param, int id, int sub);
}

#endif
