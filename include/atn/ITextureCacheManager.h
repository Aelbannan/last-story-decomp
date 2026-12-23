#pragma once
#ifndef ATN_ITEXTURECACHEMANAGER_H
#define ATN_ITEXTURECACHEMANAGER_H

#include <revolution/GX.h>

namespace atn {

// Divides the texture memory for GXSetTexRegionCallback (0x80076FD4). The class name is in LastWorld_tools.rso.
class ITextureCacheManager {
public:
    virtual ~ITextureCacheManager() {}
    virtual GXTexRegion* GetEntry(const GXTexObj* texture, GXTexMapID map) = 0;
};

}  // namespace atn

#endif  // ATN_ITEXTURECACHEMANAGER_H
