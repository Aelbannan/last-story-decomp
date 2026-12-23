#ifndef ATN_D3ANIMEINSTANCE_H
#define ATN_D3ANIMEINSTANCE_H

#include "atn/D2A_TaskInstance.h"
#include "atn/Matrix3x4.h"
#include "atn/Task.h"

namespace atn {

struct __declspec(align(8)) D3InstanceMtx {
    float m[3][4];
};

struct D3AnimeInstanceFlags {
    int mState : 8;
    int mVisible : 1;  // tested in Draw before DrawSub, set by the camp menu (0x8051D868)
    int mFlag9 : 1;
    int mFlag10 : 1;
    int mFlag11 : 1;
    unsigned int mRest : 20;
};

class D3AnimeInstance : public Task {
public:
    static D3AnimeInstance* SetTask(Task* parent, const char* name, int noWait);  // 0x80202A6C
    D3AnimeInstance(Task* parent, const char* name, int flag);
    virtual ~D3AnimeInstance();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    void DrawSub();
    int Start(int arg);  // the argument is not used; 0x80521E84 passes 1
    D2A_TaskInstanceBase<32, 8>* GetModel();
    void fn_8020303C(const Matrix3x4& matrix);  // 0x8020303C: takes scale, rotation and position from a matrix
    void fn_80203260();                         // 0x80203260
    // Inlined in 0x8051D868; the names are descriptive.
    void SetVisible(int visible) { mWord104.bits.mVisible = visible; }
    bool IsLoading() const { return mWord104.bits.mState == 1; }  // inlined in 0x80517660
    const Matrix3x4& GetMatrix() const { return mMtx; }

private:
    int CheckState();

    D2A_TaskInstanceBase<32, 8>* mModel;    // +0x48
    char mName[0x40];       // +0x4C
    Matrix3x4 mMtx;             // +0x8C
    float mTrans[3];        // +0xBC
    D3InstanceMtx mRotMtx;          // +0xC8
    float mScale[3];        // +0xF8
    union {
        int raw;
        D3AnimeInstanceFlags bits;
    } mWord104;             // +0x104
};

void D3InstanceApplyMatrix(D2A_TaskInstanceBase<32, 8>* task, float* mtx);
double D3CalcAngle(double value, int* global, float* vec);
int D3CheckVisible(int* global, float* vec);

} // namespace atn

#endif // ATN_D3ANIMEINSTANCE_H
