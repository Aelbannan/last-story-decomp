#include "atn/MotionDBHandle.h"

#include <string.h>

#include "atn/MemoryManager.h"
#include "atn/Model.h"
#include "atn/ModelChunk.h"
#include "atn/Motion.h"
#include "std/map.h"

extern "C" unsigned int fn_800DC500(const unsigned char* data, unsigned int size);  // checksum

namespace atn {

// The numbers of the curves of a motion for the nodes of a model. Equal lists are stored once. The names of this class
// and of its members are descriptive.
class MotionDB {
public:
    typedef unsigned long long Key;

    // List that several pairs of a model and a motion use, with the number of the pairs.
    typedef std::pair<short*, int> List;
    // Key of the list of a model and a motion, with the number of the handles.
    typedef std::pair<Key, int> Pair;
    struct Result {
        Result(short* curveNos, Key key) : mCurveNos(curveNos), mKey(key) {}

        short* mCurveNos;  // +0x00
        Key mKey;          // +0x08
    };

    static MotionDB& GetInstance() {
        static MotionDB instance;
        return instance;
    }

    Result fn_800A130C(Model* model, Motion& motion);  // 0x800A130C
    // Inlined in 0x800A0A68 and 0x800A1060.
    void Release(Key key) {
        PairMap::iterator pair = mPairs.find(key);
        if (--pair->second.second <= 0) {
            Key listKey = pair->second.first;
            ListMap::iterator list = mLists.find(listKey);
            if (--list->second.second <= 0) {
                delete[] list->second.first;
                mLists.erase(list);
            }
            mPairs.erase(pair);
        }
    }

private:
    typedef std::map<Key, List> ListMap;
    typedef std::map<Key, Pair> PairMap;

    ListMap mLists;  // +0x00
    PairMap mPairs;  // +0x10
};

extern "C" void fn_800A09D0(short* curveNos, const Model* model, const Motion& motion) {
    const ModelChunk* chunk = model->mLod[0].mChunk;
    int nodeCount = chunk->mNodeCount;
    const ModelChunk::NodeName* names = chunk->mNodeNames;
    int firstNo = 0;
    for (int i = 0; i < nodeCount; i++) {
        int nodeNo = names[i].mNodeNo;
        if (motion.IsLoaded()) {
            int curveNo = motion.fn_800A05AC(names[i].mCrc, firstNo);
            curveNos[nodeNo] = curveNo;
            if (curveNo != -1) {
                firstNo = curveNo;
            }
        } else {
            curveNos[nodeNo] = -1;
        }
    }
}

void MotionDBHandle::fn_800A0A68(Model* model, Motion& motion) {
    if (mUnk00 != 0) {
        MotionDB::GetInstance().Release(mUnk00);
    }
    MotionDB::Result result = MotionDB::GetInstance().fn_800A130C(model, motion);
    mUnk08 = result.mCurveNos;
    mUnk00 = result.mKey;
}

void MotionDBHandle::fn_800A1060() {
    if (mUnk00 != 0) {
        MotionDB::GetInstance().Release(mUnk00);
    }
    mUnk00 = 0;
    mUnk08 = 0;
}

// Hash of a block of characters (djb2). Inlined in 0x800A130C, the name is descriptive.
static inline unsigned int GetHash(const char* data, int size) {
    unsigned int hash = 5381;
    for (int i = 0; i < size; i++) {
        hash += (hash << 5) + data[i];
    }
    return hash & 0x7FFFFFFF;
}

MotionDB::Result MotionDB::fn_800A130C(Model* model, Motion& motion) {
    unsigned int modelCrc = model->fn_8008B138();
    Key key = (Key)motion.mHandle.GetNameCrc() << 32 | modelCrc;
    PairMap::iterator pair = mPairs.find(key);
    if (pair == mPairs.end()) {
        short curveNos[256];
        int nodeCount = model->mLod[0].mChunk->mNodeCount;
        fn_800A09D0(curveNos, model, motion);
        int size = nodeCount * sizeof(short);
        unsigned int crc = fn_800DC500((const unsigned char*)curveNos, size);
        Key listKey = (Key)GetHash((const char*)curveNos, size) << 32 | crc;
        ListMap::iterator list = mLists.find(listKey);
        if (list == mLists.end()) {
            short* copy = new (MEMORY_TAG_6, "", "", 0) short[nodeCount];
            memcpy(copy, curveNos, size);
            mLists[listKey] = std::make_pair(copy, 1);
            mPairs[key] = std::make_pair(listKey, 1);
            return Result(copy, key);
        }
        mPairs[key] = std::make_pair(listKey, 1);
        List& shared = mLists[listKey];
        shared.second++;
        return Result(shared.first, key);
    }
    pair->second.second++;
    return Result(mLists[pair->second.first].first, key);
}

}  // namespace atn
