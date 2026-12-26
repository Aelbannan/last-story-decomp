#pragma once
#ifndef STD_ISTREAM_H
#define STD_ISTREAM_H

#include "std/ostream.h"

namespace std {

// sizeof 0xC without basic_ios
template <class charT, class traits>
class basic_istream : virtual public basic_ios<charT, traits> {
private:
    streamsize mCount;  // +0x4, characters read by the last unformatted input

public:
    explicit basic_istream(basic_streambuf<charT, traits>* sb) : mCount(0) { this->init(sb); }  // 0x8068E878, 0x8068E6E8
    virtual ~basic_istream() {}                                                                 // 0x8068C440
};

}  // namespace std

#endif  // STD_ISTREAM_H
