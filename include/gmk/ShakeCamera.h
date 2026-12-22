#ifndef GMK_SHAKECAMERA_H
#define GMK_SHAKECAMERA_H

#include "GimmickCommon.h"
#include "atn/SoundHandle.h"
#include "gs/GimmickPoint.h"

namespace gmk {

struct ShakeCameraGlobal {
    // Inlined; the name is descriptive.
    void SetShake(int frame, float x, float y) {
        mField96C %= 2;
        mField970 = frame;
        mField974 = x;
        mField978 = y;
    }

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
    ShakeCamera(atn::Task* parent, const gs::GimmickPoint* point)
        : GimmickCommon(parent, point->mGimmickId, point->mNo), mPoint(point) {
        mState = 0;
        mLoadState = 1;
    }
    virtual ~ShakeCamera();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    virtual void Slot8();
    virtual int ScriptTrigger(ScriptParam* param);
    virtual bool Slot22();
    virtual void Slot25(atn::MindowsFolder* folder);

    static ShakeCamera* SetTask(atn::Task* parent, const gs::GimmickPoint* point);  // 0x80421454

private:
    const gs::GimmickPoint* mPoint; // +0xF4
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

extern "C" ShakeCameraGlobal* lbl_8087F430;
extern "C" ShakeCameraGlobal2* lbl_8087EFE8;

// MindowsFolder::AddInt and AddFloat in the RSO; symbols.txt still has these names.
extern "C" void GetScriptParamInt__3gmkFPQ23atn4TaskPCcPiiiiii(atn::MindowsFolder* folder, const char* name,
                                                              int* value, int min, int max, int step, int arg6,
                                                              int arg7);
extern "C" void GetScriptParamFloat__3gmkFPQ23atn4TaskPCcPffffii(atn::MindowsFolder* folder, const char* name,
                                                                float* value, float min, float max, float step,
                                                                int arg6, int arg7);

} // namespace gmk

#endif // GMK_SHAKECAMERA_H
