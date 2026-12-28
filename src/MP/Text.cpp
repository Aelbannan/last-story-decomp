#include "MP/Text.h"

#include <string.h>
#include <wchar.h>

#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/StringUtil.h"

// Copy of all texts of the file, one after the other.
wchar_t* gTextBuffer;
MP::Text* gMpText;

namespace MP {

static const char* const sFileName = "/database/online/message_table_xx.u16";

inline Text::Text(atn::Task* parent) : atn::Task(parent) {
    mFile.LoadRequest(sFileName);
}

Text* Text::SetTask(atn::Task* parent) {
    if (gMpText == 0) {
        gMpText = new (MEMORY_TAG_1, "", "", 0) Text(parent);
    }
    return gMpText;
}

Text::~Text() {
    gMpText = 0;
    if (gTextBuffer != 0) {
        delete[] gTextBuffer;
        gTextBuffer = 0;
    }
}

bool Text::Query() {
    if (!mFile.IsLoading()) {
        unsigned int size = mFile.GetSize();
        fn_80505FC8(mFile.GetBuffer(), size);
        return true;
    }
    return false;
}

void Text::fn_80505FC8(const char* data, unsigned int size) {
    if (data == 0 || size == 0) {
        return;
    }
    atn::CsvU csv;
    int position;
    int index;

    int length = 0;
    csv.SetData((const wchar_t*)data, size / sizeof(wchar_t));
    while (csv.NextLine()) {
        const wchar_t* cell = csv.GetNextCell();
        if (*cell != 0 && *cell != L';' && *cell != L'#') {
            length += wcslen(csv.GetNextCell()) + 1;
        }
    }
    gTextBuffer = new (MEMORY_TAG_1, "", "", 0) wchar_t[length];

    position = 0;
    index = 0;
    csv.SetData((const wchar_t*)data, size / sizeof(wchar_t));
    while (csv.NextLine()) {
        const wchar_t* cell = csv.GetNextCell();
        if (*cell != 0 && *cell != L';' && *cell != L'#') {
            cell = csv.GetNextCell();
            atn::swprintf(&gTextBuffer[position], L"%s", cell);
            mTexts[index].mText = &gTextBuffer[position];
            position += wcslen(cell) + 1;
            index++;
            if (index >= TEXT_NUM) {
                break;
            }
        }
    }
}

}  // namespace MP
