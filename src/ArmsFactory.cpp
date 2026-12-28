#include "Gun.h"
#include "MemoryTag.h"
#include "Sword.h"
#include "db/EquipParam.h"

// The file name is descriptive.

Arms* CreateArms(int category, int number, int c, CharaTask* owner, int unused) {
    if (category < 3 && GetArmsParam(category, number) == 0) {
        return 0;
    }
    Arms* arms = 0;
    switch (category) {
    case 0:
        arms = new (MEMORY_TAG_3, "", "", 0) Sword(category, number, c, owner, unused);
        break;
    case 1:
        arms = new (MEMORY_TAG_3, "", "", 0) Gun(category, number, c, owner, unused);
        break;
    case 2:
        arms = new (MEMORY_TAG_3, "", "", 0) Gun(category, number, c, owner, unused);
        break;
    }
    return arms;
}
