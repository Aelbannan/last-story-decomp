#pragma once
#ifndef ATN_IALLOCATOR_H
#define ATN_IALLOCATOR_H

namespace atn {

class IAllocator {
public:
    virtual IAllocator* Destroy(int flag) = 0;
    virtual unsigned char* Alloc(unsigned long size, unsigned long align) = 0;
    virtual void Reset() = 0;
    virtual unsigned char* GetEnd() const = 0;
    virtual unsigned char* GetBase() const = 0;
    virtual void Release() = 0;
};

}  // namespace atn

#endif  // ATN_IALLOCATOR_H
