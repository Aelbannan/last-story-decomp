#pragma once
#ifndef BOOST_ARRAY_H
#define BOOST_ARRAY_H

#include <stddef.h>

namespace boost {

// boost::array: an aggregate with one public member, as in the Boost library.
template <typename T, size_t N>
class array {
public:
    T elems[N];

    T* begin() { return elems; }
    T& operator[](size_t index) { return elems[index]; }
    const T& operator[](size_t index) const { return elems[index]; }
    static size_t size() { return N; }
};

}  // namespace boost

#endif  // BOOST_ARRAY_H
