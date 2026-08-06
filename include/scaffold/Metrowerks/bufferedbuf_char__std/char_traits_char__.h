// Auto-generated scaffold for Metrowerks::bufferedbuf<char, std::char_traits<char>>
// primary vtable: 0x807BBCD0  (13 virtuals)
// base:    std::basic_streambuf<char, std::char_traits<char>>
#pragma once
#ifndef SCAFFOLD_METROWERKS_BUFFEREDBUF_CHAR__STD_CHAR_TRAITS_CHAR__
#define SCAFFOLD_METROWERKS_BUFFEREDBUF_CHAR__STD_CHAR_TRAITS_CHAR__

namespace Metrowerks {
namespace bufferedbuf_char__std {
class char_traits<char>> : public std::basic_streambuf<char, std::char_traits<char>> {
public:
    virtual ~char_traits<char>>();  // slot 0 0x8068D9BC
    virtual int imbue(const std::locale& p0);  // slot 1 0x806912D8
    virtual void setbuf(char* p0, long p1);  // slot 2 0x8068DA74
    virtual int seekoff(long long p0, std::ios_base::seekdir p1, std::ios_base::openmode p2);  // slot 3 0x80691050
    virtual int seekpos(std::fpos<int> p0, std::ios_base::openmode p1);  // slot 4 0x806911CC
    virtual int sync(void);  // slot 5 0x8068DC84
    virtual int showmanyc(void);  // slot 6 0x80690D60
    virtual int xsgetn(char* p0, long p1);  // slot 7 0x800E250C
    virtual int underflow(void);  // slot 8 0x80690D70
    virtual int uflow(void);  // slot 9 0x800E2610
    virtual int pbackfail(int p0);  // slot 10 0x80690E9C
    virtual int xsputn(const char* p0, long p1);  // slot 11 0x800E2670
    virtual int overflow(int p0);  // slot 12 0x80690EF4
};
}  // namespace bufferedbuf_char__std
}  // namespace Metrowerks

#endif  // SCAFFOLD_METROWERKS_BUFFEREDBUF_CHAR__STD_CHAR_TRAITS_CHAR__
