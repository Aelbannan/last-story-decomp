// boost::detail::sp_counted_base and sp_counted_impl_p, as in Boost 1.34 without exceptions.
#pragma once
#ifndef BOOST_DETAIL_SP_COUNTED_BASE_H
#define BOOST_DETAIL_SP_COUNTED_BASE_H

#include <typeinfo>

#include <boost/scoped_ptr.hpp>  // checked_delete

namespace boost {

namespace detail {

// Boost has these two in PowerPC assembly for this compiler (lwarx and stwcx., with sync and isync in the second).
inline void atomic_increment(long* pw) { ++*pw; }
inline long atomic_decrement(long* pw) { return --*pw; }

// The data stand before the first virtual function, so the vtable pointer is behind them (0x80540AAC).
class sp_counted_base {
private:
    sp_counted_base(const sp_counted_base&);
    sp_counted_base& operator=(const sp_counted_base&);

    long use_count_;   // +0x00
    long weak_count_;  // +0x04

public:
    sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~sp_counted_base() {}

    virtual void dispose() = 0;
    virtual void destroy() { delete this; }  // weak at 0x8053AC6C
    virtual void* get_deleter(const std::type_info& ti) = 0;

    void add_ref_copy() { atomic_increment(&use_count_); }
    void release() {
        if (atomic_decrement(&use_count_) == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (atomic_decrement(&weak_count_) == 0) {
            destroy();
        }
    }
};

template <typename T>
class sp_counted_impl_p : public sp_counted_base {
public:
    explicit sp_counted_impl_p(T* px) : px_(px) {}

    virtual void dispose() { boost::checked_delete(px_); }
    virtual void* get_deleter(const std::type_info&) { return 0; }

private:
    T* px_;  // +0x0C
};

}  // namespace detail
}  // namespace boost

#endif  // BOOST_DETAIL_SP_COUNTED_BASE_H
