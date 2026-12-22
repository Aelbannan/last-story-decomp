#include "atn/MindowsCommon.h"
#include "atn/DrawHelper.h"
#include "atn/Color.h"
#include "atn/Mindows.h"
#include "atn/MindowsBool.h"
#include "atn/MindowsFlag.h"
#include "atn/MindowsFloat.h"
#include "atn/MindowsFolder.h"
#include "atn/MindowsInt.h"
#include "atn/MindowsRadian.h"
#include "atn/MindowsUInt.h"
#include "atn/StringUtil.h"
#include "atn/Vector2.h"
#include "atn/Vector3.h"
#include "atn/Vector4.h"

template <typename T>
inline T* operator new(unsigned long, T* ptr) {
    return ptr;
}

extern "C" unsigned long strlen(const char* str);
extern "C" int sprintf(char* dst, const char* fmt, ...);
extern "C" int sscanf(const char* str, const char* fmt, ...);

namespace atn {


struct MindowsKeyGlobal {
    char mPad0[0x9C];                  // +0x00
    int mKeyTable[0x33D];              // +0x9C
    int mActive;                       // +0xD90
};

}  // namespace atn

extern "C" atn::MindowsKeyGlobal* lbl_8087EEF0;
extern "C" int fn_8007708C(atn::MindowsKeyGlobal* global, int* keyTable, unsigned short code);
extern "C" char* __nw__FUl9MemoryTagPCcPCci(unsigned int size, int type, const char* file, const char* file2, int flag);
extern "C" void fn_80060D58(atn::DrawHelper* helper, int color, float x, float y, float z, float width);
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

inline Mindows::Mindows(Task* task)
    : mTask(task), mField04(0), mField08(0), mField0C(0),
      mRoot(0, lbl_807321F0 + 0x34), mTemp(0, lbl_807321F0 + 0x41),
      mFieldD8(lbl_80880BE8), mFieldDC(lbl_80880BEC), mFieldE0(lbl_80880BF0),
      mFieldE4(lbl_80880BF4), mFieldE8(0), mFieldEC(0), mFieldF0(0) {
    mRoot.Activate();
}

}  // namespace atn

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
        *mValue = atn::atoi(mText);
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
        *mValue = atn::atof(mText);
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
        *mValue = atn::atof(mText) * lbl_80880BE0;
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
        if (KeyPressed(c) || KeyPressed(code2)) {                                              \
            if (strlen(buf) < 62) {                                                            \
                char* p = buf + strlen(buf);                                                   \
                *p = c;                                                                        \
                p[1] = 0;                                                                      \
            }                                                                                  \
        }                                                                                      \
    } while (0)

#define MINDOWS_BACKSPACE(buf)                                                                 \
    do {                                                                                       \
        if (KeyPressed(0x10000 - 0xE52) || KeyPressed(0x10000 - 0xE38)) {                      \
            if (strlen(buf)) {                                                                 \
                char* end = buf + strlen(buf) - 1;                                             \
                *end = 0;                                                                      \
            }                                                                                  \
        }                                                                                      \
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
        if (KeyPressed(c) || KeyPressed(code2)) {                                              \
            int len = (int)strlen(mText);                                                      \
            mText[len] = out;                                                                  \
            mText[len + 1] = 0;                                                                \
        }                                                                                      \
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
    if (KeyPressed(0x10000 - 0xE52) || KeyPressed(0x10000 - 0xE38)) {
        char* end = mText + strlen(mText) - 1;
        *end = 0;
    }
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
                fn_80060D58(atn::DrawHelper::instance_, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            atn::DrawHelper::instance_->DrawFont(param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, mName, -1, 0, 0, lbl_80880BD8, 0);
            if (param->mSelected == *rowCounter && param->mEditFlag != 0) {
                float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(mText);
                atn::DrawHelper::instance_->DrawFont(x, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, mText, -1, 0, 0, lbl_80880BD8, 0);
            } else {
                char buf[32];
                sprintf(buf, lbl_807321F0, *mValue);
                float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf);
                atn::DrawHelper::instance_->DrawFont(x, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, buf, -1, 0, 0, lbl_80880BD8, 0);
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
                fn_80060D58(atn::DrawHelper::instance_, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            atn::DrawHelper::instance_->DrawFont(param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, mName, -1, 0, 0, lbl_80880BD8, 0);
            if (param->mSelected == *rowCounter && param->mEditFlag != 0) {
                float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(mText);
                atn::DrawHelper::instance_->DrawFont(x, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, mText, -1, 0, 0, lbl_80880BD8, 0);
            } else {
                char buf[32];
                sprintf(buf, lbl_807321F0 + 6, *mValue);
                float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf);
                atn::DrawHelper::instance_->DrawFont(x, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, buf, -1, 0, 0, lbl_80880BD8, 0);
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
                fn_80060D58(atn::DrawHelper::instance_, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            atn::DrawHelper::instance_->DrawFont(param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, mName, -1, 0, 0, lbl_80880BD8, 0);
            if (param->mSelected == *rowCounter && param->mEditFlag != 0) {
                float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(mText);
                atn::DrawHelper::instance_->DrawFont(x, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, mText, -1, 0, 0, lbl_80880BD8, 0);
            } else {
                char buf[32];
                sprintf(buf, lbl_807321F0 + 0xB, *mValue);
                float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf);
                atn::DrawHelper::instance_->DrawFont(x, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, buf, -1, 0, 0, lbl_80880BD8, 0);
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
                fn_80060D58(atn::DrawHelper::instance_, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            atn::DrawHelper::instance_->DrawFont(param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, mName, -1, 0, 0, lbl_80880BD8, 0);
            if (param->mSelected == *rowCounter && param->mEditFlag != 0) {
                float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(mText);
                atn::DrawHelper::instance_->DrawFont(x, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, mText, -1, 0, 0, lbl_80880BD8, 0);
            } else {
                char buf[32];
                sprintf(buf, lbl_807321F0 + 0xB, *mValue * lbl_80880BE4);
                float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf);
                atn::DrawHelper::instance_->DrawFont(x, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, buf, -1, 0, 0, lbl_80880BD8, 0);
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
                fn_80060D58(atn::DrawHelper::instance_, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            atn::DrawHelper::instance_->DrawFont(param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, mName, -1, 0, 0, lbl_80880BD8, 0);
            char buf[32];
            sprintf(buf, lbl_807321F0 + 0x10, *mValue != 0 ? lbl_807321F0 + 0x13 : lbl_807321F0 + 0x18);
            float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf);
            atn::DrawHelper::instance_->DrawFont(x, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, buf, -1, 0, 0, lbl_80880BD8, 0);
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
                fn_80060D58(atn::DrawHelper::instance_, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            atn::DrawHelper::instance_->DrawFont(param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, mName, -1, 0, 0, lbl_80880BD8, 0);
            char buf[32];
            sprintf(buf, lbl_807321F0 + 0x10, (*mValue & mMask) == mMask ? lbl_807321F0 + 0x13 : lbl_807321F0 + 0x18);
            float x = param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf);
            atn::DrawHelper::instance_->DrawFont(x, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, buf, -1, 0, 0, lbl_80880BD8, 0);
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
                fn_80060D58(atn::DrawHelper::instance_, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            char buf[32];
            sprintf(buf, lbl_807321F0 + 0x1E, mOpen != 0 ? '-' : '+', mName);
            atn::DrawHelper::instance_->DrawFont(param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, buf, -1, 0, 0, lbl_80880BD8, 0);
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

namespace atn {

void MindowsFolder::AddInt(const char* name, int* dest, int min, int max, int step,
                       MindowsCallback callback, MindowsListener* listener) {
    MindowsInt* item = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        MindowsInt(this, name, dest, min, max, step);
    if (item != 0) {
        item->SetListener(callback, listener);
        if (mFirstChild == 0) {
            mFirstChild = item;
            mLastChild = item;
        } else {
            mLastChild->mNext = item;
            mLastChild = item;
        }
    }
}

void MindowsFolder::AddUInt(const char* name, unsigned int* dest, unsigned int min,
                        unsigned int max, unsigned int step, MindowsCallback callback, MindowsListener* listener) {
    MindowsUInt* item = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        MindowsUInt(this, name, dest, min, max, step);
    if (item != 0) {
        item->SetListener(callback, listener);
        if (mFirstChild == 0) {
            mFirstChild = item;
            mLastChild = item;
        } else {
            mLastChild->mNext = item;
            mLastChild = item;
        }
    }
}

void MindowsFolder::AddFloat(const char* name, float* dest, float min, float max, float step,
                         MindowsCallback callback, MindowsListener* listener) {
    MindowsFloat* item = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        MindowsFloat(this, name, dest, min, max, step);
    if (item != 0) {
        item->SetListener(callback, listener);
        if (mFirstChild == 0) {
            mFirstChild = item;
            mLastChild = item;
        } else {
            mLastChild->mNext = item;
            mLastChild = item;
        }
    }
}

void MindowsFolder::AddRadian(const char* name, float* dest, float min, float max, float step,
                          MindowsCallback callback, MindowsListener* listener) {
    MindowsRadian* item = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        MindowsRadian(this, name, dest, min, max, step);
    if (item != 0) {
        item->SetListener(callback, listener);
        if (mFirstChild == 0) {
            mFirstChild = item;
            mLastChild = item;
        } else {
            mLastChild->mNext = item;
            mLastChild = item;
        }
    }
}

void MindowsFolder::AddBool(const char* name, int* dest, MindowsCallback callback, MindowsListener* listener) {
    MindowsBool* item = new (__nw__FUl9MemoryTagPCcPCci(0x5C, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        MindowsBool(this, name, dest);
    if (item != 0) {
        item->SetListener(callback, listener);
        if (mFirstChild == 0) {
            mFirstChild = item;
            mLastChild = item;
        } else {
            mLastChild->mNext = item;
            mLastChild = item;
        }
    }
}

void MindowsFolder::AddFlag(const char* name, unsigned int* dest, unsigned int mask,
                        MindowsCallback callback, MindowsListener* listener) {
    MindowsFlag* item = new (__nw__FUl9MemoryTagPCcPCci(0x60, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        MindowsFlag(this, name, dest, mask);
    if (item != 0) {
        item->SetListener(callback, listener);
        if (mFirstChild == 0) {
            mFirstChild = item;
            mLastChild = item;
        } else {
            mLastChild->mNext = item;
            mLastChild = item;
        }
    }
}

void MindowsFolder::AddVector2(const char* name, Vector2* value, float min, float max, float step,
                          MindowsCallback callback, MindowsListener* listener) {
    MindowsFolder* folder = new (__nw__FUl9MemoryTagPCcPCci(0x64, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        MindowsFolder(this, name);
    if (folder != 0) {
        MindowsFloat* x = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsFloat(folder, lbl_807321F0 + 0x24, &value->x, min, max, step);
        if (x != 0) {
            x->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = x;
                folder->mLastChild = x;
            } else {
                folder->mLastChild->mNext = x;
                folder->mLastChild = x;
            }
        }
        MindowsFloat* y = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsFloat(folder, lbl_807321F0 + 0x26, &value->y, min, max, step);
        if (y != 0) {
            y->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = y;
                folder->mLastChild = y;
            } else {
                folder->mLastChild->mNext = y;
                folder->mLastChild = y;
            }
        }
        if (mFirstChild == 0) {
            mFirstChild = folder;
            mLastChild = folder;
        } else {
            mLastChild->mNext = folder;
            mLastChild = folder;
        }
    }
}

void MindowsFolder::AddVector3(const char* name, Vector3* value, float min, float max, float step,
                          MindowsCallback callback, MindowsListener* listener) {
    MindowsFolder* folder = new (__nw__FUl9MemoryTagPCcPCci(0x64, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        MindowsFolder(this, name);
    if (folder != 0) {
        MindowsFloat* x = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsFloat(folder, lbl_807321F0 + 0x24, &value->x, min, max, step);
        if (x != 0) {
            x->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = x;
                folder->mLastChild = x;
            } else {
                folder->mLastChild->mNext = x;
                folder->mLastChild = x;
            }
        }
        MindowsFloat* y = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsFloat(folder, lbl_807321F0 + 0x26, &value->y, min, max, step);
        if (y != 0) {
            y->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = y;
                folder->mLastChild = y;
            } else {
                folder->mLastChild->mNext = y;
                folder->mLastChild = y;
            }
        }
        MindowsFloat* z = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsFloat(folder, lbl_807321F0 + 0x28, &value->z, min, max, step);
        if (z != 0) {
            z->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = z;
                folder->mLastChild = z;
            } else {
                folder->mLastChild->mNext = z;
                folder->mLastChild = z;
            }
        }
        if (mFirstChild == 0) {
            mFirstChild = folder;
            mLastChild = folder;
        } else {
            mLastChild->mNext = folder;
            mLastChild = folder;
        }
    }
}

void MindowsFolder::AddVector4(const char* name, Vector4* value, float min, float max, float step,
                          MindowsCallback callback, MindowsListener* listener) {
    MindowsFolder* folder = new (__nw__FUl9MemoryTagPCcPCci(0x64, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        MindowsFolder(this, name);
    if (folder != 0) {
        MindowsFloat* x = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsFloat(folder, lbl_807321F0 + 0x24, &value->x, min, max, step);
        if (x != 0) {
            x->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = x;
                folder->mLastChild = x;
            } else {
                folder->mLastChild->mNext = x;
                folder->mLastChild = x;
            }
        }
        MindowsFloat* y = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsFloat(folder, lbl_807321F0 + 0x26, &value->y, min, max, step);
        if (y != 0) {
            y->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = y;
                folder->mLastChild = y;
            } else {
                folder->mLastChild->mNext = y;
                folder->mLastChild = y;
            }
        }
        MindowsFloat* z = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsFloat(folder, lbl_807321F0 + 0x28, &value->z, min, max, step);
        if (z != 0) {
            z->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = z;
                folder->mLastChild = z;
            } else {
                folder->mLastChild->mNext = z;
                folder->mLastChild = z;
            }
        }
        MindowsFloat* w = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsFloat(folder, lbl_807321F0 + 0x2A, &value->w, min, max, step);
        if (w != 0) {
            w->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = w;
                folder->mLastChild = w;
            } else {
                folder->mLastChild->mNext = w;
                folder->mLastChild = w;
            }
        }
        if (mFirstChild == 0) {
            mFirstChild = folder;
            mLastChild = folder;
        } else {
            mLastChild->mNext = folder;
            mLastChild = folder;
        }
    }
}

void MindowsFolder::AddVector3Radian(const char* name, Vector3* value, float min, float max, float step,
                           MindowsCallback callback, MindowsListener* listener) {
    MindowsFolder* folder = new (__nw__FUl9MemoryTagPCcPCci(0x64, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        MindowsFolder(this, name);
    if (folder != 0) {
        MindowsRadian* x = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsRadian(folder, lbl_807321F0 + 0x24, &value->x, min, max, step);
        if (x != 0) {
            x->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = x;
                folder->mLastChild = x;
            } else {
                folder->mLastChild->mNext = x;
                folder->mLastChild = x;
            }
        }
        MindowsRadian* y = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsRadian(folder, lbl_807321F0 + 0x26, &value->y, min, max, step);
        if (y != 0) {
            y->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = y;
                folder->mLastChild = y;
            } else {
                folder->mLastChild->mNext = y;
                folder->mLastChild = y;
            }
        }
        MindowsRadian* z = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsRadian(folder, lbl_807321F0 + 0x28, &value->z, min, max, step);
        if (z != 0) {
            z->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = z;
                folder->mLastChild = z;
            } else {
                folder->mLastChild->mNext = z;
                folder->mLastChild = z;
            }
        }
        if (mFirstChild == 0) {
            mFirstChild = folder;
            mLastChild = folder;
        } else {
            mLastChild->mNext = folder;
            mLastChild = folder;
        }
    }
}

void MindowsFolder::AddColorRGBA(const char* name, Color* value, float min, float max, float step,
                            MindowsCallback callback, MindowsListener* listener) {
    MindowsFolder* folder = new (__nw__FUl9MemoryTagPCcPCci(0x64, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        MindowsFolder(this, name);
    if (folder != 0) {
        MindowsFloat* r = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsFloat(folder, lbl_807321F0 + 0x2C, &value->r, min, max, step);
        if (r != 0) {
            r->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = r;
                folder->mLastChild = r;
            } else {
                folder->mLastChild->mNext = r;
                folder->mLastChild = r;
            }
        }
        MindowsFloat* g = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsFloat(folder, lbl_807321F0 + 0x2E, &value->g, min, max, step);
        if (g != 0) {
            g->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = g;
                folder->mLastChild = g;
            } else {
                folder->mLastChild->mNext = g;
                folder->mLastChild = g;
            }
        }
        MindowsFloat* b = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsFloat(folder, lbl_807321F0 + 0x30, &value->b, min, max, step);
        if (b != 0) {
            b->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = b;
                folder->mLastChild = b;
            } else {
                folder->mLastChild->mNext = b;
                folder->mLastChild = b;
            }
        }
        MindowsFloat* a = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsFloat(folder, lbl_807321F0 + 0x32, &value->a, min, max, step);
        if (a != 0) {
            a->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = a;
                folder->mLastChild = a;
            } else {
                folder->mLastChild->mNext = a;
                folder->mLastChild = a;
            }
        }
        if (mFirstChild == 0) {
            mFirstChild = folder;
            mLastChild = folder;
        } else {
            mLastChild->mNext = folder;
            mLastChild = folder;
        }
    }
}

void MindowsFolder::AddColorRGB(const char* name, Color* value, float min, float max, float step,
                             MindowsCallback callback, MindowsListener* listener) {
    MindowsFolder* folder = new (__nw__FUl9MemoryTagPCcPCci(0x64, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        MindowsFolder(this, name);
    if (folder != 0) {
        MindowsFloat* r = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsFloat(folder, lbl_807321F0 + 0x2C, &value->r, min, max, step);
        if (r != 0) {
            r->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = r;
                folder->mLastChild = r;
            } else {
                folder->mLastChild->mNext = r;
                folder->mLastChild = r;
            }
        }
        MindowsFloat* g = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsFloat(folder, lbl_807321F0 + 0x2E, &value->g, min, max, step);
        if (g != 0) {
            g->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = g;
                folder->mLastChild = g;
            } else {
                folder->mLastChild->mNext = g;
                folder->mLastChild = g;
            }
        }
        MindowsFloat* b = new (__nw__FUl9MemoryTagPCcPCci(0xA8, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
            MindowsFloat(folder, lbl_807321F0 + 0x30, &value->b, min, max, step);
        if (b != 0) {
            b->SetListener(callback, listener);
            if (folder->mFirstChild == 0) {
                folder->mFirstChild = b;
                folder->mLastChild = b;
            } else {
                folder->mLastChild->mNext = b;
                folder->mLastChild = b;
            }
        }
        if (mFirstChild == 0) {
            mFirstChild = folder;
            mLastChild = folder;
        } else {
            mLastChild->mNext = folder;
            mLastChild = folder;
        }
    }
}

MindowsFolder* MindowsFolder::AddFolder(const char* name) {
    MindowsFolder* folder = new (__nw__FUl9MemoryTagPCcPCci(0x64, 0xE, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        MindowsFolder(this, name);
    if (folder != 0) {
        if (mFirstChild == 0) {
            mFirstChild = folder;
            mLastChild = folder;
        } else {
            mLastChild->mNext = folder;
            mLastChild = folder;
        }
        return folder;
    }
    return &Mindows::instance_->mTemp;
}

void Mindows::Create(Task* task) {
    if (instance_ != 0) {
        return;
    }
    Mindows* obj = new (__nw__FUl9MemoryTagPCcPCci(0xF4, 1, lbl_807321F0 + 0x23, lbl_807321F0 + 0x23, 0))
        Mindows(task);
    instance_ = obj;
}

}  // namespace atn

#undef MINDOWS_KEY_PRESSED
#undef MINDOWS_APPEND_CHAR
#undef MINDOWS_BACKSPACE
#undef MINDOWS_APPEND_UINT
