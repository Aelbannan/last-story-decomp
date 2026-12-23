#ifndef AREAEFFCONFIG_H
#define AREAEFFCONFIG_H

#include "atn/Color.h"
#include "atn/LH_Binary.h"
#include "atn/Task.h"

// Colours that the effects take in an area: the word EFF_CONFIG of the map file (0x80494354). sizeof 0x98.
class AreaEffConfig : public atn::Task {
public:
    static AreaEffConfig* SetTask(atn::Task* parent, const char* name);  // 0x80041A80

    // Values of the entry with the number type; a name selects one of several.
    const atn::Color* fn_80043014(int type, const char* name) const;  // 0x80043014

    virtual ~AreaEffConfig();
    virtual bool Query();
    virtual void LoopExecute();
    virtual void Draw();

    struct Info;

    struct InfoArray {
        unsigned int mCount;  // +0x00
        Info* mItems;         // +0x04

        ~InfoArray();
    };

    atn::LH_Binary mFile;     // +0x48
    InfoArray mInfos;         // +0x50
    float mFloats[16];        // +0x58
};

#endif  // AREAEFFCONFIG_H
