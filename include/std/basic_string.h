#pragma once
#ifndef STD_BASIC_STRING_H
#define STD_BASIC_STRING_H

namespace std {

// Part of the MSL basic_string (libs/ has no <string> yet). Short strings are stored in place;
// the top bit of the first word selects the heap form.
template <typename charT>
class basic_string {
public:
    ~basic_string() {
        if (mLong.mIsLong) {
            delete mLong.mData;
        }
    }
    const charT* c_str() const { return mLong.mIsLong == 0 ? mShort.mData : mLong.mData; }

private:
    struct Long {
        unsigned int mIsLong : 1;
        unsigned int mCapacity : 31;
        unsigned int mSize;
        charT* mData;
    };
    struct Short {
        unsigned char mIsLong : 1;
        unsigned char mSize : 7;
        charT mData[(sizeof(Long) - sizeof(charT)) / sizeof(charT)];
    };
    union {
        Long mLong;
        Short mShort;
    };
};

typedef basic_string<wchar_t> wstring;

}  // namespace std

#endif  // STD_BASIC_STRING_H
