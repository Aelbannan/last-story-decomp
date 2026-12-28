#include "db/SpText.h"

#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/File.h"
#include "atn/Loader.h"
#include "atn/SimpleArray.h"
#include "atn/StringUtil.h"
#include "atn/ptr_string.h"
#include "db/CharaParam.h"
#include "db/EquipParam.h"

// Texts of the skills of the weapons. The file name is descriptive. The offsets in the string pool (0, 8, 0x16, 0x2A at
// 0x807834D4) show that every format string ends with two zeros.

static const char* const sTypesFileName = "/boot/sp_types_text_xx.u16";
static const char* const sCondsFileName = "/boot/sp_conds_text_xx.u16";
static const char* const sFileName = "/boot/sp_text_xx.u16";

enum { NUM_TYPES = 73, NUM_CONDITIONS = 27 };

typedef atn::ptr_string_base<wchar_t, 0> Text;

// Text for one argument of a condition, sizeof 0xC. Constructor 0x8021BE80, destructor 0x8021BE40. The name is
// descriptive.
struct ArgumentText {
    int mArgument;  // +0x00
    Text mText;     // +0x04
};

// Text for a whole skill, sizeof 0x14. The name is descriptive.
struct SkillText {
    int mType;             // +0x00
    int mCondition;        // +0x04
    int mArgument;         // +0x08
    const wchar_t* mText;  // +0x0C
    int mShowsRate;        // +0x10
};

static Text* sTypeTexts;
static wchar_t* sTypeBuffer;
static Text* sConditionTexts;
static wchar_t* sConditionBuffer;
static SkillText* sSkillTexts;
static unsigned int sSkillTextNum;
static wchar_t* sSkillBuffer;

// One array per section of sp_conds_text_xx.u16 after the first.
static atn::SimpleArray<ArgumentText> sArguments1;
static atn::SimpleArray<ArgumentText> sArguments2;
static atn::SimpleArray<ArgumentText> sArguments3;
static atn::SimpleArray<ArgumentText> sArguments4;
static atn::SimpleArray<ArgumentText> sArguments5;
static atn::SimpleArray<ArgumentText> sArguments6;

// The names of the inline functions are descriptive.
static inline const wchar_t* GetArgumentText(const atn::SimpleArray<ArgumentText>& texts, int argument) {
    for (unsigned int i = 0; i < texts.size(); i++) {
        if (argument == texts[i].mArgument) {
            return texts[i].mText.c_str();
        }
    }
    return 0;
}

// Not static: the start of 0x8021B060 is that of a function with another one in front of it in the file. Which of the
// helpers that was is not proven.
const SkillText* GetSkillText(int type, int condition, int argument) {
    for (unsigned int i = 0; i < sSkillTextNum; i++) {
        if (type == sSkillTexts[i].mType && condition == sSkillTexts[i].mCondition &&
            (argument == 0 || argument == sSkillTexts[i].mArgument)) {
            return &sSkillTexts[i];
        }
    }
    return 0;
}

enum ArgumentFormat {
    ARGUMENT_NONE,
    ARGUMENT_TEXT,
    ARGUMENT_TYPE_NAME,
    ARGUMENT_NUMBER,
    ARGUMENT_NUMBER_50,
    ARGUMENT_NUMBER_2,
    ARGUMENT_TENTH,
    ARGUMENT_PERCENT
};

static inline ArgumentFormat GetArgumentFormat(int type) {
    switch (type) {
        case 3:
        case 67:
            return ARGUMENT_TENTH;
        case 5:
        case 32:
        case 33:
        case 66:
        case 68:
            return ARGUMENT_PERCENT;
        case 4:
        case 7:
        case 8:
        case 10:
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 35:
        case 36:
        case 43:
        case 44:
        case 45:
        case 51:
        case 52:
        case 53:
        case 54:
        case 55:
        case 56:
        case 57:
        case 58:
        case 59:
        case 69:
        case 71:
            return ARGUMENT_NUMBER;
        case 63:
            return ARGUMENT_TEXT;
        default:
            return ARGUMENT_TYPE_NAME;
        case 0:
            return ARGUMENT_NONE;
    }
}

// The tests for ';' and '#' here and in LoadSpText are inferred, see db/TreasureTable.cpp: '\0' alone decides, so they
// leave no instructions, but without them the compiler optimises the second loop, which the game does not show.
void LoadSpTypesText() {
    const wchar_t* text;
    int position;
    atn::CsvU csv;
    sTypeTexts = new (MEMORY_TAG_3, "", "", 0) Text[NUM_TYPES];
    sConditionTexts = new (MEMORY_TAG_3, "", "", 0) Text[NUM_CONDITIONS];
    if (sTypeBuffer != 0) {
        return;
    }
    int size;
    char* data = atn::Loader::sInstance->ReadFile(sTypesFileName, &size, 0x20);
    int length = 0;
    csv.SetData((wchar_t*)data, size / 2);
    while (csv.NextLine()) {
        const wchar_t* cell = csv.GetNextCell();
        if (cell[0] != L';' && cell[0] != L'#' && cell[0] == L'\0') {
            csv.GetNextCell();
            length += wcslen(csv.GetNextCell()) + 1;
        }
    }
    sTypeBuffer = new (MEMORY_TAG_12, "", "", 0) wchar_t[length];

    int index = 0;
    position = 0;
    csv.SetData((wchar_t*)data, size / 2);
    while (csv.NextLine()) {
        const wchar_t* cell = csv.GetNextCell();
        if (cell[0] != L';' && cell[0] != L'#' && cell[0] == L'\0') {
            csv.GetNextCell();
            text = csv.GetNextCell();
            atn::swprintf(&sTypeBuffer[position], L"%s\0", text);
            if (index < NUM_TYPES) {
                sTypeTexts[index].mText = &sTypeBuffer[position];
            }
            position += wcslen(text) + 1;
            index++;
        }
    }
    atn::Loader::sInstance->FreeFile(data);
}

void LoadSpCondsText() {
    const wchar_t* text;
    int index;
    int position;
    int textSection;
    atn::CsvU csv;
    if (sConditionBuffer != 0) {
        return;
    }
    int size;
    char* data = atn::Loader::sInstance->ReadFile(sCondsFileName, &size, 0x20);
    int count = 0;
    int length = 0;
    int section = 0;
    csv.SetData((wchar_t*)data, size / 2);
    while (csv.NextLine()) {
        if (section == 0) {
            if (csv.GetNextCell()[0] == L'\0') {
                if (csv.GetNextCell()[0] != L'\0') {
                    length += wcslen(csv.GetNextCell()) + 1;
                    count++;
                } else {
                    count = 0;
                    section++;
                }
            }
        } else if (section == 1) {
            if (csv.GetNextCell()[0] == L'\0') {
                if (csv.GetNextCell()[0] != L'\0') {
                    length += wcslen(csv.GetNextCell()) + 1;
                    count++;
                } else {
                    sArguments1.Create(count);
                    count = 0;
                    section++;
                }
            }
        } else if (section == 2) {
            if (csv.GetNextCell()[0] == L'\0') {
                if (csv.GetNextCell()[0] != L'\0') {
                    length += wcslen(csv.GetNextCell()) + 1;
                    count++;
                } else {
                    sArguments2.Create(count);
                    count = 0;
                    section++;
                }
            }
        } else if (section == 3) {
            if (csv.GetNextCell()[0] == L'\0') {
                if (csv.GetNextCell()[0] != L'\0') {
                    length += wcslen(csv.GetNextCell()) + 1;
                    count++;
                } else {
                    sArguments3.Create(count);
                    count = 0;
                    section++;
                }
            }
        } else if (section == 4) {
            if (csv.GetNextCell()[0] == L'\0') {
                if (csv.GetNextCell()[0] != L'\0') {
                    length += wcslen(csv.GetNextCell()) + 1;
                    count++;
                } else {
                    sArguments4.Create(count);
                    count = 0;
                    section++;
                }
            }
        } else if (section == 5) {
            if (csv.GetNextCell()[0] == L'\0') {
                if (csv.GetNextCell()[0] != L'\0') {
                    length += wcslen(csv.GetNextCell()) + 1;
                    count++;
                } else {
                    sArguments5.Create(count);
                    count = 0;
                    section++;
                }
            }
        } else if (section == 6) {
            if (csv.GetNextCell()[0] == L'\0') {
                if (csv.GetNextCell()[0] != L'\0') {
                    length += wcslen(csv.GetNextCell()) + 1;
                    count++;
                } else {
                    sArguments6.Create(count);
                    count = 0;
                    section++;
                }
            }
        } else {
            break;
        }
    }
    if (count > 0) {
        sArguments6.Create(count);
    }
    sConditionBuffer = new (MEMORY_TAG_12, "", "", 0) wchar_t[length];

    index = 0;
    position = 0;
    textSection = 0;
    csv.SetData((wchar_t*)data, size / 2);
    while (csv.NextLine()) {
        if (textSection == 0) {
            if (csv.GetNextCell()[0] == L'\0') {
                if (csv.GetNextCell()[0] != L'\0') {
                    text = csv.GetNextCell();
                    atn::swprintf(&sConditionBuffer[position], L"%s\0", text);
                    if (index < NUM_CONDITIONS) {
                        sConditionTexts[index].mText = &sConditionBuffer[position];
                    }
                    position += wcslen(text) + 1;
                    index++;
                } else {
                    index = 0;
                    textSection++;
                }
            }
        } else if (textSection == 1) {
            if (csv.GetNextCell()[0] == L'\0') {
                const wchar_t* cell = csv.GetNextCell();
                if (cell[0] != L'\0') {
                    int argument = atn::atoi(cell);
                    text = csv.GetNextCell();
                    atn::swprintf(&sConditionBuffer[position], L"%s\0", text);
                    sArguments1[index].mArgument = argument;
                    sArguments1[index].mText.mText = &sConditionBuffer[position];
                    index++;
                    position += wcslen(text) + 1;
                } else {
                    index = 0;
                    textSection++;
                }
            }
        } else if (textSection == 2) {
            if (csv.GetNextCell()[0] == L'\0') {
                const wchar_t* cell = csv.GetNextCell();
                if (cell[0] != L'\0') {
                    int argument = atn::atoi(cell);
                    text = csv.GetNextCell();
                    atn::swprintf(&sConditionBuffer[position], L"%s\0", text);
                    sArguments2[index].mArgument = argument;
                    sArguments2[index].mText.mText = &sConditionBuffer[position];
                    index++;
                    position += wcslen(text) + 1;
                } else {
                    index = 0;
                    textSection++;
                }
            }
        } else if (textSection == 3) {
            if (csv.GetNextCell()[0] == L'\0') {
                const wchar_t* cell = csv.GetNextCell();
                if (cell[0] != L'\0') {
                    int argument = atn::atoi(cell);
                    text = csv.GetNextCell();
                    atn::swprintf(&sConditionBuffer[position], L"%s\0", text);
                    sArguments3[index].mArgument = argument;
                    sArguments3[index].mText.mText = &sConditionBuffer[position];
                    index++;
                    position += wcslen(text) + 1;
                } else {
                    index = 0;
                    textSection++;
                }
            }
        } else if (textSection == 4) {
            if (csv.GetNextCell()[0] == L'\0') {
                const wchar_t* cell = csv.GetNextCell();
                if (cell[0] != L'\0') {
                    int argument = atn::atoi(cell);
                    text = csv.GetNextCell();
                    atn::swprintf(&sConditionBuffer[position], L"%s\0", text);
                    sArguments4[index].mArgument = argument;
                    sArguments4[index].mText.mText = &sConditionBuffer[position];
                    index++;
                    position += wcslen(text) + 1;
                } else {
                    index = 0;
                    textSection++;
                }
            }
        } else if (textSection == 5) {
            if (csv.GetNextCell()[0] == L'\0') {
                const wchar_t* cell = csv.GetNextCell();
                if (cell[0] != L'\0') {
                    int argument = atn::atoi(cell);
                    text = csv.GetNextCell();
                    atn::swprintf(&sConditionBuffer[position], L"%s\0", text);
                    sArguments5[index].mArgument = argument;
                    sArguments5[index].mText.mText = &sConditionBuffer[position];
                    index++;
                    position += wcslen(text) + 1;
                } else {
                    index = 0;
                    textSection++;
                }
            }
        } else if (textSection == 6) {
            if (csv.GetNextCell()[0] == L'\0') {
                const wchar_t* cell = csv.GetNextCell();
                if (cell[0] != L'\0') {
                    int argument = atn::atoi(cell);
                    text = csv.GetNextCell();
                    atn::swprintf(&sConditionBuffer[position], L"%s\0", text);
                    sArguments6[index].mArgument = argument;
                    sArguments6[index].mText.mText = &sConditionBuffer[position];
                    index++;
                    position += wcslen(text) + 1;
                } else {
                    index = 0;
                    textSection++;
                }
            }
        } else {
            break;
        }
    }
    atn::Loader::sInstance->FreeFile(data);
}

int MakeSpTypeText(wchar_t* text, const db::wp::SP* sp) {
    if (sp != 0) {
        int type = sp->mType;
        int value = sp->mValue;
        const wchar_t* format = sTypeTexts[type].c_str();
        switch (type) {
            case 3:
            case 67:
                atn::swprintf(text, format, value / 10.0f);
                return 1;
            case 4:
            case 5:
            case 7:
            case 8:
            case 10:
            case 27:
            case 28:
            case 29:
            case 30:
            case 31:
            case 32:
            case 33:
            case 36:
            case 43:
            case 44:
            case 45:
            case 51:
            case 52:
            case 53:
            case 54:
            case 55:
            case 56:
            case 57:
            case 58:
            case 59:
            case 66:
            case 69:
            case 70:
            case 71:
                atn::swprintf(text, format, value);
                return 1;
            case 63:
                atn::swprintf(text, format, sArguments1[value].mText.c_str());
                return 1;
            default:
                atn::swprintf(text, format);
                return 1;
            case 0:
                return 0;
        }
    }
    return 0;
}

int MakeSpCondText(wchar_t* text, int condition, int argument) {
    const wchar_t* format = sConditionTexts[condition].c_str();
    switch (condition) {
        case 1:
            text[0] = L'\0';
            return 1;
        case 4:
            atn::swprintf(text, format, GetArgumentText(sArguments1, argument));
            return 1;
        case 5:
            atn::swprintf(text, format, GetArgumentText(sArguments2, argument));
            return 1;
        case 6:
            atn::swprintf(text, format, GetArgumentText(sArguments3, argument));
            return 1;
        case 7:
            atn::swprintf(text, format, GetArgumentText(sArguments4, argument));
            return 1;
        case 8: {
            const wchar_t* name = GetArgumentText(sArguments5, argument);
            if (argument == 0) {
                atn::swprintf(text, format, name);
            } else {
                const ArmsParam* weapon = GetArmsParam(0, argument + 300);
                if (weapon == 0) {
                    break;
                }
                wchar_t weaponName[256];
                atn::swprintf(weaponName, name, weapon->mName);
                atn::swprintf(text, format, weaponName);
            }
            return 1;
        }
        case 15:
            atn::swprintf(text, format, GetArgumentText(sArguments6, argument));
            return 1;
        case 20: {
            const db::CharaIdTable* table = 0;
            for (unsigned int i = 0; i < db::GetCharaIdTableSize(); i++) {
                // BUG: when no id fits, table is the last one and not 0.
                table = db::GetCharaIdTableFromIndex(i);
                if (strlen(table->mFileName) >= 13) {
                    int id = atoi(table->mFileName + 2) * 10000 + atoi(table->mFileName + 8) * 100 +
                             atoi(table->mFileName + 11);
                    if (id == argument) {
                        break;
                    }
                }
            }
            if (table == 0) {
                break;
            }
            atn::swprintf(text, format, table->mName);
            return 1;
        }
        default:
            atn::swprintf(text, format);
            return 1;
        case 0:
            break;
    }
    return 0;
}

void LoadSpText() {
    const wchar_t* text;
    int position;
    atn::CsvU csv;
    int size;
    char* data = atn::Loader::sInstance->ReadFile(sFileName, &size, 0x20);
    csv.SetData((wchar_t*)data, size / 2);
    int length = 0;
    sSkillTextNum = 0;
    while (csv.NextLine()) {
        const wchar_t* cell = csv.GetNextCell();
        if (cell[0] != L';' && cell[0] != L'#' && cell[0] == L'\0') {
            csv.GetNextCell();
            csv.GetNextCell();
            csv.GetNextCell();
            length += wcslen(csv.GetNextCell()) + 1;
            sSkillTextNum++;
        }
    }
    sSkillBuffer = new (MEMORY_TAG_12, "", "", 0) wchar_t[length];
    sSkillTexts = new (MEMORY_TAG_3, "", "", 0) SkillText[sSkillTextNum];

    int index = 0;
    position = 0;
    csv.SetData((wchar_t*)data, size / 2);
    while (csv.NextLine()) {
        const wchar_t* cell = csv.GetNextCell();
        if (cell[0] != L';' && cell[0] != L'#' && cell[0] == L'\0') {
            int type = atn::atoi(csv.GetNextCell());
            int condition = atn::atoi(csv.GetNextCell());
            int argument = atn::atoi(csv.GetNextCell());
            text = csv.GetNextCell();
            atn::swprintf(&sSkillBuffer[position], L"%s\0", text);
            sSkillTexts[index].mType = type;
            sSkillTexts[index].mCondition = condition;
            sSkillTexts[index].mArgument = argument;
            sSkillTexts[index].mText = &sSkillBuffer[position];
            position += wcslen(text) + 1;
            int showsRate = atn::atoi(csv.GetNextCell());
            sSkillTexts[index].mShowsRate = showsRate;
            index++;
        }
    }
    atn::Loader::sInstance->FreeFile(data);
}

static inline int GetConditionText(wchar_t* text, const db::wp::SP* sp) {
    if (sp != 0) {
        return MakeSpCondText(text, sp->mCondition, sp->mArgument);
    }
    return 0;
}

// Condition and effect without a text of their own. Always inlined and not in the game as a function of its own; the
// name is descriptive.
int GetCombinedText(wchar_t* text, const db::wp::SP* sp) {
    if (sp != 0) {
        wchar_t condition[256];
        wchar_t type[256];
        memset(condition, 0, sizeof(condition));
        memset(type, 0, sizeof(type));
        if (GetConditionText(condition, sp) && MakeSpTypeText(type, sp)) {
            if (condition[0] != L'\0') {
                atn::swprintf(text, L"%s %s\0", condition, type);
            } else {
                atn::swprintf(text, L"%s\0", type);
            }
            return 1;
        }
    }
    return 0;
}

int MakeSpText(wchar_t* text, const db::wp::SP* sp) {
    if (sp != 0) {
        const SkillText* skill = GetSkillText(sp->mType, sp->mCondition, sp->mArgument);
        if (skill != 0 && skill->mText[0] != L'\0') {
            switch (GetArgumentFormat(sp->mType)) {
                case ARGUMENT_NONE:
                    atn::swprintf(text, skill->mText);
                    break;
                case ARGUMENT_TEXT:
                    atn::swprintf(text, skill->mText, sArguments1[sp->mValue].mText.c_str());
                    break;
                case ARGUMENT_TYPE_NAME:
                    atn::swprintf(text, skill->mText, sTypeTexts[sp->mType].c_str());
                    break;
                case ARGUMENT_NUMBER:
                    atn::swprintf(text, skill->mText, sp->mValue);
                    break;
                case ARGUMENT_NUMBER_50:
                    atn::swprintf(text, skill->mText, sp->mValue / 50 + 1);
                    break;
                case ARGUMENT_NUMBER_2:
                    atn::swprintf(text, skill->mText, sp->mValue / 2 + 1);
                    break;
                case ARGUMENT_TENTH:
                    atn::swprintf(text, skill->mText, sp->mValue / 10.0f);
                    break;
                case ARGUMENT_PERCENT:
                    atn::swprintf(text, skill->mText, 1.0f + sp->mValue / 100.0f);
                    break;
            }
            if (skill->mShowsRate != 0) {
                if (atn::GetLangType() == 2 || atn::GetLangType() == 3) {
                    atn::swprintf(text, L"%s(%d %%)", text, sp->mRate);
                } else {
                    atn::swprintf(text, L"%s(%d%%)", text, sp->mRate);
                }
            }
            return 1;
        }
        return GetCombinedText(text, sp);
    }
    return 0;
}
