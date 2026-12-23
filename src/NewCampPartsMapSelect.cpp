#include "NewCampPartsMapSelect.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include <macros.h>

#include "GameTask.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "MenuCommonTask.h"
#include "NewCampTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "TacView.h"
#include "TownTask.h"
#include "atn/Csv.h"
#include "atn/D2A_Task.h"
#include "atn/D2A_TaskInstance.h"
#include "atn/D3Anime.h"
#include "atn/D3AnimeInstance.h"
#include "atn/DrawHelper.h"
#include "atn/EffectManager.h"
#include "atn/FadeCapture.h"
#include "atn/Font.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsFolder.h"
#include "atn/Pad.h"
#include "atn/RenderManager.h"
#include "atn/SE.h"
#include "atn/SoundManager.h"
#include "atn/StringUtil.h"
#include "db/MapTable.h"

// Line of a map table, sizeof 0x8 (0x80216544).
struct MapPoint {
    unsigned char mMapType;  // +0x00
    unsigned char mMapNo;    // +0x01
    unsigned char mSubNo;    // +0x02
    int mPoint;              // +0x04
};

extern "C" const wchar_t* fn_802168BC(int id);                              // name of a place
extern "C" const MapPoint* fn_80216544(int id, int sceneNo, int flag);      // where a place leads to
extern "C" const char* fn_80216700(int id, int sceneNo, int flag);          // state of a place
extern "C" int fn_80216954(int index);                                      // number of a place
extern "C" int fn_80216988();                                               // number of places
extern "C" void fn_804A5E40(MenuCommonTask* menu, int no, atn::Vector3 position, int arg3);
extern "C" void fn_804A62C8(MenuCommonTask* menu, int no, int arg2);        // opens a dialog
// Start an animation. The arguments are visible, first frame, loop and speed.
extern "C" void fn_805113EC(atn::D3Anime* anime, int visible, float timer, int loop, float step);
extern "C" void fn_805114D8(atn::D3AnimeInstance* anime, int visible, float timer, int loop, float step);
extern "C" void fn_805115D4(atn::D2A_Task* task, int visible, float timer, int loop, float step);
extern "C" void fn_805AA738(TacView* view);

// The scene numbers in which a board is used.
struct BoardRange {
    int mBoard;     // +0x00
    int mSceneMin;  // +0x04
    int mSceneMax;  // +0x08, not included
};

static const NewCampPartsBase::PartName sBackNames[6] = {
    {"map_back01_0001", "", false}, {"map_back02_0001", "", false}, {"map_back03_0001", "", false},
    {"map_back04_0001", "", false}, {"map_back05_0001", "", false}, {"map_back06_0001", "", false},
};

static const char* const sLocatorSetName = "map_board";
static const char* const sBattleInstanceFile = "map_board01_select_battle_b.d2a";
static const char* const sGoInstanceFile = "map_board01_select_go_b.d2a";
static const char* const sCursorInstanceFile = "map_board01_select_cursor_b.d2a";
static const char* const sBattleFile = "map_board01_select_battle.d2a";
static const char* const sGoFile = "map_board01_select_go.d2a";

// One for each background.
static const BoardRange sBackRanges[6] = {
    {0, 401000, 999999}, {0, 0, 401000}, {0, 0, 999999}, {1, 203000, 999999}, {0, 501000, 999999}, {2, 408000, 999999},
};

// One for each way to another board, places 500 to 504.
static const BoardRange sWayRanges[NewCampPartsMapSelect::AREA_MAP_NUM] = {
    {0, 201000, 999999}, {1, 201000, 999999}, {0, 408000, 999999}, {2, 408000, 999999}, {1, 204000, 999999},
};

static const char* const sBoardNames[3] = {"MAIN", "VOLNO", "GURG"};

static const atn::Vector3 sBoardPosition(-1820.0f, 0.0f, -1432.0f);

// Changes the scale of a part around its own position.
static void SetPartScale(NewCampPartsBase::LayoutPart* part, float scale) {
    if (part != 0 && part->GetInstance() != 0) {
        atn::Matrix3x4 matrix(part->GetInstance()->mMtx);
        atn::Vector3 position = matrix.GetTranslation();
        matrix.fn_8010F668();
        atn::Matrix3x4 scaling = atn::ScaleMatrix(atn::Vector3(scale, scale, scale));
        matrix = matrix * scaling;
        matrix.SetTranslation(position);
        part->GetInstance()->fn_8009EE30(matrix);
    }
}

// Is it one of the two maps of the ship.
static bool IsShipMap(int mapType, int mapNo) {
    if (mapType == 2 && (mapNo == 15 || mapNo == 55)) {
        return true;
    }
    return false;
}

NewCampPartsMapSelect* NewCampPartsMapSelect::SetTask(NewCampTask* parent) {
    if (parent != 0) {
        return new (MEMORY_TAG_1, "", "", 0) NewCampPartsMapSelect(parent);
    }
    return 0;
}

NewCampPartsMapSelect::NewCampPartsMapSelect(NewCampTask* parent)
    : NewCampPartsBase(parent),
      mUnkD4(false),
      mUnkD5(false),
      mUnkD6(false),
      mUnkD7(false),
      mUnkD8(0),
      mUnkDC(1),
      mUnk198C(0),
      mUnk1990(0),
      mUnk1998(STATE_OPEN),
      mUnk199C(STATE_OPEN),
      mUnk19A0(-1),
      mUnk19A4(-1),
      mUnk19A8(0),
      mUnk19B4(0),
      mUnk19B8(0.0f),
      mUnk19BC(6.0f),
      mUnk19C0(0.0f),
      mUnk4800(sBoardPosition),
      mMoveSpeed(4.0f),
      mLockLength(20.0f),
      mLockSpeed(0.2f),
      mLockRate(0.12f),
      mBackOffset(0.0f, 2500.0f, 0.0f),
      mCursorDebug(0),
      mCursorMin(-200.0f, -150.0f),
      mCursorMax(170.0f, 180.0f) {
    mUnk1910.Reset();
    mBasePos = atn::Vector3(-1820.0f, 0.0f, -1432.0f);
    mLocatorScl = atn::Vector3(1.0f, 1.0f, 1.0f);
    mEffectRot[0] = atn::Vector3(0.0f, 100.0f, 0.0f);
    mEffectRot[1] = atn::Vector3(180.0f, 60.0f, 0.0f);
    mEffectRot[2] = atn::Vector3(0.0f, 80.0f, 0.0f);
    mEffectRot[3] = atn::Vector3(180.0f, 100.0f, 0.0f);
    mEffectRot[4] = atn::Vector3(0.0f, 180.0f, -40.0f);
    mType0 = atn::Color(86.0f / 255.0f, 106.0f / 255.0f, 120.0f / 255.0f, 1.0f);
    mType1 = atn::Color(63.0f / 255.0f, 45.0f / 255.0f, 40.0f / 255.0f, 1.0f);
    for (int i = 0; i < AREA_MAP_NUM; i++) {
        mEffectRot[i].x = atn::math::DegreeToRadian(mEffectRot[i].x);
        mEffectRot[i].y = atn::math::DegreeToRadian(mEffectRot[i].y);
        mEffectRot[i].z = atn::math::DegreeToRadian(mEffectRot[i].z);
    }

    mUnk98 = "map_board";
    mUnk19C4.VFunc01("database/camp/mapSelect/map_param.csv");
    mUnk190C = 6;
    if (mUnk190C > 0) {
        mUnk1910.Reset(new (MEMORY_TAG_1, "", "", 0) LayoutPart[mUnk190C]);
        fn_8050FB3C(mUnk190C, mUnk1910.Get(), sBackNames, 1, 0);
    }

    mUnk1994 = atn::D2A_Task::SetTask(this, "/data/d2anime/ui_cursor.d2a", 0);
    mUnk1994->SetTaskPause(1);
    for (int i = 0; i < PART_NUM; i++) {
        mUnkE0[i].mUnk04 = 1;
        mUnkE0[i].mAnimeInstance = atn::D3AnimeInstance::SetTask(this, sBattleInstanceFile, 1);
        mUnkE0[i].mAnimeInstance->SetTaskPause(1);
        mUnk8E0[i].mUnk04 = 1;
        mUnk8E0[i].mAnimeInstance = atn::D3AnimeInstance::SetTask(this, sGoInstanceFile, 1);
        mUnk8E0[i].mAnimeInstance->SetTaskPause(1);
        mUnk10E0[i].mUnk04 = 1;
        mUnk10E0[i].mAnimeInstance = atn::D3AnimeInstance::SetTask(this, sCursorInstanceFile, 1);
        mUnk10E0[i].mAnimeInstance->SetTaskPause(1);
    }
    mUnk18E0 = atn::D3Anime::SetTask(this, sBattleFile, 1);
    mUnk18E0->SetTaskPause(1);
    mUnk18E4 = atn::D3Anime::SetTask(this, sGoFile, 1);
    mUnk18E4->SetTaskPause(1);
    mUnk18E8 = atn::D2A_Task::SetTask(this, "map_board01_battle.d2a", 0);
    mUnk18E8->SetTaskPause(1);
    mUnk18EC = atn::D2A_Task::SetTask(this, "map_logo.d2a", 0);
    mUnk18EC->SetTaskPause(1);
    mUnk18F0 = atn::Vector3(0.0f, 0.0f, 0.0f);
    mUnk18FC = 0.0f;
    mUnk1904 = atn::D2A_Task::SetTask(this, "/data/d2anime/map_name.d2a", 0);
    mUnk1904->SetTaskPause(1);
    mUnk1900 = 0.0f;

    mUnk5C.VFunc01("camera/ui/map_board_camera.xsca");
    mUnk47DC.LoadRequest("menu_map00.efp");
    mUnk47E8.LoadRequest("be010_004.efp");
    mUnk47F4.LoadRequest("be010_009.eff");
    mZoomOffset = atn::Vector3(0.0f, 0.0f, -200.0f);
    mUnk46D8.clear();
    mUnk1908 = 0;
    mZoomOffset2 = atn::Vector3(-10.0f, 0.0f, -280.0f);
}

NewCampPartsMapSelect::~NewCampPartsMapSelect() {
    DeleteNames();
    DeleteSelectMember();
    mUnk3ED0.clear();
    mUnk46D8.clear();
}

void NewCampPartsMapSelect::VFunc14(atn::MindowsFolder* parent) {
    atn::MindowsFolder* folder = parent->AddFolder(mUnk98.c_str());
    folder->AddVector3("ZoomOffset", &mZoomOffset, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddVector3("ZoomOffset2", &mZoomOffset2, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddBool("CursorDebug", &mCursorDebug, 0, 0);
    folder->AddVector2("CursorMin", &mCursorMin, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddVector2("CursorMax", &mCursorMax, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddVector3("BackOffset", &mBackOffset, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    atn::MindowsFolder* color = folder->AddFolder("MaterialColor");
    color->AddColorRGBA("Type0", &mType0, 0.0f, 1.0f, 1.0f, 0, 0);
    color->AddColorRGBA("Type1", &mType1, 0.0f, 1.0f, 1.0f, 0, 0);
    atn::MindowsFolder* rotation = folder->AddFolder("EffectRot");
    rotation->AddVector3Radian("Ruri to Volno", &mEffectRot[0], -360.0f, 360.0f, 1.0f, 0, 0);
    rotation->AddVector3Radian("Volno to Ruri", &mEffectRot[1], -360.0f, 360.0f, 1.0f, 0, 0);
    rotation->AddVector3Radian("Volno to Grug", &mEffectRot[2], -360.0f, 360.0f, 1.0f, 0, 0);
    rotation->AddVector3Radian("Grug to Volno", &mEffectRot[3], -360.0f, 360.0f, 1.0f, 0, 0);
    rotation->AddVector3Radian("Volno to Volno", &mEffectRot[4], -360.0f, 360.0f, 1.0f, 0, 0);
    atn::MindowsFolder* cursor = folder->AddFolder("Cursor");
    cursor->AddFloat("MoveSpeed", &mMoveSpeed, 0.0f, 10000.0f, 1.0f, 0, 0);
    cursor->AddFloat("LockLength", &mLockLength, 0.0f, 10000.0f, 1.0f, 0, 0);
    cursor->AddFloat("LockSpeed", &mLockSpeed, 0.0f, 10000.0f, 1.0f, 0, 0);
    cursor->AddFloat("LockRate", &mLockRate, 0.0f, 10000.0f, 1.0f, 0, 0);
    folder->AddVector3("OffsetPos", &mOffsetPos, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddVector3("OffsetScl", &mOffsetScl, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddVector3("LocatorScl", &mLocatorScl, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
    folder->AddVector3("BasePos", &mBasePos, -1000000.0f, 1000000.0f, 1.0f, 0, 0);
}

int NewCampPartsMapSelect::VFunc17() {
    if (mUnk19C4.IsLoading()) {
        return 1;
    }
    if (!mUnkD4) {
        fn_80520638();
        mUnkD4 = true;
        int num = mUnk19CC.size();
        mUnk4C = num;
        if (num > 0) {
            mUnk50.Reset(new (MEMORY_TAG_1, "", "", 0) LayoutPart[num]);
            mUnk198C = new (MEMORY_TAG_1, "", "", 0) PartName[mUnk4C];
            mUnk1990 = new (MEMORY_TAG_1, "", "", 0) char[mUnk4C * (NAME_SIZE * 2)];
            memset(mUnk198C, 0, mUnk4C * sizeof(PartName));
            memset(mUnk1990, 0, mUnk4C * (NAME_SIZE * 2));
        }
        for (int i = 0; i < mUnk4C; i++) {
            Unk19D0& param = mUnk19CC[i];
            mUnk198C[i].mUnk00 = &mUnk1990[(i * 2) * NAME_SIZE];
            mUnk198C[i].mUnk04 = &mUnk1990[(i * 2 + 1) * NAME_SIZE];
            if (param.mUnk10 >= 0) {
                if (param.mUnk00 < AREA_MAP_ID) {
                    sprintf(&mUnk1990[(i * 2) * NAME_SIZE], "map_board01_%04d\0", param.mUnk14);
                    sprintf(&mUnk1990[(i * 2 + 1) * NAME_SIZE], "map_board01.d2a\0");
                } else {
                    sprintf(&mUnk1990[(i * 2) * NAME_SIZE], "map_be010_001_%04d\0", param.mUnk14);
                    sprintf(&mUnk1990[(i * 2 + 1) * NAME_SIZE], "\0");
                }
                mUnk198C[i].mUnk08 = false;
                if (mUnk198C[i].mUnk04[0] != '\0') {
                    mUnk50[i].mAnime = atn::D3Anime::SetTask(this, mUnk198C[i].mUnk04, 1);
                    mUnk50[i].mAnime->SetTaskPause(1);
                } else {
                    mUnk50[i].mAnime = 0;
                }
                param.mUnk18 = &mUnk50[i];
                if (param.mUnk04 > 0) {
                    mUnk46D8.push_back(param.mUnk04);
                }
            }
        }
        fn_805115D4(mUnk1994, 1, 0.0f, 0, -1.0f);
        return 1;
    }
    if (!IsChildTaskAllQueried()) {
        return 1;
    }
    if (mUnk47DC.IsLoading()) {
        return 1;
    }
    if (mUnk47E8.IsLoading()) {
        return 1;
    }
    return mUnk47F4.IsLoading() != 0;
}

void NewCampPartsMapSelect::VFunc05(MapTask* map) {
    fn_8050FD3C(map, mUnk1910.Get(), sBackNames, mUnk190C, sLocatorSetName);
    fn_8050FD3C(map, mUnk50.Get(), mUnk198C, mUnk4C, sLocatorSetName);
    mUnk80 = 0;
    ResetUnkE0();
    ResetUnk8E0();
    ResetUnk10E0();
    for (int i = 0; i < PART_NUM; i++) {
        fn_805114D8(mUnkE0[i].mAnimeInstance, 0, 0.0f, 0, 0.0f);
        fn_805114D8(mUnk8E0[i].mAnimeInstance, 0, 0.0f, 0, 0.0f);
        fn_805114D8(mUnk10E0[i].mAnimeInstance, 0, 0.0f, 0, 0.0f);
    }
    fn_805115D4(mUnk18EC, 0, 0.0f, 0, 0.0f);
    fn_805115D4(mUnk18E8, 0, 0.0f, 1, 1.0f);
    fn_805113EC(mUnk18E0, 0, 0.0f, 1, 1.0f);
    fn_805113EC(mUnk18E4, 0, 0.0f, 1, 1.0f);
    fn_805115D4(mUnk1904, 1, 0.0f, 0, 1.0f);
    DeleteNames();
    VFunc13(0);
}


// Level of place 203, from the scene number.
static int GetSceneLevel() {
    int sceneNo = GameTask::instance_->mSceneNo;
    if (sceneNo < 400000) {
        return 1;
    }
    if (sceneNo < 600000) {
        return GameTask::instance_->GetGlobalFlag(200) == 0 ? 1 : 2;
    }
    return 4;
}

// Level for the display of the name, 0 for places without battles or those that are new.
inline int NewCampPartsMapSelect::GetVisitLevel(Unk19D0* param) {
    int level = 0;
    Unk3ED4* place = FindPlace(param->mUnk00);
    int flag = GameTask::instance_->GetGlobalFlag(param->mUnk04);
    if (place != 0) {
        int visited = 0;
        if (flag >= 100) {
            visited = 1;
        }
        if (place->mUnk04 == 203) {
            visited = 1;
        }
        if (visited && param->mUnk08 != 0) {
            if (place->mUnk04 == 203) {
                int sceneLevel = GetSceneLevel();
                level = MIN(5, sceneLevel);
            } else {
                const MapIdTable* table = db::GetMapIdTableFromId(place->mUnk0C, place->mUnk10, 1);
                if (table != 0) {
                    level = table->mUnkC8;
                }
            }
        }
    }
    return level;
}

void NewCampPartsMapSelect::LoopExecute() {
    mUnk19BC += 1.0f;
    if (mUnk19BC > 35.0f) {
        mUnk19BC = 6.0f;
    }
    if (fn_80521014()) {
        return;
    }
    VFunc06();

    int isOpen = 0;
    if (mUnk48->mUnk458 >= 30.0f && mUnk48->mUnk11F0 == this) {
        isOpen = 1;
    }
    for (int i = 0; i < mUnk4C; i++) {
        Unk19D0& place = mUnk19CC[i];
        if (FindPlace(place.mUnk00) == 0 || mUnk1998 == STATE_OPEN || mUnk1998 == STATE_CLOSE ||
            mUnk19A8 != place.mUnk10 || !isOpen) {
            mUnk19CC[i].mUnk28 -= 0.075f;
        } else {
            mUnk19CC[i].mUnk28 += 0.075f;
        }
        mUnk19CC[i].mUnk28 = MIN(1.0f, MAX(0.0f, mUnk19CC[i].mUnk28));
    }
    if (isOpen) {
        if (mUnk1998 == STATE_CLOSE) {
            mUnk19B8 -= 0.1f;
        } else {
            mUnk19B8 += 0.1f;
        }
    } else {
        mUnk19B8 -= 0.1f;
    }
    mUnk19B8 = MIN(1.0f, MAX(0.0f, mUnk19B8));

    Unk19D0* param = FindParam(mUnk19A4);
    if (param != 0 && mUnk1998 == STATE_NORMAL) {
        atn::D2A_Task* task = mUnk1904;
        int level = GetVisitLevel(param);
        task->GetVars().SetVariableFloat("battle", 0.0f);
        if (param->mUnk08 > 0) {
            task->GetVars().SetVariableFloat("battle", 1.0f);
        }
        if (task != 0) {
            int sceneNo = GameTask::instance_->mSceneNo;
            const wchar_t* name = fn_802168BC(param->mUnk00);
            if (name != 0) {
                if (param->mUnk00 == 403) {
                    if (sceneNo == 205000) {
                        name = fn_802168BC(630);
                    }
                } else if (param->mUnk00 == AREA_MAP_ID) {
                    if (201000 <= sceneNo && sceneNo <= 202000) {
                        name = fn_802168BC(504);
                    }
                }
                task->GetVars().SetVariableString("mapName01", name);
                mUnk1900 = atn::Font::instance_->GetFontSizeUnicode(16.0f, name, true, 1, 0.0f);
            } else {
                task->GetVars().SetVariableString("mapName01", L"???");
                mUnk1900 = 48.0f;
            }
            task->GetVars().SetVariableFloat("msgLength", mUnk1900);
            if (param->mUnk08 != 0) {
                mUnk1900 += 18.0f;
            }
            if (level >= 1) {
                task->GetVars().SetVariableFloat("revisitLevel", 1.0f);
            } else {
                task->GetVars().SetVariableFloat("revisitLevel", 0.0f);
            }
            task->GetVars().SetVariableFloat("lv1", 1.0f);
            task->GetVars().SetVariableFloat("lv2", 0.0f);
            task->GetVars().SetVariableFloat("lv3", 0.0f);
            task->GetVars().SetVariableFloat("lv4", 0.0f);
            task->GetVars().SetVariableFloat("lv5", 0.0f);
            if (level >= 5) {
                task->GetVars().SetVariableFloat("lv5", 1.0f);
            }
            if (level >= 4) {
                task->GetVars().SetVariableFloat("lv4", 1.0f);
            }
            if (level >= 3) {
                task->GetVars().SetVariableFloat("lv3", 1.0f);
            }
            if (level >= 2) {
                task->GetVars().SetVariableFloat("lv2", 1.0f);
            }
        }
        mUnk18FC += 0.2f;
        mUnk18F0 = param->mUnk18->GetInstance()->mMtx.GetTranslation();
        mUnk18F0 += atn::Vector3(-10.0f * mUnk18FC, 0.0f, 0.0f);
    } else {
        mUnk18FC -= 0.2f;
    }
    mUnk18FC = MIN(1.0f, MAX(0.0f, mUnk18FC));

    if (mUnk1998 == STATE_NORMAL) {
        if (mUnkDC == 1) {
            fn_804A5E40(lbl_8087F580, 2, lbl_807C7030, 0);
        } else {
            fn_804A5E40(lbl_8087F580, 1, lbl_807C7030, 0);
        }
        mUnk1994->SetTimerStep(1.0f);
        if (mUnk1994->GetTimer() >= 5.0f) {
            mUnk1994->SetTimer(5.0f);
        }
    } else {
        mUnk1994->SetTimerStep(-1.0f);
    }
    atn::Vector3 cursor = mUnk480C + mUnk4800;
    atn::Vector3 position = atn::RenderManager::instance_->GetScreenPosition(cursor);
    mUnk1994->mData.mVars.SetVariablePos("base_pos", position.x, 0);
    mUnk1994->mData.mVars.SetVariablePos("base_pos", position.y, 1);
}

void NewCampPartsMapSelect::Draw() {
    if (mUnk4C <= 0) {
        return;
    }
    for (int i = 0; i < PART_NUM; i++) {
        if (mUnkE0[i].mAnimeInstance != 0) {
            mUnkE0[i].mAnimeInstance->SetVisible(0);
        }
        if (mUnk8E0[i].mAnimeInstance != 0) {
            mUnk8E0[i].mAnimeInstance->SetVisible(0);
        }
        if (mUnk10E0[i].mAnimeInstance != 0) {
            mUnk10E0[i].mAnimeInstance->SetVisible(0);
        }
    }
    int isOpen = 0;
    mUnk18E8->FreezeTask();
    mUnk18EC->FreezeTask();
    mUnk18E0->SetVisible(0);
    mUnk18E4->SetVisible(0);
    if (mUnk48->mUnk458 >= 30.0f) {
        isOpen = 1;
    }
    if (fn_8050FD24() && mUnk48->mUnk11F8 != 1) {
        mUnk18EC->MeltTask();
    }

    if (fn_80521014()) {
        for (int i = 0; i < mUnk4C; i++) {
            LayoutPart* part = &mUnk50[i];
            if (part->mAnime != 0) {
                part->mAnime->SetVisible(1);
            }
            if (part->mUnk08 != 0) {
                part->mUnk08->mUnk88_31 = 0;
                SetPartScale(part, 0.0f);
                VFunc19(part, "reference");
                VFunc21(part);
            }
        }
        for (int i = 0; i < mUnk190C; i++) {
            LayoutPart* part = &mUnk1910[i];
            if (part->mAnime != 0) {
                part->mAnime->SetVisible(1);
            }
            if (part->mUnk08 != 0) {
                part->mUnk08->mUnk88_31 = 0;
                SetPartScale(part, 0.0f);
                VFunc19(part, "reference");
                VFunc21(part);
            }
        }
        return;
    }

    for (int i = 0; i < mUnk4C; i++) {
        LayoutPart* part = &mUnk50[i];
        Unk19D0& param = mUnk19CC[i];
        Unk3ED4* place = FindPlace(param.mUnk00);
        if (place == 0 || mUnk19A8 != param.mUnk10) {
            if (part->mUnk08 != 0) {
                part->mUnk08->mUnk88_31 = 1;
            }
            if (part->mAnime != 0) {
                part->mAnime->SetVisible(0);
            }
            continue;
        }
        if (part->mUnk08 != 0) {
            part->mUnk08->mUnk88_31 = 0;
        }
        if (part->mAnime != 0) {
            part->mAnime->SetVisible(1);
        }
        VFunc22(part, 0, 7, 0.0f);

        atn::Matrix3x4 matrix(part->GetInstance()->mMtx);
        atn::Vector3 position = matrix.GetTranslation();
        position += atn::Lerp(mUnk1914[0].mUnk00, lbl_807C7030, mUnk19B8);
        matrix.SetTranslation(position);
        part->GetInstance()->fn_8009EE30(matrix);
        SetPartScale(&mUnk50[i], mUnk19CC[i].mUnk28);
        VFunc19(part, "reference");
        VFunc21(part);
        if (part->mAnime != 0 && part->mAnime->GetModel() != 0) {
            part->mAnime->GetModel()->SetVariableInt("blend0002", 0);
            part->mAnime->GetModel()->SetVariableFloat("icon", 0.0f);
            if (place != 0 && place->mUnk08 == 1) {
                part->mAnime->GetModel()->SetVariableInt("blend0002", -1);
            }
        }
        if (param.mUnk1C != 0) {
            param.mUnk1C->mAnimeInstance->SetVisible(1);
            param.mUnk1C->mAnimeInstance->GetModel()->SetVariableFloat("wRate", 1.18f);
            param.mUnk1C->mAnimeInstance->GetModel()->SetVariableFloat("hRate", 1.28f);
            VFunc19(param.mUnk1C, "reference");
            VFunc21(param.mUnk1C);
            if (mUnk19A4 == param.mUnk00 && mUnk1998 == STATE_NORMAL) {
                if (mUnk18E0 != 0 && mUnk18E0->GetModel() != 0) {
                    mUnk18E0->SetVisible(1);
                    mUnk18E0->GetModel()->SetVariableFloat("wRate", 1.18f);
                    mUnk18E0->GetModel()->SetVariableFloat("hRate", 1.28f);
                    fn_8051125C(param.mUnk18, mUnk18E0, atn::Vector3(0.0f, 0.0f, 0.0f),
                                atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
                }
                if (param.mUnk18->mAnime != 0 && param.mUnk18->mAnime->GetModel() != 0) {
                    mUnk18E8->MeltTask();
                    atn::D2ARect rect = param.mUnk18->mAnime->GetModel()->GetRect("new_point");
                    atn::Vector3 position(rect.mField00, rect.mField04, 0.0f);
                    position.fn_80011410(param.mUnk18->mAnime->GetMatrix());
                    position = atn::RenderManager::instance_->GetScreenPosition(position);
                    mUnk18E8->mData.mVars.SetVariablePos("base_point", position.x, 0);
                    mUnk18E8->mData.mVars.SetVariablePos("base_point", position.y, 1);
                }
            }
        }
        if (param.mUnk20 != 0) {
            param.mUnk20->mAnimeInstance->SetVisible(1);
            param.mUnk20->mAnimeInstance->GetModel()->SetVariableFloat("wRate", 1.18f);
            param.mUnk20->mAnimeInstance->GetModel()->SetVariableFloat("hRate", 1.28f);
            VFunc19(param.mUnk20, "reference");
            VFunc21(param.mUnk20);
            if (mUnk19A4 == param.mUnk00 && mUnk1998 == STATE_NORMAL) {
                if (mUnk18E4 != 0 && mUnk18E4->GetModel() != 0) {
                    mUnk18E4->SetVisible(1);
                    mUnk18E4->GetModel()->SetVariableFloat("wRate", 1.18f);
                    mUnk18E4->GetModel()->SetVariableFloat("hRate", 1.28f);
                    fn_8051125C(param.mUnk18, mUnk18E4, atn::Vector3(0.0f, 0.0f, 0.0f),
                                atn::Vector3(1.0f, 1.0f, 1.0f), "reference");
                }
            }
        }
        if (param.mUnk24 != 0) {
            param.mUnk24->mAnimeInstance->SetVisible(1);
            param.mUnk24->mAnimeInstance->GetModel()->SetStep(0.0f);
            param.mUnk24->mAnimeInstance->GetModel()->SetTimer(0.0f);
            param.mUnk24->mAnimeInstance->GetModel()->SetVariableFloat("wRate", 1.18f);
            param.mUnk24->mAnimeInstance->GetModel()->SetVariableFloat("hRate", 1.28f);
            VFunc19(param.mUnk24, "reference");
            VFunc21(param.mUnk24);
        }
    }

    int sceneNo = GameTask::instance_->mSceneNo;
    for (int i = 0; i < mUnk190C; i++) {
        LayoutPart* part = &mUnk1910[i];
        if (part->mUnk08 != 0) {
            if (sBackRanges[i].mSceneMin > sceneNo || sBackRanges[i].mSceneMax <= sceneNo ||
                mUnk19A8 != sBackRanges[i].mBoard) {
                part->mUnk08->mUnk88_31 = 1;
            } else {
                part->mUnk08->mUnk88_31 = 0;
            }
            VFunc22(part, 0, 7, 0.0f);
            atn::Matrix3x4 matrix(part->GetInstance()->mMtx);
            atn::Vector3 position = matrix.GetTranslation();
            position += atn::Lerp(mUnk1914[i].mUnk00, lbl_807C7030, mUnk19B8);
            matrix.SetTranslation(position);
            part->GetInstance()->fn_8009EE30(matrix);
            VFunc19(part, "reference");
            VFunc21(part);
        }
    }

    if (mUnk18FC <= 0.0f) {
        mUnk1904->FreezeTask();
    } else {
        atn::Vector3 scale(mUnk18FC, mUnk18FC, mUnk18FC);
        atn::Vector3 position = atn::RenderManager::instance_->GetScreenPosition(mUnk18F0);
        mUnk1904->MeltTask();
        mUnk1904->mData.mVars.SetVariablePos("basePos", position.x, 0);
        mUnk1904->mData.mVars.SetVariablePos("basePos", position.y, 1);
        mUnk1904->mData.mVars.SetVariablePos("basePos", scale.x, 2);
        mUnk1904->mData.mVars.SetVariablePos("basePos", scale.y, 3);
    }

    if (fn_8050FD24()) {
        if (isOpen) {
            atn::Vector3 offset(0.0f, 0.0f, 0.0f);
            if (mUnkDC == 0 && mUnk19A8 == 0) {
                if (GameTask::instance_->mSceneNo >= 401000) {
                    offset += atn::Vector3(0.0f, 60.0f, 0.0f);
                    if (mUnk48->mUnk136C == 0) {
                        offset += atn::Vector3(0.0f, 0.0f, 60.0f);
                    }
                }
            } else if (mUnkDC == 1) {
                offset = mUnk480C;
                offset += mZoomOffset;
            } else if (mUnkDC == 2) {
                offset = mUnk480C;
                offset += mZoomOffset;
                offset += atn::Vector3(5.0f, 0.0f, 8.0f * -mUnk19C0);
            }
            mUnk48->SetUnk12D4(offset);
            mUnk48->SetUnk12E0(offset);
        } else {
            atn::Vector3 offset(0.0f, 0.0f, 0.0f);
            mUnk48->SetUnk12D4(offset);
            mUnk48->SetUnk12E0(offset);
        }
    } else {
        atn::Vector3 offset(0.0f, 0.0f, 0.0f);
        mUnk48->SetUnk12D4(offset);
        mUnk48->SetUnk12E0(offset);
    }

    if (mCursorDebug != 0) {
        atn::Vector3 size(0.5f * (mCursorMax.x - mCursorMin.x), 0.5f * (mCursorMax.y - mCursorMin.y), 10.0f);
        atn::Vector3 center(0.5f * (mCursorMax.x + mCursorMin.x), 0.5f * (mCursorMax.y + mCursorMin.y), 0.0f);
        center += mUnk4800;
        atn::DrawHelper::instance_->fn_800629F0(center, size, 0xFFFF0000, 0, 0.0f);
    }
}

void NewCampPartsMapSelect::VFunc06() {
    if (!mUnk96) {
        return;
    }
    for (int i = 0; i < mUnk4C; i++) {
        Unk19D0& param = mUnk19CC[i];
        fn_805113EC(mUnk50[i].mAnime, 1, 0.0f, 1, 1.0f);
        if (mUnk50[i].mAnime != 0 && mUnk50[i].mAnime->GetModel() != 0) {
            const char* name = "thumbnail";
            if (strncmp(param.mThumbnail, "\0", 1) != 0) {
                char path[0x80];
                sprintf(path, "data/texture/%s.texture", param.mThumbnail);
                mUnk50[i].mAnime->GetModel()->fn_801F4D80(name, path);
            }
        }
    }
    if (mUnk48->mUnk11F0 != this) {
        VFunc13(0);
    }
    VFunc16();
    mUnk96 = false;
    mUnk1998 = STATE_OPEN;
    mUnk199C = STATE_OPEN;
    fn_805201F0(&mUnk19A4);
    mUnk19A8 = 0;
    mUnk19B0 = 0;
    // The game looks the place up here and does not use the result (0x8051EDAC).
    if (FindPlaceIndex(mUnk48->mUnk48.mUnk04) > 0) {
        Unk3ED4* place = FindPlace(mUnk48->mUnk48.mUnk04);
        if (place != 0) {
            Unk19D0* param = place->mUnk00;
        }
    }
    mUnk19A0 = mUnk19A4;
    SetCursor(mUnk19A4);
    mUnk19B4 = 0;
    fn_8052190C(1);
}

void NewCampPartsMapSelect::VFunc07() {
    mUnkD8 = 1;
    mUnk19B4 = 0;
    fn_8052190C(1);
    atn::EffectManager::instance_->GroupClear(this, 1, 0);
    DeleteSelectMember();
    VFunc13(0);
    mUnk96 = true;
    mUnkD6 = false;
    mUnkD7 = false;
    mUnkDC = 0;
    mUnk19A8 = 0;
    mUnk19B0 = 0;
    mUnk19C0 = 0.0f;
    for (int i = 0; i < mUnk4C; i++) {
        mUnk19CC[i].mUnk28 = 0.0f;
        SetPartScale(&mUnk50[i], 0.0f);
    }
}

void NewCampPartsMapSelect::VFunc08() {
    mUnk1998 = STATE_OPEN;
    mUnk199C = STATE_OPEN;
    DeleteSelectMember();
    mUnkD8 = 0;
    mUnk3ED0.clear();
    mUnk45D4.Clear();
    mUnkDC = 0;
    mUnk19A8 = 0;
    mUnk19B0 = 0;
    mUnk19C0 = 0.0f;
    mUnk48->fn_80530330(lbl_807C7030, lbl_807C7030);
    mUnk19B4 = 0;
    fn_8052190C(1);
    atn::EffectManager::instance_->GroupClear(this, 1, 0);
    ResetUnkE0();
    ResetUnk8E0();
    ResetUnk10E0();
    mUnk18FC = 0.0f;
    for (int i = 0; i < mUnk4C; i++) {
        fn_805113EC(mUnk50[i].mAnime, 1, 0.0f, 1, 1.0f);
        if (mUnk50[i].mAnime != 0 && mUnk50[i].mAnime->GetModel() != 0) {
            const char* name = "thumbnail";
            if (strncmp(mUnk19CC[i].mThumbnail, "\0", 1) != 0) {
                char path[0x80];
                sprintf(path, "data/texture/sys_white.texture");
                mUnk50[i].mAnime->GetModel()->fn_801F4D80(name, path);
            }
        }
    }
    mUnk96 = false;
    for (int i = 0; i < mUnk4C; i++) {
        mUnk19CC[i].mUnk28 = 0.0f;
        SetPartScale(&mUnk50[i], mUnk19CC[i].mUnk28);
    }
}

void NewCampPartsMapSelect::VFunc09() {
    if (fn_80521014()) {
        return;
    }
    if (mUnkD5) {
        fn_8052009C();
        return;
    }
    switch (mUnk1998) {
        case STATE_OPEN:
            if (mUnk19B8 >= 1.0f) {
                fn_8051FB80(STATE_NORMAL);
            }
            break;
        case STATE_CLOSE:
            if (mUnk19B8 <= 0.0f) {
                switch (mUnk19A8) {
                    case 0:
                        if (mUnk19B0 == 1) {
                            mUnk19A4 = 501;
                        } else {
                            mUnk19A4 = 503;
                        }
                        break;
                    case 1:
                        mUnk19A4 = 500;
                        break;
                    case 2:
                        mUnk19A4 = 502;
                        break;
                }
                mUnk19A8 = mUnk19B0;
                SetCursor(mUnk19A4);
                fn_8051FB80(STATE_OPEN);
            }
            break;
        case STATE_NORMAL:
            fn_8051FD24();
            break;
        case STATE_SELECT_MEMBER:
            if (mUnk1908 == 0) {
                fn_8051FB80(STATE_NORMAL);
            } else if (mUnk1908->mUnkBC == 1) {
                if (mUnk1908->mUnkB0 != 0) {
                    fn_8051FB80(STATE_CONFIRM);
                } else {
                    fn_8051FB80(STATE_NORMAL);
                }
                DeleteSelectMember();
            }
            break;
        case STATE_CONFIRM:
            if (lbl_8087F580->mUnk68 == 0) {
                fn_80117228(1);
                fn_8051FB80(STATE_LEAVE);
            } else {
                fn_80117228(2);
                fn_8051FB80(mUnk199C);
            }
            break;
        case STATE_LEAVE:
            mUnk19C0 += 1.0f;
            if (15.0f <= mUnk19C0 && mUnk19C0 < 16.0f) {
                mUnk48->fn_80530CD4(15);
            } else if (30.0f <= mUnk19C0) {
                if (GameTask::instance_ != 0) {
                    GameTask::instance_->mFadeCapture->SetUnk78(18);
                    GameTask::instance_->mFadeCapture->fn_8006A900();
                    mUnkD5 = true;
                }
            }
            break;
    }
    mUnkD7 = true;
    if (atn::Pad::instance_->Press(atn::Pad::PORT_0, atn::Pad::KEY_6)) {
        fn_80117228(33);
        mUnkDC++;
        if (mUnkDC > 1) {
            mUnkDC = 0;
        }
    }
}

void NewCampPartsMapSelect::fn_8051FB80(int state) {
    mUnk199C = mUnk1998;
    mUnk1998 = state;
    switch (state) {
        case STATE_OPEN:
            fn_8052190C(1);
            break;
        case STATE_CLOSE:
            fn_8052190C(0);
            atn::EffectManager::instance_->GroupClear(this, 1, 0);
            break;
        case STATE_NORMAL:
            fn_80521A04(mUnk19A8);
            break;
        case STATE_SELECT_MEMBER: {
            DeleteSelectMember();
            Unk3ED4* place = FindPlace(mUnk19A4);
            if (place != 0) {
                mUnk1908 = SelectMember::SetTask(this, place->mUnk04, false);
            } else {
                fn_8051FB80(STATE_NORMAL);
            }
            break;
        }
        case STATE_CONFIRM:
            fn_804A62C8(lbl_8087F580, 0, 1);
            break;
        case STATE_LEAVE: {
            mUnkDC = 2;
            mUnk19C0 = 0.0f;
            if (atn::SoundManager::instance_ != 0) {
                atn::SoundManager::instance_->mUnk34C8 = 0;
            }
            atn::SoundHandle sound = fn_80117228(7);
            sound.SetVolume(0.0f, 55);
            if (atn::SoundManager::instance_ != 0) {
                atn::SoundManager::instance_->mUnk34C8 = 1;
            }
            break;
        }
    }
}

void NewCampPartsMapSelect::fn_8051FD24() {
    atn::Pad* pad = atn::Pad::instance_;
    fn_805212C0();
    if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_5)) {
        if (mUnk48->mUnk48.mUnk00 == 2) {
            mUnk48->fn_80530178();
            mUnk48->fn_8052C9C8();
        } else {
            mUnk48->fn_8052DEF0(0);
            mUnk48->fn_80530330(lbl_807C7030, lbl_807C7030);
            fn_80117228(8);
            mUnkDC = 0;
            fn_8051FB80(STATE_CLOSE);
        }
    } else if (pad->Press(atn::Pad::PORT_0, atn::Pad::KEY_4)) {
        Unk3ED4* place = FindPlace(mUnk19A4);
        if (place != 0 && place->mUnk08 == 2) {
            if (place->mUnk04 < AREA_MAP_ID) {
                if (GameTask::instance_->fn_8037587C(place->mUnk0C, place->mUnk10, place->mUnk14)) {
                    fn_8051FB80(STATE_SELECT_MEMBER);
                } else {
                    fn_8051FB80(STATE_CONFIRM);
                }
            } else {
                switch (place->mUnk04 - AREA_MAP_ID) {
                    case 0:
                        mUnk19B0 = 1;
                        break;
                    case 1:
                        mUnk19B0 = 0;
                        break;
                    case 2:
                        mUnk19B0 = 2;
                        break;
                    case 3:
                        mUnk19B0 = 0;
                        break;
                }
                fn_8051FB80(STATE_CLOSE);
                fn_80117228(9);
            }
            fn_80117228(1);
        } else {
            fn_80117228(11);
        }
    }
}

void NewCampPartsMapSelect::VFunc10() {
    SetCursor(mUnk19A0);
    mUnkD5 = false;
    mUnk1998 = STATE_OPEN;
    fn_8051FB80(STATE_OPEN);
    mUnk80 = 0;
    mUnk19C0 = 0.0f;
    mUnkDC = 1;
}

void NewCampPartsMapSelect::fn_8052009C() {
    if (GameTask::instance_ == 0) {
        return;
    }
    mUnk48->fn_80530D34(0);
    mUnk48->fn_8052DEF0(0);
    Unk3ED4* place = FindPlace(mUnk19A4);
    mUnk48->fn_80530178();
    mUnk48->fn_8052CA70();
    GameTask::instance_->mUnk563C = 18;
    if (GameTask::instance_->GetCurrentMap()->mType == 1 && place->mUnk0C == 1) {
        GameTask::instance_->fn_8036FB4C(place->mUnk18);
    } else {
        if (lbl_8087F9F8 != 0 && lbl_8087F9F8->mUnkA70 != 0) {
            fn_805AA738(lbl_8087F9F8);
            GameTask::instance_->fn_803743AC();
        }
        GameTask::instance_->fn_8036F268(place->mUnk0C, place->mUnk10, place->mUnk14, place->mUnk18, 1, 0, 18, 1);
        if (GameTask::instance_->mUnk10D8 != 0) {
            GameTask::instance_->mUnk10D8->FreezeTask();
        }
    }
}

int NewCampPartsMapSelect::fn_805201F0(int* id) {
    MapTask* map = GameTask::instance_->GetCurrentMap();
    int mapType = map->mType;
    int mapNo = map->mId;
    int subNo = map->mSubId;
    *id = 205;
    FindPlace(205);
    if (IsShipMap(mapType, mapNo)) {
        if (FindPlace(201) != 0) {
            *id = 201;
        }
    } else if (mapType == 2 && mapNo == 9) {
        if (FindPlace(203) != 0) {
            *id = 203;
        }
    } else if (mapType == 2 && mapNo == 25) {
        if (FindPlace(310) != 0) {
            *id = 310;
        }
    } else if (mapType == 2 && mapNo == 67) {
        if (FindPlace(314) != 0) {
            *id = 314;
        }
    } else if (mapType == 2 && mapNo == 27) {
        if (FindPlace(403) != 0) {
            *id = 403;
        }
    } else if (mapType == 2 && mapNo == 3) {
        if (FindPlace(208) != 0) {
            *id = 208;
        }
    } else if (mapType == 1 && TownTask::instance_ != 0) {
        atn::Vector3 position = PlayerManager::instance_->GetHead()->mPosition;
        int x = 0;
        int y = 0;
        TownTask::instance_->fn_805B8114(position, &x, &y);
        Unk3ED4* place = FindPlace(x, y);
        if (place != 0) {
            *id = place->mUnk04;
        }
    } else {
        for (unsigned int i = 0; i < mUnk3ED0.size(); i++) {
            if (mapType == mUnk3ED0[i].mUnk0C && mapNo == mUnk3ED0[i].mUnk10) {
                *id = mUnk3ED0[i].mUnk04;
                FindPlace(*id);
                if (subNo == mUnk3ED0[i].mUnk14) {
                    break;
                }
            }
        }
    }
    return 1;
}

static int GetBoardNo(const char* name) {
    for (int i = 0; i < 3; i++) {
        if (strcmp(sBoardNames[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

void NewCampPartsMapSelect::fn_80520638() {
    atn::Csv csv;
    Unk19D0 param;
    csv.SetData(mUnk19C4.GetBuffer(), mUnk19C4.GetSize());
    do {
        param.Clear();
        if (strncmp(csv.GetNextCell(), ";", 1) == 0) {
            continue;
        }
        param.mUnk00 = atn::atoi(csv.GetNextCell());
        csv.GetNextCell();
        csv.GetNextCell();
        param.mUnk08 = atn::atoi(csv.GetNextCell());
        param.mUnk0C = atn::atoi(csv.GetNextCell());
        csv.GetNextCell();
        param.mUnk04 = atn::atoi(csv.GetNextCell());
        param.mUnk10 = GetBoardNo(csv.GetNextCell());
        param.mUnk14 = atn::atoi(csv.GetNextCell());
        sprintf(param.mThumbnail, "%s", csv.GetNextCell());
        std::string cell;
        for (int i = 0; i < 5; i++) {
            cell = csv.GetNextCell();
            if (cell.size() >= 3) {
                param.mCells[i].mX = atn::atoi(cell.c_str());
                param.mCells[i].mY = atn::atoi(cell.c_str() + 2);
            }
        }
        mUnk19CC.push_back(param);
    } while (csv.NextLine());
    mUnk19C4.Release();
}

void NewCampPartsMapSelect::fn_80520B08() {
    mUnk3ED0.clear();
    int sceneNo = 0;
    int flag = 0;
    if (GameTask::instance_ != 0) {
        sceneNo = GameTask::instance_->mSceneNo;
        flag = GameTask::instance_->GetGlobalFlag(99);
    }
    for (int i = 0; i < fn_80216988(); i++) {
        int id = fn_80216954(i);
        const MapPoint* point = fn_80216544(id, sceneNo, flag);
        const char* state = fn_80216700(id, sceneNo, flag);
        if (id > 0 && point != 0 && state != 0 && *state != 0 && id < AREA_MAP_ID) {
            int value = *state;
            Unk19D0* param = FindParam(id);
            if (value == 2 && GameTask::instance_ != 0) {
                if (GameTask::instance_->fn_80375184() || GameTask::instance_->mUnk54E4 == 3 ||
                    GameTask::instance_->GetGlobalFlag(916) || GameTask::instance_->GetGlobalFlag(98)) {
                    value = 1;
                }
            }
            bool isOpen = true;
            int mapType = point->mMapType;
            int mapNo = point->mMapNo;
            int subNo = point->mSubNo;
            int pointNo = point->mPoint;
            if (mUnk48->mUnlockMapAll == 0 && GameTask::instance_ != 0 && param != 0 && param->mUnk04 > 0) {
                if (!GameTask::instance_->GetGlobalFlag(param->mUnk04)) {
                    isOpen = false;
                }
            }
            if (param == 0 || param->mUnk18 == 0) {
                isOpen = false;
            }
            if (isOpen) {
                Unk3ED4 place;
                place.mUnk00 = param;
                place.mUnk04 = id;
                place.mUnk08 = value;
                place.mUnk0C = mapType;
                place.mUnk10 = mapNo;
                place.mUnk14 = subNo;
                place.mUnk18 = pointNo;
                mUnk3ED0.push_back(place);
            }
        }
    }

    MapTask* map = GameTask::instance_->GetCurrentMap();
    bool isShip = IsShipMap(map->mType, map->mId);
    int current = 201;
    fn_805201F0(&current);
    Unk19D0* currentParam = FindParam(current);
    for (unsigned int i = 0; i < mUnk3ED0.size(); i++) {
        Unk3ED4& place = mUnk3ED0[i];
        Unk19D0* param = place.mUnk00;
        if ((place.mUnk08 == 1 || place.mUnk08 == 2) && GameTask::instance_ != 0) {
            if (isShip) {
                place.mUnk08 = 1;
                if (param == 0 || param->mUnk0C == 2) {
                    place.mUnk08 = 0;
                }
            }
            if (currentParam != 0) {
                switch (currentParam->mUnk0C) {
                    case 0:
                    case 3:
                        place.mUnk08 = 1;
                        if (param == 0 || param->mUnk0C == 2) {
                            place.mUnk08 = 0;
                        }
                        break;
                    case 1:
                    case 4:
                        if (param == 0 || param->mUnk0C == 2) {
                            place.mUnk08 = 0;
                        }
                        break;
                    case 2:
                        if (param == 0 || param->mUnk0C != 2) {
                            place.mUnk08 = 0;
                        }
                        break;
                }
            }
        }
    }

    for (int i = 0; i < AREA_MAP_NUM; i++) {
        int id = AREA_MAP_ID + i;
        Unk19D0* param = FindParam(id);
        if (sWayRanges[i].mSceneMin <= sceneNo && sWayRanges[i].mSceneMax > sceneNo) {
            Unk3ED4 place;
            place.mUnk00 = param;
            place.mUnk04 = id;
            place.mUnk08 = 2;
            place.mUnk0C = sceneNo;
            place.mUnk10 = sceneNo;
            place.mUnk14 = sceneNo;
            place.mUnk18 = sceneNo;
            mUnk3ED0.push_back(place);
        }
    }

    for (Unk3ED4* place = mUnk3ED0.begin(); place != mUnk3ED0.end();) {
        if (place->mUnk08 == 0) {
            mUnk3ED0.erase(place);
        } else {
            place++;
        }
    }
}

int NewCampPartsMapSelect::fn_80521014() {
    int isWaiting = 1;
    if (mUnkD8 == 1) {
        fn_80520B08();
        mUnk45D4.Clear();
        for (unsigned int i = 0; i < mUnk3ED0.size(); i++) {
            Unk3ED4& place = mUnk3ED0[i];
            mUnk45D4.Add(place.mUnk04);
        }
        for (int i = 0; i < mUnk3ED0.size(); i++) {
            Unk3ED4& place = mUnk3ED0[i];
            Unk19D0* param = FindParam(mUnk3ED0[i].mUnk04);
            if (param != 0) {
                if (place.mUnk08 == 2) {
                    if (param->mUnk08 > 0) {
                        for (int j = 0; j < PART_NUM; j++) {
                            LayoutPart& part = mUnkE0[j];
                            if (!part.mUnk3C) {
                                param->mUnk1C = &part;
                                part.mUnk08 = param->mUnk18->mUnk08;
                                part.mUnk0C = param->mUnk18->mUnk0C;
                                part.mUnk3C = true;
                                break;
                            }
                        }
                    } else if (place.mUnk04 < AREA_MAP_ID) {
                        for (int j = 0; j < PART_NUM; j++) {
                            LayoutPart& part = mUnk8E0[j];
                            if (!part.mUnk3C) {
                                param->mUnk20 = &part;
                                part.mUnk08 = param->mUnk18->mUnk08;
                                part.mUnk0C = param->mUnk18->mUnk0C;
                                part.mUnk3C = true;
                                break;
                            }
                        }
                    }
                } else {
                    for (int j = 0; j < PART_NUM; j++) {
                        LayoutPart& part = mUnk10E0[j];
                        if (!part.mUnk3C) {
                            param->mUnk24 = &part;
                            part.mUnk08 = param->mUnk18->mUnk08;
                            part.mUnk0C = param->mUnk18->mUnk0C;
                            part.mUnk3C = true;
                            break;
                        }
                    }
                }
            }
        }
        mUnk84 = mUnk45D4.GetSize();
        isWaiting = 0;
        mUnk19A4 = -1;
        mUnkD8 = 2;
    } else if (mUnkD8 == 2) {
        isWaiting = 0;
    }
    return isWaiting;
}

// Square of the length on the map, without z.
static float GetLengthSq2D(const atn::Vector3& vector) {
    return vector.x * vector.x + vector.y * vector.y;
}

void NewCampPartsMapSelect::fn_805212C0() {
    atn::Vector3 move;
    move.x = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_0, 0);
    move.y = atn::Pad::instance_->Analog(atn::Pad::PORT_0, atn::Pad::ANALOG_STICK_1, 0);
    move.z = 0.0f;
    if (fabsf(move.x) < 0.3f) {
        move.x = 0.0f;
    }
    if (fabsf(move.y) < 0.3f) {
        move.y = 0.0f;
    }

    Unk19D0* previous = FindParam(mUnk19A4);
    mUnk19A4 = -1;
    Unk19D0* param = 0;
    float nearest = 1.0e16f;
    for (int i = 0; i < mUnk4C; i++) {
        Unk19D0& place = mUnk19CC[i];
        if (FindPlace(place.mUnk00) != 0 && mUnk19A8 == place.mUnk10) {
            atn::Vector3 position = place.mUnk18->GetInstance()->mMtx.GetTranslation();
            position -= mUnk4800;
            float length = GetLengthSq2D(mUnk480C - position);
            if (length >= mLockLength * mLockLength) {
                continue;
            }
            if (length < nearest) {
                nearest = length;
                mUnk19A4 = place.mUnk00;
                param = &place;
            }
        }
    }
    if (param != 0 && param != previous) {
        fn_80117228(3);
    }
    if (param != 0) {
        atn::Vector3 direction;
        atn::Vector3 position = param->mUnk18->GetInstance()->mMtx.GetTranslation();
        position -= mUnk4800;
        direction = position - mUnk480C;
        float length = GetLengthSq2D(direction);
        if (length > 0.1f) {
            if (length > 3.0f * mMoveSpeed) {
                length = 3.0f * mMoveSpeed;
            }
            direction.fn_800F7FF0();
            direction *= length;
            if (previous == param) {
                direction *= mLockSpeed * mLockRate;
            } else {
                direction *= mLockSpeed;
            }
            move += direction;
        }
    }
    mUnk480C += move * mMoveSpeed;

    if (mUnk19A8 == 2) {
        mUnk480C.x = MAX(-150.0f, MIN(0.0f, mUnk480C.x));
        mUnk480C.y = MAX(-60.0f, MIN(50.0f, mUnk480C.y));
    } else {
        atn::Vector3 min(0.0f, 0.0f, 0.0f);
        atn::Vector3 max(0.0f, 0.0f, 0.0f);
        if (mUnk19A8 == 0) {
            if (GameTask::instance_->mSceneNo >= 401000) {
                min += atn::Vector3(0.0f, 60.0f, 0.0f);
                min += atn::Vector3(-20.0f, -30.0f, 0.0f);
                max += atn::Vector3(0.0f, 60.0f, 0.0f);
                max += atn::Vector3(50.0f, 5.0f, 0.0f);
            }
        } else {
            min += atn::Vector3(0.0f, -15.0f, 0.0f);
            max += atn::Vector3(0.0f, 0.0f, 0.0f);
        }
        mUnk480C.x = MAX(mCursorMin.x + min.x, MIN(mCursorMax.x + max.x, mUnk480C.x));
        mUnk480C.y = MAX(mCursorMin.y + min.y, MIN(mCursorMax.y + max.y, mUnk480C.y));
    }
}

void NewCampPartsMapSelect::fn_8052190C(int reset) {
    if (reset) {
        mUnk19B8 = 0.0f;
    }
    int direction = 0;
    for (int i = 0; i < mUnk190C; i++) {
        switch (mUnk19A8) {
            case 0:
                direction = 1;
                break;
            case 1:
                direction = -1;
                break;
            case 2:
                direction = -1;
                break;
        }
        if (direction < 0) {
            mUnk1914[i].mUnk00 = -mBackOffset;
        } else {
            mUnk1914[i].mUnk00 = mBackOffset;
        }
        if (reset) {
            mUnk1914[i].mUnk0C = 0.0f;
            mUnk1914[i].mUnk10 = 0;
        }
    }
}

void NewCampPartsMapSelect::fn_80521A04(int board) {
    atn::EffectManager::instance_->GroupClear(this, 1, 0);
    int sceneNo = GameTask::instance_->mSceneNo;
    for (int i = 0; i < AREA_MAP_NUM; i++) {
        if (sWayRanges[i].mSceneMin <= sceneNo && sWayRanges[i].mSceneMax > sceneNo &&
            mUnk19A8 == sWayRanges[i].mBoard) {
            Unk19D0* param = FindParam(AREA_MAP_ID + i);
            if (param != 0 && param->mUnk18 != 0) {
                atn::EffectManager::instance_->mUnkBC = 1;
                atn::EffectManager::instance_->mUnkB8 = 6;
                fn_80232B7C(this, 1);
                atn::Vector3 rotation = mEffectRot[i];
                atn::Vector3 position = param->mUnk18->GetInstance()->mMtx.GetTranslation();
                if (i == 4) {
                    atn::EffectManager::instance_->PlayEx(&mUnk47F4, &position, &rotation, 2.5f);
                } else {
                    atn::EffectManager::instance_->PlayEfp(mUnk47DC, position, rotation, 1.0f);
                    rotation = atn::Vector3(0.0f, (float)M_PI, 0.0f);
                    atn::EffectManager::instance_->PlayEfp(mUnk47E8, position, rotation, 1.0f);
                }
                atn::EffectManager::instance_->mUnkB8 = 0;
                atn::EffectManager::instance_->mUnkBC = 0;
            }
        }
    }
}

void NewCampPartsMapSelect::VFunc15() {
    for (int i = 0; i < mUnk4C; i++) {
        if (mUnk50[i].GetModel() != 0) {
            mUnk48->fn_80530D8C(0, mUnk50[i].GetModel());
        }
    }
}

void NewCampPartsMapSelect::VFunc16() {
    float frameOn = 0.0f;
    for (int i = 0; i < mUnk4C; i++) {
        if (mUnk50[i].mAnime != 0 && mUnk50[i].mAnime->GetModel() != 0) {
            mUnk50[i].mAnime->GetModel()->SetVariableFloat("frameOn", frameOn);
        }
    }
}
