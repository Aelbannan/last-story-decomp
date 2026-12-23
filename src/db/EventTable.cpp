#include "db/EventTable.h"

#include <stdlib.h>
#include <string.h>

#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/File.h"
#include "atn/StringUtil.h"

// Reads the list of the events. The file name is descriptive.

static const char* const sFileName = "/boot/event_id_table.csv";

namespace db {
namespace Event {

// The name is descriptive.
static inline int GetScreenType(const char* name) {
    if (strcmp(name, "CAPTURE") == 0) {
        return 1;
    }
    if (strcmp(name, "CAMERA") == 0) {
        return 2;
    }
    return strcmp(name, "TV") != 0 ? 0 : 3;
}

// The name is descriptive.
static inline int GetBlendType(const char* name) {
    if (strcmp(name, "CAMERA") == 0) {
        return 1;
    }
    return strcmp(name, "ADD") != 0 ? 0 : 2;
}

Table* Table::Instance() {
    static Table instance;
    return &instance;
}

void Table::Load() {
    unsigned int size = 0;
    char* data = atn::FileReadBuffer(sFileName, size, false);
    if (data == 0) {
        return;
    }
    atn::Csv csv;
    int count = 0;
    csv.SetData(data, size);
    while (csv.NextLine()) {
        const char* cell = csv.GetNextCell();
        if (cell[0] != '\0' && cell[0] != '#') {
            count++;
        }
    }

    mEntries.Create(count, MEMORY_TAG_4, "");

    int index = 0;
    Entry entry;
    csv.SetData(data, size);
    while (csv.NextLine()) {
        const char* cell = csv.GetNextCell();
        if (cell[0] == '\0' || cell[0] == '#') {
            continue;
        }
        entry.mId = atoi(cell);
        csv.GetNextCell();
        entry.mName = csv.GetNextCell();
        entry.mUnk44 = GetScreenType(csv.GetNextCell());
        entry.mUnk48 = GetScreenType(csv.GetNextCell());
        entry.mUnk4C = 0;
        entry.mUnk4C |= atoi(csv.GetNextCell()) != 0 ? 1 : 0;
        entry.mUnk4C |= atoi(csv.GetNextCell()) != 0 ? 2 : 0;
        entry.mUnk4C |= atoi(csv.GetNextCell()) != 0 ? 4 : 0;
        entry.mUnk4C |= atoi(csv.GetNextCell()) != 0 ? 8 : 0;
        entry.mUnk50 = GetBlendType(csv.GetNextCell());
        entry.mUnk54 = atn::atof(csv.GetNextCell());
        entry.mUnk58 = strcmp(csv.GetNextCell(), "") == 0 ? 1.0f : atn::atof(csv.GetCell());
        entry.mUnk5C = strcmp(csv.GetNextCell(), "") == 0 ? 1.0f : atn::atof(csv.GetCell());
        entry.mUnk4C |= atoi(csv.GetNextCell()) != 0 ? 16 : 0;
        mEntries[index] = entry;
        index++;
    }
    atn::FileFreeBuffer(data, false);
}

Table::Entry* Table::GetEntryById(int id) {
    int num = mEntries.size();
    for (int i = 0; i < num; i++) {
        if (id == mEntries[i].mId) {
            return &mEntries[i];
        }
    }
    return 0;
}

int Table::GetIdByFilename(const char* filename) {
    int num = mEntries.size();
    for (int i = 0; i < num; i++) {
        Entry& entry = mEntries[i];
        if (strstr(filename, entry.mName.c_str()) != 0) {
            return entry.mId;
        }
    }
    return -1;
}

}  // namespace Event
}  // namespace db
