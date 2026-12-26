#include "atn/Crc.h"
#include "atn/LoadEfp.h"
#include "atn/MatrixUtil.h"
#include "atn/StringUtil.h"
#include "atn/Unk800E0CF0.h"

#include <stdio.h>

namespace atn {

// 0x8024373C
EfpData::EfpData() : mState(0), mUnk0C(0), mUnk10(0) {}

// 0x802437B4
void EfpData::fn_802437B4(const char* name) {
    mState = 1;
}

// 0x802437C0
void EfpData::fn_802437C0() {
    mEntries.Destroy();
    mState = 0;
}

// 0x80243814
int EfpData::fn_80243814(char* buffer, unsigned int size) {
    switch (mState) {
        case 1:
            fn_802438D4(buffer, size);
            mState = 2;
            // fall through
        case 2:
            for (unsigned int i = 0; i < mEntries.size(); i++) {
                if (mEntries[i].mFile.IsLoading()) {
                    return 1;
                }
            }
            fn_802440F0();
            mState = 3;
            break;
    }
    return 0;
}

// 0x802438C4
EfpData::Entry& EfpData::fn_802438C4(unsigned int no) {
    return mEntries[no];
}

// 0x802438D4: reads the XML text of the file
void EfpData::fn_802438D4(const char* text, unsigned int size) {
    // Which element the text is in. The names are descriptive.
    enum { STATE_SEQUENCE = 0, STATE_EFFECT = 1, STATE_THROW = 2 };

    Unk800E0CF0 reader(text, size);
    int no = 0;
    int state = STATE_SEQUENCE;
    int version = 1;
    mUnk10 = 0;
    while (reader.fn_800E0D54()) {
        Unk800E0CF0::Type type = reader.GetType();
        if (type == Unk800E0CF0::TYPE_ELEMENT) {
            std::string name = reader.fn_800E0F84();
            switch (state) {
                case STATE_SEQUENCE:
                    if (name == "EffectSequencer") {
                        version = atoi(reader.fn_800E114C(0).c_str());
                    } else if (name == "EffectLine") {
                        mEntries.Create(atoi(reader.fn_800E114C(0).c_str()), MEMORY_TAG_7, "EffectLine");
                    } else if (name == "Effect") {
                        char path[256];
                        sprintf(path, "%s", reader.fn_800E114C(0).c_str());
                        fn_802438C4(no).mFile.LoadRequest(path);
                        fn_802438C4(no).mUnk00 = atoi(reader.fn_800E114C(1).c_str());
                        state = STATE_EFFECT;
                    }
                    break;
                case STATE_EFFECT:
                    if (name == "Frame") {
                        fn_802438C4(no).mStart = atoi(reader.fn_800E114C(0).c_str());
                        fn_802438C4(no).mEnd = atoi(reader.fn_800E114C(1).c_str());
                        mUnk10 = mUnk10 > fn_802438C4(no).mEnd ? mUnk10 : fn_802438C4(no).mEnd;
                    } else if (name == "Pos") {
                        fn_802438C4(no).mPosition.x = atof(reader.fn_800E114C(0).c_str());
                        fn_802438C4(no).mPosition.y = atof(reader.fn_800E114C(1).c_str());
                        fn_802438C4(no).mPosition.z = atof(reader.fn_800E114C(2).c_str());
                    } else if (name == "Rot") {
                        fn_802438C4(no).mRotation.x = atof(reader.fn_800E114C(0).c_str());
                        fn_802438C4(no).mRotation.y = atof(reader.fn_800E114C(1).c_str());
                        fn_802438C4(no).mRotation.z = atof(reader.fn_800E114C(2).c_str());
                        fn_80243EF8(fn_802438C4(no).mRotation);
                    } else if (name == "Scl") {
                        fn_802438C4(no).mScale = atof(reader.fn_800E114C(0).c_str());
                    } else if (name == "Color") {
                        fn_802438C4(no).mColor.a = atof(reader.fn_800E114C(0).c_str());
                        fn_802438C4(no).mColor.r = atof(reader.fn_800E114C(1).c_str());
                        fn_802438C4(no).mColor.g = atof(reader.fn_800E114C(2).c_str());
                        fn_802438C4(no).mColor.b = atof(reader.fn_800E114C(3).c_str());
                    } else if (name == "Parent") {
                        fn_802438C4(no).mType = atoi(reader.fn_800E114C(0).c_str());
                        std::string node = reader.fn_800E114C(1);
                        fn_802438C4(no).mNodeId = crc32(node.c_str());
                        fn_802438C4(no).mUnk40 = atoi(reader.fn_800E114C(3).c_str());
                        fn_802438C4(no).mUnk44 = atoi(reader.fn_800E114C(4).c_str());
                        if (version < 2 && fn_802438C4(no).mUnk44 == 0) {
                            fn_802438C4(no).mUnk44 = -1;
                        }
                    } else if (name == "Throw") {
                        state = STATE_THROW;
                    } else if (name == "Erase") {
                    }
                    break;
            }
        } else if (type == Unk800E0CF0::TYPE_END_ELEMENT) {
            std::string name = reader.fn_800E0F84();
            switch (state) {
                case STATE_EFFECT:
                    if (name == "Effect") {
                        state = STATE_SEQUENCE;
                        no++;
                    }
                    break;
                case STATE_THROW:
                    if (name == "Throw") {
                        state = STATE_EFFECT;
                    }
                    break;
            }
        }
        reader.fn_800E0D70();
    }
}

// 0x802440F0: finds out how long the effects last
void EfpData::fn_802440F0() {
    mUnk0C = 1;
    for (unsigned int i = 0; i < mEntries.size(); i++) {
        const Entry& entry = mEntries[i];
        if (entry.mUnk00 != 0) {
            int length = entry.mEnd - entry.mStart;
            int frame = entry.mFile.fn_80237784(length < 0 ? 0 : length);
            if (frame == 0) {
                mUnk0C = 0;
                break;
            }
            mUnk0C = mUnk0C > frame + entry.mStart ? mUnk0C : frame + entry.mStart;
        }
    }
    if (mUnk0C < mUnk10) {
        mUnk10 = mUnk0C;
    }
}

}  // namespace atn
