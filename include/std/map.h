#pragma once
#ifndef STD_MAP_H
#define STD_MAP_H

#include <memory>
#include <msl_utility>
#include <stdio.h>
#include <stdlib.h>

namespace std {

template <class T1, class T2>
struct pair {
    typedef T1 first_type;
    typedef T2 second_type;

    pair(const T1& a, const T2& b) : first(a), second(b) {}

    T1 first;
    T2 second;
};

template <class T>
struct less {
    bool operator()(const T& a, const T& b) const { return a < b; }
};

// Red-black tree of the runtime's C++ library. The names of the classes and of insert_node_at and balance_insert are in
// LastWorld_tools.rso, the other names are descriptive. Only the parts that existing code needs are written out.
struct __tree_node_base {
    __tree_node_base* mLeft;   // +0x00
    __tree_node_base* mRight;  // +0x04
    // The parent and the color in its lowest bit.
    struct __pointer_plus_bit {
        explicit __pointer_plus_bit(__tree_node_base* pointer) : mValue((unsigned long)pointer) {}

        unsigned long mValue;
    };
};

extern "C" void fn_8003E120(__tree_node_base* node, __tree_node_base* root);  // __red_black_tree::balance_insert

// Descriptive name. Static, because its string is in the string pool of the file that uses it.
static inline void __tree_length_error() {
    fprintf(stderr, "tree::insert length error");
    abort();
}

// sizeof 0xC: count, root and first node.
template <class T, class Compare, class Allocator>
class __tree_deleter {
public:
    typedef __tree_node_base node_base;
    struct node : node_base {
        node_base::__pointer_plus_bit mParent;  // +0x08
        T mValue;                               // +0x0C
    };
    typedef allocator<node> node_allocator;

    // Points to the first node at the end of a search that found nothing: its left child is the root.
    struct anchor {
        node_base* mRoot;   // +0x00
        node_base* mFirst;  // +0x04
    };

    __tree_deleter() : mSize(0) {
        mAnchor.second().mRoot = 0;
        mAnchor.second().mFirst = end_node();
    }
    ~__tree_deleter() {
        if (root() != 0) {
            destroy(root());
        }
    }

    node_base* end_node() { return (node_base*)&mAnchor.second(); }
    node* root() { return static_cast<node*>(mAnchor.second().mRoot); }

    void destroy(node* position);

    node* insert_node_at(node_base* parent, bool left, bool first, const T& value);

protected:
    unsigned long mSize;                                                       // +0x00
    Metrowerks::details::compressed_pair_imp<node_allocator, anchor, 1> mAnchor;  // +0x04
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
        mAnchor.second().mFirst = position;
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

    ~__tree() {}

    template <class Key>
    node_base* lower_bound(const Key& key) {
        node_base* result = this->end_node();
        node* position = this->root();
        while (position != 0) {
            if (!(position->mValue.first < key)) {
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
        if (result == this->end_node() || key < static_cast<node*>(result)->mValue.first) {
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
        if (key < position->mValue.first) {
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

template <class Key, class T, class Compare, class Allocator>
class __map_imp : public __tree<pair<const Key, T>, Compare, Allocator> {
public:
    ~__map_imp() {}
};

template <class Key, class T, class Compare = less<Key>, class Allocator = allocator<pair<const Key, T> > >
class map : private __map_imp<Key, T, Compare, Allocator> {
    typedef __map_imp<Key, T, Compare, Allocator> base;

public:
    typedef pair<const Key, T> value_type;

    class iterator {
    public:
        explicit iterator(__tree_node_base* node) : mNode(node) {}
        value_type& operator*() const { return static_cast<typename base::node*>(mNode)->mValue; }
        value_type* operator->() const { return &static_cast<typename base::node*>(mNode)->mValue; }
        bool operator==(const iterator& other) const { return mNode == other.mNode; }
        bool operator!=(const iterator& other) const { return mNode != other.mNode; }

    private:
        __tree_node_base* mNode;
    };

    ~map() {}

    iterator end() { return iterator(base::end_node()); }
    iterator find(const Key& key) { return iterator(base::find(key)); }
    T& operator[](const Key& key) {
return base::template find_or_insert<value_type>(key).second;
    }
};

}  // namespace std

#endif  // STD_MAP_H
