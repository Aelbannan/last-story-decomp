#include "atn/MindowsCommon.h"
#include "atn/MindowsBool.h"
#include "atn/MindowsFlag.h"
#include "atn/MindowsFloat.h"
#include "atn/MindowsFolder.h"
#include "atn/MindowsInt.h"
#include "atn/MindowsRadian.h"
#include "atn/MindowsUInt.h"

template <typename T>
inline T* operator new(unsigned long, T* ptr) {
    return ptr;
}

extern "C" unsigned long strlen(const char* str);
extern "C" int sprintf(char* dst, const char* fmt, ...);
extern "C" int sscanf(const char* str, const char* fmt, ...);

namespace atn {

struct MindowsDrawCtx;

struct MindowsKeyGlobal {
    char mPad0[0x9C];                  // +0x00
    int mKeyTable[0x33D];              // +0x9C
    int mActive;                       // +0xD90
};

}  // namespace atn

extern "C" atn::MindowsDrawCtx* lbl_8087EEB0;
extern "C" atn::MindowsKeyGlobal* lbl_8087EEF0;
extern "C" int fn_8007708C(atn::MindowsKeyGlobal* global, int* keyTable, unsigned short code);
extern "C" char* fn_80084320(unsigned int size, int type, const char* file, const char* file2, int flag);
extern "C" int fn_800DC12C(const char* str);
extern "C" float fn_800DC288(const char* str);
extern "C" void fn_80060D58(atn::MindowsDrawCtx* ctx, int color, float x, float y, float z, float width);
extern "C" void fn_800616C0(atn::MindowsDrawCtx* ctx, const char* str, int a, int b, int c, int d,
                             float x, float y, float z, float w, float h, float depth);
extern "C" float lbl_80880BD0;
extern "C" float lbl_80880BD4;
extern "C" float lbl_80880BD8;
extern "C" float lbl_80880BDC;
extern "C" float lbl_80880BE0;
extern "C" float lbl_80880BE4;
extern "C" float lbl_80880BE8;
extern "C" float lbl_80880BEC;
extern "C" float lbl_80880BF0;
extern "C" float lbl_80880BF4;
extern "C" char lbl_807321F0[];

namespace atn {

class Task;

class Mindows {
public:
    inline Mindows(Task* task)
        : mTask(task), mField04(0), mField08(0), mField0C(0),
          mRoot(0, lbl_807321F0 + 0x34), mTemp(0, lbl_807321F0 + 0x41),
          mFieldD8(lbl_80880BE8), mFieldDC(lbl_80880BEC), mFieldE0(lbl_80880BF0),
          mFieldE4(lbl_80880BF4), mFieldE8(0), mFieldEC(0), mFieldF0(0) {
        mRoot.Activate();
    }

    void DeleteParam(MindowsCommon* param);

    Task* mTask;                  // +0x00
    int mField04;                 // +0x04
    int mField08;                 // +0x08
    int mField0C;                 // +0x0C
    MindowsFolder mRoot;          // +0x10
    MindowsFolder mTemp;          // +0x74
    float mFieldD8;               // +0xD8
    float mFieldDC;               // +0xDC
    float mFieldE0;               // +0xE0
    float mFieldE4;               // +0xE4
    int mFieldE8;                 // +0xE8
    int mFieldEC;                 // +0xEC
    int mFieldF0;                 // +0xF0
};

}  // namespace atn

namespace gmk {
extern atn::Mindows* gShakeCameraScriptObject;
}

namespace {
inline bool KeyPressed(unsigned short code) {
    bool result = false;
    if (lbl_8087EEF0->mActive != 0) {
        if (fn_8007708C(lbl_8087EEF0, lbl_8087EEF0->mKeyTable, code) != 0) {
            result = true;
        }
    }
    return result;
}
}  // namespace

namespace atn {

MindowsCommon::~MindowsCommon() {}
void MindowsCommon::ClearText() {}
void MindowsCommon::CommitText() {}

int MindowsCommon::GetNodeCount() {
    return 1;
}

MindowsCommon* MindowsCommon::FindByIndex(int index, int* counter) {
    MindowsCommon* result;
    if (index == *counter) {
        result = this;
    } else {
        result = 0;
    }
    (*counter)++;
    return result;
}

bool MindowsCommon::RemoveChild(MindowsCommon* child) {
    return false;
}

bool MindowsCommon::IsFolder() {
    return false;
}

void MindowsCommon::SetListener(MindowsCallback callback, MindowsListener* listener) {
    mCallback = callback;
    mListener = listener;
}

MindowsInt::~MindowsInt() {}

void MindowsInt::ClearText() {
    mText[0] = 0;
}

void MindowsInt::CommitText() {
    if (strlen(mText) != 0) {
        *mValue = fn_800DC12C(mText);
    }
    if (*mValue < mMin) {
        *mValue = mMin;
    } else if (*mValue > mMax) {
        *mValue = mMax;
    }
    if (mCallback != 0) {
        mCallback(mListener, (int**)&mValue);
    }
}

MindowsUInt::~MindowsUInt() {}

void MindowsUInt::ClearText() {
    mText[0] = 0;
}

void MindowsUInt::CommitText() {
    if (strlen(mText) != 0) {
        sscanf(mText, lbl_807321F0 + 3, mValue);
    }
    if (*mValue < mMin) {
        *mValue = mMin;
    } else if (*mValue > mMax) {
        *mValue = mMax;
    }
    if (mCallback != 0) {
        mCallback(mListener, (int**)&mValue);
    }
}

MindowsFloat::~MindowsFloat() {}

void MindowsFloat::ClearText() {
    mText[0] = 0;
}

void MindowsFloat::CommitText() {
    if (strlen(mText) != 0) {
        *mValue = fn_800DC288(mText);
    }
    if (*mValue < mMin) {
        *mValue = mMin;
    } else if (*mValue > mMax) {
        *mValue = mMax;
    }
    if (mCallback != 0) {
        mCallback(mListener, (int**)&mValue);
    }
}

MindowsRadian::~MindowsRadian() {}

void MindowsRadian::ClearText() {
    mText[0] = 0;
}

void MindowsRadian::CommitText() {
    if (strlen(mText) != 0) {
        *mValue = fn_800DC288(mText) * lbl_80880BE0;
    }
    if (*mValue < mMin) {
        *mValue = mMin;
    } else if (*mValue > mMax) {
        *mValue = mMax;
    }
    if (mCallback != 0) {
        mCallback(mListener, (int**)&mValue);
    }
}

MindowsBool::~MindowsBool() {}

void MindowsBool::Activate() {
    *mValue = !*mValue;
    if (mNotifyFlag != 0 && mCallback != 0) {
        mCallback(mListener, (int**)&mValue);
    }
}

MindowsFlag::~MindowsFlag() {}

void MindowsFlag::Activate() {
    if ((*mValue & mMask) == mMask) {
        *mValue &= ~mMask;
    } else {
        *mValue |= mMask;
    }
    if (mNotifyFlag != 0 && mCallback != 0) {
        mCallback(mListener, (int**)&mValue);
    }
}

MindowsFolder::~MindowsFolder() {
    MindowsCommon* child = mFirstChild;
    while (child != 0) {
        MindowsCommon* next = child->mNext;
        delete child;
        child = next;
    }
}

void MindowsFolder::Activate() {
    mOpen = !mOpen;
}

int MindowsFolder::GetNodeCount() {
    int count = 1;
    if (mOpen != 0) {
        for (MindowsCommon* child = mFirstChild; child != 0; child = child->mNext) {
            count += child->GetNodeCount();
        }
    }
    return count;
}

MindowsCommon* MindowsFolder::FindByIndex(int index, int* counter) {
    if (index == *counter) {
        return this;
    }
    (*counter)++;
    if (mOpen != 0) {
        for (MindowsCommon* child = mFirstChild; child != 0; child = child->mNext) {
            MindowsCommon* found = child->FindByIndex(index, counter);
            if (found != 0) {
                return found;
            }
        }
    }
    return 0;
}

bool MindowsFolder::RemoveChild(MindowsCommon* child) {
    MindowsCommon* prev = 0;
    for (MindowsCommon* node = mFirstChild; node != 0; node = node->mNext) {
        if (node == child) {
            if (prev == 0) {
                mFirstChild = node->mNext;
            } else {
                prev->mNext = node->mNext;
            }
            if (node == mLastChild) {
                mLastChild = prev;
            }
            return true;
        }
        prev = node;
    }
    return false;
}

bool MindowsFolder::IsFolder() {
    return true;
}

}  // namespace atn

#define MINDOWS_APPEND_CHAR(buf, c, code2)                                                     \
    do {                                                                                       \
        unsigned short code2v = code2;                                                         \
        bool found = KeyPressed(c);                                                            \
        if (!found) {                                                                          \
            found = KeyPressed(code2v);                                                        \
        }                                                                                        \
        if (found) {                                                                           \
            if (strlen(buf) < 62) {                                                            \
                char* p = buf + strlen(buf);                                                   \
                *p = c;                                                                        \
                p[1] = 0;                                                                      \
            }                                                                                  \
        }                                                                                        \
    } while (0)

#define MINDOWS_BACKSPACE(buf)                                                                 \
    do {                                                                                       \
        unsigned short codeA = 0x10000 - 0xE52;                                                \
        unsigned short codeB = 0x10000 - 0xE38;                                                \
        bool found = KeyPressed(codeA);                                                        \
        if (!found) {                                                                          \
            found = KeyPressed(codeB);                                                         \
        }                                                                                        \
        if (found) {                                                                           \
            if (strlen(buf) != 0) {                                                            \
                buf[strlen(buf) - 1] = 0;                                                      \
            }                                                                                  \
        }                                                                                        \
    } while (0)

extern "C" void fn_8008510C(char* buf) {
    MINDOWS_APPEND_CHAR(buf, '0', 0x10000 - 0xED0);
    MINDOWS_APPEND_CHAR(buf, '1', 0x10000 - 0xECF);
    MINDOWS_APPEND_CHAR(buf, '2', 0x10000 - 0xECE);
    MINDOWS_APPEND_CHAR(buf, '3', 0x10000 - 0xECD);
    MINDOWS_APPEND_CHAR(buf, '4', 0x10000 - 0xECC);
    MINDOWS_APPEND_CHAR(buf, '5', 0x10000 - 0xECB);
    MINDOWS_APPEND_CHAR(buf, '6', 0x10000 - 0xECA);
    MINDOWS_APPEND_CHAR(buf, '7', 0x10000 - 0xEC9);
    MINDOWS_APPEND_CHAR(buf, '8', 0x10000 - 0xEC8);
    MINDOWS_APPEND_CHAR(buf, '9', 0x10000 - 0xEC7);
    MINDOWS_APPEND_CHAR(buf, '.', 0x10000 - 0xED2);
    MINDOWS_APPEND_CHAR(buf, '-', 0x10000 - 0xED3);
    MINDOWS_BACKSPACE(buf);
}

namespace atn {

void MindowsInt::Activate() {
    fn_8008510C(mText);
    if (mNotifyFlag != 0 && mCallback != 0) {
        mCallback(mListener, (int**)&mValue);
    }
}

void MindowsFloat::Activate() {
    fn_8008510C(mText);
    if (mNotifyFlag != 0 && mCallback != 0) {
        mCallback(mListener, (int**)&mValue);
    }
}

void MindowsRadian::Activate() {
    fn_8008510C(mText);
    if (mNotifyFlag != 0 && mCallback != 0) {
        mCallback(mListener, (int**)&mValue);
    }
}

}  // namespace atn

#define MINDOWS_APPEND_UINT(c, code2, out)                                                     \
    do {                                                                                       \
        unsigned short code2v = code2;                                                         \
        bool found = KeyPressed(c);                                                            \
        if (!found) {                                                                          \
            found = KeyPressed(code2v);                                                        \
        }                                                                                        \
        if (found) {                                                                           \
            int len = (int)strlen(mText);                                                      \
            mText[len] = out;                                                                  \
            mText[len + 1] = 0;                                                                \
        }                                                                                        \
    } while (0)

namespace atn {

void MindowsUInt::Activate() {
    MINDOWS_APPEND_UINT('0', 0x10000 - 0xED0, '0');
    MINDOWS_APPEND_UINT('1', 0x10000 - 0xECF, '1');
    MINDOWS_APPEND_UINT('2', 0x10000 - 0xECE, '2');
    MINDOWS_APPEND_UINT('3', 0x10000 - 0xECD, '3');
    MINDOWS_APPEND_UINT('4', 0x10000 - 0xECC, '4');
    MINDOWS_APPEND_UINT('5', 0x10000 - 0xECB, '5');
    MINDOWS_APPEND_UINT('6', 0x10000 - 0xECA, '6');
    MINDOWS_APPEND_UINT('7', 0x10000 - 0xEC9, '7');
    MINDOWS_APPEND_UINT('8', 0x10000 - 0xEC8, '8');
    MINDOWS_APPEND_UINT('9', 0x10000 - 0xEC7, '9');
    MINDOWS_APPEND_UINT('A', 'a', 'a');
    MINDOWS_APPEND_UINT('B', 'b', 'b');
    MINDOWS_APPEND_UINT('C', 'c', 'c');
    MINDOWS_APPEND_UINT('D', 'd', 'd');
    MINDOWS_APPEND_UINT('E', 'e', 'e');
    MINDOWS_APPEND_UINT('F', 'f', 'f');
    do {
        unsigned short codeA = 0x10000 - 0xE52;
        unsigned short codeB = 0x10000 - 0xE38;
        bool found = KeyPressed(codeA);
        if (!found) {
            found = KeyPressed(codeB);
        }
        if (found) {
            mText[strlen(mText) - 1] = 0;
        }
    } while (0);
    if (mNotifyFlag != 0 && mCallback != 0) {
        mCallback(mListener, (int**)&mValue);
    }
}

void MindowsInt::Draw(MindowsDrawParam* param, int indent, int* rowCounter) {
    if (*rowCounter < param->mLastRow) {
        if (param->mFirstRow <= *rowCounter) {
            float y = param->mY + lbl_80880BD0 * (float)(*rowCounter - param->mFirstRow);
            if (param->mSelected == *rowCounter) {
                int color = 0xFF8080FF;
                if (param->mEditFlag != 0) {
                    color = 0xFF808000;
                }
                fn_80060D58(lbl_8087EEB0, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            fn_800616C0(lbl_8087EEB0, mName, -1, 0, 0, 0,
                        param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            if (param->mSelected == *rowCounter && param->mEditFlag != 0) {
                float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(mText);
                fn_800616C0(lbl_8087EEB0, mText, -1, 0, 0, 0,
                            x, y,
                            lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            } else {
                char buf[32];
                sprintf(buf, lbl_807321F0, *mValue);
                float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf);
                fn_800616C0(lbl_8087EEB0, buf, -1, 0, 0, 0,
                            x, y,
                            lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            }
        }
        (*rowCounter)++;
    }
}

void MindowsUInt::Draw(MindowsDrawParam* param, int indent, int* rowCounter) {
    if (*rowCounter < param->mLastRow) {
        if (param->mFirstRow <= *rowCounter) {
            float y = param->mY + lbl_80880BD0 * (float)(*rowCounter - param->mFirstRow);
            if (param->mSelected == *rowCounter) {
                int color = 0xFF8080FF;
                if (param->mEditFlag != 0) {
                    color = 0xFF808000;
                }
                fn_80060D58(lbl_8087EEB0, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            fn_800616C0(lbl_8087EEB0, mName, -1, 0, 0, 0,
                        param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            if (param->mSelected == *rowCounter && param->mEditFlag != 0) {
                float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(mText);
                fn_800616C0(lbl_8087EEB0, mText, -1, 0, 0, 0,
                            x, y,
                            lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            } else {
                char buf[32];
                sprintf(buf, lbl_807321F0 + 6, *mValue);
                float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf);
                fn_800616C0(lbl_8087EEB0, buf, -1, 0, 0, 0,
                            x, y,
                            lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            }
        }
        (*rowCounter)++;
    }
}

void MindowsFloat::Draw(MindowsDrawParam* param, int indent, int* rowCounter) {
    if (*rowCounter < param->mLastRow) {
        if (param->mFirstRow <= *rowCounter) {
            float y = param->mY + lbl_80880BD0 * (float)(*rowCounter - param->mFirstRow);
            if (param->mSelected == *rowCounter) {
                int color = 0xFF8080FF;
                if (param->mEditFlag != 0) {
                    color = 0xFF808000;
                }
                fn_80060D58(lbl_8087EEB0, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            fn_800616C0(lbl_8087EEB0, mName, -1, 0, 0, 0,
                        param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            if (param->mSelected == *rowCounter && param->mEditFlag != 0) {
                float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(mText);
                fn_800616C0(lbl_8087EEB0, mText, -1, 0, 0, 0,
                            x, y,
                            lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            } else {
                char buf[32];
                sprintf(buf, lbl_807321F0 + 0xB, *mValue);
                float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf);
                fn_800616C0(lbl_8087EEB0, buf, -1, 0, 0, 0,
                            x, y,
                            lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            }
        }
        (*rowCounter)++;
    }
}

void MindowsRadian::Draw(MindowsDrawParam* param, int indent, int* rowCounter) {
    if (*rowCounter < param->mLastRow) {
        if (param->mFirstRow <= *rowCounter) {
            float y = param->mY + lbl_80880BD0 * (float)(*rowCounter - param->mFirstRow);
            if (param->mSelected == *rowCounter) {
                int color = 0xFF8080FF;
                if (param->mEditFlag != 0) {
                    color = 0xFF808000;
                }
                fn_80060D58(lbl_8087EEB0, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            fn_800616C0(lbl_8087EEB0, mName, -1, 0, 0, 0,
                        param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            if (param->mSelected == *rowCounter && param->mEditFlag != 0) {
                float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(mText);
                fn_800616C0(lbl_8087EEB0, mText, -1, 0, 0, 0,
                            x, y,
                            lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            } else {
                char buf[32];
                sprintf(buf, lbl_807321F0 + 0xB, *mValue * lbl_80880BE4);
                float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf);
                fn_800616C0(lbl_8087EEB0, buf, -1, 0, 0, 0,
                            x, y,
                            lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            }
        }
        (*rowCounter)++;
    }
}

void MindowsBool::Draw(MindowsDrawParam* param, int indent, int* rowCounter) {
    if (*rowCounter < param->mLastRow) {
        if (param->mFirstRow <= *rowCounter) {
            float y = param->mY + lbl_80880BD0 * (float)(*rowCounter - param->mFirstRow);
            if (param->mSelected == *rowCounter) {
                int color = 0xFF8080FF;
                fn_80060D58(lbl_8087EEB0, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            fn_800616C0(lbl_8087EEB0, mName, -1, 0, 0, 0,
                        param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            char buf[32];
            sprintf(buf, lbl_807321F0 + 0x10, *mValue != 0 ? lbl_807321F0 + 0x13 : lbl_807321F0 + 0x18);
            float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf);
            fn_800616C0(lbl_8087EEB0, buf, -1, 0, 0, 0,
                        x, y,
                        lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
        }
        (*rowCounter)++;
    }
}

void MindowsFlag::Draw(MindowsDrawParam* param, int indent, int* rowCounter) {
    if (*rowCounter < param->mLastRow) {
        if (param->mFirstRow <= *rowCounter) {
            float y = param->mY + lbl_80880BD0 * (float)(*rowCounter - param->mFirstRow);
            if (param->mSelected == *rowCounter) {
                int color = 0xFF8080FF;
                fn_80060D58(lbl_8087EEB0, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            fn_800616C0(lbl_8087EEB0, mName, -1, 0, 0, 0,
                        param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            char buf[32];
            sprintf(buf, lbl_807321F0 + 0x10, (*mValue & mMask) == mMask ? lbl_807321F0 + 0x13 : lbl_807321F0 + 0x18);
            float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf);
            fn_800616C0(lbl_8087EEB0, buf, -1, 0, 0, 0,
                        x, y,
                        lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
        }
        (*rowCounter)++;
    }
}

void MindowsFolder::Draw(MindowsDrawParam* param, int indent, int* rowCounter) {
    if (*rowCounter < param->mLastRow) {
        if (param->mFirstRow <= *rowCounter) {
            float y = param->mY + lbl_80880BD0 * (float)(*rowCounter - param->mFirstRow);
            if (param->mSelected == *rowCounter) {
                int color = 0xFF8080FF;
                fn_80060D58(lbl_8087EEB0, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            char buf[32];
            sprintf(buf, lbl_807321F0 + 0x1E, mOpen != 0 ? '-' : '+', mName);
            fn_800616C0(lbl_8087EEB0, buf, -1, 0, 0, 0,
                        param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
        }
        (*rowCounter)++;
        if (mOpen != 0) {
            for (MindowsCommon* child = mFirstChild; child != 0; child = child->mNext) {
                child->Draw(param, indent + 1, rowCounter);
            }
        }
    }
}

}  // namespace atn

namespace atn {

void Mindows::DeleteParam(MindowsCommon* param) {
    MindowsCommon* parent = param->mParent;
    if (parent != 0 && &mTemp != param) {
        parent->RemoveChild(param);
        delete param;
    }
}

}  // namespace atn

namespace gmk {

void GetScriptParamInt(atn::Task* obj, const char* name, int* dest, int min, int max, int step,
                       int callback, int listener) {
    atn::MindowsFolder* parent = (atn::MindowsFolder*)obj;
    atn::MindowsInt* item = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        atn::MindowsInt(parent, name, dest, min, max, step);
    if (item != 0) {
        item->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
        if (parent->mFirstChild == 0) {
            parent->mFirstChild = item;
            parent->mLastChild = item;
        } else {
            parent->mLastChild->mNext = item;
            parent->mLastChild = item;
        }
    }
}

void GetScriptParamUInt(atn::Task* obj, const char* name, unsigned int* dest, unsigned int min,
                        unsigned int max, unsigned int step, int callback, int listener) {
    atn::MindowsFolder* parent = (atn::MindowsFolder*)obj;
    atn::MindowsUInt* item = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        atn::MindowsUInt(parent, name, dest, min, max, step);
    if (item != 0) {
        item->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
        if (parent->mFirstChild == 0) {
            parent->mFirstChild = item;
            parent->mLastChild = item;
        } else {
            parent->mLastChild->mNext = item;
            parent->mLastChild = item;
        }
    }
}

void GetScriptParamFloat(atn::Task* obj, const char* name, float* dest, float min, float max, float step,
                         int callback, int listener) {
    atn::MindowsFolder* parent = (atn::MindowsFolder*)obj;
    atn::MindowsFloat* item = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        atn::MindowsFloat(parent, name, dest, min, max, step);
    if (item != 0) {
        item->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
        if (parent->mFirstChild == 0) {
            parent->mFirstChild = item;
            parent->mLastChild = item;
        } else {
            parent->mLastChild->mNext = item;
            parent->mLastChild = item;
        }
    }
}

void GetScriptParamRadian(atn::Task* obj, const char* name, float* dest, float min, float max, float step,
                          int callback, int listener) {
    atn::MindowsFolder* parent = (atn::MindowsFolder*)obj;
    atn::MindowsRadian* item = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        atn::MindowsRadian(parent, name, dest, min, max, step);
    if (item != 0) {
        item->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
        if (parent->mFirstChild == 0) {
            parent->mFirstChild = item;
            parent->mLastChild = item;
        } else {
            parent->mLastChild->mNext = item;
            parent->mLastChild = item;
        }
    }
}

void GetScriptParamBool(atn::Task* obj, const char* name, int* dest, int callback, int listener) {
    atn::MindowsFolder* parent = (atn::MindowsFolder*)obj;
    atn::MindowsBool* item = new (fn_80084320(0x5C, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        atn::MindowsBool(parent, name, dest);
    if (item != 0) {
        item->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
        if (parent->mFirstChild == 0) {
            parent->mFirstChild = item;
            parent->mLastChild = item;
        } else {
            parent->mLastChild->mNext = item;
            parent->mLastChild = item;
        }
    }
}

void GetScriptParamFlag(atn::Task* obj, const char* name, unsigned int* dest, unsigned int mask,
                        int callback, int listener) {
    atn::MindowsFolder* parent = (atn::MindowsFolder*)obj;
    atn::MindowsFlag* item = new (fn_80084320(0x60, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        atn::MindowsFlag(parent, name, dest, mask);
    if (item != 0) {
        item->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
        if (parent->mFirstChild == 0) {
            parent->mFirstChild = item;
            parent->mLastChild = item;
        } else {
            parent->mLastChild->mNext = item;
            parent->mLastChild = item;
        }
    }
}

void GetScriptParamFloat2(atn::Task* obj, const char* name, float* value, float min, float max, float step,
                          int callback, int listener) {
    atn::MindowsFolder* parent = (atn::MindowsFolder*)obj;
    atn::MindowsFolder* folder = new (fn_80084320(0x64, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        atn::MindowsFolder(parent, name);
    if (folder != 0) {
        atn::MindowsFloat* x = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsFloat(folder, lbl_807321F0 + 0x24, value, min, max, step);
        if (x != 0) {
            x->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = x;
                folder->mLastChild = x;
            } else {
                folder->mLastChild->mNext = x;
                folder->mLastChild = x;
            }
        }
        atn::MindowsFloat* y = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsFloat(folder, lbl_807321F0 + 0x26, value + 1, min, max, step);
        if (y != 0) {
            y->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = y;
                folder->mLastChild = y;
            } else {
                folder->mLastChild->mNext = y;
                folder->mLastChild = y;
            }
        }
        if (parent->mFirstChild == 0) {
            parent->mFirstChild = folder;
            parent->mLastChild = folder;
        } else {
            parent->mLastChild->mNext = folder;
            parent->mLastChild = folder;
        }
    }
}

void GetScriptParamFloat3(atn::Task* obj, const char* name, float* value, float min, float max, float step,
                          int callback, int listener) {
    atn::MindowsFolder* parent = (atn::MindowsFolder*)obj;
    atn::MindowsFolder* folder = new (fn_80084320(0x64, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        atn::MindowsFolder(parent, name);
    if (folder != 0) {
        atn::MindowsFloat* x = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsFloat(folder, lbl_807321F0 + 0x24, value, min, max, step);
        if (x != 0) {
            x->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = x;
                folder->mLastChild = x;
            } else {
                folder->mLastChild->mNext = x;
                folder->mLastChild = x;
            }
        }
        atn::MindowsFloat* y = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsFloat(folder, lbl_807321F0 + 0x26, value + 1, min, max, step);
        if (y != 0) {
            y->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = y;
                folder->mLastChild = y;
            } else {
                folder->mLastChild->mNext = y;
                folder->mLastChild = y;
            }
        }
        atn::MindowsFloat* z = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsFloat(folder, lbl_807321F0 + 0x28, value + 2, min, max, step);
        if (z != 0) {
            z->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = z;
                folder->mLastChild = z;
            } else {
                folder->mLastChild->mNext = z;
                folder->mLastChild = z;
            }
        }
        if (parent->mFirstChild == 0) {
            parent->mFirstChild = folder;
            parent->mLastChild = folder;
        } else {
            parent->mLastChild->mNext = folder;
            parent->mLastChild = folder;
        }
    }
}

void GetScriptParamFloat4(atn::Task* obj, const char* name, float* value, float min, float max, float step,
                          int callback, int listener) {
    atn::MindowsFolder* parent = (atn::MindowsFolder*)obj;
    atn::MindowsFolder* folder = new (fn_80084320(0x64, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        atn::MindowsFolder(parent, name);
    if (folder != 0) {
        atn::MindowsFloat* x = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsFloat(folder, lbl_807321F0 + 0x24, value, min, max, step);
        if (x != 0) {
            x->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = x;
                folder->mLastChild = x;
            } else {
                folder->mLastChild->mNext = x;
                folder->mLastChild = x;
            }
        }
        atn::MindowsFloat* y = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsFloat(folder, lbl_807321F0 + 0x26, value + 1, min, max, step);
        if (y != 0) {
            y->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = y;
                folder->mLastChild = y;
            } else {
                folder->mLastChild->mNext = y;
                folder->mLastChild = y;
            }
        }
        atn::MindowsFloat* z = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsFloat(folder, lbl_807321F0 + 0x28, value + 2, min, max, step);
        if (z != 0) {
            z->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = z;
                folder->mLastChild = z;
            } else {
                folder->mLastChild->mNext = z;
                folder->mLastChild = z;
            }
        }
        atn::MindowsFloat* w = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsFloat(folder, lbl_807321F0 + 0x2A, value + 3, min, max, step);
        if (w != 0) {
            w->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = w;
                folder->mLastChild = w;
            } else {
                folder->mLastChild->mNext = w;
                folder->mLastChild = w;
            }
        }
        if (parent->mFirstChild == 0) {
            parent->mFirstChild = folder;
            parent->mLastChild = folder;
        } else {
            parent->mLastChild->mNext = folder;
            parent->mLastChild = folder;
        }
    }
}

void GetScriptParamRadian3(atn::Task* obj, const char* name, float* value, float min, float max, float step,
                           int callback, int listener) {
    atn::MindowsFolder* parent = (atn::MindowsFolder*)obj;
    atn::MindowsFolder* folder = new (fn_80084320(0x64, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        atn::MindowsFolder(parent, name);
    if (folder != 0) {
        atn::MindowsRadian* x = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsRadian(folder, lbl_807321F0 + 0x24, value, min, max, step);
        if (x != 0) {
            x->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = x;
                folder->mLastChild = x;
            } else {
                folder->mLastChild->mNext = x;
                folder->mLastChild = x;
            }
        }
        atn::MindowsRadian* y = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsRadian(folder, lbl_807321F0 + 0x26, value + 1, min, max, step);
        if (y != 0) {
            y->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = y;
                folder->mLastChild = y;
            } else {
                folder->mLastChild->mNext = y;
                folder->mLastChild = y;
            }
        }
        atn::MindowsRadian* z = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsRadian(folder, lbl_807321F0 + 0x28, value + 2, min, max, step);
        if (z != 0) {
            z->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = z;
                folder->mLastChild = z;
            } else {
                folder->mLastChild->mNext = z;
                folder->mLastChild = z;
            }
        }
        if (parent->mFirstChild == 0) {
            parent->mFirstChild = folder;
            parent->mLastChild = folder;
        } else {
            parent->mLastChild->mNext = folder;
            parent->mLastChild = folder;
        }
    }
}

void GetScriptParamColorRGBA(atn::Task* obj, const char* name, float* value, float min, float max, float step,
                            int callback, int listener) {
    atn::MindowsFolder* parent = (atn::MindowsFolder*)obj;
    atn::MindowsFolder* folder = new (fn_80084320(0x64, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        atn::MindowsFolder(parent, name);
    if (folder != 0) {
        atn::MindowsFloat* r = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsFloat(folder, lbl_807321F0 + 0x2C, value, min, max, step);
        if (r != 0) {
            r->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = r;
                folder->mLastChild = r;
            } else {
                folder->mLastChild->mNext = r;
                folder->mLastChild = r;
            }
        }
        atn::MindowsFloat* g = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsFloat(folder, lbl_807321F0 + 0x2E, value + 1, min, max, step);
        if (g != 0) {
            g->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = g;
                folder->mLastChild = g;
            } else {
                folder->mLastChild->mNext = g;
                folder->mLastChild = g;
            }
        }
        atn::MindowsFloat* b = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsFloat(folder, lbl_807321F0 + 0x30, value + 2, min, max, step);
        if (b != 0) {
            b->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = b;
                folder->mLastChild = b;
            } else {
                folder->mLastChild->mNext = b;
                folder->mLastChild = b;
            }
        }
        atn::MindowsFloat* a = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsFloat(folder, lbl_807321F0 + 0x32, value + 3, min, max, step);
        if (a != 0) {
            a->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = a;
                folder->mLastChild = a;
            } else {
                folder->mLastChild->mNext = a;
                folder->mLastChild = a;
            }
        }
        if (parent->mFirstChild == 0) {
            parent->mFirstChild = folder;
            parent->mLastChild = folder;
        } else {
            parent->mLastChild->mNext = folder;
            parent->mLastChild = folder;
        }
    }
}

void GetScriptParamColorRGB(atn::Task* obj, const char* name, float* value, float min, float max, float step,
                             int callback, int listener) {
    atn::MindowsFolder* parent = (atn::MindowsFolder*)obj;
    atn::MindowsFolder* folder = new (fn_80084320(0x64, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        atn::MindowsFolder(parent, name);
    if (folder != 0) {
        atn::MindowsFloat* r = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsFloat(folder, lbl_807321F0 + 0x2C, value, min, max, step);
        if (r != 0) {
            r->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = r;
                folder->mLastChild = r;
            } else {
                folder->mLastChild->mNext = r;
                folder->mLastChild = r;
            }
        }
        atn::MindowsFloat* g = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsFloat(folder, lbl_807321F0 + 0x2E, value + 1, min, max, step);
        if (g != 0) {
            g->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = g;
                folder->mLastChild = g;
            } else {
                folder->mLastChild->mNext = g;
                folder->mLastChild = g;
            }
        }
        atn::MindowsFloat* b = new (fn_80084320(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            atn::MindowsFloat(folder, lbl_807321F0 + 0x30, value + 2, min, max, step);
        if (b != 0) {
            b->SetListener((atn::MindowsCallback)callback, (atn::MindowsListener*)listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = b;
                folder->mLastChild = b;
            } else {
                folder->mLastChild->mNext = b;
                folder->mLastChild = b;
            }
        }
        if (parent->mFirstChild == 0) {
            parent->mFirstChild = folder;
            parent->mLastChild = folder;
        } else {
            parent->mLastChild->mNext = folder;
            parent->mLastChild = folder;
        }
    }
}

atn::MindowsFolder* GetScriptObject(atn::Task* obj, char* nameBuf) {
    atn::MindowsFolder* parent = (atn::MindowsFolder*)obj;
    atn::MindowsFolder* folder = new (fn_80084320(0x64, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        atn::MindowsFolder(parent, nameBuf);
    if (folder != 0) {
        if (parent->mFirstChild == 0) {
            parent->mFirstChild = folder;
            parent->mLastChild = folder;
        } else {
            parent->mLastChild->mNext = folder;
            parent->mLastChild = folder;
        }
        return folder;
    }
    return &gShakeCameraScriptObject->mTemp;
}

void InitMindows(atn::Task* task) {
    if (gShakeCameraScriptObject != 0) {
        return;
    }
    atn::Mindows* obj = new (fn_80084320(0xF4, 1, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        atn::Mindows(task);
    gShakeCameraScriptObject = obj;
}

}  // namespace gmk

#undef MINDOWS_KEY_PRESSED
#undef MINDOWS_APPEND_CHAR
#undef MINDOWS_BACKSPACE
#undef MINDOWS_APPEND_UINT
