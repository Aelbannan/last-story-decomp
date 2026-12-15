#include "atn/MindowsCommon.h"
#include "atn/MindowsBool.h"
#include "atn/MindowsFlag.h"
#include "atn/MindowsFloat.h"
#include "atn/MindowsFolder.h"
#include "atn/MindowsInt.h"
#include "atn/MindowsRadian.h"
#include "atn/MindowsUInt.h"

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
extern "C" int fn_8007708C(atn::MindowsKeyGlobal* global, int* keyTable, int code);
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
extern "C" char lbl_807321F0[];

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
        MindowsCommon* child = mFirstChild;
        while (child != 0) {
            count += child->GetNodeCount();
            child = child->mNext;
        }
    }
    return count;
}

MindowsCommon* MindowsFolder::FindByIndex(int index, int* counter) {
    if (index == *counter) {
        return this;
    }
    (*counter)++;
    if (mOpen == 0) {
        return 0;
    }
    for (MindowsCommon* child = mFirstChild; child != 0; child = child->mNext) {
        MindowsCommon* found = child->FindByIndex(index, counter);
        if (found == 0) {
            continue;
        }
        return found;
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
                int color;
                if (param->mEditFlag != 0) {
                    color = 0xFF808000;
                } else {
                    color = 0xFF807FFF;
                }
                fn_80060D58(lbl_8087EEB0, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            fn_800616C0(lbl_8087EEB0, mName, -1, 0, 0, 0,
                        param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            if (param->mSelected == *rowCounter && param->mEditFlag != 0) {
                fn_800616C0(lbl_8087EEB0, mText, -1, 0, 0, 0,
                            param->mX + param->mWidth - lbl_80880BDC * (float)strlen(mText), y,
                            lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            } else {
                char buf[32];
                sprintf(buf, lbl_807321F0, *mValue);
                fn_800616C0(lbl_8087EEB0, buf, -1, 0, 0, 0,
                            param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf), y,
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
                int color;
                if (param->mEditFlag != 0) {
                    color = 0xFF808000;
                } else {
                    color = 0xFF807FFF;
                }
                fn_80060D58(lbl_8087EEB0, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            fn_800616C0(lbl_8087EEB0, mName, -1, 0, 0, 0,
                        param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            if (param->mSelected == *rowCounter && param->mEditFlag != 0) {
                fn_800616C0(lbl_8087EEB0, mText, -1, 0, 0, 0,
                            param->mX + param->mWidth - lbl_80880BDC * (float)strlen(mText), y,
                            lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            } else {
                char buf[32];
                sprintf(buf, lbl_807321F0 + 6, *mValue);
                fn_800616C0(lbl_8087EEB0, buf, -1, 0, 0, 0,
                            param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf), y,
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
                int color;
                if (param->mEditFlag != 0) {
                    color = 0xFF808000;
                } else {
                    color = 0xFF807FFF;
                }
                fn_80060D58(lbl_8087EEB0, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            fn_800616C0(lbl_8087EEB0, mName, -1, 0, 0, 0,
                        param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            if (param->mSelected == *rowCounter && param->mEditFlag != 0) {
                fn_800616C0(lbl_8087EEB0, mText, -1, 0, 0, 0,
                            param->mX + param->mWidth - lbl_80880BDC * (float)strlen(mText), y,
                            lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            } else {
                char buf[32];
                sprintf(buf, lbl_807321F0 + 0xB, *mValue);
                fn_800616C0(lbl_8087EEB0, buf, -1, 0, 0, 0,
                            param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf), y,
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
                int color;
                if (param->mEditFlag != 0) {
                    color = 0xFF808000;
                } else {
                    color = 0xFF807FFF;
                }
                fn_80060D58(lbl_8087EEB0, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            fn_800616C0(lbl_8087EEB0, mName, -1, 0, 0, 0,
                        param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            if (param->mSelected == *rowCounter && param->mEditFlag != 0) {
                fn_800616C0(lbl_8087EEB0, mText, -1, 0, 0, 0,
                            param->mX + param->mWidth - lbl_80880BDC * (float)strlen(mText), y,
                            lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            } else {
                char buf[32];
                sprintf(buf, lbl_807321F0 + 0xB, *mValue * lbl_80880BE4);
                fn_800616C0(lbl_8087EEB0, buf, -1, 0, 0, 0,
                            param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf), y,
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
                int color;
                if (param->mEditFlag != 0) {
                    color = 0xFF808000;
                } else {
                    color = 0xFF807FFF;
                }
                fn_80060D58(lbl_8087EEB0, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            fn_800616C0(lbl_8087EEB0, mName, -1, 0, 0, 0,
                        param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            char buf[32];
            sprintf(buf, lbl_807321F0 + 0x10, *mValue != 0 ? lbl_807321F0 + 0x13 : lbl_807321F0 + 0x18);
            fn_800616C0(lbl_8087EEB0, buf, -1, 0, 0, 0,
                        param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf), y,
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
                int color;
                if (param->mEditFlag != 0) {
                    color = 0xFF808000;
                } else {
                    color = 0xFF807FFF;
                }
                fn_80060D58(lbl_8087EEB0, color, param->mX, y, lbl_80880BD4, param->mWidth);
            }
            fn_800616C0(lbl_8087EEB0, mName, -1, 0, 0, 0,
                        param->mX + lbl_80880BD0 * (float)indent, y, lbl_80880BD4, lbl_80880BD0, lbl_80880BD0, lbl_80880BD8);
            char buf[32];
            sprintf(buf, lbl_807321F0 + 0x10, (*mValue & mMask) == mMask ? lbl_807321F0 + 0x13 : lbl_807321F0 + 0x18);
            fn_800616C0(lbl_8087EEB0, buf, -1, 0, 0, 0,
                        param->mX + param->mWidth - lbl_80880BDC * (float)strlen(buf), y,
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
                int color;
                if (param->mEditFlag != 0) {
                    color = 0xFF808000;
                } else {
                    color = 0xFF807FFF;
                }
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

#undef MINDOWS_KEY_PRESSED
#undef MINDOWS_APPEND_CHAR
#undef MINDOWS_BACKSPACE
#undef MINDOWS_APPEND_UINT
