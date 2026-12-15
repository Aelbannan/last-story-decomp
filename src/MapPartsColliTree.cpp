#include "MapPartsColliTree.h"

extern "C" MapPartsColliTree* fn_80084320(unsigned int size, int align, const char* file,
                                          const char* func, int line);
extern "C" int strcmp(const char* lhs, const char* rhs);
extern "C" const char* strstr(const char* haystack, const char* needle);
extern "C" const char lbl_807569DC[];

MapPartsColliTree* MapPartsColliTree::Create(atn::Task* parent, int field48, atn::CsvTab* csv) {
    if (parent == 0) {
        return 0;
    }
    const char* nameBase = lbl_807569DC;
    MapPartsColliTree* result = new (fn_80084320(0xC8, 0xC, nameBase, nameBase, 0))
        MapPartsColliTree(parent, field48);
    if (result != 0) {
        fn_80058A1C(&result->mTree);
        const char* name = fn_8005B9CC(csv);
        fn_80058B78(&result->mTree, name);
        if (strstr(name, nameBase + 1) != 0 ||
            strcmp(fn_8005B9CC(csv), nameBase + 8) == 0) {
            result->mTree.mFlags08 |= 0x20;
        }
    }
    return result;
}

bool MapPartsColliTree::Query() {
    if (fn_80058BBC(&mTree) != 0) {
        return false;
    }
    mTree.mFlags08 |= 1;
    return true;
}

int MapPartsColliTree::Slot10() {
    return (mTree.mFlags08 >> 5) & 1;
}
