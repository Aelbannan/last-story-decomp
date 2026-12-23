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
void fn_801065E4(BattleTask* effects, CharaTask* chara);
void fn_80107798(BattleTask* effects, const atn::ModelBase* model, int a);
void fn_80107A68(BattleTask* effects, const atn::ModelBase* model);
void fn_80107FD8(BattleTask* effects, const atn::ModelBase* a, const atn::ModelBase* b);
void fn_80108080(BattleTask* effects, const atn::ModelBase* model);
int fn_801231D0(ConfigKeyInput* input, int button);
void fn_8037D49C(GameBgm* bgm, int frames, float volume);
void fn_804DA694(MP::Manager2* manager);
void fn_8054770C(Np131LivingArmor* armor, GimmickCommon* gimmick);
}

#endif  // CHR_CONTROL_EXTERN_H
