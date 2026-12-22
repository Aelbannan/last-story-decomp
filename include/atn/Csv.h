#ifndef ATN_CSV_H
#define ATN_CSV_H

#include <string.h>

namespace atn {

// Splits a text file into cells. The member names and the template arguments (character type, separator,
// carriage return, quote) come from LastWorld_tools.rso: GetNextCell__Q23atn18CsvBase<c,9,13,34>Fv.
template <typename T, T Separator, T CarriageReturn, T Quote>
class CsvBase {
public:
    CsvBase(const T* str, unsigned int len) {
        mString = 0;
        mLength = 0;
        mPosition = 0;
        mUnk630 = 0;
        memset(mCell, 0, 0x400);
        memset(mTrimStr, 0, 0x20);
        SetData(str, len);
    }

    // <c,9,13,34>: 0x8004476C
    virtual void SetData(const T* str, unsigned int len) {
        mString = str;
        mLength = len;
        mPosition = 0;
    }

    T* GetNextCell();                 // returns mCell; <c,44,13,34>: 0x8005B3CC, <c,9,13,34>: 0x8005B9CC
    int NextLine();                   // 0 at the end; <c,44,13,34>: 0x8005B5F8, <c,9,13,34>: 0x8005BBF8
    void SetTrimStr(const T* str);    // <c,44,13,34>: 0x8005B6E8, <c,9,13,34>: 0x8005BCE8

    const T* mString;        // +0x04
    unsigned int mLength;    // +0x08
    unsigned int mPosition;  // +0x0C
    T mCell[0x600];          // +0x10, only 0x400 bytes are cleared
    T mTrimStr[0x20];        // +0x610, characters removed from the ends of a cell
    int mUnk630;             // +0x630
};

// Comma-separated file, used by the db tables. The class name is in the RSO; that it is this instance is inferred.
class Csv : public CsvBase<char, ',', '\r', '"'> {
public:
    Csv(const char* str, unsigned int len) : CsvBase<char, ',', '\r', '"'>(str, len) {}
};

// Tab-separated file, used by the gimmicks and the map parts.
class CsvTab : public CsvBase<char, '\t', '\r', '"'> {
public:
    CsvTab(const char* str, unsigned int len) : CsvBase<char, '\t', '\r', '"'>(str, len) { SetTrimStr("\t"); }
};

}  // namespace atn

#endif  // ATN_CSV_H
