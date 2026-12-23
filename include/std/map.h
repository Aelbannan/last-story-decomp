#pragma once
#ifndef STD_MAP_H
#define STD_MAP_H

#include <functional>
#include <memory>
#include <msl_utility>
#include <stdio.h>
#include <stdlib.h>

#include "std/pair.h"

namespace std {

// Red-black tree of the runtime's C++ library. The names of the classes and of insert_node_at and balance_insert are in
// LastWorld_tools.rso, the other names are descriptive. Only the parts that existing code needs are written out.
struct __tree_node_base {
    __tree_node_base* mLeft;   // +0x00
    __tree_node_base* mRight;  // +0x04
    // The parent and the color in its lowest bit.
    struct __pointer_plus_bit {
        explicit __pointer_plus_bit(__tree_node_base* pointer) : mValue((unsigned long)pointer) {}
        __tree_node_base* pointer() const { return (__tree_node_base*)(mValue & ~1); }

        unsigned long mValue;
    };
};

extern "C" void fn_8003E120(__tree_node_base* node, __tree_node_base* root);  // __red_black_tree::balance_insert

// Descriptive name. Static, because its string is in the string pool of the file that uses it.
static inline void __tree_error(const char* message) {
    fprintf(stderr, message);
    abort();
}
static inline void __tree_length_error() { __tree_error("tree::insert length error"); }

// First node of a tree together with the object that compares; an object without members needs no storage. The runtime
// uses compressed_pair<Compare, node*> for it, the name of this class is descriptive.
template <class Compare, class NodePtr, int IsEmpty>
class __tree_first : private Compare {
public:
    NodePtr& first() { return mFirst; }

private:
    NodePtr mFirst;  // +0x00
};
template <class Compare, class NodePtr>
class __tree_first<Compare, NodePtr, 0> {
public:
    NodePtr& first() { return mFirst; }

private:
    Compare mCompare;  // +0x00
    NodePtr mFirst;    // +0x04
};
// An empty base class takes no room before the member.
template <class T>
struct __is_empty {
    struct probe : T {
        int mValue;
    };
    enum { value = sizeof(probe) == sizeof(int) };
};

// sizeof 0xC: count, root and first node; 0x10 with a compare object that has a member.
template <class T, class Compare, class Allocator>
class __tree_deleter {
public:
    typedef __tree_node_base node_base;
    struct node : node_base {
        node_base::__pointer_plus_bit mParent;  // +0x08
        T mValue;                               // +0x0C

        // Go to the neighbour in the order of the keys.
        static void next(const node_base*& position) {
            const node_base* other = position->mRight;
            if (other != 0) {
                while (other->mLeft != 0) {
                    other = other->mLeft;
                }
                position = other;
            } else {
                while (position != (other = static_cast<const node*>(position)->mParent.pointer())->mLeft) {
                    position = other;
                }
                position = other;
            }
        }
        static void previous(const node_base*& position) {
            const node_base* other = position->mLeft;
            if (other != 0) {
                while (other->mRight != 0) {
                    other = other->mRight;
                }
                position = other;
            } else {
                while (position == (other = static_cast<const node*>(position)->mParent.pointer())->mLeft) {
                    position = other;
                }
                position = other;
            }
        }
    };
    typedef allocator<node> node_allocator;

    // End of a search that found nothing: its left child is the root.
    struct anchor {
        node_base* mRoot;  // +0x00
    };

    __tree_deleter() : mSize(0) {
        mAnchor.second().mRoot = 0;
        mFirst.first() = end_node();
    }
    ~__tree_deleter() {
        if (root() != 0) {
            destroy(root());
        }
    }

    node_base* end_node() { return (node_base*)&mAnchor.second(); }
    node* root() { return static_cast<node*>(mAnchor.second().mRoot); }
    // compressed_pair_imp has no access for a const object.
    const node_base* end_node() const { return const_cast<__tree_deleter*>(this)->end_node(); }
    const node* root() const { return const_cast<__tree_deleter*>(this)->root(); }
    node_base* first_node() { return mFirst.first(); }
    const node_base* first_node() const { return const_cast<__tree_deleter*>(this)->mFirst.first(); }
    unsigned long size() const { return mSize; }
    bool empty() const { return mSize == 0; }

    void clear() {
        if (root() != 0) {
            destroy(root());
            mSize = 0;
            mAnchor.second().mRoot = 0;
            mFirst.first() = end_node();
        }
    }
    void destroy(node* position);

    node* insert_node_at(node_base* parent, bool left, bool first, const T& value);

protected:
    unsigned long mSize;                                                       // +0x00
    Metrowerks::details::compressed_pair_imp<node_allocator, anchor, 1> mAnchor;  // +0x04
    __tree_first<Compare, node_base*, __is_empty<Compare>::value> mFirst;  // +0x08
};

template <class T, class Compare, class Allocator>
void __tree_deleter<T, Compare, Allocator>::destroy(node* position) {
    if (position->mLeft != 0) {
        destroy(static_cast<node*>(position->mLeft));
    }
    if (position->mRight != 0) {
        destroy(static_cast<node*>(position->mRight));
    }
    position->mValue.~T();
    mAnchor.first().deallocate(position, 1);
}

template <class T, class Compare, class Allocator>
typename __tree_deleter<T, Compare, Allocator>::node* __tree_deleter<T, Compare, Allocator>::insert_node_at(
    node_base* parent, bool left, bool first, const T& value) {
    if (mSize == (unsigned long)-1) {
        __tree_length_error();
    }
    Metrowerks::alloc_ptr<node, node_allocator&, Metrowerks::number<unsigned long, 1> > hold(
        mAnchor.first(), mAnchor.first().allocate(1));
    new (&hold->mValue) T(value);
    node* position = hold.release();
    position->mRight = 0;
    position->mLeft = 0;
    new (&position->mParent) typename node_base::__pointer_plus_bit(parent);
    if (left) {
        parent->mLeft = position;
    } else {
        parent->mRight = position;
    }
    ++mSize;
    fn_8003E120(position, mAnchor.second().mRoot);
    if (first) {
        mFirst.first() = position;
    }
    return position;
}

template <class T, class Compare, class Allocator>
class __tree_constructor : public __tree_deleter<T, Compare, Allocator> {
public:
    ~__tree_constructor() {}
};

template <class T, class Compare, class Allocator>
class __tree : public __tree_constructor<T, Compare, Allocator> {
    typedef __tree_constructor<T, Compare, Allocator> base;

public:
    typedef typename base::node node;
    typedef typename base::node_base node_base;

    // Position in the tree, a map converts it to its own type.
    class iterator {
    public:
        explicit iterator(node_base* node) : mNode(node) {}
        iterator(const iterator& other) : mNode(other.mNode) {}

    private:
        node_base* mNode;
    };

    ~__tree() {}

    template <class Key>
    static bool key_less(const Key& a, const Key& b) {
        return a < b;
    }

    template <class Key>
    const node_base* lower_bound(const Key& key) const {
        const node* position = this->root();
        const node_base* result = this->end_node();
        while (position != 0) {
            if (!key_less(position->mValue.first, key)) {
                result = position;
                position = static_cast<const node*>(position->mLeft);
            } else {
                position = static_cast<const node*>(position->mRight);
            }
        }
        return result;
    }
    template <class Key>
    node_base* lower_bound(const Key& key) {
        node_base* result = this->end_node();
        node* position = this->root();
        while (position != 0) {
            if (!key_less(position->mValue.first, key)) {
                result = position;
                position = static_cast<node*>(position->mLeft);
            } else {
                position = static_cast<node*>(position->mRight);
            }
        }
        return result;
    }
    template <class Key>
    node_base* find(const Key& key) {
        node_base* result = lower_bound(key);
        if (result == this->end_node() || key_less(key, static_cast<node*>(result)->mValue.first)) {
            result = this->end_node();
        }
        return result;
    }

    // The value with this key, a new one if there is none.
    template <class Value, class Key>
    Value& find_or_insert(const Key& key) {
        node* found;
        bool first;
        bool left;
        node_base* parent = find_insert_position(key, found, left, first);
        if (found == 0 || found->mValue.first < key) {
            return this->insert_node_at(parent, left, first, Value(key, typename Value::second_type()))->mValue;
        }
        return found->mValue;
    }

    // Adds the value; the second result is false if there is already one with its key.
    template <class Result, class Value>
    Result insert(const Value& value) {
        node* found;
        bool left;
        bool first;
        node_base* parent = find_insert_position(value.first, found, left, first);
        if (found == 0 || key_less(found->mValue.first, value.first)) {
            return Result(typename Result::first_type(this->insert_node_at(parent, left, first, value)), true);
        }
        return Result(typename Result::first_type(found), false);
    }

    // Place for a new node; found is the last one that is not greater, 0 if there is none.
    template <class Key>
    node_base* find_insert_position(const Key& key, node*& found, bool& left, bool& first);
};

template <class T, class Compare, class Allocator>
template <class Key>
typename __tree<T, Compare, Allocator>::node_base* __tree<T, Compare, Allocator>::find_insert_position(
    const Key& key, node*& found, bool& left, bool& first) {
    found = 0;
    node_base* parent = this->end_node();
    node* position = this->root();
    left = true;
    first = true;
    while (position != 0) {
        parent = position;
        if (key_less(key, position->mValue.first)) {
            position = static_cast<node*>(position->mLeft);
            left = true;
        } else {
            found = position;
            position = static_cast<node*>(position->mRight);
            left = false;
            first = false;
        }
    }
    return parent;
}

// The type of the values in the tree of a map with numbers. Maps with pointers and maps with int share their functions
// (0x805B3124, 0x805B325C and 0x805B33BC for both maps of 0x805AF618), so a pointer is stored as a number. The name is
// descriptive.
template <class T>
struct __map_number {
    typedef T type;
};
template <class T>
struct __map_number<T*> {
    typedef int type;
};

// How a map compares its elements. The last argument is 1 if the values are numbers and 0 if they are classes; then
// value_compare is an object of its own. The names and the arguments are in LastWorld_tools.rso:
// __map_do_transform<i,Q28TownTask10VisibleSet,...,0>::value_compare and __map_do_transform<i,b,...,1>.
template <class Key, class T, class Compare, class Allocator, bool Transform>
struct __map_do_transform {
    typedef Compare value_compare;
    typedef pair<const Key, typename __map_number<T>::type> value_type;
    typedef allocator<value_type> allocator_type;
};
template <class Key, class T, class Compare, class Allocator>
struct __map_do_transform<Key, T, Compare, Allocator, false> {
    class value_compare {
        Compare mCompare;  // +0x00
    };
    typedef pair<const Key, T> value_type;
    typedef Allocator allocator_type;
};
template <class T>
struct __is_map_number {
    enum { value = 0 };
};
template <class T>
struct __is_map_number<T*> {
    enum { value = 1 };
};
template <>
struct __is_map_number<bool> {
    enum { value = 1 };
};
template <>
struct __is_map_number<int> {
    enum { value = 1 };
};

template <class Key, class T, class Compare, class Allocator, bool Transform = __is_map_number<T>::value>
class __map_imp
    : public __tree<typename __map_do_transform<Key, T, Compare, Allocator, Transform>::value_type,
                    typename __map_do_transform<Key, T, Compare, Allocator, Transform>::value_compare,
                    typename __map_do_transform<Key, T, Compare, Allocator, Transform>::allocator_type> {
public:
    typedef pair<const Key, T> value_type;

    ~__map_imp() {}
};
template <class Key, class T, class Compare, class Allocator>
class __map_imp<Key, T, Compare, Allocator, true>
    : public __tree<typename __map_do_transform<Key, T, Compare, Allocator, true>::value_type,
                    typename __map_do_transform<Key, T, Compare, Allocator, true>::value_compare,
                    typename __map_do_transform<Key, T, Compare, Allocator, true>::allocator_type> {
    typedef __tree<typename __map_do_transform<Key, T, Compare, Allocator, true>::value_type,
                   typename __map_do_transform<Key, T, Compare, Allocator, true>::value_compare,
                   typename __map_do_transform<Key, T, Compare, Allocator, true>::allocator_type>
        base;

public:
    typedef typename __map_do_transform<Key, T, Compare, Allocator, true>::value_type value_type;

    ~__map_imp() {}

    // The result is made for the type of the tree and then converted: 0x805B07B8 and 0x805B0960 store it.
    template <class Result>
    Result insert(const pair<const Key, T>& value) {
        typedef pair<typename base::iterator, bool> tree_result;
        tree_result result = base::template insert<tree_result>((const value_type&)value);
        return (const Result&)result;
    }
};

template <class Key, class T, class Compare = less<Key>, class Allocator = allocator<pair<const Key, T> > >
class map : private __map_imp<Key, T, Compare, Allocator> {
    typedef __map_imp<Key, T, Compare, Allocator> base;

public:
    typedef pair<const Key, T> value_type;

private:
    typedef typename __tree_deleter<value_type, Compare, Allocator>::node value_node;

public:
    class const_iterator;
    class iterator {
    public:
        explicit iterator(__tree_node_base* node) : mNode(node) {}
        iterator(const iterator& other) : mNode(other.mNode) {}  // user-defined: 0x805BF4B8 copies a pair by its members
        value_type& operator*() const { return static_cast<value_node*>(mNode)->mValue; }
        value_type* operator->() const { return &static_cast<value_node*>(mNode)->mValue; }
        bool operator==(const iterator& other) const { return mNode == other.mNode; }
        bool operator!=(const iterator& other) const { return mNode != other.mNode; }

    private:
        friend class const_iterator;

        __tree_node_base* mNode;
    };

    class const_iterator {
    public:
        explicit const_iterator(const __tree_node_base* node) : mNode(node) {}
        const_iterator(const iterator& other) : mNode(other.mNode) {}
        const value_type& operator*() const { return static_cast<const value_node*>(mNode)->mValue; }
        const value_type* operator->() const { return &static_cast<const value_node*>(mNode)->mValue; }
        bool operator==(const const_iterator& other) const { return mNode == other.mNode; }
        bool operator!=(const const_iterator& other) const { return mNode != other.mNode; }
        const_iterator& operator++() {
            base::node::next(mNode);
            return *this;
        }
        const_iterator& operator--() {
            base::node::previous(mNode);
            return *this;
        }

    private:
        const __tree_node_base* mNode;
    };

    ~map() {}

    unsigned long size() const { return base::size(); }
    bool empty() const { return base::empty(); }
    const_iterator begin() const { return const_iterator(base::first_node()); }
    const_iterator end() const { return const_iterator(base::end_node()); }
    const_iterator lower_bound(const Key& key) const { return const_iterator(base::lower_bound(key)); }
    pair<iterator, bool> insert(const value_type& value) {
        return base::template insert<pair<iterator, bool> >(value);
    }
    // Inlined in 0x80047628.
    void clear() { base::clear(); }
    iterator begin() { return iterator(base::first_node()); }
    iterator end() { return iterator(base::end_node()); }
    iterator find(const Key& key) { return iterator(base::find(key)); }
    T& operator[](const Key& key) {
        return (T&)base::template find_or_insert<typename base::value_type>(key).second;
    }
};

}  // namespace std

#endif  // STD_MAP_H
