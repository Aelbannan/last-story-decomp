#ifndef BOOST_BIND_HPP_INCLUDED
#define BOOST_BIND_HPP_INCLUDED

//  bind.hpp - binds function objects to arguments
//
//  Copyright (c) 2001-2004 Peter Dimov and Multi Media Ltd.
//  Copyright (c) 2001 David Abrahams
//  Copyright (c) 2005 Peter Dimov
//
//  Distributed under the Boost Software License, Version 1.0.
//  (See http://www.boost.org/LICENSE_1_0.txt)
//
//  Subset of Boost.Bind and Boost.Mem_fn as used by the game: member functions with
//  up to four arguments, all bound to values.

namespace boost {

namespace _mfi {

template <class R, class T>
class mf0 {
public:
    typedef R result_type;

private:
    typedef R (T::*F)();
    F f_;

public:
    explicit mf0(F f) : f_(f) {}

    R operator()(T* p) const { return (p->*f_)(); }
};

template <class R, class T, class A1>
class mf1 {
public:
    typedef R result_type;

private:
    typedef R (T::*F)(A1);
    F f_;

public:
    explicit mf1(F f) : f_(f) {}

    R operator()(T* p, A1 a1) const { return (p->*f_)(a1); }
};

template <class R, class T, class A1, class A2>
class mf2 {
public:
    typedef R result_type;

private:
    typedef R (T::*F)(A1, A2);
    F f_;

public:
    explicit mf2(F f) : f_(f) {}

    R operator()(T* p, A1 a1, A2 a2) const { return (p->*f_)(a1, a2); }
};

template <class R, class T, class A1, class A2, class A3>
class mf3 {
public:
    typedef R result_type;

private:
    typedef R (T::*F)(A1, A2, A3);
    F f_;

public:
    explicit mf3(F f) : f_(f) {}

    R operator()(T* p, A1 a1, A2 a2, A3 a3) const { return (p->*f_)(a1, a2, a3); }
};

template <class R, class T, class A1, class A2, class A3, class A4>
class mf4 {
public:
    typedef R result_type;

private:
    typedef R (T::*F)(A1, A2, A3, A4);
    F f_;

public:
    explicit mf4(F f) : f_(f) {}

    R operator()(T* p, A1 a1, A2 a2, A3 a3, A4 a4) const { return (p->*f_)(a1, a2, a3, a4); }
};

}  // namespace _mfi

namespace _bi {

template <class T>
class type {};

template <class T>
class value {
public:
    value(T const& t) : t_(t) {}

    T& get() { return t_; }
    T const& get() const { return t_; }

private:
    T t_;
};

class list0 {
public:
    list0() {}

    template <class T>
    T& operator[](_bi::value<T>& v) const { return v.get(); }
};

template <class A1>
class list1 {
public:
    explicit list1(A1 a1) : a1_(a1) {}

    template <class F, class A>
    void operator()(type<void>, F& f, A& a, int) { f(a[a1_]); }

private:
    A1 a1_;
};

template <class A1, class A2>
class list2 {
public:
    list2(A1 a1, A2 a2) : a1_(a1), a2_(a2) {}

    template <class F, class A>
    void operator()(type<void>, F& f, A& a, int) { f(a[a1_], a[a2_]); }

private:
    A1 a1_;
    A2 a2_;
};

template <class A1, class A2, class A3>
class list3 {
public:
    list3(A1 a1, A2 a2, A3 a3) : a1_(a1), a2_(a2), a3_(a3) {}

    template <class F, class A>
    void operator()(type<void>, F& f, A& a, int) { f(a[a1_], a[a2_], a[a3_]); }

private:
    A1 a1_;
    A2 a2_;
    A3 a3_;
};

template <class A1, class A2, class A3, class A4>
class list4 {
public:
    list4(A1 a1, A2 a2, A3 a3, A4 a4) : a1_(a1), a2_(a2), a3_(a3), a4_(a4) {}

    template <class F, class A>
    void operator()(type<void>, F& f, A& a, int) { f(a[a1_], a[a2_], a[a3_], a[a4_]); }

private:
    A1 a1_;
    A2 a2_;
    A3 a3_;
    A4 a4_;
};

template <class A1, class A2, class A3, class A4, class A5>
class list5 {
public:
    list5(A1 a1, A2 a2, A3 a3, A4 a4, A5 a5) : a1_(a1), a2_(a2), a3_(a3), a4_(a4), a5_(a5) {}

    template <class F, class A>
    void operator()(type<void>, F& f, A& a, int) { f(a[a1_], a[a2_], a[a3_], a[a4_], a[a5_]); }

private:
    A1 a1_;
    A2 a2_;
    A3 a3_;
    A4 a4_;
    A5 a5_;
};

template <class R, class F, class L>
class bind_t {
public:
    typedef R result_type;

    bind_t(F f, L const& l) : f_(f), l_(l) {}

    result_type operator()() {
        list0 a;
        return l_(type<result_type>(), f_, a, 0);
    }

private:
    F f_;
    L l_;
};

template <class A1>
struct list_av_1 {
    typedef list1<value<A1> > type;
};

template <class A1, class A2>
struct list_av_2 {
    typedef list2<value<A1>, value<A2> > type;
};

template <class A1, class A2, class A3>
struct list_av_3 {
    typedef list3<value<A1>, value<A2>, value<A3> > type;
};

template <class A1, class A2, class A3, class A4>
struct list_av_4 {
    typedef list4<value<A1>, value<A2>, value<A3>, value<A4> > type;
};

template <class A1, class A2, class A3, class A4, class A5>
struct list_av_5 {
    typedef list5<value<A1>, value<A2>, value<A3>, value<A4>, value<A5> > type;
};

}  // namespace _bi

template <class R, class T, class A1>
_bi::bind_t<R, _mfi::mf0<R, T>, typename _bi::list_av_1<A1>::type> bind(R (T::*f)(), A1 a1) {
    typedef _mfi::mf0<R, T> F;
    typedef typename _bi::list_av_1<A1>::type list_type;
    return _bi::bind_t<R, F, list_type>(F(f), list_type(a1));
}

template <class R, class T, class B1, class A1, class A2>
_bi::bind_t<R, _mfi::mf1<R, T, B1>, typename _bi::list_av_2<A1, A2>::type> bind(R (T::*f)(B1), A1 a1, A2 a2) {
    typedef _mfi::mf1<R, T, B1> F;
    typedef typename _bi::list_av_2<A1, A2>::type list_type;
    return _bi::bind_t<R, F, list_type>(F(f), list_type(a1, a2));
}

template <class R, class T, class B1, class B2, class A1, class A2, class A3>
_bi::bind_t<R, _mfi::mf2<R, T, B1, B2>, typename _bi::list_av_3<A1, A2, A3>::type> bind(R (T::*f)(B1, B2), A1 a1,
                                                                                         A2 a2, A3 a3) {
    typedef _mfi::mf2<R, T, B1, B2> F;
    typedef typename _bi::list_av_3<A1, A2, A3>::type list_type;
    return _bi::bind_t<R, F, list_type>(F(f), list_type(a1, a2, a3));
}

template <class R, class T, class B1, class B2, class B3, class A1, class A2, class A3, class A4>
_bi::bind_t<R, _mfi::mf3<R, T, B1, B2, B3>, typename _bi::list_av_4<A1, A2, A3, A4>::type> bind(
    R (T::*f)(B1, B2, B3), A1 a1, A2 a2, A3 a3, A4 a4) {
    typedef _mfi::mf3<R, T, B1, B2, B3> F;
    typedef typename _bi::list_av_4<A1, A2, A3, A4>::type list_type;
    return _bi::bind_t<R, F, list_type>(F(f), list_type(a1, a2, a3, a4));
}

template <class R, class T, class B1, class B2, class B3, class B4, class A1, class A2, class A3, class A4, class A5>
_bi::bind_t<R, _mfi::mf4<R, T, B1, B2, B3, B4>, typename _bi::list_av_5<A1, A2, A3, A4, A5>::type> bind(
    R (T::*f)(B1, B2, B3, B4), A1 a1, A2 a2, A3 a3, A4 a4, A5 a5) {
    typedef _mfi::mf4<R, T, B1, B2, B3, B4> F;
    typedef typename _bi::list_av_5<A1, A2, A3, A4, A5>::type list_type;
    return _bi::bind_t<R, F, list_type>(F(f), list_type(a1, a2, a3, a4, a5));
}

}  // namespace boost

#endif  // BOOST_BIND_HPP_INCLUDED
