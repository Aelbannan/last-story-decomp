#include "MapPartsColliTree.h"
#include "MemoryTag.h"

extern "C" int strcmp(const char* lhs, const char* rhs);
extern "C" char* strstr(const char* haystack, const char* needle);

MapPartsColliTree::MapPartsColliTree(atn::Task* parent, int field48, atn::CsvTab* csv)
    : MapPartsBase(parent, field48) {
    const char* name = csv->GetNextCell();
    mTree.LoadRequest(name);
    if (strstr(name, "_bird.") != 0 || strcmp(csv->GetNextCell(), "BIRDVIEW") == 0) {
        mTree.SetFlags(0x20);
    }
}

MapPartsColliTree* MapPartsColliTree::Create(atn::Task* parent, int field48, atn::CsvTab* csv) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MapPartsColliTree(parent, field48, csv);
    }
    return 0;
}

bool MapPartsColliTree::Query() {
    if (mTree.IsLoading()) {
        return false;
    }
    mTree.SetFlags(1);
    return true;
}

int MapPartsColliTree::Slot10() {
    return (mTree.GetFlags() >> 5) & 1;
}
