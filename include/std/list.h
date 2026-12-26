#ifndef STD_LIST_H
#define STD_LIST_H

#include <memory>
#include <msl_utility>

namespace std {

// Doubly linked list with the element count first, as laid out by the runtime's C++ library. The names __list_deleter and
// __list_imp are in LastWorld_tools.rso. The destructor of 0x8046D9B0 has a test of its address for each of the three
// classes.
template <typename T>
class __list_deleter {
protected:
    struct NodeBase {
        NodeBase* mPrev;
        NodeBase* mNext;
    };
    struct Node : NodeBase {
        T mValue;
    };
    typedef allocator<Node> NodeAllocator;

    __list_deleter() : mSize(0) {
        NodeBase& end = mEnd.second();
        end.mPrev = end.mNext = &end;
    }
    ~__list_deleter() { clear(); }

    // Each element is destroyed before the next one is looked up (0x804FC2F4).
    void clear() {
        NodeBase* node = mEnd.second().mNext;
        NodeBase* end = &mEnd.second();
        if (mEnd.second().mNext != end) {
            NodeBase* tail = end->mPrev;
            node->mPrev->mNext = tail->mNext;
            tail->mNext->mPrev = node->mPrev;
            while (node != end) {
                static_cast<Node*>(node)->mValue.~T();
                NodeBase* erased = node;
                node = node->mNext;
                mEnd.first().deallocate(static_cast<Node*>(erased), 1);
                --mSize;
            }
        }
    }

    void DeleteNode(Node* node) {
        node->mValue.~T();
        mEnd.first().deallocate(node, 1);
        --mSize;
    }

    unsigned int mSize;
    Metrowerks::details::compressed_pair_imp<NodeAllocator, NodeBase, 1> mEnd;
};

template <typename T>
class __list_imp : private __list_deleter<T> {
    typedef typename __list_deleter<T>::NodeBase NodeBase;
    typedef typename __list_deleter<T>::Node Node;
    typedef typename __list_deleter<T>::NodeAllocator NodeAllocator;
    typedef Metrowerks::alloc_ptr<Node, NodeAllocator&, Metrowerks::number<unsigned long, 1> > NodeHolder;

public:
    class iterator {
        friend class __list_imp;

    public:
        // The comparisons are friends that take both sides, as in the runtime: the registers of 0x8046F4D4 need it.
        explicit iterator(NodeBase* node) : mNode(node) {}
        iterator(const iterator& other) : mNode(other.mNode) {}
        T& operator*() const { return static_cast<Node*>(mNode)->mValue; }
        T* operator->() const { return &static_cast<Node*>(mNode)->mValue; }
        iterator& operator++() {
            mNode = mNode->mNext;
            return *this;
        }
        friend bool operator==(const iterator& a, const iterator& b) { return a.mNode == b.mNode; }
        friend bool operator!=(const iterator& a, const iterator& b) { return a.mNode != b.mNode; }

    private:
        NodeBase* mNode;
    };

    iterator begin() { return iterator(mEnd.second().mNext); }
    iterator end() { return iterator(&mEnd.second()); }

    bool empty() const { return mSize == 0; }
    T& front() { return *begin(); }
    // Inlined in 0x8050D7F0.
    T& back() { return static_cast<Node*>(mEnd.second().mPrev)->mValue; }

    void push_back(const T& value) { insert(&mEnd.second(), value); }
    // Inlined in 0x8046C3FC.
    void push_front(const T& value) { insert(mEnd.second().mNext, value); }
    // Inlined in Event::Manager (0x8047FCC0).
    void pop_front() { erase(begin()); }

    iterator erase(iterator position) {
        NodeBase* node = position.mNode;
        NodeBase* next = node->mNext;
        node->mPrev->mNext = node->mNext;
        node->mNext->mPrev = node->mPrev;
        DeleteNode(static_cast<Node*>(node));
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
                static_cast<Node*>(node)->mValue.~T();
                NodeBase* erased = node;
                node = node->mNext;
                mEnd.first().deallocate(static_cast<Node*>(erased), 1);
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
        friend class list;

    public:
        iterator(Base::iterator it) : mBase(it) {}
        // The runtime's iterator is a template with a constructor for the non-const one, which is also its copy
        // constructor. A returned iterator is in memory because of it (0x8046BEE4).
        iterator(const iterator& other) : mBase(other.mBase) {}
        T*& operator*() const { return (T*&)*mBase; }
        iterator& operator++() {
            ++mBase;
            return *this;
        }
        friend bool operator==(const iterator& a, const iterator& b) { return a.mBase == b.mBase; }
        friend bool operator!=(const iterator& a, const iterator& b) { return a.mBase != b.mBase; }

    private:
        Base::iterator mBase;
    };

    iterator begin() { return Base::begin(); }
    iterator end() { return Base::end(); }
    bool empty() const { return Base::empty(); }
    // Inlined in 0x8046BF88 and 0x8046DD60.
    iterator erase(iterator position) { return Base::erase(position.mBase); }
    void push_back(T* const& value) { Base::push_back(value); }
    void clear() { Base::clear(); }
};

}  // namespace std

#endif  // STD_LIST_H
