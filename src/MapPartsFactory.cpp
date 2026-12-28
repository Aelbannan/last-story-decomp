// Creates the parts of a map. The name of the file is descriptive.
#include "MapPartsFactory.h"

#include "MapPartsArea.h"
#include "MapPartsBase.h"
#include "MapPartsColliTree.h"
#include "MapPartsEfp.h"
#include "MapPartsFlare.h"
#include "MapPartsGimmickLoc.h"
#include "MapPartsLocatorSet.h"
#include "MapPartsModel.h"
#include "MapPartsOcean.h"

#include <string.h>

int GetPartType(const char* cell) {
    if (!strcmp(cell, "MODEL")) {
        return 0;
    }
    if (!strcmp(cell, "COLLI_TREE")) {
        return 2;
    }
    if (!strcmp(cell, "EFP")) {
        return 3;
    }
    if (!strcmp(cell, "LOCATORS")) {
        return 4;
    }
    if (!strcmp(cell, "GIMMICK_LOC")) {
        return 5;
    }
    if (!strcmp(cell, "AREAFILE")) {
        return 6;
    }
    if (!strcmp(cell, "LENSFLARE")) {
        return 7;
    }
    if (!strcmp(cell, "OCEAN")) {
        return 1;
    }
    return -1;
}

MapPartsBase* CreatePart(atn::Task* parent, const char* cell, atn::CsvTab& csv) {
    switch (GetPartType(cell)) {
        case MapPartsBase::TYPE_MODEL:
            return MapPartsModel::SetTask(parent, 0, csv);
        case MapPartsBase::TYPE_COLLI_TREE:
            return MapPartsColliTree::SetTask(parent, 2, csv);
        case MapPartsBase::TYPE_EFP:
            return MapPartsEfp::SetTask(parent, 3, csv);
        case MapPartsBase::TYPE_LOCATOR_SET:
            return MapPartsLocatorSet::SetTask(parent, 4, csv);
        case MapPartsBase::TYPE_GIMMICK_LOC:
            return MapPartsGimmickLoc::SetTask(parent, 5, csv);
        case MapPartsBase::TYPE_AREA:
            return MapPartsArea::SetTask(parent, 6, csv);
        case MapPartsBase::TYPE_FLARE:
            return MapPartsFlare::SetTask(parent, 7, csv);
        case MapPartsBase::TYPE_OCEAN:
            return MapPartsOcean::SetTask(parent, 0, csv);
    }
    return 0;
}
