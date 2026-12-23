#pragma once
#ifndef TOWNTASK_H
#define TOWNTASK_H

#include "MapTask.h"
#include "atn/MathUtil.h"
#include "std/map.h"

class MiniMapTask;
class TownTpcLoader;

// Map of type 1. The town is divided into blocks with a map each; only the blocks around the position are loaded.
// sizeof 0x268 (allocation in 0x8049D704), primary vtable 0x807978C8.
class TownTask : public MapTask {
public:
    // Numbers of blocks (y * width + x), ended by -1. The name is in LastWorld_tools.rso.
    struct VisibleSet {
        VisibleSet() {
            for (int i = 0; i < 9; i++) {
                mCells[i] = -1;
            }
        }

        // Inlined in 0x805B8280; the name is descriptive.
        void Set(int width, int x0, int y0, int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4, int x5 = -1, int y5 = 0, int x6 = -1, int y6 = 0, int x7 = -1, int y7 = 0, int x8 = -1, int y8 = 0) {
            mCells[0] = y0 * width + x0;
            mCells[1] = y1 * width + x1;
            mCells[2] = y2 * width + x2;
            mCells[3] = y3 * width + x3;
            mCells[4] = y4 * width + x4;
            mCells[5] = y5 * width + x5;
            mCells[6] = y6 * width + x6;
            mCells[7] = y7 * width + x7;
            mCells[8] = y8 * width + x8;
        }

        int mCells[9];  // +0x00
    };

    // One loaded block, sizeof 0x14. The name is descriptive.
    struct Block {
        Block() : mX(-1), mY(-1), mMap(0), mLoader(0) {}

        int mActive;             // +0x00
        int mX;                  // +0x04
        int mY;                  // +0x08
        MapTask* mMap;           // +0x0C
        TownTpcLoader* mLoader;  // +0x10, npcs of the block
    };

    static TownTask* SetTask(atn::Task* parent, int type, int id, int subId);

    TownTask(atn::Task* parent, int type, int id, int subId);  // 0x805B6C60
    virtual ~TownTask();                                       // slot 0, 0x805B6EB0
    virtual bool Query();                                      // slot 1, 0x805B7220
    virtual void LoopExecute();                                // slot 2, 0x805B739C
    virtual void Draw();                                       // slot 3, 0x805B7B24

    static TownTask* GetInstance() { return instance_; }  // 0x803830A0

    void fn_805B7B08(atn::Vector3 position);                         // 0x805B7B08: starts to load around the position
    void fn_805B7B28();                                              // 0x805B7B28: reads the map file
    void fn_805B8114(const atn::Vector3& position, int* x, int* y);  // 0x805B8114: block at a position
    atn::Vector3 GetBlockCenter(int x, int y) const;                 // 0x805B81F4, name from LastWorld_tools.rso
    VisibleSet fn_805B8280(int x, int y, int first);  // 0x805B8280: blocks to load around a block
    void fn_805B8DB8(int first);                      // 0x805B8DB8: loads and deletes blocks
    int fn_805B96AC(const atn::Vector3& position);    // 0x805B96AC: is the map at the position ready

    static TownTask* instance_;  // 0x8087FA20, name from LastWorld_tools.rso

    atn::MindowsScopePtr mUnk11C;         // +0x11C, folder "Town" of the debug menu
    int mUnk120;                          // +0x120, 1 once the map file is read
    int mUnk124;                          // +0x124, 1 until the first blocks are created
    int mUnk128;                          // +0x128, set by the constructor of GameScene: waits for fn_805B7B08
    int mUnk12C;                          // +0x12C, frames until the blocks follow the position
    int mUnk130;                          // +0x130, 0: target of the camera, 1: its position
    float mBlockSize;                     // +0x134, word SIZE
    int mWidth;                           // +0x138, blocks in a row
    int mHeight;                          // +0x13C, rows
    atn::Vector3 mOrigin;                 // +0x140, word ORIGIN
    std::string mPattern;                 // +0x14C, word PATTERN: name of the map of a block
    std::string mPath;                    // +0x158, word MAPS
    float mUnk164;                        // +0x164, the active block changes outside of this part of its size
    atn::Vector3 mPosition;               // +0x168
    int mBlockX;                          // +0x174, active block
    int mBlockY;                          // +0x178
    Block mBlocks[9];                     // +0x17C
    std::map<int, VisibleSet> mVisible;   // +0x230, word BLOCKVIS: blocks to load for a block
    std::map<int, VisibleSet> mShow;      // +0x240, word BLOCKSHOW: blocks to draw for a block
    int mUnk250;                          // +0x250, debug menu "Width"
    int mUnk254;                          // +0x254, debug menu "Height"
    MiniMapTask* mMiniMap;                // +0x258, created by 0x804A7EA4
    std::vector<int> mUnk25C;             // +0x25C, never filled here; the type is unknown

    // Inlined functions; the names are descriptive.
    // Is the position in the block, made larger by the scale.
    bool IsInBlock(int x, int y, float scale) const {
        float minX = mBlockSize * (x - (scale - 1.0f) * 0.5f) + mOrigin.x;
        float minZ = mBlockSize * (y - (scale - 1.0f) * 0.5f) + mOrigin.z;
        float maxX = mBlockSize * scale + minX;
        float maxZ = mBlockSize * scale + minZ;
        if (mPosition.x >= minX && mPosition.x <= maxX && mPosition.z >= minZ && mPosition.z <= maxZ) {
            return true;
        }
        return false;
    }
};

#endif  // TOWNTASK_H
