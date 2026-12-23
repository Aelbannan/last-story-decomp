#ifndef ATN_EFFFILE_H
#define ATN_EFFFILE_H

#include "atn/LH_Effect.h"

namespace atn {

// Names from LastWorld_tools.rso: __ct__Q23atn7EffFileFv, LoadRequest__Q23atn7EffFileFPCc,
// IsLoading__Q23atn7EffFileFv, Destroy__Q23atn7EffFileFv, __dt__Q23atn7EffFileFv.
class EffFile {
public:
    EffFile();                           // 0x80237518
    ~EffFile();                          // 0x802375C4

    void LoadRequest(const char* name);  // 0x80237654
    int IsLoading();                     // 0x802376D0
    void Destroy();                      // 0x8023772C

    EffectSub* mField00;  // +0x00, set from the loaded data once loading is done
    LH_Effect mHandle; // +0x04
};

} // namespace atn

#endif // ATN_EFFFILE_H
