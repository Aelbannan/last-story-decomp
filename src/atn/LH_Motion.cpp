#include "atn/LH_Motion.h"

#include "atn/ChunkFile.h"
#include "atn/LoadMotion.h"
#include "atn/Loader.h"
#include "atn/MotionChunk.h"
#include "std/basic_string.h"

#include <string.h>

extern "C" {
char* strrchr(const char* str, int ch);  // missing in the header of the library
unsigned int fn_800DC500(const unsigned char* data, unsigned int size);  // checksum
}

namespace atn {

// Descriptive name.
static inline const char* GetFileName(const char* path) {
    const char* separator = strrchr(path, '\\');
    if (separator == 0) {
        separator = strrchr(path, '/');
        if (separator == 0) {
            return path;
        } else {
            return separator + 1;
        }
    } else {
        return separator + 1;
    }
}

LoadMotion::LoadMotion(const char* name) : LoadCore(name), mMotionCrc(0), mUnk60(0) {
    std::string path = name;
    std::string::size_type pos = path.rfind('/');
    if (pos != std::string::npos) {
        path = path.substr(pos + 1);
    }
    pos = path.rfind('.');
    if (pos != std::string::npos) {
        path.erase(pos);
    }
    mMotionCrc = fn_800DC500((const unsigned char*)path.c_str(), path.size());

    const char* fileName = GetFileName(name);
    if (strlen(fileName) > 3 && fileName[0] == 'f' && fileName[1] == 'c' && fileName[2] == '_') {
        mUnk60 = 4;
    } else {
        mUnk60 = -1;
    }
}

LoadMotion::~LoadMotion() {}

void LoadMotion::VFunc01() {
    if (mState == 2) {
        SetState(3);
        ChunkFile file;
        file.fn_804714B0(mBuffer, mBufferSize, ChunkFile::Callback(), 0);
    }
}

void LH_Motion::VFunc01(const char* name) {
    Release();
    mCore = Loader::sInstance->Request<LoadMotion>(name, 1);
}

MotionChunk* LH_Motion::fn_80476884() const {
    if (mCore != 0) {
        return mCore->mBuffer != 0 ? GetFirstChunk<MotionChunk>(mCore->mBuffer) : 0;
    }
    return 0;
}

unsigned int LH_Motion::GetNameCrc() const {
    return mCore != 0 ? ((LoadMotion*)mCore)->mMotionCrc : 0;
}

int LH_Motion::fn_804768D0() const {
    return mCore != 0 ? ((LoadMotion*)mCore)->mUnk60 : 0;
}

} // namespace atn
