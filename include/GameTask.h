#pragma once
#ifndef GAMETASK_H
#define GAMETASK_H

#include "GameCamera.h"
#include "GameSaveData.h"
#include "GameScene.h"
#include "GameMessage.h"
#include "Inventory.h"
#include "atn/Camera.h"
#include "atn/CompositeIntensityTintMulti.h"
#include "atn/LH_Binary.h"
#include "atn/LH_Xsca.h"
#include "atn/LoadMotionSet.h"
#include "atn/Matrix4x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/RenderConfig.h"
#include "atn/SimpleArray.h"
#include "atn/SimpleVector.h"
#include "atn/SoundHandle.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/static_deque.h"
#include "atn/static_string.h"
#include "boost/scoped_ptr.hpp"

struct AiNumbers;
class CharaTask;
struct ChapterTable;
class GameEventScript;
class GamePauseTask;
class GameSaveBackground;
class GameUI;
class GimmickCommon;
class MapTask;
class NewCampTask;
class PlayerTask;
class SelectMember;
class TutorialPopup;
class TutorialTask;

namespace db {
struct SkillBase;
}

namespace atn {
class FadeCapture;
class FadeColor;
}  // namespace atn

// sizeof 0x13560 (0x80365CC8). The name is from LastWorld_tools.rso.
struct GameSaveWriteBuffer {
    GameSaveWriteBuffer() { memset(this, 0, sizeof(*this)); }

    // Inlined; the name is descriptive.
    GameSaveData* GetData() { return (GameSaveData*)mData; }

    unsigned char mUnk00[0xB8];                 // +0x00, header
    unsigned char mData[sizeof(GameSaveData)];  // +0xB8, 0x80366454 frees the buffer without the destructor of the data
};

// Argument of 0x80570A78, sizeof 0x5BDBC (0x8036CBA0). The type name is unknown.
class Unk5590 {
public:
    Unk5590();   // 0x8056BF90
    ~Unk5590();  // 0x8056C39C

    unsigned char mUnk00[0x5BDBC];  // +0x00, unknown
};

// Vtable 0x8078A3D0, constructor 0x803658B8, sizeof 0x5778 (0x80365708), instance pointer 0x8087F430 (cleared by the
// destructor 0x80366454). The layout follows the constructor and the destructor; ranges that neither they nor the
// users touch are marked unknown.
class GameTask : public atn::Task {
public:
    // sizeof 0x494.
    class Unk558C {
    public:
        Unk558C();   // 0x8056B38C
        ~Unk558C();  // 0x8056B398

        unsigned char mUnk00[0x494];  // +0x00, unknown
    };
    typedef GameSaveData::Unk539C Unk5628;

    // Second argument of SetTask, copied to mOption. Named in LastWorld_tools.rso; the member names are descriptive.
    struct Option {
        Option()
            : mMapType(0), mMapId(0), mMapSubId(0), mSceneNo(0), mPointId(-1), mUnk14(0), mUnk18(0), mSaveData(0),
              mCallBack(0) {}
        Option(int mapType, int mapId, int mapSubId, int sceneNo = 0, int pointId = -1, int loaded = 0,
               void (*callBack)(GameTask*) = 0)  // 0x80572F48
            : mMapType(mapType), mMapId(mapId), mMapSubId(mapSubId), mSceneNo(sceneNo), mPointId(pointId),
              mUnk14(loaded), mUnk18(0), mSaveData(0), mCallBack(callBack) {}

        int mMapType;                   // +0x00
        int mMapId;                     // +0x04
        int mMapSubId;                  // +0x08
        int mSceneNo;                   // +0x0C
        int mPointId;                   // +0x10, start point in the scene
        int mUnk14;                     // +0x14, set to 1 when a save is loaded
        int mUnk18;                     // +0x18
        GameSaveData* mSaveData;            // +0x1C
        void (*mCallBack)(GameTask*);   // +0x20, called at the end of the constructor
    };

    // Start values chosen in the debug menu of the title, sizeof 0x98 (0x80376AD4). Named in LastWorld_tools.rso;
    // the member names are descriptive.
    struct StageSelectData {
        // sizeof 0xC. The type name is unknown.
        struct Unk38 {
            Unk38() : mUnk00(-1), mUnk04(0), mUnk08(0) {}

            int mUnk00;  // +0x00
            int mUnk04;  // +0x04
            int mUnk08;  // +0x08
        };

        StageSelectData() : mEnable(0), mUnk28(0), mUnk2C(0), mUnk30(0), mUnk34(0) {}

        int mEnable;      // +0x00, SetTask uses mOption instead of its argument (0x80365740)
        Option mOption;   // +0x04
        int mUnk28;       // +0x28
        int mUnk2C;       // +0x2C
        int mUnk30;       // +0x30
        int mUnk34;       // +0x34
        Unk38 mUnk38[8];  // +0x38
    };

    // Camera after the last hit of a battle, sizeof 0x3B8, constructor 0x80378474. The type name is unknown; its debug
    // folder is "FinishCamera", which also names mLength, mTargetRatio, mOffsetY and mAngleOfView.
    struct UnkD18 {
        UnkD18();  // 0x80378474

        int mUnk000;                      // +0x000, 1 while it runs (0x803786FC, 0x80378CCC)
        int mUnk004;                      // +0x004
        atn::Camera mCamera;              // +0x008
        atn::MindowsScopePtr mMindows;    // +0x1FC
        float mLength;                    // +0x200, 25
        float mAngleOfView;               // +0x204
        float mTargetRatio;               // +0x208, 0.5
        float mOffsetY;                   // +0x20C, 12
        CharaTask* mUnk210;               // +0x210 (0x8037328C)
        int mUnk214;                      // +0x214
        unsigned char mUnk218[0xE0];      // +0x218, unknown
        int mUnk2F8;                      // +0x2F8
        void SetUnk2FC(const atn::Vector3& position) { mUnk2FC = position; }
        atn::Vector3 mUnk2FC;             // +0x2FC (0x803731C4)
        atn::Vector3 mUnk308;             // +0x308
        atn::Vector3 mUnk314;             // +0x314
        unsigned char mUnk320[0x30];      // +0x320, unknown
        int mUnk350;                      // +0x350, frames that are left (0x80373DC8)
        int mUnk354;                      // +0x354
        int mUnk358;                      // +0x358 (0x80373198)
        int mUnk35C;                      // +0x35C
        int mUnk360;                      // +0x360
        int mUnk364;                      // +0x364
        GameCamera* mUnk368;              // +0x368, set by the constructor of GameTask (0x80366148)
        unsigned char mUnk36C[0x28];      // +0x36C, unknown; passed to 0x80392C94
        int mUnk394;                      // +0x394, 1 (0x80373288)
        unsigned char mUnk398[8];         // +0x398, unknown
        float mUnk3A0;                    // +0x3A0 (0x80373C10)
        int mUnk3A4;                      // +0x3A4
        int mUnk3A8;                      // +0x3A8
        float mUnk3AC;                    // +0x3AC
        float mUnk3B0;                    // +0x3B0
        int mUnk3B4;                      // +0x3B4
    };

    // The next scene while it is loading, sizeof 0x50. Named in LastWorld_tools.rso; the member names are descriptive.
    struct NextSceneInfo {
        NextSceneInfo() : mPointId(0), mUnk28(0), mUnk2C(0), mSaveData(0), mUnk34(0) {}
        bool HasUnk2C() const { return mUnk2C != 0; }  // 0x803D7044, weak
        atn::LH_Binary mFile;            // +0x00, flist/%s.flist
        int mMapType;                    // +0x08
        int mMapId;                      // +0x0C
        int mMapSubId;                   // +0x10
        int mPointId;                    // +0x14
        int mUnk18;                      // +0x18
        int mUnk1C;                      // +0x1C
        int mUnk20;                      // +0x20
        int mUnk24;                      // +0x24
        GameScene* mUnk28;                 // +0x28, the new scene
        volatile int mUnk2C;
        GameSaveData* mSaveData;             // +0x30
        Unk5628* mUnk34;                 // +0x34
        atn::SimpleVector<unsigned int> mUnk38;  // +0x38, CRCs of the names of the files that both scenes use
        atn::SimpleVector<atn::CompositeIntensityTintMulti::Result*> mUnk44;  // +0x44, counted textures of both scenes
    };

    enum {
        GLOBAL_FLAG_LAST = 0xFFF,  // limit in GetGlobalFlag and SetGlobalFlag
        LOCAL_FLAG_LAST = 0xFF     // limit in GetLocalFlag and SetLocalFlag
    };

    GameTask(atn::Task* parent, const Option& option);                  // 0x803658B8
    static GameTask* SetTask(atn::Task* parent, const Option& option);  // 0x80365708

    // Inlined in 0x80183618. The name is descriptive.
    const gs::WarpPoint* FindPoint(int id) { return mUnk10D8->FindPoint(id); }

    GameCamera& fn_80122550() { return mCamera; }  // 0x80122550, weak, name unknown
    void SetShake(int frame, float x, float y) { mCamera.SetShake(frame, x, y); }

    void SetUnk8A0(CharaTask* chara) { mCamera.mTarget = chara; }

    // Flags saved with the game. Out-of-range indexes are reported by name (strings in the four functions).
    int GetSceneNo() const { return mSceneNo; }            // 0x8052C650, name descriptive
    int GetGlobalFlag(int index) const;                    // 0x80370174
    void SetGlobalFlag(int index, int value, int arg2);    // 0x80370320, arg2 != 0 skips the side effects
    int GetLocalFlag(int index) const;                     // 0x80370A78
    void SetLocalFlag(int index, int value);               // 0x80370AE4

    void fn_80367A40(int arg1);  // gives the members the levels of the chapter or of the save data

    // Map of the current scene, null while there is no scene. 76 callers.
    MapTask* GetCurrentMap();  // 0x80373148

    // The names of the methods below are not proven.
    void fn_8036CA60(int pointId);        // starts the scene that was loaded
    void fn_8036CC90();                   // per-frame update of the camera
    void fn_8036CFA4();                   // hides or shows the ceiling of the map
    void fn_8036D2D0();                   // starts and ends the camera of a special attack
    int fn_8036DAF4(GameScene::HideWall* wall, const CharaTask* chara, int c, int d);
    int fn_8036DB24(GameScene::HideWall* wall, const CharaTask* chara, int from, int to,
                    const atn::Vector3* move);  // move is not used
    int fn_8036DB3C(atn::Vector3* position, int* id, CharaTask* chara);
    int fn_8036DBC0(const atn::Vector3& position, const atn::Vector3& direction, CharaTask* chara);  // opens a door in front of chara
    PlayerTask* fn_8036DDD4();            // friend in front of the player, or 0
    GimmickCommon* fn_8036E098();         // gimmick that the player can use, or 0
    bool fn_8036E170();                   // can a menu be opened
    void OpenFieldMenu(int page, int arg2);   // 0x8036E430; the name is from LastWorld_tools.rso, inferred
    void fn_8036E494();                   // opens the camp menu
    void CloseFieldMenu();                // 0x8036E624; the name is from LastWorld_tools.rso, inferred
    void fn_8036E6D4(int shopType, int arg2, int arg3);  // opens a shop
    void fn_8036E89C();                   // closes it
    void fn_8036E92C(int a);              // opens the MenuSaveTask; a is not used
    void fn_8036E964();                   // closes it
    void fn_8036E994(int arg1, int arg2, int arg3);  // opens the SelectMember
    void fn_8036EA04();                   // opens the LibraryTask
    void fn_8036EA3C();                   // closes it
    void fn_8036EA6C(int state);          // stops the game and changes mUnk54E4
    void fn_8036EE0C();                   // continues the game with the state before
    // Changes to another map: the one of the save data if there is any.
    void fn_8036F268(int mapType, int mapId, int mapSubId, int pointId, int arg5, GameSaveData* saveData, int fadeType,
                     int arg8);
    void fn_8036FB4C(int arg1);           // stops the game with a fade to black
    void fn_8036FC58();                   // continues it
    bool fn_8036FD4C();                   // is the next scene still loading
    void fn_8036FE74(atn::Vector3& position, atn::Vector3& rotation);  // where the player starts
    void fn_80370094(int no);             // sets mSceneNo; reports numbers that go back or are out of range
    void fn_80370B78(int color, int duration, int start, float depth);  // fades to a color
    void fn_80370BD0(int duration, int start, float depth);             // fades in again
    bool fn_80370C2C() const;             // is the fade finished
    void fn_80370C6C();                   // starts to pause the game, except in the areas 3 and 4
    void fn_80370CD0();                   // starts the GameOverTask
    void fn_80370F8C(int retry, GameSaveData* saveData, int arg3);  // continues after a game over
    void fn_80371164();                   // changes to the map after an arena
    void fn_803712BC();                   // back to the title
    void StartEvent();                    // 0x80371334; the name is from LastWorld_tools.rso, inferred
    void EndEvent();                      // 0x80371674; the name is from LastWorld_tools.rso, inferred
    void fn_80373118();                   // one more frame before the fades start
    void fn_803729B4(CharaTask* chara);   // the same after a network battle, with the players of the other side
    void fn_803727DC();                   // ends the display of the members
    void fn_803731E8();                   // starts the view of the battlefield
    void fn_803737C0();                   // ends the view of the battlefield
    void fn_80373AE8();                   // its update
    void fn_80373F78();                   // starts it if it is possible
    void fn_80373FC4();
    void fn_803743AC();                   // ends the view of the battlefield at once
    void fn_80374710(int pointId);        // turns the camera to the player or to a point
    void fn_80374964(int state);          // 0 = a battle starts, else it ends
    void fn_803748E0(int arg1);
    void fn_80371790();                   // calculates and shows the skills that the members have learned
    void fn_80374D64();                   // tutorials for the skills that the members have learned
    void fn_80375194(int id, int no, float length);
    // 0x8037529C; the name and the arguments are from LastWorld_tools.rso.
    void StartFadeCapture(unsigned int colorStart, unsigned int colorEnd, int start, int hold, int duration);
    bool fn_803752F4(const char* name);   // is the dungeon finished; true for other maps
    bool fn_803754F0();                   // is the current map a dungeon that was entered again
    bool IsFinishedDungeon(int mapType, int mapNo, int subNo);  // inlined; the name is descriptive
    void UpdateDungeonFinished() {
        mUnk5698 = mUnk5694 = IsFinishedDungeon(mOption.mMapType, mOption.mMapId, mOption.mMapSubId);
    }
    bool fn_8037587C(int mapType, int mapNo, int subNo);  // is the dungeon finished and can be entered again
    int fn_80375B78(bool arg1);           // level that is set for the enemies of the dungeon, 0 if none
    int fn_80375D0C();                    // level that the difficulty and the map add
    int fn_803761A4() const;              // 1
    void fn_80376254(int arg1, int arg2);
    void fn_80376568();                   // ends the tutorial
    void fn_80376730();                   // starts the automatic save
    bool fn_8036823C() const;             // area 1, or area 2 with map 0x44 and sub number 1
    void fn_80373164(CharaTask* chara, const atn::Vector3& position, int arg2);  // passes a hit to mUnkD18
    void fn_803750E4(int index);          // sets a global flag to 1 if it is 0
    // Lets the character use what is in front of it (0x8036DBC0).
    bool fn_80375184() const;             // mUnk5638 == 0; 28 callers
    void fn_80371320(PlayerTask* player);         // passes the value to the GamePauseTask
    bool fn_8036DAA8(CharaTask* chara);   // sets mUnk56D8 if nothing else is running
    void fn_8037177C();                   // clears mUnk5768, mUnk5774 and mUnk5770
    bool fn_803754C4() const;             // the camp menu exists and is not frozen
    bool fn_80376150() const;              // the map exists, flag 4 is 0 and the area of the map is not 1
    const AiNumbers* fn_80375254() const;              // looks up mUnk5644 and mUnk5640, then 0 and mUnk5640
    void fn_80376194(int value);          // flag 4 = !value
    bool fn_803761AC() const;             // flag 6 is 0
    bool fn_803761BC() const;             // flag 5 is 0
    bool fn_803761CC() const;             // flag 11 is 0
    int fn_803761DC() const;              // flag 2
    void fn_803761E4(int value);          // flag 13
    int fn_803761EC() const;              // flag 14
    void fn_803761F4(int value);          // flag 14
    bool fn_803761FC() const;             // flag 32 is not 0
    bool fn_80376210() const;             // flag 38 is not 0
    bool fn_80376224() const;             // flag 39 is not 0
    bool fn_80376238() const;             // flag 44 is not 0
    void fn_8037624C(int value);          // flag 44
    void fn_80376324(int no);             // starts or queues a tutorial
    void fn_803766E4();                   // deletes the tutorial popup and empties its queue

    static StageSelectData stageSelectData_;  // 0x807C8458
    // Inline; large functions call the weak copies at 0x80121F00 and 0x8013C504. The names are descriptive.
    static GameTask* GetInstance() { return instance_; }
    int GetUnk54E4() const { return mUnk54E4; }                               // 0x803D6E24, weak
    const NextSceneInfo& GetNextSceneInfo() const { return mNextSceneInfo; }  // 0x803D7058, weak
    GameScene* GetScene() { return mUnk10D8; }
    void fn_805BB598(int value) { mUnk563C = value; }  // 0x805BB598
    GameCamera& GetCamera() { return mCamera; }  // 0x80122550


    // Inlined three times in SetGlobalFlag; the name is descriptive.
    void ShowLearnedSkill(PlayerTask* player, int no);

    // Inlined in Draw; the name is descriptive.
    void DrawBattleViewButton(GameUI* ui, int type);

    static GameTask* instance_;               // 0x8087F430

    virtual ~GameTask();         // 0x80366454
    virtual bool Query();        // 0x80366E54
    virtual void LoopExecute();  // 0x80368280
    virtual void Draw();         // 0x8036B7F4

    Option mOption;                         // +0x0048
    GameCamera mCamera;                     // +0x006C
    UnkD18 mUnkD18;                         // +0x0D18
    int mSceneNo;                           // +0x10D0, chapter number; may only grow (0x80366190)
    const ChapterTable* mChapter;           // +0x10D4, entry found by area and map (0x802085E0)
    GameScene* mUnk10D8;                      // +0x10D8, current scene
    int mUnk10DC;                           // +0x10DC
    GamePauseTask* mGamePauseTask;          // +0x10E0, null in area 3 and 4
    int mGlobalFlag[GLOBAL_FLAG_LAST + 1];      // +0x10E4
    int mLocalFlag[LOCAL_FLAG_LAST + 1];       // +0x50E4
    int mUnk54E4;                           // +0x54E4, 0 = normal play, else a step of an event, menu or game over
    int mUnk54E8;                           // +0x54E8, 15
    int mUnk54EC;                           // +0x54EC
    int mFadeState;                         // +0x54F0, 1 = fading out (0x80370B78), 2 = fading in (0x80370BD0)
    GameMessageTable mUnk54F4;              // +0x54F4
    NextSceneInfo mNextSceneInfo;           // +0x550C
    int mUnk555C;                           // +0x555C
    int mUnk5560;                           // +0x5560
    int mUnk5564;                           // +0x5564
    int mUnk5568;                           // +0x5568
    atn::static_string<32, char> mUnk556C;  // +0x556C
    boost::scoped_ptr<Unk558C> mUnk558C;    // +0x558C
    Unk5590* mUnk5590;                      // +0x5590, owned
    int mUnk5594;                           // +0x5594
    int mUnk5598;                           // +0x5598
    int mUnk559C;                           // +0x559C
    int mUnk55A0;                           // +0x55A0
    int mUnk55A4;                           // +0x55A4
    atn::SoundHandle mUnk55A8;              // +0x55A8
    int mUnk55AC;                           // +0x55AC, counter (0x80373EE0)
    int mUnk55B0;                           // +0x55B0
    const db::SkillBase* mUnk55B4;          // +0x55B4, skill whose sound is played (0x80373E30)
    int mUnk55B8;                           // +0x55B8
    int mUnk55BC;                           // +0x55BC
    float mUnk55C0;                         // +0x55C0, not set by the constructor
    atn::RenderConfig::ColorMatrix mUnk55C4;         // +0x55C4, saved value of atn::RenderConfig (0x803731E8)
    int mUnk5614;                           // +0x5614, not set by the constructor
    int mUnk5618;                           // +0x5618, 2; written to +0x367B0 of BattleTask (0x803748E0)
    int mUnk561C;                           // +0x561C, 2; written to +0x367B0 of BattleTask (0x80374710)
    atn::FadeColor* mFadeColor;             // +0x5620, created by 0x8006A250
    atn::FadeCapture* mFadeCapture;         // +0x5624, created by 0x8006A5A8
    Unk5628* mUnk5628;                      // +0x5628, owned
    boost::scoped_ptr<GameSaveWriteBuffer> mSaveBuffer;  // +0x562C
    int mUnk5630;                           // +0x5630, 0 after a save was loaded, else 1
    GameSaveBackground* mGameSaveBackground;  // +0x5634
    int mUnk5638;                           // +0x5638, 1
    int mUnk563C;                           // +0x563C, -1
    int mUnk5640;                           // +0x5640, second argument of 0x8021CF08
    int mUnk5644;                           // +0x5644, first argument of 0x8021CF08
    int mUnk5648;                           // +0x5648
    int mUnk564C;                           // +0x564C
    int mUnk5650;                           // +0x5650
    int mUnk5654;                           // +0x5654
    float mUnk5658;                         // +0x5658
    int mUnk565C;                           // +0x565C
    int mUnk5660;                           // +0x5660, set when a guard finds a player (0x80182788)
    int mUnk5664;                           // +0x5664, 1
    int mUnk5668;                           // +0x5668
    int mUnk566C;                           // +0x566C
    int mUnk5670;                           // +0x5670
    int mUnk5674;                           // +0x5674, 1
    unsigned char mUnk5678[4];              // +0x5678, unknown
    NewCampTask* mCampTask;                 // +0x567C, created by 0x8052A88C
    int mUnk5680;                           // +0x5680
    int mUnk5684;                           // +0x5684
    int mUnk5688;                           // +0x5688, -1
    int mUnk568C;                           // +0x568C, -1
    atn::MotionSetRefHolder mUnk5690;       // +0x5690, preload/game_start_dg.pk (load 0x8047043C)
    int mUnk5694;                           // +0x5694
    int mUnk5698;                           // +0x5698
    int mUnk569C;                           // +0x569C
    int mUnk56A0;                           // +0x56A0
    int mUnk56A4;                           // +0x56A4
    atn::RenderConfig::MotionBlur mUnk56A8;     // +0x56A8, copy of the member of atn::RenderConfig (0x80376254)
    float mUnk56CC;                         // +0x56CC, copy of mFrameStep of atn::RenderConfig
    int mUnk56D0;                           // +0x56D0
    CharaTask* mUnk56D4;                    // +0x56D4 (0x80373164)
    CharaTask* mUnk56D8;                           // +0x56D8, set by fn_8036DAA8
    atn::LH_Xsca mBattleCameraFile;         // +0x56DC, /camera/battle/cm000_lv000_00.xsca
    int mUnk56E4;                           // +0x56E4
    int mUnk56E8;                           // +0x56E8, -1
    TutorialTask* mTutorialTask;            // +0x56EC, created by 0x805B9F54
    TutorialPopup* mTutorialPopup;          // +0x56F0, created by 0x805BC6CC
    atn::static_deque<int, 8> mUnk56F4;     // +0x56F4
    atn::static_deque<int, 8> mTutorialPopupQueue;  // +0x571C, numbers that wait for mTutorialPopup
    unsigned int mUnk5744;                  // +0x5744, counter that times the sounds of MarketTask
    int mUnk5748;                           // +0x5748, 5 after a save was loaded
    int mUnk574C;                           // +0x574C
    SelectMember* mSelectMember;            // +0x5750, created by 0x80571630
    int mUnk5754;                           // +0x5754
    int mUnk5758;                           // +0x5758
    atn::FadeColor* mUnk575C;               // +0x575C, fade at the end of the trial time (0x8036A248)
    int mUnk5760;                           // +0x5760, counter (0x80373138)
    int mUnk5764;                           // +0x5764
    int mUnk5768;                           // +0x5768
    unsigned char mUnk576C[4];              // +0x576C, unknown
    s64 mUnk5770;                           // +0x5770, time of the last frame of an event in milliseconds
};

#endif  // GAMETASK_H
