#pragma once
#ifndef BOOST_FUNCTION_H
#define BOOST_FUNCTION_H

namespace std {
template <typename T>
class allocator;
}

namespace boost {

// Layout only: constructors, destructor, assignment and call are inline in the game (0x800904E0,
// 0x80090584) and are not written out yet. Member names are not from the RSO.
// sizeof 0x14: a pointer to the per-functor-type dispatch table and a 0x10-byte functor buffer,
// which is the size of Boost's bound member function (a member function pointer and an object).
template <typename Signature, typename Allocator = std::allocator<void> >
class function {
public:
    function();
    function(const function& other);
    ~function();
    function& operator=(const function& other);

private:
    class Object;
    struct DispatchTable;

    struct BoundMemberFunction {
        void (Object::*mFunction)(int);
        Object* mObject;
    };

    union FunctorBuffer {
        void (*mFunction)();
        BoundMemberFunction mBound;
    };

    DispatchTable* mDispatch;  // +0x00: null if empty
    FunctorBuffer mFunctor;    // +0x04
};

}  // namespace boost

#endif  // BOOST_FUNCTION_H
