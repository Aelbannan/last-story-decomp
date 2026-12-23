#include "MapTask.h"
#include "MemoryTag.h"

extern "C" int sprintf(char* buffer, const char* format, ...);

int MapTask::GetMapGroupName(char* name, int type, int id) {
    switch (type) {
    case 0:
        sprintf(name, "wd%03d", id);
        break;
    case 1:
        sprintf(name, "tw%02d", id);
        break;
    case 2:
        sprintf(name, "dg%03d", id);
        break;
    case 3:
    case 4:
        sprintf(name, "mp%03d", id);
        break;
    default:
        return 0;
    }
    return 1;
}

MapTask* MapTask::SetTask(atn::Task* parent, const char* fileName) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MapTask(parent, fileName);
    }
    return 0;
}
