#include "SongManager.h"

SongManager* SongManager::instance_;

int SongManager::IsSongScene(int type, int sceneId, int subId) {
    if (type == 2 && (sceneId == 33 || sceneId == 63 || sceneId == 999)) {
        return 1;
    }
    return 0;
}

void SongManager::Draw() {}
