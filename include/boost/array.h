#pragma once
#ifndef BOOST_ARRAY_H
#define BOOST_ARRAY_H

namespace boost {

// boost::array: an aggregate with one public member, as in the Boost library.
template <typename T, unsigned int N>
class array {
public:
    T elems[N];

    T* begin() { return elems; }
    T& operator[](unsigned int index) { return elems[index]; }
    const T& operator[](unsigned int index) const { return elems[index]; }
    static unsigned int size() { return N; }
};

}  // namespace boost

#endif  // BOOST_ARRAY_H
