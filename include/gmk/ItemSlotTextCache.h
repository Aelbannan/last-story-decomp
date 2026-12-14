#ifndef GMK_ITEMSLOTTEXTCACHE_H
#define GMK_ITEMSLOTTEXTCACHE_H

#include "atn/Task.h"

namespace gmk {

class ItemSlotTextCache : public atn::Task {
public:
    explicit ItemSlotTextCache(atn::Task* parent);
    virtual ~ItemSlotTextCache();
};

extern ItemSlotTextCache* gItemSlotTextCache;

} // namespace gmk

#endif // GMK_ITEMSLOTTEXTCACHE_H
