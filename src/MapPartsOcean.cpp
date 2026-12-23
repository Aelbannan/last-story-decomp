#include "MapPartsOcean.h"
#include "MemoryTag.h"
#include "atn/MindowsFolder.h"

extern "C" int sprintf(char* buffer, const char* format, ...);

MapPartsOcean* MapPartsOcean::SetTask(atn::Task* parent, int type, atn::CsvTab& csv) {
    if (parent != 0) {
        return new (MEMORY_TAG_12, "", "", 0) MapPartsOcean(parent, type, csv);
    }
    return 0;
}

void MapPartsOcean::Slot5(atn::MindowsFolder* folder) {
    for (int i = 0; i < 2; i++) {
        char name[0x100];
        sprintf(name, "Wave %d\n", i);
        atn::MindowsFolder* wave = folder->AddFolder(name);
        wave->AddFloat("Amplitude", &mWaves[i].mAmplitude, -10000.0f, 10000.0f, 0.01f, 0, 0);
        wave->AddFloat("Period", &mWaves[i].mPeriod, -10000.0f, 10000.0f, 0.01f, 0, 0);
        wave->AddRadian("Phase", &mWaves[i].mPhase, -10000.0f, 10000.0f, 0.01f, 0, 0);
    }
}

MapPartsOcean::~MapPartsOcean() {}

bool MapPartsOcean::Query() {
    if (mModel.IsLoading() == 0) {
        mNodeNo[0] = mModel.GetNodeNoByName("joint1", 0);
        mNodeNo[1] = mModel.GetNodeNoByName("joint2", 0);
        return true;
    }
    return false;
}
