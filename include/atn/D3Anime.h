#ifndef ATN_D3ANIME_H
#define ATN_D3ANIME_H

#include "atn/Task.h"

namespace atn {

class D3AnimeTask : public Task {
    friend class D3Anime;

    unsigned char mPad48[0xB4];
    struct {
        unsigned int mTop31 : 1;
        int mFlag30 : 1;
        unsigned int mRest : 30;
    } mWordFC;
};

struct __declspec(align(8)) D3Mtx {
    float m[3][4];
};

struct D3AnimeFlags {
    int mState : 8;
    unsigned int mFieldA : 2;
    unsigned int mFieldX : 1;
    unsigned int mFieldB : 2;
    unsigned int mRest : 19;
};

class D3Anime : public Task {
public:
    D3Anime(Task* parent, const char* name, int flag);
    virtual ~D3Anime();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();
    void DrawSub();
    int Start(int arg);
    D3AnimeTask* GetModel();

private:
    int CheckState();

    D3AnimeTask* mModel;    // +0x48
    char mName[0x40];       // +0x4C
    D3Mtx mMtx;             // +0x8C
    float mTrans[3];        // +0xBC
    D3Mtx mRotMtx;          // +0xC8
    float mScale[3];        // +0xF8
    union {
        int raw;
        D3AnimeFlags bits;
    } mWord104;             // +0x104
};

void D3AnimeApplyMatrix(D3AnimeTask* task, float* mtx);
D3AnimeTask* D3CreateModel(D3Anime* self, char* name, int arg);
double D3CalcAngle(double value, int* global, float* vec);
int D3CheckVisible(int* global, float* vec);

} // namespace atn

#endif // ATN_D3ANIME_H
