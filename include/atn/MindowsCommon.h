#pragma once
#ifndef ATN_MINDOWSCOMMON_H
#define ATN_MINDOWSCOMMON_H

extern "C" unsigned long strlen(const char* str);
extern "C" char* memcpy(char* dst, const char* src, unsigned int count);

namespace atn {

struct MindowsListener;
struct MindowsDrawParam {
    float mX;        // +0x00
    float mY;        // +0x04
    float mWidth;    // +0x08
    int mFirstRow;   // +0x0C
    int mLastRow;    // +0x10
    int mSelected;   // +0x14
    int mEditFlag;   // +0x18
};

typedef void (*MindowsCallback)(MindowsListener* listener, int** valuePtr);

class MindowsCommon {
public:
    inline MindowsCommon(MindowsCommon* parent, const char* name, int notifyFlag = 0) {
        if (name != mName) {
            memcpy(mName, name, strlen(name) + 1);
        }
        mNext = 0;
        mParent = parent;
        mNotifyFlag = notifyFlag;
        mListener = 0;
        mCallback = 0;
    }

    virtual ~MindowsCommon();
    virtual void ClearText();
    virtual void CommitText();
    virtual void Activate() = 0;
    virtual void Draw(MindowsDrawParam* param, int indent, int* rowCounter) = 0;
    virtual int GetNodeCount();
    virtual MindowsCommon* FindByIndex(int index, int* counter);
    virtual bool RemoveChild(MindowsCommon* child);
    virtual bool IsFolder();
    virtual void SetListener(MindowsCallback callback, MindowsListener* listener);

    char mName[64];                  // +0x04
    MindowsCommon* mNext;            // +0x44
    MindowsCommon* mParent;          // +0x48
    int mNotifyFlag;                 // +0x4C
    MindowsListener* mListener;      // +0x50
    MindowsCallback mCallback;       // +0x54
};

}  // namespace atn

#endif  // ATN_MINDOWSCOMMON_H
