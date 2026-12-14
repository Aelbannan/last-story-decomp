// Auto-generated scaffold for db::GrowthParseGlobal
// primary vtable: 0x80783098  (2 virtuals)
// base:    atn::ParseTree
#pragma once
#ifndef SCAFFOLD_DB_GROWTHPARSEGLOBAL
#define SCAFFOLD_DB_GROWTHPARSEGLOBAL

#include "atn/ParseTree.h"
#include "os/OSTypes.h"

namespace db {
struct GrowthParseNode {
    u32 pad0;  // 0x00
    union {
        u32 intValue;    // 0x04
        f32 floatValue;  // 0x04
    };
};

class GrowthParseGlobal : public atn::ParseTree {
public:
    virtual ~GrowthParseGlobal();  // slot 0 0x8020FB6C
    virtual GrowthParseNode* vfunc1(const char* name);  // slot 1 0x8020F7D0

private:
    u8 reserved[0x14];      // 0x04..0x17 (base ParseTree fields in retail)
    u32 defaultValue;       // 0x18
};
}  // namespace db

#endif  // SCAFFOLD_DB_GROWTHPARSEGLOBAL
