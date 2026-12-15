#ifndef ATN_D3ANIMEINSTANCE_H
#define ATN_D3ANIMEINSTANCE_H

#include "atn/Task.h"

namespace atn {

class D3AnimeInstanceTask : public Task {
    friend class D3AnimeInstance;

    unsigned char mPad48[6];
    unsigned char mField4E;
};

struct __declspec(align(8)) D3InstanceMtx {
    float m[3][4];
};

struct D3AnimeInstanceFlags {
    int mState : 8;
    unsigned int mFieldA : 2;
    unsigned int mFieldX : 1;
    unsigned int mFieldB : 2;
    unsigned int mRest : 19;
};

class D3AnimeInstance : public Task {
public:
    D3AnimeInstance(Task* parent, const char* name, int flag);
    virtual ~D3AnimeInstance();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    void DrawSub();
    int Start();
    D3AnimeInstanceTask* GetModel();

private:
    int CheckState();

    D3AnimeInstanceTask* mModel;    // +0x48
    char mName[0x40];       // +0x4C
    D3InstanceMtx mMtx;             // +0x8C
    float mTrans[3];        // +0xBC
    D3InstanceMtx mRotMtx;          // +0xC8
    float mScale[3];        // +0xF8
    union {
        int raw;
        D3AnimeInstanceFlags bits;
    } mWord104;             // +0x104
};

void D3InstanceApplyMatrix(D3AnimeInstanceTask* task, float* mtx);
D3AnimeInstanceTask* D3InstanceCreateModel(D3AnimeInstance* self, char* name);
double D3CalcAngle(double value, int* global, float* vec);
int D3CheckVisible(int* global, float* vec);

} // namespace atn

#endif // ATN_D3ANIMEINSTANCE_H
