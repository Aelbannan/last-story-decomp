#pragma once
#ifndef ATN_XSCAOBJECT_H
#define ATN_XSCAOBJECT_H

#include "std/basic_string.h"
#include "std/map.h"
#include "std/vector.h"

namespace atn {

class XSCameraAnimation;

// Contents of an xsca file, sizeof 0x20. The class, GetInstance and the vector with its element type are in
// LastWorld_tools.rso.
class XSCAObject {
public:
    explicit XSCAObject(char* buffer);  // 0x805BDD20
    ~XSCAObject();                      // 0x805BDD78

    // 0x805BDCC0: camera animation by its number, created when it is needed first.
    XSCameraAnimation* GetInstance(unsigned int index);

private:
    typedef std::pair<unsigned char*, XSCameraAnimation*> Instance;

    // Owned array, sizeof 4, like boost::scoped_array; the name is descriptive.
    class NameArray {
    public:
        NameArray() : mNames(0) {}
        ~NameArray() { delete[] mNames; }

        void Reset(std::string* names) {
            std::string* old = mNames;
            mNames = names;
            delete[] old;
        }
        std::string& operator[](unsigned int index) const { return mNames[index]; }

    private:
        std::string* mNames;  // +0x00
    };

    int fn_805BD4BC();                                                         // 0x805BD4BC: reads the list
    XSCameraAnimation* fn_805BDE4C(Instance& instance, const std::string& name);  // 0x805BDE4C
    // 0x805BE380: the same for a file with the other byte order
    XSCameraAnimation* fn_805BE380(Instance& instance, const std::string& name);
    void fn_805BE900(const char* data, XSCameraAnimation* animation, int element);  // 0x805BE900: with byte order
    void fn_805BEA38(const char* data, XSCameraAnimation* animation, int element);  // 0x805BEA38: reads one curve

    char* mBuffer;                     // +0x00
    unsigned int mCount;               // +0x04
    int mUnk08;                        // +0x08: result of 0x805BD4BC
    int mIsSwapped;                    // +0x0C
    std::vector<Instance> mInstances;  // +0x10: the block of the file and its animation
    NameArray mNames;                  // +0x1C
};

}  // namespace atn

#endif  // ATN_XSCAOBJECT_H
