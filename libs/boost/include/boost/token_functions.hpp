#ifndef BOOST_TOKEN_FUNCTIONS_HPP
#define BOOST_TOKEN_FUNCTIONS_HPP

#include "Event/CommonData.h"

#include <cctype>

namespace boost {

enum empty_token_policy { drop_empty_tokens, keep_empty_tokens };

// The boost class for the case that the game uses (forward iterators, std::string tokens): the token is assigned
// once at the end, so nothing is appended on the way. sizeof 0x24 for char.
template <typename Char>
class char_separator {
    typedef std::string string_type;

public:
    explicit char_separator(const Char* dropped_delims, const Char* kept_delims = 0,
                            empty_token_policy empty_tokens = drop_empty_tokens)
        : m_dropped_delims(dropped_delims),
          m_use_ispunct(false),
          m_use_isspace(false),
          m_empty_tokens(empty_tokens),
          m_output_done(false) {
        if (kept_delims) {
            m_kept_delims = kept_delims;
        }
    }

    void reset() {}

    template <typename InputIterator, typename Token>
    bool operator()(InputIterator& next, InputIterator end, Token& tok) {
        // Skip past all dropped delimiters.
        if (m_empty_tokens == drop_empty_tokens) {
            for (; next != end && is_dropped(*next); ++next) {
            }
        }

        InputIterator start(next);

        if (m_empty_tokens == drop_empty_tokens) {
            if (next == end) {
                return false;
            }
            // A kept delimiter is a token of its own.
            if (is_kept(*next)) {
                ++next;
            } else {
                for (; next != end && !is_dropped(*next) && !is_kept(*next); ++next) {
                }
            }
        } else {
            // Empty token at the end.
            if (next == end) {
                if (m_output_done == false) {
                    m_output_done = true;
                    tok.assign(start, next);
                    return true;
                } else {
                    return false;
                }
            }

            if (is_kept(*next)) {
                if (m_output_done == false) {
                    m_output_done = true;
                } else {
                    ++next;
                    m_output_done = false;
                }
            } else if (m_output_done == false && is_dropped(*next)) {
                m_output_done = true;
            } else {
                if (is_dropped(*next)) {
                    start = ++next;
                }
                for (; next != end && !is_dropped(*next) && !is_kept(*next); ++next) {
                }
                m_output_done = true;
            }
        }
        tok.assign(start, next);
        return true;
    }

private:
    string_type m_kept_delims;          // +0x00
    string_type m_dropped_delims;       // +0x0C
    bool m_use_ispunct;                 // +0x18
    bool m_use_isspace;                 // +0x19
    empty_token_policy m_empty_tokens;  // +0x1C
    bool m_output_done;                 // +0x20

    bool is_kept(Char E) const {
        if (m_kept_delims.length()) {
            return m_kept_delims.find(E) != string_type::npos;
        } else if (m_use_ispunct) {
            return std::ispunct(E) != 0;
        } else {
            return false;
        }
    }
    bool is_dropped(Char E) const {
        if (m_dropped_delims.length()) {
            return m_dropped_delims.find(E) != string_type::npos;
        } else if (m_use_isspace) {
            return std::isspace(E) != 0;
        } else {
            return false;
        }
    }
};

}  // namespace boost

#endif  // BOOST_TOKEN_FUNCTIONS_HPP
