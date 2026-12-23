#ifndef ATN_CSV_H
#define ATN_CSV_H

#include <string.h>

namespace atn {

// Splits a text file into cells. The member names and the template arguments (character type, separator,
// carriage return, quote) come from LastWorld_tools.rso: GetNextCell__Q23atn18CsvBase<c,9,13,34>Fv.
template <typename T, T Separator, T CarriageReturn, T Quote>
class CsvBase {
public:
    CsvBase() {
        mString = 0;
        mLength = 0;
        mPosition = 0;
        mUnk630 = 0;
        memset(mCell, 0, 0x400 * sizeof(T));
        memset(mTrimStr, 0, sizeof(mTrimStr));
    }

    CsvBase(const T* str, unsigned int len) {
        mString = 0;
        mLength = 0;
        mPosition = 0;
        mUnk630 = 0;
        memset(mCell, 0, 0x400 * sizeof(T));
        memset(mTrimStr, 0, sizeof(mTrimStr));
        SetData(str, len);
    }

    // <c,9,13,34>: 0x8004476C
    virtual void SetData(const T* str, unsigned int len) {
        mString = str;
        mLength = len;
        mPosition = 0;
    }

    // Inlined in 0x8049F4F4; the name is descriptive.
    void Reset() {
        memset(mCell, 0, 0x400 * sizeof(T));
        memset(mTrimStr, 0, sizeof(mTrimStr));
        SetData(mString, mLength);
    }

    T* GetNextCell();                 // returns mCell; <c,44,13,34>: 0x8005B3CC, <c,9,13,34>: 0x8005B9CC
    T* GetCell() { return mCell; }    // the last cell again, 0x800422CC; the name is descriptive
    int NextLine();                   // 0 at the end; <c,44,13,34>: 0x8005B5F8, <c,9,13,34>: 0x8005BBF8
    void SetTrimStr(const T* str);    // <c,44,13,34>: 0x8005B6E8, <c,9,13,34>: 0x8005BCE8

    const T* mString;        // +0x04
    unsigned int mLength;    // +0x08
    unsigned int mPosition;  // +0x0C
    T mCell[0x600];          // +0x10, only 0x400 bytes are cleared
    T mTrimStr[0x20];        // +0x610, characters removed from the ends of a cell
    int mUnk630;             // +0x630
};

// Comma-separated file, used by the db tables. The constructors set the characters to trim.
class Csv : public CsvBase<char, ',', '\r', '"'> {
public:
    Csv() { SetTrimStr(" \t"); }  // out of line at 0x8020A360
    Csv(const char* str, unsigned int len) : CsvBase<char, ',', '\r', '"'>(str, len) { SetTrimStr(" \t"); }
};

// The same for UTF-16 text with a byte order mark, constructor 0x80209048.
// GetNextCell 0x8005B710, NextLine 0x8005B8F8, SetTrimStr 0x8005B9AC.
class CsvU : public CsvBase<wchar_t, ',', '\r', '"'> {
public:
    CsvU() { SetTrimStr(L" \t"); }  // inlined in 0x8052293C
    CsvU(const wchar_t* str, unsigned int len)
        : CsvBase<wchar_t, ',', '\r', '"'>(len != 0 ? str + 1 : str, len != 0 ? len - 1 : len) {
        SetTrimStr(L" \t");
    }

    // 0x8011BB90
    virtual void SetData(const wchar_t* str, unsigned int len) {
        mString = len != 0 ? str + 1 : str;
        mLength = len != 0 ? len - 1 : len;
        mPosition = 0;
    }
};

// Tab-separated file, used by the gimmicks and the map parts.
class CsvTab : public CsvBase<char, '\t', '\r', '"'> {
public:
    CsvTab(const char* str, unsigned int len) : CsvBase<char, '\t', '\r', '"'>(str, len) { SetTrimStr(" "); }
};

// Tab-separated UTF-16 text with a byte order mark (inlined at 0x803B93A0).
class CsvTabU : public CsvBase<wchar_t, '\t', '\r', '"'> {
public:
    CsvTabU(const wchar_t* str, unsigned int len)
        : CsvBase<wchar_t, '\t', '\r', '"'>(len != 0 ? str + 1 : str, len != 0 ? len - 1 : len) {
        SetTrimStr(L" ");
    }
};

}  // namespace atn

#endif  // ATN_CSV_H
