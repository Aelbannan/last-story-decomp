#pragma once
#ifndef CHR_CONTROL_EXTERN_H
#define CHR_CONTROL_EXTERN_H

#include "BattleTask.h"
#include "CharaStatus.h"
#include "Config.h"
#include "atn/Model.h"
#include "atn/RenderConfig.h"
#include "atn/SE.h"
#include "atn/Vector3.h"

class CharaTask;
class GameBgm;
class GimmickCommon;
class Np131LivingArmor;

namespace MP {
class Manager2;
}

// Functions that are not decompiled yet, called through their current symbols.
extern "C" {
int fn_801231D0(ConfigKeyInput* input, int button);
void fn_804DA694(MP::Manager2* manager);
void fn_8054770C(Np131LivingArmor* armor, GimmickCommon* gimmick);
}

#endif  // CHR_CONTROL_EXTERN_H
