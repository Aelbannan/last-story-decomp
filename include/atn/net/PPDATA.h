#ifndef ATN_NET_PPDATA_H
#define ATN_NET_PPDATA_H

namespace atn {
namespace net {

struct PPDATAStorage {
    int mType;
    int mField04;
    char mPad[0x18];
    char mBuffer[0x440];
};

class PPDATA : public PPDATAStorage {
public:
    virtual ~PPDATA();
    void Clear();
};

}  // namespace net
}  // namespace atn

#endif  // ATN_NET_PPDATA_H
