#pragma once
#ifndef GAMETASK_H
#define GAMETASK_H

#include "GameCamera.h"
#include "atn/Camera.h"
#include "atn/LH_Binary.h"
#include "atn/LH_Xsca.h"
#include "atn/Matrix4x4.h"
#include "atn/MindowsScopePtr.h"
#include "atn/SimpleArray.h"
#include "atn/SimpleVector.h"
#include "atn/SoundHandle.h"
#include "atn/Task.h"
#include "atn/Vector3.h"
#include "atn/static_deque.h"

class CharaTask;
class GameEventScript;
class GamePauseTask;
class GameSaveBackground;
class MapTask;
class NewCampTask;
class SelectMember;
class TutorialPopup;
class TutorialTask;

namespace atn {
class FadeCapture;
class FadeColor;
}  // namespace atn

// Vtable 0x8078A3D0, constructor 0x803658B8, sizeof 0x5778 (0x80365708), instance pointer 0x8087F430 (cleared by the
// destructor 0x80366454). The layout follows the constructor and the destructor; ranges that neither they nor the
// users touch are marked unknown.
class GameTask : public atn::Task {
public:
    // sizeof 0x28.
    struct Unk10D8Point {
        int mId;                   // +0x00
        atn::Vector3 mPosition;    // +0x04
        float mUnk10;              // +0x10
        float mRotationY;          // +0x14, y of the start rotation (0x8036FF8C)
        unsigned char mUnk18[16];  // +0x18, unknown
    };

    class Unk5590;  // argument of 0x80570A78
    class Unk558C;  // sizeof 0x494, constructor 0x8056B38C, destructor 0x8056B398
    class Unk5628;  // sizeof 0xFC4, constructor 0x803BAA90; starts with seven records of 0x240
    class Unk10D4;  // sizeof 0x64, entry of the table 0x8087F190 found by area and map (0x802085E0)

    // Save data that is loaded at the start. GameSaveData in LastWorld_tools.rso, sizeof 0x134A8 (memcpy 0x80365D14).
    struct SaveData {
        int mUnk0000;                    // +0x0000
        int mSceneNo;                    // +0x0004
        unsigned char mUnk0008[0x4D08];  // +0x0008, unknown
        unsigned char mMapType;          // +0x4D10
        unsigned char mMapSubId;         // +0x4D11
        unsigned short mMapId;           // +0x4D12
        unsigned char mUnk4D14[0x250];   // +0x4D14, unknown
        atn::Vector3 mPosition;          // +0x4F64, player (0x8036FEA8)
        atn::Vector3 mRotation;          // +0x4F70
        unsigned char mUnk4F7C[0xE52C];  // +0x4F7C, unknown
    };

    // sizeof 0x13560 (0x80365CC8). GameSaveWriteBuffer in LastWorld_tools.rso.
    struct SaveBuffer {
        unsigned char mUnk00[0xB8];  // +0x00, header
        SaveData mData;              // +0xB8
    };

    // Second argument of SetTask, copied to mOption. Named in LastWorld_tools.rso; the member names are descriptive.
    struct Option {
        Option()
            : mMapType(0), mMapId(0), mMapSubId(0), mSceneNo(0), mPointId(-1), mUnk14(0), mUnk18(0), mSaveData(0),
              mCallBack(0) {}

        int mMapType;                   // +0x00
        int mMapId;                     // +0x04
        int mMapSubId;                  // +0x08
        int mSceneNo;                   // +0x0C
        int mPointId;                   // +0x10, start point in the scene
        int mUnk14;                     // +0x14, set to 1 when a save is loaded
        int mUnk18;                     // +0x18
        SaveData* mSaveData;            // +0x1C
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

    // Object behind mUnk10D8, a GameScene (vtable 0x8078BC50). GameScene.h has no members yet.
    struct Unk10D8 {
        const Unk10D8Point* FindPoint(int id) const {
            for (unsigned int i = 0; i < mPoints.size(); i++) {
                if (id == mPoints[i].mId) {
                    return &mPoints[i];
                }
            }
            return 0;
        }

        // GetMap is named in LastWorld_tools.rso.
        MapTask* GetMap() const { return mMap; }

        unsigned char mUnk00[0x64];              // +0x00, unknown
        MapTask* mMap;                           // +0x64
        unsigned char mUnk68[8];                 // +0x68, unknown
        int mDefaultPointId;                     // +0x70 (0x8036FF30)
        int mUnk74;                              // +0x74
        atn::SimpleArray<Unk10D8Point> mPoints;  // +0x78
        unsigned char mUnk80[0xB4];              // +0x80, unknown
        GameEventScript* mEventScript;           // +0x134, told about changed flags (0x803AB96C)
    };

    // Camera after the last hit of a battle, sizeof 0x3B8, constructor 0x80378474. The type name is unknown; its debug
    // folder is "FinishCamera", which also names mLength, mTargetRatio, mOffsetY and mAngleOfView.
    struct UnkD18 {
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
        atn::Vector3 mUnk2FC;             // +0x2FC (0x803731C4)
        atn::Vector3 mUnk308;             // +0x308
        atn::Vector3 mUnk314;             // +0x314
        unsigned char mUnk320[0x38];      // +0x320, unknown
        int mUnk358;                      // +0x358 (0x80373198)
        int mUnk35C;                      // +0x35C
        int mUnk360;                      // +0x360
        int mUnk364;                      // +0x364
        int mUnk368;                      // +0x368
        unsigned char mUnk36C[0x28];      // +0x36C, unknown; passed to 0x80392C94
        int mUnk394;                      // +0x394, 1 (0x80373288)
        unsigned char mUnk398[0xC];       // +0x398, unknown
        int mUnk3A4;                      // +0x3A4
        int mUnk3A8;                      // +0x3A8
        float mUnk3AC;                    // +0x3AC
        float mUnk3B0;                    // +0x3B0
        int mUnk3B4;                      // +0x3B4
    };

    // Records of preload/game_start_dg.pk, sizeof 0x18, loaded by 0x803B3C10. The type name is unknown.
    struct Unk54F4 {
        // sizeof 0x38, found by its first word (0x803B3B38).
        struct Entry {
            ~Entry() {}  // 0x80366364

            int mId;                   // +0x00
            unsigned char mUnk04[52];  // +0x04, unknown
        };

        int mUnk00;                      // +0x00, with the next word an array that is freed with delete[]
        int mUnk04;                      // +0x04
        atn::SimpleArray<Entry> mUnk08;  // +0x08
        atn::LH_Binary mFile;            // +0x10
    };

    // The next scene while it is loading, sizeof 0x50. Named in LastWorld_tools.rso; the member names are descriptive.
    struct NextSceneInfo {
        atn::LH_Binary mFile;            // +0x00, flist/%s.flist
        int mMapType;                    // +0x08
        int mMapId;                      // +0x0C
        int mMapSubId;                   // +0x10
        int mPointId;                    // +0x14
        int mUnk18;                      // +0x18
        int mUnk1C;                      // +0x1C
        int mUnk20;                      // +0x20
        int mUnk24;                      // +0x24
        Unk10D8* mUnk28;                 // +0x28, the new scene
        int mUnk2C;                      // +0x2C
        SaveData* mSaveData;             // +0x30
        int mUnk34;                      // +0x34
        atn::SimpleVector<int> mUnk38;   // +0x38, one word per element, kept without duplicates (0x80368584)
        atn::SimpleVector<int> mUnk44;   // +0x44
    };

    // Copy of +0x240..+0x260 of atn::RenderConfig (0x80376254), sizeof 0x24.
    struct Unk56A8 {
        Unk56A8()
            : mUnk00(0), mUnk04(0), mUnk08(0), mUnk0C(1.0f), mUnk10(0.0f), mUnk14(0), mUnk18(0), mUnk1C(0.02f),
              mUnk20(0.02f) {}

        int mUnk00;    // +0x00
        int mUnk04;    // +0x04
        int mUnk08;    // +0x08
        float mUnk0C;  // +0x0C
        float mUnk10;  // +0x10
        int mUnk14;    // +0x14
        int mUnk18;    // +0x18
        float mUnk1C;  // +0x1C
        float mUnk20;  // +0x20
    };

    enum {
        GLOBAL_FLAG_LAST = 0xFFF,  // limit in GetGlobalFlag and SetGlobalFlag
        LOCAL_FLAG_LAST = 0xFF     // limit in GetLocalFlag and SetLocalFlag
    };

    static GameTask* SetTask(atn::Task* parent, const Option& option);  // 0x80365708

    // Inlined in 0x80183618. The name is descriptive.
    const Unk10D8Point* FindPoint(int id) { return mUnk10D8->FindPoint(id); }

    void SetShake(int frame, float x, float y) { mCamera.SetShake(frame, x, y); }

    void SetUnk8A0(CharaTask* chara) { mCamera.mTarget = chara; }

    // Flags saved with the game. Out-of-range indexes are reported by name (strings in the four functions).
    int GetGlobalFlag(int index) const;                    // 0x80370174
    void SetGlobalFlag(int index, int value, int arg2);    // 0x80370320, arg2 != 0 skips the side effects
    int GetLocalFlag(int index) const;                     // 0x80370A78
    void SetLocalFlag(int index, int value);               // 0x80370AE4

    // Map of the current scene, null while there is no scene. 76 callers.
    MapTask* GetCurrentMap();  // 0x80373148

    // The names of the methods below are not proven.
    bool fn_8036823C() const;             // area 1, or area 2 with map 0x44 and sub number 1
    void fn_80373164(CharaTask* chara, const atn::Vector3& position, int arg2);  // passes a hit to mUnkD18
    void fn_803750E4(int index);          // sets a global flag to 1 if it is 0
    bool fn_80375184() const;             // mUnk5638 == 0; 28 callers
    void fn_80371320(int value);          // passes the value to the GamePauseTask
    bool fn_8036DAA8(int value);          // sets mUnk56D8 if nothing else is running
    void fn_8037177C();                   // clears mUnk5768, mUnk5774 and mUnk5770
    bool fn_803754C4() const;             // the camp menu exists and is not frozen
    bool fn_80376150() const;             // the map exists, flag 4 is 0 and the area of the map is not 1
    int fn_80375254() const;              // looks up mUnk5644 and mUnk5640, then 0 and mUnk5640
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
    static GameTask* instance_;               // 0x8087F430

    virtual ~GameTask();         // 0x80366454
    virtual bool Query();        // 0x80366E54
    virtual void LoopExecute();  // 0x80368280
    virtual void Draw();         // 0x8036B7F4

    Option mOption;                         // +0x0048
    GameCamera mCamera;                     // +0x006C
    UnkD18 mUnkD18;                         // +0x0D18
    int mSceneNo;                           // +0x10D0, chapter number; may only grow (0x80366190)
    Unk10D4* mUnk10D4;                      // +0x10D4
    Unk10D8* mUnk10D8;                      // +0x10D8, current scene
    int mUnk10DC;                           // +0x10DC
    GamePauseTask* mGamePauseTask;          // +0x10E0, null in area 3 and 4
    int mGlobalFlag[GLOBAL_FLAG_LAST + 1];      // +0x10E4
    int mLocalFlag[LOCAL_FLAG_LAST + 1];       // +0x50E4
    int mUnk54E4;                           // +0x54E4, 0 = normal play, else a step of an event, menu or game over
    int mUnk54E8;                           // +0x54E8, 15
    int mUnk54EC;                           // +0x54EC
    int mFadeState;                         // +0x54F0, 1 = fading out (0x80370B78), 2 = fading in (0x80370BD0)
    Unk54F4 mUnk54F4;                       // +0x54F4
    NextSceneInfo mNextSceneInfo;           // +0x550C
    int mUnk555C;                           // +0x555C
    int mUnk5560;                           // +0x5560
    int mUnk5564;                           // +0x5564
    int mUnk5568;                           // +0x5568
    char mUnk556C[0x20];                    // +0x556C, only the first byte is set
    Unk558C* mUnk558C;                      // +0x558C, owned
    Unk5590* mUnk5590;                      // +0x5590, owned
    int mUnk5594;                           // +0x5594
    int mUnk5598;                           // +0x5598
    int mUnk559C;                           // +0x559C
    int mUnk55A0;                           // +0x55A0
    int mUnk55A4;                           // +0x55A4
    atn::SoundHandle mUnk55A8;              // +0x55A8
    int mUnk55AC;                           // +0x55AC, counter (0x80373EE0)
    int mUnk55B0;                           // +0x55B0
    int mUnk55B4;                           // +0x55B4
    int mUnk55B8;                           // +0x55B8
    int mUnk55BC;                           // +0x55BC
    float mUnk55C0;                         // +0x55C0, not set by the constructor
    int mUnk55C4;                           // +0x55C4
    atn::Matrix4x4 mUnk55C8;                // +0x55C8, identity
    int mUnk5608;                           // +0x5608
    int mUnk560C;                           // +0x560C
    float mUnk5610;                         // +0x5610, 1
    int mUnk5614;                           // +0x5614, not set by the constructor
    int mUnk5618;                           // +0x5618, 2; written to +0x367B0 of BattleTask (0x803748E0)
    int mUnk561C;                           // +0x561C, 2; written to +0x367B0 of BattleTask (0x80374710)
    atn::FadeColor* mFadeColor;             // +0x5620, created by 0x8006A250
    atn::FadeCapture* mFadeCapture;         // +0x5624, created by 0x8006A5A8
    Unk5628* mUnk5628;                      // +0x5628, owned
    SaveBuffer* mSaveBuffer;                // +0x562C, owned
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
    int mUnk5690;                           // +0x5690, handle of a file (load 0x8047043C, release 0x80470528)
    int mUnk5694;                           // +0x5694
    int mUnk5698;                           // +0x5698
    int mUnk569C;                           // +0x569C
    int mUnk56A0;                           // +0x56A0
    int mUnk56A4;                           // +0x56A4
    Unk56A8 mUnk56A8;                       // +0x56A8
    float mUnk56CC;                         // +0x56CC, copy of mFrameStep of atn::RenderConfig
    int mUnk56D0;                           // +0x56D0
    CharaTask* mUnk56D4;                    // +0x56D4 (0x80373164)
    int mUnk56D8;                           // +0x56D8, set by fn_8036DAA8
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
    int mUnk575C;                           // +0x575C
    int mUnk5760;                           // +0x5760, counter (0x80373138)
    int mUnk5764;                           // +0x5764
    int mUnk5768;                           // +0x5768
    unsigned char mUnk576C[4];              // +0x576C, unknown
    int mUnk5770;                           // +0x5770
    int mUnk5774;                           // +0x5774
};

#endif  // GAMETASK_H
