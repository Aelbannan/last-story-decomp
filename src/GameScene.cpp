#include "GameScene.h"

#include "AIManager.h"
#include "ArenaTask.h"
#include "BattleTask.h"
#include "CharaTask.h"
#include "ColliAttrManager.h"
#include "Config.h"
#include "CrowdManager.h"
#include "CrowdSimulation.h"
#include "EnemyManager.h"
#include "EnemyTask.h"
#include "EnvSeManager.h"
#include "Event/Manager.h"
#include "GameBgm.h"
#include "GameEventScript.h"
#include "GameSceneSaveData.h"
#include "GameTask.h"
#include "GameVoice.h"
#include "GimmickCommon.h"
#include "GimmickManager.h"
#include "Inventory.h"
#include "MP/Manager2.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "NpcManager.h"
#include "NpcTask.h"
#include "PlayerManager.h"
#include "PlayerTask.h"
#include "Random.h"
#include "SongManager.h"
#include "TownTask.h"
#include "atn/ColliBase.h"
#include "atn/ColliUtil.h"
#include "atn/Csv.h"
#include "atn/DrawHelper.h"
#include "atn/File.h"
#include "atn/Frustum.h"
#include "atn/MatrixUtil.h"
#include "atn/MemoryManager.h"
#include "atn/Model.h"
#include "atn/RenderManager.h"
#include "atn/SoundManager.h"
#include "atn/Sphere.h"
#include "atn/StringUtil.h"
#include "boost/tokenizer.hpp"
#include "db/CharaParam.h"
#include "db/MapTable.h"
#include "db/TreasureBoxParam.h"
#include "std/basic_string.h"
#include "std/vector.h"

#include <math.h>
#include <revolution/MTX.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Unknown class with the instance pointer 0x8087F420, which is only read in the functions seen so far.
struct Unk8087F420 {
    // Inlined twice in the constructor of the GameScene; the name is descriptive.
    void SetLoading(int loading) {
        mUnk18 = loading;
        mUnk1C = loading;
    }

    unsigned char mUnk00[0x18];  // +0x00, unknown
    int mUnk18;                  // +0x18, 1 while the .pk files of a scene are requested
    int mUnk1C;                  // +0x1C, the same
};
extern Unk8087F420* lbl_8087F420;

// Functions that are not decompiled yet. Methods get the object as first argument.
extern "C" {
void fn_80016888(AIManager* manager);
int fn_8008B978(atn::ModelBase* model, int a);
void fn_800C3094(const char* group);  // loads a sound group
int fn_800C3118(const char* group);   // is it loaded
void fn_800C317C();
void fn_800C31EC();
void fn_801546F4(CharaTask* chara, int a, atn::Vector3 position, float b);
void fn_801EB078(CrowdManager* manager);
int fn_8035E7CC(EnvSeManager* manager);
void fn_8035E858(EnvSeManager* manager);
void fn_8035F33C(EnvSeManager* manager, const char* name);
void fn_8036FE74(GameTask* task, atn::Vector3* position, atn::Vector3* rotation);
GameEventScript* fn_80393610(GameScene* scene, const char* name, int type, int id);
void fn_80394C68(GameEventScript* script);
int fn_80398530(GameEventScript* script, const GameEventScript::Script* entry);
int fn_80398590(GameEventScript* script, const GameEventScript::Script* entry, int a);
const GameEventScript::Script* fn_8039CC24(GameEventScript* script, int no);
void fn_803B3C10(GameMessageTable* table, const char* name);
int fn_803B3CA8(GameMessageTable* table);  // is it loading
int fn_803CE160(int type, int id, int subId);
void fn_803EC374(atn::Task* parent, const gs::GimmickPoint* point);
void fn_80043A24(ArenaTask* arena);
void fn_803ABFD4(GameEventScript* script);
int fn_803AC088(GameEventScript* script);
int fn_803AC230(GameEventScript* script);
int fn_803AC3D8(GameEventScript* script, int a, int b, int c);
int fn_803AC708(GameEventScript* script);
int fn_803AC978(GameEventScript* script);
void fn_803ACD08(GameEventScript* script);
GimmickCommon* fn_803EEE10(GimmickManager* manager, int id, int no);
int fn_8004FF58(const atn::Frustum* frustum, const atn::Sphere& sphere);
int fn_800502A8(const atn::Frustum* frustum, const atn::ColliSegment& segment);
void fn_800629F0(atn::DrawHelper* helper, const atn::Vector3& position, const atn::Vector3& halfSize, float a,
                 unsigned int color, const atn::Matrix3x4& matrix);
void fn_80062F7C(atn::DrawHelper* helper, int num, float x, float y, float z, float a, float radius, float height,
                 float rotationY, unsigned int color);
void fn_80063200(atn::DrawHelper* helper, int num, float x, float y, float z, float a, float radius,
                 unsigned int color);
void fn_800638B0(atn::DrawHelper* helper, const atn::Vector3& end, const atn::Vector3& start, float a, float b,
                 unsigned int color);
int fn_80435CBC(GimmickCommon* gimmick);
int fn_8043A530(GimmickCommon* gimmick);
void fn_800C7F08(atn::SoundManager::Listener* listener, const atn::Vector3& position, const atn::Vector3& rotation);
const db::TreasureBoxParam* fn_8021ECD0(int no);
void fn_8047E5DC(Event::Manager* manager, int no);
int fn_8047F268(Event::Manager* manager, int no);
void fn_80470364(atn::MotionSetRefHolder* holder, const char* name, int a, int b, int c);
void fn_805B7B08(TownTask* task, atn::Vector3 position);
}
std::string fn_80393BEC(const int& value);  // boost::lexical_cast<std::string>

inline int gs::PointCondition::Check() const {
    int result = 1;
    if (mEnabled != 0) {
        int value;
        if (mType == 1) {
            value = GameTask::instance_->GetGlobalFlag(mFlagNo);
        } else {
            value = GameTask::instance_->GetLocalFlag(mFlagNo);
        }
        result = value == mValue;
    }
    return result;
}

inline int gs::PointConditionSub::Check() const {
    const GameTask* task;
    int result = 1;
    if (mEnabled != 0) {
        task = GameTask::instance_;
        if (task != 0) {
            int scene = task->mSceneNo;
            if (scene < mStart || mEnd < scene) {
                result = 0;
            }
        }
    }
    return result;
}

// Inlined where points have both conditions. The name is descriptive.
inline bool CheckConditions(const gs::PointCondition& condition, const gs::PointConditionSub& sub) {
    return condition.Check() && sub.Check();
}

GameScene* GameScene::SetTask(atn::Task* parent, int map, int sub, int point) {
    if (parent != 0) {
        return new (MEMORY_TAG_3, "", "", 0) GameScene(parent, map, sub, point);
    }
    return 0;
}

// Inlined in the constructor, the names are descriptive.
static int GetSceneFileName(char* path, int map, int sub, int point) {
    char name[0x100];
    if (MapTask::GetMapNameFromId(name, map, sub, point)) {
        sprintf(path, "/game_scene/%s.gs", name);
        return 1;
    }
    return 0;
}

static int GetMessageFileName(char* path, int map, int sub, int point) {
    char name[0x100];
    if (MapTask::GetMapNameFromId(name, map, sub, point)) {
        sprintf(path, "/game_message/%s_xx.u16", name);
        return 1;
    }
    return 0;
}

GameScene::GameScene(atn::Task* parent, int map, int sub, int point)
    : Task(parent), mUnk48(0), mUnk68(0), mUnk6C(0), mDefaultPointId(0), mUnk74(0), mUnkA8(0), mUnk138(-1),
      mUnk13C(1.0f), mUnk140(0), mUnk144(0), mUnk9B0(0) {
    char mapName[0x20];
    if (MapTask::GetMapNameFromId(mapName, map, sub, point)) {
        if (lbl_8087F420 != 0) {
            lbl_8087F420->SetLoading(1);
        }
        char path[0x100];
        sprintf(path, "levels/%s.pk", mapName);
        if (atn::FileExist(path) && (Config::instance_->mUnk5B8 == 0 || map == 1)) {
            fn_80470364(&mUnk994, path, map != 1, 1, 1);
        }
        for (unsigned int i = 0; i < 6; i++) {
            if (i == 0) {
                sprintf(path, "levels/%s_tmp.pk", mapName);
            } else {
                sprintf(path, "levels/%s_tmp%d.pk", mapName, i);
            }
            if (!atn::FileExist(path)) {
                break;
            }
            fn_80470364(&mUnk998[i], path, 0, 1, 1);
        }
        if (map == 1 && atn::FileExist("levels/town_sp.pk")) {
            fn_80470364(&mUnk998[5], "levels/town_sp.pk", 0, 1, 1);
        }
        if (lbl_8087F420 != 0) {
            lbl_8087F420->SetLoading(0);
        }
    }

    char path[0x100];
    if (GetSceneFileName(path, map, sub, point)) {
        mUnk4C[0].VFunc01(path);
        if (map == 1 && Config::instance_->mLoadTownSubScript != 0) {
            std::string name("/game_scene/tw_subquest.gs");
            if (atn::FileExist(name.c_str()) && sub != 3) {
                mUnk4C[1].VFunc01(name.c_str());
            }
            name = "/game_scene/tw_hintnpc.gs";
            if (atn::FileExist(name.c_str())) {
                mUnk4C[2].VFunc01(name.c_str());
            }
        } else {
            for (unsigned int i = 1; i < 3; i++) {
                std::string name = atn::FileGetNameWithoutExtension(path);
                name += "_sub";
                name += fn_80393BEC(i + 1);
                name += ".gs";
                if (atn::FileExist(name.c_str())) {
                    mUnk4C[i].VFunc01(name.c_str());
                }
            }
        }
        std::string script(path);
        atn::FileChangeExtension(script, "sc");
        mEventScript = fn_80393610(this, script.c_str(), map, sub);
        mEventScript->SetTaskPause(1);
        std::string sound(path);
        atn::FileChangeExtension(sound, "envse");
        if (atn::FileExist(sound.c_str()) && EnvSeManager::instance_ != 0) {
            fn_8035F33C(EnvSeManager::instance_, sound.c_str());
        }
    }
    if (GetMessageFileName(path, map, sub, point)) {
        fn_803B3C10(&mUnk11C, path);
    }

    mMap = (MapTask*)MapTask::SetTask(this, map, sub, point);
    if (TownTask::instance_ != 0) {
        TownTask::instance_->mUnk128 = 1;
    }
    if (ColliAttrManager::instance_ != 0) {
        ColliAttrManager::instance_->CreateColliAttrListFromMapID(map, sub, point);
    }
    if (fn_803CE160(map, sub, point) && map == 1) {
        int scene = GameTask::instance_ != 0 ? GameTask::instance_->mSceneNo : 0;
        if (sub == 3) {
            fn_800C3094("GROUP_TWBGM004");
        } else if (0 <= scene && scene < 400000) {
            fn_800C3094("GROUP_TWBGM001");
        } else if (400000 <= scene && scene < 600000) {
            fn_800C3094("GROUP_TWBGM002");
        } else if (600000 <= scene) {
            fn_800C3094("GROUP_TWBGM003");
        }
    }
    mUnk144 = db::GetMapIdTableFromId(map, sub, point);
    if (mUnk144 != 0 && !fn_800C3118(mUnk144->mUnk68)) {
        fn_800C3094(mUnk144->mUnk68);
    }
    if (GameVoice::instance_ != 0 && lbl_8087F610 == 0) {
        if (map == 1) {
            GameVoice::instance_->mUnk10C = 2;
        } else {
            GameVoice::instance_->mUnk10C = 1;
        }
    }
    if (ArenaTask::IsArenaScene(map, sub, point)) {
        ArenaTask::SetTask(this);
    }
    if (GameTask::instance_ != 0 && SongManager::IsSongScene(map, sub, point)) {
        SongManager::SetTask(GameTask::instance_);
    }
    mUnk190.clear();
}

GameScene::~GameScene() {
    mUnk98.Destroy();
    mUnkA0.Destroy();
    mUnkAC.Destroy();
    if (EnvSeManager::instance_ != 0) {
        fn_8035E858(EnvSeManager::instance_);
    }
    int release = 1;
    if (IsQueriedTask() && mUnk144 != 0 && GameTask::instance_ != 0 && GameTask::instance_->mNextSceneInfo.mUnk2C != 0) {
        const MapIdTable* next = db::GetMapIdTableFromId(GameTask::instance_->mNextSceneInfo.mMapType,
                                                         GameTask::instance_->mNextSceneInfo.mMapId,
                                                         GameTask::instance_->mNextSceneInfo.mMapSubId);
        if (next != 0 && next->mMapType != 1 && strcmp(mUnk144->mUnk68, next->mUnk68) == 0) {
            release = 0;
        }
    }
    if (mUnk144 != 0 && release) {
        fn_800C317C();
    }
    fn_800C31EC();
    if (SongManager::instance_ != 0) {
        if (GameTask::instance_->mNextSceneInfo.mUnk2C == 0 ||
            !SongManager::IsSongScene(GameTask::instance_->mNextSceneInfo.mMapType,
                                      GameTask::instance_->mNextSceneInfo.mMapId,
                                      GameTask::instance_->mNextSceneInfo.mMapSubId)) {
            SongManager::instance_->DeleteTask();
        }
    }
    for (unsigned int i = 0; i < mUnkDC.size(); i++) {
        if (mUnkDC[i].mModel != 0) {
            delete mUnkDC[i].mModel;
            mUnkDC[i].mModel = 0;
        }
    }
    if (mUnk140 != 0 && GameBgm::instance_ != 0 && mUnk140->mBgmNo == GameBgm::instance_->GetNumber()) {
        GameBgm::instance_->ChangeBgm(0, 1.0f, 60, 1, 0);
        mUnk140 = 0;
    }
}

bool GameScene::Query() {
    if (mUnk48 == 0) {
        int loaded = 1;
        for (unsigned int i = 0; i < 3; i++) {
            if (mUnk4C[i].IsLoading()) {
                loaded = 0;
            }
        }
        if (!mEventScript->IsQueriedTask()) {
            loaded = 0;
        }
        if (EnvSeManager::instance_->IsLoading()) {
            loaded = 0;
        }
        if (loaded) {
            mUnk48++;
            for (unsigned int i = 0; i < 3; i++) {
                if (mUnk4C[i].GetBuffer() != 0 && mUnk4C[i].GetSize() != 0) {
                    unsigned int size = mUnk4C[i].GetSize();
                    LoadScene((const char*)mUnk4C[i].GetBuffer(), size, i);
                }
            }
            fn_803CAABC();
            for (unsigned int i = 0; i < 3; i++) {
                mUnk4C[i].Release();
            }
            atn::Vector3 position;
            atn::Vector3 rotation;
            fn_8036FE74(GameTask::instance_, &position, &rotation);
            if (TownTask::instance_ != 0) {
                fn_805B7B08(TownTask::instance_, position);
            }
            if (BattleTask::instance_ != 0) {
                BattleTask::instance_->fn_801027A4(PlayerManager::instance_->GetHead());
            }
            CrowdManager::SetTask(this, &mUnkD4, mUnk68);
            if (TownTask::instance_ == 0) {
                for (unsigned int i = 0; i < mUnk80.size(); i++) {
                    fn_803C0634(i);
                }
            }
            for (unsigned int i = 0; i < mUnk88.size(); i++) {
                fn_803C0C2C(i);
            }
            for (unsigned int i = 0; i < mUnk90.size(); i++) {
                fn_803C0938(i);
            }
            fn_803CA0F4();
            fn_803CA530();
            fn_803CA604();
            if (Config::instance_->mUnk158 != 0) {
                fn_8035E7CC(EnvSeManager::instance_);
            }
            atn::Vector3 listenerPosition = position;
            atn::Vector3 listenerRotation = rotation;
            listenerPosition.y += 1.0f;
            fn_800C7F08(&atn::SoundManager::instance_->mListener, listenerPosition, listenerRotation);
            if (TownTask::instance_ != 0) {
                fn_80470528(&mUnk998[5]);
            }
        }
    } else if (mUnk48 == 1 && IsChildTaskAllQueried() && !fn_803B3CA8(&mUnk11C) &&
               GameBgm::instance_->GetState() != 2) {
        for (unsigned int i = 0; i < mUnk180.size(); i++) {
            if (mUnk180[i] >= 0) {
                fn_8047E5DC(Event::Manager::s_Instance, mUnk180[i]);
            }
        }
        if (ArenaTask::instance_ != 0) {
            fn_80043A24(ArenaTask::instance_);
        }
        mUnk48++;
    } else if (mUnk48 == 2) {
        bool result = true;
        for (unsigned int i = 0; i < mUnk180.size(); i++) {
            if (mUnk180[i] >= 0 && !fn_8047F268(Event::Manager::s_Instance, mUnk180[i])) {
                result = false;
                break;
            }
        }
        for (unsigned int i = 0; i < mUnkDC.size(); i++) {
            if (mUnkDC[i].mModel->IsLoading()) {
                result = false;
                break;
            }
        }
        return result;
    }
    return false;
}

// Inlined in the three functions that make characters: does one of the scripts of the point need it now. The name is
// descriptive.
inline int IsNeededByScript(GameEventScript* script, const gs::NpcSetPoint& point, int a) {
    for (unsigned int i = 0; i < point.mUnk140.size(); i++) {
        const GameEventScript::Script* entry = fn_8039CC24(script, point.mUnk140[i]);
        if (entry != 0) {
            if ((a && fn_80398530(script, entry)) || (!a && fn_80398590(script, entry, 1))) {
                return 1;
            }
        }
    }
    return 0;
}

// Condition bits of a NpcSetPoint or a CharaPointGroup: bit 0 for the first game, bit 1 for the others. The name is
// descriptive.
inline int CheckBits(int bits) {
    if (bits != 0 && GameTask::instance_ != 0) {
        if (GameTask::instance_->mUnk5694 == 0) {
            return bits & 1;
        }
        return (bits >> 1) & 1;
    }
    return 1;
}

CharaTask* GameScene::fn_803C0634(int index) {
    int a = (mUnk80[index].mFlags & 0x800) == 0;
    if ((TownTask::instance_ == 0 || Config::instance_->mUnk188 == 0 ||
         IsNeededByScript(mEventScript, mUnk80[index], a)) &&
        CheckBits(mUnk80[index].mUnk13C)) {
        NpcTask* chara = NpcTask::SetTask(NpcManager::instance_, mUnk80[index].mCharaId);
        chara->AnalyzePointUserData(mUnk80[index].mUserData, this);
        chara->SetTaskPause(1);
        chara->mPosition = mUnk80[index].mPosition;
        chara->mRotation = atn::Vector3(0.0f, mUnk80[index].mRotationY, 0.0f);
        chara->mUnk1428 = 1;
        chara->mUnk58 = mUnk80[index].mId;
        chara->mAIData.mUnkE0_8000 = 1;
        if (Config::instance_->mUnk07C != 0) {
            chara->SetMindows(NpcManager::instance_->GetFolder());
        }
        if (mUnk80[index].mUnk28 > 0) {
            chara->mUnk510 = mUnk80[index].mUnk28 + 213;
        }
        chara->mUnk137C |= mUnk80[index].mFlags;
        if ((chara->mUnk137C & 0x100) == 0x100) {
            chara->fn_80176DFC(1, 1, 1);
        }
        if (mUnk9B0 != 0) {
            const GameSceneSaveData::CharaLoadInfo* info = mUnk9B0->mMap.fn_803BA0CC(1, mUnk80[index].mId);
            if (info != 0 && !info->mIsAlive) {
                chara->mUnk12A9_10 = 0;
                fn_8008B978(&chara->mModel, 1);
            }
        } else if ((chara->mUnk137C & 0x80) == 0x80) {
            chara->mUnk12A9_10 = 0;
            fn_8008B978(&chara->mModel, 1);
        }
        return chara;
    }
    return 0;
}

CharaTask* GameScene::fn_803C0938(int index) {
    int a = (mUnk90[index].mFlags & 0x800) == 0;
    if ((TownTask::instance_ == 0 || Config::instance_->mUnk188 == 0 ||
         IsNeededByScript(mEventScript, mUnk90[index], a)) &&
        CheckBits(mUnk90[index].mUnk13C)) {
        int charaId = mUnk90[index].mCharaId;
        if (charaId >= 199900 && charaId < 200000) {
            charaId = db::GetCharaIdFromPlayerType(Inventory::instance_->mUnk64A0[charaId % 100]);
        }
        PlayerTask* chara = PlayerTask::SetTask(PlayerManager::instance_, 3, charaId);
        chara->SetTaskPause(1);
        chara->mPosition = mUnk90[index].mPosition;
        chara->mRotation = atn::Vector3(0.0f, mUnk90[index].mRotationY, 0.0f);
        chara->mUnk58 = mUnk90[index].mId;
        chara->mAIData.mUnkE0_8000 = 1;
        if (BattleTask::instance_ != 0) {
            BattleTask::instance_->fn_801027A4(chara);
        }
        chara->SetMindows(PlayerManager::instance_->GetFolder());
        if (mUnk90[index].mUnk28 > 0) {
            chara->mUnk510 = mUnk90[index].mUnk28 + 213;
        }
        chara->mUnk137C |= mUnk90[index].mFlags;
        if (mUnk9B0 != 0) {
            const GameSceneSaveData::CharaLoadInfo* info = mUnk9B0->mMap.fn_803BA0CC(3, mUnk90[index].mId);
            if (info != 0 && !info->mIsAlive) {
                chara->mUnk12A9_10 = 0;
                fn_8008B978(&chara->mModel, 1);
            }
        } else if ((chara->mUnk137C & 0x80) == 0x80) {
            chara->mUnk12A9_10 = 0;
            fn_8008B978(&chara->mModel, 1);
        }
    }
    return 0;
}

CharaTask* GameScene::fn_803C0C2C(int index) {
    int a = (mUnk88[index].mFlags & 0x800) == 0;
    if ((TownTask::instance_ == 0 || Config::instance_->mUnk188 == 0 ||
         IsNeededByScript(mEventScript, mUnk88[index], a)) &&
        CheckBits(mUnk88[index].mUnk13C)) {
        EnemyTask* chara = EnemyTask::SetTask(EnemyManager::instance_, &mUnk88[index], 0);
        chara->AnalyzePointUserData(mUnk88[index].mUserData, this);
        chara->SetTaskPause(1);
        chara->mPosition = mUnk88[index].mPosition;
        chara->mRotation = atn::Vector3(0.0f, mUnk88[index].mRotationY, 0.0f);
        chara->mUnk58 = mUnk88[index].mId;
        if (mUnk88[index].mUnk140.size() == 0) {
            chara->fn_80154654(chara->mUnkC50, mUnk88[index].mUnk1C);
        }
        chara->mAIData.mUnkE0_8000 = 1;
        if (BattleTask::instance_ != 0) {
            BattleTask::instance_->fn_801027A4(chara);
        }
        if (Config::instance_->mUnk07C != 0) {
            chara->SetMindows(EnemyManager::instance_->GetFolder());
        }
        if (mUnk88[index].mUnk28 > 0) {
            chara->mUnk510 = mUnk88[index].mUnk28 + 213;
        }
        chara->mUnk137C |= mUnk88[index].mFlags;
        if ((chara->mUnk137C & 0x20) == 0x20) {
            chara->mUnk12A5_01 = 1;
        }
        if (mUnk9B0 != 0) {
            const GameSceneSaveData::CharaLoadInfo* info = mUnk9B0->mMap.fn_803BA0CC(2, mUnk88[index].mId);
            if (info != 0 && !info->mIsAlive) {
                chara->mUnk12A9_10 = 0;
                fn_8008B978(&chara->mModel, 1);
            }
        } else if ((chara->mUnk137C & 0x80) == 0x80) {
            chara->mUnk12A9_10 = 0;
            fn_8008B978(&chara->mModel, 1);
        }
        return chara;
    }
    return 0;
}

void GameScene::fn_803C0F48(int pointId) {
    for (unsigned int i = 0; i < 6; i++) {
        fn_80470528(&mUnk998[i]);
    }
    for (unsigned int i = 0; i < mPoints.size(); i++) {
        if (pointId == mPoints[i].mId) {
            PlayerManager::instance_->GetHead()->mPosition = mPoints[i].mPosition;
            atn::Vector3 rotation(0.0f, mPoints[i].mRotationY, 0.0f);
            PlayerManager::instance_->GetHead()->mRotation = rotation;
            atn::Matrix3x4 matrix = atn::RotMatrix('y', rotation.y);
            atn::Vector3 direction = matrix * atn::Vector3(0.0f, 0.0f, 1.0f);  // not used
            break;
        }
    }
    BattleTask::instance_->SetTaskPause(0);
    EnemyManager::instance_->VFunc05();
    NpcManager::instance_->VFunc05();
    fn_80016888(lbl_8087EE68);
    PlayerManager::instance_->VFunc05();
    GimmickManager::instance_->Start(0);
    mEventScript->SetTaskPause(0);
    fn_80394C68(mEventScript);
    CrowdManager::sInstance->SetPosition(PlayerManager::instance_->GetHead()->mPosition);
    fn_801EB078(CrowdManager::sInstance);
    CharaTask* player = PlayerManager::instance_->GetHead();
    if (player != 0) {
        fn_801546F4(player, 0, player->mPosition, 60.0f);
    }
    if (GameTask::instance_ != 0) {
        GameTask::instance_->mUnk5664 = 1;
        GameTask::instance_->fn_80376194(GameTask::instance_->fn_803761BC() && GameTask::instance_->fn_80375184());
    }
    fn_803CAABC();
}

atn::Vector3 GameScene::fn_803C11A4(int no) const {
    if (no <= 0) {
        return atn::Vector3(0.0f, 0.0f, 0.0f);
    }
    const gs::MovePoint& point = mUnk98[no - 1];
    float angle = 2.0f * (float)M_PI * RANDOM_RATE();
    float length = 0.9f * (point.mRadius * sinf(0.5f * ((float)M_PI * RANDOM_RATE())));
    atn::Vector3 result(point.mPosition.x + length * cosf(angle), point.mPosition.y,
                        point.mPosition.z + length * sinf(angle));
    return result;
}

atn::Vector3 GameScene::fn_803C1338(int no, const atn::Vector3& direction) const {
    const gs::MovePoint& point = mUnk98[no - 1];
    atn::Vector3 result(point.mPosition.x, point.mPosition.y, point.mPosition.z);
    atn::Vector3 offset;
    do {
        float angle = 2.0f * (float)M_PI * RANDOM_RATE();
        float length = 0.9f * (point.mRadius * sinf(0.5f * ((float)M_PI * RANDOM_RATE())));
        offset = atn::Vector3(length * cosf(angle), 0.0f, length * sinf(angle));
    } while (direction.fn_801A03E8(offset) < 0.0f);
    result += offset;
    return result;
}

int GameScene::fn_803C1560(const atn::Vector3& position, int a, int b, int c, float d, int e) const {
    // The four nearest points that fit.
    struct Candidate {
        Candidate() : mLength(1e16f), mHeight(1e16f), mNo(0) {}

        float mLength;           // +0x00
        float mHeight;           // +0x04
        int mNo;                 // +0x08
        atn::Vector3 mPosition;  // +0x0C
    };
    Candidate candidates[4];
    int farthest = 0;
    for (int i = 0; i < mUnk74; i++) {
        const gs::MovePoint& point = mUnk98[i];
        if (point.mUnk2C != 0 && (b <= 0 || point.mUnk20 == b) && point.mUnk28 == c && !(point.mRadius < d)) {
            float height = point.mPosition.y - position.y;
            float length = height * height + (point.mPosition - position).GetSquareLength();
            if (candidates[farthest].mLength > length) {
                candidates[farthest].mLength = length;
                candidates[farthest].mHeight = height;
                candidates[farthest].mNo = i + 1;
                candidates[farthest].mPosition = point.mPosition;
                farthest = 0;
                float max = candidates[0].mLength;
                for (int j = 1; j < 4; j++) {
                    if (candidates[j].mLength > max) {
                        max = candidates[j].mLength;
                        farthest = j;
                    }
                }
            }
        }
    }
    int result = 0;
    float nearest = 1e16f;
    atn::Vector3 offset(0.0f, 3.0f, 0.0f);
    for (int i = 0; i < 4; i++) {
        if (candidates[i].mNo != 0 && nearest > candidates[i].mLength) {
            if (e == 0 || !lbl_8087EE98->fn_8004ED34(0, position + offset, candidates[i].mPosition + offset,
                                                     a | 0x80000000, 0, 0)) {
                nearest = candidates[i].mLength;
                result = candidates[i].mNo;
            }
        }
    }
    if (result == 0) {
        result = candidates[0].mNo;
    }
    return result;
}

int GameScene::fn_803C17FC(int id) const {
    for (int i = 0; i < mUnk74; i++) {
        const gs::MovePoint& point = mUnk98[i];
        if (point.mId == id) {
            return i + 1;
        }
    }
    return 0;
}

int GameScene::fn_803C1840(int id) const {
    for (int i = 0; i < mUnkA8; i++) {
        const gs::HidePoint& point = mUnkAC[i];
        if (point.mId == id) {
            return i + 1;
        }
    }
    return 0;
}

const gs::AiArea* GameScene::fn_803C1884(int id) const {
    for (unsigned int i = 0; i < mUnkF4.size(); i++) {
        if (mUnkF4[i].mUnk2C == 0 && id == mUnkF4[i].mUnk24) {
            return &mUnkF4[i];
        }
    }
    return 0;
}

const gs::InteractionPointConnect* GameScene::fn_803C18DC(int kind, int id) const {
    for (unsigned int i = 0; i < mUnkCC.size(); i++) {
        const gs::InteractionPointConnect& connect = mUnkCC[i];
        const gs::InteractionPoint& from = mUnkC4[connect.mFrom];
        const gs::InteractionPoint& to = mUnkC4[connect.mTo];
        if (from.mKind == kind && to.mKind == kind && from.mId == id) {
            return &connect;
        }
    }
    return 0;
}

void GameScene::LoopExecute() {
    fn_803C1CAC();
    fn_803C1E3C();
    for (unsigned int i = 0; i < mUnkDC.size(); i++) {
        gs::ConstrainModel& model = mUnkDC[i];
        if (model.mMatrix != 0 && model.mVisible != 0) {
            atn::Matrix3x4 matrix = atn::EulerMatrix(model.mRotation);
            PSMTXConcat(model.mMatrix->m, matrix.m, matrix.m);
            model.mModel->fn_80316E38(matrix);
            model.mModel->fn_8000D430(atn::Model::MotionCallback());
        }
    }
}

void GameScene::fn_803C1CAC() {
    CharaTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    if (player == 0) {
        return;
    }
    for (unsigned int i = 0; i < mUnk10C.size(); i++) {
        gs::CameraBox& box = mUnk10C[i];
        box.mUnk54 = box.mCondition.Check() && box.mConditionSub.Check();
    }
    const gs::CameraBox* box = fn_803C2090(mUnk10C, player);
    if (box != 0) {
        if (box->mUnk24 != mMap->mUnk0E0) {
            mMap->fn_804A04AC(box->mUnk24, box->mUnk28, box->mUnk2C, (int)box);
        }
    } else if (mMap->mUnk0E0 != mMap->mUnk0E8) {
        mMap->fn_804A04AC(mMap->mUnk0E8, -1, -1, 0);
    }
}

void GameScene::fn_803C1E3C() {
    CharaTask* player = PlayerManager::instance_ != 0 ? PlayerManager::instance_->GetHead() : 0;
    if (player == 0) {
        return;
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->mUnk54E4 == 8) {
        return;
    }
    for (unsigned int i = 0; i < mUnk114.size(); i++) {
        gs::BgmBox& box = mUnk114[i];
        box.mUnk4C = box.mCondition.Check() && box.mConditionSub.Check();
    }
    if (GameBgm::instance_ == 0) {
        return;
    }
    const gs::BgmBox* box = fn_803CCDAC(mUnk114, player);
    if (box != 0) {
        if (box != mUnk140 && box->mBgmNo != GameBgm::instance_->GetNumber()) {
            GameBgm::instance_->ChangeBgm(box->mBgmNo, box->mVolume, box->mFrame, 1, 0);
        }
    } else if (mUnk140 != 0 && mUnk140->mBgmNo == GameBgm::instance_->GetNumber()) {
        GameBgm::instance_->ChangeBgm(0, 1.0f, 60, 1, 0);
    }
    mUnk140 = box;
}

const gs::CameraBox* GameScene::fn_803C2048(const CharaTask* chara) {
    const gs::CameraBox* box = fn_803C2090(mUnk10C, chara);
    if (box != 0 && (box->mUnk2C == 1 || box->mUnk2C == 2)) {
        return box;
    }
    return 0;
}

const gs::CameraBox* GameScene::fn_803C2090(const atn::SimpleArray<gs::CameraBox>& list, const CharaTask* chara) {
    if (chara == 0) {
        return 0;
    }
    const gs::CameraBox* result = 0;
    float min = 1e16f;
    for (unsigned int i = 0; i < list.size(); i++) {
        const gs::CameraBox& box = list[i];
        if (box.mUnk54 != 0) {
            atn::ColliBoxBound bound;
            bound.mMatrix = atn::RotMatrix('y', box.mRotationY);
            atn::Vector3 center = box.mPosition;
            center.y += box.mSize.y;
            bound.mMatrix.SetTranslation(center);
            bound.mHalfSize = box.mSize;
            atn::Sphere sphere;
            sphere.mCenter = chara->mPosition;
            sphere.mCenter.y += chara->mUnk5B0;
            sphere.mRadius = 0.0f;
            if (atn::fn_80051CD8(sphere, bound)) {
                float size = box.mSize.GetSquareLength();
                if (size < min) {
                    min = size;
                    result = &box;
                }
            }
        }
    }
    return result;
}

// Is the shape in the view of the camera. Inlined in GameScene::Draw, the names are descriptive.
static int IsSphereVisible(const atn::Frustum& frustum, const atn::Vector3& center, float radius) {
    static atn::Sphere sphere;
    sphere.mCenter = center;
    sphere.mRadius = radius;
    return fn_8004FF58(&frustum, sphere);
}

static int IsSegmentVisible(const atn::Frustum& frustum, const atn::Vector3& start, const atn::Vector3& end) {
    static atn::ColliSegment segment;
    segment.mStart = start;
    segment.mEnd = end;
    return fn_800502A8(&frustum, segment);
}

void GameScene::Draw() {
    Config::SceneConfig config = Config::instance_->mScene;
    if (config.mEnabled != 0) {
        const atn::Camera& camera = atn::RenderManager::instance_->mCamera;
        const atn::Frustum& frustum = camera.mFrustum;
        float limit = 250000.0f;
        if (config.mAttentionPoint != 0) {
            for (unsigned int i = 0; i < mUnkFC.size(); i++) {
                if (mUnkFC[i].mEnable != 0 &&
                    (mUnkFC[i].mPosition - camera.mPosition).GetSquareLength() < limit &&
                    IsSphereVisible(frustum, mUnkFC[i].mPosition, mUnkFC[i].mRadius)) {
                    atn::DrawHelper::instance_->DrawLineSphere(mUnkFC[i].mPosition, mUnkFC[i].mRadius, 0.0f, 0xFF00FF00);
                }
            }
        }
        if (config.mWarpPoint != 0) {
            for (unsigned int i = 0; i < mPoints.size(); i++) {
                if (mPoints[i].mUnk24 != 0 && IsSphereVisible(frustum, mPoints[i].mPosition, 5.0f)) {
                    fn_80062F7C(atn::DrawHelper::instance_, 10, mPoints[i].mPosition.x, mPoints[i].mPosition.y,
                                mPoints[i].mPosition.z, 0.0f, 5.0f, 3.0f, mPoints[i].mRotationY, 0xFFFF8000);
                }
            }
        }
        if (config.mEventBox != 0) {
            for (unsigned int i = 0; i < mUnkE4.size(); i++) {
                atn::Matrix3x4 matrix = atn::RotMatrix('y', mUnkE4[i].mRotationY);
                atn::Vector3 position = mUnkE4[i].mPosition;
                atn::Vector3 size = mUnkE4[i].mSize;
                position.y += size.y;
                int no = i;
                if (mUnkE4[i].mParent >= 0) {
                    no = mUnkE4[i].mParent;
                }
                if (IsSphereVisible(frustum, position, size.fn_8000D3A4())) {
                    int enabled = mEventScript->mUnkFC[no].mUnk00 >= 0;
                    fn_800629F0(atn::DrawHelper::instance_, position, size, 0.0f, enabled ? 0xFF0080FF : 0xFF00407F,
                                matrix);
                    if (mUnkE4[i].mUnk40 != 0) {
                        atn::Vector3 start(0.0f, 0.0f, size.z);
                        atn::Vector3 end(0.0f, 0.0f, -size.z);
                        start.fn_80011410(matrix);
                        end.fn_80011410(matrix);
                        start.y += size.y;
                        end.y += size.y;
                        fn_800638B0(atn::DrawHelper::instance_, start + position, end + position, 0.0f, -1.0f,
                                    enabled ? 0x770080FF : 0x7700407F);
                    }
                }
            }
        }
        if (config.mEventSphere != 0) {
            for (unsigned int i = 0; i < mUnkEC.size(); i++) {
                int no = i;
                if (mUnkEC[i].mParent >= 0) {
                    no = mUnkEC[i].mParent;
                }
                if (IsSphereVisible(frustum, mUnkEC[i].mPosition, mUnkEC[i].mRadius)) {
                    unsigned int color = mEventScript->mUnk10C[no].mUnk00 >= 0 ? 0xFF0080FF : 0xFF00407F;
                    atn::DrawHelper::instance_->DrawLineSphere(mUnkEC[i].mPosition, mUnkEC[i].mRadius, 0.0f, color);
                }
            }
        }
        const unsigned int colors[3] = {0xFFA55757, 0xFF5B7F00, 0xFFB79900};
        if (config.mMovePoint != 0) {
            for (unsigned int i = 0; i < mUnk98.size(); i++) {
                if (mUnk98[i].mUnk2C != 0 &&
                    (mUnk98[i].mPosition - camera.mPosition).GetSquareLength() < limit &&
                    IsSphereVisible(frustum, mUnk98[i].mPosition, mUnk98[i].mRadius)) {
                    unsigned int color = 0xFF0000FF;
                    if (config.mAIArea != 0 && mUnk98[i].mUnk20 > 0) {
                        color = colors[mUnk98[i].mUnk20 % 3];
                    }
                    fn_80063200(atn::DrawHelper::instance_, 12, mUnk98[i].mPosition.x, mUnk98[i].mPosition.y + 0.2f,
                                mUnk98[i].mPosition.z, 0.0f, mUnk98[i].mRadius, color);
                }
            }
            for (unsigned int i = 0; i < mUnkA0.size(); i++) {
                for (unsigned int j = 0; j < mUnkA0[i].mUnk00; j++) {
                    int from = mUnk98[i].mUnk20;
                    int to = mUnk98[j].mUnk20;
                    unsigned int color = 0xFF0000FF;
                    if (config.mAIArea != 0 && from > 0 && to > 0 && from == to) {
                        color = colors[from % 3];
                    }
                    if (mUnkA0[i].fn_803CD958(j) == j + 1 &&
                        IsSegmentVisible(frustum, mUnk98[i].mPosition, mUnk98[j].mPosition)) {
                        atn::Vector3 start = mUnk98[i].mPosition;
                        atn::Vector3 end = mUnk98[j].mPosition;
                        start.y += 1.0f;
                        end.y += 1.0f;
                        if ((start - camera.mPosition).GetSquareLength() < limit &&
                            (end - camera.mPosition).GetSquareLength() < limit) {
                            atn::DrawHelper::instance_->DrawLine(start, end, 0.0f, color);
                        }
                    }
                }
            }
        }
        if (config.mHidePoint != 0) {
            for (unsigned int i = 0; i < mUnkAC.size(); i++) {
                if (mUnkAC[i].mUnk38 != 0 &&
                    (mUnkAC[i].mPosition - camera.mPosition).GetSquareLength() < limit &&
                    IsSphereVisible(frustum, mUnkAC[i].mPosition, 3.0f)) {
                    fn_80063200(atn::DrawHelper::instance_, 8, mUnkAC[i].mPosition.x, mUnkAC[i].mPosition.y + 1.0f,
                                mUnkAC[i].mPosition.z, 0.0f, 3.0f, 0xFFFF00FF);
                }
            }
            for (unsigned int i = 0; i < mUnkB4.size(); i++) {
                const gs::HidePointConnectCenter& connect = mUnkB4[i];
                if (connect.mUnk08 != 0 &&
                    IsSegmentVisible(frustum, mUnkAC[connect.mFrom].mPosition, mUnkAC[connect.mTo].mPosition)) {
                    atn::Vector3 start = mUnkAC[connect.mFrom].mPosition;
                    atn::Vector3 end = mUnkAC[connect.mTo].mPosition;
                    start.y += 1.0f;
                    end.y += 1.0f;
                    if ((start - camera.mPosition).GetSquareLength() < limit &&
                        (end - camera.mPosition).GetSquareLength() < limit) {
                        atn::DrawHelper::instance_->DrawLine(start, end, 0.0f, 0xFFFF00FF);
                    }
                }
            }
            for (unsigned int i = 0; i < mUnkBC.size(); i++) {
                const gs::HidePointConnect& connect = mUnkBC[i];
                if (connect.mUnk08 != 0 &&
                    IsSegmentVisible(frustum, mUnkAC[connect.mFrom].mPosition, mUnkAC[connect.mTo].mPosition)) {
                    atn::Vector3 start = mUnkAC[connect.mFrom].mPosition;
                    atn::Vector3 end = mUnkAC[connect.mTo].mPosition;
                    start.y += 1.0f;
                    end.y += 1.0f;
                    if ((start - camera.mPosition).GetSquareLength() < limit &&
                        (end - camera.mPosition).GetSquareLength() < limit) {
                        atn::DrawHelper::instance_->DrawLine(start, end, 0.0f, 0xFF00FF00);
                    }
                }
            }
        }
        if (config.mInteractionPoint != 0) {
            for (unsigned int i = 0; i < mUnkC4.size(); i++) {
                if (mUnkC4[i].mUnk2C != 0 &&
                    (mUnkC4[i].mPosition - camera.mPosition).GetSquareLength() < limit &&
                    IsSphereVisible(frustum, mUnkC4[i].mPosition, 3.0f)) {
                    fn_80063200(atn::DrawHelper::instance_, 8, mUnkC4[i].mPosition.x, mUnkC4[i].mPosition.y + 1.0f,
                                mUnkC4[i].mPosition.z, 0.0f, 3.0f, 0xFF804000);
                }
            }
            for (unsigned int i = 0; i < mUnkCC.size(); i++) {
                const gs::InteractionPointConnect& connect = mUnkCC[i];
                if (mUnkC4[connect.mFrom].mUnk2C != 0 &&
                    IsSegmentVisible(frustum, mUnkC4[connect.mFrom].mPosition, mUnkC4[connect.mTo].mPosition)) {
                    atn::Vector3 start = mUnkC4[connect.mFrom].mPosition;
                    atn::Vector3 end = mUnkC4[connect.mTo].mPosition;
                    start.y += 1.0f;
                    end.y += 1.0f;
                    if ((start - camera.mPosition).GetSquareLength() < limit &&
                        (end - camera.mPosition).GetSquareLength() < limit) {
                        atn::DrawHelper::instance_->DrawLine(start, end, 0.0f, 0xFF804000);
                    }
                }
            }
        }
        if (config.mAIArea != 0) {
            for (unsigned int i = 0; i < mUnkF4.size(); i++) {
                atn::Matrix3x4 matrix = atn::RotMatrix('y', mUnkF4[i].mRotationY);
                atn::Vector3 position = mUnkF4[i].mPosition;
                position.y += mUnkF4[i].mSize.y;
                unsigned int color = colors[mUnkF4[i].mUnk24 % 3];
                if (mUnkF4[i].mUnk2C != 0) {
                    color = 0xFFAFFF00;
                }
                if (IsSphereVisible(frustum, position, mUnkF4[i].mSize.fn_8000D3A4())) {
                    fn_800629F0(atn::DrawHelper::instance_, position, mUnkF4[i].mSize, 0.0f, color, matrix);
                }
            }
        }
        if (config.mGimmick != 0) {
            for (unsigned int i = 0; i < mUnk104.size(); i++) {
                if (mUnk104[i].mUnk7C != 0 &&
                    (mUnk104[i].mPosition - camera.mPosition).GetSquareLength() < limit &&
                    IsSphereVisible(frustum, mUnk104[i].mPosition, 5.0f)) {
                    fn_80062F7C(atn::DrawHelper::instance_, 12, mUnk104[i].mPosition.x, mUnk104[i].mPosition.y,
                                mUnk104[i].mPosition.z, 0.0f, 5.0f, 3.0f, mUnk104[i].mRotationY, 0xFF8000FF);
                }
            }
        }
        if (config.mCameraBox != 0) {
            for (unsigned int i = 0; i < mUnk10C.size(); i++) {
                if (mUnk10C[i].mUnk54 != 0) {
                    atn::Matrix3x4 matrix = atn::RotMatrix('y', mUnk10C[i].mRotationY);
                    atn::Vector3 position = mUnk10C[i].mPosition;
                    position.y += mUnk10C[i].mSize.y;
                    if (IsSphereVisible(frustum, position, mUnk10C[i].mSize.fn_8000D3A4())) {
                        fn_800629F0(atn::DrawHelper::instance_, position, mUnk10C[i].mSize, 0.0f, 0xFFFF8000, matrix);
                    }
                }
            }
        }
        if (config.mBgmBox != 0) {
            for (unsigned int i = 0; i < mUnk114.size(); i++) {
                if (mUnk114[i].mUnk4C != 0) {
                    atn::Matrix3x4 matrix = atn::RotMatrix('y', mUnk114[i].mRotationY);
                    atn::Vector3 position = mUnk114[i].mPosition;
                    position.y += mUnk114[i].mSize.y;
                    if (IsSphereVisible(frustum, position, mUnk114[i].mSize.fn_8000D3A4())) {
                        fn_800629F0(atn::DrawHelper::instance_, position, mUnk114[i].mSize, 0.0f, 0xFF80FF00, matrix);
                    }
                }
            }
        }
    }
    for (unsigned int i = 0; i < mUnkDC.size(); i++) {
        const gs::ConstrainModel& model = mUnkDC[i];
        if (model.mVisible != 0 && model.mTask != 0 && !model.mTask->IsFreezeTask() && model.mMatrix != 0) {
            model.mModel->DrawRegister();
        }
    }
}

void GameScene::fn_803C3724(gs::BaseLocation& location, atn::Csv& csv) {
    location.mId = atoi(csv.GetNextCell());
    location.mPosition.x = atn::atof(csv.GetNextCell());
    location.mPosition.y = atn::atof(csv.GetNextCell());
    location.mPosition.z = atn::atof(csv.GetNextCell());
}

void GameScene::fn_803C3798(gs::PointCondition& condition, atn::Csv& csv) {
    condition.mEnabled = atoi(csv.GetNextCell());
    condition.mType = atoi(csv.GetNextCell());
    condition.mFlagNo = atoi(csv.GetNextCell());
    condition.mValue = atoi(csv.GetNextCell());
}

void GameScene::fn_803C380C(gs::PointConditionSub& condition, atn::Csv& csv) {
    condition.mEnabled = atoi(csv.GetNextCell());
    condition.mStart = atoi(csv.GetNextCell());
    condition.mEnd = atoi(csv.GetNextCell());
    if (condition.mStart < 0 || condition.mEnd <= 0 || condition.mStart > condition.mEnd) {
        condition.mEnabled = 0;
    }
}

typedef boost::tokenizer<boost::char_separator<char> > Tokenizer;

// Matrix that LoadScene fills with the connections of the points. The names are descriptive.
template <typename T>
class ConnectMatrix {
public:
    ConnectMatrix() : mData(0), mRows(0), mColumns(0) {}
    ~ConnectMatrix() {
        if (mData != 0) {
            delete[] mData;
        }
    }

    void Create(int rows, int columns) {
        if (mData != 0) {
            delete[] mData;
        }
        mRows = rows;
        mColumns = columns;
        mData = new (MEMORY_TAG_0, "", "", 0) T[rows * columns];
    }

    T* operator[](int row) { return &mData[row * mColumns]; }

private:
    T* mData;      // +0x00
    int mRows;     // +0x04
    int mColumns;  // +0x08
};

// Index of the element with the id, -1 if there is none. 0x803C5FE4 and 0x803C6028; the name is descriptive.
template <typename T>
int FindIndex(const atn::SimpleArray<T>& list, int id) {
    for (unsigned int i = 0; i < list.size(); i++) {
        if (id == list[i].mId) {
            return i;
        }
    }
    return -1;
}

template <typename T>
T* GameScene::FindById(atn::SimpleArray<T>& points, int id) {
    for (unsigned int i = 0; i < points.size(); i++) {
        if (id == points[i].mId) {
            return &points[i];
        }
    }
    return 0;
}

void GameScene::LoadScene(const char* text, unsigned int size, int no) {
    atn::Csv csv(text, size);
    std::string word;
    int version = 0;
    unsigned int eventBox = 0;
    unsigned int eventSphere = 0;
    do {
        word = csv.GetNextCell();
        if (word == "begin") {
            word = csv.GetNextCell();
            if (word == "Header" && no <= 0) {
                while (csv.NextLine()) {
                    word = csv.GetNextCell();
                    if (word == "end") {
                        break;
                    }
                    if (word == "Version") {
                        version = atoi(csv.GetNextCell());
                    }
                }
            } else if (word == "MainSetting") {
                while (csv.NextLine()) {
                    word = csv.GetNextCell();
                    if (word == "end") {
                        break;
                    }
                    if (word == "NpcNum" && no <= 0) {
                        mUnk68 = atoi(csv.GetNextCell());
                    } else if (word == "EnemyNum" && no <= 0) {
                        mUnk6C = atoi(csv.GetNextCell());
                    } else if (word == "PlayerStartPoint" && no <= 0) {
                        mDefaultPointId = atoi(csv.GetNextCell());
                    } else if (word == "NpcAiNum" && no <= 0) {
                        mUnkD4.Create(atoi(csv.GetNextCell()), MEMORY_TAG_3, "NpcAi");
                        for (unsigned int i = 0; i < mUnkD4.size(); i++) {
                            if (!csv.NextLine()) {
                                break;
                            }
                            word = csv.GetNextCell();
                            if (word[0] == ';') {
                                i--;
                                continue;
                            }
                            mUnkD4[i].mUnk04 = atoi(csv.GetNextCell());
                            mUnkD4[i].mNum = atoi(csv.GetNextCell());
                            mUnkD4[i].mUnk10 = atn::atof(csv.GetNextCell());
                            mUnkD4[i].mId = atoi(csv.GetNextCell());
                            mUnkD4[i].mCharaId = atoi(csv.GetNextCell());
                            mUnkD4[i].mUnk18 = atoi(csv.GetNextCell());
                            mUnkD4[i].mUnk1C = atoi(csv.GetNextCell());
                        }
                    } else if (word == "ConstrainModelNum") {
                        unsigned int index = 0;
                        if (mUnkDC.GetData() == 0) {
                            mUnkDC.Create(atoi(csv.GetNextCell()), MEMORY_TAG_3, "SceneCosntrainModel");
                        } else {
                            index = mUnkDC.size();
                            mUnkDC.Resize(index + atoi(csv.GetNextCell()), MEMORY_TAG_3, "SceneCosntrainModel");
                        }
                        for (; index < mUnkDC.size(); index++) {
                            if (!csv.NextLine()) {
                                break;
                            }
                            word = csv.GetNextCell();
                            if (word[0] == ';') {
                                index--;
                                continue;
                            }
                            mUnkDC[index].mId = atoi(word.c_str());
                            mUnkDC[index].mModel = new (MEMORY_TAG_12, "", "", 0) atn::Model(0x100, 0x20);
                            mUnkDC[index].mModel->LoadRequest(csv.GetNextCell(), 0);
                        }
                    }
                }

            } else if (word == "WarpPoint") {
                word = csv.GetNextCell();
                unsigned int base = 0;
                if (mPoints.GetData() == 0) {
                    mPoints.Create(atoi(word.c_str()), MEMORY_TAG_3, "SceneWarpPoint");
                } else {
                    base = mPoints.size();
                    mPoints.Resize(base + atoi(word.c_str()), MEMORY_TAG_3, "SceenWarpPoint");
                }
                unsigned int index = base;
                while (csv.NextLine()) {
                    word = csv.GetNextCell();
                    if (word == "end") {
                        break;
                    }
                    if (word[0] == ';') {
                        continue;
                    }
                    mPoints[index].mUnk10 = base + atoi(word.c_str());
                    fn_803C3724(mPoints[index], csv);
                    mPoints[index].mRotationY = atn::atof(csv.GetNextCell());
                    fn_803C380C(mPoints[index].mCondition, csv);
                    mPoints[index].mUnk24 = 1;
                    index++;
                }
            } else if (word == "NpcSetPoint") {
                LoadCharaPoint(mUnk80, csv, no);
            } else if (word == "EnemySetPoint") {
                LoadCharaPoint(mUnk88, csv, no);
            } else if (word == "FriendSetPoint") {
                LoadCharaPoint(mUnk90, csv, no);
            } else if (word == "MovePoint" && no <= 0) {
                word = csv.GetNextCell();
                mUnk74 = atoi(word.c_str());
                mUnk98.Create(mUnk74, MEMORY_TAG_3, "SceneMovePoint");
                unsigned int index = 0;
                while (csv.NextLine()) {
                    word = csv.GetNextCell();
                    if (word == "end") {
                        break;
                    }
                    if (word[0] == ';') {
                        continue;
                    }
                    mUnk98[index].mUnk10 = atoi(word.c_str());
                    fn_803C3724(mUnk98[index], csv);
                    mUnk98[index].mRadius = atn::atof(csv.GetNextCell());
                    mUnk98[index].mUnk18 = atoi(csv.GetNextCell());
                    mUnk98[index].mUnk1C = atoi(csv.GetNextCell());
                    mUnk98[index].mUnk20 = atoi(csv.GetNextCell());
                    gs::PointCondition condition;  // not used
                    fn_803C3798(condition, csv);
                    mUnk98[index].mUnk2C = 1;
                    mUnk98[index].mUnk24 = atoi(csv.GetNextCell());
                    mUnk98[index].mUnk28 = atoi(csv.GetNextCell());
                    index++;
                }
            } else if (word == "HidePoint" && no <= 0) {
                word = csv.GetNextCell();
                mUnkA8 = atoi(word.c_str());
                mUnkAC.Create(mUnkA8, MEMORY_TAG_3, "SceneHidePoint");
                unsigned int index = 0;
                while (csv.NextLine()) {
                    word = csv.GetNextCell();
                    if (word == "end") {
                        break;
                    }
                    if (word[0] == ';') {
                        continue;
                    }
                    mUnkAC[index].mUnk10 = atoi(word.c_str());
                    fn_803C3724(mUnkAC[index], csv);
                    mUnkAC[index].mUnk14 = atoi(csv.GetNextCell());
                    mUnkAC[index].mUnk18 = atoi(csv.GetNextCell());
                    mUnkAC[index].mUnk1C = atoi(csv.GetNextCell());
                    fn_803C3798(mUnkAC[index].mCondition, csv);
                    mUnkAC[index].mUnk38 = 1;
                    mUnkAC[index].mUnk20 = atoi(csv.GetNextCell());
                    mUnkAC[index].mUnk24 = atoi(csv.GetNextCell());
                    mUnkAC[index].mUnk3C = 0;
                    index++;
                }
            } else if (word == "InteractionPoint" && no <= 0) {
                mUnkC4.Create(atoi(csv.GetNextCell()), MEMORY_TAG_3, "SceneInteractPoint");
                unsigned int index = 0;
                while (csv.NextLine()) {
                    word = csv.GetNextCell();
                    if (word == "end") {
                        break;
                    }
                    if (word[0] == ';') {
                        continue;
                    }
                    mUnkC4[index].mUnk10 = atoi(word.c_str());
                    fn_803C3724(mUnkC4[index], csv);
                    mUnkC4[index].mKind = atoi(csv.GetNextCell());
                    fn_803C3798(mUnkC4[index].mCondition, csv);
                    mUnkC4[index].mUnk18 = atoi(csv.GetNextCell());
                    mUnkC4[index].mUnk2C = 1;
                    index++;
                }
            } else if (word == "AttentionPoint") {
                unsigned int base = 0;
                if (mUnkFC.GetData() == 0) {
                    mUnkFC.Create(atoi(csv.GetNextCell()), MEMORY_TAG_3, "SceneAttentionPoint");
                } else {
                    base = mUnkFC.size();
                    mUnkFC.Resize(base + atoi(csv.GetNextCell()), MEMORY_TAG_3, "SceneAttentionPoint");
                }
                unsigned int index = base;
                while (csv.NextLine()) {
                    word = csv.GetNextCell();
                    if (word == "end") {
                        break;
                    }
                    if (word[0] == ';') {
                        continue;
                    }
                    mUnkFC[index].mUnk10 = base + atoi(word.c_str());
                    fn_803C3724(mUnkFC[index], csv);
                    mUnkFC[index].mRadius = atn::atof(csv.GetNextCell());
                    mUnkFC[index].mPriority = atoi(csv.GetNextCell());
                    fn_803C3798(mUnkFC[index].mCondition, csv);
                    mUnkFC[index].mLinkId = atoi(csv.GetNextCell());
                    fn_803C380C(mUnkFC[index].mConditionSub, csv);
                    mUnkFC[index].mEnable = 1;
                    index++;
                }
            } else if (word == "EventBox") {
                eventBox = 0;
                if (mUnkE4.GetData() == 0) {
                    mUnkE4.Create(atoi(csv.GetNextCell()), MEMORY_TAG_3, "SceneEventBox");
                } else {
                    eventBox = mUnkE4.size();
                    mUnkE4.Resize(eventBox + atoi(csv.GetNextCell()), MEMORY_TAG_3, "SceneEventBox");
                }
                unsigned int index = eventBox;
                while (csv.NextLine()) {
                    word = csv.GetNextCell();
                    if (word == "end") {
                        break;
                    }
                    if (word[0] == ';') {
                        continue;
                    }
                    gs::EventBox& box = mUnkE4[index];
                    box.mUnk10 = eventBox + atoi(word.c_str());
                    fn_803C3724(box, csv);
                    box.mRotationY = atn::atof(csv.GetNextCell());
                    csv.GetNextCell();
                    box.mSize.x = atn::atof(csv.GetNextCell());
                    box.mSize.y = atn::atof(csv.GetNextCell());
                    box.mSize.z = atn::atof(csv.GetNextCell());
                    std::string list(csv.GetNextCell());
                    std::vector<int> scripts;
                    Tokenizer tokens(list, boost::char_separator<char>(":"));
                    for (Tokenizer::iterator it = tokens.begin(); it != tokens.end(); ++it) {
                        scripts.push_back(atoi(it->c_str()));
                    }
                    box.mScript.Create(scripts.size(), MEMORY_TAG_3, "SceneScript");
                    for (unsigned int i = 0; i < scripts.size(); i++) {
                        if (no > 0) {
                            scripts[i] += no * 10000;
                        }
                        box.mScript[i] = scripts[i];
                    }
                    box.mParent = atoi(csv.GetNextCell());
                    box.mUnk30 = atoi(csv.GetNextCell()) == 1;
                    box.mUnk38 = atoi(csv.GetNextCell());
                    box.mUnk3C = atoi(csv.GetNextCell());
                    box.mUnk34 = atoi(csv.GetNextCell());
                    box.mUnk40 = atoi(csv.GetNextCell());
                    box.mUnk44 = atoi(csv.GetNextCell());
                    index++;
                }
            } else if (word == "EventSphere") {
                eventSphere = 0;
                if (mUnkEC.GetData() == 0) {
                    mUnkEC.Create(atoi(csv.GetNextCell()), MEMORY_TAG_3, "SceneEventSphere");
                } else {
                    eventSphere = mUnkEC.size();
                    mUnkEC.Resize(eventSphere + atoi(csv.GetNextCell()), MEMORY_TAG_3, "SceneEventSphere");
                }
                unsigned int index = eventSphere;
                while (csv.NextLine()) {
                    word = csv.GetNextCell();
                    if (word == "end") {
                        break;
                    }
                    if (word[0] == ';') {
                        continue;
                    }
                    gs::EventSphere& sphere = mUnkEC[index];
                    sphere.mUnk10 = eventSphere + atoi(word.c_str());
                    fn_803C3724(sphere, csv);
                    sphere.mRadius = atn::atof(csv.GetNextCell());
                    csv.GetNextCell();
                    std::string list(csv.GetNextCell());
                    std::vector<int> scripts;
                    Tokenizer tokens(list, boost::char_separator<char>(":"));
                    for (Tokenizer::iterator it = tokens.begin(); it != tokens.end(); ++it) {
                        scripts.push_back(atoi(it->c_str()));
                    }
                    sphere.mScript.Create(scripts.size(), MEMORY_TAG_3, "SceneScript");
                    for (unsigned int i = 0; i < scripts.size(); i++) {
                        if (no > 0) {
                            scripts[i] += no * 10000;
                        }
                        sphere.mScript[i] = scripts[i];
                    }
                    sphere.mParent = atoi(csv.GetNextCell());
                    csv.GetNextCell();
                    csv.GetNextCell();
                    sphere.mUnk24 = atoi(csv.GetNextCell());
                    index++;
                }
            } else if (word == "AiArea" && no <= 0) {
                mUnkF4.Create(atoi(csv.GetNextCell()), MEMORY_TAG_3, "SceneAiArea");
                unsigned int index = 0;
                while (csv.NextLine()) {
                    word = csv.GetNextCell();
                    if (word == "end") {
                        break;
                    }
                    if (word[0] == ';') {
                        continue;
                    }
                    mUnkF4[index].mUnk10 = atoi(word.c_str());
                    fn_803C3724(mUnkF4[index], csv);
                    mUnkF4[index].mRotationY = atn::atof(csv.GetNextCell());
                    csv.GetNextCell();
                    mUnkF4[index].mSize.x = atn::atof(csv.GetNextCell());
                    mUnkF4[index].mSize.y = atn::atof(csv.GetNextCell());
                    mUnkF4[index].mSize.z = atn::atof(csv.GetNextCell());
                    mUnkF4[index].mUnk24 = atoi(csv.GetNextCell());
                    mUnkF4[index].mUnk28 = atoi(csv.GetNextCell());
                    mUnkF4[index].mUnk2C = atoi(csv.GetNextCell()) == 1;
                    index++;
                }
            } else if (word == "MovePointGroup") {
                LoadPointGroup(mUnk158, mUnk98, csv);
            } else if (word == "HidePointGroup") {
                LoadPointGroup(mUnk160, mUnkAC, csv);
            } else if (word == "WarpPointGroup") {
                LoadPointGroup(mUnk168, mPoints, csv);
            } else if (word == "NpcGroup") {
                // The groups of the npcs are not used.
            } else if (word == "EnemyGroup") {
                LoadCharaPointGroup(mUnk178, mUnk88, csv);
            } else if (word == "FriendGroup") {
                LoadCharaPointGroup(mUnk170, mUnk90, csv);
            } else if (word == "Gimmick") {
                word = csv.GetNextCell();
                unsigned int base = 0;
                if (mUnk104.GetData() == 0) {
                    mUnk104.Create(atoi(word.c_str()), MEMORY_TAG_3, "SceneGimmick");
                } else {
                    base = mUnk104.size();
                    mUnk104.Resize(base + atoi(word.c_str()), MEMORY_TAG_3, "SceneGimmick");
                }
                unsigned int index = base;
                while (csv.NextLine()) {
                    word = csv.GetNextCell();
                    if (word == "end") {
                        break;
                    }
                    if (word[0] == ';') {
                        continue;
                    }
                    mUnk104[index].mUnk10 = base + atoi(word.c_str());
                    fn_803C3724(mUnk104[index], csv);
                    mUnk104[index].mRotationY = atn::atof(csv.GetNextCell());
                    csv.GetNextCell();
                    mUnk104[index].mGimmickId = atoi(csv.GetNextCell());
                    mUnk104[index].mNo = atoi(csv.GetNextCell());
                    for (int i = 0; i < 8; i++) {
                        mUnk104[index].mIntParams[i] = atoi(csv.GetNextCell());
                    }
                    for (int i = 0; i < 8; i++) {
                        mUnk104[index].mFloatParams[i] = atn::atof(csv.GetNextCell());
                    }
                    fn_803C3798(mUnk104[index].mCondition, csv);
                    fn_803C380C(mUnk104[index].mConditionSub, csv);
                    mUnk104[index].mUnk7C = 1;
                    index++;
                }
            } else if (word == "CameraBox") {
                word = csv.GetNextCell();
                unsigned int base = 0;
                if (mUnk10C.GetData() == 0) {
                    mUnk10C.Create(atoi(word.c_str()), MEMORY_TAG_3, "SceneCameraBox");
                } else {
                    base = mUnk10C.size();
                    mUnk10C.Resize(base + atoi(word.c_str()), MEMORY_TAG_3, "SceneCameraBox");
                }
                unsigned int index = base;
                while (csv.NextLine()) {
                    word = csv.GetNextCell();
                    if (word == "end") {
                        break;
                    }
                    if (word[0] == ';') {
                        continue;
                    }
                    mUnk10C[index].mUnk10 = base + atoi(word.c_str());
                    fn_803C3724(mUnk10C[index], csv);
                    mUnk10C[index].mRotationY = atn::atof(csv.GetNextCell());
                    csv.GetNextCell();
                    mUnk10C[index].mSize.x = atn::atof(csv.GetNextCell());
                    mUnk10C[index].mSize.y = atn::atof(csv.GetNextCell());
                    mUnk10C[index].mSize.z = atn::atof(csv.GetNextCell());
                    fn_803C3798(mUnk10C[index].mCondition, csv);
                    mUnk10C[index].mUnk24 = atoi(csv.GetNextCell());
                    mUnk10C[index].mUnk28 = atoi(csv.GetNextCell());
                    mUnk10C[index].mUnk2C = atoi(csv.GetNextCell());
                    mUnk10C[index].mUnk30 = atoi(csv.GetNextCell());
                    mUnk10C[index].mUnk34 = atoi(csv.GetNextCell());
                    fn_803C380C(mUnk10C[index].mConditionSub, csv);
                    mUnk10C[index].mUnk54 = 1;
                    index++;
                }
            } else if (word == "BgmBox") {
                word = csv.GetNextCell();
                unsigned int base = 0;
                if (mUnk114.GetData() == 0) {
                    mUnk114.Create(atoi(word.c_str()), MEMORY_TAG_3, "SceneBgmBox");
                } else {
                    base = mUnk114.size();
                    mUnk114.Resize(base + atoi(word.c_str()), MEMORY_TAG_3, "SceneBgmBox");
                }
                unsigned int index = base;
                while (csv.NextLine()) {
                    word = csv.GetNextCell();
                    if (word == "end") {
                        break;
                    }
                    if (word[0] == ';') {
                        continue;
                    }
                    mUnk114[index].mUnk10 = base + atoi(word.c_str());
                    fn_803C3724(mUnk114[index], csv);
                    mUnk114[index].mRotationY = atn::atof(csv.GetNextCell());
                    csv.GetNextCell();
                    mUnk114[index].mSize.x = atn::atof(csv.GetNextCell());
                    mUnk114[index].mSize.y = atn::atof(csv.GetNextCell());
                    mUnk114[index].mSize.z = atn::atof(csv.GetNextCell());
                    fn_803C3798(mUnk114[index].mCondition, csv);
                    mUnk114[index].mBgmNo = atoi(csv.GetNextCell());
                    mUnk114[index].mVolume = atn::atof(csv.GetNextCell());
                    mUnk114[index].mFrame = atoi(csv.GetNextCell());
                    fn_803C380C(mUnk114[index].mConditionSub, csv);
                    mUnk114[index].mUnk4C = 1;
                    index++;
                }
            } else if (word == "MovePointConnection" && no <= 0) {
                ConnectMatrix<unsigned short> matrix;
                matrix.Create(mUnk74, mUnk74);
                int row = 0;
                while (csv.NextLine()) {
                    word = csv.GetNextCell();
                    if (word == "end") {
                        break;
                    }
                    if (word[0] == ';') {
                        continue;
                    }
                    for (int i = 0; i < mUnk74; i++) {
                        matrix[row][i] = atoi(csv.GetNextCell());
                    }
                    row++;
                }
                atn::MemoryManager::Instance()->fn_803C5FC4(1, 0x20);
                mUnkA0.Create(mUnk74, MEMORY_TAG_3, "ScenePointConnect");
                for (unsigned int i = 0; i < mUnkA0.size(); i++) {
                    mUnkA0[i].fn_803CCF64(matrix[i], mUnkA0.size());
                }
                atn::MemoryManager::Instance()->fn_803C5FD0();
            } else if (word == "MovePointConnectionPack" && no <= 0) {
                mUnkA0.Create(mUnk74, MEMORY_TAG_3, "ScenePointConnect");
                unsigned int index = 0;
                while (csv.NextLine()) {
                    word = csv.GetNextCell();
                    if (word == "end") {
                        break;
                    }
                    if (word[0] == ';') {
                        continue;
                    }
                    mUnkA0[index].fn_803CD598(csv, mUnk74);
                    index++;
                }
            } else if (word == "HideVsHideConnection" && no <= 0) {
                if (version >= 7) {
                    std::vector<gs::HidePointConnectCenter> walls;
                    std::vector<gs::HidePointConnect> ways;
                    while (csv.NextLine()) {
                        word = csv.GetNextCell();
                        if (word == "end") {
                            break;
                        }
                        if (word[0] == ';') {
                            continue;
                        }
                        atoi(csv.GetCell());
                        int from = atoi(csv.GetNextCell());
                        int to = atoi(csv.GetNextCell());
                        int flags = atoi(csv.GetNextCell());
                        if ((flags & 1) == 1) {
                            gs::HidePointConnectCenter wall;
                            wall.mFrom = from;
                            wall.mTo = to;
                            wall.mUnk08 = 1;
                            wall.mCenter = (mUnkAC[from].mPosition + mUnkAC[to].mPosition) * 0.5f;
                            walls.push_back(wall);
                        }
                        if ((flags & 4) == 4) {
                            gs::HidePointConnect way;
                            way.mFrom = from;
                            way.mTo = to;
                            way.mUnk08 = 1;
                            ways.push_back(way);
                        }
                    }
                    mUnkB4.Create(walls.size(), MEMORY_TAG_3, "ScenePointConnect");
                    for (unsigned int i = 0; i < walls.size(); i++) {
                        mUnkB4[i] = walls[i];
                    }
                    mUnkBC.Create(ways.size(), MEMORY_TAG_3, "ScenePointConnect");
                    for (unsigned int i = 0; i < ways.size(); i++) {
                        mUnkBC[i] = ways[i];
                    }
                } else {
                    word = csv.GetNextCell();
                    ConnectMatrix<unsigned char> matrix;
                    matrix.Create(mUnkA8, mUnkA8);
                    int row = 0;
                    while (csv.NextLine()) {
                        word = csv.GetNextCell();
                        if (word == "end") {
                            break;
                        }
                        if (word[0] == ';') {
                            continue;
                        }
                        for (int i = 0; i < mUnkA8; i++) {
                            matrix[row][i] = atoi(csv.GetNextCell());
                        }
                        row++;
                    }
                    std::vector<gs::HidePointConnectCenter> walls;
                    std::vector<gs::HidePointConnect> ways;
                    for (unsigned int i = 0; i < mUnkAC.size(); i++) {
                        for (unsigned int j = 0; j < mUnkAC.size(); j++) {
                            if ((matrix[i][j] & 1) == 1) {
                                gs::HidePointConnectCenter wall;
                                wall.mFrom = i;
                                wall.mTo = j;
                                wall.mUnk08 = 1;
                                wall.mCenter = (mUnkAC[i].mPosition + mUnkAC[j].mPosition) * 0.5f;
                                walls.push_back(wall);
                            }
                            if ((matrix[i][j] & 4) == 4) {
                                gs::HidePointConnect way;
                                way.mFrom = i;
                                way.mTo = j;
                                way.mUnk08 = 1;
                                ways.push_back(way);
                            }
                        }
                    }
                    mUnkB4.Create(walls.size(), MEMORY_TAG_3, "ScenePointConnect");
                    for (unsigned int i = 0; i < walls.size(); i++) {
                        mUnkB4[i] = walls[i];
                    }
                    mUnkBC.Create(ways.size(), MEMORY_TAG_3, "ScenePointConnect");
                    for (unsigned int i = 0; i < ways.size(); i++) {
                        mUnkBC[i] = ways[i];
                    }
                }
            } else if (word == "InteractionConnection" && no <= 0) {
                mUnkCC.Create(atoi(csv.GetNextCell()), MEMORY_TAG_3, "ScenePointConnect");
                unsigned int index = 0;
                while (csv.NextLine()) {
                    word = csv.GetNextCell();
                    if (word == "end") {
                        break;
                    }
                    if (word[0] == ';') {
                        continue;
                    }
                    mUnkCC[index].mFrom = atoi(word.c_str());
                    mUnkCC[index].mTo = atoi(csv.GetNextCell());
                    index++;
                }
            } else if (word == "EventIdList") {
                int num = atoi(csv.GetNextCell());
                int index = 0;
                if (mUnk180.GetData() == 0) {
                    mUnk180.Create(num, MEMORY_TAG_3, "SceneEventIdList");
                } else {
                    index = mUnk180.size();
                    mUnk180.Resize(index + num, MEMORY_TAG_3, "SceneEventIdList");
                }
                if (csv.NextLine()) {
                    for (; index < (int)mUnk180.size(); index++) {
                        mUnk180[index] = abs(atoi(csv.GetNextCell()));
                    }
                }
            }
        }
    } while (csv.NextLine());

    for (unsigned int i = eventBox; i < mUnkE4.size(); i++) {
        if (mUnkE4[i].mParent > 0) {
            mUnkE4[i].mParent = FindIndex(mUnkE4, mUnkE4[i].mParent);
        } else {
            mUnkE4[i].mParent = -1;
        }
    }
    for (unsigned int i = eventSphere; i < mUnkEC.size(); i++) {
        if (mUnkEC[i].mParent > 0) {
            mUnkEC[i].mParent = FindIndex(mUnkEC, mUnkEC[i].mParent);
        } else {
            mUnkEC[i].mParent = -1;
        }
    }
}

template <typename T>
void GameScene::LoadPointGroup(atn::SimpleArray<gs::PointGroup<T> >& groups, atn::SimpleArray<T>& points,
                               atn::Csv& csv) {
    unsigned int index = 0;
    if (groups.GetData() == 0) {
        groups.Create(atoi(csv.GetNextCell()), MEMORY_TAG_1, "ScenePointGroup");
    } else {
        index = groups.size();
        groups.Resize(index + atoi(csv.GetNextCell()), MEMORY_TAG_1, "ScenePointGroup");
    }
    while (csv.NextLine()) {
        std::string word(csv.GetNextCell());
        if (word == "end") {
            break;
        }
        if (word[0] == ';') {
            continue;
        }
        fn_803C3724(groups[index], csv);
        int num = 0;
        memset(groups[index].mPoints, 0, sizeof(groups[index].mPoints));
        std::string list(csv.GetNextCell());
        Tokenizer tokens(list, boost::char_separator<char>(":"));
        for (Tokenizer::iterator it = tokens.begin(); it != tokens.end(); ++it) {
            T* point = FindById(points, atoi(it->c_str()));
            if (point != 0) {
                groups[index].mPoints[num] = point;
                num++;
                if (num >= 32) {
                    break;
                }
            }
        }
        groups[index].mUnk90 = FindById(points, atoi(csv.GetNextCell()));
        index++;
    }
}

template <typename T>
void GameScene::LoadCharaPointGroup(atn::SimpleArray<gs::CharaPointGroup<T> >& groups, atn::SimpleArray<T>& points,
                                    atn::Csv& csv) {
    unsigned int index = 0;
    if (groups.GetData() == 0) {
        groups.Create(atoi(csv.GetNextCell()), MEMORY_TAG_1, "SceneCharaGroup");
    } else {
        index = groups.size();
        groups.Resize(index + atoi(csv.GetNextCell()), MEMORY_TAG_1, "SceneCharaGroup");
    }
    while (csv.NextLine()) {
        std::string word(csv.GetNextCell());
        if (word == "end") {
            break;
        }
        if (word[0] == ';') {
            continue;
        }
        fn_803C3724(groups[index], csv);
        int num = 0;
        memset(groups[index].mPoints, 0, sizeof(groups[index].mPoints));
        std::string list(csv.GetNextCell());
        Tokenizer tokens(list, boost::char_separator<char>(":"));
        for (Tokenizer::iterator it = tokens.begin(); it != tokens.end(); ++it) {
            T* point = FindById(points, atoi(it->c_str()));
            if (point != 0) {
                groups[index].mPoints[num] = point;
                num++;
                if (num >= 32) {
                    break;
                }
            }
        }
        groups[index].mLeaderId = atoi(csv.GetNextCell());
        groups[index].mLeader = FindById(points, groups[index].mLeaderId);
        groups[index].mUnk98 = atoi(csv.GetNextCell());
        csv.GetNextCell();
        groups[index].mUnk9C = atoi(csv.GetNextCell());
        index++;
    }
}

template <typename T>
void GameScene::LoadCharaPoint(atn::SimpleArray<T>& list, atn::Csv& csv, int no) {
    unsigned int base = 0;
    if (list.GetData() == 0) {
        list.Create(atoi(csv.GetNextCell()), MEMORY_TAG_1, "SceneCharaPoint");
    } else {
        base = list.size();
        list.Resize(base + atoi(csv.GetNextCell()), MEMORY_TAG_1, "SceneCharaPoint");
    }
    unsigned int index = base;
    while (csv.NextLine()) {
        std::string word(csv.GetNextCell());
        if (word == "end") {
            break;
        }
        if (word[0] == ';') {
            continue;
        }
        list[index].mUnk10 = base + atoi(word.c_str());
        fn_803C3724(list[index], csv);
        list[index].mRotationY = atn::atof(csv.GetNextCell());
        list[index].mUnk18 = atoi(csv.GetNextCell());
        list[index].mUnk1C = atoi(csv.GetNextCell());
        list[index].mCharaId = atoi(csv.GetNextCell());
        std::string text(csv.GetNextCell());
        std::vector<int> scripts;
        Tokenizer tokens(text, boost::char_separator<char>(":"));
        for (Tokenizer::iterator it = tokens.begin(); it != tokens.end(); ++it) {
            scripts.push_back(atoi(it->c_str()));
        }
        list[index].mUnk140.Create(scripts.size(), MEMORY_TAG_3, "SceneScript");
        for (unsigned int i = 0; i < scripts.size(); i++) {
            if (no > 0) {
                scripts[i] += no * 10000;
            }
            list[index].mUnk140[i] = scripts[i];
        }
        csv.GetNextCell();
        list[index].mUnk24 = atoi(csv.GetNextCell());
        list[index].mUnk28 = atoi(csv.GetNextCell());
        strncpy(list[index].mUserData, csv.GetNextCell(), sizeof(list[index].mUserData) - 1);
        list[index].mUserData[sizeof(list[index].mUserData) - 1] = '\0';
        list[index].mFlags = atoi(csv.GetNextCell());
        for (int i = 0; i < 3; i++) {
            list[index].mUnk130[i] = atoi(csv.GetNextCell());
        }
        list[index].mUnk13C = atoi(csv.GetNextCell());
        index++;
    }
}

void GameScene::fn_803CA0F4() {
    int no = 0;
    int count = 0;
    for (unsigned int i = 0; i < mUnk170.size(); i++) {
        if (CheckBits(mUnk170[i].mUnk9C)) {
            count++;
        }
    }
    mUnk148.Create(count, MEMORY_TAG_3, "");
    for (unsigned int i = 0; i < mUnk170.size(); i++) {
        if (CheckBits(mUnk170[i].mUnk9C)) {
            const gs::CharaPointGroup<gs::NpcSetPoint>& group = mUnk170[i];
            gs::CharaTeam& team = mUnk148[no];
            team.mType = 3;
            team.mId = group.mId;
            memset(team.mMembers, 0, sizeof(team.mMembers));
            unsigned int j = 0;
            for (; group.mPoints[j] != 0; j++) {
                team.mMembers[j] = PlayerManager::instance_->FindByField58(group.mPoints[j]->mId);
            }
            if (group.mLeader != 0) {
                team.mLeader = PlayerManager::instance_->FindByField58(group.mLeader->mId);
            } else if (group.mLeaderId == -1) {
                PlayerTask* player = PlayerManager::instance_->GetHead();
                if (j < 32) {
                    team.mMembers[j] = player;
                    team.mLeader = player;
                }
            } else {
                team.mLeader = 0;
            }
            team.mUnk08 = group.mUnk98;
            no++;
        }
    }
    if (mUnk148.size() == 0) {
        mUnk148.Create(1, MEMORY_TAG_3, "");
        mUnk148[0].mType = 3;
        mUnk148[0].mId = 1;
        memset(mUnk148[0].mMembers, 0, sizeof(mUnk148[0].mMembers));
        PlayerTask* player = PlayerManager::instance_->GetHead();
        mUnk148[0].mMembers[0] = player;
        mUnk148[0].mLeader = player;
    }

    no = 0;
    count = 0;
    for (unsigned int i = 0; i < mUnk178.size(); i++) {
        if (CheckBits(mUnk178[i].mUnk9C)) {
            count++;
        }
    }
    mUnk150.Create(count, MEMORY_TAG_3, "");
    for (unsigned int i = 0; i < mUnk178.size(); i++) {
        if (CheckBits(mUnk178[i].mUnk9C)) {
            const gs::CharaPointGroup<gs::NpcSetPoint>& group = mUnk178[i];
            gs::CharaTeam& team = mUnk150[no];
            team.mType = 2;
            team.mId = group.mId;
            memset(team.mMembers, 0, sizeof(team.mMembers));
            for (unsigned int j = 0; group.mPoints[j] != 0; j++) {
                team.mMembers[j] = EnemyManager::instance_->FindByField58(group.mPoints[j]->mId);
            }
            if (group.mLeader != 0) {
                team.mLeader = EnemyManager::instance_->FindByField58(group.mLeader->mId);
            } else {
                team.mLeader = 0;
            }
            team.mUnk08 = group.mUnk98;
            no++;
        }
    }
}

void GameScene::fn_803CA530() {
    if (mMap != 0) {
        for (unsigned int i = 0; i < mUnk104.size(); i++) {
            fn_803EC374(this, &mUnk104[i]);
        }
        if (mMap->GetMapType() == 1 && GameTask::instance_ != 0) {
            if (mMap->GetMapId() != 3) {
                GimmickCommon::SetTask(this, 60000, 1);
            }
            GimmickCommon::SetTask(this, 61000, 1);
            GimmickCommon::SetTask(this, 64000, 1);
        }
    }
}

void GameScene::fn_803CA604() {
    // The flag 0x392 has the sub ids of the last eight maps, four bits for each.
    int isNew = 0;
    if (GameTask::instance_ != 0) {
        if (GameTask::instance_->mUnk5694 != 0) {
            isNew = 1;
            int flag = GameTask::instance_->GetGlobalFlag(0x392);
            int subId = mMap->GetMapSubId();
            for (int i = 0; i < 8; i++) {
                if (subId == (flag & 0xF)) {
                    isNew = 0;
                    break;
                }
                flag >>= 4;
            }
            if (isNew) {
                GameTask::instance_->SetGlobalFlag(
                    0x392, (GameTask::instance_->GetGlobalFlag(0x392) << 4) | (subId & 0xF), 1);
            }
        } else {
            GameTask::instance_->SetGlobalFlag(0x392, 0, 1);
        }
    }

    int count = 0;
    for (unsigned int i = 0; i < mUnkE4.size(); i++) {
        const gs::EventBox& box = mUnkE4[i];
        if (box.mParent <= 0 && box.mUnk30 != 0) {
            count++;
        }
    }
    mUnk188.Create(count, MEMORY_TAG_3, "");
    int no = 0;
    for (unsigned int i = 0; i < mUnkE4.size(); i++) {
        gs::EventBox& box = mUnkE4[i];
        if (box.mParent <= 0 && box.mUnk30 != 0) {
            int boxId = box.mId;
            int gimmickId = 21000;
            const db::TreasureBoxParam* param = fn_8021ECD0(box.mUnk34);
            if (param != 0) {
                gimmickId = param->mGimmickNo + 21000;
            }
            GimmickCommon* gimmick = GimmickCommon::SetTask(this, gimmickId, boxId);
            if (gimmick != 0) {
                atn::Vector3 position(0.0f, 0.0f, 2.8f + -box.mSize.z);
                position.fn_80011410(atn::RotMatrix('y', box.mRotationY));
                position += box.mPosition;
                atn::Vector3 rotation(0.0f, box.mRotationY, 0.0f);
                gimmick->mPosition = position;
                gimmick->mRotation = rotation;
                gimmick->mScale = atn::Vector3(1.0f, 1.0f, 1.0f);
                gimmick->Slot24(0, box.mUnk34);
                mUnk188[no] = gimmick;
                no++;
                atn::Vector3 size(4.5f, 6.0f, 8.0f);
                atn::Vector3 center(0.0f, 0.0f, 1.0f + (size.z - 2.8f));
                center.fn_80011410(atn::RotMatrix('y', box.mRotationY));
                center += position;
                box.mPosition = center;
                box.mSize = size;
                box.mUnk40 = 0;
                if (gimmickId % 1000 == 1 && isNew && param != 0 && GameTask::instance_ != 0) {
                    GameTask::instance_->SetGlobalFlag(param->mFlagNo, 0, 1);
                }
            }
        }
    }
}

void GameScene::fn_803CAABC() {
    if (GameTask::instance_ == 0) {
        return;
    }
    for (unsigned int i = 0; i < mUnkAC.size(); i++) {
        gs::HidePoint& point = mUnkAC[i];
        point.mUnk38 = point.mCondition.Check();
    }
    for (unsigned int i = 0; i < mUnkB4.size(); i++) {
        gs::HidePointConnectCenter& connect = mUnkB4[i];
        if (mUnkAC[connect.mFrom].mUnk38 != 0 && mUnkAC[connect.mTo].mUnk38 != 0) {
            connect.mUnk08 = 1;
        } else {
            connect.mUnk08 = 0;
        }
    }
    for (unsigned int i = 0; i < mUnkBC.size(); i++) {
        gs::HidePointConnect& connect = mUnkBC[i];
        if (mUnkAC[connect.mFrom].mUnk38 != 0 && mUnkAC[connect.mTo].mUnk38 != 0) {
            connect.mUnk08 = 1;
        } else {
            connect.mUnk08 = 0;
        }
    }
    for (unsigned int i = 0; i < mPoints.size(); i++) {
        gs::WarpPoint& point = mPoints[i];
        point.mUnk24 = point.mCondition.Check();
    }
    for (unsigned int i = 0; i < mUnkC4.size(); i++) {
        gs::InteractionPoint& point = mUnkC4[i];
        point.mUnk2C = point.mCondition.Check();
    }
    for (unsigned int i = 0; i < mUnkFC.size(); i++) {
        gs::AttentionPoint& point = mUnkFC[i];
        point.mEnable = CheckConditions(point.mCondition, point.mConditionSub);
    }
    for (unsigned int i = 0; i < mUnk104.size(); i++) {
        gs::GimmickPoint& point = mUnk104[i];
        point.mUnk7C = CheckConditions(point.mCondition, point.mConditionSub);
    }
}

void GameScene::fn_803CAED0(HideWall* wall, const gs::HidePointConnectCenter& connect) const {
    const gs::HidePoint& from = mUnkAC[connect.mFrom];
    const gs::HidePoint& to = mUnkAC[connect.mTo];
    wall->mDirection = (to.mPosition - from.mPosition).GetNormalize();
    wall->mNormal = wall->mDirection.CrossProduct(atn::Vector3(0.0f, 1.0f, 0.0f));
    wall->mStart = from.mPosition;
    wall->mEnd = to.mPosition;
    wall->mUnk34 = from.mUnk14;
    wall->mFlags = 0;
    wall->mFlags |= from.mUnk18 != 0 ? 1 : 0;
    wall->mFlags |= to.mUnk18 != 0 ? 2 : 0;
    if (wall->mUnk34 == 1 || wall->mUnk34 == 2) {
        wall->mFlags |= 4;
    }
    wall->mStartNo = connect.mFrom + 1;
    wall->mEndNo = connect.mTo + 1;
}

// Direction in which a character looks. Inlined in 0x803CB474, the name is descriptive.
inline atn::Vector3 GetFront(const CharaTask* chara) {
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    front.fn_80011410(atn::RotMatrix('y', chara->mRotation.y));
    return front;
}

int GameScene::fn_803CB044(HideWall* wall, const CharaTask* chara, int c, int d) const {
    atn::ColliEntry unused;  // not used in the game either, only its constructor is there
    atn::Vector3 front(0.0f, 0.0f, 1.0f);
    front.fn_80011410(atn::RotMatrix('y', chara->mRotation.y));
    const gs::HidePointConnectCenter* result = 0;
    float reach = 4.0f * chara->mUnk570;
    float min = 1e16f;
    d--;
    for (unsigned int i = 0; i < mUnkB4.size(); i++) {
        const gs::HidePointConnectCenter& connect = mUnkB4[i];
        const gs::HidePoint& from = mUnkAC[connect.mFrom];
        const gs::HidePoint& to = mUnkAC[connect.mTo];
        if (connect.mUnk08 == 0) {
            continue;
        }
        if (d >= 0 && connect.mFrom != d && connect.mTo != d) {
            continue;
        }
        if ((connect.mCenter - chara->mUnk614).GetSquareLength() > 10000.0f) {
            continue;
        }
        atn::ColliSegment segment;
        segment.mStart = from.mPosition;
        segment.mEnd = to.mPosition;
        float height = chara->mUnk5A4.y + chara->mUnk620;
        segment.mStart.y += height;
        segment.mEnd.y += height;
        atn::Vector3 direction = segment.mEnd - segment.mStart;
        direction.fn_800F7FF0();
        atn::Vector3 normal = direction.CrossProduct(atn::Vector3(0.0f, 1.0f, 0.0f));
        float dot = normal.fn_801A03E8(front);
        if (c != 0 && dot < 0.5f) {
            continue;
        }
        atn::Sphere sphere;
        sphere.mCenter = chara->mUnk614;
        sphere.mRadius = chara->mUnk620;
        sphere.mRadius = MAX(sphere.mRadius, 16.0f);
        sphere.mRadius += dot * reach;
        atn::Vector3 nearest;
        float length = atn::fn_80050A1C(sphere.mCenter, segment, &nearest);
        if (length < sphere.mRadius * sphere.mRadius && length < min) {
            atn::Vector3 difference = nearest - chara->mUnk614;
            difference.y = 0.0f;
            if (!(difference.GetSquareLength() < 4.0f) && !(difference.GetNormalize().fn_801A03E8(front) > 0.5f)) {
                continue;
            }
            int hit = 0;
            if (d < 0) {
                atn::ColliEntry entry;
                if (atn::ColliList::GetInstance()->fn_8004ED34(
                        &entry, sphere.mCenter, nearest, chara->fn_80179D44() | 0x80000000, 0, 0)) {
                    hit = 1;
                }
                if (fabsf(nearest.y - chara->mPosition.y) > 8.0f) {
                    hit = 1;
                }
            }
            if (!hit) {
                min = length;
                result = &connect;
            }
        }
    }
    if (result != 0) {
        fn_803CAED0(wall, *result);
        return 1;
    }
    return 0;
}

int GameScene::fn_803CB474(HideWall* wall, const CharaTask* chara, int a, int b) const {
    for (unsigned int i = 0; i < mUnkB4.size(); i++) {
        const gs::HidePointConnectCenter& connect = mUnkB4[i];
        if (connect.mUnk08 == 0 || (connect.mFrom != a && connect.mTo != a) || connect.mFrom == b || connect.mTo == b) {
            continue;
        }
        const gs::HidePoint& from = mUnkAC[connect.mFrom];
        const gs::HidePoint& to = mUnkAC[connect.mTo];
        atn::Vector3 direction = to.mPosition - from.mPosition;
        direction.fn_800F7FF0();
        atn::Vector3 normal = direction.CrossProduct(atn::Vector3(0.0f, 1.0f, 0.0f));
        if (normal.fn_801A03E8(GetFront(chara)) < 0.70710677f) {
            continue;
        }
        fn_803CAED0(wall, connect);
        return 1;
    }
    return 0;
}

int GameScene::fn_803CB618(HideWall* wall, CharaTask* chara) {
    int no = chara->mUnkC38 - 1;
    if (chara->fn_80153B44() == 2) {
        no = chara->mUnkC3C - 1;
    }
    for (unsigned int i = 0; i < mUnkBC.size(); i++) {
        if (mUnkBC[i].mUnk08 != 0 && no == mUnkBC[i].mFrom) {
            int to = mUnkBC[i].mTo;
            atn::Vector3 direction = mUnkAC[to].mPosition - chara->mPosition;
            atn::Vector3 side = mUnkAC[to].mPosition - mUnkAC[no].mPosition;
            wall->mDirection = direction;
            wall->mNormal = side.CrossProduct(atn::Vector3(0.0f, 1.0f, 0.0f));
            wall->mStart = mUnkAC[to].mPosition;
            wall->mEnd = mUnkAC[to].mPosition;
            wall->mUnk34 = mUnkAC[to].mUnk14;
            wall->mFlags = 0;
            wall->mFlags |= mUnkAC[to].mUnk18 != 0 ? 1 : 0;
            wall->mFlags |= mUnkAC[to].mUnk18 != 0 ? 2 : 0;
            wall->mStartNo = to + 1;
            return 1;
        }
    }
    return 0;
}

int GameScene::fn_803CB820(const atn::Vector3& position, const atn::Vector3& direction, CharaTask* chara) {
    atn::Sphere sphere = chara->fn_80176548(position);
    atn::ColliEntry entry;
    atn::Vector3 front = direction;
    front.fn_800F7FF0();
    for (unsigned int i = 0; i < mUnkCC.size(); i++) {
        const gs::InteractionPoint& from = mUnkC4[mUnkCC[i].mFrom];
        const gs::InteractionPoint& to = mUnkC4[mUnkCC[i].mTo];
        if (from.mUnk2C == 0) {
            continue;
        }
        if (chara->mCtrlMode == 6) {
            if (chara->mUnk560 == 104) {
                if (from.mKind != 4) {
                    continue;
                }
            } else if (from.mKind != 6) {
                continue;
            } else if (chara->mType != 2) {
                continue;
            }
        } else if (from.mKind == 6) {
            continue;
        }
        if ((from.mPosition - sphere.mCenter).GetSquareLength() > 10000.0f) {
            continue;
        }
        atn::Vector3 side = to.mPosition - from.mPosition;
        side.fn_800F7FF0();
        atn::Vector3 normal;
        switch (from.mKind) {
            case 0:
            case 1:
            case 9:
            case 11:
                normal = side.CrossProduct(atn::Vector3(0.0f, 1.0f, 0.0f));
                if (front.fn_801A03E8(normal) < 0.7f) {
                    continue;
                }
                break;
            case 6:
                normal = side.CrossProduct(atn::Vector3(0.0f, 1.0f, 0.0f));
                if (front.fn_801A03E8(normal) < 0.6f) {
                    continue;
                }
                break;
            case 2:
            case 3:
            case 4:
            case 7:
            case 8:
                normal = side;
                if (fabsf(front.fn_801A03E8(normal)) < 0.7f) {
                    continue;
                }
                break;
            case 12:
                normal = side;
                if (front.fn_801A03E8(normal) < 0.7f) {
                    continue;
                }
                break;
            case 10:
                if (from.mUnk18 == 1 && chara->mType == 0) {
                    continue;
                }
                normal = side;
                normal.y = 0.0f;
                normal.fn_800F7FF0();
                if (fabsf(front.fn_801A03E8(normal)) < 0.7f) {
                    continue;
                }
                break;
        }
        atn::ColliSegment segment;
        segment.mStart = from.mPosition;
        segment.mEnd = to.mPosition;
        float height = chara->mUnk5A4.y + sphere.mRadius;
        segment.mStart.y += height;
        segment.mEnd.y += height;
        atn::Sphere range = sphere;
        if (from.mKind == 10) {
            range.mRadius += 2.0f;
        }
        if (!atn::fn_8005361C(&entry, segment, range)) {
            continue;
        }
        atn::Vector3 rotation = atn::fn_80011034(normal);
        rotation.z = 0.0f;
        switch (from.mKind) {
            case 0:
                chara->mRotation = rotation;
                chara->fn_80161E58();
                break;
            case 1:
                chara->mRotation = rotation;
                chara->fn_80162140(from.mPosition, to.mPosition);
                break;
            case 6:
                if (lbl_8087F610 == 0) {
                    chara->fn_801698E4(rotation);
                }
                break;
            case 9:
                chara->fn_80162428(rotation);
                break;
            case 11:
                chara->fn_80165F54(rotation);
                break;
            case 2:
            case 3:
            case 4:
            case 7:
            case 8:
            case 10: {
                atn::Vector3 start;
                atn::Vector3 end;
                float fromLength = (from.mPosition - chara->mPosition).GetSquareLength();
                float toLength = (to.mPosition - chara->mPosition).GetSquareLength();
                int found = 0;
                if (front.fn_801A03E8(normal) > 0.0f) {
                    if (fromLength < toLength) {
                        start = from.mPosition;
                        end = to.mPosition;
                        found = 1;
                    }
                } else if (fromLength > toLength) {
                    start = to.mPosition;
                    end = from.mPosition;
                    found = 1;
                }
                if (found) {
                    if (from.mKind == 2) {
                        chara->fn_80162720(start, end);
                    } else if (from.mKind == 3) {
                        float width = 0.5f;
                        if (mMap != 0 && mMap->GetMapType() == 2 && mMap->GetMapId() == 4 && mMap->GetMapSubId() == 1) {
                            if ((start - atn::Vector3(1260.05f, 0.04f, 205.73f)).GetSquareLength() < 1.0f) {
                                start.Set(1259.11f, 0.1f, 204.26f);
                                width = 0.7f;
                                end.Set(1277.34f, 0.1f, 194.88f);
                            }
                        }
                        chara->fn_80162CF0(start, end, width);
                    } else if (from.mKind == 4) {
                        chara->fn_80162FE8(start, end);
                    } else if (from.mKind == 7) {
                        chara->fn_801632D0(start, end);
                    } else if (from.mKind == 8) {
                        chara->fn_801635B8(start, end);
                    } else if (from.mKind == 10) {
                        chara->fn_80162A08(start, end);
                    }
                }
                break;
            }
            case 12: {
                float fromLength = (from.mPosition - chara->mPosition).GetSquareLength();
                float toLength = (to.mPosition - chara->mPosition).GetSquareLength();
                if (front.fn_801A03E8(normal) > 0.0f && fromLength < toLength && from.mKind == 12) {
                    chara->fn_801638A0(from.mPosition, to.mPosition);
                }
                break;
            }
        }
        return 1;
    }
    return 0;
}

int GameScene::fn_803CC198(const atn::Vector3& position, const atn::Vector3& direction, const CharaTask* chara) const {
    return fn_803CC1A4(position, direction, chara->mUnk620, 0.5f);
}

int GameScene::fn_803CC1A4(const atn::Vector3& position, const atn::Vector3& direction, float radius, float dot) const {
    for (unsigned int i = 0; i < mUnkB4.size(); i++) {
        const gs::HidePointConnectCenter& connect = mUnkB4[i];
        if (connect.mUnk08 == 0 || mUnkAC[connect.mFrom].mUnk14 != 1 ||
            (connect.mCenter - position).GetSquareLength() > 10000.0f) {
            continue;
        }
        atn::ColliSegment segment;
        segment.mStart = mUnkAC[connect.mFrom].mPosition;
        segment.mEnd = mUnkAC[connect.mTo].mPosition;
        atn::Vector3 normal = segment.mEnd - segment.mStart;
        normal.fn_800F7FF0();
        normal = normal.CrossProduct(atn::Vector3(0.0f, 1.0f, 0.0f));
        if (normal.fn_801A03E8(direction) < dot) {
            continue;
        }
        if (atn::fn_80050A1C(position, segment, 0) > radius * radius) {
            continue;
        }
        return 1;
    }
    return 0;
}

int GameScene::fn_803CC3BC(const atn::Vector3& position, const atn::Vector3& direction, const CharaTask* chara) const {
    float dot = cosf((float)M_PI / 3.0f);
    float radius = chara->mUnk620;
    for (unsigned int i = 0; i < mUnkB4.size(); i++) {
        const gs::HidePointConnectCenter& connect = mUnkB4[i];
        if (connect.mUnk08 == 0 || mUnkAC[connect.mFrom].mUnk14 != 0 ||
            (connect.mCenter - position).GetSquareLength() > 10000.0f) {
            continue;
        }
        atn::ColliSegment segment;
        segment.mStart = mUnkAC[connect.mFrom].mPosition;
        segment.mEnd = mUnkAC[connect.mTo].mPosition;
        atn::Vector3 normal = segment.mEnd - segment.mStart;
        normal.fn_800F7FF0();
        normal = normal.CrossProduct(atn::Vector3(0.0f, 1.0f, 0.0f));
        if (normal.fn_801A03E8(direction) < dot) {
            continue;
        }
        if (atn::fn_80050A1C(position, segment, 0) > radius * radius) {
            continue;
        }
        return 1;
    }
    return 0;
}

int GameScene::fn_803CC5E4(int type, int id) const {
    if (type == 1) {
        for (int i = 0; i < (int)mUnk80.size(); i++) {
            if (id == mUnk80[i].mId) {
                return mUnk80[i].mCharaId;
            }
        }
    } else if (type == 2) {
        for (int i = 0; i < (int)mUnk88.size(); i++) {
            if (id == mUnk88[i].mId) {
                return mUnk88[i].mCharaId;
            }
        }
    } else if (type == 3) {
        for (int i = 0; i < (int)mUnk90.size(); i++) {
            if (id == mUnk90[i].mId) {
                return mUnk90[i].mCharaId;
            }
        }
    }
    return -1;
}

GameMessage* GameScene::fn_803CC6B4(int id) {
    if (id < 10000) {
        return mUnk11C.Find(id);
    }
    return GameTask::instance_->mUnk54F4.Find(id);
}

gs::ConstrainModel* GameScene::fn_803CC6D0(int id) {
    for (unsigned int i = 0; i < mUnkDC.size(); i++) {
        if (id == mUnkDC[i].mId) {
            return &mUnkDC[i];
        }
    }
    return 0;
}

void GameScene::fn_803CC718(const atn::Task* chara, int a) {
    for (unsigned int i = 0; i < mUnkDC.size(); i++) {
        gs::ConstrainModel& model = mUnkDC[i];
        if (model.mTask == chara) {
            model.mVisible = a;
        }
    }
}

atn::Vector3 GameScene::fn_803CC754(int index) const {
    return mUnk80[index].mPosition;
}

void GameScene::fn_803CC774() {
    fn_803ABFD4(mEventScript);
}

int GameScene::fn_803CC77C() {
    int result = 0;
    if (mEventScript != 0) {
        result = fn_803AC088(mEventScript);
    }
    if (EnemyManager::instance_ != 0) {
        for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
            if (enemy->IsUnkD() && !enemy->IsUnkJ()) {
                result += enemy->vfunc59();
            }
        }
    }
    if (GimmickManager::instance_ != 0) {
        GimmickCommon* gimmick = fn_803EEE10(GimmickManager::instance_, 61000, 1);
        if (gimmick != 0) {
            result += fn_80435CBC(gimmick);
        }
        gimmick = fn_803EEE10(GimmickManager::instance_, 64000, 1);
        if (gimmick != 0) {
            result += fn_8043A530(gimmick);
        }
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(0xA1E) > 0) {
        result = 0;
    }
    return result;
}

int GameScene::fn_803CC900() {
    int result = 0;
    if (mEventScript != 0) {
        result = fn_803AC230(mEventScript);
    }
    if (EnemyManager::instance_ != 0) {
        for (EnemyTask* enemy = EnemyManager::instance_->GetHead(); enemy != 0; enemy = enemy->GetNext()) {
            if (enemy->IsUnkD() && !enemy->IsUnkJ()) {
                result += enemy->vfunc59();
            }
        }
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->GetGlobalFlag(0xA1E) > 0) {
        result = 0;
    }
    return result;
}

int GameScene::fn_803CCA34() {
    if (mEventScript != 0) {
        return fn_803AC708(mEventScript);
    }
    return 0;
}

int GameScene::fn_803CCA4C() {
    if (mEventScript != 0) {
        return fn_803AC978(mEventScript);
    }
    return 0;
}

int GameScene::fn_803CCA64(int a, int b) {
    if (mEventScript != 0) {
        return fn_803AC3D8(mEventScript, a, 0, b);
    }
    return 0;
}

int GameScene::fn_803CCA84(const CharaTask* chara, atn::Vector3* position, atn::Vector3* rotation) const {
    if (chara == 0) {
        return 0;
    }
    switch (chara->mType) {
        case 1:
            for (unsigned int i = 0; i < mUnk80.size(); i++) {
                const gs::NpcSetPoint& point = mUnk80[i];
                if (point.mId == chara->mUnk58) {
                    if (position != 0) {
                        *position = point.mPosition;
                    }
                    if (rotation != 0) {
                        *rotation = atn::Vector3(0.0f, point.mRotationY, 0.0f);
                    }
                    return 1;
                }
            }
            break;
        case 2:
            for (unsigned int i = 0; i < mUnk88.size(); i++) {
                const gs::NpcSetPoint& point = mUnk88[i];
                if (point.mId == chara->mUnk58) {
                    if (position != 0) {
                        *position = point.mPosition;
                    }
                    if (rotation != 0) {
                        *rotation = atn::Vector3(0.0f, point.mRotationY, 0.0f);
                    }
                    return 1;
                }
            }
            break;
        case 3:
            for (unsigned int i = 0; i < mUnk90.size(); i++) {
                const gs::NpcSetPoint& point = mUnk90[i];
                if (point.mId == chara->mUnk58) {
                    if (position != 0) {
                        *position = point.mPosition;
                    }
                    if (rotation != 0) {
                        *rotation = atn::Vector3(0.0f, point.mRotationY, 0.0f);
                    }
                    return 1;
                }
            }
            break;
    }
    return 0;
}

bool GameScene::fn_803CCC4C() const {
    return mEventScript != 0 && mEventScript->mUnk8C != 0;
}

void GameScene::fn_803CCC70(int a) {
    if (mEventScript != 0) {
        mEventScript->mUnkB4 = a;
    }
}

void GameScene::fn_803CCC84(int type, int id) {
    ComEvFreezeParam param;
    param.mType = type;
    param.mId = id;
    mUnk190.push_back(param);
}

void GameScene::fn_803CCCC0() {
    for (unsigned int i = 0; i < mUnk190.size(); i++) {
        CharaTask* chara = 0;
        switch (mUnk190[i].mType) {
            case 0:
                chara = PlayerManager::instance_->FindByField58(mUnk190[i].mId);
                break;
            case 1:
                chara = NpcManager::instance_->FindByField58(mUnk190[i].mId);
                break;
            case 2:
                chara = EnemyManager::instance_->FindByField58(mUnk190[i].mId);
                break;
            case 3:
                chara = PlayerManager::instance_->FindByField58(mUnk190[i].mId);
                break;
        }
        if (chara != 0) {
            chara->fn_8016E4C4(1);
        }
    }
    mUnk190.clear();
}

void GameScene::fn_803CCD98() {
    if (mEventScript != 0) {
        fn_803ACD08(mEventScript);
    }
}

const gs::BgmBox* GameScene::fn_803CCDAC(const atn::SimpleArray<gs::BgmBox>& list, const CharaTask* chara) {
    if (chara == 0) {
        return 0;
    }
    const gs::BgmBox* result = 0;
    float min = 1e16f;
    for (unsigned int i = 0; i < list.size(); i++) {
        const gs::BgmBox& box = list[i];
        if (box.mUnk4C != 0) {
            atn::ColliBoxBound bound;
            bound.mMatrix = atn::RotMatrix('y', box.mRotationY);
            atn::Vector3 center = box.mPosition;
            center.y += box.mSize.y;
            bound.mMatrix.SetTranslation(center);
            bound.mHalfSize = box.mSize;
            atn::Sphere sphere;
            sphere.mCenter = chara->mPosition;
            sphere.mCenter.y += chara->mUnk5B0;
            sphere.mRadius = 0.0f;
            if (atn::fn_80051CD8(sphere, bound)) {
                float size = box.mSize.GetSquareLength();
                if (size < min) {
                    min = size;
                    result = &box;
                }
            }
        }
    }
    return result;
}
