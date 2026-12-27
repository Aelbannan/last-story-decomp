#include "atn/Unk800E0CF0.h"

#include "std/sstream.h"

namespace atn {

Unk800E0CF0::Unk800E0CF0(const char* text, unsigned int size)
    : mText(text), mSize(size), mPos(0), mType(TYPE_NONE), mIsEmpty(0) {
    fn_800E1374();
}

bool Unk800E0CF0::fn_800E0D54() const {
    return mPos < mSize;
}

void Unk800E0CF0::fn_800E0D70() {
    mIsEmpty = 0;
    switch (mType) {
        case TYPE_ELEMENT:
            while (mPos < mSize) {
                if (mText[mPos] == '>') {
                    mPos++;
                    break;
                }
                if (mText[mPos] == '/' && mText[mPos + 1] == '>') {
                    mIsEmpty = 1;
                    mPos += 2;
                    break;
                }
                Skip();
            }
            break;
        case TYPE_COMMENT:
            while (mPos < mSize) {
                if (mText[mPos] == '>') {
                    mPos++;
                    break;
                }
                Skip();
            }
            break;
        case TYPE_END_ELEMENT:
        case TYPE_TEXT:
            while (mPos < mSize) {
                if (mText[mPos] == '<') {
                    break;
                }
                Skip();
            }
            break;
    }

    if (mIsEmpty) {
        mType = TYPE_END_ELEMENT;
        return;
    }
    if (mText[mPos] == '<') {
        if (mText[mPos + 1] == '/') {
            mType = TYPE_END_ELEMENT;
            mPos += 2;
            return;
        }
        if (mText[mPos + 1] == '-' && mText[mPos + 2] == '-') {
            mType = TYPE_COMMENT;
            mPos += 3;
            return;
        }
        mType = TYPE_ELEMENT;
        mPos++;
        return;
    }
    if (mType == TYPE_ELEMENT) {
        mType = TYPE_TEXT;
        return;
    }
    mType = TYPE_NONE;
}

const std::string& Unk800E0CF0::fn_800E0F84() {
    if (mIsEmpty) {
        return mName;
    }
    mBuffer.clear();
    for (unsigned int pos = mPos; pos < mSize; pos++) {
        if (IsSpace(mText[pos]) || mText[pos] == '>') {
            break;
        }
        mBuffer += mText[pos];
        if (IsLead(mText[pos])) {
            mBuffer += mText[++pos];
        }
    }
    mResult = mBuffer.c_str();
    mName = mResult;
    return mResult;
}

const std::string& Unk800E0CF0::fn_800E114C(int no) {
    mBuffer.clear();
    if (mType != TYPE_ELEMENT) {
        mResult.clear();
        return mResult;
    }

    unsigned int pos = mPos;
    while (pos < mSize) {
        if (IsSpace(mText[pos]) || mText[pos] == '>') {
            break;
        }
        if (IsLead(mText[pos])) {
            pos++;
        }
        pos++;
    }

    int count = 0;
    bool quoted = false;
    for (; pos < mSize; pos++) {
        if (mText[pos] == '>') {
            break;
        }
        if (!quoted && IsSpace(mText[pos])) {
            continue;
        }
        if (mText[pos] == '"') {
            quoted = !quoted;
            if (!quoted) {
                count++;
            }
        } else if (quoted && no == count) {
            mBuffer += mText[pos];
            if (IsLead(mText[pos])) {
                mBuffer += mText[++pos];
            }
        }
        if (no < count) {
            break;
        }
    }
    mResult = mBuffer.c_str();
    return mResult;
}

void Unk800E0CF0::fn_800E1374() {
    while (true) {
        while (mPos < mSize) {
            if (!IsSpace(mText[mPos])) {
                break;
            }
            Skip();
        }
        if (mPos >= mSize) {
            return;
        }
        if (mText[mPos] != '<') {
            return;
        }
        if (mText[mPos + 1] != '?' && mText[mPos + 1] != '!') {
            return;
        }
        mPos += 3;
        while (mPos < mSize) {
            if ((mText[mPos - 1] == '?' || mText[mPos - 1] == '!') && mText[mPos] == '>') {
                mPos++;
                break;
            }
            Skip();
        }
    }
}

}  // namespace atn

// A function of this file that wrote to a string stream was removed by the linker. The weak functions of its stream are
// left, because GameEventScript.cpp and the stream library use them.
namespace std {

template basic_ostream<char, char_traits<char> >::sentry::~sentry();
template basic_ostream<char, char_traits<char> >::sentry::sentry(basic_ostream<char, char_traits<char> >&);
template basic_ostream<char, char_traits<char> >& basic_ostream<char, char_traits<char> >::flush();
template class basic_streambuf<char, char_traits<char> >;
template class basic_stringbuf<char, char_traits<char>, allocator<char> >;

}  // namespace std
