#pragma once
#ifndef BOOST_SHARED_PTR_H
#define BOOST_SHARED_PTR_H

namespace boost {

namespace detail {
class sp_counted_base;
}

// Layout and read access only: the counting members are not written out yet. sizeof 0x8.
template <typename T>
class shared_ptr {
public:
    T* get() const { return px; }
    T* operator->() const { return px; }

private:
    T* px;                        // +0x00
    detail::sp_counted_base* pn;  // +0x04
};

}  // namespace boost

#endif  // BOOST_SHARED_PTR_H
