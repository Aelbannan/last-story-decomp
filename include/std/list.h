#ifndef STD_LIST_H
#define STD_LIST_H

namespace std {

// Doubly linked list with the element count first, as laid out by the runtime's C++ library.
template <typename T>
class list {
    struct NodeBase {
        NodeBase* mPrev;
        NodeBase* mNext;
    };
    struct Node : NodeBase {
        T mValue;
    };

public:
    class iterator {
    public:
        explicit iterator(NodeBase* node) : mNode(node) {}
        T& operator*() const { return static_cast<Node*>(mNode)->mValue; }
        T* operator->() const { return &static_cast<Node*>(mNode)->mValue; }
        iterator& operator++() {
            mNode = mNode->mNext;
            return *this;
        }
        bool operator!=(const iterator& other) const { return mNode != other.mNode; }

    private:
        NodeBase* mNode;
    };

    list() : mSize(0) { mEnd.mPrev = mEnd.mNext = &mEnd; }
    ~list() { clear(); }

    iterator begin() { return iterator(mEnd.mNext); }
    iterator end() { return iterator(&mEnd); }

    void clear() {
        NodeBase* node = mEnd.mNext;
        if (node != &mEnd) {
            NodeBase* last = mEnd.mPrev;
            node->mPrev->mNext = last->mNext;
            last->mNext->mPrev = node->mPrev;
            do {
                Node* erased = static_cast<Node*>(node);
                node = node->mNext;
                delete erased;
                --mSize;
            } while (node != &mEnd);
        }
    }

private:
    unsigned int mSize;
    NodeBase mEnd;
};

}  // namespace std

#endif  // STD_LIST_H
