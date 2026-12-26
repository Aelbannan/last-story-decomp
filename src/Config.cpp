#include "Config.h"

#include <stdio.h>

#include "MemoryTag.h"
#include "atn/Color.h"
#include "atn/MatrixUtil.h"
#include "atn/MindowsScopePtr.h"

extern "C" int lbl_8087EED0;  // the profiler layer shown

Config* Config::instance_;

// Folder names of the areas in the IgnoreLongHate menu (0x80738230).
static const char* const sAreaNames[10] = {"SP", "HM", "GG", "LZ", "UD", "GI", "BS", "RN", "MN", "DM"};

// Damage factor by level difference (0x80738258).
static const float sLvBonusDamage[11] = {0.8f, 0.8f, 0.8f, 0.8f, 0.8f, 1.0f, 1.2f, 1.25f, 1.25f, 1.3f, 2.0f};

static inline unsigned int ToByte(float value) {
    if (value >= 1.0f) {
        return 255;
    }
    return value <= 0.0f ? 0 : (unsigned int)(255.0f * value + 0.5f);
}

// 0xAARRGGBB
static inline unsigned int ToArgb(const atn::Color& color) {
    unsigned int r = ToByte(color.r);
    unsigned int g = ToByte(color.g);
    unsigned int b = ToByte(color.b);
    unsigned int a = ToByte(color.a);
    return (a << 24) | (r << 16) | (g << 8) | b;
}

Config::SteeringConfig::SteeringConfig()
    : mUnk00(1),
      mUnk04(0),
      mUnk08(1),
      mUnk0C(0.06981317f),
      mUnk10(10.0f),
      mUnk14(100.0f),
      mUnk18(20.0f),
      mUnk1C(200.0f),
      mUnk20(0.3f),
      mUnk24(6.0f),
      mUnk28(0.0f),
      mUnk2C(1.5f),
      mUnk30(6.0f),
      mUnk34(0),
      mUnk38(40) {}

Config::ChaseNpcConfig::ChaseNpcConfig()
    : mUnk00(0),
      mWalkSpeed(0.6f),
      mMinSpeed(0.89f),
      mMaxSpeed(1.04f),
      mAcceleration(0.01f),
      mRunToWalkFrames(150),
      mRunToWalkDistance(200.0f),
      mSeeRunDistance(200.0f),
      mMinRunDistance(50.0f),
      mRunStopDistance(200.0f),
      mCatchDistance(20.0f),
      mCatchRest(100),
      mUnk30(200.0f),
      mUnk34(1.7453293f),
      mDeceleration(0.01f),
      mDecelerationFrames(100),
      mRunnerHit(0),
      mPlayerHit(0) {}

Config::ChaseConfig::ChaseConfig()
    : mUnk00(0),
      mVisChaseDistance(120.0f),
      mVisSearchDistance(60.0f),
      mHearWalk(20.0f),
      mHearRun(35.0f),
      mCatchDistance(10.0f),
      mWalkSpeed(0.2f),
      mRunSpeed(1.0f),
      mLostSpeed(0.6f),
      mReturnSpeed(0.5f),
      mLoseTime(6),
      mFindTime(6),
      mChaseDelay(30),
      mCatchDelay(0),
      mWaitTime(450),
      mCatchDamage(0.004f),
      mReleaseSwingCount(8),
      mCapturedTime(100),
      mUnk50(0.0f, 12.0f, 8.0f),
      mUnk5C(0.47123894f) {
    mVisAngle = 2.0943952f;
    mScanRate = 0.05235988f;
}

Config::DialogConfig::DialogConfig() : mUseWaitMotion(1), mUseLipSync(1) {
    mLeft.mViewPos = atn::Vector2(0.0f, 0.0f);
    mLeft.mViewSize = atn::Vector2(320.0f, 448.0f);
    mLeft.mPos = atn::Vector3(0.0f, 0.0f, 0.0f);
    mLeft.mCamPos = atn::Vector3(-6.18f, 0.87f, 17.75f);
    mLeft.mCamTarget = atn::Vector3(0.08f, 0.33f, 6.82f);
    mLeft.mCamAngleOfView = atn::math::DegreeToRadian(30.0f);

    mRight.mViewPos = atn::Vector2(320.0f, 0.0f);
    mRight.mViewSize = atn::Vector2(320.0f, 448.0f);
    mRight.mPos = atn::Vector3(0.0f, 0.0f, 0.0f);
    mRight.mCamPos = atn::Vector3(13.54f, 0.87f, 13.43f);
    mRight.mCamTarget = atn::Vector3(3.22f, 0.33f, 6.21f);
    mRight.mCamAngleOfView = atn::math::DegreeToRadian(30.0f);

    mUnk70.mViewPos = atn::Vector2(320.0f, 0.0f);
    mUnk70.mViewSize = atn::Vector2(320.0f, 448.0f);
    mUnk70.mPos = atn::Vector3(0.0f, 0.0f, 0.0f);
    mUnk70.mCamPos = atn::Vector3(10.47f, 0.87f, 15.64f);
    mUnk70.mCamTarget = atn::Vector3(1.72f, 0.33f, 6.57f);
    mUnk70.mCamAngleOfView = atn::math::DegreeToRadian(30.0f);

    atn::Light light;
    light.fn_800790D0(atn::Vector3(0.1f, 0.1f, -1.0f).GetNormalize(), atn::Color(0.5f, 0.5f, 0.5f, 1.0f));
    mScenes[0][0].AddLight(light);
    mScenes[0][0].GetAmbientLight() = atn::Color(0.8f, 0.75f, 0.75f, 1.0f);
    mScenes[0][0].fn_801856AC() = atn::Color(0.1f, 0.1f, 0.1f, 1.0f);

    light.fn_800790D0(atn::Vector3(-1.0f, -0.2f, -0.99f).GetNormalize(), atn::Color(0.5f, 0.5f, 0.5f, 1.0f));
    mScenes[0][1].AddLight(light);
    mScenes[0][1].GetAmbientLight() = atn::Color(0.8f, 0.75f, 0.75f, 1.0f);
    mScenes[0][1].fn_801856AC() = atn::Color(0.1f, 0.1f, 0.1f, 1.0f);

    light.fn_800790D0(atn::Vector3(0.1f, 0.1f, -1.0f).GetNormalize(), atn::Color(0.5f, 0.5f, 0.5f, 1.0f));
    mScenes[1][0].AddLight(light);
    mScenes[1][0].GetAmbientLight() = atn::Color(0.35f, 0.3f, 0.3f, 1.0f);
    mScenes[1][0].fn_801856AC() = atn::Color(0.1f, 0.1f, 0.1f, 1.0f);

    light.fn_800790D0(atn::Vector3(-1.0f, -0.2f, -0.99f).GetNormalize(), atn::Color(0.5f, 0.5f, 0.5f, 1.0f));
    mScenes[1][1].AddLight(light);
    mScenes[1][1].GetAmbientLight() = atn::Color(0.35f, 0.3f, 0.3f, 1.0f);
    mScenes[1][1].fn_801856AC() = atn::Color(0.1f, 0.1f, 0.1f, 1.0f);
}

void Config::DialogConfig::fn_801856B8(atn::MindowsFolder* parent) {
    atn::MindowsFolder* dialog = parent->AddFolder("Dialog");
    dialog->AddBool("UseWaitMotion", &mUseWaitMotion, 0, 0);
    dialog->AddBool("UseLipSync", &mUseLipSync, 0, 0);

    atn::MindowsFolder* left = dialog->AddFolder("Left");
    left->AddVector2("V Pos", &mLeft.mViewPos, -1000.0f, 1000.0f, 1.0f, 0, 0);
    left->AddVector2("V Size", &mLeft.mViewSize, -1000.0f, 1000.0f, 1.0f, 0, 0);
    left->AddVector3("Pos", &mLeft.mPos, -1000.0f, 1000.0f, 1.0f, 0, 0);
    left->AddVector3("Cam Pos", &mLeft.mCamPos, -1000.0f, 1000.0f, 1.0f, 0, 0);
    left->AddVector3("Cam Target", &mLeft.mCamTarget, -1000.0f, 1000.0f, 1.0f, 0, 0);
    left->AddRadian("Cam AngleOfView", &mLeft.mCamAngleOfView, -360.0f, 360.0f, 1.0f, 0, 0);

    atn::MindowsFolder* right = dialog->AddFolder("Right");
    right->AddVector2("V Pos", &mRight.mViewPos, -1000.0f, 1000.0f, 1.0f, 0, 0);
    right->AddVector2("V Size", &mRight.mViewSize, -1000.0f, 1000.0f, 1.0f, 0, 0);
    right->AddVector3("Pos", &mRight.mPos, -1000.0f, 1000.0f, 1.0f, 0, 0);
    right->AddVector3("Cam Pos", &mRight.mCamPos, -1000.0f, 1000.0f, 1.0f, 0, 0);
    right->AddVector3("Cam Target", &mRight.mCamTarget, -1000.0f, 1000.0f, 1.0f, 0, 0);
    right->AddRadian("Cam AngleOfView", &mRight.mCamAngleOfView, -360.0f, 360.0f, 1.0f, 0, 0);

    const char* sceneNames[2] = {"SceneLeft", "SceneRight"};
    for (int i = 0; i < 2; i++) {
        atn::MindowsFolder* folder = dialog->AddFolder(sceneNames[i]);
        atn::Scene& scene = mScenes[i][0];
        atn::Scene& darkScene = mScenes[i][1];
        folder->AddColorRGB("Ambient", &scene.mAmbient, 0.0f, 1.0f, 0.01f, 0, 0);
        folder->AddColorRGB("LS", &scene.mUnk01C, 0.0f, 1.0f, 0.01f, 0, 0);
        folder->AddColorRGB("AmbientDark", &darkScene.mAmbient, 0.0f, 1.0f, 0.01f, 0, 0);
        folder->AddColorRGB("LSDark", &darkScene.mUnk01C, 0.0f, 1.0f, 0.01f, 0, 0);

        atn::MindowsFolder* fog = folder->AddFolder("Fog");
        fog->AddInt("Fog Mode", &scene.mFog.mMode, 0, 6, 1, 0, 0);
        fog->AddFloat("Fog Start", &scene.mFog.mStart, 0.0f, 10000.0f, 1.0f, 0, 0);
        fog->AddFloat("Fog End", &scene.mFog.mEnd, 0.0f, 10000.0f, 1.0f, 0, 0);
        fog->AddFloat("Fog R", &scene.mFog.mColor.r, 0.0f, 1.0f, 0.01f, 0, 0);
        fog->AddFloat("Fog G", &scene.mFog.mColor.g, 0.0f, 1.0f, 0.01f, 0, 0);
        fog->AddFloat("Fog B", &scene.mFog.mColor.b, 0.0f, 1.0f, 0.01f, 0, 0);

        scene.GetLight(0)->fn_80079BC8(folder->AddFolder("KeyLight"));
    }
}

// The three functions below are inlined in 0x80186520 and their own copies are not in the game; their strings
// come before those of the constructor.
// Their names are unknown.
void Config::DifficultyInfo::AddMenu(atn::MindowsFolder* folder) {
    folder->AddFloat("LevelMul", &mLevelMul, 0.0f, 1000.0f, 0.1f, 0, 0);
    folder->AddInt("LevelAdd", &mLevelAdd, 0, 1000, 1, 0, 0);
    folder->AddFloat("LevelMulBoss", &mLevelMulBoss, 0.0f, 1000.0f, 0.1f, 0, 0);
    folder->AddInt("LevelAddBoss", &mLevelAddBoss, 0, 1000, 1, 0, 0);
    folder->AddFloat("HPMul", &mHPMul, 0.0f, 1000.0f, 0.1f, 0, 0);
    folder->AddInt("HPAdd", &mHPAdd, 0, 1000, 1, 0, 0);
    folder->AddFloat("Attack", &mAttack, 0.0f, 1000.0f, 0.1f, 0, 0);
    folder->AddInt("AttackAdd", &mAttackAdd, 0, 1000, 1, 0, 0);
}

void Config::TitleConfig::AddMenu(atn::MindowsFolder* folder) {
    folder->AddInt("BGM Start", &mBgmStart, 0, 10000, 1, 0, 0);
    folder->AddInt("BGM Fade Time", &mBgmFadeTime, 0, 10000, 1, 0, 0);
    folder->AddInt("Mask Fade Time", &mMaskFadeTime, 0, 10000, 1, 0, 0);
    folder->AddInt("Title Fade Start", &mTitleFadeStart, 0, 10000, 1, 0, 0);
    folder->AddInt("Company Fade Start", &mCompanyFadeStart, 0, 10000, 1, 0, 0);
    folder->AddInt("PushA Fade Start", &mPushAFadeStart, 0, 10000, 1, 0, 0);
}

void Config::GameOverConfig::AddMenu(atn::MindowsFolder* folder) {
    folder->AddInt("EasyModeType", &mEasyModeType, 0, 10000, 1, 0, 0);
    folder->AddInt("Logo Fade Start", &mLogoFadeStart, 0, 10000, 1, 0, 0);
}

void Config::fn_80185AD4() {
    if (instance_ == 0) {
        instance_ = new (MEMORY_TAG_1, "", "", 0) Config;
    }
}

Config::Config()
    : mDrawSystemInfo(0),
      mDrawCollision(0),
      mDrawColliWire(1),
      mDrawColliAttrColor(1),
      mDrawBirdViewColli(0),
      mUnk018(1),
      mDrawMapBounds(0),
      mDrawChara(1),
      mUnk024(0),
      mFileListCache(1),
      mUnk02C(0),
      mUnk030(30),
      mDrawCharaColli(0),
      mDrawDamageSphere(0),
      mDebugSceneFlag(0),
      mUnk040(1),
      mUnk044(0.8f),
      mUnk048(1.4f),
      mDrawErrorMessage(1),
      mUnk050(30),
      mDrawCharaStatus(0),
      mDrawCharaArea(0),
      mDrawHateInfo(0),
      mUnk060(1),
      mUnk064(4.0f),
      mUnk068(450),
      mUnk06C(1),
      mLogMessageLimitLevel(2),
      mUnk074(0),
      mPauseScriptExecute(0),
      mUnk07C(1),
      mUnk080(10),
      mUnk084(0),
      mUnk088(1),
      mUnk08C(5.0f),
      mUnk090(1),
      mUnk094(0),
      mUnk098(1),
      mUnk09C(75),
      mUnk0A0(2.0f),
      mUnk0A4(-90),
      mUnk0A8(0.1f),
      mUnk0AC(1.5f),
      mUnk0B0(0),
      mUnk0B4(1),
      mUnk0B8(1),
      mUnk0BC(0),
      mUnk0C0(0.333f),
      mBootLoad(1),
      mUnk0C8(1),
      mUnk0CC(0),
      mUnk0D0(0),
      mCurrentLevel(1),
      mUnk158(0),
      mUnk15C(0),
      mUnk160(0),
      mTownAllLoad(0),
      mDrawHateAttInfo(0),
      mAutoTensionSkillFriend(0),
      mDropItemType(1),
      mUnk174(0),
      mPreloadEventVoice(1),
      mPreloadEventMA(1),
      mProcessSuccessiveEvent(1),
      mDrawGameInfo(0),
      mUnk188(1),
      mUnk18C(0),
      mLoadTownSubScript(1),
      mUnk194(0),
      mUnk198(0),
      mUnk1B0(0),
      mUnk1B4("DebugMenu"),
      mUnk1D4("--/--/-- --:--"),
      mUnk5A8(0),
      mUnk5AC(1),
      mUnk5B0(1),
      mUnk5B4(1),
      mUnk5B8(0),
      mUnk113C(0),
      mUnk1140(0) {
    mPlayer.mUnk00 = 1;
    mPlayer.mUnk04 = 25;
    mPlayer.mUnk08 = 1.04719758;
    mPlayer.mHateAttackedNum = 9;
    mPlayer.mHateAttackedDelayFrame = 90;
    mPlayer.mHateAbsorbHpRate = 0.2f;
    mPlayer.mUnk18 = 1;
    mPlayer.mUnk1C = 0;
    mPlayer.mLockOnLen = 90.0f;
    mPlayer.mLockOnReleaseLen = 170.0f;
    mPlayer.mLockOnTheta = 6.2831855f;
    mPlayer.mUnk2C = 1;
    mPlayer.mUnk30 = 1;
    mPlayer.mUnk34 = 1;
    mPlayer.mUnk38 = 1;
    mPlayer.mAddExpImmediately = 1;
    mPlayer.mUnk40 = 1;
    mPlayer.mLevelCap = 10;
    mPlayer.mUnk48 = 0;
    mPlayer.mAlwaysBirdview = 0;
    mPlayer.mCircleComboType = 0;
    mPlayer.mExpKillBounus = 0;
    mPlayer.mCounterBonus = 0;
    mPlayer.mUnk5C = 1;
    mPlayer.mBtnAtkCorrectRadius = 40.0f;
    mPlayer.mBtnAtkCorrectTheta = 4.1887903f;
    mPlayer.mBtnAtkCutFrame = 1.0f;
    mPlayer.mAttackEndWait = 0;
    mPlayer.mAttackGuardWait = 10.0f;
    mPlayer.mBtnAtkChargeStart = 8.0f;
    mPlayer.mMagicCutFrame = 10.0f;
    mPlayer.mWallMountleTest = 0;
    mPlayer.mFlickMagic = 1;
    mPlayer.mAttackMinDamage = 0.1f;
    mPlayer.mLvBonusType = 0;
    mPlayer.mLvBonusEnemyRandOfs = 1;
    for (int i = 0; i < 11; i++) {
        mPlayer.mLvBonusDamage[i] = sLvBonusDamage[i];
    }
    mPlayer.mUnkBC = 0;
    mPlayer.mOverdriveExplosion = 1;
    mPlayer.mPlayableVoice = 1;
    mPlayer.mPickSucceedBounus = 5.0f;
    mPlayer.mSummonExpBounus = 3.0f;
    mPlayer.mTacViewWind = 1;
    mPlayer.mUnkD4 = 1;
    mPlayer.mManualPower = 0.6f;
    mPlayer.mTouchHelp = 1;
    mPlayer.mHeadShootDamage = 2.0f;
    mPlayer.mHeadShootSubDamage = 2.0f;
    mPlayer.mNewDiveMode = 0;
    mPlayer.mUnkEC = 0;

    mScene.mEnabled = 0;
    mScene.mMovePoint = 0;
    mScene.mHidePoint = 0;
    mScene.mInteractionPoint = 0;
    mScene.mWarpPoint = 1;
    mScene.mAttentionPoint = 1;
    mScene.mEventBox = 1;
    mScene.mEventSphere = 1;
    mScene.mAIArea = 1;
    mScene.mGimmick = 1;
    mScene.mCameraBox = 0;
    mScene.mBgmBox = 1;

    mGuard.mTheta = 3.4906585f;
    mGuard.mGuardDamage = 1;
    mGuard.mGuardHide = 0;
    mGuard.mMagicNormalGuard = 0.5f;
    mGuard.mMagicPerfectGuard = 0.25f;
    mGuard.mAvoidRate = 0.0f;
    mGuard.mDiveDamageRatio = 0.5f;

    mHate.mTargetedNumDefault = 2;
    mHate.mHideDown = 1;
    mHate.mTargetSightDown = 1;
    mHate.mHateRatioDown = 1;
    mHate.mHateLineFadeout = 0;
    mHate.mLineColorNormal = 0xFFFFFFFF;
    mHate.mLineColorSword = ToArgb(atn::Color(1.0f, 0.85f, 0.2f, 1.0f));
    mHate.mLineColorArcher = ToArgb(atn::Color(0.77f, 0.31f, 0.98f, 1.0f));
    mHate.mLineColorMagic = ToArgb(atn::Color(0.9f, 0.18f, 0.18f, 1.0f));
    mHate.mPlayerMinusHate = 40;
    mHate.mIgnoreLongHateEnabled = 1;
    memset(mHate.mIgnoreLongHateValue, 0, sizeof(mHate.mIgnoreLongHateValue));
    memset(mHate.mIgnoreLongHateRand, 0, sizeof(mHate.mIgnoreLongHateRand));

    mAttractHate.mParamIndex = 3;
    mAttractHate.mTimeReset = 0;
    mAttractHate.mButtonReset = 1;
    mAttractHate.mHideReset = 0;
    mAttractHate.mBattleEndReset = 1;
    mAttractHate.mButtonRetry = 0;
    mAttractHate.mNoCharge = 1;
    mAttractHate.mNoGauge = 1;
    mAttractHate.mFriendAttract = 0;
    mAttractHate.mFriendAttractFrame = 15;
    mAttractHate.mTransfer = 0;
    mAttractHate.mCoolDownFrame = 30;
    mAttractHate.mHairColor = 0;
    mAttractHate.mHairScale = 0;
    mAttractHate.mEnemyAIChange = 2;
    mAttractHate.mExplosion = 1;
    mAttractHate.mExplsnAddHateAtt = 0.0f;
    mAttractHate.mExplsnAddDamage = 1.001f;
    mAttractHate.mExplsnAddTime = 0.0f;

    mSurround.mEnabled = 1;
    mSurround.mMode = 0;
    mSurround.mPlayerDamageRatio = 1.2f;
    mSurround.mEnemyDamageRatio = 1.2f;
    mSurround.mForceRatio = 0.25f;
    mSurround.mBattleWaitRatio = 0.5f;
    mSurround.mMoveSpeedRatio = 1.0f;

    mUI.mShowPlayerUI = 1;
    mUI.mShowActionIcon = 1;
    mUI.mShowBattleCommand = 0;
    mUI.mShowReleadBar = 0;
    mUI.mShowDownIcon = 1;
    mUI.mTipsYOffset = -16.0f;
    mUI.mUnk18 = 0;

    mDifficulty[0].mLevelMul = 0.7f;
    mDifficulty[0].mLevelAdd = 0;
    mDifficulty[0].mLevelMulBoss = 0.7f;
    mDifficulty[0].mLevelAddBoss = 0;
    mDifficulty[0].mHPMul = 0.8f;
    mDifficulty[0].mHPAdd = 0;
    mDifficulty[0].mAttack = 0.8f;
    mDifficulty[0].mAttackAdd = 0;

    mDifficulty[1].mLevelMul = 1.0f;
    mDifficulty[1].mLevelAdd = 0;
    mDifficulty[1].mLevelMulBoss = 1.0f;
    mDifficulty[1].mLevelAddBoss = 0;
    mDifficulty[1].mHPMul = 1.0f;
    mDifficulty[1].mHPAdd = 0;
    mDifficulty[1].mAttack = 1.0f;
    mDifficulty[1].mAttackAdd = 0;

    mDifficulty[2].mLevelMul = 1.5f;
    mDifficulty[2].mLevelAdd = 0;
    mDifficulty[2].mLevelMulBoss = 1.5f;
    mDifficulty[2].mLevelAddBoss = 0;
    mDifficulty[2].mHPMul = 1.5f;
    mDifficulty[2].mHPAdd = 0;
    mDifficulty[2].mAttack = 1.3f;
    mDifficulty[2].mAttackAdd = 0;

    mDifficulty[3].mLevelMul = 1.0f;
    mDifficulty[3].mLevelAdd = 0;
    mDifficulty[3].mLevelMulBoss = 1.2f;
    mDifficulty[3].mLevelAddBoss = 70;
    mDifficulty[3].mHPMul = 3.0f;
    mDifficulty[3].mHPAdd = 5000;
    mDifficulty[3].mAttack = 1.8f;
    mDifficulty[3].mAttackAdd = 500;

    mDebugCamera.mNearClip = 1.0f;
    mDebugCamera.mFarClip = 5000.0f;
    mDebugCamera.mAngleOfView = 1.134464f;
    mDebugCamera.mMoveSpeed = 3.0f;
    mDebugCamera.mZRot = 0.0f;
}

void Config::fn_80186520() {
    atn::MindowsFolder* config = mFolder.CreateFolder("Config");
    config->AddInt("DrawSystemInfo", &mDrawSystemInfo, 0, 2, 1, 0, 0);
    config->AddBool("DrawGameInfo", &mDrawGameInfo, 0, 0);

    atn::MindowsFolder* camera = config->AddFolder("DebugCamera");
    camera->AddFloat("NearClip", &mDebugCamera.mNearClip, 0.0001f, 100000.0f, 0.1f, 0, 0);
    camera->AddFloat("FarClip", &mDebugCamera.mFarClip, 0.0001f, 100000.0f, 0.1f, 0, 0);
    camera->AddRadian("AngleOfView", &mDebugCamera.mAngleOfView, 0.1f, 360.0f, 0.1f, 0, 0);
    camera->AddFloat("MoveSpeed", &mDebugCamera.mMoveSpeed, 0.0001f, 100000.0f, 0.1f, 0, 0);
    camera->AddFloat("ZRot", &mDebugCamera.mZRot, 0.0001f, 100000.0f, 0.1f, 0, 0);

    atn::MindowsFolder* difficulty = config->AddFolder("DifficultyLevel");
    difficulty->AddInt("CurrentLevel", &mCurrentLevel, 0, 3, 1, 0, 0);
    mDifficulty[0].AddMenu(difficulty->AddFolder("Easy"));
    mDifficulty[1].AddMenu(difficulty->AddFolder("Normal"));
    mDifficulty[2].AddMenu(difficulty->AddFolder("Hard"));
    mDifficulty[3].AddMenu(difficulty->AddFolder("VeryHard"));

    mTitle.AddMenu(config->AddFolder("Title"));
    mGameOver.AddMenu(config->AddFolder("GameOver"));

    config->AddInt("Profile Layer", &lbl_8087EED0, 0, 100000, 1, 0, 0);
    config->AddBool("Town All Load", &mTownAllLoad, 0, 0);

    atn::MindowsFolder* player = config->AddFolder("Player");
    player->AddBool("OverdriveExplosion", &mPlayer.mOverdriveExplosion, 0, 0);
    player->AddInt("HateAttackedNum", &mPlayer.mHateAttackedNum, 0, 16, 1, 0, 0);
    player->AddInt("HateAttackedDelayFrame", &mPlayer.mHateAttackedDelayFrame, 0, 999, 5, 0, 0);
    player->AddFloat("HateAbsorbHpRate", &mPlayer.mHateAbsorbHpRate, 0.0f, 1.0f, 0.1f, 0, 0);
    player->AddFloat("LockOnLen", &mPlayer.mLockOnLen, 0.0f, 10000.0f, 10.0f, 0, 0);
    player->AddFloat("LockOnReleaseLen", &mPlayer.mLockOnReleaseLen, 0.0f, 10000.0f, 10.0f, 0, 0);
    player->AddRadian("LockOnTheta", &mPlayer.mLockOnTheta, 0.0f, 360.0f, 5.0f, 0, 0);
    player->AddBool("TacViewWind", &mPlayer.mTacViewWind, 0, 0);
    player->AddFloat("ManualPower", &mPlayer.mManualPower, 0.0f, 1.0f, 0.01f, 0, 0);
    player->AddBool("AddExpImmediately", &mPlayer.mAddExpImmediately, 0, 0);
    player->AddInt("LevelCap", &mPlayer.mLevelCap, 0, 1, 100, 0, 0);
    player->AddBool("AlwaysBirdview", &mPlayer.mAlwaysBirdview, 0, 0);
    player->AddInt("CircleComboType", &mPlayer.mCircleComboType, 0, 1, 1, 0, 0);
    player->AddBool("ExpKillBounus", &mPlayer.mExpKillBounus, 0, 0);
    player->AddBool("CounterBonus", &mPlayer.mCounterBonus, 0, 0);
    player->AddFloat("BtnAtkCorrectRadius", &mPlayer.mBtnAtkCorrectRadius, 0.0f, 1000.0f, 0.01f, 0, 0);
    player->AddRadian("BtnAtkCorrectTheta", &mPlayer.mBtnAtkCorrectTheta, 0.0f, 360.0f, 0.01f, 0, 0);
    player->AddFloat("BtnAtkCutFrame", &mPlayer.mBtnAtkCutFrame, 0.0f, 100.0f, 0.01f, 0, 0);
    player->AddBool("AttackEndWait", &mPlayer.mAttackEndWait, 0, 0);
    player->AddFloat("AttackGuardWait", &mPlayer.mAttackGuardWait, 0.0f, 100.0f, 0.01f, 0, 0);
    player->AddFloat("BtnAtkChargeStart", &mPlayer.mBtnAtkChargeStart, 0.0f, 100.0f, 0.01f, 0, 0);
    player->AddFloat("MagicCutFrame", &mPlayer.mMagicCutFrame, 0.0f, 100.0f, 0.01f, 0, 0);
    player->AddBool("WallMountleTest", &mPlayer.mWallMountleTest, 0, 0);
    player->AddBool("FlickMagic", &mPlayer.mFlickMagic, 0, 0);
    player->AddFloat("AttackMinDamage", &mPlayer.mAttackMinDamage, 0.0f, 1.0f, 0.01f, 0, 0);

    atn::MindowsFolder* bonus = player->AddFolder("LvBonusDamage");
    bonus->AddInt("Type", &mPlayer.mLvBonusType, 0, 2, 1, 0, 0);
    bonus->AddBool("EnemyRandOfs", &mPlayer.mLvBonusEnemyRandOfs, 0, 0);
    for (int i = 0; i < 11; i++) {
        char name[16];
        sprintf(name, "Lv%2d", i - 5);
        bonus->AddFloat(name, &mPlayer.mLvBonusDamage[i], 0.0f, 10.0f, 0.01f, 0, 0);
    }
    player->AddBool("PlayableVoice", &mPlayer.mPlayableVoice, 0, 0);
    player->AddFloat("PickSucceedBounus", &mPlayer.mPickSucceedBounus, 0.0f, 1.0f, 0.01f, 0, 0);
    player->AddFloat("SummonExpBounus", &mPlayer.mSummonExpBounus, 0.0f, 1.0f, 0.01f, 0, 0);
    player->AddBool("TouchHelp", &mPlayer.mTouchHelp, 0, 0);
    player->AddFloat("HeadShootDamage", &mPlayer.mHeadShootDamage, 0.0f, 1000.0f, 0.01f, 0, 0);
    player->AddFloat("HeadShootSubDamage", &mPlayer.mHeadShootSubDamage, 0.0f, 1000.0f, 0.01f, 0, 0);
    player->AddInt("NewDiveMode", &mPlayer.mNewDiveMode, 0, 2, 1, 0, 0);

    config->AddBool("PauseScriptExecute", &mPauseScriptExecute, 0, 0);
    config->AddBool("DebugSceneFlag", &mDebugSceneFlag, 0, 0);

    atn::MindowsFolder* scene = config->AddFolder("SceneDebug");
    scene->AddBool("Enabled", &mScene.mEnabled, 0, 0);
    scene->AddBool("MovePoint", &mScene.mMovePoint, 0, 0);
    scene->AddBool("HidePoint", &mScene.mHidePoint, 0, 0);
    scene->AddBool("InteractionPoint", &mScene.mInteractionPoint, 0, 0);
    scene->AddBool("WarpPoint", &mScene.mWarpPoint, 0, 0);
    scene->AddBool("AttentionPoint", &mScene.mAttentionPoint, 0, 0);
    scene->AddBool("EventBox", &mScene.mEventBox, 0, 0);
    scene->AddBool("EventSphere", &mScene.mEventSphere, 0, 0);
    scene->AddBool("AIArea", &mScene.mAIArea, 0, 0);
    scene->AddBool("Gimmick", &mScene.mGimmick, 0, 0);
    scene->AddBool("CameraBox", &mScene.mCameraBox, 0, 0);
    scene->AddBool("BgmBox", &mScene.mBgmBox, 0, 0);

    mDialog.fn_801856B8(config);

    config->AddBool("File List Cache", &mFileListCache, 0, 0);
    config->AddBool("BootLoad", &mBootLoad, 0, 0);
    config->AddBool("DrawCollision", &mDrawCollision, 0, 0);
    config->AddBool("DrawColliWire", &mDrawColliWire, 0, 0);
    config->AddBool("DrawColliAttrColor", &mDrawColliAttrColor, 0, 0);
    config->AddBool("DrawBirdViewColli", &mDrawBirdViewColli, 0, 0);
    config->AddBool("DrawCharaColli", &mDrawCharaColli, 0, 0);
    config->AddBool("DrawCharaArea", &mDrawCharaArea, 0, 0);
    config->AddBool("DrawDamageSphere", &mDrawDamageSphere, 0, 0);
    config->AddBool("DrawMap", &mUnk018, 0, 0);
    config->AddBool("DrawMapBounds", &mDrawMapBounds, 0, 0);
    config->AddBool("DrawChara", &mDrawChara, 0, 0);
    config->AddBool("DrawCharaStatus", &mDrawCharaStatus, 0, 0);
    config->AddInt("DrawHateInfo", &mDrawHateInfo, 0, 10, 1, 0, 0);
    config->AddInt("VoiceLimitLevel", &mUnk174, 0, 3, 1, 0, 0);
    config->AddInt("LogMessageLimitLevel", &mLogMessageLimitLevel, 0, 99, 1, 0, 0);

    atn::MindowsFolder* guard = config->AddFolder("Guard");
    guard->AddRadian("Theta", &mGuard.mTheta, 0.0f, 360.0f, 10.0f, 0, 0);
    guard->AddBool("GuardDamage", &mGuard.mGuardDamage, 0, 0);
    guard->AddBool("GuardHide", &mGuard.mGuardHide, 0, 0);
    guard->AddFloat("MagicNormalGuard", &mGuard.mMagicNormalGuard, 0.0f, 1.0f, 0.01f, 0, 0);
    guard->AddFloat("MagicPerfectGuard", &mGuard.mMagicPerfectGuard, 0.0f, 1.0f, 0.01f, 0, 0);
    guard->AddFloat("AvoidRate", &mGuard.mAvoidRate, 0.0f, 1.0f, 0.01f, 0, 0);
    guard->AddFloat("DiveDamageRatio", &mGuard.mDiveDamageRatio, 0.0f, 1.0f, 0.01f, 0, 0);

    atn::MindowsFolder* hate = config->AddFolder("Hate");
    hate->AddInt("TargetedNumDefault", &mHate.mTargetedNumDefault, 0, 999, 1, 0, 0);
    hate->AddBool("HideDown", &mHate.mHideDown, 0, 0);
    hate->AddBool("TargetSightDown", &mHate.mTargetSightDown, 0, 0);
    hate->AddBool("HateRatioDown", &mHate.mHateRatioDown, 0, 0);
    hate->AddBool("HateLineFadeout", &mHate.mHateLineFadeout, 0, 0);
    hate->AddUInt("LineColorNormal", &mHate.mLineColorNormal, 0, 0xFFFFFFFF, 1, 0, 0);
    hate->AddUInt("LineColorSword", &mHate.mLineColorSword, 0, 0xFFFFFFFF, 1, 0, 0);
    hate->AddUInt("LineColorArcher", &mHate.mLineColorArcher, 0, 0xFFFFFFFF, 1, 0, 0);
    hate->AddUInt("LineColorMagic", &mHate.mLineColorMagic, 0, 0xFFFFFFFF, 1, 0, 0);
    hate->AddInt("PlayerMinusHate", &mHate.mPlayerMinusHate, 0, 999, 1, 0, 0);

    atn::MindowsFolder* ignore = hate->AddFolder("IgnoreLongHate");
    ignore->AddBool("Enabled", &mHate.mIgnoreLongHateEnabled, 0, 0);
    for (int i = 0; i < 10; i++) {
        atn::MindowsFolder* area = ignore->AddFolder(sAreaNames[i]);
        area->AddInt("Value", &mHate.mIgnoreLongHateValue[i], 0, 9999, 1, 0, 0);
        area->AddInt("Rand", &mHate.mIgnoreLongHateRand[i], 0, 9999, 1, 0, 0);
    }

    atn::MindowsFolder* attract = config->AddFolder("AttractHate");
    attract->AddInt("ParamIndex", &mAttractHate.mParamIndex, 0, 99, 1, 0, 0);
    attract->AddBool("TimeReset", &mAttractHate.mTimeReset, 0, 0);
    attract->AddBool("ButtonReset", &mAttractHate.mButtonReset, 0, 0);
    attract->AddBool("HideReset", &mAttractHate.mHideReset, 0, 0);
    attract->AddBool("BattleEndReset", &mAttractHate.mBattleEndReset, 0, 0);
    attract->AddBool("ButtonRetry", &mAttractHate.mButtonRetry, 0, 0);
    attract->AddBool("NoCharge", &mAttractHate.mNoCharge, 0, 0);
    attract->AddBool("NoGauge", &mAttractHate.mNoGauge, 0, 0);
    attract->AddBool("FriendAttract", &mAttractHate.mFriendAttract, 0, 0);
    attract->AddInt("FriendAttractFrame", &mAttractHate.mFriendAttractFrame, 0, 99, 1, 0, 0);
    attract->AddBool("Transfer", &mAttractHate.mTransfer, 0, 0);
    attract->AddInt("CoolDownFrame", &mAttractHate.mCoolDownFrame, 0, 999, 1, 0, 0);
    attract->AddBool("HairColor", &mAttractHate.mHairColor, 0, 0);
    attract->AddBool("HairScale", &mAttractHate.mHairScale, 0, 0);
    attract->AddInt("EnemyAIChange", &mAttractHate.mEnemyAIChange, 0, 3, 1, 0, 0);
    attract->AddBool("Explosion", &mAttractHate.mExplosion, 0, 0);
    attract->AddFloat("ExplsnAddHateAtt", &mAttractHate.mExplsnAddHateAtt, -9999.0f, 9999.0f, 0.05f, 0, 0);
    attract->AddFloat("ExplsnAddDamage", &mAttractHate.mExplsnAddDamage, -9999.0f, 9999.0f, 0.05f, 0, 0);
    attract->AddFloat("ExplsnAddTime", &mAttractHate.mExplsnAddTime, -9999.0f, 9999.0f, 0.05f, 0, 0);

    atn::MindowsFolder* surround = config->AddFolder("Surround");
    surround->AddBool("Enabled", &mSurround.mEnabled, 0, 0);
    surround->AddInt("Mode", &mSurround.mMode, 0, 10, 1, 0, 0);
    surround->AddFloat("PlayerDamageRatio", &mSurround.mPlayerDamageRatio, 0.0f, 10.0f, 0.1f, 0, 0);
    surround->AddFloat("EnemyDamageRatio", &mSurround.mEnemyDamageRatio, 0.0f, 10.0f, 0.1f, 0, 0);
    surround->AddFloat("ForceRatio", &mSurround.mForceRatio, 0.0f, 10.0f, 0.1f, 0, 0);
    surround->AddFloat("BattleWaitRatio", &mSurround.mBattleWaitRatio, 0.0f, 10.0f, 0.1f, 0, 0);
    surround->AddFloat("MoveSpeedRatio", &mSurround.mMoveSpeedRatio, 0.0f, 10.0f, 0.1f, 0, 0);

    atn::MindowsFolder* ui = config->AddFolder("UI");
    ui->AddBool("ShowPlayerUI", &mUI.mShowPlayerUI, 0, 0);
    ui->AddBool("ShowActionIcon", &mUI.mShowActionIcon, 0, 0);
    ui->AddBool("ShowDownIcon", &mUI.mShowDownIcon, 0, 0);
    ui->AddBool("ShowBattleCommand", &mUI.mShowBattleCommand, 0, 0);
    ui->AddBool("ShowReleadBar", &mUI.mShowReleadBar, 0, 0);
    ui->AddFloat("TipsYOffset", &mUI.mTipsYOffset, -10000.0f, 10000.0f, 1.0f, 0, 0);
    ui->AddBool("ShowReleadBar", &mUI.mUnk18, 0, 0);

    config->AddBool("DrawErrorMessage", &mDrawErrorMessage, 0, 0);
    config->AddBool("DrawGimmickName", &mUnk074, 0, 0);
    config->AddBool("DrawHateAttInfo", &mDrawHateAttInfo, 0, 0);
    config->AddBool("AutoTensionSkillFriend", &mAutoTensionSkillFriend, 0, 0);
    config->AddInt("DropItemType", &mDropItemType, 0, 2, 1, 0, 0);
    config->AddBool("PreloadEventVoice", &mPreloadEventVoice, 0, 0);
    config->AddBool("PreloadEventMA", &mPreloadEventMA, 0, 0);
    config->AddBool("ProcessSuccessiveEvent", &mProcessSuccessiveEvent, 0, 0);
    config->AddBool("LoadTownSubScript", &mLoadTownSubScript, 0, 0);
}

void Config::fn_80187C44(const char*) {
    mUnk1B0 = 0;
    mUnk1B4 = "Strap";
    mDrawErrorMessage = 0;
    mUnk5AC = 0;
    mUnk5B8 = 0;
}

float Config::fn_80187CC0(int levelDifference) const {
    return mPlayer.mLvBonusDamage[MAX(-5, MIN(5, levelDifference)) + 5];
}
