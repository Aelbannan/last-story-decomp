#ifndef STD_LIST_H
#define STD_LIST_H

#include <memory>
#include <msl_utility>

namespace std {

template <typename T>
class __list_imp;

// Doubly linked list with the element count first, as laid out by the runtime's C++ library. The names __list_deleter and
// __list_imp are in LastWorld_tools.rso. The destructor of 0x8046D9B0 has a test of its address for each of the three
// classes.
template <typename T>
class __list_deleter {
public:
    class const_iterator;
protected:
    struct NodeBase {
        NodeBase* mPrev;
        NodeBase* mNext;
    };
    struct Node : NodeBase {
        T mValue;
    };
    typedef allocator<Node> NodeAllocator;

public:
    class iterator {
        friend class __list_deleter;
        friend class const_iterator;
        friend class __list_imp<T>;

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

    class const_iterator {
        friend class __list_deleter;
        friend class __list_imp<T>;

    public:
        explicit const_iterator(const NodeBase* node) : mNode(node) {}
        const_iterator(const iterator& other) : mNode(other.mNode) {}
        const_iterator(const const_iterator& other) : mNode(other.mNode) {}
        const T& operator*() const { return static_cast<const Node*>(mNode)->mValue; }

    private:
        const NodeBase* mNode;
    };

protected:
    __list_deleter() : mSize(0) {
        NodeBase& end = mEnd.second();
        end.mPrev = end.mNext = &end;
    }
    ~__list_deleter() { clear(); }

    // Const, as the destructors need it: 0x8046D9B0, 0x804D14BC and 0x804FC2F4. __list_imp has its own, for the loops of
    // the game and for clear() in 0x8054FBE4.
    iterator begin() const { return iterator(mEnd.second().mNext); }
    iterator end() const { return iterator(const_cast<NodeBase*>(&mEnd.second())); }

    void clear() { erase(begin(), end()); }

    // Each element is destroyed before the next one is looked up (0x804FC2F4).
    iterator erase(iterator first, iterator last) {
        if (first != last) {
            NodeBase* back = last.mNode->mPrev;
            first.mNode->mPrev->mNext = back->mNext;
            back->mNext->mPrev = first.mNode->mPrev;
            while (first != last) {
                (*first).~T();
                NodeBase* erased = first.mNode;
                ++first;
                mEnd.first().deallocate(static_cast<Node*>(erased), 1);
                --mSize;
            }
        }
        return last;
    }

    void DeleteNode(Node* node) {
        node->mValue.~T();
        mEnd.first().deallocate(node, 1);
        --mSize;
    }

    unsigned int mSize;  // +0x00
    Metrowerks::details::compressed_pair_imp<NodeAllocator, NodeBase, 1> mEnd;  // +0x04: allocator and end of the list
};

template <typename T>
class __list_imp : private __list_deleter<T> {
    typedef typename __list_deleter<T>::NodeBase NodeBase;
    typedef typename __list_deleter<T>::Node Node;
    typedef typename __list_deleter<T>::NodeAllocator NodeAllocator;
    typedef Metrowerks::alloc_ptr<Node, NodeAllocator&, Metrowerks::number<unsigned long, 1> > NodeHolder;

public:
    typedef typename __list_deleter<T>::iterator iterator;
    typedef typename __list_deleter<T>::const_iterator const_iterator;
    using __list_deleter<T>::erase;

    iterator begin() { return iterator(mEnd.second().mNext); }
    iterator end() { return iterator(&mEnd.second()); }
    void clear() { erase(begin(), end()); }

    bool empty() const { return mSize == 0; }
    T& front() { return *begin(); }
    // Inlined in 0x8050D7F0.
    T& back() { return static_cast<Node*>(mEnd.second().mPrev)->mValue; }

    void push_back(const T& value) { insert(&mEnd.second(), value); }
    // Inlined in 0x8046C3FC.
    void push_front(const T& value) { insert(begin(), value); }
    // Inlined in Event::Manager (0x8047FCC0).
    void pop_front() { erase(begin()); }

    iterator erase(const_iterator position) {
        NodeBase* node = const_cast<NodeBase*>(position.mNode);
        NodeBase* next = node->mNext;
        node->mPrev->mNext = node->mNext;
        node->mNext->mPrev = node->mPrev;
        DeleteNode(static_cast<Node*>(node));
        return iterator(next);
    }

    iterator insert(iterator position, const T& value) { return iterator(insert(position.mNode, value)); }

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
    class const_iterator;
    class iterator {
        friend class list;
        friend class const_iterator;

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
    class const_iterator {
        friend class list;

    public:
        const_iterator(const iterator& other) : mBase(other.mBase) {}
        const_iterator(const const_iterator& other) : mBase(other.mBase) {}

    private:
        Base::const_iterator mBase;
    };

    iterator begin() { return Base::begin(); }
    iterator end() { return Base::end(); }
    bool empty() const { return Base::empty(); }
    // Inlined in 0x8046BF88 and 0x8046DD60.
    iterator erase(const_iterator position) { return Base::erase(position.mBase); }
    void push_back(T* const& value) { Base::push_back(value); }
    void clear() { Base::clear(); }
};

}  // namespace std

#endif  // STD_LIST_H
