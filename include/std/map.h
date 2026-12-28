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
    enum { black = 0, red = 1 };
    // The parent and the color in its lowest bit.
    struct __pointer_plus_bit {
        explicit __pointer_plus_bit(__tree_node_base* pointer) : mValue((unsigned long)pointer) {}
        __tree_node_base* pointer() const { return (__tree_node_base*)(mValue & ~1); }
        // Reads the bit as const, unlike color(): balance_erase does not share the load with the color before it (0x800A2050).
        unsigned long bit() const { return mValue & 1; }
        void set_pointer(__tree_node_base* pointer) { mValue = (unsigned long)pointer | bit(); }
        unsigned long color() { return mValue & 1; }
        void set_color(unsigned long color) {
            if (color) {
                mValue |= 1;
            } else {
                mValue &= ~1;
            }
        }

        unsigned long mValue;
    };
};

// Every node has this link behind its base. The name is descriptive.
struct __tree_link : __tree_node_base {
    __tree_node_base::__pointer_plus_bit mParent;  // +0x08

    __tree_link* left() const { return static_cast<__tree_link*>(mLeft); }
    __tree_link* right() const { return static_cast<__tree_link*>(mRight); }
    __tree_link* parent() const { return static_cast<__tree_link*>(mParent.pointer()); }
};

// The class name is in LastWorld_tools.rso, which has balance_insert only; the other names are descriptive.
template <class NodePtr>
class __red_black_tree {
public:
    static void rotate_left(NodePtr node, NodePtr& root) {
        NodePtr top = static_cast<NodePtr>(node->mRight);
        if (root == node) {
            root = top;
        }
        node->mRight = top->mLeft;
        if (top->mLeft != 0) {
            top->left()->mParent.set_pointer(node);
        }
        top->mParent.set_pointer(node->parent());
        if (node == node->parent()->mLeft) {
            node->parent()->mLeft = top;
        } else {
            node->parent()->mRight = top;
        }
        top->mLeft = node;
        node->mParent.set_pointer(top);
    }
    static void rotate_right(NodePtr node, NodePtr& root) {
        NodePtr top = static_cast<NodePtr>(node->mLeft);
        if (root == node) {
            root = top;
        }
        node->mLeft = top->mRight;
        if (top->mRight != 0) {
            top->right()->mParent.set_pointer(node);
        }
        top->mParent.set_pointer(node->parent());
        if (node == node->parent()->mLeft) {
            node->parent()->mLeft = top;
        } else {
            node->parent()->mRight = top;
        }
        top->mRight = node;
        node->mParent.set_pointer(top);
    }
    static NodePtr next(NodePtr node) {
        if (node->mRight != 0) {
            NodePtr other = node->right();
            while (other->mLeft != 0) {
                other = other->left();
            }
            return other;
        }
        while (node != node->parent()->mLeft) {
            node = node->parent();
        }
        return node->parent();
    }

    static void balance_insert(NodePtr node, NodePtr root);
    static NodePtr balance_erase(NodePtr node, NodePtr root);
};

// Restores the colors after the node was added (0x8003E120). It takes the root by value: the rotations change the copy.
template <class NodePtr>
void __red_black_tree<NodePtr>::balance_insert(NodePtr node, NodePtr root) {
    node->mParent.set_color(__tree_node_base::red);
    while (node != root && node->parent()->mParent.color() == __tree_node_base::red) {
        NodePtr grand = node->parent()->parent();
        if (node->parent() == grand->mLeft) {
            NodePtr other = grand->right();
            if (other != 0 && other->mParent.color() == __tree_node_base::red) {
                node->parent()->mParent.set_color(__tree_node_base::black);
                other->mParent.set_color(__tree_node_base::black);
                node = node->parent()->parent();
                node->mParent.set_color(__tree_node_base::red);
            } else {
                if (node == node->parent()->mRight) {
                    node = node->parent();
                    rotate_left(node, root);
                }
                node->parent()->mParent.set_color(__tree_node_base::black);
                node->parent()->parent()->mParent.set_color(__tree_node_base::red);
                rotate_right(node->parent()->parent(), root);
            }
        } else {
            NodePtr other = grand->left();
            if (other != 0 && other->mParent.color() == __tree_node_base::red) {
                node->parent()->mParent.set_color(__tree_node_base::black);
                other->mParent.set_color(__tree_node_base::black);
                node = node->parent()->parent();
                node->mParent.set_color(__tree_node_base::red);
            } else {
                if (node == node->parent()->mLeft) {
                    node = node->parent();
                    rotate_right(node, root);
                }
                node->parent()->mParent.set_color(__tree_node_base::black);
                node->parent()->parent()->mParent.set_color(__tree_node_base::red);
                rotate_left(node->parent()->parent(), root);
            }
        }
    }
    root->mParent.set_color(__tree_node_base::black);
}

// Takes the node out of the tree and returns the one behind it (0x800A1F84).
template <class NodePtr>
NodePtr __red_black_tree<NodePtr>::balance_erase(NodePtr node, NodePtr root) {
    NodePtr following = next(node);
    NodePtr removed = node;
    if (node->mLeft != 0 && node->mRight != 0) {
        removed = following;
    }
    NodePtr child = removed->mLeft != 0 ? static_cast<NodePtr>(removed->mLeft) : static_cast<NodePtr>(removed->mRight);
    NodePtr parent = removed->parent();
    if (child != 0) {
        child->mParent.set_pointer(parent);
    }
    bool isLeft;
    if (removed == removed->parent()->mLeft) {
        removed->parent()->mLeft = child;
        isLeft = true;
    } else {
        removed->parent()->mRight = child;
        isLeft = false;
    }
    bool isUnbalanced = removed->mParent.color() != __tree_node_base::red;
    if (removed != node) {
        removed->mParent.set_pointer(node->parent());
        if (node == removed->parent()->mLeft) {
            removed->parent()->mLeft = removed;
        } else {
            removed->parent()->mRight = removed;
        }
        removed->mLeft = node->mLeft;
        if (removed->mLeft != 0) {
            static_cast<NodePtr>(removed->mLeft)->mParent.set_pointer(removed);
        } else {
            parent = removed;
        }
        removed->mRight = node->mRight;
        if (removed->mRight != 0) {
            static_cast<NodePtr>(removed->mRight)->mParent.set_pointer(removed);
        } else {
            parent = removed;
        }
        removed->mParent.set_color(node->mParent.color());
        if (root == node) {
            root = removed;
        }
    } else if (child == 0 && node == root) {
        isUnbalanced = false;
    }
    if (isUnbalanced) {
        while (child != root && (child == 0 || child->mParent.color() == __tree_node_base::black)) {
            if (isLeft) {
                NodePtr sibling = static_cast<NodePtr>(parent->mRight);
                if (sibling->mParent.color() == __tree_node_base::red) {
                    sibling->mParent.set_color(__tree_node_base::black);
                    parent->mParent.set_color(__tree_node_base::red);
                    rotate_left(parent, root);
                    sibling = static_cast<NodePtr>(parent->mRight);
                }
                if ((sibling->mLeft == 0 || static_cast<NodePtr>(sibling->mLeft)->mParent.color() == __tree_node_base::black) &&
                    (sibling->mRight == 0 || static_cast<NodePtr>(sibling->mRight)->mParent.color() == __tree_node_base::black)) {
                    sibling->mParent.set_color(__tree_node_base::red);
                    child = parent;
                    parent = child->parent();
                    isLeft = child == parent->mLeft;
                } else {
                    if (sibling->mRight == 0 || static_cast<NodePtr>(sibling->mRight)->mParent.color() == __tree_node_base::black) {
                        static_cast<NodePtr>(sibling->mLeft)->mParent.set_color(__tree_node_base::black);
                        sibling->mParent.set_color(__tree_node_base::red);
                        rotate_right(sibling, root);
                        sibling = static_cast<NodePtr>(parent->mRight);
                    }
                    sibling->mParent.set_color(parent->mParent.color());
                    parent->mParent.set_color(__tree_node_base::black);
                    static_cast<NodePtr>(sibling->mRight)->mParent.set_color(__tree_node_base::black);
                    rotate_left(parent, root);
                    child = root;
                }
            } else {
                NodePtr sibling = static_cast<NodePtr>(parent->mLeft);
                if (sibling->mParent.color() == __tree_node_base::red) {
                    sibling->mParent.set_color(__tree_node_base::black);
                    parent->mParent.set_color(__tree_node_base::red);
                    rotate_right(parent, root);
                    sibling = static_cast<NodePtr>(parent->mLeft);
                }
                if ((sibling->mLeft == 0 || static_cast<NodePtr>(sibling->mLeft)->mParent.color() == __tree_node_base::black) &&
                    (sibling->mRight == 0 || static_cast<NodePtr>(sibling->mRight)->mParent.color() == __tree_node_base::black)) {
                    sibling->mParent.set_color(__tree_node_base::red);
                    child = parent;
                    parent = child->parent();
                    isLeft = child == parent->mLeft;
                } else {
                    if (sibling->mLeft == 0 || static_cast<NodePtr>(sibling->mLeft)->mParent.color() == __tree_node_base::black) {
                        static_cast<NodePtr>(sibling->mRight)->mParent.set_color(__tree_node_base::black);
                        sibling->mParent.set_color(__tree_node_base::red);
                        rotate_left(sibling, root);
                        sibling = static_cast<NodePtr>(parent->mLeft);
                    }
                    sibling->mParent.set_color(parent->mParent.color());
                    parent->mParent.set_color(__tree_node_base::black);
                    static_cast<NodePtr>(sibling->mLeft)->mParent.set_color(__tree_node_base::black);
                    rotate_right(parent, root);
                    child = root;
                }
            }
        }
        if (child != 0) {
            child->mParent.set_color(__tree_node_base::black);
        }
    }
    return following;
}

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
    const Compare& compare() const { return *this; }

private:
    NodePtr mFirst;  // +0x00
};
template <class Compare, class NodePtr>
class __tree_first<Compare, NodePtr, 0> {
public:
    NodePtr& first() { return mFirst; }
    const Compare& compare() const { return mCompare; }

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
    struct node : __tree_link {
        T mValue;  // +0x0C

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
            if (position->mLeft != 0) {
                const node_base* other = static_cast<const node*>(position)->mLeft;
                while (other->mRight != 0) {
                    other = other->mRight;
                }
                position = other;
            } else {
                const node_base* parent;
                while (position == (parent = static_cast<const node*>(position)->mParent.pointer())->mLeft) {
                    position = parent;
                }
                position = parent;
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
    const node_base* end_node() const { return (const node_base*)&mAnchor.second(); }
    const node* root() const { return static_cast<const node*>(mAnchor.second().mRoot); }
    node_base* first_node() { return mFirst.first(); }
    // compressed_pair_imp has no first() for a const object.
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
    // This order of the two is the order of their functions in every file, for example 0x8005AE70.
    node* insert_node_at(node_base* parent, bool left, bool first, const T& value);
    void destroy(node* position);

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
    Allocator().construct(&hold->mValue, value);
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
    __red_black_tree<__tree_link*>::balance_insert(position, root());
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
    typedef T value_type;

    class const_iterator;
    class iterator {
    public:
        explicit iterator(node_base* node) : mNode(node) {}
        iterator(const iterator& other) : mNode(other.mNode) {}  // user-defined: 0x805BF4B8 copies a pair by its members
        T& operator*() const { return static_cast<node*>(mNode)->mValue; }
        T* operator->() const { return &static_cast<node*>(mNode)->mValue; }
        bool operator==(const iterator& other) const { return mNode == other.mNode; }
        bool operator!=(const iterator& other) const { return mNode != other.mNode; }
        iterator& operator++() {
            node::next((const node_base*&)mNode);
            return *this;
        }

    private:
        friend class const_iterator;
        friend class __tree;

        node_base* mNode;
    };

    class const_iterator {
    public:
        explicit const_iterator(const node_base* node) : mNode(node) {}
        const_iterator(const iterator& other) : mNode(other.mNode) {}
        const T& operator*() const { return static_cast<const node*>(mNode)->mValue; }
        const T* operator->() const { return &static_cast<const node*>(mNode)->mValue; }
        bool operator==(const const_iterator& other) const { return mNode == other.mNode; }
        bool operator!=(const const_iterator& other) const { return mNode != other.mNode; }
        const_iterator& operator++() {
            node::next(mNode);
            return *this;
        }
        const_iterator& operator--() {
            node::previous(mNode);
            return *this;
        }

    private:
        friend class __tree;

        const node_base* mNode;
    };

    iterator begin() { return iterator(this->first_node()); }
    iterator end() { return iterator((node_base*)&this->mAnchor.second()); }
    const_iterator begin() const { return const_iterator(this->first_node()); }
    const_iterator end() const { return const_iterator((const node_base*)&this->mAnchor.second()); }

    ~__tree() {}

    // Inlined in 0x800A1060.
    void erase(iterator position) {
        node_base* erased = position.mNode;
        if (erased == this->mFirst.first()) {
            ++position;
            this->mFirst.first() = position.mNode;
        }
        __red_black_tree<__tree_link*>::balance_erase(static_cast<__tree_link*>(erased), this->root());
        node* last = static_cast<node*>(erased);
        last->mValue.~T();
        this->mAnchor.first().deallocate(last, 1);
        --this->mSize;
    }

    template <class Key>
    static bool key_less(const Key& a, const Key& b) {
        return Compare()(a, b);
    }
    bool value_less(const T& a, const T& b) const { return this->mFirst.compare()(a.first, b.first); }

    template <class Key>
    const_iterator lower_bound(const Key& key) const {
        const node* position = this->root();
        const node_base* result = this->end_node();
        while (position != 0) {
            if (!this->mFirst.compare()(position->mValue.first, key)) {
                result = position;
                position = static_cast<const node*>(position->mLeft);
            } else {
                position = static_cast<const node*>(position->mRight);
            }
        }
        return const_iterator(result);
    }
    // Search below a node; result is the answer if every key there is smaller.
    template <class Key>
    iterator lower_bound(const Key& key, node* position, node_base* result) {
        while (position != 0) {
            if (!key_less(position->mValue.first, key)) {
                result = position;
                position = static_cast<node*>(position->mLeft);
            } else {
                position = static_cast<node*>(position->mRight);
            }
        }
        return iterator(result);
    }
    template <class Key>
    iterator lower_bound(const Key& key) {
        return lower_bound(key, this->root(), this->end_node());
    }
    template <class Key>
    iterator find(const Key& key) {
        iterator result = lower_bound(key, this->root(), this->end_node());
        if (result.mNode == this->end_node() || key_less(key, static_cast<node*>(result.mNode)->mValue.first)) {
            result = iterator(this->end_node());
        }
        return result;
    }
    template <class Key>
    const_iterator find(const Key& key) const {
        const_iterator result = lower_bound(key);
        if (result.mNode == this->end_node() || key_less(key, static_cast<const node*>(result.mNode)->mValue.first)) {
            result = const_iterator(this->end_node());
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
        if (found == 0 || this->mFirst.compare()(found->mValue.first, key)) {
            return this->insert_node_at(parent, left, first, Value(key, typename Value::second_type()))->mValue;
        }
        return found->mValue;
    }

    // Adds the value; the second result is false if there is already one with its key.
    // Defined outside of the class: only so find_insert_position comes last in files that use it (AudioDevice, TeamAI).
    pair<iterator, bool> insert(const T& value);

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

template <class T, class Compare, class Allocator>
pair<typename __tree<T, Compare, Allocator>::iterator, bool> __tree<T, Compare, Allocator>::insert(const T& value) {
    node* found;
    bool left;
    bool first;
    node_base* parent = find_insert_position(value.first, found, left, first);
    if (found == 0 || value_less(found->mValue, value)) {
        return pair<iterator, bool>(iterator(this->insert_node_at(parent, left, first, value)), true);
    }
    return pair<iterator, bool>(iterator(found), false);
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
    public:
        bool operator()(const Key& a, const Key& b) const { return mCompare(a, b); }

    private:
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

// The base of a map. The iterators of the tree show the value of a map of classes as it is; those of a map of numbers
// convert it.
template <class Key, class T, class Compare, class Allocator, bool Transform = __is_map_number<T>::value>
class __map_imp
    : public __tree<typename __map_do_transform<Key, T, Compare, Allocator, Transform>::value_type,
                    typename __map_do_transform<Key, T, Compare, Allocator, Transform>::value_compare,
                    typename __map_do_transform<Key, T, Compare, Allocator, Transform>::allocator_type> {
    typedef __tree<typename __map_do_transform<Key, T, Compare, Allocator, Transform>::value_type,
                   typename __map_do_transform<Key, T, Compare, Allocator, Transform>::value_compare,
                   typename __map_do_transform<Key, T, Compare, Allocator, Transform>::allocator_type>
        base;

public:
    ~__map_imp() {}

    // The value with this key, a new one if there is none. For classes the default value is made before the pair (stack
    // places in 0x805B7B28), a map of numbers uses the function of the tree.
    template <class Value>
    Value& find_or_insert(const Key& key) {
        typename base::node* found;
        bool first;
        bool left;
        typename base::node_base* parent = find_insert_position(key, found, left, first);
        if (found == 0 || this->mFirst.compare()(found->mValue.first, key)) {
            const T& value = T();
            return this->insert_node_at(parent, left, first, Value(key, value))->mValue;
        }
        return found->mValue;
    }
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
    typedef pair<const Key, T> element;

public:
    class const_iterator;
    class iterator {
    public:
        iterator(const typename base::iterator& position) : mBase(position) {}
        iterator(const iterator& other) : mBase(other.mBase) {}
        element& operator*() const { return (element&)*mBase; }
        element* operator->() const { return &**this; }
        bool operator==(const iterator& other) const { return mBase == other.mBase; }
        bool operator!=(const iterator& other) const { return mBase != other.mBase; }
        operator typename base::iterator() const { return mBase; }

    private:
        friend class const_iterator;

        typename base::iterator mBase;
    };

    class const_iterator {
    public:
        const_iterator(const typename base::const_iterator& position) : mBase(position) {}
        const_iterator(const iterator& other) : mBase(other.mBase) {}
        const element& operator*() const { return *(const element*)&*mBase; }
        const element* operator->() const { return &**this; }
        bool operator==(const const_iterator& other) const { return mBase == other.mBase; }
        bool operator!=(const const_iterator& other) const { return mBase != other.mBase; }
        const_iterator& operator++() {
            ++mBase;
            return *this;
        }
        const_iterator& operator--() {
            --mBase;
            return *this;
        }

    private:
        typename base::const_iterator mBase;
    };

    ~__map_imp() {}
    // The iterators of the map are not those of the tree.
    iterator find(const Key& key) { return base::find(key); }
    const_iterator find(const Key& key) const { return base::find(key); }
};

template <class Key, class T, class Compare = less<Key>, class Allocator = allocator<pair<const Key, T> > >
class map {
    typedef __map_imp<Key, T, Compare, Allocator> base;

public:
    typedef pair<const Key, T> value_type;

    typedef typename base::iterator iterator;
    typedef typename base::const_iterator const_iterator;

    ~map() {}

    unsigned long size() const { return mImp.size(); }
    bool empty() const { return mImp.empty(); }
    const_iterator begin() const { return mImp.begin(); }
    const_iterator end() const { return mImp.end(); }
    const_iterator lower_bound(const Key& key) const { return mImp.lower_bound(key); }
    pair<iterator, bool> insert(const value_type& value) {
        // Through a pointer: a cast to a reference would convert with the constructor of pair.
        return mImp.insert(*(const typename base::value_type*)&value);
    }
    // Inlined in 0x80047628.
    void clear() { mImp.clear(); }
    iterator begin() { return mImp.begin(); }
    iterator end() { return mImp.end(); }
    iterator find(const Key& key) { return mImp.find(key); }
    const_iterator find(const Key& key) const { return mImp.find(key); }
    // Inlined in 0x800A1060.
    void erase(iterator position) { mImp.erase(position); }
    T& operator[](const Key& key) {
        return (T&)mImp.template find_or_insert<typename base::value_type>(key).second;
    }

private:
    // A member and not a base class: __sinit_ of CharaAi.cpp (0x8003E688) stores the count through the full address of the
    // map, which the compiler only does for a member object.
    base mImp;
};

}  // namespace std

#endif  // STD_MAP_H
