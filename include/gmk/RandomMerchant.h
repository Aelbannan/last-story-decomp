#ifndef GMK_RANDOMMERCHANT_H
#define GMK_RANDOMMERCHANT_H

#include "GimmickCommon.h"

namespace gmk {

class RandomMerchant : public GimmickCommon {
public:
    virtual void Draw();
    virtual bool Slot5();
    virtual atn::Model* GetCurrentModel();

protected:
    atn::Model mModel;           // +0xF4
};

} // namespace gmk

#endif // GMK_RANDOMMERCHANT_H
