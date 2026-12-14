#ifndef EVENT_COMMONDATAW4_H
#define EVENT_COMMONDATAW4_H

template <typename T>
inline void*
operator new(unsigned long, T* p) {
    return p;
}

namespace Event {

class ResourceBase {
public:
    ResourceBase();
    virtual ~ResourceBase();
    int mField04;
};

union NameField {
    unsigned int mFlags;
    struct {
        unsigned char mFlag;
        char mBuffer[7];
    } mInline;
};

class CommonData {
public:
    virtual ~CommonData();
    int mField04;
    NameField mName;
    char* mNameHeap;
    int mField14;

    const char* GetName() const {
        if ((mName.mFlags >> 31) == 0) {
            return mName.mInline.mBuffer;
        }
        return mNameHeap;
    }
};

}  // namespace Event

#endif  // EVENT_COMMONDATAW4_H
