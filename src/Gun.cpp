#include "Gun.h"

#include "CharaTask.h"
#include "CrossbowMenuTask.h"
#include "Inventory.h"
#include "MemoryTag.h"
#include "atn/MatrixUtil.h"
#include "db/Skill.h"

// Item ids of the bolts. Only the silver bolts need an item to be drawn; the names are descriptive.
enum { ITEM_BOLT_6F = 0x6F, ITEM_BOLT_70 = 0x70, ITEM_BOLT_71 = 0x71 };

Gun::Gun(int category, int number, int c, CharaTask* owner, int unused) : Arms(category, number, c, owner, unused) {
    if (mOwner->mType == CharaTask::TYPE_PLAYER || mOwner->mCharaId == db::CHARA_ID_ELZA) {
        mArrowModel.reset(new (MEMORY_TAG_3, "", "", 0) atn::ModelBase(0x505));
        mArrowModel->LoadRequest("it090_00.model", 0);
    }
}

Gun::~Gun() {}

int Gun::IsLoading() {
    int result = 0;
    if (Arms::IsLoading()) {
        result = 1;
    }
    if (mArrowModel && mArrowModel->IsLoading()) {
        result = 1;
    }
    return result;
}

void Gun::VFunc04(const atn::Vector3& a, const atn::Vector3& b, int c, int skillId) {
    db::GetSkill(skillId);
}

void Gun::DrawRegister() {
    if (mState != STATE_READY) {
        return;
    }
    int arrowVisible = 1;
    int boltVisible = 0;
    if (gCrossbowMenuTask != 0) {
        switch (gCrossbowMenuTask->mItemIds[gCrossbowMenuTask->mCursor]) {
        case ITEM_BOLT_70:
            boltVisible = Inventory::instance_ != 0 && Inventory::instance_->GetItemNum(ITEM_BOLT_70) > 0;
            arrowVisible = 0;
            break;
        case ITEM_BOLT_71:
            arrowVisible = 0;
            break;
        case ITEM_BOLT_6F:
            arrowVisible = 0;
            break;
        }
    }
    if (mOwner->mCtrlMode == CharaTask::CONTROL_MODE_PROGRAM && mOwner->mCtrlModeSub == CharaTask::CTRL_SUB_SHOOT) {
        boltVisible = 0;
        arrowVisible = 0;
    }
    mModel.SetNodeVisible("op_01_arrow", arrowVisible);
    if (boltVisible && mArrowModel && mArrowModel->mLod[0].mChunk != 0) {
        atn::Matrix3x4 matrix = mModel.mPose.mMtx;
        matrix.Translate(0.0f, 0.5f, 3.7f);
        mArrowModel->SetMatrix(matrix);
        mArrowModel->CalcMatrixStack(0, 0);
        mArrowModel->DrawRegister();
    }
    Arms::DrawRegister();
}
