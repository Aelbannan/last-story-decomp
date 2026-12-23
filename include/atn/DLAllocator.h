#ifndef ATN_DLALLOCATOR_H
#define ATN_DLALLOCATOR_H

namespace atn {

struct DLHeap;

class DLAllocator {
public:
    DLAllocator();  // 0x80084E50
    virtual ~DLAllocator();
    virtual char* Alloc(int size, int align);
    virtual DLHeap* GetFreeSize();
    virtual char* GetEnd();
    virtual char* GetBegin();
    virtual void GetInfo();

    void Init(char* begin, unsigned int size);
    unsigned int GetField10();  // used bytes
    unsigned int GetSize();

private:
    char* mBegin;
    unsigned int mSize;
    int mField0C;
    int mField10;
    DLHeap* mHeap;
};

}  // namespace atn

#endif  // ATN_DLALLOCATOR_H
