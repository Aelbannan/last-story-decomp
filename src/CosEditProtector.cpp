#include "CosEditProtector.h"

#include <stdio.h>

#include "CharaTask.h"
#include "CostumeEditChara.h"
#include "GameTask.h"
#include "GameTextList.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/D3Anime.h"
#include "atn/D3AnimeInstance.h"
#include "atn/MatrixUtil.h"
#include "atn/Pad.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "db/CharaParam.h"
#include "db/EquipParam.h"
#include "db/Item.h"

// Name of a color or an effect, sizeof 0x54 (0x8020BCEC). The type name is descriptive.
struct ColorName {
    unsigned char mUnk00[0x14];  // +0x00, unknown
    wchar_t mName[0x20];         // +0x14
};

extern "C" {
// Tables of the 64 colors and the 32 effects: name, id by index and index by id.
const ColorName* fn_8020BCEC(int no);
const ColorName* fn_8020BD14(int no);
const char* fn_8020BD78(int no);  // letters in the file name of an effect
int fn_8020BDE0(int index);
int fn_8020BE10(int index);
int fn_8020BE40(int no);
int fn_8020BF20(int no);
int fn_80117214(int index);  // index in Inventory::UnkD380 for a place of the palette

// Start an animation. The arguments are visible, first frame, loop and speed.
void fn_805113EC(atn::D3Anime* anime, int visible, float timer, int loop, float step);
void fn_805114D8(atn::D3AnimeInstance* anime, int visible, float timer, int loop, float step);
void fn_805115D4(atn::D2A_Task* task, int visible, float timer, int loop, float step);
void fn_80511AE0(atn::D2A_Task* task, CharaStatus* status, int playerType, int arg3);  // values of a character
}

enum { BOARD_NUM = 11, BOARD_MOTION_NUM = 13 };

static const NewCampPartsBase::PartName sBoardNames[BOARD_NUM] = {
    {"protector_in_board12_0001", "equip_logo.d2a", false},
    {"protector_in_board10_0002", "", false},
    {"protector_in_board13_0001", "", false},
    {"protector_in_board10_0003", "", false},
    {"protector_in_board16_0001", "", false},
    {"protector_in_board18_0001", "", false},
    {"protector_in_board05_0001", "", false},
    {"protector_in_board14_0001", "equip_logo2.d2a", false},
    {"protector_in_board15_0001", "", false},
    {"protector_in_board17_0001", "", false},
    {"protector_in_board18_0002", "", false},
};

static const char* const sLocatorSetName = "protector_in_board";

// The last two belong to the boards that appear and disappear.
static const NewCampPartsBase::MotionName sMotionNames[BOARD_MOTION_NUM] = {
    {"protector_in_board12", ""},
    {"protector_in_board10", ""},
    {"protector_in_board13", ""},
    {"protector_in_board10", ""},
    {"protector_in_board16", ""},
    {"protector_in_board18", ""},
    {"protector_in_board05", "protector_in_board05_0001.motion"},
    {"protector_in_board14", ""},
    {"protector_in_board15", ""},
    {"protector_in_board17", ""},
    {"protector_in_board18", ""},
    {"protector_in_board10", "protector_in_board10_0011.motion"},
    {"protector_in_board13", "protector_in_board13_0001.motion"},
};

static const char* const sSelectTextNames[5] = {
    "lw_list_text_message_0001", "lw_list_text_message_0002", "lw_list_text_message_0003",
    "lw_list_text_message_0004", "lw_list_text_message_0005",
};

static const char* const sColorTextNames[13] = {
    "lw_list_text_body",     "lw_list_text_bodysub",   "lw_list_text_armor",          "lw_list_text_accessories",
    "lw_list_text_pants",    "lw_list_text_boots",     "lw_list_text_legarmor",       "lw_list_text_legaccessories",
    "lw_list_text_effect",   "lw_list_text_toumei",    "lw_list_text_patuhazusi",     "lw_list_text_load",
    "lw_list_text_save",
};

// How a board is played, sizeof 0x14. The type name is descriptive.
struct BoardParam {
    float mUnk00;  // +0x00, first frame of its layout
    float mUnk04;  // +0x04
    float mUnk08;  // +0x08
    int mUnk0C;    // +0x0C, its motion runs while the page is open
    int mUnk10;    // +0x10, it moves with mUnk1B84
};

static const BoardParam sBoardParams[BOARD_MOTION_NUM] = {
    {0.0f, 0.0f, 0.0f, 1, 1}, {4.0f, 4.0f, 4.0f, 1, 1}, {1.0f, 0.0f, 0.0f, 0, 1}, {0.0f, 0.0f, 0.0f, 1, 1},
    {0.0f, 0.0f, 0.0f, 1, 1}, {0.0f, 0.0f, 0.0f, 1, 1}, {0.0f, 0.0f, 0.0f, 1, 0}, {0.0f, 0.0f, 0.0f, 1, 1},
    {4.0f, 4.0f, 4.0f, 1, 1}, {1.0f, 0.0f, 0.0f, 0, 1}, {0.0f, 0.0f, 0.0f, 1, 1}, {0.0f, 0.0f, 0.0f, 0, 0},
    {0.0f, 0.0f, 0.0f, 0, 0},
};

// Where the boards are while colors are chosen.
static const atn::Vector3 sColorPosition(0.0f, -600.0f, 0.0f);

CosEditProtector* CosEditProtector::SetTask(NewCampTask* parent) {
    if (parent != 0) {
        return new (MEMORY_TAG_1, "", "", 0) CosEditProtector(parent);
    }
    return 0;
}

CosEditProtector::CosEditProtector(NewCampTask* parent)
    : CosEditBase(parent),
      mUnkB7C(0),
      mUnkB80(0),
      mUnkB88(0),
      mUnk1B84(0.0f, 0.0f, 0.0f),
      mUnk1B90(0),
      mUnk1B94(0),
      mUnk1B98(0),
      mUnk1B9C(0),
      mUnk1BA0(0),
      mUnk1BA4(0),
      mUnk1BA8(0),
      mUnk1BAC(0),
      mUnk1BB0(0),
      mUnk1BB4(0),
      mUnk1BB8(0),
      mUnk1BBC(0),
      mUnk1BC0(0),
      mUnk1BC8(-1),
      mUnk1BCC(0) {
    mUnk64 = atn::Vector3(-10.0f, 0.0f, 20.0f);
    mUnk98 = "equip_board";
    mUnk4C = BOARD_NUM;
    if (mUnk4C > 0) {
        mUnk50.reset(new (MEMORY_TAG_1, "", "", 0) LayoutPart[BOARD_NUM]);
        mUnk54.reset(new (MEMORY_TAG_1, "", "", 0) Unk54[BOARD_MOTION_NUM]);
        fn_8050FB3C(BOARD_NUM, mUnk50.get(), sBoardNames, 1, 0);
        fn_8050FC08(BOARD_MOTION_NUM, mUnk54.get(), sMotionNames);
    }

    mUnkACC = atn::D3Anime::SetTask(this, "data/d2anime/equip_select.d2a", 1);
    mUnkACC->SetTaskPause(1);
    mUnkAD0 = atn::D3Anime::SetTask(this, "data/d2anime/protector_list_parts.d2a", 1);
    mUnkAD0->SetTaskPause(1);
    mUnkAD4 = atn::D3Anime::SetTask(this, "data/d2anime/protector_list_base.d2a", 1);
    mUnkAD4->SetTaskPause(1);
    mUnkAD8 = atn::D3Anime::SetTask(this, "data/d2anime/equip_color_select.d2a", 1);
    mUnkAD8->SetTaskPause(1);
    mUnkADC = atn::D3Anime::SetTask(this, "data/d2anime/equip_color_palette.d2a", 1);
    mUnkADC->SetTaskPause(1);
    mUnkAE0 = atn::D3Anime::SetTask(this, "data/d2anime/equip_effect_palette.d2a", 1);
    mUnkAE0->SetTaskPause(1);
    mUnkB0C = atn::D3Anime::SetTask(this, "data/d2anime/equip_status.d2a", 1);
    mUnkB0C->SetTaskPause(1);
    mUnkB10 = atn::D3Anime::SetTask(this, "data/d2anime/camp_status.d2a", 1);
    mUnkB10->SetTaskPause(1);
    mUnkB84 = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_sort.d2a", 0);
    mUnkB84->SetTaskPause(1);
    mUnkB18 = atn::D3Anime::SetTask(this, "/data/d2anime/camp_sort.d2a", 1);
    mUnkB18->SetTaskPause(1);
    mUnkB1C = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_chara_select.d2a", 0);
    mUnkB1C->SetTaskPause(1);
    mUnkB20 = atn::D2A_Task::SetTask(this, "/data/d2anime/camp_chara_select2.d2a", 0);
    mUnkB20->SetTaskPause(1);
    mUnkB90 = atn::D3Anime::SetTask(this, "data/d2anime/equip_color_icon_cursor.d2a", 1);
    mUnkB90->SetTaskPause(1);
    for (int i = 0; i < 9; i++) {
        mUnkB94[i] = atn::D3AnimeInstance::SetTask(this, "data/d2anime/equip_color_icon.d2a", 1);
        mUnkB94[i]->SetTaskPause(1);
    }
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 8; j++) {
            mUnkBB8[i][j] = atn::D3AnimeInstance::SetTask(this, "data/d2anime/equip_color_icon.d2a", 1);
            mUnkBB8[i][j]->SetTaskPause(1);
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            int no = i + j * 8;
            if (no < 64) {
                mUnkCF8[i][j].mUnk00 = atn::D3AnimeInstance::SetTask(this, "data/d2anime/equip_color_icon.d2a", 1);
                mUnkCF8[i][j].mUnk00->SetTaskPause(1);
                mUnkCF8[i][j].mUnk04 =
                    atn::D3AnimeInstance::SetTask(this, "data/d2anime/equip_color_icon_none.d2a", 1);
                mUnkCF8[i][j].mUnk04->SetTaskPause(1);
                mUnkCF8[i][j].mUnk08 = fn_8020BDE0(no);
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            int no = i + j * 8;
            if (no == 31) {
                mUnk10F8[i][j].mUnk00 =
                    atn::D3AnimeInstance::SetTask(this, "data/d2anime/equip_color_icon_def.d2a", 1);
                mUnk10F8[i][j].mUnk00->SetTaskPause(1);
                mUnk10F8[i][j].mUnk04 =
                    atn::D3AnimeInstance::SetTask(this, "data/d2anime/equip_color_icon_none.d2a", 1);
                mUnk10F8[i][j].mUnk04->SetTaskPause(1);
                mUnk10F8[i][j].mUnk08 = 31;
                mUnk12F8[no] = atn::D3AnimeInstance::SetTask(this, "data/d2anime/equip_color_icon_def.d2a", 1);
                mUnk12F8[no]->SetTaskPause(1);
            } else if (no < 32) {
                char name[0x100];
                sprintf(name, "data/d2anime/equip_color_%s.d2a", fn_8020BD78(no));
                mUnk10F8[i][j].mUnk00 = atn::D3AnimeInstance::SetTask(this, name, 1);
                mUnk10F8[i][j].mUnk00->SetTaskPause(1);
                mUnk10F8[i][j].mUnk04 =
                    atn::D3AnimeInstance::SetTask(this, "data/d2anime/equip_color_icon_none.d2a", 1);
                mUnk10F8[i][j].mUnk04->SetTaskPause(1);
                mUnk10F8[i][j].mUnk08 = fn_8020BE10(no);
                mUnk12F8[no] = atn::D3AnimeInstance::SetTask(this, name, 1);
                mUnk12F8[no]->SetTaskPause(1);
            }
            mUnk1378 = atn::D3AnimeInstance::SetTask(this, "data/d2anime/equip_color_icon_none.d2a", 1);
            mUnk1378->SetTaskPause(1);
        }
    }
    for (int i = 0; i < 5; i++) {
        mUnkAE4[i] = atn::D3Anime::SetTask(this, "data/d2anime/weapon_status_up_loop.d2a", 1);
        mUnkAE4[i]->SetTaskPause(1);
        mUnkAF8[i] = atn::D3Anime::SetTask(this, "data/d2anime/weapon_status_down_loop.d2a", 1);
        mUnkAF8[i]->SetTaskPause(1);
    }
    mUnkB24 = atn::D3Anime::SetTask(this, "/data/d2anime/equip_best.d2a", 1);
    mUnkB24->SetTaskPause(1);
    mUnkB28 = 0.0f;
    mUnkB2C = atn::D2A_Task::SetTask(this, "/data/d2anime/equip_best.d2a", 0);
    mUnkB2C->SetTaskPause(1);
    mUnkB30 = atn::D2A_Task::SetTask(this, "/data/d2anime/equip_naked.d2a", 0);
    mUnkB30->SetTaskPause(1);
    mUnk7C = 0;
    mUnk46C = atn::Vector3(10.0f, 15.0f, -30.0f);
    mUnk5C.VFunc01("camera/ui/weapon_board_camera.xsca");
}

CosEditProtector::~CosEditProtector() {}

int CosEditProtector::VFunc17() {
    for (int i = 0; i < BOARD_MOTION_NUM; i++) {
        if (mUnk54[i].mUnk00.IsLoading()) {
            return 1;
        }
    }
    return 0;
}

int CosEditProtector::fn_801D0BAC() {
    if (mUnk484.size() != 0 || mUnkA88 > 0 || fn_801CE4CC()) {
        return 1;
    }
    return mUnk7C == 13;
}

void CosEditProtector::VFunc05(MapTask* map) {
    fn_8050FD3C(map, mUnk50.get(), sBoardNames, mUnk4C, sLocatorSetName);
    for (int i = 0; i < mUnk4C; i++) {
        LayoutPart* part = &mUnk50[i];
        if (part->mAnime != 0) {
            part->mAnime->SetTaskPause(0);
            fn_805113EC(part->mAnime, 1, sBoardParams[i].mUnk00, 0, 0.0f);
        }
    }

    mUnkACC->SetTaskPause(0);
    mUnkAD0->SetTaskPause(0);
    mUnkAD4->SetTaskPause(0);
    mUnkAD8->SetTaskPause(0);
    mUnkADC->SetTaskPause(0);
    mUnkAE0->SetTaskPause(0);
    mUnkB0C->SetTaskPause(0);
    mUnkB10->SetTaskPause(0);
    mUnkB84->SetTaskPause(0);
    mUnkB18->SetTaskPause(0);
    mUnkB1C->SetTaskPause(0);
    mUnkB20->SetTaskPause(0);
    for (int i = 0; i < 3; i++) {
        if (mUnk108[i].mUnk34 != 0) {
            mUnk108[i].mUnk34->SetTaskPause(0);
        }
        if (mUnk108[i].mUnk38 != 0) {
            mUnk108[i].mUnk38->SetTaskPause(0);
        }
        for (int j = 0; j < 13; j++) {
            mUnk108[i].mUnk00[j]->SetTaskPause(0);
        }
    }
    mUnkB90->SetTaskPause(0);
    for (int i = 0; i < 9; i++) {
        mUnkB94[i]->SetTaskPause(0);
    }
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 8; j++) {
            mUnkBB8[i][j]->SetTaskPause(0);
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (mUnkCF8[i][j].mUnk00 != 0) {
                mUnkCF8[i][j].mUnk00->SetTaskPause(0);
            }
            if (mUnkCF8[i][j].mUnk04 != 0) {
                mUnkCF8[i][j].mUnk04->SetTaskPause(0);
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            if (mUnk10F8[i][j].mUnk00 != 0) {
                mUnk10F8[i][j].mUnk00->SetTaskPause(0);
            }
            if (mUnk10F8[i][j].mUnk04 != 0) {
                mUnk10F8[i][j].mUnk04->SetTaskPause(0);
            }
        }
    }
    for (int i = 0; i < 32; i++) {
        if (mUnk12F8[i] != 0) {
            mUnk12F8[i]->SetTaskPause(0);
        }
    }
    if (mUnk1378 != 0) {
        mUnk1378->SetTaskPause(0);
    }
    for (int i = 0; i < 5; i++) {
        mUnkAE4[i]->SetTaskPause(0);
        mUnkAE4[i]->SetVisible(0);
        mUnkAF8[i]->SetTaskPause(0);
        mUnkAF8[i]->SetVisible(0);
    }

    fn_805113EC(mUnkACC, 1, 4.0f, 0, 0.0f);
    fn_805113EC(mUnkAD0, 1, 4.0f, 0, 0.0f);
    fn_805113EC(mUnkAD4, 1, 0.0f, 0, 0.0f);
    fn_805113EC(mUnkAD8, 1, 0.0f, 0, 0.0f);
    fn_805113EC(mUnkADC, 1, 0.0f, 0, 0.0f);
    fn_805113EC(mUnkAE0, 1, 0.0f, 0, 0.0f);
    fn_805113EC(mUnkB0C, 1, 0.0f, 0, 0.0f);
    fn_805113EC(mUnkB10, 1, 0.0f, 0, 0.0f);
    fn_805115D4(mUnkB84, 1, 0.0f, 0, 1.0f);
    fn_805113EC(mUnkB18, 1, 0.0f, 0, 1.0f);
    fn_805115D4(mUnkB1C, 1, 0.0f, 0, 1.0f);
    fn_805115D4(mUnkB20, 1, 0.0f, 0, 1.0f);
    for (int i = 0; i < 3; i++) {
        if (mUnk108[i].mUnk34 != 0) {
            fn_805113EC(mUnk108[i].mUnk34, 1, 0.0f, 0, 0.0f);
        }
        if (mUnk108[i].mUnk38 != 0) {
            fn_805114D8(mUnk108[i].mUnk38, 1, 100.0f, 0, 0.0f);
        }
        for (int j = 0; j < 13; j++) {
            fn_805114D8(mUnk108[i].mUnk00[j], 1, 0.0f, 0, 0.0f);
        }
    }
    fn_805113EC(mUnkB90, 1, 0.0f, 1, 1.0f);
    for (int i = 0; i < 9; i++) {
        fn_805114D8(mUnkB94[i], 1, 0.0f, 0, 0.0f);
    }
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 8; j++) {
            fn_805114D8(mUnkBB8[i][j], 1, 0.0f, 0, 0.0f);
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            fn_805114D8(mUnkCF8[i][j].mUnk00, 1, 0.0f, 0, 0.0f);
            fn_805114D8(mUnkCF8[i][j].mUnk04, 1, 0.0f, 0, 0.0f);
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            fn_805114D8(mUnk10F8[i][j].mUnk00, 1, 0.0f, 0, 0.0f);
            fn_805114D8(mUnk10F8[i][j].mUnk04, 1, 0.0f, 0, 0.0f);
        }
    }
    for (int i = 0; i < 32; i++) {
        fn_805114D8(mUnk12F8[i], 1, 0.0f, 0, 0.0f);
    }
    fn_805114D8(mUnk1378, 1, 0.0f, 0, 0.0f);
    fn_805113EC(mUnkB24, 1, 0.0f, 0, -1.0f);
    fn_805115D4(mUnkB2C, 1, 0.0f, 0, -1.0f);
    fn_805115D4(mUnkB30, 1, 0.0f, 0, -1.0f);

    mUnkE8 = &mUnk54[11];
    mUnkEC = &mUnk54[12];
    VFunc11(0);
    VFunc27(0, 0);
}

void CosEditProtector::VFunc07() {
    mUnk7C = 0;
    VFunc27(0, 0);
    mUnk1B90 = 0;
    mUnk1B94 = 0;
    mUnk1B98 = 0;
    mUnk1B9C = 0;
    mUnk1BA0 = 0;
    mUnk1BA4 = 0;
    mUnk1BA8 = 0;
    mUnk1BAC = 0;
    mUnk1BB4 = 0;
    mUnk1BB8 = 0;
    mUnk1BBC = 0;
    mUnk1BC0 = 0;
    mUnkB28 = 0.0f;
    mUnk1F8 = 0;
    mUnk1FC = 0;
    mUnk200 = 0;
    mUnk204 = 0;
    mUnkB7C = 0;
    mUnkB80 = 0;
    mUnk1BD0.clear();
    for (int i = 0; i < 7; i++) {
        switch (i) {
            case 1:
                if (GameTask::instance_->mSceneNo <= 109000 && GameTask::instance_->GetGlobalFlag(1892) < 1) {
                    continue;
                }
                break;
            case 5:
            case 6:
                if (GameTask::instance_->mSceneNo < 103000) {
                    continue;
                }
                break;
        }
        Unk1BD4 color;
        color.mUnk00 = i;
        color.mUnk04 = i;
        mUnk1BD0.push_back(color);
    }
    if (mUnkB2C != 0) {
        mUnkB2C->SetTimer(0.0f);
        mUnkB2C->SetTimerStep(-3.0f);
    }
    if (mUnkB88 != 0) {
        mUnkB88->DeleteTask();
        mUnkB88 = 0;
    }
    mUnkB88 = atn::D2A_TaskInstance::SetTask(this, "data/d2anime/equip_face.d2a");
    mUnkB88->SetTaskPause(1);
    mUnkB88->SetVisible(false);
    mUnk1C54.clear();
}

void CosEditProtector::VFunc08() {
    mUnk1B84 = lbl_807C7030;
    mUnkB28 = 0.0f;
    for (int i = 0; i < mUnk4C; i++) {
        mUnk54[i].mUnk50 = 0.0f;
    }
    fn_801CE518();
    if (mUnkB88 != 0) {
        mUnkB88->DeleteTask();
        mUnkB88 = 0;
    }
}

void CosEditProtector::VFunc10() {
    mUnk100 = 0;
    if (mUnk1E0 == 0) {
        mUnk104 = &mUnk48->mUnk1224[0];
    } else {
        mUnk104 = &mUnk48->mUnk1268[0];
    }
    fn_801CE518();
    mUnkE0 = 0.0f;
    mUnkE4 = 0.0f;
    fn_801CE148(mUnk104);
    if (mUnk1E0 == 0) {
        VFunc11(0);
    } else {
        VFunc11(4);
    }
    mUnkF8 = 0.0f;
}

void CosEditProtector::VFunc16() {
    float frameOn = 0.0f;
    for (int i = 0; i < mUnk4C; i++) {
        if (mUnk50[i].mUnk04 == 1) {
            if (mUnk50[i].mAnimeInstance != 0 && mUnk50[i].mAnimeInstance->GetModel() != 0) {
                mUnk50[i].mAnimeInstance->GetModel()->SetVariableFloat("frameOn", frameOn);
            }
        } else {
            if (mUnk50[i].mAnime != 0 && mUnk50[i].mAnime->GetModel() != 0) {
                mUnk50[i].mAnime->GetModel()->SetVariableFloat("frameOn", frameOn);
            }
        }
    }
    if (mUnkACC != 0 && mUnkACC->GetModel() != 0) {
        mUnkACC->GetModel()->SetVariableFloat("frameOn", frameOn);
    }
    if (mUnkAD0 != 0 && mUnkAD0->GetModel() != 0) {
        mUnkAD0->GetModel()->SetVariableFloat("frameOn", frameOn);
    }
    if (mUnkAD4 != 0 && mUnkAD4->GetModel() != 0) {
        mUnkAD4->GetModel()->SetVariableFloat("frameOn", frameOn);
    }
    if (mUnkAD8 != 0 && mUnkAD8->GetModel() != 0) {
        mUnkAD8->GetModel()->SetVariableFloat("frameOn", frameOn);
    }
    if (mUnkADC != 0 && mUnkADC->GetModel() != 0) {
        mUnkADC->GetModel()->SetVariableFloat("frameOn", frameOn);
    }
    if (mUnkAE0 != 0 && mUnkAE0->GetModel() != 0) {
        mUnkAE0->GetModel()->SetVariableFloat("frameOn", frameOn);
    }
    if (mUnkB0C != 0 && mUnkB0C->GetModel() != 0) {
        mUnkB0C->GetModel()->SetVariableFloat("frameOn", frameOn);
    }
    for (int i = 0; i < 3; i++) {
        if (mUnk108[i].mUnk34 != 0 && mUnk108[i].mUnk34->GetModel() != 0) {
            mUnk108[i].mUnk34->GetModel()->SetVariableFloat("frameOn", frameOn);
        }
    }
    if (mUnkB24 != 0 && mUnkB24->GetModel() != 0) {
        mUnkB24->GetModel()->SetVariableFloat("frameOn", frameOn);
    }
    if (mUnkB30 != 0) {
        mUnkB30->SetVariableFloat("frameOn", frameOn);
    }
}

// Does the character have its own values. Those of the others are in the Inventory.
static bool HasOwnStatus(const CharaTask* chara) {
    return chara != 0 && !chara->IsUnkF();
}

void CosEditProtector::VFunc23() {
    atn::Vector3 target = lbl_807C7030;
    if (fn_801D6A88()) {
        target = sColorPosition;
    }
    mUnk1B84 = atn::Lerp(mUnk1B84, target, 0.35f);
    mUnk478 = lbl_807C7030;
    if (fn_801D6A88()) {
        switch (mUnk1BA0) {
            case 0:
            case 1:
            case 2:
            case 3:
                mUnk478 = mCharaUpperOfs;
                break;
            case 4:
            case 5:
            case 6:
            case 7:
                mUnk478 = mCharaLowerOfs;
                break;
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                mUnk478 = mCharaZoomOfs;
                break;
        }
    }

    mUnkACC->SetVisible(0);
    mUnkAD0->SetVisible(0);
    mUnkAD4->SetVisible(0);
    mUnkAD8->SetVisible(0);
    mUnkADC->SetVisible(0);
    mUnkAE0->SetVisible(0);
    for (int i = 0; i < 3; i++) {
        mUnk108[i].mUnk3C = -1;
        mUnk108[i].mUnk40 = -1;
    }
    mUnkB8C = -1;

    for (int i = 0; i < mUnk4C; i++) {
        LayoutPart* part = &mUnk50[i];
        Unk54* motion = mUnk54.get() + i;
        float step = -1.0f;
        if (i == 1) {
            part->mAnime = 0;
            step = 0.5f;
            if (mUnk1F0 != 0) {
                switch (mUnk1EC) {
                    case 1:
                        part->mAnime = mUnkAD0;
                        mUnkAD0->SetVisible(1);
                        break;
                    case 2:
                    case 3:
                        mUnk108[0].mUnk3C = 1;
                        mUnk108[0].mUnk40 = 11;
                        break;
                    default:
                        part->mAnime = mUnkACC;
                        mUnkACC->SetVisible(1);
                        break;
                }
                motion = mUnkE8;
            } else {
                switch (mUnk1E8) {
                    case 1:
                        part->mAnime = mUnkAD0;
                        mUnkAD0->SetVisible(1);
                        break;
                    case 2:
                    case 3:
                        mUnk108[0].mUnk3C = 1;
                        mUnk108[0].mUnk40 = 1;
                        break;
                    default:
                        part->mAnime = mUnkACC;
                        mUnkACC->SetVisible(1);
                        break;
                }
            }
        } else if (i == 2) {
            part->mAnime = 0;
            step = 0.5f;
            if (mUnk1F0 != 0) {
                switch (mUnk1E8) {
                    case 1:
                        part->mAnime = mUnkAD0;
                        mUnkAD0->SetVisible(1);
                        break;
                    case 2:
                    case 3:
                        mUnk108[0].mUnk3C = 2;
                        mUnk108[0].mUnk40 = 12;
                        break;
                    default:
                        part->mAnime = mUnkACC;
                        mUnkACC->SetVisible(1);
                        break;
                }
                motion = mUnkEC;
            }
        } else if (i == 8) {
            part->mAnime = 0;
            step = 0.5f;
            if (mUnk1F0 != 0) {
                fn_801D463C(part, mUnk108, mUnk1EC, 8, 11);
                motion = mUnkE8;
            } else {
                fn_801D463C(part, mUnk108, mUnk1E8, 8, 1);
            }
        } else if (i == 9) {
            part->mAnime = 0;
            step = 0.5f;
            if (mUnk1F0 != 0) {
                fn_801D463C(part, mUnk108, mUnk1E8, 9, 12);
                motion = mUnkEC;
            }
        } else if (sBoardParams[i].mUnk0C != 0 && fn_8050FD24() && mUnk48->mUnk458 >= 25.0f) {
            step = 1.0f;
        }
        VFunc22(part, motion, 7, step);
        if (part->FindInstance() != 0 && sBoardParams[i].mUnk10 != 0) {
            atn::Vector3 position = part->FindInstance()->mMtx.GetTranslation();
            position += mUnk1B84;
            atn::Matrix3x4 matrix(part->FindInstance()->mMtx);
            matrix.SetTranslation(position);
            part->FindInstance()->fn_8009EE30(matrix);
        }
        VFunc20(part, "reference");
        VFunc19(part, "reference");
    }

    mUnkB2C->FreezeTask();
    mUnkB2C->GetVars().SetVariablePos("pos0002(1)", 180.0f, 0);
    mUnkB2C->GetVars().SetVariablePos("pos0002(1)", 340.0f, 1);
    if (mUnk7C == 11) {
        mUnkB2C->SetTimerStep(3.0f);
        mUnkB2C->MeltTask();
    } else {
        mUnkB2C->SetTimerStep(-3.0f);
        if (mUnkB2C->GetTimer() > 0.0f) {
            mUnkB2C->MeltTask();
        }
    }

    mUnkB30->FreezeTask();
    mUnkB30->GetVars().SetVariablePos("basePos", 180.0f, 0);
    mUnkB30->GetVars().SetVariablePos("basePos", 300.0f, 1);
    int hasUpper = Inventory::instance_->GetUnk80444A50Num(0) > 0 ? 1 : 0;
    int hasLower = Inventory::instance_->GetUnk80444A50Num(1) > 0 ? 1 : 0;
    mUnkB30->GetVars().SetVariableFloat("invUpper", hasUpper ? 1.0f : 0.0f);
    mUnkB30->GetVars().SetVariableFloat("invLower", hasLower ? 1.0f : 0.0f);
    if (mUnk7C == 14) {
        mUnkB30->SetTimerStep(3.0f);
        mUnkB30->MeltTask();
    } else {
        mUnkB30->SetTimerStep(-3.0f);
        if (mUnkB30->GetTimer() > 0.0f) {
            mUnkB30->MeltTask();
        }
    }

    fn_8051125C(&mUnk50[3], mUnkB0C, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
    fn_8051125C(&mUnk50[3], mUnkB10, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
    fn_8051125C(&mUnk50[10], mUnkB18, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
    fn_801D3DF4();

    if (mUnkADC != 0 && mUnkADC->GetModel() != 0) {
        UnkCF8* icon = fn_801D8040();
        if (icon != 0) {
            const ColorName* color = fn_8020BCEC(icon->mUnk08);
            int id = Inventory::instance_->fn_80444828(icon->mUnk08);
            const db::Item* item = db::GetItem(id);
            if (color != 0 && item != 0 && Inventory::instance_->GetItemNum(id) > 0) {
                mUnkADC->GetModel()->SetVariableString("colorName", color->mName);
                mUnkADC->GetModel()->SetVariableString("colorNameSub", color->mName);
                mUnkADC->GetModel()->SetVariableString("itemName00", item->mName);
                mUnkADC->GetModel()->SetVariableString("itemName01", L"");
            } else {
                mUnkADC->GetModel()->SetVariableString("colorName", L"???");
                mUnkADC->GetModel()->SetVariableString("colorNameSub", L"???");
                mUnkADC->GetModel()->SetVariableString("itemName00", L"");
                mUnkADC->GetModel()->SetVariableString("itemName01", L"");
            }
        }
    }
    if (mUnkAE0 != 0 && mUnkAE0->GetModel() != 0) {
        UnkCF8* icon = fn_801D8060();
        if (icon != 0) {
            const ColorName* color = fn_8020BD14(icon->mUnk08);
            int id = Inventory::instance_->fn_8044493C(icon->mUnk08);
            const db::Item* item = db::GetItem(id);
            if (icon->mUnk08 == 31) {
                mUnkAE0->GetModel()->SetVariableString("colorName", fn_80116FC0(0, 10048));
                mUnkAE0->GetModel()->SetVariableString("colorNameSub", fn_80116FC0(0, 10048));
                mUnkAE0->GetModel()->SetVariableString("itemName00", L"");
                mUnkAE0->GetModel()->SetVariableString("itemName01", L"");
            } else if (color != 0 && item != 0 && Inventory::instance_->GetItemNum(id) > 0) {
                mUnkAE0->GetModel()->SetVariableString("colorName", color->mName);
                mUnkAE0->GetModel()->SetVariableString("colorNameSub", color->mName);
                mUnkAE0->GetModel()->SetVariableString("itemName00", L"");
                mUnkAE0->GetModel()->SetVariableString("itemName01", L"");
            } else {
                mUnkAE0->GetModel()->SetVariableString("colorName", L"???");
                mUnkAE0->GetModel()->SetVariableString("colorNameSub", L"???");
                mUnkAE0->GetModel()->SetVariableString("itemName00", L"");
                mUnkAE0->GetModel()->SetVariableString("itemName01", L"");
            }
        }
    }

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            UnkCF8* icon = &mUnkCF8[i][j];
            if (icon->mUnk00 != 0) {
                if (mUnkB8C >= 0 && (mUnk7C == 5 || mUnk7C == 8)) {
                    if (icon->mUnk0C != 0) {
                        icon->mUnk00->SetVisible(1);
                        icon->mUnk04->SetVisible(0);
                        fn_805112AC(&mUnk50[mUnkB8C], icon->mUnk00, atn::Vector3(0.0f, 0.0f, 0.0f),
                                    atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
                    } else {
                        icon->mUnk00->SetVisible(0);
                        icon->mUnk04->SetVisible(1);
                        fn_805112AC(&mUnk50[mUnkB8C], icon->mUnk04, atn::Vector3(0.0f, 0.0f, 0.0f),
                                    atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
                    }
                } else {
                    icon->mUnk00->SetVisible(0);
                    icon->mUnk04->SetVisible(0);
                }
            }
        }
    }
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            UnkCF8* icon = &mUnk10F8[i][j];
            if (icon->mUnk00 != 0) {
                if (mUnkB8C >= 0 && (mUnk7C == 5 || mUnk7C == 9)) {
                    if (icon->mUnk0C != 0) {
                        icon->mUnk00->SetVisible(1);
                        icon->mUnk04->SetVisible(1);
                        fn_805112AC(&mUnk50[mUnkB8C], icon->mUnk00, atn::Vector3(0.0f, 0.0f, 0.0f),
                                    atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
                        fn_805112AC(&mUnk50[mUnkB8C], icon->mUnk04, atn::Vector3(0.0f, 0.0f, 0.0f),
                                    atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
                    } else {
                        icon->mUnk00->SetVisible(0);
                        icon->mUnk04->SetVisible(1);
                        fn_805112AC(&mUnk50[mUnkB8C], icon->mUnk04, atn::Vector3(0.0f, 0.0f, 0.0f),
                                    atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
                    }
                } else {
                    icon->mUnk00->SetVisible(0);
                    icon->mUnk04->SetVisible(0);
                }
            }
        }
    }

    int playerType = fn_801CF334() != 0 ? fn_801CF334()->mUnk4C : -1;
    CharaTask* chara = fn_801CF334() != 0 ? fn_801CF334()->mUnk48 : 0;
    if (chara == 0 && playerType < 0) {
        chara = PlayerManager::instance_->GetHead();
        playerType = db::GetPlayerTypeFromCharaId(chara->mCharaId);
    }
    if (playerType >= 0) {
        CharaStatus* status = HasOwnStatus(chara) ? &chara->mStatus : &Inventory::instance_->mStatus[playerType];
        atn::D2A_Task* statusTask = mUnkB0C != 0 ? mUnkB0C->GetModel() : 0;
        if (statusTask != 0) {
            atn::D2ARect rect;
            rect = statusTask->GetRect("null_status");
            mUnkB10->GetModel()->fn_801F4728("basePos", rect);
        }
        if (mUnk484.size() == 0 && mUnkA88 <= 0 && !fn_801CE4CC()) {
            fn_80511AE0(mUnkB10->GetModel(), status, playerType, HasOwnStatus(chara) ? 0 : 1);
            fn_801E714C(playerType, mUnkACC->GetModel());
            const CharaIdTable* name = fn_802091E8(playerType);
            if (name != 0 && mUnkB0C != 0 && mUnkB0C->GetModel() != 0) {
                mUnkB0C->GetModel()->SetVariableString("nowName", name->mShortName);
                mUnkB0C->GetModel()->SetVariableString("nowNameSub", name->mShortName);
            }
            mUnk50[3].mAnime = mUnkB10;
            fn_801E75F8(playerType, status, 0, &mUnk50[3]);
            mUnk50[3].mAnime = 0;
        }

        atn::D3Anime* palette = 0;
        switch (mUnk7C) {
            case 5:
                palette = mUnkADC;
                break;
            case 4:
            case 14:
                palette = mUnkAD8;
                break;
        }
        for (int i = 0; i < 9; i++) {
            mUnkB94[i]->SetVisible(0);
        }
        for (int i = 0; i < 32; i++) {
            mUnk12F8[i]->SetVisible(0);
        }
        mUnk1378->SetVisible(0);
        if (palette != 0) {
            for (int i = 0; i < 9; i++) {
                mUnkB94[i]->SetVisible(1);
                fn_805112AC(&mUnk50[mUnkB8C], mUnkB94[i], atn::Vector3(0.0f, 0.0f, 0.0f),
                            atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
                if (mUnkAD8 != 0 && mUnkAD8->GetModel() != 0) {
                    atn::D2A_Task* task = mUnkAD8->GetModel();
                    char name[0x40];
                    sprintf(name, "palette%02d", i);
                    atn::D2ARect rect = task->GetRect(name);
                    mUnkB94[i]->GetModel()->SetVariableRect("base_pos", rect);
                }
            }
            fn_801D7560(playerType, status, &mUnk50[mUnkB8C], palette);
        }
    }

    if (mUnkAD8 != 0 && mUnkAD8->GetModel() != 0) {
        if (Inventory::instance_->GetUnk80444A50Num(0) > 0 || Inventory::instance_->GetUnk80444A50Num(1) > 0) {
            mUnkAD8->GetModel()->SetVariableColor("selectInvCol", 255.0f, 0);
        } else {
            mUnkAD8->GetModel()->SetVariableColor("selectInvCol", 64.0f, 0);
        }
    }

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 8; j++) {
            mUnkBB8[i][j]->SetVisible(0);
        }
    }
    mUnkB18->SetVisible(mUnk7C == 6);
    if (mUnkB8C >= 0 && (mUnk7C == 6 || mUnk7C == 7)) {
        fn_8051125C(&mUnk50[mUnkB8C], mUnkB18, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f),
                    "reference");
        char name[0x20];
        sprintf(name, "sort_null");
        atn::D2ARect rect = mUnk108[1].mUnk34->GetModel()->GetRect(name);
        mUnkB18->GetModel()->fn_801F4728("basePos", rect);
        mUnkB18->GetModel()->SetVariableFloat("titleType", 4.0f);
        mUnkB18->GetModel()->SetVariableString("string0001(1)(1)", lbl_8087F1E4->GetText(418));
        mUnkB18->GetModel()->SetVariableString("sortMainName", lbl_8087F1E4->GetText(419));
        mUnkB18->GetModel()->SetVariableString("sortSubName", lbl_8087F1E4->GetText(420));
        if (mUnk1BB0 == 0) {
            mUnkB18->GetModel()->SetVariableFloat("sortID", 1.0f);
            mUnkB18->GetModel()->SetVariableFloat("sortSub", 0.0f);
            for (int i = 0; i < 10; i++) {
                fn_801D77A0(&Inventory::instance_->mUnkD540[i], mUnkBB8[i], &mUnk50[mUnkB8C], mUnk108[1].mUnk00[i],
                            -1);
            }
        } else {
            mUnkB18->GetModel()->SetVariableFloat("sortID", 0.0f);
            mUnkB18->GetModel()->SetVariableFloat("sortSub", 1.0f);
            for (unsigned int i = 0; i < mUnk1BD0.size(); i++) {
                fn_801D77A0(&Inventory::instance_->mUnkD940[mUnk1BD0[i].mUnk00], mUnkBB8[i], &mUnk50[mUnkB8C],
                            mUnk108[1].mUnk00[i], mUnk1BD0[i].mUnk04);
            }
        }
    }

    if (mUnk1F0 != 0 && mUnk54[11].IsFinished()) {
        mUnk1F0 = 0;
    }

    mUnkB1C->FreezeTask();
    mUnkB20->FreezeTask();
    int charaNum;
    if (mUnk1E0 == 0) {
        charaNum = mUnk48->mUnk1224.size();
    } else {
        charaNum = mUnk48->mUnk1268.size();
    }
    if (mUnk48->mUnk11F0 == this && mUnk48->mUnk11F8 != 1 && charaNum > 1) {
        if (mUnk1E0 == 0) {
            mUnkB1C->MeltTask();
        } else {
            mUnkB20->MeltTask();
        }
        if (mUnkD4 != 0 && (mUnk7C == 0 || mUnk7C == 4)) {
            mUnkB1C->SetTimerStep(1.0f);
            mUnkB20->SetTimerStep(1.0f);
            if (mUnkF4 == 0) {
                atn::Vector3 position =
                    atn::RenderManager::instance_->GetScreenPosition(mUnkD4->mUnk47C + mUnkD4->mUnk4A0);
                position.x -= 4.0f;
                if (mUnk1E0 == 0) {
                    position.y = 220.0f;
                } else {
                    position.y = 250.0f;
                }
                mUnkB1C->GetVars().SetVariablePos("base_point", position.x, 0);
                mUnkB1C->GetVars().SetVariablePos("base_point", position.y, 1);
                mUnkB20->GetVars().SetVariablePos("base_point", position.x, 0);
                mUnkB20->GetVars().SetVariablePos("base_point", position.y, 1);
            }
        } else {
            mUnkB1C->SetTimerStep(-1.0f);
            mUnkB20->SetTimerStep(-1.0f);
        }
        mUnkB1C->GetVars().SetVariableFloat("arrowL", 0.0f);
        mUnkB1C->GetVars().SetVariableFloat("arrowR", 0.0f);
        mUnkB20->GetVars().SetVariableFloat("arrowL", 0.0f);
        mUnkB20->GetVars().SetVariableFloat("arrowR", 0.0f);
        if (mUnkF8 > 0.0f) {
            mUnkB1C->GetVars().SetVariableFloat("arrowR", mUnkF8);
            mUnkB20->GetVars().SetVariableFloat("arrowR", mUnkF8);
        } else if (mUnkF8 < 0.0f) {
            mUnkB1C->GetVars().SetVariableFloat("arrowL", -mUnkF8);
            mUnkB20->GetVars().SetVariableFloat("arrowL", -mUnkF8);
        }
    } else {
        mUnkB1C->SetTimer(0.0f);
        mUnkB1C->SetTimerStep(1.0f);
        mUnkB20->SetTimer(0.0f);
        mUnkB20->SetTimerStep(1.0f);
    }

    if (mUnkB84 != 0) {
        int type = fn_801CF334() != 0 ? fn_801CF334()->mUnk4C : -1;
        mUnkB84->FreezeTask();
        if (mUnk7C == 2 || mUnk7C == 3) {
            atn::D2ARect rect;
            rect.mField00 = 515.0f;
            rect.mField04 = 360.0f;
            rect.mField0C = 1.0f;
            rect.mField08 = 1.0f;
            mUnkB84->fn_801F4728("basePos", rect);
            if (mUnk7C == 3) {
                int num = mUnkB4C.size();
                if (num != 0 && mUnk80 < num) {
                    if (lbl_8087F580->fn_804A4264() >= -5.0f) {
                        mUnkB84->MeltTask();
                    }
                    switch (type) {
                        case 0:
                        case 2:
                        case 3:
                        case 6:
                            mUnkB84->GetVars().SetVariableString("sortMainName", fn_80116FC0(0, 401));
                            break;
                        case 1:
                        case 4:
                        case 5:
                            mUnkB84->GetVars().SetVariableString("sortMainName", fn_80116FC0(0, 403));
                            break;
                    }
                    mUnkB84->GetVars().SetVariableString("sortSubName", fn_80116FC0(0, 406));
                    if (mUnkB80 == 1) {
                        mUnkB84->GetVars().SetVariableFloat("sortID", 0.0f);
                        mUnkB84->GetVars().SetVariableFloat("sortSub", 1.0f);
                    } else if (mUnkB80 == 0) {
                        mUnkB84->GetVars().SetVariableFloat("sortID", 1.0f);
                        mUnkB84->GetVars().SetVariableFloat("sortSub", 0.0f);
                    }
                }
            } else if (mUnk7C == 2) {
                int num = mUnkB34[mUnk1E4].size();
                if (num != 0 && mUnk80 < num) {
                    if (lbl_8087F580->fn_804A4264() >= -5.0f) {
                        mUnkB84->MeltTask();
                    }
                    switch (type) {
                        case 0:
                        case 2:
                        case 3:
                        case 6:
                            mUnkB84->GetVars().SetVariableString("sortMainName", fn_80116FC0(0, 402));
                            break;
                        case 1:
                        case 4:
                        case 5:
                            mUnkB84->GetVars().SetVariableString("sortMainName", fn_80116FC0(0, 404));
                            break;
                    }
                    mUnkB84->GetVars().SetVariableString("sortSubName", fn_80116FC0(0, 406));
                    if (mUnkB7C == 1) {
                        mUnkB84->GetVars().SetVariableFloat("sortID", 0.0f);
                        mUnkB84->GetVars().SetVariableFloat("sortSub", 1.0f);
                    } else if (mUnkB7C == 0) {
                        mUnkB84->GetVars().SetVariableFloat("sortID", 1.0f);
                        mUnkB84->GetVars().SetVariableFloat("sortSub", 0.0f);
                    }
                }
            }
        }
    }

    if (fn_801D0BAC()) {
        lbl_8087F580->fn_804A65A0(lbl_8087F1E4->GetText(269));
    }
    if (fn_8050FD24() && mUnk48->mUnk458 >= 25.0f && fn_801CF334() != 0 && fn_801CF334()->mUnk48 != 0) {
        float offset = 60.0f * lbl_8087F580->fn_804A4280();
        lbl_8087F580->fn_804A5E40(16, atn::Vector3(0.0f, -offset, 0.0f), 0);
    }
}

void CosEditProtector::fn_801D3DF4() {
    mUnkB90->SetVisible(0);
    if (mUnk48->mUnk11F0 != this) {
        return;
    }
    char name[0x40];
    atn::D2ARect rect;
    int cursorType = 0;
    LayoutPart* part = 0;
    atn::D3Anime* anime = 0;
    switch (mUnk7C) {
        case 0:
            sprintf(name, "select_cursor%d", mUnk1B98 + 1);
            rect = mUnkACC->GetModel()->GetRect(name);
            fn_805118B8(mUnkACC->GetModel(), sSelectTextNames[mUnk1B98], &mUnk50[1], &rect, 0);
            break;
        case 2:
        case 3:
            if (mUnk80 >= 0 && mUnk84 > 0) {
                sprintf(name, "camp_cursor%d", mUnk80 - mUnk88 + 1);
                rect = mUnk108[0].mUnk34->GetModel()->GetRect(name);
                atn::D2A_TaskInstanceBase<32, 8>* bar = mUnk108[0].mUnk38->GetModel();
                if (bar != 0) {
                    bar->SetVariableFloat("s_hightMax", 210.0f);
                    fn_804A4930(bar, mUnk88, mUnk84, mUnk8C);
                }
                fn_805119CC(mUnk108[0].mUnk00[mUnk80 - mUnk88]->GetModel(), 0, &mUnk50[1], &rect, 0);
            } else {
                atn::D2A_TaskInstanceBase<32, 8>* bar = mUnk108[0].mUnk38->GetModel();
                if (bar != 0) {
                    bar->SetVariableFloat("s_hightMax", 210.0f);
                    fn_804A4930(bar, 0, 1, 1);
                }
            }
            break;
        case 10:
            if (mUnk80 >= 0 && mUnk84 > 0) {
                sprintf(name, "camp_cursor%d", mUnk80 - mUnk88 + 1);
                rect = mUnk108[2].mUnk34->GetModel()->GetRect(name);
                atn::D2A_TaskInstanceBase<32, 8>* bar = mUnk108[2].mUnk38->GetModel();
                if (bar != 0) {
                    bar->SetVariableFloat("s_hightMax", 270.0f);
                    fn_804A4930(bar, mUnk88, mUnk84, mUnk8C);
                }
                fn_805119CC(mUnk108[2].mUnk00[mUnk80 - mUnk88]->GetModel(), 0, &mUnk50[8], &rect, 0);
            } else {
                atn::D2A_TaskInstanceBase<32, 8>* bar = mUnk108[2].mUnk38->GetModel();
                if (bar != 0) {
                    bar->SetVariableFloat("s_hightMax", 210.0f);
                    fn_804A4930(bar, 0, 1, 1);
                }
            }
            break;
        case 4:
            sprintf(name, "select_cursor%d", mUnk1BA0 + 1);
            rect = mUnkAD8->GetModel()->GetRect(name);
            fn_805118B8(mUnkAD8->GetModel(), sColorTextNames[mUnk1BA0], &mUnk50[8], &rect, 0);
            break;
        case 6: {
            int index = mUnk1BB0 == 1 ? mUnk1BA8 : mUnk1BA4;
            sprintf(name, "select_cursor%d", index + 1);
            rect = mUnk108[1].mUnk34->GetModel()->GetRect(name);
            fn_805119CC(mUnk108[1].mUnk00[index]->GetModel(), 0, &mUnk50[8], &rect, 0);
            break;
        }
        case 7:
            sprintf(name, "select_cursor%d", mUnk1BAC + 1);
            rect = mUnk108[1].mUnk34->GetModel()->GetRect(name);
            fn_805119CC(mUnk108[1].mUnk00[mUnk1BAC]->GetModel(), 0, &mUnk50[8], &rect, 0);
            break;
        case 5:
            cursorType = 2;
            part = &mUnk50[8];
            anime = mUnkADC;
            sprintf(name, "palette%02d", mUnk1BB8);
            break;
        case 8:
            cursorType = 2;
            part = &mUnk50[8];
            anime = mUnkADC;
            sprintf(name, "slt_palette%d%d", mUnk1FC, mUnk1F8);
            break;
        case 9:
            cursorType = 2;
            part = &mUnk50[8];
            anime = mUnkAE0;
            sprintf(name, "slt_palette%d%d", mUnk204, mUnk200);
            break;
        case 11:
            sprintf(name, "list_cursor%d", mUnk1BBC + 1);
            rect = mUnkB2C->GetRect(name);
            lbl_8087F580->fn_804A53D4(0, 0, &rect, 0);
            break;
        case 14:
            sprintf(name, "list_cursor%d", mUnk1BC0 + 1);
            rect = mUnkB30->GetRect(name);
            lbl_8087F580->fn_804A53D4(0, 0, &rect, 0);
            break;
    }
    if (cursorType == 2 && part != 0 && anime != 0 && mUnkB8C >= 0) {
        mUnkB90->SetVisible(1);
        fn_8051125C(part, mUnkB90, atn::Vector3(0.0f, 0.0f, 0.0f), atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
        if (anime != 0 && anime->GetModel() != 0) {
            atn::D2ARect cursor = anime->GetModel()->GetRect(name);
            mUnkB90->GetModel()->fn_801F4728("base_pos", cursor);
        }
    }
}

void CosEditProtector::fn_801D463C(LayoutPart* part, Unk108* boards, int kind, int no, int motion) {
    switch (kind) {
        case 5:
            boards[1].mUnk40 = motion;
            boards[1].mUnk3C = no;
            mUnkB8C = no;
            break;
        case 6:
            boards[2].mUnk3C = no;
            boards[2].mUnk40 = motion;
            break;
        case 7:
            part->mAnime = mUnkADC;
            mUnkADC->SetVisible(1);
            mUnkB8C = no;
            break;
        case 8:
            part->mAnime = mUnkAE0;
            mUnkAE0->SetVisible(1);
            mUnkB8C = no;
            break;
        case 4:
            part->mAnime = mUnkAD8;
            mUnkAD8->SetVisible(1);
            mUnkB8C = no;
            break;
        default:
            part->mAnime = mUnkAD8;
            mUnkAD8->SetVisible(1);
            break;
    }
}

void CosEditProtector::VFunc09() {
    if (mUnk484.size() == 0 && mUnkA88 <= 0 && !fn_801CE4CC()) {
        atn::Pad* pad = atn::Pad::instance_;
        if (mUnk1F0 == 0 && mUnkF4 == 0 && mUnkFC == 0 && mUnkF0 == 0) {
            int move = 0;
            if (mUnk7C == 0 || mUnk7C == 4) {
                if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_2) || pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_23) ||
                    pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_10)) {
                    move = -1;
                } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_3) ||
                           pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_24) ||
                           pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_11)) {
                    move = 1;
                } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_6)) {
                    move = 1;
                }
            } else if (mUnk7C != 13) {
                if (pad->fn_800A58D0(atn::Pad::PORT_0)) {
                    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_10)) {
                        move = -1;
                    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_11)) {
                        move = 1;
                    }
                } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_6)) {
                    move = 1;
                }
            }
            if (move != 0) {
                NewCampTask::Member* chara = fn_801CDD9C(move);
                if (chara != 0 && chara->mPlayerType != mUnkD4->mUnk4C) {
                    fn_801CDE14(chara, move);
                    fn_80117228(10);
                }
            }
        }
        if (mUnkF4 == 0) {
            switch (mUnk7C) {
                case 0:
                    fn_801D80BC();
                    break;
                case 2:
                    fn_801D8560();
                    break;
                case 3:
                    fn_801D8CC4();
                    break;
                case 4:
                    fn_801D54C0();
                    break;
                case 5:
                    fn_801D59A8();
                    break;
                case 6:
                    fn_801D5AB0();
                    break;
                case 7:
                    fn_801D5F04();
                    break;
                case 10:
                    fn_801D6560();
                    break;
                case 8:
                    fn_801D6188();
                    break;
                case 9:
                    fn_801D6390();
                    break;
                case 11:
                    fn_801D924C();
                    break;
                case 12:
                    fn_801D9388();
                    break;
                case 13:
                    fn_801D94D0();
                    break;
                case 14:
                    fn_801D6754();
                    break;
            }    }
    }
}

void CosEditProtector::VFunc11(int value) {
    int previous = mUnk7C;
    mUnk7C = value;
    switch (value) {
        case 1:
            fn_801CE5B0(0, 0);
            mUnkFC = 1;
            mUnk48->fn_8052DEF0(0);
            fn_80117228(8);
            mUnk58 = -1.0f;
            break;
        case 0:
            fn_801CE5B0(0, 1);
            mUnkFC = 0;
            mUnk80 = mUnk1B98;
            mUnk84 = 5;
            mUnk88 = 0;
            mUnk8C = 5;
            break;
        case 2:
            fn_801CE5B0(2, 1);
            mUnkFC = 0;
            fn_801DD26C(fn_801CF334()->mUnk4C);
            fn_801E6EF0(fn_801CF334()->mUnk4C, mUnk1E4, mUnk80, mUnk88, 1);
            fn_801E6714();
            break;
        case 3:
            fn_801CE5B0(3, 1);
            mUnkFC = 0;
            fn_801E07A4(fn_801CF334()->mUnk4C, mUnk1E4);
            fn_801E6FC8(fn_801CF334()->mUnk4C, mUnk1E4, mUnk80, mUnk88, 1);
            fn_801E6B10();
            break;
        case 4:
            if (GameTask::instance_->GetGlobalFlag(232) == 0) {
                GameTask::instance_->SetGlobalFlag(232, 1, 0);
            }
            fn_801CE5B0(4, previous != 0 && previous != 1);
            mUnkFC = 0;
            mUnk80 = mUnk1BA0;
            mUnk84 = 13;
            mUnk88 = 0;
            mUnk8C = 13;
            break;
        case 5:
            fn_801CE5B0(7, 1);
            mUnkFC = 0;
            mUnk80 = mUnk1BB8;
            mUnk84 = 8;
            mUnk88 = 0;
            mUnk8C = 8;
            fn_801D70EC(mUnkADC);
            break;
        case 6:
        case 7:
            fn_801CE5B0(5, 1);
            mUnkFC = 0;
            mUnk1B90 = 0;
            mUnk1B94 = 0;
            mUnk88 = 0;
            if (mUnk7C == 6) {
                mUnk80 = mUnk1BB0 == 1 ? mUnk1BA8 : mUnk1BA4;
            } else {
                mUnk80 = mUnk1BAC;
            }
            mUnk1BB0 = 0;
            fn_801D6F84();
            break;
        case 10:
            if (GameTask::instance_ != 0) {
                GameTask::instance_->fn_803750E4(231);
            }
            fn_801CE5B0(6, 1);
            mUnkFC = 0;
            mUnk1BB4 = 0;
            mUnk88 = 0;
            fn_801D6AB0();
            fn_801D6C1C(mUnk1BB4);
            mUnk80 = mUnk1BB4;
            break;
        case 8: {
            fn_801CE5B0(7, 1);
            int playerType = fn_801CF334()->mUnk4C;
            Inventory::UnkD380* colors = &Inventory::instance_->mUnkD380[playerType];
            int index = fn_8020BE40(colors->mUnk00[fn_80117214(mUnk1BB8)]);
            mUnk1F8 = index % 8;
            mUnk1FC = index / 8;
            mUnkFC = 1;
            mUnk88 = 0;
            fn_801D70EC(mUnkADC);
            break;
        }
        case 9: {
            fn_801CE5B0(8, 1);
            mUnkFC = 1;
            mUnk88 = 0;
            CharaStatus* status;
            if (fn_801CF334()->mUnk48 != 0) {
                status = &fn_801CF334()->mUnk48->mStatus;
            } else {
                int playerType = fn_801CF334()->mUnk4C;
                status = &Inventory::instance_->mStatus[playerType];
            }
            int index = fn_8020BF20(status->mUnk231 - 1);
            mUnk200 = index % 8;
            mUnk204 = index / 8;
            fn_801D7354(mUnkAE0);
            break;
        }
        case 11:
            mUnk80 = mUnk1BBC;
            mUnk84 = 2;
            mUnk88 = 0;
            mUnkFC = 1;
            break;
        case 12:
        case 13:
            mUnk1BC8 = -1;
            mUnk1BCC = 0;
            break;
        case 14:
            mUnk1BC0 = 0;
            mUnk80 = 0;
            mUnk84 = 4;
            mUnk88 = 0;
            mUnkFC = 1;
            break;
    }
}

void CosEditProtector::fn_801D4E74(int playerType, atn::D2A_Task* task, int slot) {
    if (task == 0) {
        return;
    }
    atn::Vector4 uv;
    std::wstring text;
    if (slot == 0 || slot == 1) {
        const ArmsParam* weapon = fn_801CFA5C(playerType, slot);
        if (weapon != 0) {
            const db::Item* item = db::GetItem(fn_80206BE4(weapon));
            int cell = Inventory::instance_->fn_80444BE8(item);
            uv = Inventory::instance_->fn_80444C50(cell);
            if (item != 0) {
                text = item->mName;
            }
        } else {
            Inventory::instance_->fn_80444C48();
            uv = atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f);
            text = L"\x2015\x2015\x2015\x2015\x2015";
        }
    } else if (slot == 2 || slot == 3) {
        int armorSlot = slot - 2;
        const EquipParam* armor = fn_801CFAA8(playerType, armorSlot);
        if (armorSlot == 1 && db::IsArmorDress(fn_801CFAA8(playerType, 0))) {
            armor = fn_801CFAA8(playerType, 0);
        }
        int id = db::GetItemIdByArmor(armor);
        const db::Item* item = db::GetItem(id);
        int cell = Inventory::instance_->fn_80444B64(id);
        uv = Inventory::instance_->fn_80444C50(cell);
        if (item != 0) {
            text = item->mName;
        }
    } else if (slot < 0) {
        uv = atn::Vector4(0.0f, 0.0f, 0.0f, 0.0f);
        text = L"\x2015\x2015\x2015\x2015\x2015";
    } else {
        int id = db::GetItemIdByArmor(fn_801CFAA8(playerType, 2));
        const db::Item* item = db::GetItem(id);
        int cell = Inventory::instance_->fn_80444B64(id);
        uv = Inventory::instance_->fn_80444C50(cell);
        if (item != 0) {
            text = item->mName;
        }
    }
    task->GetVars().SetVariableString("item01", text.c_str());
    task->fn_801F48C8("iconUv01", uv);
}

void CosEditProtector::VFunc25() {
    switch (mUnk7C) {
        case 2:
            fn_801DD26C(fn_801CF334()->mUnk4C);
            fn_801E6EF0(fn_801CF334()->mUnk4C, mUnk1E4, mUnk80, mUnk88, 1);
            fn_801E6714();
            break;
        case 3:
            fn_801E07A4(fn_801CF334()->mUnk4C, mUnk1E4);
            fn_801E6FC8(fn_801CF334()->mUnk4C, mUnk1E4, mUnk80, mUnk88, 1);
            fn_801E6B10();
            break;
        case 5:
            fn_801D70EC(mUnkADC);
            break;
        case 6:
        case 7:
            fn_801D6F84();
            break;
        case 10:
            fn_801D6AB0();
            fn_801D6C1C(mUnk1BB4);
            mUnk1BB4 = mUnk80;
            break;
        case 8:
            fn_801D70EC(mUnkADC);
            break;
        case 9:
            fn_801D7354(mUnkAE0);
            break;
    }
}

void CosEditProtector::VFunc27(int arg1, int arg2) {
    mUnk1EC = mUnk1E8;
    mUnk1E8 = arg2;
}

int CosEditProtector::fn_801D5420(int playerType, int slot) {
    if (GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(917) && playerType == 0 && slot == 0 &&
        GameTask::instance_->GetGlobalFlag(918)) {
        return 0;
    }
    return 1;
}
