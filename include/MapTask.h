#pragma once
#ifndef MAPTASK_H
#define MAPTASK_H

#include "atn/AABB.h"
#include "atn/AABBTree.h"
#include "atn/Color.h"
#include "atn/Csv.h"
#include "atn/LH_Binary.h"
#include "atn/LH_Xsca.h"
#include "atn/LoadMotionSet.h"
#include "atn/MindowsScopePtr.h"
#include "atn/Task.h"
#include "atn/static_vector.h"
#include "MapPartsArea.h"
#include "MapPartsLocatorSet.h"
#include "db/MapTable.h"
#include "std/basic_string.h"
#include "std/vector.h"

namespace gs {
struct CameraBox;
}
class MapPartsArea;
class MapPartsBase;
namespace db {
struct MapIDTable;
}

// One loaded map. sizeof 0x120 (allocations in 0x8049D68C and 0x8049D704), primary vtable 0x80790740.
// 0x8049D704 creates a TownTask instead for maps of type 1.
// The names of the members are descriptive, unless a comment says something else.
class MapTask : public atn::Task {
public:
    // Values of mType, also of the map types in other classes. Names from s_MapTypeSelection of the event sequences;
    // the letters are those of the file names.
    enum {
        MAP_TYPE_WORLD = 0,    // "wd"
        MAP_TYPE_TOWN = 1,     // "tw"
        MAP_TYPE_DUNGEON = 2,  // "dg"
        MAP_TYPE_MP_COOP = 3,  // "mp"
        MAP_TYPE_MP_PVP = 4,
        MAP_TYPE_5 = 5,        // never made, only compared with
        MAP_TYPE_6 = 6         // as 5
    };
    // Allocate and construct; return 0 without a parent. The second one builds the file name from the ids.
    static MapTask* SetTask(atn::Task* parent, const char* fileName);         // 0x8049D68C
    static MapTask* SetTask(atn::Task* parent, int type, int id, int subId);  // 0x8049D704

    MapTask(atn::Task* parent, const char* fileName);         // 0x8049D7E4
    MapTask(atn::Task* parent, int type, int id, int subId);  // 0x8049D974
    virtual ~MapTask();                                       // slot 0, 0x8049DDD8
    virtual bool Query();                                     // slot 1, 0x8049DEE4
    virtual void Execute();                                   // slot 2, 0x8049EBAC
    virtual void Draw();                                      // slot 3, 0x8049ED6C

    int GetMapType() const { return mType; }
    void SetMapType(int type) { mType = type; }  // 0x8052ACD4, name descriptive
    int GetMapId() const { return mId; }  // 0x803EFDA4
    int GetMapSubId() const { return mSubId; }

    void SetBox(const atn::AABB& box) { mBox = box; }  // inlined in 0x80424254, name descriptive

    // Area that is in use: during a change the current one, else the one of the debug menu. Descriptive name.
    MapPartsArea* GetCurrentArea() const {
        if (mCurrentArea != 0 && mAreaIndex != mLastAreaIndex) {
            return mCurrentArea;
        }
        if (IsAreaIndex(mAreaIndex)) {
            return mAreas[mAreaIndex];
        }
        return 0;
    }
    int GetAreaCount() const { return mAreas.size(); }  // inlined in 0x803AAC60; the name is descriptive
    bool IsAreaIndex(int index) const { return 0 <= index && index < (int)mAreas.size(); }

    // Writes the name of the map, "wd%03d_%02d" for example. Named in LastWorld_tools.rso.
    static int GetMapNameFromId(char* name, int type, int id, int subId);  // 0x8049D52C

    // Writes the name without the sub id: "wd%03d", "tw%02d", "dg%03d" or "mp%03d". Returns 0 for an
    // unknown type. The name of the function is descriptive.
    static int GetMapGroupName(char* name, int type, int id, int subId);  // 0x8049D5DC, subId is not used

    // True for the maps that set RenderConfig::mNoDepth.
    static int IsNoDepthMap(int type, int id, int subId);  // 0x8049D2E4, name descriptive

    // Reads the map file: one line for each part or setting. With a second argument that is not 0, a line replaces the
    // part with the same name. Named in LastWorld_tools.rso.
    void CreateParts(atn::CsvTab& csv, int update);  // 0x8049F4F4

    void SetPartsScenes();  // 0x8049E480, name descriptive: gives the parts the scenes of the current area
    void ReadMapFile();  // 0x8049ED90, name descriptive: sets the render settings back and reads the map file
    // Loads the camera settings of a level; a negative second argument keeps the last one.
    void SetCameraLevel(int level, int frames, int cameraKind, const gs::CameraBox* box);  // 0x804A04AC, name descriptive
    // Freezes the parts that hide the view from the position, or melts all of them.
    void SetHidingPartsVisible(int show, const atn::Vector3& position);  // 0x804A0580, name descriptive
    MapLocatorInstance* FindLocator(const std::string& name);  // 0x804A0614, name descriptive, 0 if there is none
    void GetBuildings(std::vector<MapLocatorInstance*>& result);  // removed by the linker, see the source
    MapPartsBase* FindParts(int type, const char* fileName);                          // 0x804A06B4, name descriptive
    MapPartsBase* FindParts(int type, unsigned int nameCrc);                          // 0x804A0BCC, name descriptive
    void SetPartsVisible(const char* name, int visible);                              // 0x804A0E18, name descriptive
    void SetPartsVisible(unsigned int nameCrc, int visible);                          // 0x804A0E90, name descriptive: the same by the CRC of the name
    void ChangeArea(MapPartsArea* area);                                              // 0x804A0EFC, name descriptive
    void ChangeArea(int index, float blend, float speed);                             // 0x804A0F58, name descriptive
    bool IsAreaBlendEnd() const { return mAreaBlend >= 1.0f; }  // inlined in 0x805363F8, the name is descriptive
    void UpdateArea();                                                                // 0x804A0F80, name descriptive: mixes two areas
    void LoadAreaFromFlags();                                                         // 0x804A1C4C, name descriptive: from the flags
    void SaveAreaToFlags();                                                           // 0x804A1D2C, name descriptive: to the flags

    // Listener of the debug menu entry "Enable".
    static void OnChangeEnable(void* listener, void* value);  // 0x8049D264, name descriptive

    // Inlined in CreateParts; the names are descriptive.
    void AddParts(MapPartsBase* part);
    void DeleteParts(MapPartsBase* part);

    // Weak functions in the game, the names are descriptive.
    bool IsCameraLevelChanged() const { return mCameraLevel != mDefaultCameraLevel; }  // inlined in 0x803C1CAC; the name is descriptive
    int GetCameraLevel() const { return mCameraLevel; }             // 0x80339F7C
    void SetDefaultCameraLevel(int level) { mDefaultCameraLevel = level; }  // 0x80339F84
    int IsRenderLocked() const { return mIsRenderLocked; }          // inlined in 0x8049DEE4; the name is descriptive

    int mType;                                       // +0x048: 0 wd, 1 tw, 2 dg, 3 and 4 mp
    int mId;                                         // +0x04C
    int mSubId;                                      // +0x050
    const db::MapIDTable* mMapIdTable;               // +0x054: 0 if there is none
    atn::LH_Binary mMapFile;                         // +0x058: /database/map/%s.map or .twn
    atn::LH_Binary mCameraFile;                      // +0x060: /database/camera/%s.csv
    atn::LH_Xsca mAmbientCamera;                     // +0x068: /camera/ambient/%s.xsca
    MapPartsBase* mParts;                            // +0x070: head of the list linked by MapPartsBase::mNext
    int mIsLoaded;                                   // +0x074: 1 once the map file is parsed
    atn::Color mClearColor;                          // +0x078: option CLEAR_COLOR
    atn::AABB mBox;                                  // +0x088: union of the boxes of the parts
    atn::static_vector<MapPartsArea*, 8> mAreas;     // +0x0A0
    MapPartsArea* mCurrentArea;                      // +0x0C4
    atn::MindowsScopePtr mMindows;                   // +0x0C8
    atn::MindowsFolder* mFolder;                     // +0x0CC: result of mMindows.CreateFolder
    atn::AABBTree mTree;                             // +0x0D0
    int mCameraLevel;                                // +0x0E0: second argument of 0x804A04AC
    int mCameraFadeFrame;                            // +0x0E4: third argument of 0x804A04AC
    int mDefaultCameraLevel;                         // +0x0E8, level outside of all camera boxes
    int mHasCeiling;                                 // +0x0EC: set if HasCeiling of a part returns non-zero
    float mNearEnd;                                  // +0x0F0: RenderConfig::mDof.mNearEnd
    int mIsRenderLocked;                             // +0x0F4: if set, the file does not change the render settings
    int mIsTown;                                     // +0x0F8
    atn::MotionSetRefHolder mUnk0FC;                 // +0x0FC: counted reference; nothing here sets it; never used
    int mUnk100;                                     // +0x100, only set by the constructor
    int mBrightness;                                 // +0x104: debug menu "Brightness", 1 for the ids 48 and 54
    int mAreaIndex;                                  // +0x108: debug menu "AreaChange/Index"
    int mLastAreaIndex;                              // +0x10C: compared with mAreaIndex
    float mAreaBlend;                                // +0x110: debug menu "AreaChange/Blend"
    float mAreaBlendSpeed;                           // +0x114: debug menu "AreaChange/BlendSpeed", 0.01
    int mEnabled;                                    // +0x118: debug menu "Enable", 1
};

#endif  // MAPTASK_H
