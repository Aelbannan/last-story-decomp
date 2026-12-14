#ifndef GMK_SHAKECAMERA_H
#define GMK_SHAKECAMERA_H

#include "GimmickCommon.h"

namespace gmk {

struct ShakeCameraModel {
    unsigned int mField00; // +0x00
    FloatVec3 mVec04;       // +0x04
    float mField10;         // +0x10
    float mField14;         // +0x14
    unsigned char mPad18[8]; // +0x18
    int mField20;           // +0x20
    int mField24;           // +0x24
    int mField28;           // +0x28
    unsigned char mPad2C[0x14]; // +0x2C
    float mField40;         // +0x40
    float mField44;         // +0x44
    unsigned char mPad48[0x34]; // +0x48
    int mField7C;           // +0x7C
};

struct ShakeCameraGlobal {
    unsigned char mPad00[0x96C];
    int mField96C;          // +0x96C
    int mField970;          // +0x970
    float mField974;        // +0x974
    float mField978;        // +0x978
    unsigned char mPad97C[0x4B68];
    int mField54E4;       // +0x54E4
};

class ShakeCamera : public GimmickCommon {
public:
    ShakeCamera(atn::Task* parent, int id, int field4C);
    virtual ~ShakeCamera();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void Slot8(GimmickParam16* param);
    virtual int Slot14(int* arg);
    virtual bool Slot22();
    virtual void Slot25(atn::Task* arg);

private:
    ShakeCameraModel* mModel; // +0xF4
    int mTimer;               // +0xF8
    float mShakeX;            // +0xFC
    float mShakeY;            // +0x100
    int mField104;            // +0x104
    int mDivisor108;          // +0x108
    int mField10C;            // +0x10C
    float mFloat110;          // +0x110
    float mFloat114;          // +0x114
};

struct ShakeCameraGlobal2 {
    unsigned char mPad00[0x34CC];
    float mField34CC; // +0x34CC
};

extern ShakeCameraGlobal* gShakeCameraGlobal;
extern ShakeCameraGlobal2* gShakeCameraGlobal2;
extern atn::Task* gShakeCameraScriptObject;

double SqrtFloat(double x);
int GetScriptParamInt(atn::Task* obj, const char* name, int* dest, int a, int def, int c, int d, int e);
int GetScriptParamFloat(atn::Task* obj, const char* name, float* dest, float minF, float maxF, float defF, int a, int b);
atn::Task* GetScriptObject(atn::Task* arg, char* nameBuf);

struct ShakeSoundParam {
    unsigned int mField00;
    unsigned int mField04;
};

void PlayShakeSound(ShakeSoundParam* param, const char* name, int a, int b);
void SetShakeSoundPitch(ShakeSoundParam* param, float pitch, int a);
void DestroyShakeSound(ShakeSoundParam* param, int a);

} // namespace gmk

#endif // GMK_SHAKECAMERA_H
