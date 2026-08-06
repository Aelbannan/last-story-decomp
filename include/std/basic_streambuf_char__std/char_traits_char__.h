// Auto-generated scaffold for std::basic_streambuf<char, std::char_traits<char>>
// primary vtable: 0x80779A60  (13 virtuals)
// base:    unknown
#pragma once
#ifndef SCAFFOLD_STD_BASIC_STREAMBUF_CHAR__STD_CHAR_TRAITS_CHAR__
#define SCAFFOLD_STD_BASIC_STREAMBUF_CHAR__STD_CHAR_TRAITS_CHAR__

namespace std {
namespace basic_streambuf_char__std {
class char_traits_char__ {
public:
    virtual ~char_traits<char>>();  // slot 0 0x800E0C20
    virtual int imbue(const std::locale& p0);  // slot 1 0x800E24CC
    virtual void setbuf(char* p0, long p1);  // slot 2 0x800E24D0
    virtual int seekoff(long long p0, std::ios_base::seekdir p1, std::ios_base::openmode p2);  // slot 3 0x800E24D4
    virtual int seekpos(std::fpos<int> p0, std::ios_base::openmode p1);  // slot 4 0x800E24EC
    virtual int sync(void);  // slot 5 0x800E1D4C
    virtual int showmanyc(void);  // slot 6 0x800E2504
    virtual int xsgetn(char* p0, long p1);  // slot 7 0x800E250C
    virtual int underflow(void);  // slot 8 0x800E2608
    virtual int uflow(void);  // slot 9 0x800E2610
    virtual int pbackfail(int p0);  // slot 10 0x800E2668
    virtual int xsputn(const char* p0, long p1);  // slot 11 0x800E2670
    virtual int overflow(int p0);  // slot 12 0x800E1D54
};
}  // namespace basic_streambuf_char__std
}  // namespace std

#endif  // SCAFFOLD_STD_BASIC_STREAMBUF_CHAR__STD_CHAR_TRAITS_CHAR__
