#ifndef STD_LIST_H
#define STD_LIST_H

#include <memory>
#include <msl_utility>

namespace std {

// Doubly linked list with the element count first, as laid out by the runtime's C++ library. The name __list_imp is in
// LastWorld_tools.rso.
template <typename T>
class __list_imp {
    struct NodeBase {
        NodeBase* mPrev;
        NodeBase* mNext;
    };
    struct Node : NodeBase {
        T mValue;
    };
    typedef allocator<Node> NodeAllocator;

    typedef Metrowerks::alloc_ptr<Node, NodeAllocator&, Metrowerks::number<unsigned long, 1> > NodeHolder;

public:
    class iterator {
        friend class __list_imp;

    public:
        explicit iterator(NodeBase* node) : mNode(node) {}
        T& operator*() const { return static_cast<Node*>(mNode)->mValue; }
        T* operator->() const { return &static_cast<Node*>(mNode)->mValue; }
        iterator& operator++() {
            mNode = mNode->mNext;
            return *this;
        }
        bool operator==(const iterator& other) const { return mNode == other.mNode; }
        bool operator!=(const iterator& other) const { return mNode != other.mNode; }

    private:
        NodeBase* mNode;
    };

    __list_imp() : mSize(0) {
        NodeBase& end = mEnd.second();
        end.mPrev = end.mNext = &end;
    }
    ~__list_imp() { clear(); }

    iterator begin() { return iterator(mEnd.second().mNext); }
    iterator end() { return iterator(&mEnd.second()); }

    bool empty() const { return mSize == 0; }
    T& front() { return *begin(); }

    void push_back(const T& value) { insert(&mEnd.second(), value); }
    // Inlined in Event::Manager (0x8047FCC0).
    void pop_front() { erase(begin()); }

    iterator erase(iterator position) {
        NodeBase* node = position.mNode;
        NodeBase* next = node->mNext;
        node->mPrev->mNext = node->mNext;
        node->mNext->mPrev = node->mPrev;
        delete static_cast<Node*>(node);
        --mSize;
        return iterator(next);
    }

    iterator insert(iterator position, const T& value) { return iterator(insert(position.mNode, value)); }

    void clear() { erase(begin(), end()); }

    iterator erase(iterator first, iterator last) {
        NodeBase* node = first.mNode;
        NodeBase* end = last.mNode;
        if (node != end) {
            NodeBase* tail = end->mPrev;
            node->mPrev->mNext = tail->mNext;
            tail->mNext->mPrev = node->mPrev;
            while (node != end) {
                Node* erased = static_cast<Node*>(node);
                node = node->mNext;
                delete erased;
                --mSize;
            }
        }
        return last;
    }

private:
    // Inlined in Loader::Request (0x80470604 and others).
    NodeBase* insert(NodeBase* position, const T& value) {
        NodeHolder hold(mEnd.first(), mEnd.first().allocate(1));
        new (&hold->mValue) T(value);
        NodeBase* node = hold.release();
        position->mPrev->mNext = node;
        node->mPrev = position->mPrev;
        position->mPrev = node;
        node->mNext = position;
        ++mSize;
        return node;
    }

    unsigned int mSize;
    Metrowerks::details::compressed_pair_imp<NodeAllocator, NodeBase, 1> mEnd;
};

template <typename T>
class list : public __list_imp<T> {};

// All lists of pointers share the code of one type: the RSO has __list_imp only for const void*, not for the pointer
// types of the lists, such as list<LoadCore*>.
template <typename T>
class list<T*> : private __list_imp<const void*> {
    typedef __list_imp<const void*> Base;

public:
    class iterator {
    public:
        iterator(Base::iterator it) : mBase(it) {}
        T*& operator*() const { return (T*&)*mBase; }
        iterator& operator++() {
            ++mBase;
            return *this;
        }
        bool operator==(const iterator& other) const { return mBase == other.mBase; }
        bool operator!=(const iterator& other) const { return mBase != other.mBase; }

    private:
        Base::iterator mBase;
    };

    iterator begin() { return Base::begin(); }
    iterator end() { return Base::end(); }
    void push_back(T* const& value) { Base::push_back(value); }
    void clear() { Base::clear(); }
};

}  // namespace std

#endif  // STD_LIST_H
