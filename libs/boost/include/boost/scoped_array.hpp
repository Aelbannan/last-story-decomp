#ifndef BOOST_SCOPED_ARRAY_HPP
#define BOOST_SCOPED_ARRAY_HPP

#include <boost/assert.hpp>
#include <stddef.h>

namespace boost {

template <typename T>
inline void checked_array_delete(T* x) {
    delete[] x;
}

// The boost class, written out for the members the game uses. sizeof 0x4.
template <typename T>
class scoped_array {
public:
    explicit scoped_array(T* p = 0) : px(p) {}
    ~scoped_array() { boost::checked_array_delete(px); }

    void reset(T* p = 0) {
        BOOST_ASSERT(p == 0 || p != px);
        scoped_array<T>(p).swap(*this);
    }
    // The assertions are those of the published header. They leave no code, but gmk/Chain 0x8043B9E0 needs them.
    T& operator[](ptrdiff_t i) const {
        BOOST_ASSERT(px != 0);
        BOOST_ASSERT(i >= 0);
        return px[i];
    }
    T* get() const { return px; }

    typedef T* (scoped_array<T>::*unspecified_bool_type)() const;
    operator unspecified_bool_type() const { return px == 0 ? 0 : &scoped_array<T>::get; }
    bool operator!() const { return px == 0; }

    void swap(scoped_array<T>& b) {
        T* tmp = b.px;
        b.px = px;
        px = tmp;
    }

private:
    scoped_array(const scoped_array<T>&);
    scoped_array<T>& operator=(const scoped_array<T>&);

    T* px;  // +0x00
};

}  // namespace boost

#endif  // BOOST_SCOPED_ARRAY_HPP
