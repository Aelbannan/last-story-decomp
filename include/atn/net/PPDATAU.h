#ifndef ATN_NET_PPDATAU_H
#define ATN_NET_PPDATAU_H

#include "atn/net/PPDATA.h"

namespace atn {
namespace net {

class PPDATAU : public PPDATA {
public:
    virtual void NotifyClear();
    virtual void ClearData();
    virtual void InitType();
};

}  // namespace net
}  // namespace atn

#endif  // ATN_NET_PPDATAU_H
