#include "Protector.h"
#include "db/CostumeEdit.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "BattleTask.h"
#include "Config.h"
#include "Event/Manager.h"
#include "GameTask.h"
#include "Inventory.h"
#include "MP/Manager2.h"
#include "MP/Manager2.h"
#include "atn/Csv.h"
#include "atn/EffectManager.h"
#include "atn/File.h"
#include "atn/MatrixUtil.h"
#include "atn/ModelChunk.h"
#include "atn/RenderManager.h"
#include "atn/StringUtil.h"
#include "db/Database.h"
#include "std/basic_string.h"

// Methods of other classes that are not in their headers yet.
extern "C" {
void fn_80091C10(atn::ModelBase* model, const atn::ModelBase* source, const int* nodeNo, int reset);  // copies matrices
void fn_80093D98(atn::ModelBase* model, const char* material, int visible);
void fn_80093EEC(atn::ModelBase* model, int visible);  // all materials
atn::Sphere fn_80094F98(const atn::ModelBase* model);
void fn_80095D44(atn::ModelBase* model, int a, int b);
Unk800C16C0* fn_800C258C(atn::Scene* scene, const atn::Sphere& sphere);
bool fn_80481668(const Event::Manager* manager);
}

static const char* const sHiddenModels[4] = {"pc101_up_z.chr", "pc101_lo_z.chr", "", ""};

Protector::Protector(int kind, int number, int slot, CharaTask* owner, CostumeEditParam* editParam, CharaTask* chara,
                     int hidden, int color, int option)
    : mKind(kind), mNumber(number), mSlot(slot), mHidden(hidden), mCovered(0), mDress(0), mColor(color), mEffect(0),
      mOption(option), mModel(0x810505, 0x20), mParentMtx(0), mScale(1.0f, 1.0f, 1.0f), mOwner(owner), mChara(chara),
      mParam(0), mState(STATE_READY), mEditParam(editParam), mEffectTime(0), mOptions(-1) {
    if (number == -1) {
        return;
    }
    mParam = db::GetEquipParam(kind, number);
    atn::static_string<32, char> name(mParam->mUnk88);
    if (mHidden && 0 <= mKind && mKind < 4) {
        name = sHiddenModels[mKind];
        mEditParam = 0;
    }
    if (db::IsArmorDress(mParam)) {
        if (kind != 0) {
            mCovered = 1;
        } else {
            mDress = 1;
        }
    }
    if (mCovered) {
        name = "";
        mEditParam = 0;
    }
    if (strlen(name.c_str()) != 0) {
        char file[64];
        strcpy(file, name.c_str());
        int type = db::GetPlayerTypeFromCharaId(owner->mCharaId);
        if (chara != 0) {
            type = db::GetPlayerTypeFromCharaId(chara->mCharaId);
        }
        if (owner->fn_8016E484() && !mDress) {
            file[4] = '1';
        }
        char path[256];
        sprintf(path, "/database/equipment/%s", file);
        LoadRequest(path);
    }
    if (Config::instance_->mUnk18C && kind == 0) {
        int type = db::GetPlayerTypeFromCharaId(mOwner->mCharaId);
        if (type < Inventory::PARTY_MAX) {
            int* colors = Inventory::instance_->mUnkD380[type].mUnk00;
            for (int i = 0; i < 8; i++) {
                colors[i] = rand() % 64;
            }
        }
    }
}

Protector::~Protector() {
    fn_8056639C(0);
}

void Protector::LoadRequest(const char* name) {
    mFile.VFunc01(name);
    mState = STATE_FILE;
}

void Protector::fn_80563A64(atn::SimpleVector<unsigned int>& files,
                              atn::SimpleVector<atn::CompositeIntensityTintMulti::Result*>& textures) const {
    mModel.fn_80096218(files, textures);
    files.push_back(mFile.fn_80473F34());
    files.push_back(mDatabaseFile.fn_80473F34());
}

int Protector::IsLoading() {
    switch (mState) {
        case STATE_FILE:
            if (mFile.IsLoading()) {
                return 1;
            }
            fn_80564194();
            mState = STATE_DATABASE;
            // fall through
        case STATE_DATABASE:
            if (mDatabaseFile.IsLoading()) {
                return 1;
            }
            fn_80564344();
            mState = STATE_MODEL;
            // fall through
        case STATE_MODEL:
            if (mModel.IsLoading()) {
                return 1;
            }
            fn_80565068();
            mModel.fn_801368A8();
            mState = STATE_READY;
            break;
    }
    return 0;
}

void Protector::fn_80564194() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] == ';') {
            continue;
        }
        if (strcmp(cell, "EDIT_DATABASE") == 0) {
            char path[256];
            char name[256];
            strcpy(name, csv.GetNextCell());
            int type = db::GetPlayerTypeFromCharaId(mOwner->mCharaId);
            switch (mKind) {
                case 0:
                case 1:
                case 2:
                case 3:
                    switch (type) {
                        case 0:
                        case 4:
                        case 2:
                        case 6:
                            name[13] = 'a';
                            break;
                        case 3:
                        case 5:
                        case 1:
                            name[13] = 'b';
                            break;
                    }
                    break;
            }
            sprintf(path, "/database/cosedit/%s", name);
            mDatabaseFile.VFunc01(path);
        }
    } while (csv.NextLine());
}

void Protector::fn_80564344() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    std::string model;
    std::string material;
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] == ';') {
            continue;
        }
        if (strcmp(cell, "MODEL") == 0) {
            model = csv.GetNextCell();
            material = csv.GetNextCell();
            if (!mDress) {
                int type = db::GetPlayerTypeFromCharaId(mOwner->mCharaId);
                model = atn::FileGetNameWithoutExtension(atn::FileGetLeaf(model));
                switch (mKind) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                        switch (type) {
                            case 0:
                            case 4:
                            case 2:
                            case 6:
                                model[8] = 'a';
                                break;
                            case 3:
                            case 5:
                            case 1:
                                model[8] = 'b';
                                break;
                        }
                        break;
                }
                model += ".model";
                if (strcmp(material.c_str(), "") != 0) {
                    material = atn::FileGetNameWithoutExtension(atn::FileGetLeaf(material));
                    switch (mKind) {
                        case 0:
                        case 1:
                            switch (type) {
                                case 0:
                                case 4:
                                    material[8] = 'a';
                                    break;
                                case 2:
                                    material[8] = 'a';
                                    material += "_qu";
                                    break;
                                case 3:
                                    material[8] = 'b';
                                    material += "_se";
                                    break;
                                case 6:
                                    material[8] = 'a';
                                    material += "_ja";
                                    break;
                                case 5:
                                case 1:
                                    material[8] = 'b';
                                    break;
                            }
                            break;
                        case 2:
                        case 3:
                            switch (type) {
                                case 0:
                                case 4:
                                case 2:
                                case 6:
                                    material[8] = 'a';
                                    break;
                                case 3:
                                case 5:
                                case 1:
                                    material[8] = 'b';
                                    break;
                            }
                            break;
                    }
                    material += ".material";
                }
            }
            if (strcmp(material.c_str(), "") == 0) {
                mModel.LoadRequest(model.c_str(), 0);
            } else {
                mModel.LoadRequest(model.c_str(), material.c_str());
            }
        } else if (strcmp(cell, "MODEL_LOD") == 0) {
            model = csv.GetNextCell();
            if (strcmp(material.c_str(), "") == 0) {
                mModel.fn_80092F1C(model.c_str(), 0, atn::atof(csv.GetNextCell()));
            } else {
                mModel.fn_80092F1C(model.c_str(), material.c_str(), atn::atof(csv.GetNextCell()));
            }
        } else if (strcmp(cell, "SCALE") == 0) {
            mScale.x = atn::atof(csv.GetNextCell());
            mScale.y = atn::atof(csv.GetNextCell());
            mScale.z = atn::atof(csv.GetNextCell());
        }
    } while (csv.NextLine());

    if (mKind < 4) {
        mEditInfo.reset(new (MEMORY_TAG_6, "", "", 0) db::CostumeEditInfo);
        fn_8020C5D4(mEditInfo.get(), mDatabaseFile.GetBuffer(), mDatabaseFile.GetSize());
        int type = db::GetPlayerTypeFromCharaId(mOwner->mCharaId);
        if (mColor && type < Inventory::PARTY_MAX && mEditParam != 0 && !mHidden && !mCovered && !mDress) {
            std::string name(mDatabaseFile.GetName());
            name = atn::FileGetNameWithoutExtension(atn::FileGetLeaf(name));
            fn_8020DE0C(mEditInfo.get(), name.c_str());
            if (Inventory::instance_ != 0) {
                if (lbl_8087F610 != 0) {
                    MP::Equip* info = lbl_8087F610->fn_804EB654(mOwner, mKind);
                    mEditParam->mOptions = info->mOptions;
                    fn_8020C4C8(&info->mUnk0C, mEditInfo.get(), mEditParam);
                } else {
                    fn_8020C4C8(&Inventory::instance_->mUnkD380[type], mEditInfo.get(), mEditParam);
                }
            }
        }
        fn_8020CC64(&mModel, mEditInfo.get(), mEditParam);
    }
}

// Inlined in 0x80565068, 0x805657D0 and 0x805659B8; the names of this function and the next are descriptive.
inline void Protector::ResetOptions() {
    mOptions = -1;
    if (mEditParam != 0) {
        mOptions = mEditParam->mOptions;
    }
    if (mEditInfo) {
        for (int i = 0; i < mEditInfo->mOptionNum; i++) {
            if (!mEditInfo->mOptions[i].mVisible) {
                mOptions &= ~(1 << i);
            }
        }
    }
}

// Inlined in 0x80565068 and 0x805657D0.
inline void Protector::UpdateParts() {
    if (mEditInfo) {
        for (int i = 0; i < mEditInfo->mOptionNum; i++) {
            mModel.fn_8009373C(mEditInfo->mOptions[i].mParts.c_str(), (mOptions & (1 << i)) == (1 << i));
        }
    }
}

void Protector::fn_80565068() {
    atn::CsvTab csv(mFile.GetBuffer(), mFile.GetSize());
    do {
        const char* cell = csv.GetNextCell();
        if (cell[0] == ';') {
            continue;
        }
        if (strcmp(cell, "BOUND_CENTER_NODE") == 0) {
            const char* node = csv.GetNextCell();
            int no0 = strcmp(node, "") == 0 ? -1 : mModel.GetNodeNoByName(node, 0);
            node = csv.GetNextCell();
            int no1 = strcmp(node, "") == 0 ? -1 : mModel.GetNodeNoByName(node, 0);
            fn_80095D44(&mModel, no0, no1);
            mModel.mUnk0AC = 1.5f;
        } else if (strcmp(cell, "OPTION_PARTS") == 0) {
            char name[256];
            strcpy(name, csv.GetNextCell());
            mModel.fn_8009373C(name, atn::atoi(csv.GetNextCell()));
        } else if (strcmp(cell, "MATERIAL_HIDE") == 0) {
            fn_80093D98(&mModel, csv.GetNextCell(), 0);
        }
    } while (csv.NextLine());

    if (mKind < 4 && mOption) {
        ResetOptions();
        fn_8056542C();
        fn_8056556C();
        UpdateParts();
    }
}

void Protector::fn_8056542C() {
    fn_80093EEC(&mModel, 1);
    if (mEditInfo) {
        for (int i = 0; i < mEditInfo->mHideNum; i++) {
            int visible = 1;
            for (int j = 0; j < mEditInfo->mHides[i].mOptionNum; j++) {
                if ((mOptions & (1 << mEditInfo->mHides[i].mOptionNo[j])) == (1 << mEditInfo->mHides[i].mOptionNo[j])) {
                    visible = 0;
                    break;
                }
            }
            fn_80093D98(&mModel, mEditInfo->mHides[i].mMaterial.c_str(), visible);
        }
    }
}

void Protector::fn_8056556C() {
    if (mKind != 0) {
        return;
    }
    if (!mEditInfo || mOwner == 0) {
        return;
    }
    atn::Model& model = mOwner->mModel;
    std::string name = atn::FileGetLeaf(model.fn_8008B130()).substr(0, 6);
    fn_80093EEC(&model, 1);
    for (int i = 0; i < mEditInfo->mBodyHideNum; i++) {
        int visible = 1;
        for (int j = 0; j < mEditInfo->mBodyHides[i].mOptionNum; j++) {
            if ((mOptions & (1 << mEditInfo->mBodyHides[i].mOptionNo[j])) == (1 << mEditInfo->mBodyHides[i].mOptionNo[j])) {
                visible = 0;
                break;
            }
        }
        fn_80093D98(&model, (name + mEditInfo->mBodyHides[i].mMaterial.c_str()).c_str(), visible);
    }
    if (db::GetPlayerTypeFromCharaId(mOwner->mCharaId) == 0) {
        model.fn_8009373C("op_hane", !db::IsArmorDress(mParam));
    }
    if (db::GetPlayerTypeFromCharaId(mOwner->mCharaId) == 1) {
        model.fn_8009373C("op_necklace01", !db::IsArmorDress(mParam));
        model.fn_8009373C("op_necklace02", !db::IsArmorDress(mParam));
    }
}

void Protector::ResetEditParam(int slot, CostumeEditParam* editParam) {
    mSlot = slot;
    mEditParam = editParam;
    ResetOptions();
    fn_8056542C();
    fn_8056556C();
    UpdateParts();
}

void Protector::fn_805659B8() {
    ResetOptions();
    fn_8056542C();
    fn_8056556C();
    if (mEditInfo) {
        for (int i = 0; i < mEditInfo->mOptionNum; i++) {
            mModel.fn_8009373C(mEditInfo->mOptions[i].mParts.c_str(), (mOptions & (1 << i)) == (1 << i));
        }
    }
}

void Protector::fn_80565B9C() {
    if (mModel.mLod[0].mChunk == 0) {
        return;
    }
    switch (mKind) {
        case 0:
        case 1:
        case 2:
        case 3:
            mModel.fn_80316E38(mOwner->mModel.fn_80266154());
            fn_80091C10(&mModel, &mOwner->mModel, mNodeNo.GetData(), 0);
            if (Event::Manager::s_Instance == 0 || !fn_80481668(Event::Manager::s_Instance)) {
                fn_805660E0();
            }
            break;
        case 4: {
            if (mParentMtx == 0) {
                mParentMtx = mOwner->mModel.GetNodeMatrix("leftarmwepoint");
            }
            atn::Matrix3x4 matrix = *mParentMtx;
            atn::Matrix3x4 scaleMatrix = atn::ScaleMatrix(mScale);
            matrix = matrix * scaleMatrix;
            mModel.fn_80316E38(matrix);
            mModel.fn_8000D430(atn::Model::MotionCallback());
            break;
        }
    }
}

void Protector::fn_80565F38() {
    if (mModel.mLod[0].mChunk == 0) {
        return;
    }
    if (mOwner != 0) {
        mModel.mAttributes |= 0x10000;
        mModel.mScene = mOwner->mModel.GetScene();
        if (mModel.GetScene() != 0) {
            const atn::ModelBase* model = &mOwner->mModel;
            mModel.mUnk1E0 = fn_800C258C(mModel.GetScene(), fn_80094F98(model));
        }
    } else {
        mModel.mAttributes &= ~0x10000;
        mModel.mUnk1E0 = 0;
    }
    mModel.DrawRegister();
}

void Protector::CreateMatrixMap() {
    const atn::ModelChunk* chunk = mModel.mLod[0].mChunk;
    if (chunk == 0) {
        return;
    }
    int nodeCount = chunk->mNodeCount;
    mNodeNo.Create(nodeCount, MEMORY_TAG_6, "");
    const atn::Model& model = mOwner->mModel;
    for (int i = 0; i < nodeCount; i++) {
        int nodeNo = fn_800928B0(&model, mModel.mLod[0].mChunk->mNodes[i]->mNodeId, 0);
        mNodeNo[i] = nodeNo;
    }
}

void Protector::fn_805660E0() {
    if (mKind != 0) {
        return;
    }
    int type = mOwner != 0 ? db::GetPlayerTypeFromCharaId(mOwner->mCharaId) : -1;
    if (lbl_8087F610 != 0) {
        if (mOwner == 0 || mOwner->mStatus.mUnk231 == 0) {
            fn_8056639C(1);
            return;
        }
    } else {
        if (type < 0 || type >= Inventory::PARTY_MAX || Inventory::instance_ == 0 ||
            Inventory::instance_->mStatus[type].mUnk231 == 0) {
            fn_8056639C(1);
            return;
        }
    }
    if (GameTask::instance_ == 0 || !GameTask::instance_->fn_803754C4()) {
        if (atn::EffectManager::instance_ == 0) {
            return;
        }
        if (atn::EffectManager::instance_->IsDeletedTask() || atn::EffectManager::instance_->IsFreezeTask()) {
            return;
        }
    }
    if (--mEffectTime > 0) {
        return;
    }
    mEffectTime = 20;
    int no;
    if (lbl_8087F610 != 0) {
        no = mOwner->mStatus.mUnk231 - 1;
    } else {
        no = Inventory::instance_->mStatus[type].mUnk231 - 1;
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->fn_803754C4()) {
        atn::EffectManager::instance_->mUnkBC = 1;
        atn::EffectManager::instance_->mUnkB8 = 6;
    } else {
        atn::EffectManager::instance_->mUnkB8 = 2;
    }
    mEffect = 1;
    atn::EffectManager::instance_->GroupClear(this, 0, 1);
    atn::eff::nbEffGroup(this, 0);
    if (BattleTask::instance_ != 0) {
        atn::EffectManager::instance_->PlayEfp(BattleTask::instance_->mUnk3663C[no], &mOwner->mModel, lbl_807C7030,
                                               lbl_807C7030, 1.0f);
    }
    if (GameTask::instance_ != 0 && GameTask::instance_->fn_803754C4()) {
        atn::EffectManager::instance_->mUnkB8 = 0;
        atn::EffectManager::instance_->mUnkBC = 0;
    } else {
        atn::EffectManager::instance_->mUnkB8 = 0;
    }
}

void Protector::fn_8056639C(int a) {
    if (mEffect && atn::EffectManager::instance_ != 0) {
        atn::EffectManager::instance_->GroupClear(this, 0, a);
    }
    mEffect = 0;
    mEffectTime = 20;
}

void Protector::fn_805663FC() {
    mModel.mAttributes &= ~4;
}

void Protector::fn_8056640C() {
    mModel.mAttributes |= 4;
}
