// The file of an Event::Sequence. The name of this source file is descriptive.
#include "Event/Sequence.h"

#include <string.h>

#include "Event/Manager.h"
#include "atn/File.h"
#include "db/EventTable.h"

namespace Event {

unsigned int Sequence::fn_80575F10() const {
    if (mUnk98Bit31 == 1) {
        return mFileSize;
    }
    if (mFile.IsLoading()) {
        return 0;
    }
    return mFile.GetSize();
}

const char* Sequence::fn_80575F70() {
    if (mUnk98Bit31 == 1) {
        return mFileBuffer;
    }
    if (mFile.IsLoading()) {
        return 0;
    }
    return mFile.GetBuffer();
}

void Sequence::fn_80575FD0() {
    if (mUnk98Bit31 == 1) {
        atn::FileFreeBuffer(mFileBuffer, false);
        mFileBuffer = 0;
        mFileSize = 0;
    } else {
        mFile.IsLoading();
        mFile.Release();
    }
}

void Sequence::Import(const char* name, unsigned long direct) {
    if (strstr(name, ".event") != 0) {
        CreateFromBinary(name, direct);
        if (mUnk190 == -1) {
            char text[256] = {0};
            const char* start = name;
            if (*start == '/') {
                start = name + 1;
            }
            start += strlen("event2/");
            strcpy(text, start);
            char* extension = strstr(text, ".event");
            if (extension != 0) {
                *extension = '\0';
            }
            mUnk190 = db::Event::Table::Instance()->GetIdByFilename(text);
        }
    } else {
        mUnk194 = STATE_ERROR;
        return;
    }
    if (mUnk194 == STATE_LOADED) {
        fn_8057625C();
    }
    if (Manager::s_Instance != 0) {
        Manager::s_Instance->fn_80480468(this, direct);
    }
    std::string path(name);
    mUnk2A0 = (atn::FileGetNameWithoutExtension(atn::FileGetLeaf(path)) + ".pk").c_str();
}

// Removed by the linker. Reconstructed from the string ".xml" at 0x80760D83, which stands behind the ".pk" of 0x80576034;
// the name and body are not proven. It follows the name of the ".pk" file above.
std::string Sequence::GetXmlName(const char* name) const {
    std::string path(name);
    return atn::FileGetNameWithoutExtension(atn::FileGetLeaf(path)) + ".xml";
}

void Sequence::fn_8057625C() {
    for (unsigned int i = 0; i < mCuts.size(); i++) {
        Cut* cut = mCuts[i].get();
        for (int j = 0; j < cut->GetSectionCount(); j++) {
            Section* section = cut->GetSection(j);
            if (section->mUnk14 != 0) {
                for (int k = 0; k < section->GetChannelCount(); k++) {
                    Channel* channel = section->GetChannel(k);
                    if (channel->mUnk10 != 0) {
                        for (int l = 0; l < channel->GetActionCount(); l++) {
                            Action* action = channel->GetAction(l);
                            if (action->mType == 0x10) {
                                cut->mAutoLightFixOff.mUnk00 = 1;
                            } else if (action->mType == 0x2F) {
                                cut->mAutoLightFixOff.mUnk01 = 1;
                            } else if (action->mType == 0x11) {
                                cut->mAutoLightFixOff.mUnk02 = 1;
                            } else if (action->mType == 0x12) {
                                cut->mAutoLightFixOff.mUnk03 = 1;
                            }
                        }
                    }
                }
            }
        }
    }
}

}  // namespace Event
