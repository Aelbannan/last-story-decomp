#include "atn/Loader.h"

#include "MemoryTag.h"
#include "atn/File.h"
#include "atn/MemoryManager.h"
#include "atn/PackFile.h"
#include "atn/static_vector.h"
#include "std/list.h"

#include <macros.h>
#include <revolution/DVD.h>
#include <revolution/OS.h>
#include <string.h>

// State of a decompression in parts. The members are not known.
struct UncompContext {
    unsigned char mUnk00[0x18];
};

// The decompression functions of the SDK; their names are unknown.
extern "C" {
void fn_806250D0(UncompContext* context, char* dest);                      // 0x806250D0: starts it
int fn_80625110(UncompContext* context, const char* src, unsigned long size);  // 0x80625110: decompresses the next part
void fn_806254D0(const char* src, char* dest);                             // 0x806254D0: decompresses everything
}

namespace atn {

// Reads the files from the disc, two at a time. sizeof 0x1C. The class is LoaderSDCard in LastWorld_tools.rso, with the
// same nested classes; the name here is descriptive.
class LoaderDVD {
public:
    // A file to read. sizeof 0x50.
    struct Queue {
        explicit Queue(LoadCore* core)
            : mCore(core), mSize(0), mBuffer(0), mDiscPosition(0), mOffset(0), mReadSize(0), mCompressedSize(0), mUnk3C(0),
              mUnk40(0), mIsPack(0) {}

        LoadCore* mCore;                   // +0x00
        unsigned int mSize;                // +0x04
        char* mBuffer;                     // +0x08
        unsigned long long mDiscPosition;  // +0x10
        unsigned int mOffset;              // +0x18: position in the archive
        unsigned int mReadSize;            // +0x1C: read so far
        int mCompressedSize;               // +0x20: 0 if it is not compressed
        UncompContext mUncomp;             // +0x24
        int mUnk3C;                        // +0x3C
        int mUnk40;                        // +0x40
        int mIsPack;                       // +0x44: it is an archive; these come first
        int mEntryNum;                     // +0x48
    };

    enum { STATE_FREE, STATE_READING, STATE_DONE };
    enum { STATE_NUM = 2, WORK_SIZE = 0x40000 };

    // A read that is running. sizeof 0x400B8.
    struct LoadState {
        LoadState() : mState(STATE_FREE), mDest(0), mLength(0), mOffset(0), mResult(0) {
            mAlignedWork = (char*)ROUND_UP_PTR(mWork, 32);
        }

        BOOL Read(char* dest, unsigned int length, unsigned int offset) {
            mState = STATE_READING;
            mLength = length;
            mDest = dest;
            mOffset = offset;
            mResult = 0;
            DVDFastOpen(mQueues[0]->mEntryNum, &mFileInfo);
            mFileInfo.block.userData = this;
            return DVDReadAsyncPrio(&mFileInfo, mDest, ROUND_UP(mLength, 32), mOffset, ReadCallback, 2);
        }
        void Close() {
            mState = STATE_FREE;
            mDest = 0;
            DVDClose(&mFileInfo);
        }

        int mState;                         // +0x00
        char* mDest;                        // +0x04
        unsigned int mLength;               // +0x08
        unsigned int mOffset;               // +0x0C
        int mResult;                        // +0x10
        DVDFileInfo mFileInfo;              // +0x14
        static_vector<Queue*, 16> mQueues;  // +0x50
        char mWork[WORK_SIZE + 0x20];       // +0x94: for compressed files
        char* mAlignedWork;                 // +0x400B4
    };

    // Both are inlined everywhere. Their empty strings are in the string pool of the file, so they are not defined in the
    // class.
    static LoaderDVD* GetInstance();
    LoaderDVD();

    static void ReadCallback(s32 result, DVDFileInfo* info);  // 0x8046BBE0

    void fn_8046BBF0(LoadState* state);           // 0x8046BBF0: takes the data that was read
    std::list<Queue*>::iterator fn_8046BEE4();    // 0x8046BEE4: the file to read next
    void fn_8046BF88();                           // 0x8046BF88: starts to read it

    LoadState* GetFreeState() {
        for (int i = 0; i < STATE_NUM; i++) {
            if (mStates[i].mState == STATE_FREE) {
                mActiveNum++;
                return &mStates[i];
            }
        }
        return 0;
    }

    void StartRead(LoadState* state, Queue* queue) {
        int compressedSize = queue->mCompressedSize;
        char* dest = compressedSize != 0 ? state->mAlignedWork : queue->mBuffer + queue->mReadSize;
        unsigned int length;
        if (compressedSize > 0) {
            length = mReadSize * 1024;
            if (compressedSize - queue->mReadSize < length) {
                length = compressedSize - queue->mReadSize;
            }
        } else {
            length = queue->mSize - queue->mReadSize;
        }
        if (!state->Read(dest, length, queue->mOffset + queue->mReadSize)) {
            queue->mCore->SetState(4);
            delete queue;
            state->Close();
            mActiveNum--;
        }
    }

    void Update() {
        for (int i = 0; i < STATE_NUM; i++) {
            if (mStates[i].mState == STATE_DONE) {
                fn_8046BBF0(&mStates[i]);
            }
        }
    }

    void Add(Queue* queue) {
        if (mActiveNum < STATE_NUM) {
            LoadState* state = GetFreeState();
            state->mQueues.push_back(queue);
            StartRead(state, queue);
        } else {
            mQueues.push_back(queue);
        }
    }

    static LoaderDVD* instance_;  // 0x8087F510

    std::list<Queue*> mQueues;  // +0x00
    int mActiveNum;             // +0x0C
    LoadState* mStates;         // +0x10
    int mReadSize;              // +0x14: kilobytes to read at once from a compressed file
    int mUnk18;                 // +0x18
};

LoaderDVD* LoaderDVD::instance_;

LoaderDVD* LoaderDVD::GetInstance() {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_1, "", "", 0) LoaderDVD;
    }
    return instance_;
}

LoaderDVD::LoaderDVD() : mActiveNum(0), mReadSize(0x100), mUnk18(0x40) {
    mStates = new (MEMORY_TAG_2, "", "", 0) LoadState[STATE_NUM];
}

void LoaderDVD::ReadCallback(s32 result, DVDFileInfo* info) {
    LoadState* state = (LoadState*)info->block.userData;
    state->mState = STATE_DONE;
}

void LoaderDVD::fn_8046BBF0(LoadState* state) {
    for (Queue** it = state->mQueues.begin(); it != state->mQueues.end();) {
        Queue* queue = *it;
        const char* data = state->mDest;
        bool finished;
        if (queue->mCompressedSize != 0) {
            if (state->mResult != DVD_RESULT_CANCELED) {
                if (state->mLength >= queue->mCompressedSize && queue->mReadSize == 0) {
                    fn_806254D0(data, queue->mBuffer);
                } else {
                    fn_80625110(&queue->mUncomp, data, state->mLength);
                }
            }
            unsigned int length = state->mLength;
            if (queue->mCompressedSize < length) {
                length = queue->mCompressedSize;
            }
            queue->mReadSize += length;
            finished = queue->mReadSize >= queue->mCompressedSize;
            if (finished && queue->mCompressedSize != 0) {
                DCFlushRangeNoSync(queue->mBuffer, queue->mSize);
            }
        } else {
            unsigned int length = state->mLength;
            if (queue->mSize < length) {
                length = queue->mSize;
            }
            queue->mReadSize += length;
            finished = queue->mReadSize == queue->mSize;
        }
        if (finished) {
            state->mQueues.erase(it);
            int result = state->mResult;
            queue->mBuffer[queue->mSize] = 0;
            if (result == DVD_RESULT_CANCELED) {
                queue->mCore->SetState(3);
            } else if (result < 0) {
                queue->mCore->SetState(4);
            } else {
                queue->mCore->SetState(2);
            }
            delete queue;
        } else {
            ++it;
        }
    }
    if (state->mQueues.empty()) {
        state->Close();
        mActiveNum--;
        fn_8046BF88();
    } else {
        StartRead(state, state->mQueues[0]);
    }
}

std::list<LoaderDVD::Queue*>::iterator LoaderDVD::fn_8046BEE4() {
    std::list<Queue*>::iterator next = mQueues.begin();
    unsigned long long nextPosition = (*next)->mDiscPosition + (*next)->mOffset;
    std::list<Queue*>::iterator it = mQueues.begin();
    for (++it; it != mQueues.end(); ++it) {
        unsigned long long position = (*it)->mDiscPosition + (*it)->mOffset;
        if ((*it)->mIsPack) {
            next = it;
            break;
        }
        if (position < nextPosition && (*it)->mCore != 0 && (*it)->mCore->mRefCount > 0) {
            next = it;
            nextPosition = position;
        }
    }
    return next;
}

void LoaderDVD::fn_8046BF88() {
    while (!mQueues.empty()) {
        std::list<Queue*>::iterator it = fn_8046BEE4();
        Queue* queue = *it;
        mQueues.erase(it);
        LoadCore* core = queue->mCore;
        if (core->mRefCount == 0 && strstr(core->mName, ".pk") == 0) {
            core->mFlag05 = 1;
            queue->mBuffer[queue->mSize] = 0;
            queue->mCore->SetState(3);
            delete queue;
            continue;
        }
        LoadState* state = GetFreeState();
        state->mQueues.push_back(queue);
        StartRead(state, queue);
        break;
    }
}

void Loader::fn_8046C1C8() {
    LoaderDVD::GetInstance()->Update();
}

void Loader::fn_8046C2D4(PackFile* pack, LoadCore* core, const char* name, int index) {
    pack->GetEntry(index);
    int size = pack->GetEntry(index)->mSize;
    int compressedSize = pack->GetEntry(index)->mCompressedSize;
    unsigned int bufferSize = ROUND_UP(size + 1, 32);
    char* buffer = 0;
    if (pack->mUnk70 == 0) {
        buffer = (char*)MemoryManager::Instance()->AllocFromMem2(bufferSize, 0x20, MEMORY_TAG_2, "", "", 0, 0);
    }
    const char* data = pack->GetData(index);
    if (compressedSize != 0) {
        fn_806254D0(data, buffer);
        DCFlushRangeNoSync(buffer, bufferSize);
    } else if (pack->mUnk70 == 0) {
        memcpy(buffer, data, size);
    } else {
        buffer = (char*)data;
    }
    if (pack->mUnk70 == 0) {
        buffer[size] = 0;
    }
    core->mBuffer = buffer;
    core->mBufferSize = size;
    core->SetState(2);
    if (pack->mUnk70 != 0) {
        core->mPack = pack;
    }
}

bool Loader::fn_8046C3FC(LoadCore* core) {
    const char* name = core->mName;
    int index = -1;
    int size = 0;
    int compressedSize = 0;
    int offset = 0;
    unsigned long long discPosition = 0;
    bool usePack = true;
    if (mUnk3ED8 != 0 && DVDConvertPathToEntrynum(name) >= 0) {
        usePack = false;
    }
    if (usePack) {
        for (std::list<PackFile*>::iterator it = mPreloadPacks.begin(); it != mPreloadPacks.end(); ++it) {
            int packIndex = (*it)->fn_8046FBB0(name);
            if (packIndex == -1) {
                continue;
            }
            if (!(*it)->IsLoaded()) {
                if (!(*it)->fn_80470264()) {
                    continue;
                }
                mWaitFiles.push_front(PreloadWaitFile(*it, core, name, packIndex));
                return true;
            }
            fn_8046C2D4(*it, core, name, packIndex);
            return true;
        }
    }

    LoaderDVD::Queue* queue = new (MEMORY_TAG_2, "", "", 0) LoaderDVD::Queue(core);
    if (mUnk3ED8 == 0) {
        for (std::list<PackFile*>::iterator it = mFileSystemPacks.begin(); it != mFileSystemPacks.end(); ++it) {
            index = (*it)->fn_8046FBB0(name);
            if (index != -1) {
                queue->mEntryNum = (*it)->mEntryNum;
                offset = (*it)->GetEntry(index)->mOffset;
                size = (*it)->GetEntry(index)->mSize;
                compressedSize = (*it)->GetEntry(index)->mCompressedSize;
                DVDFileInfo info;
                DVDFastOpen(queue->mEntryNum, &info);
                discPosition = (unsigned long long)info.offset << 2;
                DVDClose(&info);
                break;
            }
        }
    }
    if (index == -1) {
        queue->mEntryNum = DVDConvertPathToEntrynum(name);
        if (queue->mEntryNum == -1) {
            if (mUnk3ED8 != 0) {
                for (std::list<PackFile*>::iterator it = mFileSystemPacks.begin(); it != mFileSystemPacks.end(); ++it) {
                    index = (*it)->fn_8046FBB0(name);
                    if (index != -1) {
                        queue->mEntryNum = (*it)->mEntryNum;
                        offset = (*it)->GetEntry(index)->mOffset;
                        size = (*it)->GetEntry(index)->mSize;
                        compressedSize = (*it)->GetEntry(index)->mCompressedSize;
                        DVDFileInfo info;
                        DVDFastOpen(queue->mEntryNum, &info);
                        discPosition = (unsigned long long)info.offset << 2;
                        DVDClose(&info);
                        break;
                    }
                }
            }
            if (index == -1) {
                delete queue;
                return false;
            }
        }
        if (index == -1) {
            DVDFileInfo info;
            DVDFastOpen(queue->mEntryNum, &info);
            discPosition = (unsigned long long)info.offset << 2;
            size = info.size;
            DVDClose(&info);
        }
    }

    queue->mOffset = offset;
    queue->mCompressedSize = compressedSize;
    unsigned int bufferSize = ROUND_UP(size + 1, 32);
    queue->mIsPack = strstr(name, ".pk") != 0;
    queue->mBuffer = (char*)MemoryManager::Instance()->AllocFromMem2(bufferSize, 0x20, MEMORY_TAG_2, "", "", 0, 1);
    if (queue->mBuffer == 0) {
        delete queue;
        return false;
    }
    DCZeroRange(queue->mBuffer, bufferSize);
    queue->mSize = size;
    queue->mDiscPosition = discPosition;
    core->mBuffer = queue->mBuffer;
    core->mBufferSize = size;
    if (queue->mCompressedSize != 0) {
        fn_806250D0(&queue->mUncomp, queue->mBuffer);
    }
    LoaderDVD::GetInstance()->Add(queue);
    return true;
}

void Loader::fn_8046CBB0() {
    mUnk4044 = 0;
}

void Loader::fn_8046CBBC() {}

}  // namespace atn
