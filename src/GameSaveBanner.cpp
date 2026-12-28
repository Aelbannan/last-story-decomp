#include "GameSaveBanner.h"

#include <string.h>
#include <wchar.h>

#include "GameSaveBackground.h"
#include "GameSaveLoadCommon.h"
#include "MemoryTag.h"
#include "atn/Csv.h"
#include "atn/Font.h"
#include "atn/NandManager.h"

extern "C" {
void NANDInitBanner(NANDBanner* banner, u32 flags, const wchar_t* title, const wchar_t* subtitle);
}

// Values of the banner of the SDK, which its header does not have. The names are descriptive.
enum {
    BANNER_FLAG_NO_COPY = 1,
    BANNER_FLAG_BOUNCE = 0x10,  // the icon goes back and forth
    ICON_SPEED_END = 0,
    ICON_SPEED_FAST = 1,
    ICON_SPEED_NORMAL = 2,
    ICON_SPEED_SLOW = 3,
    ICON_SPEED_MASK = 3,
    ICON_SIZE = 0x1200
};

// Two bits for each icon. The name is descriptive.
#define SET_ICON_SPEED(banner, icon, speed) \
    ((banner)->iconSpeed = ((banner)->iconSpeed & ~(ICON_SPEED_MASK << ((icon) * 2))) | ((speed) << ((icon) * 2)))

GameSaveBanner* lbl_8087F470;

// The list of the pictures and texts of the banner. The name is descriptive.
static const char* const sBannerListName = "/savebanner/savebanner_xx.u16";

inline GameSaveBanner::GameSaveBanner(atn::Task* parent, GameSaveBackground* background)
    : atn::Task(parent), mUnk48(background), mUnk4C(0), mUnkC0(0) {
    mUnk148 = 0;
    mUnk50.VFunc01(sBannerListName);
}

GameSaveBanner* GameSaveBanner::SetTask(atn::Task* parent, GameSaveBackground* background) {
    if (lbl_8087F470 == 0) {
        lbl_8087F470 = new (MEMORY_TAG_1, "", "", 0) GameSaveBanner(parent, background);
    }
    return lbl_8087F470;
}

GameSaveBanner::~GameSaveBanner() { lbl_8087F470 = 0; }

bool GameSaveBanner::Query() {
    switch (mUnk4C) {
    case 0: {
        if (mUnk50.IsLoading()) {
            return false;
        }
        fn_803B9324();
        char name[0x100];
        int error;
        GameSaveLoadCommon::GetSaveBannerFilename(name);
        atn::NandManager::instance_->LoadRequest(name, (char*)&mUnkF200, GetSize(), 0, error);
        mUnk4C = 1;
    }
    case 1: {
        int error;
        if (!atn::NandManager::instance_->IsProcessing(error)) {
            if (error == 0) {
                mUnk148 = 1;
            }
            mUnk4C = 2;
        } else {
            return false;
        }
    }
    case 2:
        if (mUnk58.IsLoading()) {
            return false;
        }
        for (int i = 0; i < mUnkC0; i++) {
            if (mUnk60[i].IsLoading()) {
                return false;
            }
        }
        mUnk4C = 3;
        break;
    }
    return true;
}

void GameSaveBanner::fn_803B9324() {
    atn::CsvTabU csv((const wchar_t*)mUnk50.GetBuffer(), mUnk50.GetSize() / sizeof(wchar_t));
    do {
        const wchar_t* cell = csv.GetNextCell();
        if (cell[0] == L';' || cell[0] == 0) {
            continue;
        }
        char name[0x100];
        if (wcscmp(cell, L"Title") == 0) {
            mUnkC4 = csv.GetNextCell();
        } else if (wcscmp(cell, L"Comment") == 0) {
            mUnk104 = csv.GetNextCell();
        } else if (wcscmp(cell, L"Banner") == 0) {
            atn::Font::GetInstance()->ConvertSjis(name, csv.GetNextCell(), sizeof(name));
            mUnk58.VFunc01(name);
        } else if (wcscmp(cell, L"Icon") == 0) {
            atn::Font::GetInstance()->ConvertSjis(name, csv.GetNextCell(), sizeof(name));
            mUnk60[mUnkC0].VFunc01(name);
            cell = csv.GetNextCell();
            if (wcscmp(cell, L"FAST") == 0) {
                mUnkA0[mUnkC0] = ICON_SPEED_FAST;
            } else if (wcscmp(cell, L"SLOW") == 0) {
                mUnkA0[mUnkC0] = ICON_SPEED_SLOW;
            } else {
                mUnkA0[mUnkC0] = ICON_SPEED_NORMAL;
            }
            mUnkC0++;
        } else if (wcscmp(cell, L"Animation") == 0) {
            if (wcscmp(csv.GetNextCell(), L"BOUNCE") == 0) {
                mUnk144 = BANNER_FLAG_BOUNCE;
            } else {
                mUnk144 = 0;
            }
        }
    } while (csv.NextLine());
}

inline void GameSaveBanner::SetIcon(unsigned int index) {
    memcpy((u8*)mUnk160.iconTexture + index * ICON_SIZE, mUnk60[index].GetBuffer(), ICON_SIZE);
    SET_ICON_SPEED(&mUnk160, index, mUnkA0[index]);
}

inline void GameSaveBanner::MakeBanner() {
    memset(&mUnk160, 0, sizeof(mUnk160));
    NANDInitBanner(&mUnk160, 0, mUnkC4.c_str(), mUnk104.c_str());
    memcpy(mUnk160.bannerTexture, mUnk58.GetBuffer(), sizeof(mUnk160.bannerTexture));
    for (int i = 0; i < mUnkC0; i++) {
        SetIcon(i);
    }
    if (mUnkC0 < NAND_BANNER_ICON_MAX_FRAME) {
        SET_ICON_SPEED(&mUnk160, mUnkC0, ICON_SPEED_END);
    }
    mUnk160.flags = mUnk160.flags | mUnk144 | BANNER_FLAG_NO_COPY;
}

void GameSaveBanner::fn_803B9638() {
    if (mUnk4C < 3) {
        return;
    }
    MakeBanner();

    bool isChanged = true;
    int size = GetSize();
    if (mUnk148 != 0 && memcmp(&mUnkF200, &mUnk160, size) == 0) {
        isChanged = false;
    }
    if (isChanged) {
        char name[0x40];
        GameSaveLoadCommon::GetSaveBannerFilename(name);
        mUnk48->Start(name, (const char*)&mUnk160, size, 0, 1);
    }
}

// Removed by the linker. Reconstructed from the text "banner.bin" at 0x8075009D, which stands behind the "" of SetTask;
// NandManager puts the home directory in front of such a name. The name and body are not proven.
int GameSaveBanner::SaveRequest(int& error) {
    MakeBanner();
    return atn::NandManager::instance_->SaveRequest("banner.bin", (const char*)&mUnk160, GetSize(), 0, error);
}

void GameSaveBanner::LoopExecute() {}

int GameSaveBanner::GetSize() const { return mUnkC0 * ICON_SIZE + offsetof(NANDBanner, iconTexture); }
