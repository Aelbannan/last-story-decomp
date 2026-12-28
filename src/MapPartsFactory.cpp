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

int fn_80496A28(const char* cell) {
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

MapPartsBase* fn_80496B3C(atn::Task* parent, const char* cell, atn::CsvTab& csv) {
    switch (fn_80496A28(cell)) {
        case 0:
            return MapPartsModel::SetTask(parent, 0, csv);
        case 2:
            return MapPartsColliTree::SetTask(parent, 2, csv);
        case 3:
            return MapPartsEfp::SetTask(parent, 3, csv);
        case 4:
            return MapPartsLocatorSet::SetTask(parent, 4, csv);
        case 5:
            return MapPartsGimmickLoc::SetTask(parent, 5, csv);
        case 6:
            return MapPartsArea::SetTask(parent, 6, csv);
        case 7:
            return MapPartsFlare::SetTask(parent, 7, csv);
        case 1:
            return MapPartsOcean::SetTask(parent, 0, csv);
    }
    return 0;
}
