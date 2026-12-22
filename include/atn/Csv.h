#ifndef ATN_CSV_H
#define ATN_CSV_H

#include <string.h>

namespace atn {

class CsvBase {
public:
    CsvBase(const char* str, unsigned int len) {
        mString = 0;
        mLength = 0;
        mPosition = 0;
        mField630 = 0;
        memset(mBuffer1, 0, 0x400);
        memset(mDelimiters, 0, 0x20);
        Init(str, len);
    }

    virtual void Init(const char* str, unsigned int len);

    const char* mString;         // +0x04
    unsigned int mLength;        // +0x08
    unsigned int mPosition;      // +0x0C
    char mBuffer1[0x400];        // +0x10
    char mBuffer2[0x200];        // +0x410
    char mDelimiters[0x20];      // +0x610
    int mField630;               // +0x630
};

// CsvBase<c,9,13,34>::SetTrimStr in the RSO: copies the string to mDelimiters.
extern "C" void fn_8005BCE8(CsvBase* csv, const char* str);

class CsvTab : public CsvBase {
public:
    CsvTab(const char* str, unsigned int len) : CsvBase(str, len) { fn_8005BCE8(this, "\t"); }
};

}  // namespace atn

#endif  // ATN_CSV_H
