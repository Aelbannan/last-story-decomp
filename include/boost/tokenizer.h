#pragma once
#ifndef BOOST_TOKENIZER_H
#define BOOST_TOKENIZER_H

#include "Event/CommonData.h"

namespace boost {

enum empty_token_policy { drop_empty_tokens, keep_empty_tokens };

// boost::char_separator and boost::tokenizer as in the Boost library. Only the members that are used are declared; their
// bodies are out of line in the original and are not written out yet. sizeof 0x24.
template <typename Char>
class char_separator {
public:
    explicit char_separator(const Char* dropped_delims, const Char* kept_delims = 0,
                            empty_token_policy empty_tokens = drop_empty_tokens);  // 0x800EC440
    ~char_separator();                                                             // 0x800EC534

private:
    Event::String m_kept_delims;        // +0x00
    Event::String m_dropped_delims;     // +0x0C
    bool m_use_ispunct;                 // +0x18
    bool m_use_isspace;                 // +0x19
    empty_token_policy m_empty_tokens;  // +0x1C
    bool m_output_done;                 // +0x20
};

// sizeof 0x3C
template <class TokenizerFunc, class Iterator, class Type>
class token_iterator {
public:
    ~token_iterator();                               // 0x800ED42C
    const Type& operator*() const;                   // 0x800ED4D8
    token_iterator& operator++();                    // 0x800ED4E0
    bool operator!=(const token_iterator& r) const;  // 0x800EC254

private:
    TokenizerFunc f_;  // +0x00
    Iterator begin_;   // +0x24
    Iterator end_;     // +0x28
    bool valid_;       // +0x2C
    Type tok_;         // +0x30
};

// sizeof 0x2C
template <typename TokenizerFunc, typename Iterator = const char*, typename Type = Event::String>
class tokenizer {
public:
    typedef token_iterator<TokenizerFunc, Iterator, Type> iterator;

    tokenizer(const Type& c, const TokenizerFunc& f);  // 0x800EC2C4
    ~tokenizer();                                      // 0x800EC5BC
    iterator begin() const;                            // 0x800EC654
    iterator end() const;                              // 0x800EDFE8

private:
    Iterator first_;   // +0x00
    Iterator last_;    // +0x04
    TokenizerFunc f_;  // +0x08
};

}  // namespace boost

#endif  // BOOST_TOKENIZER_H
