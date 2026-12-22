#ifndef BOOST_FUNCTION_HPP_INCLUDED
#define BOOST_FUNCTION_HPP_INCLUDED

// Boost.Function library
//
//  Copyright Douglas Gregor 2001-2006
//  Copyright Emil Dotchevski 2007
//
//  Use, modification and distribution is subject to the Boost Software License, Version 1.0.
//  (See http://www.boost.org/LICENSE_1_0.txt)
//
//  Subset of Boost.Function as used by the game. The game's functor managers have four
//  operations (no move) and std::allocator is a template argument of boost::function,
//  which is the state of the library in Boost 1.35.

#include <memory>
#include <new>
#include <typeinfo>

namespace boost {

template <typename T>
T* addressof(T& v) {
    return reinterpret_cast<T*>(&const_cast<char&>(reinterpret_cast<const volatile char&>(v)));
}

namespace mpl {
template <bool C>
struct bool_ {};
}  // namespace mpl

class function_base;

namespace detail {
namespace function {

class X;

union function_buffer {
    void* obj_ptr;
    const void* const_obj_ptr;
    mutable void (*func_ptr)();
    struct bound_memfunc_ptr_t {
        void (X::*memfunc_ptr)(int);
        void* obj_ptr;
    } bound_memfunc_ptr;
    mutable char data;
};

enum functor_manager_operation_type {
    clone_functor_tag,
    destroy_functor_tag,
    check_functor_type_tag,
    get_functor_type_tag
};

struct function_obj_tag {};

template <typename F>
struct function_allows_small_object_optimization {
    static const bool value = sizeof(F) <= sizeof(function_buffer);
};

template <typename Functor, typename Allocator>
struct functor_manager {
private:
    typedef Functor functor_type;

    // Function objects that fit in the small-object buffer.
    static inline void manager(const function_buffer& in_buffer, function_buffer& out_buffer,
                               functor_manager_operation_type op, mpl::bool_<true>) {
        if (op == clone_functor_tag) {
            const functor_type* in_functor = reinterpret_cast<const functor_type*>(&in_buffer.data);
            new ((void*)&out_buffer.data) functor_type(*in_functor);
        } else if (op == destroy_functor_tag) {
            reinterpret_cast<functor_type*>(&out_buffer.data)->~functor_type();
        } else /* op == check_functor_type_tag */ {
            const std::type_info& check_type = *static_cast<const std::type_info*>(out_buffer.const_obj_ptr);
            if (check_type == typeid(Functor))
                out_buffer.obj_ptr = &in_buffer.data;
            else
                out_buffer.obj_ptr = 0;
        }
    }

    // Function objects that require heap allocation.
    static inline void manager(const function_buffer& in_buffer, function_buffer& out_buffer,
                               functor_manager_operation_type op, mpl::bool_<false>) {
        typedef typename Allocator::template rebind<functor_type>::other allocator_type;
        typedef typename allocator_type::pointer pointer_type;

        if (op == clone_functor_tag) {
            const functor_type* f = static_cast<const functor_type*>(in_buffer.obj_ptr);
            allocator_type allocator;
            pointer_type copy = allocator.allocate(1);
            allocator.construct(copy, *f);

            functor_type* new_f = static_cast<functor_type*>(copy);
            out_buffer.obj_ptr = new_f;
        } else if (op == destroy_functor_tag) {
            functor_type* f = static_cast<functor_type*>(out_buffer.obj_ptr);
            allocator_type allocator;
            pointer_type victim = static_cast<pointer_type>(f);
            allocator.destroy(victim);
            allocator.deallocate(victim, 1);
            out_buffer.obj_ptr = 0;
        } else /* op == check_functor_type_tag */ {
            const std::type_info& check_type = *static_cast<const std::type_info*>(out_buffer.const_obj_ptr);
            if (check_type == typeid(Functor))
                out_buffer.obj_ptr = in_buffer.obj_ptr;
            else
                out_buffer.obj_ptr = 0;
        }
    }

    static inline void manager(const function_buffer& in_buffer, function_buffer& out_buffer,
                               functor_manager_operation_type op, function_obj_tag) {
        manager(in_buffer, out_buffer, op,
                mpl::bool_<(function_allows_small_object_optimization<functor_type>::value)>());
    }

public:
    static inline void manage(const function_buffer& in_buffer, function_buffer& out_buffer,
                              functor_manager_operation_type op) {
        switch (op) {
        case get_functor_type_tag:
            out_buffer.const_obj_ptr = &typeid(functor_type);
            return;
        default:
            manager(in_buffer, out_buffer, op, function_obj_tag());
            return;
        }
    }
};

struct vtable_base {
    vtable_base() : manager(0) {}
    void (*manager)(const function_buffer& in_buffer, function_buffer& out_buffer,
                    functor_manager_operation_type op);
};

inline bool has_empty_target(...) { return false; }

template <typename FunctionObj, typename R, bool Small>
struct void_function_obj_invoker0 {
    static void invoke(function_buffer& function_obj_ptr) {
        FunctionObj* f;
        if (Small)
            f = reinterpret_cast<FunctionObj*>(&function_obj_ptr.data);
        else
            f = reinterpret_cast<FunctionObj*>(function_obj_ptr.obj_ptr);
        (*f)();
    }
};

template <typename R, typename Allocator>
struct basic_vtable0 : vtable_base {
    typedef R result_type;
    typedef result_type (*invoker_type)(function_buffer&);

    template <typename F>
    basic_vtable0(F f) : vtable_base(), invoker(0) {
        init(f);
    }

    template <typename F>
    bool assign_to(F f, function_buffer& functor) {
        return assign_to(f, functor, function_obj_tag());
    }

    void clear(function_buffer& functor) {
        if (manager) manager(functor, functor, destroy_functor_tag);
    }

private:
    template <typename F>
    void init(F f) {
        init(f, function_obj_tag());
    }

    template <typename FunctionObj>
    void init(FunctionObj, function_obj_tag) {
        typedef void_function_obj_invoker0<FunctionObj, R, function_allows_small_object_optimization<FunctionObj>::value>
            invoker_type;
        invoker = &invoker_type::invoke;
        manager = &functor_manager<FunctionObj, Allocator>::manage;
    }

    template <typename FunctionObj>
    bool assign_to(FunctionObj f, function_buffer& functor, function_obj_tag) {
        if (!detail::function::has_empty_target(boost::addressof(f))) {
            assign_functor(f, functor,
                           mpl::bool_<(function_allows_small_object_optimization<FunctionObj>::value)>());
            return true;
        } else {
            return false;
        }
    }

    template <typename FunctionObj>
    void assign_functor(FunctionObj f, function_buffer& functor, mpl::bool_<true>) {
        new ((void*)&functor.data) FunctionObj(f);
    }

    template <typename FunctionObj>
    void assign_functor(FunctionObj f, function_buffer& functor, mpl::bool_<false>) {
        typedef typename Allocator::template rebind<FunctionObj>::other allocator_type;
        typedef typename allocator_type::pointer pointer_type;
        allocator_type allocator;
        pointer_type copy = allocator.allocate(1);
        allocator.construct(copy, f);

        FunctionObj* new_f = static_cast<FunctionObj*>(copy);
        functor.obj_ptr = new_f;
    }

public:
    invoker_type invoker;
};

}  // namespace function
}  // namespace detail

class function_base {
public:
    function_base() : vtable(0) {}

    bool empty() const { return !vtable; }

protected:
    detail::function::vtable_base* vtable;
    mutable detail::function::function_buffer functor;
};

template <typename R, typename Allocator = std::allocator<void> >
class function0 : public function_base {
private:
    typedef detail::function::basic_vtable0<R, Allocator> vtable_type;
    typedef function0 self_type;

    struct dummy {
        void nonnull() {}
    };
    typedef void (dummy::*safe_bool)();

public:
    typedef R result_type;

    function0() : function_base() {}

    template <typename Functor>
    function0(Functor f) : function_base() {
        this->assign_to(f);
    }

    function0(const function0& f) : function_base() { this->assign_to_own(f); }

    ~function0() { clear(); }

    result_type operator()() const { return static_cast<vtable_type*>(vtable)->invoker(this->functor); }

    function0& operator=(const function0& f) {
        self_type(f).swap(*this);
        return *this;
    }

    void swap(function0& other) {
        if (&other == this) return;

        detail::function::vtable_base* tmp_vtable = this->vtable;
        this->vtable = other.vtable;
        other.vtable = tmp_vtable;

        detail::function::function_buffer tmp_functor = this->functor;
        this->functor = other.functor;
        other.functor = tmp_functor;
    }

    operator safe_bool() const { return (this->empty()) ? 0 : &dummy::nonnull; }
    bool operator!() const { return this->empty(); }

    void clear() {
        if (vtable) {
            static_cast<vtable_type*>(vtable)->clear(this->functor);
            vtable = 0;
        }
    }

private:
    void assign_to_own(const function0& f) {
        if (!f.empty()) {
            this->vtable = f.vtable;
            f.vtable->manager(f.functor, this->functor, detail::function::clone_functor_tag);
        }
    }

    template <typename Functor>
    void assign_to(Functor f) {
        static vtable_type stored_vtable(f);
        if (stored_vtable.assign_to(f, functor))
            vtable = &stored_vtable;
        else
            vtable = 0;
    }
};

// Layout only for signatures with arguments: the game's uses of them are not decompiled yet.
template <typename Signature, typename Allocator = std::allocator<void> >
class function : public function_base {
public:
    function();
    function(const function& f);
    ~function();
    function& operator=(const function& f);
};

template <typename R, typename Allocator>
class function<R(), Allocator> : public function0<R, Allocator> {
    typedef function0<R, Allocator> base_type;
    typedef function self_type;

public:
    function() : base_type() {}

    template <typename Functor>
    function(Functor f) : base_type(f) {}

    function(const self_type& f) : base_type(static_cast<const base_type&>(f)) {}

    function(const base_type& f) : base_type(f) {}

    self_type& operator=(const self_type& f) {
        self_type(f).swap(*this);
        return *this;
    }
};

}  // namespace boost

#endif  // BOOST_FUNCTION_HPP_INCLUDED
