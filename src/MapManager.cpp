#include "MapManager.h"

#include "AreaEffConfig.h"
#include "GameTask.h"
#include "MP/Manager2.h"
#include "MapTask.h"
#include "MemoryTag.h"
#include "atn/RenderManager.h"

inline MapManager::MapManager(atn::Task* parent) : atn::Task(parent), mUnk14C(0) {
    atn::RenderManager::instance_->fn_8049103C(fn_804914BC, this);
}

MapManager* MapManager::SetTask(atn::Task* parent) {
    if (parent != 0 && instance_ == 0) {
        instance_ = new (MEMORY_TAG_12, "", "", 0) MapManager(parent);
    }
    return instance_;
}

MapManager::~MapManager() {
    instance_ = 0;
    atn::RenderManager::instance_->fn_8049103C(atn::RenderManager::SceneCallback(), 0);
}

bool MapManager::Query() {
    return IsChildTaskAllQueried();
}

void MapManager::AddMap(MapTask* map) {
    mMapTasks.push_back(map);
}

void MapManager::RemoveMap(MapTask* map) {
    MapTask** it = std::find(mMapTasks.begin(), mMapTasks.end(), map);
    if (it != mMapTasks.end()) {
        mMapTasks.erase(it);
    }
}

// Not written: 0x804914BC, the callback for atn::RenderManager, and 0x80491528, which calls a function for every area.

MapPartsArea::Area* MapManager::FindArea(atn::Sphere sphere) {
    if (mUnk14C != 0) {
        for (MapTask** it = mMapTasks.begin(); it != mMapTasks.end(); ++it) {
            MapTask* map = *it;
            if (mUnk14C == map->mType) {
                MapPartsArea* area = map->GetCurrentArea();
                if (area != 0) {
                    return area->mAreas[0];
                }
            }
        }
    } else {
        for (MapTask** it = mMapTasks.begin(); it != mMapTasks.end(); ++it) {
            MapTask* map = *it;
            if (map->mType != 6 && map->mUnk0F8 == 0 && (lbl_8087F610 == 0 || map->mType != 0) &&
                map->mBox.fn_800709F4(sphere)) {
                MapPartsArea* area = map->GetCurrentArea();
                if (area != 0) {
                    MapPartsArea::Area* found = area->fn_804962B0(sphere);
                    if (found != 0) {
                        return found;
                    }
                }
            }
        }

        if (GameTask::instance_ != 0) {
            MapTask* map = GameTask::instance_->GetCurrentMap();
            if (map != 0 && map->mAreaIndex != 0) {
                MapPartsArea* area = map->GetCurrentArea();
                if (area != 0 && !area->mAreas.empty() && map->mUnk0F8 == 0) {
                    return area->mAreas[0];
                }
                for (MapTask** it = mMapTasks.begin(); it != mMapTasks.end(); ++it) {
                    MapTask* other = *it;
                    if (other->mType != 6 && other->mUnk0F8 == 0) {
                        MapPartsArea* otherArea = other->GetCurrentArea();
                        if (otherArea != 0 && !otherArea->mAreas.empty()) {
                            return otherArea->mAreas[0];
                        }
                    }
                }
            }
        }
    }

    for (unsigned int i = 0; i < mAreas.size(); i++) {
        if (mAreas[i] != 0) {
            MapPartsArea::Area* found = mAreas[i]->fn_804962B0(sphere);
            if (found != 0) {
                return found;
            }
        }
    }

    float squareRadius = sphere.mRadius * sphere.mRadius;
    for (unsigned int i = 0; i < mAreas.size(); i++) {
        MapPartsArea* area = mAreas[i];
        if (area != 0) {
            for (std::vector<MapPartsArea::Area*>::iterator it = area->mAreas.begin(); it != area->mAreas.end(); ++it) {
                for (unsigned int j = 0; j < (*it)->mBoxes.size(); j++) {
                    const atn::AABB& box = (*it)->mBoxes[j];
                    float min = (box.mMin - sphere.mCenter).GetSquareLength();
                    float max = (box.mMax - sphere.mCenter).GetSquareLength();
                    if (min < squareRadius && max < squareRadius) {
                        return *it;
                    }
                }
            }
        }
    }
    return 0;
}

atn::Color MapManager::fn_80491D50(const atn::Sphere& sphere) {
    MapPartsArea::Area* area = FindArea(sphere);
    if (area != 0 && area->mEffConfig != 0) {
        return *area->mEffConfig->fn_80043014(2, 0);
    }
    return atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
}

atn::Color MapManager::fn_80491DF8(const atn::Sphere& sphere) {
    MapPartsArea::Area* area = FindArea(sphere);
    if (area != 0 && area->mEffConfig != 0) {
        return *area->mEffConfig->fn_80043014(3, 0);
    }
    return atn::Color(1.0f, 1.0f, 1.0f, 1.0f);
}
