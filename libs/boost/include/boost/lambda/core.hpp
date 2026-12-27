#ifndef BOOST_LAMBDA_CORE_HPP
#define BOOST_LAMBDA_CORE_HPP

// Written after the public Boost 1.3x source, reduced to what code in this project uses: the placeholders.

namespace boost {
namespace lambda {

enum { NONE = 0x00, FIRST = 0x01, SECOND = 0x02, THIRD = 0x04, EXCEPTION = 0x08, RETHROW = 0x10 };

template <int I>
struct placeholder {};

template <class T>
class lambda_functor : public T {
public:
    lambda_functor() {}
};

typedef const lambda_functor<placeholder<FIRST> > placeholder1_type;
typedef const lambda_functor<placeholder<SECOND> > placeholder2_type;
typedef const lambda_functor<placeholder<THIRD> > placeholder3_type;

// Every file that includes this header has its own copies (0x8087F560) and sets the references when it starts
// (0x8049CDA0).
namespace {

placeholder1_type free1 = placeholder1_type();
placeholder2_type free2 = placeholder2_type();
placeholder3_type free3 = placeholder3_type();

placeholder1_type& _1 = free1;
placeholder2_type& _2 = free2;
placeholder3_type& _3 = free3;

}  // namespace

}  // namespace lambda
}  // namespace boost

#endif  // BOOST_LAMBDA_CORE_HPP
