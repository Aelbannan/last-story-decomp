#ifndef ATN_D3ANIME_H
#define ATN_D3ANIME_H

#include "atn/D2A_Task.h"
#include "atn/Matrix3x4.h"
#include "atn/Task.h"
#include "atn/Vector3.h"

namespace atn {

struct __declspec(align(8)) D3Mtx {
    float m[3][4];
};

struct D3AnimeFlags {
    int mState : 8;
    int mVisible : 1;  // tested in Draw before DrawSub, set by the camp menu (0x8051D868)
    int mFlag9 : 1;
    int mFlag10 : 1;
    int mFlag11 : 1;
    unsigned int mRest : 20;
};

class D3Anime : public Task {
public:
    static D3Anime* SetTask(Task* parent, const char* name, int noWait);  // 0x80201E78
    D3Anime(Task* parent, const char* name, int flag);
    virtual ~D3Anime();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    void DrawSub();
    int Start(int arg);
    D2A_Task* GetModel();
    // Inlined in 0x8051D868; the names are descriptive.
    void SetVisible(int visible) { mWord104.bits.mVisible = visible; }
    bool IsLoading() const { return mWord104.bits.mState == 1; }  // inlined in 0x80517660
    const Matrix3x4& GetMatrix() const { return mMtx; }
    // Inlined in 0x80510724 and 0x80512478; the names are those of D3AnimeInstance.
    void SetPosition(const Vector3& position) { mTrans = position; }
    void SetRotation(const Matrix3x4& rotation) { mRotMtx = rotation; }
    void SetScale(const Vector3& scale) { mScale = scale; }

private:
    int CheckState();

    D2A_Task* mModel;    // +0x48
    char mName[0x40];       // +0x4C
    Matrix3x4 mMtx;             // +0x8C
    Vector3 mTrans;         // +0xBC
    Matrix3x4 mRotMtx;      // +0xC8
    Vector3 mScale;         // +0xF8
    union {
        int raw;
        D3AnimeFlags bits;
    } mWord104;             // +0x104
};

void D3AnimeApplyMatrix(D2A_Task* task, float* mtx);
double D3CalcAngle(double value, int* global, float* vec);
int D3CheckVisible(int* global, float* vec);

} // namespace atn

#endif // ATN_D3ANIME_H
