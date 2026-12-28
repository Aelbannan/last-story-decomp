#!/usr/bin/env python3

###
# Generates build files for the project.
# This file also includes the project configuration,
# such as compiler flags and the object matching status.
#
# Usage:
#   python3 configure.py
#   ninja
#
# Append --help to see available options.
###

import argparse
import sys
from pathlib import Path
from typing import Any, Dict, List

from tools.project import (
    Object,
    ProgressCategory,
    ProjectConfig,
    calculate_progress,
    generate_build,
    is_windows,
)

# Game versions
DEFAULT_VERSION = 0
VERSIONS = [
    "SLSEXJ",  # 0
]

parser = argparse.ArgumentParser()
parser.add_argument(
    "mode",
    choices=["configure", "progress"],
    default="configure",
    help="script mode (default: configure)",
    nargs="?",
)
parser.add_argument(
    "-v",
    "--version",
    choices=VERSIONS,
    type=str.upper,
    default=VERSIONS[DEFAULT_VERSION],
    help="version to build",
)
parser.add_argument(
    "--build-dir",
    metavar="DIR",
    type=Path,
    default=Path("build"),
    help="base build directory (default: build)",
)
parser.add_argument(
    "--binutils",
    metavar="BINARY",
    type=Path,
    help="path to binutils (optional)",
)
parser.add_argument(
    "--compilers",
    metavar="DIR",
    type=Path,
    help="path to compilers (optional)",
)
parser.add_argument(
    "--map",
    action="store_true",
    help="generate map file(s)",
)
parser.add_argument(
    "--debug",
    action="store_true",
    help="build with debug info (non-matching)",
)
if not is_windows():
    parser.add_argument(
        "--wrapper",
        metavar="BINARY",
        type=Path,
        help="path to wibo or wine (optional)",
    )
parser.add_argument(
    "--dtk",
    metavar="BINARY | DIR",
    type=Path,
    help="path to decomp-toolkit binary or source (optional)",
)
parser.add_argument(
    "--objdiff",
    metavar="BINARY | DIR",
    type=Path,
    help="path to objdiff-cli binary or source (optional)",
)
parser.add_argument(
    "--sjiswrap",
    metavar="EXE",
    type=Path,
    help="path to sjiswrap.exe (optional)",
)
parser.add_argument(
    "--ninja",
    metavar="BINARY",
    type=Path,
    help="path to ninja binary (optional)",
)
parser.add_argument(
    "--verbose",
    action="store_true",
    help="print verbose output",
)
parser.add_argument(
    "--non-matching",
    dest="non_matching",
    action="store_true",
    help="builds equivalent (but non-matching) or modded objects",
)
parser.add_argument(
    "--warn",
    dest="warn",
    type=str,
    choices=["all", "off", "error"],
    help="how to handle warnings",
)
parser.add_argument(
    "--no-progress",
    dest="progress",
    action="store_false",
    help="disable progress calculation",
)
args = parser.parse_args()

config = ProjectConfig()
config.version = str(args.version)
version_num = VERSIONS.index(config.version)

# Apply arguments
config.build_dir = args.build_dir
config.dtk_path = args.dtk
config.objdiff_path = args.objdiff
config.binutils_path = args.binutils
config.compilers_path = args.compilers
config.generate_map = args.map
config.non_matching = args.non_matching
config.sjiswrap_path = args.sjiswrap
config.ninja_path = args.ninja
config.progress = args.progress
if not is_windows():
    config.wrapper = args.wrapper
# Don't build asm unless we're --non-matching
if not config.non_matching:
    config.asm_dir = None

# Tool versions
config.binutils_tag = "2.42-2"
config.compilers_tag = "20251118"
config.dtk_tag = "v1.8.3"
config.objdiff_tag = "v3.6.1"
config.sjiswrap_tag = "v1.2.2"
config.wibo_tag = "1.0.3"

# Project
config.config_path = Path("config") / config.version / "config.yml"
config.check_sha_path = Path("config") / config.version / "build.sha1"
config.asflags = [
    "-mgekko",
    "--strip-local-absolute",
    "-I include",
    f"-I build/{config.version}/include",
    f"--defsym BUILD_VERSION={version_num}",
]
config.ldflags = [
    "-fp hardware",
    "-nodefaults",
]
if args.debug:
    config.ldflags.append("-g")  # Or -gdwarf-2 for Wii linkers
if args.map:
    config.ldflags.append("-mapunused")
    # config.ldflags.append("-listclosure") # For Wii linkers

# Use for any additional files that should cause a re-configure when modified
config.reconfig_deps = []

# Optional numeric ID for decomp.me preset
# Can be overridden in libraries or objects
config.scratch_preset_id = None

# Base flags, common to most GC/Wii games.
# Generally leave untouched, with overrides added below.
cflags_base = [
    "-nodefaults",
    "-proc gekko",
    "-align powerpc",
    "-enum int",
    "-fp hardware",
    "-Cpp_exceptions off",
    "-O4,p",
    "-inline auto",
    '-pragma "cats off"',
    '-pragma "warn_notinlined off"',
    "-maxerrors 1",
    "-nosyspath",
    "-RTTI off",
    "-fp_contract on",
    "-str reuse",
    "-enc SJIS",
    "-i include",
    f"-i build/{config.version}/include",
    f"-DBUILD_VERSION={version_num}",
    f"-DVERSION_{config.version}",
]

# Debug flags
if args.debug:
    # Or -sym dwarf-2 for Wii compilers
    cflags_base.extend(["-sym on", "-DDEBUG=1"])
else:
    cflags_base.append("-DNDEBUG=1")

# Warning flags
if args.warn == "all":
    cflags_base.append("-W all")
elif args.warn == "off":
    cflags_base.append("-W off")
elif args.warn == "error":
    cflags_base.append("-W error")

# Game / atn engine flags (verified 100% match on atn::OperatorNode::Eval)
cflags_game = [
    *[f for f in cflags_base if f not in ("-RTTI off", "-str reuse", "-DNDEBUG=1")],  # the asserts of the nw4r headers are active
    "-RTTI on",
    "-str reuse,pool,readonly",  # RTTI names and literals live in .rodata (@stringBase0)
    "-func_align 4",
    "-use_lmw_stmw on",
    "-sdata 4",
    "-sdata2 4",
    "-i libs/PowerPC_EABI_Support/include",
    "-i libs/PowerPC_EABI_Support/include/stl",
    "-i libs/RVL_SDK/include",
    "-i libs/boost/include",
    "-i libs/nw4r/include",
    "-ipa file",
]

# Vendored RVL_SDK flags (Aug 23, 2010 build: Wii/1.3)
cflags_rvl_sdk = [
    *cflags_base,
    "-i libs/RVL_SDK/include",
    "-i libs/PowerPC_EABI_Support/include",
    "-i libs/PowerPC_EABI_Support/include/stl",
]

# True RVL_SDK codegen flags for decomp-matched SDK TUs (see ref_xenoblade cflags_sdk).
cflags_rvl_sdk_decomp = [
    *cflags_rvl_sdk,
    "-lang=c",
    "-ipa file",
    "-fp_contract off",
    "-func_align 16",
]

cflags_rvl_sdk_decomp_noauto = [
    *cflags_rvl_sdk_decomp,
    "-inline noauto",
]

cflags_rvl_sdk_decomp_o1 = [
    *cflags_rvl_sdk_decomp,
    "-O1,p",
    "-inline noauto",
]

cflags_nw4r_vendored = [
    *cflags_rvl_sdk,
    "-ipa file",
    "-fp_contract off",
    "-i libs/nw4r/include",
]

cflags_nw4r_ut_vendored = [
    *cflags_rvl_sdk,
    "-ipa file",
    "-fp_contract off",
    "-i libs/nw4r/include/nw4r/ut/ss",
    "-i libs/nw4r/include",
]

# GameSpy flags (mkw build: Wii/1.5, C99)
# test
cflags_gamespy = [
    *cflags_rvl_sdk,
    "-lang=c99",
    "-ipa file",
    "-fp_contract off",
    "-sdata 0",
    "-sdata2 0",
    "-D_REVOLUTION",
    "-DRVL_OS",
    "-i libs/gamespy",
    "-i libs/gamespy/common",
    "-i libs/gamespy/common/revolution",
    "-i libs/gamespy/rvl/os",
    "-i libs/gamespy/rvl",
    "-i libs/gamespy/rvl/so",
    "-i libs/gamespy/GP",
    "-i libs/gamespy/gt2",
    "-i libs/gamespy/qr2",
    "-i libs/gamespy/ghttp",
    "-i libs/gamespy/gstats",
    "-i libs/gamespy/serverbrowsing",
    "-i libs/gamespy/sake",
    "-i libs/gamespy/natneg",
    "-DFILENAME_MAX=256",
]

# HBM core flags (xenoblade ref build: Wii/1.3, C++ as C++)
cflags_hbm = [
    *[f for f in cflags_rvl_sdk if f not in ("-RTTI off", "-fp_contract on")],
    "-lang=c++",
    "-O4,p",
    "-inline auto",
    "-ipa file",
    "-fp_contract off",
    "-func_align 16",
    "-sdata 0",
    "-sdata2 0",
    "-RTTI on",
    "-DHBM_VERSION=20100224",
    "-i libs/RVL_SDK/src/revolution/hbm/include",
]

cflags_nw4hbm_vendored = [
    *cflags_hbm,
    "-i libs/nw4hbm/include",
]

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
    "-sdata 4",
    "-sdata2 4",
]


# Metrowerks library flags (xenoblade ref: MSL_C / MetroTRK / Runtime)
cflags_mslc = [
    *cflags_base,
    "-i libs/PowerPC_EABI_Support/include",
    "-i libs/PowerPC_EABI_Support/include/stl",
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-fp_contract off",
    "-inline on",
    "-ipa file",
    "-func_align 4",
    "-i libs/RVL_SDK/include",
]

cflags_trk = [
    *cflags_base,
    "-i libs/PowerPC_EABI_Support/include",
    "-i libs/PowerPC_EABI_Support/include/stl",
    "-use_lmw_stmw on",
    "-inline on",
    "-func_align 4",
    "-i libs/RVL_SDK/include",
]

cflags_runtime_ppc = [
    *cflags_base,
    "-i libs/PowerPC_EABI_Support/include",
    "-i libs/PowerPC_EABI_Support/include/stl",
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline on",
    "-func_align 4",
    "-i libs/RVL_SDK/include",
]

# REL flags
cflags_rel = [
    *cflags_base,
    "-sdata 0",
    "-sdata2 0",
]

config.linker_version = "GC/2.7"

# Determined toolchain (verified against the original binary, see README):
# - Linker:  GC/2.7 — reproduces the DOL byte-exactly with __init_cpp_exceptions
#   linked from source: it puts the sections .ctors$10, .dtors$10 and .dtors$15
#   into .ctors and .dtors. GC/1.3.2 does the same DOL only as long as that file
#   is not linked (it puts these sections into extab).
# - Compiler: mwcc Ver 4.1/4.2 (GC/3.0a3 through 3.0a5.2) — the runtime
#   functions (__init_cpp_exceptions, __destroy_global_chain, ...) compile
#   byte-identically with any of these and differ from all other versions.
#   Use e.g. GC/3.0a5.2 as the mw_version when compiling decompiled C; if an
#   individual function doesn't match, try a sibling 3.0a* version.


# Helper function for Dolphin libraries
def DolphinLib(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.2.5n",
        "cflags": cflags_base,
        "progress_category": "sdk",
        "objects": objects,
    }


# Helper function for REL script objects
def Rel(lib_name: str, objects: List[Object]) -> Dict[str, Any]:
    return {
        "lib": lib_name,
        "mw_version": "GC/1.3.2",
        "cflags": cflags_rel,
        "progress_category": "game",
        "objects": objects,
    }


Matching = True                   # Object matches and should be linked
NonMatching = False               # Object does not match and should not be linked
Equivalent = config.non_matching  # Object should be linked when configured with --non-matching


# Object is only matching for specific versions
def MatchingFor(*versions):
    return config.version in versions


config.warn_missing_config = True
config.warn_missing_source = False
config.libs = [
    {
        "lib": "Runtime.PPCEABI.H",
        "mw_version": config.linker_version,
        "cflags": cflags_runtime,
        "progress_category": "sdk",  # str | List[str]
        "objects": [
            Object(NonMatching, "Runtime.PPCEABI.H/global_destructor_chain.c"),
            Object(NonMatching, "Runtime.PPCEABI.H/__init_cpp_exceptions.cpp"),
        ],
    },
]


# Optional callback to adjust link order. This can be used to add, remove, or reorder objects.
# This is called once per module, with the module ID and the current link order.
#
# For example, this adds "dummy.c" to the end of the DOL link order if configured with --non-matching.
# "dummy.c" *must* be configured as a Matching (or Equivalent) object in order to be linked.
def link_order_callback(module_id: int, objects: List[str]) -> List[str]:
    # Don't modify the link order for matching builds
    if not config.non_matching:
        return objects
    if module_id == 0:  # DOL
        return objects + ["dummy.c"]
    return objects


# Uncomment to enable the link order callback.
# config.link_order_callback = link_order_callback


# Optional extra categories for progress tracking
# Adjust as desired for your project
config.progress_categories = [
    ProgressCategory("game", "Game Code"),
    ProgressCategory("sdk", "SDK Code"),
]
config.progress_each_module = args.verbose
# Optional extra arguments to `objdiff-cli report generate`
config.progress_report_args = [
    # Marks relocations as mismatching if the target value is different
    # Default is "functionRelocDiffs=none", which is most lenient
    # "--config functionRelocDiffs=data_value",
]







# ==== BEGIN GENERATED: named TU objects ====
config.libs.append({
    "lib": "game",
    "mw_version": "Wii/1.5",
    "cflags": cflags_game,
    "progress_category": "game",
    "objects": [
        Object(Matching, "AI/Script/CharaAi.cpp"),
        Object(Matching, "AiTarget.cpp"),
        Object(Matching, "Arms.cpp"),
        Object(Matching, "ArmsFactory.cpp"),
        Object(Matching, "Gun.cpp"),
        Object(Matching, "Inventory.cpp"),
        Object(Matching, "StrapTask.cpp"),
        Object(Matching, "Sword.cpp"),
        Object(Matching, "MapPartsBase.cpp"),
        Object(Matching, "MapPartsColliTree.cpp"),
        Object(Matching, "MapPartsEfp.cpp"),
        Object(Matching, "SongManager.cpp"),
        Object(Matching, "unk/unk_800142C4.cpp"),
        Object(Matching, "unk/unk_8001A444.cpp"),
        Object(Matching, "unk/unk_805A6B58.cpp"),
        Object(Matching, "TacView.cpp"),
        Object(Matching, "TeamAI.cpp"),
        Object(Matching, "TeamAIManager.cpp"),
        Object(Matching, "THPDraw.cpp"),
        Object(Matching, "THPSimple.cpp"),
        Object(Matching, "TownTask.cpp"),
        Object(Matching, "TownTpcLoader.cpp"),
        Object(Matching, "TutorialTask.cpp"),
        Object(Matching, "atn/XSCAObject.cpp"),
        Object(Matching, "atn/AudioDevice.cpp"),
        Object(Matching, "atn/XSFFile.cpp"),
        Object(Matching, "atn/XSCameraAnimation.cpp"),
        Object(Matching, "ArenaTask.cpp"),
        Object(Matching, "SkillEffect.cpp"),
        Object(Matching, "ShopBase.cpp"),
        Object(Matching, "ShopBuySell.cpp"),
        Object(Matching, "ShopColor.cpp"),
        Object(Matching, "ShopUpGrade.cpp"),
        Object(Matching, "MenuCommonTask.cpp"),
        Object(Matching, "CosEditProtector.cpp"),
        Object(Matching, "NewStaffRoll.cpp"),
        Object(Matching, "NewTitleTask.cpp"),
        Object(NonMatching, "NewCampPartsMapSelect.cpp"),
        Object(Matching, "unk/unk_80116EB8.cpp"),
        Object(Matching, "CampSaveLoad.cpp"),
        Object(NonMatching, "NewCampTask.cpp"),
        Object(NonMatching, "NewCampPartsBase.cpp"),
        Object(Matching, "NewCampPartsGmk.cpp"),
        Object(Matching, "NewCampPartsHint.cpp"),
        Object(Matching, "NewCampPartsStatus.cpp"),
        Object(Matching, "NewCampPartsTop.cpp"),
        Object(Matching, "ShopIdentify.cpp"),
        Object(Matching, "NewCampPartsItem.cpp"),
        Object(NonMatching, "NewCampPartsOption.cpp"),
        Object(NonMatching, "SkillEffectManager.cpp"),
        Object(Matching, "LastCocoonChrysalis.cpp"),
        Object(Matching, "LastCocoonEgg.cpp"),
        Object(Matching, "LastCocoonImago.cpp"),
        Object(Matching, "LastCocoonQuadruped.cpp"),
        Object(Matching, "LibraryTask.cpp"),
        Object(Matching, "LogMessageTask.cpp"),
        Object(Matching, "main.cpp"),
        Object(Matching, "MapPartsArea.cpp"),
        Object(Matching, "unk/unk_80496A28.cpp"),
        Object(Matching, "MapPartsFlare.cpp"),
        Object(Matching, "MapPartsGimmickLoc.cpp"),
        Object(Matching, "MapPartsLocatorSet.cpp"),
        Object(Matching, "MapPartsModel.cpp"),
        Object(Matching, "MapPartsOcean.cpp"),
        Object(Matching, "MapPartsRain.cpp"),
        Object(Matching, "MapLocatorInstance.cpp"),
        Object(Matching, "MapManager.cpp"),
        Object(Matching, "GameScene.cpp"),
        Object(Matching, "MapTask.cpp"),
        Object(Matching, "ApplySkill.cpp"),
        Object(Matching, "AreaEffConfig.cpp"),
        Object(Matching, "AIManager.cpp"),
        Object(Matching, "EquipItemData.cpp"),
        Object(Matching, "ErrorManager.cpp"),
        Object(NonMatching, "unk/unk_8043F5C4.cpp"),
        Object(Matching, "unk/unk_8043FA08.cpp"),
        Object(Matching, "HomeButtonMenu.cpp"),
        Object(Matching, "unk/unk_80440B24.cpp"),
        Object(Matching, "unk/unk_80442B50.cpp"),
        Object(Matching, "atn/PBoneBasic.cpp"),
        Object(Matching, "atn/EffSystem.cpp"),
        Object(Matching, "atn/EffDraw.cpp"),
        Object(Matching, "unk/unk_802371BC.cpp"),
        Object(Matching, "atn/EffFile.cpp"),
        Object(Matching, "atn/EfpFile.cpp"),
        Object(Matching, "unk/unk_8023793C.cpp"),
        Object(Matching, "unk/unk_80237CF0.cpp"),
        Object(Matching, "unk/unk_802386FC.cpp"),
        Object(NonMatching, "atn/EffectManager.cpp"),
        Object(Matching, "atn/EfpData.cpp"),
        Object(Matching, "atn/SoundCore.cpp"),
        Object(Matching, "atn/Sound3dEngine.cpp"),
        Object(Matching, "atn/TaskBase.cpp"),
        Object(Matching, "atn/Task.cpp"),
        Object(Matching, "unk/unk_800D1C60.cpp"),
        Object(Matching, "MiniMapTask.cpp"),
        Object(Matching, "Event/Action.cpp"),
        Object(Matching, "Event/Channel.cpp"),
        Object(Matching, "Event/Cut.cpp"),
        Object(Matching, "Event/Label.cpp"),
        Object(Matching, "Event/Section.cpp"),
        Object(Matching, "Event/Path.cpp"),
        Object(NonMatching, "Event/ActionActor.cpp"),
        Object(Matching, "Event/ActionType.cpp"),
        Object(Matching, "Event/ActionActorBehavior.cpp"),
        Object(Matching, "Event/ActionCamera.cpp"),
        Object(Matching, "Event/DebugInfo.cpp"),
        Object(NonMatching, "Event/ActionMisc.cpp"),

        Object(NonMatching, "Event/Actor.cpp"),
        Object(Matching, "Event/CommonData.cpp"),
        Object(NonMatching, "Event/Manager.cpp"),
        Object(Matching, "Event/BehaviorFollow.cpp"),
        Object(Matching, "Event/BehaviorGesture.cpp"),
        Object(Matching, "Event/BehaviorMoveTo.cpp"),
        Object(Matching, "Event/Dialog.cpp"),
        Object(Matching, "Event/DialogHead.cpp"),
        Object(Matching, "dlmalloc.cpp"),
        Object(Matching, "Event/Sequence.cpp"),
        Object(Matching, "unk/unk_8054E578.cpp"),
        Object(NonMatching, "Event/Camera.cpp"),
        Object(Matching, "GameLoadTask.cpp"),
        Object(Matching, "GameLoadBackground.cpp"),
        Object(Matching, "GameMessage.cpp"),
        Object(Matching, "BootTask.cpp"),
        Object(Matching, "CharaManager.cpp"),
        Object(Matching, "atn/LoadCore.cpp"),
        Object(Matching, "GimmickCommon.cpp"),
        Object(Matching, "GimmickManager.cpp"),
        Object(Matching, "GimmickMotionCommand.cpp"),
        Object(Matching, "ChaseManager.cpp"),
        Object(Matching, "Config.cpp"),
        Object(Matching, "CopyRobotTask.cpp"),
        Object(Matching, "CosEditBase.cpp"),
        Object(Matching, "CosEditProtector2.cpp"),
        Object(Matching, "CosEditProtector3.cpp"),
        Object(Matching, "CostumeEditChara.cpp"),
        Object(Matching, "CrossbowMenuTask.cpp"),
        Object(Matching, "CrowdManager.cpp"),
        Object(Matching, "CrowdSimulation.cpp"),
        Object(Matching, "ColliAttrManager.cpp"),
        Object(Matching, "MarketTask.cpp"),
        Object(Matching, "GameTask.cpp"),
        Object(Matching, "GameOverTask.cpp"),
        Object(Matching, "FinishCamera.cpp"),
        Object(Matching, "GameVoice.cpp"),
        Object(Matching, "GameCamera.cpp"),
        Object(Matching, "GameEventScript.cpp"),
        Object(Matching, "BattleTask.cpp"),
        Object(Matching, "unk/unk_8010D98C.cpp"),
        Object(Matching, "atn/D2A_Task.cpp"),
        Object(Matching, "AttackInfo.cpp"),
        Object(Matching, "BattleCharaTask.cpp"),
        Object(Matching, "CharaAIData.cpp"),
        Object(Matching, "CharaFaceControl.cpp"),
        Object(Matching, "CharaMotionCommand.cpp"),
        Object(Matching, "ConfigKeyInput.cpp"),
        Object(Matching, "CharaPointMove.cpp"),
        Object(Matching, "CharaSightControl.cpp"),
        Object(Matching, "CharaStatus.cpp"),
        Object(Matching, "unk/unk_80135284.cpp"),
        Object(Matching, "CharaTask.cpp"),
        Object(Matching, "unk/unk_800EF3EC.cpp"),
        Object(Matching, "BattleResult.cpp"),
        Object(Matching, "ChaserGuard.cpp"),
        Object(Matching, "ChaserNpc.cpp"),
        Object(Matching, "FriendArganan.cpp"),
        Object(Matching, "FriendManager.cpp"),
        Object(Matching, "NpcManager.cpp"),
        Object(Matching, "NpcTask.cpp"),
        Object(NonMatching, "PickTask.cpp"),
        Object(Matching, "PlayerManager.cpp"),
        Object(Matching, "PlayerTask.cpp"),
        Object(Matching, "PopupTask.cpp"),
        Object(NonMatching, "Protector.cpp"),
        Object(Matching, "QuadrupedTask.cpp"),
        Object(Matching, "ReplayBuffer.cpp"),
        Object(Matching, "atn/D2A_TaskInstance.cpp"),
        Object(Matching, "GameSaveTask.cpp"),
        Object(Matching, "GameSaveLoadBackgroundCommon.cpp"),
        Object(Matching, "GameSaveLoadCommon.cpp"),
        Object(Matching, "GameSaveBackground.cpp"),
        Object(NonMatching, "GameSaveBanner.cpp"),
        Object(Matching, "GameSaveData.cpp"),
        Object(Matching, "gs/ConnectPackList.cpp"),
        Object(Matching, "GameSoundControl.cpp"),
        Object(Matching, "GameSystemSaveData.cpp"),
        Object(Matching, "GameTimer.cpp"),
        Object(Matching, "GameUI.cpp"),
        Object(Matching, "MP/D2ACommonDialog.cpp"),
        Object(Matching, "MP/CryptMP.cpp"),
        Object(NonMatching, "MP/Manager2.cpp"),
        Object(Matching, "MP/Popup.cpp"),
        Object(Matching, "MP/SaveLoad.cpp"),
        Object(Matching, "MP/SoftKeyboard.cpp"),
        Object(Matching, "MP/Text.cpp"),
        Object(NonMatching, "MP/Table.cpp"),
        Object(Matching, "atn/AnimEngine.cpp"),
        Object(Matching, "atn/net/Crypt.cpp"),
        Object(Matching, "atn/net/Manager.cpp"),
        Object(Matching, "MP/D2AMpMenu.cpp"),
        Object(Matching, "MP/D2AMpMenuCockpit.cpp"),
        Object(Matching, "MP/D2AMpMenuFriend.cpp"),
        Object(Matching, "MP/D2AMpMenuFriendRoom.cpp"),
        Object(NonMatching, "MP/D2AMpMenuLobby.cpp"),
        Object(Matching, "MP/D2AMpMenuMessageList.cpp"),
        Object(Matching, "MP/D2AMpMenuResult.cpp"),
        Object(Matching, "MP/D2AMpMenuSetMessage.cpp"),
        Object(Matching, "MP/D2AMpMenuSetRule.cpp"),
        Object(Matching, "MP/PacketPackMP.cpp"),
        Object(Matching, "unk/unk_805010C4.cpp"),
        Object(Matching, "unk/unk_804FF964.cpp"),
        Object(NonMatching, "atn/AABBTree.cpp"),
        Object(Matching, "atn/CompositeIntensityTintMulti.cpp"),
        Object(Matching, "atn/D2A_Common.cpp"),
        Object(Matching, "atn/D2A_Data.cpp"),
        Object(Matching, "atn/D2A_Texture.cpp"),
        Object(Matching, "atn/D2A_VarManager.cpp"),
        Object(Matching, "atn/RenderConfig.cpp"),
        Object(NonMatching, "atn/Light.cpp"),
        Object(Matching, "unk/unk_80079ECC.cpp"),
        Object(NonMatching, "atn/Shader.cpp"),
        Object(Matching, "atn/RenderManager.cpp"),
        Object(Matching, "atn/Scene.cpp"),
        Object(Matching, "atn/SE.cpp"),
        Object(Matching, "atn/SoundManager.cpp"),
        Object(Matching, "atn/D2A_Frame.cpp"),
        Object(Matching, "unk/unk_801F0364.cpp"),
        Object(Matching, "atn/D2A_Line.cpp"),
        Object(NonMatching, "atn/D2A_Loader.cpp"),
        Object(Matching, "atn/D2A_Manager.cpp"),
        Object(Matching, "atn/D2A_Message.cpp"),
        Object(Matching, "unk/unk_801F3490.cpp"),
        Object(Matching, "atn/D2A_Reference.cpp"),
        Object(Matching, "atn/D2A_Window.cpp"),
        Object(Matching, "atn/GameMessageWindow.cpp"),
        Object(NonMatching, "atn/MemoryManager.cpp"),
        Object(Matching, "atn/DLAllocator.cpp"),
        Object(NonMatching, "atn/Font.cpp"),
        Object(Matching, "atn/LH_Efp.cpp"),
        Object(Matching, "atn/LoadHandle.cpp"),
        Object(Matching, "atn/LH_ColliObject.cpp"),
        Object(Matching, "atn/LH_ColliTree.cpp"),
        Object(Matching, "atn/LH_Model.cpp"),
        Object(Matching, "atn/LH_Material.cpp"),
        Object(Matching, "atn/LH_Motion.cpp"),
        Object(Matching, "atn/LH_Scene.cpp"),
        Object(Matching, "atn/LH_Texture.cpp"),
        Object(Matching, "atn/LH_Xsca.cpp"),
        Object(Matching, "atn/LH_MotionCommandData.cpp"),
        Object(Matching, "atn/LH_MotionSet.cpp"),
        Object(Matching, "atn/LH_Effect.cpp"),
        Object(Matching, "atn/Material.cpp"),
        Object(Matching, "unk/unk_80081DC8.cpp"),
        Object(Matching, "atn/LipSyncControl.cpp"),
        Object(Matching, "atn/MotionSetRefHolder.cpp"),
        Object(Matching, "atn/LH_Binary.cpp"),
        Object(Matching, "unk/unk_804707D4.cpp"),
        Object(Matching, "atn/ChunkFile.cpp"),
        Object(Matching, "atn/Loader.cpp"),
        Object(Matching, "atn/LoaderDVD.cpp"),
        Object(Matching, "atn/PackFile.cpp"),
        Object(Matching, "atn/MindowsCommon.cpp"),
        Object(Matching, "atn/Model.cpp"),
        Object(Matching, "unk/unk_80099F74.cpp"),
        Object(NonMatching, "atn/ModelDraw.cpp"),
        Object(Matching, "unk/unk_8009E1E4.cpp"),
        Object(Matching, "atn/ModelInstance.cpp"),
        Object(NonMatching, "atn/DrawHelper.cpp"),
        Object(Matching, "unk/unk_8087EED0.cpp"),
        Object(Matching, "atn/AABB.cpp"),
        Object(NonMatching, "atn/GraphicsDevice.cpp"),
        Object(Matching, "atn/Keyboard.cpp"),
        Object(Matching, "atn/VertexDescriptor.cpp"),
        Object(Matching, "atn/D3Anime.cpp"),
        Object(Matching, "atn/D3AnimeInstance.cpp"),
        Object(Matching, "unk/unk_80068DB0.cpp"),
        Object(Matching, "unk/unk_8006969C.cpp"),
        Object(Matching, "atn/ErrorMessage.cpp"),
        Object(Matching, "atn/FadeCommon.cpp"),
        Object(Matching, "atn/Bgm.cpp"),
        Object(Matching, "atn/Camera.cpp"),
        Object(Matching, "unk/unk_8004B20C.cpp"),
        Object(Matching, "atn/File.cpp"),
        Object(Matching, "atn/SoundHandle.cpp"),
        Object(Matching, "atn/TextAnimation.cpp"),
        Object(NonMatching, "atn/StringUtil.cpp"),
        Object(Matching, "atn/VideoTHP.cpp"),
        Object(Matching, "atn/LineBreak.cpp"),
        Object(Matching, "atn/ModelInstanceEntry.cpp"),
        Object(Matching, "atn/Motion.cpp"),
        Object(Matching, "atn/MotionCommandSub.cpp"),
        Object(Matching, "atn/MotionDBHandle.cpp"),
        Object(Matching, "unk/unk_800A2664.cpp"),
        Object(Matching, "unk/unk_800DD1EC.cpp"),
        Object(Matching, "atn/WiiPad.cpp"),
        Object(Matching, "atn/WordWrap.cpp"),
        Object(Matching, "unk/unk_800E0B90.cpp"),
        Object(Matching, "atn/NandManager.cpp"),
        Object(Matching, "atn/Pad.cpp"),
        Object(Matching, "atn/ParseTree.cpp"),
        Object(Matching, "atn/ColliList.cpp"),
        Object(Matching, "atn/Frustum.cpp"),
        Object(Matching, "atn/ColliUtil.cpp"),
        Object(Matching, "atn/ColliBase.cpp"),
        Object(Matching, "atn/ColliData.cpp"),
        Object(Matching, "atn/Csv.cpp"),
        Object(Matching, "unk/unk_8005C220.cpp"),
        Object(Matching, "atn/PostFxManager.cpp"),
        Object(Matching, "atn/PostFxBloom.cpp"),
        Object(Matching, "atn/PostFxColorMatrix.cpp"),
        Object(Matching, "atn/PostFxDamage.cpp"),
        Object(Matching, "atn/PostFxDof.cpp"),
        Object(Matching, "atn/PostFxGamma.cpp"),
        Object(Matching, "atn/PostFxGodRay.cpp"),
        Object(Matching, "atn/PostFxMotionBlur.cpp"),
        Object(Matching, "atn/PostFxRain.cpp"),
        Object(Matching, "atn/Layer2DBlur.cpp"),
        Object(Matching, "atn/Layer.cpp"),
        Object(Matching, "atn/LayerOcclusionCPU.cpp"),
        Object(Matching, "atn/LayerPost3D.cpp"),
        Object(Matching, "atn/LayerPostFx.cpp"),
        Object(Matching, "atn/LayerReflect.cpp"),
        Object(Matching, "atn/LayerShadow.cpp"),
        Object(Matching, "atn/Curve.cpp"),
        Object(Matching, "atn/Rain.cpp"),
        Object(Matching, "atn/LensFlare.cpp"),
        Object(NonMatching, "atn/TextureComposite.cpp"),
        Object(Matching, "atn/CompositedTexture.cpp"),
        Object(Matching, "atn/SequenceControl.cpp"),
        Object(Matching, "atn/SequenceHolder.cpp"),
        Object(Matching, "ResetShutdown.cpp"),
        Object(Matching, "SelectMember.cpp"),
        Object(Matching, "Sequence.cpp"),
        Object(Matching, "unk/unk_805763FC.cpp"),
        Object(Matching, "unk/unk_80575F10.cpp"),
        Object(Matching, "SetConfig.cpp"),
        Object(Matching, "unk/unk_800C5644.cpp"),
        Object(Matching, "atn/SoftKeyboardBase.cpp"),
        Object(Matching, "atn/Texture.cpp"),
        Object(Matching, "unk/unk_800D5C84.cpp"),
        Object(Matching, "atn/TextureCacheManager.cpp"),
        Object(Matching, "atn/net/PacketPack.cpp"),
        Object(Matching, "unk/unk_8050D3EC.cpp"),
        Object(Matching, "unk/unk_8050E680.cpp"),
        Object(Matching, "unk/unk_8050E8CC.cpp"),
        Object(Matching, "db/MotionCommandCommon.cpp"),
        Object(Matching, "db/GrowthParseGlobal.cpp"),
        Object(Matching, "db/SkillParam.cpp"),
        Object(Matching, "db/SkillBase.cpp"),
        Object(Matching, "db/ItemParam.cpp"),
        Object(Matching, "db/WeaponParam.cpp"),
        Object(Matching, "db/EquipParam.cpp"),
        Object(Matching, "db/CharaParam.cpp"),
        Object(Matching, "db/CharaIdTable.cpp"),
        Object(Matching, "db/PlayerType.cpp"),
        Object(NonMatching, "db/PlayerParam.cpp"),
        Object(NonMatching, "db/SkillGrowth.cpp"),
        Object(Matching, "db/HateParam.cpp"),
        Object(Matching, "db/AiParam.cpp"),
        Object(Matching, "db/ArrowSet.cpp"),
        Object(Matching, "db/MotionTable.cpp"),
        Object(Matching, "db/ItemRare.cpp"),
        Object(Matching, "db/InitSetting.cpp"),
        Object(Matching, "db/MapEnvSe.cpp"),
        Object(Matching, "db/MapLink.cpp"),
        Object(Matching, "db/TutorialInfo.cpp"),
        Object(NonMatching, "db/TreasureBoxParam.cpp"),
        Object(Matching, "db/VoiceLength.cpp"),
        Object(Matching, "db/LevelEquip.cpp"),
        Object(Matching, "db/RandomItemTable.cpp"),
        Object(Matching, "db/SpText.cpp"),
        Object(Matching, "db/StrategyAiTable.cpp"),
        Object(Matching, "db/ReverbPresetParam.cpp"),
        Object(Matching, "db/PlayerPriority.cpp"),
        Object(Matching, "db/MemberTable.cpp"),
        Object(Matching, "db/MarketPrice.cpp"),
        Object(Matching, "db/CostumeEdit.cpp"),
        Object(Matching, "GameTextList.cpp"),
        Object(Matching, "db/EventTable.cpp"),
        Object(Matching, "db/ColorPalette.cpp"),
        Object(Matching, "db/ColliAttrTable.cpp"),
        Object(Matching, "db/Database.cpp"),
        Object(Matching, "db/BgmIdTable.cpp"),
        Object(Matching, "db/BattleEffSe.cpp"),
        Object(Matching, "db/ChapterTable.cpp"),
        Object(Matching, "db/CharaMotionParam.cpp"),
        Object(Matching, "db/ChaseParam.cpp"),
        Object(Matching, "db/MapIdTable.cpp"),
        Object(NonMatching, "db/TreasureTable.cpp"),
        Object(Matching, "db/VoiceTable.cpp"),
        Object(Matching, "chr/ControlBreakOpen.cpp"),
        Object(NonMatching, "chr/ControlAppear.cpp"),
        Object(Matching, "chr/ControlAttack.cpp"),
        Object(Matching, "chr/ControlCdn.cpp"),
        Object(Matching, "chr/ControlBase.cpp"),
        Object(NonMatching, "chr/ControlStickByQuark.cpp"),
        Object(Matching, "chr/ControlCannon.cpp"),
        Object(Matching, "chr/ControlCaught.cpp"),
        Object(Matching, "chr/ControlCharge.cpp"),
        Object(Matching, "chr/ControlChase.cpp"),
        Object(Matching, "chr/ControlCliffhang.cpp"),
        Object(Matching, "chr/ControlDamage.cpp"),
        Object(Matching, "chr/ControlDetect.cpp"),
        Object(Matching, "chr/ControlDive.cpp"),
        Object(Matching, "chr/ControlDrag.cpp"),
        Object(Matching, "chr/ControlDropDown.cpp"),
        Object(Matching, "chr/ControlGmk.cpp"),
        Object(Matching, "chr/ControlGrapple.cpp"),
        Object(Matching, "chr/ControlAttractHateCharge.cpp"),
        Object(Matching, "chr/ControlInteraction.cpp"),
        Object(Matching, "chr/ControlLadder.cpp"),
        Object(Matching, "chr/ControlPushed.cpp"),
        Object(Matching, "chr/ControlLookAround.cpp"),
        Object(Matching, "chr/ControlMagic.cpp"),
        Object(Matching, "chr/ControlMountle.cpp"),
        Object(Matching, "chr/ControlMoveCursor.cpp"),
        Object(Matching, "chr/ControlOneMotion.cpp"),
        Object(Matching, "chr/ControlRide.cpp"),
        Object(Matching, "chr/ControlShoot.cpp"),
        Object(Matching, "chr/ControlStagger.cpp"),
        Object(Matching, "chr/ControlTurnQuadruped.cpp"),
        Object(Matching, "chr/ControlUseSkill.cpp"),
        Object(Matching, "chr/ControlSitting.cpp"),
        Object(Matching, "chr/ControlWall.cpp"),
        Object(Matching, "gmk/ItemSlot.cpp"),
        Object(Matching, "gmk/ShakeCamera.cpp"),
        Object(Matching, "gmk/PlayEffect.cpp"),
        Object(Matching, "gmk/LandMine.cpp"),
        Object(Matching, "gmk/Banana.cpp"),
        Object(Matching, "gmk/Trap.cpp"),
        Object(Matching, "gmk/Item.cpp"),
        Object(Matching, "gmk/Courtyard.cpp"),
        Object(Matching, "gmk/SkeltonsMirror.cpp"),
        Object(Matching, "gmk/RainDrops.cpp"),
        Object(Matching, "gmk/DoorSeal.cpp"),
        Object(Matching, "gmk/RotaryRoom.cpp"),
        Object(Matching, "gmk/SparkCube.cpp"),
        Object(Matching, "gmk/InteractionSpot.cpp"),
        Object(Matching, "gmk/MapLift.cpp"),
        Object(Matching, "gmk/TodomeCountUp.cpp"),
        Object(Matching, "gmk/RandomMerchant.cpp"),
        Object(NonMatching, "gmk/CharaObj.cpp"),
        Object(Matching, "gmk/ArenaFloor.cpp"),
        Object(Matching, "gmk/AttractHatePoint.cpp"),
        Object(Matching, "gmk/Augur.cpp"),
        Object(Matching, "gmk/AutomaticDoor.cpp"),
        Object(Matching, "gmk/Bat.cpp"),
        Object(Matching, "gmk/Brazier.cpp"),
        Object(Matching, "gmk/BulletPoint.cpp"),
        Object(Matching, "gmk/Cannon.cpp"),
        Object(Matching, "gmk/Cannonball.cpp"),
        Object(Matching, "gmk/Chain.cpp"),
        Object(Matching, "gmk/CharaLight.cpp"),
        Object(Matching, "gmk/CharaPathMove.cpp"),
        Object(Matching, "gmk/ChickenManager.cpp"),
        Object(Matching, "gmk/Coffin.cpp"),
        Object(Matching, "gmk/DropItem.cpp"),
        Object(Matching, "gmk/FallingTower.cpp"),
        Object(Matching, "gmk/Fireworks.cpp"),
        Object(Matching, "gmk/FlamingArrow.cpp"),
        Object(Matching, "gmk/FloatingBox.cpp"),
        Object(Matching, "gmk/FlyObjManager.cpp"),
        Object(Matching, "gmk/FragileObject.cpp"),
        Object(Matching, "gmk/HealPoint.cpp"),
        Object(Matching, "gmk/Leaf.cpp"),
        Object(Matching, "gmk/Lemon.cpp"),
        Object(Matching, "gmk/LemonBucket.cpp"),
        Object(Matching, "gmk/LottaSummon.cpp"),
        Object(Matching, "gmk/MeetingSpot.cpp"),
        Object(Matching, "gmk/MotionObject.cpp"),
        Object(NonMatching, "gmk/Ocean.cpp"),
        Object(Matching, "gmk/OnOff.cpp"),
        Object(Matching, "gmk/OpenBoard.cpp"),
        Object(Matching, "gmk/PassBoard.cpp"),
        Object(Matching, "gmk/PigeonManager.cpp"),
        Object(Matching, "gmk/RandomItem.cpp"),
        Object(Matching, "gmk/ReinforcePoint.cpp"),
        Object(Matching, "gmk/RoomLight.cpp"),
        Object(Matching, "gmk/SavePoint.cpp"),
        Object(Matching, "gmk/SwingObject.cpp"),
        Object(Matching, "gmk/TreasureBox.cpp"),
        Object(Matching, "gmk/WaitObject.cpp"),
        Object(Matching, "gmk/WaterLevel.cpp"),
        Object(Matching, "gmk/WindyItem.cpp"),
        Object(Matching, "Bullet.cpp"),
        Object(Matching, "HomingBullet.cpp"),
        Object(Matching, "Np131LivingArmor.cpp"),
        Object(Matching, "EnemyTask.cpp"),
        Object(Matching, "SpecialEnemyBase.cpp"),
        Object(Matching, "unk/unk_805A38F4.cpp"),
        Object(Matching, "SpecialEnemyFactory.cpp"),
        Object(Matching, "Em001Necromancer.cpp"),
        Object(Matching, "em005_doppel_ganger.cpp"),
        Object(Matching, "Em002_01BlackSkelton.cpp"),
        Object(Matching, "Em002_02SkeltonKing.cpp"),
        Object(Matching, "Em002Skelton.cpp"),
        Object(Matching, "Em003LesserDaemon.cpp"),
        Object(Matching, "Em006DarkMaster.cpp"),
        Object(Matching, "Em101ElderZesya.cpp"),
        Object(Matching, "Em101ElderZesyaSecond.cpp"),
        Object(Matching, "Em101LittleZesya.cpp"),
        Object(Matching, "Em101LittleZesyaSecond.cpp"),
        Object(Matching, "Em201ZanGurg.cpp"),
        Object(Matching, "Em201ZanGurgFinal.cpp"),
        Object(Matching, "Em202_01_BSpider.cpp"),
        Object(Matching, "Em202ForestSpider.cpp"),
        Object(NonMatching, "Em202MothersSpider.cpp"),
        Object(Matching, "Em202Spider.cpp"),
        Object(Matching, "Em202SpiderBase.cpp"),
        Object(Matching, "Em203GreaterDaemon.cpp"),
        Object(NonMatching, "Em203GreaterDaemonRed.cpp"),
        Object(Matching, "Em204BigMulue.cpp"),
        Object(Matching, "Em204Mulue.cpp"),
        Object(Matching, "Em204MulueMp.cpp"),
        Object(Matching, "Em205Ogre.cpp"),
        Object(Matching, "Em206CocoonMp.cpp"),
        Object(Matching, "Em206EggMonster.cpp"),
        Object(Matching, "Em209BigGolem.cpp"),
        Object(Matching, "Em209SmallGolem.cpp"),
        Object(Matching, "Em301LShade.cpp"),
        Object(Matching, "Em305Vampire.cpp"),
        Object(Matching, "Em305VampireMp.cpp"),
        Object(Matching, "Em308InvertCrab.cpp"),
        Object(Matching, "Em308ParmCrab.cpp"),
        Object(Matching, "Em309Ghoul.cpp"),
        Object(Matching, "Em309GhoulSimple.cpp"),
        Object(Matching, "Em310Gargoyle.cpp"),
        Object(Matching, "Em314Ivy.cpp"),
        Object(Matching, "Em315Coffin.cpp"),
        Object(Matching, "Em316LaserSphere.cpp"),
        Object(Matching, "Em312DarkServant.cpp"),
        Object(Matching, "Em403WarLion.cpp"),
        Object(Matching, "EnemyFieldMagician.cpp"),
        Object(Matching, "EnemyQuarkFirst.cpp"),
        Object(Matching, "EnemyManager.cpp"),
        Object(Matching, "EnemyQuarkStand.cpp"),
        Object(Matching, "GameBgm.cpp"),
        Object(Matching, "EnvSeBase.cpp"),
        Object(Matching, "EnvSeManager.cpp"),
        Object(Matching, "Em203GreaterDaemonRedMp.cpp"),
        Object(Matching, "Em208Queen.cpp"),
        Object(Matching, "Em302Kraken.cpp"),
        Object(Matching, "Em302KrakenMp.cpp"),
        Object(Matching, "Em303KrakenFoot.cpp"),
        Object(Matching, "Em303KrakenFootMp.cpp"),
        Object(Matching, "Em306GurgBeastDraw.cpp"),
        Object(Matching, "Em316LastLaser.cpp"),
        Object(Matching, "Em401_01_WhiteLeoPard.cpp"),
        Object(Matching, "EnemyJill.cpp"),
        Object(Matching, "EnemyLizerdBlade.cpp"),
        Object(Matching, "EnemyQuarkSecond.cpp"),
        Object(Matching, "EnemySeaLizerd.cpp"),
        Object(Matching, "EnemyTasha.cpp"),
        Object(Matching, "enemy_trista.cpp"),
    ],
})
config.libs.append({
    "lib": "nw4r",
    "mw_version": "Wii/1.3",
    "cflags": cflags_base,
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "nw4r/snd/SoundArchivePlayer.cpp", mw_version="Wii/1.5", cflags=cflags_game),
        # Built by the game with its own flags: RTTI, pooled strings and the assertions of the headers.
        Object(Matching, "snd/DvdSoundArchive.cpp", mw_version="Wii/1.5", cflags=cflags_game),
        Object(Matching, "snd/SoundArchive.cpp", mw_version="Wii/1.5", cflags=cflags_game),
    ],
})
config.libs.append({
    "lib": "nw4hbm",
    "mw_version": "Wii/1.3",
    "cflags": cflags_base,
    "progress_category": "sdk",
    "objects": [],
})
config.libs.append({
    "lib": "rvl_sdk",
    "mw_version": "Wii/1.3",
    "cflags": cflags_base,
    "progress_category": "sdk",
    "objects": [
    ],
})
config.libs.append({
    "lib": "dwc",
    "mw_version": "Wii/1.3",  # "<< RVL_SDK - DWC \\trelease build: ... (0x4302_172) >>" in the game
    "cflags": [*cflags_gamespy, "-func_align 16"],
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "dwc/dwc_base64.c"),
        Object(Matching, "dwc/dwc_error.c"),
        Object(Matching, "dwc/dwc_init.c"),
        Object(Matching, "dwc/dwc_memfunc.c"),
        Object(Matching, "dwc/dwc_report.c"),
        Object(Matching, "dwc/dwc_ghttp.c"),
        Object(Matching, "dwc_lanmatch.c"),
        Object(Matching, "dwc/dwc_nonport.c"),
        Object(Matching, "dwc/dwci_np_math.c"),
        Object(Matching, "dwc/dwc_common.c"),
        Object(Matching, "dwc/dwc_friend.c"),
        Object(Matching, "dwc/dwc_login.c"),
        Object(Matching, "dwc/dwc_main.c"),
        Object(Matching, "dwc/dwc_match.c"),
        Object(Matching, "dwc/dwc_reliable.c"),
        Object(Matching, "dwc/dwc_transport.c"),
        Object(Matching, "dwc/dwc_cf.c"),
        Object(Matching, "dwc/dwc_account.c"),
        Object(Matching, "dwc/dwc_auth_interface.c"),
        Object(Matching, "dwc/dwc_encsession.c"),
        Object(Matching, "dwc/dwc_nastime.c"),
        Object(Matching, "dwc/dwc_prof.c"),
        Object(Matching, "dwc/dwc_ranking.c"),
        Object(Matching, "dwc/dwc_ranksession.c"),
    ],
})
config.libs.append({
    "lib": "revoex",
    "mw_version": "GC/3.0a5.2",
    "cflags": [*cflags_rvl_sdk, "-lang=c99"],
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "ncdsystem.c"),
    ],
})
config.libs.append({
    "lib": "revoex_net",
    "mw_version": "GC/3.0a5.2",
    "cflags": [*cflags_rvl_sdk, "-lang=c99", "-ipa file", "-inline noauto"],
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "revoex/neterrorcode.c"),
        Object(Matching, "revoex/NETVersion.c"),
        Object(Matching, "revoex/wireless_macaddr.c"),
        Object(Matching, "revoex/netmemcpy.c"),
        Object(Matching, "revoex/netmemset.c"),
        Object(Matching, "revoex/md5.c"),
        Object(Matching, "revoex/net_aes.c"),
        Object(Matching, "revoex/net_crc.c"),
    ],
})
config.libs.append({
    "lib": "revoex_nhttp",
    "mw_version": "GC/3.0a5.2",
    "cflags": [*cflags_rvl_sdk, "-lang=c99"],
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "revoex/NHTTP_bgnend.c"),
        Object(Matching, "revoex/NHTTP_control.c"),
        Object(Matching, "revoex/NHTTP_list.c"),
        Object(Matching, "revoex/NHTTP_os_RVL.c"),
        Object(Matching, "revoex/NHTTP_recvbuf.c"),
        Object(Matching, "revoex/NHTTP_request.c"),
        Object(Matching, "revoex/NHTTP_response.c"),
        Object(Matching, "revoex/NHTTP_socket_RVL.c"),
        Object(Matching, "revoex/NHTTP_stdlib_RVL.c"),
        Object(Matching, "revoex/NHTTP_thread.c", extra_cflags=["-inline noauto"]),
        Object(Matching, "revoex/d_nhttp_private.c"),
        Object(Matching, "revoex/d_nhttp.c"),
        Object(Matching, "revoex/d_nhttp_common.c"),
        Object(Matching, "revoex/NWC24Config.c"),
        Object(Matching, "revoex/NWC24UserId.c", extra_cflags=["-ipa file"]),
    ],
})
config.libs.append({
    "lib": "revoex_vendored",
    "src_dir": "libs/RVL_SDK/src",
    "mw_version": "GC/3.0a5.2",
    "cflags": [*cflags_rvl_sdk, "-lang=c99"],
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "revolution/NWC24/NWC24Manage.c"),
        Object(Matching, "revolution/NWC24/NWC24Schedule.c"),
        Object(Matching, "revolution/NWC24/NWC24Ipc.c"),
        Object(Matching, "revolution/NWC24/NWC24System.c"),
    ],
})
config.libs.append({
    "lib": "revoex_time",
    "src_dir": "libs/RVL_SDK/src",
    "mw_version": "GC/3.0a5.2",
    "cflags": [*cflags_rvl_sdk, "-lang=c99", "-ipa file"],
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "revolution/NWC24/NWC24Time.c"),
    ],
})
config.libs.append({
    "lib": "revoex_so",
    "src_dir": "libs/RVL_SDK/src",
    "mw_version": "GC/3.0a5.2",
    "cflags": [*cflags_rvl_sdk, "-lang=c99", "-ipa file"],
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "revolution/SO/SO.c"),
        Object(Matching, "revolution/SO/SOCKET.c"),
        Object(Matching, "revolution/SSL/SSL.c"),
        Object(Matching, "revolution/SSL/unk_806A5C88.c"),
    ],
})
config.libs.append({
    "lib": "vf_vendored",
    "src_dir": "libs/RVL_SDK/src",
    "mw_version": "Wii/1.3",
    "cflags": [*cflags_rvl_sdk, "-lang=c99", "-ipa file", "-func_align 16"],
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "revolution/VF/pf_memset.c"),
        Object(Matching, "revolution/VF/pf_code.c"),
        Object(Matching, "revolution/VF/unk_806A5DC0.c"),
        Object(Matching, "revolution/VF/unk_806A5EF0.c"),
        Object(Matching, "revolution/VF/pf_cp932.c"),
        Object(Matching, "revolution/VF/unk_806A6590.c"),
        Object(Matching, "revolution/VF/pf_init_prfile2.c"),
        Object(Matching, "revolution/VF/unk_806A65E0.c"),
        Object(Matching, "revolution/VF/unk_806A6600.c"),
        Object(Matching, "revolution/VF/VFSys.c"),
        Object(Matching, "revolution/VF/dHash.c"),
        Object(Matching, "revolution/VF/dCommon.c"),
        Object(Matching, "revolution/VF/unk_806A6C90.c"),
    ],
})
config.libs.append({
    "lib": "ndev_vendored",
    "src_dir": "libs/RVL_SDK/src",
    "mw_version": "GC/3.0a5.2",
    "cflags": [*cflags_rvl_sdk, "-lang=c99", "-fp_contract off", "-ipa file"],
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "revolution/NdevExi2AD/DebuggerDriver.c"),
        Object(Matching, "revolution/NdevExi2AD/exi2.c"),
    ],
})
config.libs.append({
    "lib": "msl_cpp",  # the C++ library: with exceptions, and with enums of the smallest size (ios_base, codecvt)
    "src_dir": "libs/PowerPC_EABI_Support/src",
    "mw_version": "Wii/1.1",
    "cflags": [*cflags_mslc, "-lang=c++", "-Cpp_exceptions on", "-RTTI on", "-enum min", "-inline auto"],
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "MSL_CPP/MSL_Common/ios.cpp"),
        Object(NonMatching, "MSL_CPP/MSL_Common/iostream.cpp"),
        Object(NonMatching, "MSL_CPP/MSL_Common/locale.cpp"),
        Object(Matching, "MSL_CPP/MSL_Common/shared_ptr.cpp"),
    ],
})
config.libs.append({
    "lib": "rvl_sdk_exi",  # built without scheduling: all 19 functions of the file have the plain order of -O3
    "src_dir": "libs/RVL_SDK/src",
    "mw_version": "Wii/1.1",
    "cflags": ["-O3,p" if flag == "-O4,p" else flag for flag in cflags_rvl_sdk_decomp],
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "revolution/exi/EXIBios.c"),
    ],
})
config.libs.append({
    "lib": "rvl_sdk_vendored",
    "src_dir": "libs/RVL_SDK/src",
    "mw_version": "Wii/1.1",
    "cflags": cflags_rvl_sdk_decomp,
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "revolution/esp/esp.c"),
        Object(Matching, "revolution/thp/THPDec.c", mw_version="Wii/1.0"),
        Object(Matching, "revolution/thp/THPAudio.c"),
        Object(Matching, "revolution/exi/EXIUart.c"),
        Object(Matching, "revolution/exi/EXICommon.c"),
        Object(Matching, "revolution/os/OSAlloc.c"),
        Object(Matching, "revolution/os/OSArena.c"),
        Object(Matching, "revolution/os/OSAudioSystem.c"),
        Object(Matching, "revolution/os/OSCache.c"),
        Object(Matching, "revolution/os/OSContext.c"),
        Object(Matching, "revolution/os/OSFatal.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/os/OSFont.c"),
        Object(Matching, "revolution/os/OSMessage.c"),
        Object(Matching, "revolution/os/OSMemory.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/os/OSMutex.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/os/OSRtc.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/os/OSSync.c"),
        Object(Matching, "revolution/os/OSThread.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/os/OSTime.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/os/OSPlayRecord.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/os/OSStateFlags.c"),
        Object(Matching, "revolution/os/OSNandbootInfo.c"),
        Object(Matching, "revolution/os/__start.c"),
        Object(Matching, "revolution/os/__ppc_eabi_init.c", extra_cflags=cflags_rvl_sdk_decomp_o1),
        Object(Matching, "revolution/mtx/mtx.c"),
        Object(Matching, "revolution/mtx/mtxvec.c"),
        Object(Matching, "revolution/mtx/mtx44.c"),
        Object(Matching, "revolution/mtx/mtx44vec.c"),
        Object(Matching, "revolution/mtx/vec.c"),
        Object(Matching, "revolution/dvd/dvdqueue.c"),
        Object(Matching, "revolution/dvd/dvderror.c"),
        Object(Matching, "revolution/dvd/dvd_broadway.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/vi/vi.c", mw_version="Wii/1.1", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/vi/i2c.c", mw_version="Wii/1.1", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/vi/vi3in1.c", mw_version="Wii/1.1", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/ax/AX.c"),
        Object(Matching, "revolution/ax/AXAlloc.c"),
        Object(Matching, "revolution/ax/AXAux.c"),
        Object(Matching, "revolution/ax/AXCL.c"),
        Object(Matching, "revolution/base/PPCArch.c"),
        Object(Matching, "revolution/mtx/quat.c"),
        Object(Matching, "revolution/ax/AXSPB.c", extra_cflags=cflags_rvl_sdk_decomp_noauto),
        Object(Matching, "revolution/ax/AXVPB.c"),
        Object(Matching, "revolution/ax/AXComp.c"),
        Object(Matching, "revolution/ax/DSPCode.c"),
        Object(Matching, "revolution/ax/AXProf.c"),
        Object(Matching, "revolution/axfx/AXFXReverbHiExp.c", extra_cflags=["-fp_contract off"]),
        Object(Matching, "revolution/axfx/AXFXDelayExp.c", extra_cflags=["-fp_contract off"]),
        Object(Matching, "revolution/axfx/AXFXDelayExpDpl2.c", extra_cflags=["-fp_contract off"]),
        Object(Matching, "revolution/axfx/AXFXReverbStdExp.c", extra_cflags=["-fp_contract off"]),
        Object(Matching, "revolution/axfx/AXFXReverbStdExpDpl2.c", extra_cflags=["-fp_contract off"]),
        Object(Matching, "revolution/dsp/dsp.c"),
        Object(Matching, "revolution/dsp/dsp_debug.c"),
        Object(Matching, "revolution/dsp/dsp_task.c"),
        Object(Matching, "revolution/gx/GXInit.c"),
        Object(Matching, "revolution/gx/GXAttr.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/gx/GXGeometry.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/gx/GXFrameBuf.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/gx/GXTev.c"),
        Object(Matching, "revolution/gx/GXPixel.c"),
        Object(Matching, "revolution/gx/GXDisplayList.c"),
        Object(Matching, "revolution/gx/GXTransform.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/mem/mem_heapCommon.c"),
        Object(Matching, "revolution/mem/mem_expHeap.c"),
        Object(Matching, "revolution/mem/mem_frameHeap.c"),
        Object(Matching, "revolution/euart/euart.c"),
        Object(Matching, "revolution/ipc/ipcMain.c"),
        Object(Matching, "revolution/ipc/memory.c"),
        Object(Matching, "revolution/nand/NANDCheck.c"),
        Object(Matching, "revolution/bte/gki/gki_buffer.c"),
        Object(Matching, "revolution/bte/gki/gki_time.c"),
        Object(Matching, "revolution/bte/hci/hcisu_h2.c"),
        Object(Matching, "revolution/bte/main/bte_hcisu.c"),
        Object(Matching, "revolution/bte/main/bte_main.c"),
        Object(Matching, "revolution/bte/main/btu_task1.c"),
        Object(Matching, "revolution/bte/bta/sys/bd.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/bta/sys/bta_sys_conn.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/bta/sys/bta_sys_cfg.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/bta/sys/bta_sys_main.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/bta/sys/ptim.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/bta/dm/bta_dm_main.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/btm/btm_dev.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/btm/btm_devctl.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/btm/btm_discovery.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/gap/gap_utils.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/l2cap/l2c_api.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/rfcomm/port_utils.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/rfcomm/rfc_l2cap_if.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/rfcomm/rfc_port_if.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/sdp/sdp_db.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/sdp/sdp_main.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/tpl/TPL.c"),
        Object(Matching, "revolution/si/SIBios.c"),
        Object(Matching, "revolution/axfx/AXFXChorusExp.c", extra_cflags=["-fp_contract off"]),
        Object(Matching, "revolution/axfx/AXFXChorusExpDpl2.c", extra_cflags=["-fp_contract off"]),
        Object(Matching, "revolution/axfx/AXFXReverbHi.c", extra_cflags=["-fp_contract off"]),
        Object(Matching, "revolution/axfx/AXFXSrcCoef.c", extra_cflags=["-fp_contract off"]),
        Object(Matching, "revolution/axfx/AXFXHooks.c", extra_cflags=["-fp_contract off"]),
        Object(Matching, "revolution/axfx/AXFXLfoTable.c", extra_cflags=["-fp_contract off"]),
        Object(Matching, "revolution/si/SISamplingRate.c"),
        Object(Matching, "revolution/pad/Pad.c"),
        Object(Matching, "revolution/os/OS.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/os/OSAlarm.c"),
        Object(Matching, "revolution/os/OSError.c"),
        Object(Matching, "revolution/os/OSExec.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/os/OSInterrupt.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/os/OSPlayTime.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/os/OSCrc.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/os/OSLink.c"),
        Object(Matching, "revolution/os/OSIpc.c"),
        Object(Matching, "revolution/os/OSLaunch.c"),
        Object(Matching, "revolution/os/OSReset.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/os/OSStateTM.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/os/OSReboot.c"),
        Object(Matching, "revolution/os/OSUtf.c", mw_version="GC/3.0a5.2", extra_cflags=cflags_rvl_sdk_decomp),
        # noauto: __OSInitNet calls the weak NWC24 functions of its own file (their strings are left there)
        Object(Matching, "revolution/os/OSNet.c", extra_cflags=cflags_rvl_sdk_decomp_noauto),
        Object(Matching, "revolution/dvd/dvdfs.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/dvd/dvd.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/dvd/dvdidutils.c"),
        Object(Matching, "revolution/dvd/dvdFatal.c"),
        Object(Matching, "revolution/dvd/dvdDeviceError.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/ai/ai.c"),
        Object(Matching, "revolution/ax/AXOut.c"),
        Object(Matching, "revolution/gx/GXFifo.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/gx/GXMisc.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/gx/GXLight.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/gx/GXTexture.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(Matching, "revolution/gx/GXBump.c", mw_version="Wii/1.0", extra_cflags=cflags_rvl_sdk_decomp_noauto),
        Object(Matching, "revolution/gx/GXPerf.c"),
        Object(Matching, "revolution/mem/mem_allocator.c"),
        Object(Matching, "revolution/mem/mem_list.c"),
        Object(Matching, "revolution/fs/fs.c"),
        Object(Matching, "revolution/ipc/ipcclt.c"),
        Object(Matching, "revolution/ipc/ipcProfile.c"),
        # noauto for three NAND files: the game calls even the smallest helpers there (reserveFileDescriptor, nandOpen,
        # nandComposePerm). NANDCore.c inlines its own, so it has the default.
        Object(Matching, "revolution/nand/nand.c", extra_cflags=["-inline noauto"]),
        Object(Matching, "revolution/nand/NANDOpenClose.c", extra_cflags=["-inline noauto"]),
        Object(Matching, "revolution/nand/NANDCore.c"),
        Object(Matching, "revolution/nand/NANDLogging.c", extra_cflags=["-inline noauto"]),
        Object(Matching, "revolution/nand/NANDErrorMessage.c"),
        Object(Matching, "revolution/sc/scsystem.c"),
        Object(Matching, "revolution/sc/scapi.c"),
        Object(Matching, "revolution/sc/scapi_prdinfo.c"),
        Object(Matching, "revolution/cx/CXStreamingUncompression.c"),
        Object(Matching, "revolution/cx/CXUncompression.c"),
        Object(Matching, "revolution/wenc/wenc.c", mw_version="GC/3.0a5.2"),
        Object(Matching, "revolution/arc/arc.c"),
        Object(Matching, "revolution/bte/hci/uusb_ppc.c"),
        Object(Matching, "revolution/bte/bta/dm/bta_dm_act.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/bta/dm/bta_dm_api.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/bta/dm/bta_dm_cfg.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/bta/dm/bta_dm_pm.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa off", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/btm/btm_sco.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/btm/btm_sec.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/btu/btu_hcif.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/hid/hidh_api.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/l2cap/l2c_link.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/rfcomm/port_rfc.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/rfcomm/rfc_utils.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/sdp/sdp_api.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/sdp/sdp_utils.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/wpad/WPAD.c", mw_version="Wii/1.0", extra_cflags=["-ipa file", "-fp_contract off"]),
        Object(Matching, "revolution/wpad/WPADHIDParser.c", extra_cflags=["-ipa file", "-fp_contract off", "-inline noauto"]),
        Object(Matching, "revolution/wpad/WPADEncrypt.c", extra_cflags=["-ipa file", "-fp_contract off", "-inline noauto"]),
        Object(Matching, "revolution/wpad/WPADMem.c", extra_cflags=["-ipa file", "-fp_contract off", "-inline noauto"]),
        Object(Matching, "revolution/wpad/unk_8066E080.c", extra_cflags=["-ipa file", "-fp_contract off", "-inline noauto"]),
        Object(Matching, "revolution/kpad/KPAD.c", mw_version="Wii/1.0", extra_cflags=["-ipa file", "-fp_contract off"]),
        Object(Matching, "revolution/kpad/KMPLS.c", extra_cflags=["-ipa file", "-fp_contract off"]),
        Object(Matching, "revolution/kpad/KZMplsTestSub.c", extra_cflags=["-ipa file", "-fp_contract off"]),
        Object(Matching, "revolution/usb/usb.c", extra_cflags=["-ipa file", "-fp_contract off"]),
        Object(Matching, "revolution/wud/WUD.c", extra_cflags=["-ipa file", "-fp_contract off"]),
        Object(Matching, "revolution/wud/WUDHidHost.c", extra_cflags=["-ipa file", "-fp_contract off"]),
        Object(Matching, "revolution/bte/gki/gki_ppc.c", extra_cflags=["-ipa file", "-fp_contract off"]),
        Object(Matching, "revolution/bte/main/bte_logmsg.c"),
        Object(Matching, "revolution/bte/bta/hh/bta_hh_act.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/bta/hh/bta_hh_api.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/bta/hh/bta_hh_cfg.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/bta/hh/bta_hh_main.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/bta/hh/bta_hh_utils.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/btm/btm_acl.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/btm/btm_inq.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa off", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/btm/btm_main.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/btm/btm_pm.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/btu/btu_init.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/gap/gap_conn.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/hcic/hcicmds.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/hid/hidd_api.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/hid/hidd_conn.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/hid/hidd_mgmt.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/hid/hidd_pm.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/hid/hidh_conn.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/l2cap/l2c_csm.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/l2cap/l2c_utils.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/rfcomm/port_api.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/rfcomm/rfc_port_fsm.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/sdp/sdp_discovery.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/bta/sys/utl.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/main/bte_init.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/gap/gap_api.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/l2cap/l2c_main.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/rfcomm/rfc_mx_fsm.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/rfcomm/rfc_ts_frames.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/sdp/sdp_server.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(Matching, "revolution/bte/stack/wbt/wbt_ext.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
    ],
})
config.libs.append({
    "lib": "hbm_vendored",
    "src_dir": "libs/RVL_SDK/src",
    "mw_version": "Wii/1.3",
    "cflags": cflags_hbm,
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "revolution/hbm/mix.c"),
        Object(Matching, "revolution/hbm/syn.c"),
        Object(Matching, "revolution/hbm/synctrl.c"),
        Object(Matching, "revolution/hbm/synenv.c"),
        Object(Matching, "revolution/hbm/synmix.c"),
        Object(Matching, "revolution/hbm/synpitch.c"),
        Object(Matching, "revolution/hbm/synsample.c"),
        Object(Matching, "revolution/hbm/synvoice.c"),
        Object(Matching, "revolution/hbm/HBMFrameController.cpp"),
        Object(Matching, "revolution/hbm/HBMAnmController.cpp"),
        Object(Matching, "revolution/hbm/HBMGUIManager.cpp"),
        Object(Matching, "revolution/hbm/HBMController.cpp"),
        Object(Matching, "revolution/hbm/HBMRemoteSpk.cpp"),
        Object(Matching, "revolution/hbm/HBMAxSound.cpp"),
        Object(Matching, "revolution/hbm/HBMCommon.cpp"),
        Object(Matching, "revolution/hbm/HBMBase.cpp"),
        Object(Matching, "revolution/hbm/seq.c"),
    ],
})
config.libs.append({
    "lib": "nw4r_vendored",
    "src_dir": "libs/nw4r/src",
    "mw_version": "Wii/1.3",
    "cflags": cflags_nw4r_vendored,
    "progress_category": "sdk",
    "objects": [
        Object(NonMatching, "lyt/lyt_group.cpp"),
        Object(NonMatching, "ut/ut_CharStrmReader.cpp"),
        Object(Matching, "snd/snd_AxManager.cpp"),
        Object(Matching, "snd/snd_AxfxImpl.cpp"),
        Object(Matching, "snd/snd_Bank.cpp"),
        Object(Matching, "snd/snd_BankFile.cpp"),
        Object(Matching, "snd/snd_BasicSound.cpp"),
        Object(Matching, "snd/snd_BiquadFilterPreset.cpp"),
        Object(Matching, "snd/snd_EnvGenerator.cpp"),
        Object(Matching, "snd/snd_FxChorusDpl2.cpp"),
        Object(Matching, "snd/snd_FxDelayDpl2.cpp"),
        Object(Matching, "snd/snd_FxReverbStdDpl2.cpp"),
        Object(Matching, "snd/snd_InstancePool.cpp"),
        Object(Matching, "snd/snd_Lfo.cpp"),
        Object(Matching, "snd/snd_PlayerHeap.cpp"),
        Object(Matching, "snd/snd_RemoteSpeakerManager.cpp"),
        Object(Matching, "snd/snd_SoundArchiveFile.cpp"),
        Object(Matching, "snd/snd_SoundHandle.cpp"),
        Object(Matching, "snd/snd_SoundHeap.cpp"),
        Object(Matching, "snd/snd_SoundSystem.cpp"),
        Object(Matching, "snd/snd_StrmChannel.cpp"),
        Object(Matching, "snd/snd_StrmFile.cpp"),
        Object(Matching, "snd/snd_StrmSound.cpp"),
        Object(Matching, "snd/snd_StrmSoundHandle.cpp"),
        Object(Matching, "snd/snd_Task.cpp"),
        Object(Matching, "snd/snd_TaskManager.cpp"),
        Object(Matching, "snd/snd_TaskThread.cpp"),
        Object(Matching, "snd/snd_Util.cpp"),
        Object(Matching, "snd/snd_WaveSound.cpp"),
        Object(Matching, "snd/snd_WaveSoundHandle.cpp"),
        Object(Matching, "snd/snd_WsdFile.cpp"),
        Object(Matching, "snd/snd_WsdPlayer.cpp"),
        Object(Matching, "snd/snd_adpcm.cpp"),
        Object(Matching, "db/db_console.cpp"),
        Object(Matching, "db/db_DbgPrintBase.cpp"),
        Object(Matching, "db/db_assert.cpp"),
        Object(Matching, "snd/snd_AxVoice.cpp", mw_version="Wii/1.0"),
        Object(Matching, "snd/snd_AxVoiceManager.cpp"),
        Object(Matching, "snd/snd_BasicPlayer.cpp"),
        Object(Matching, "snd/snd_RemoteSpeaker.cpp"),
        Object(Matching, "snd/snd_SeqFile.cpp"),
        Object(Matching, "snd/snd_SeqSound.cpp"),
        Object(Matching, "snd/snd_SeqSoundHandle.cpp"),
        Object(Matching, "snd/snd_SeqTrack.cpp"),
        Object(Matching, "snd/snd_Voice.cpp", extra_cflags=['-fp_contract off']),
        Object(Matching, "snd/snd_WaveFile.cpp"),
        Object(Matching, "snd/snd_Channel.cpp"),
        Object(Matching, "snd/snd_DisposeCallbackManager.cpp"),
        Object(Matching, "snd/snd_FrameHeap.cpp"),
        Object(Matching, "snd/snd_MmlParser.cpp"),
        Object(Matching, "snd/snd_MmlSeqTrack.cpp"),
        Object(Matching, "snd/snd_MmlSeqTrackAllocator.cpp"),
        Object(Matching, "snd/snd_MidiSeqPlayer.cpp"),
        Object(Matching, "snd/snd_SeqPlayer.cpp"),
        Object(Matching, "snd/snd_SoundPlayer.cpp"),
        Object(Matching, "snd/snd_SoundStartable.cpp"),
        Object(Matching, "snd/snd_SoundThread.cpp"),
        Object(Matching, "snd/snd_StrmPlayer.cpp"),
        Object(Matching, "snd/snd_VoiceManager.cpp"),
        Object(Matching, "snd/snd_ExternalSoundPlayer.cpp"),
        Object(Matching, "snd/snd_Sound3DActor.cpp"),
        Object(Matching, "snd/snd_Sound3DCalculator.cpp"),
        Object(Matching, "snd/snd_Sound3DEngine.cpp"),
        Object(Matching, "snd/snd_Sound3DListener.cpp"),
        Object(Matching, "snd/snd_Sound3DManager.cpp"),
        Object(Matching, "snd/snd_SoundActor.cpp"),
        Object(Matching, "snd/snd_debug.cpp"),
        Object(Matching, "ut/ut_CharWriter.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(Matching, "ut/ut_TextWriterBase.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(Matching, "ut/ut_list.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(Matching, "ut/ut_LinkList.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(Matching, "ut/ut_TagProcessorBase.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(Matching, "ut/ut_IOStream.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(Matching, "ut/ut_FileStream.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(Matching, "ut/ut_DvdFileStream.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(Matching, "ut/ut_DvdLockedFileStream.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(Matching, "math/math_triangular.cpp"),
        Object(Matching, "math/math_types.cpp"),
    ],
})
config.libs.append({
    "lib": "nw4hbm_vendored",
    "src_dir": "libs",
    "mw_version": "Wii/1.1",
    "cflags": cflags_nw4hbm_vendored,
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "nw4hbm/lyt/lyt_common.cpp"),
        Object(Matching, "nw4hbm/ut/ut_CharWriter.cpp"),
        Object(Matching, "nw4hbm/ut/ut_ResFontBase.cpp"),
        Object(Matching, "nw4hbm/ut/ut_TextWriterBase.cpp"),
        Object(Matching, "nw4hbm/lyt/lyt_animation.cpp"),
        Object(Matching, "nw4hbm/lyt/lyt_layout.cpp"),
        Object(Matching, "nw4hbm/lyt/lyt_material.cpp"),
        Object(Matching, "nw4hbm/lyt/lyt_pane.cpp"),
        Object(Matching, "nw4hbm/lyt/lyt_picture.cpp"),
        Object(Matching, "nw4hbm/lyt/lyt_textBox.cpp"),
        Object(Matching, "nw4hbm/lyt/lyt_window.cpp"),
        Object(Matching, "nw4hbm/lyt/lyt_arcResourceAccessor.cpp", mw_version="Wii/1.0a"),
        Object(Matching, "nw4hbm/lyt/lyt_bounding.cpp"),
        Object(Matching, "nw4hbm/lyt/lyt_drawInfo.cpp"),
        Object(Matching, "nw4hbm/lyt/lyt_group.cpp"),
        Object(Matching, "nw4hbm/lyt/lyt_resourceAccessor.cpp"),
        Object(Matching, "nw4hbm/ut/ut_CharStrmReader.cpp"),
        Object(Matching, "nw4hbm/ut/ut_Font.cpp"),
        Object(Matching, "nw4hbm/ut/ut_ResFont.cpp"),
        Object(Matching, "nw4hbm/ut/ut_binaryFileFormat.cpp"),
        Object(Matching, "nw4hbm/ut/ut_list.cpp"),
        Object(Matching, "nw4hbm/ut/ut_LinkList.cpp"),
        Object(Matching, "nw4hbm/ut/ut_TagProcessorBase.cpp"),
        Object(Matching, "nw4hbm/math/math_triangular.cpp"),
    ],
})
config.libs.append({
    "lib": "msl_vendored",
    "src_dir": "libs/PowerPC_EABI_Support/src",
    "mw_version": "Wii/1.1",
    "cflags": cflags_mslc,
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "MetroTRK/custconn/CircleBuffer.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/mem_TRK.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/nubevent.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/serpoll.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/support.c", mw_version="Wii/1.0a", cflags=cflags_trk, extra_cflags=["-str","pool"]),
        Object(Matching, "MetroTRK/mpc_7xx_603e.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/msgbuf.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/msghndlr.c", mw_version="Wii/1.0a", cflags=cflags_trk, extra_cflags=["-str","pool"]),
        Object(Matching, "MetroTRK/targimpl.c", mw_version="Wii/1.0a", cflags=cflags_trk, extra_cflags=["-inline","auto","-pool","off"]),
        Object(Matching, "MSL_C/MSL_Common/file_io.c"),
        Object(Matching, "MSL_C/MSL_Common/mbstring.c"),
        Object(Matching, "MSL_C/MSL_Common/mem.c"),
        Object(Matching, "MSL_C/MSL_Common/math_api.c"),
        Object(Matching, "MSL_C/MSL_Common/printf.c"),
        Object(Matching, "MSL_C/MSL_Common/qsort.c"),
        Object(Matching, "MSL_C/MSL_Common/scanf.c"),
        Object(Matching, "Runtime/global_destructor_chain.c", cflags=cflags_runtime_ppc),
        Object(Matching, "Runtime/ptmf.c", cflags=cflags_runtime_ppc),
        Object(Matching, "Runtime/runtime.c", cflags=cflags_runtime_ppc),
        Object(Matching, "MetroTRK/dolphin_trk.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MSL_C/MSL_Common/string.c"),
        Object(Matching, "MSL_C/MSL_Common/wstring.c"),
        Object(Matching, "MetroTRK/custconn/MWCriticalSection_gc.cpp", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/dispatch.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/flush_cache.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/main_TRK.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/mainloop.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/msg.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/mslsupp.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/notify.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/nubinit.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/targcont.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MSL_C/MSL_Common/FILE_POS.c"),
        Object(Matching, "MSL_C/MSL_Common/alloc.c"),
        Object(Matching, "MSL_C/MSL_Common/ansi_files.c"),
        Object(Matching, "MSL_C/MSL_Common/buffer_io.c"),
        Object(Matching, "MSL_C/MSL_Common/char_io.c"),
        Object(Matching, "MSL_C/MSL_Common/ctype.c"),
        Object(Matching, "MSL_C/MSL_Common/errno.c"),
        Object(Matching, "MSL_C/MSL_Common/float.c"),
        Object(Matching, "MSL_C/MSL_Common/locale.c"),
        Object(Matching, "MSL_C/MSL_Common/mem_funcs.c"),
        Object(Matching, "MSL_C/MSL_Common/rand.c"),
        Object(Matching, "MSL_C/MSL_Common/signal.c"),
        Object(Matching, "MSL_C/MSL_Common/strtold.c"),
        Object(Matching, "MSL_C/MSL_Common/strtoul.c"),
        Object(Matching, "MSL_C/MSL_Common/wchar_io.c"),
        Object(Matching, "MSL_C/MSL_Common/wctype.c"),
        Object(Matching, "MSL_C/MSL_Common/wprintf.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/ansi_fp.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/math_sun.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_atan2.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_ceil.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_copysign.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_cos.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_floor.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_frexp.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_ldexp.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_modf.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_sin.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_tan.c"),
        Object(Matching, "MSL_C/PPC_EABI/abort_exit_ppc_eabi.c"),
        Object(Matching, "MSL_C/PPC_EABI/uart_console_io_gcn.c"),
        Object(Matching, "Runtime/__va_arg.c", cflags=cflags_runtime_ppc),
        Object(Matching, "MetroTRK/custconn/cc_gdev.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/dolphin_trk_glue.c", mw_version="Wii/1.0a", cflags=cflags_trk, extra_cflags=["-str","pool"]),
        Object(Matching, "MetroTRK/string_TRK.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/target_options.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/targsupp.s", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MetroTRK/__exception.s", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(Matching, "MSL_C/MSL_Common/arith.c"),
        Object(Matching, "MSL_C/MSL_Common/direct_io.c"),
        Object(Matching, "MSL_C/MSL_Common/extras.c"),
        Object(Matching, "MSL_C/MSL_Common/misc_io.c"),
        Object(Matching, "MSL_C/MSL_Common/secure_error.c"),
        Object(Matching, "MSL_C/MSL_Common/wmem.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_acos.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_asin.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_fmod.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_log.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_log10.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_pow.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_rem_pio2.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_sqrt.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/w_acos.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/w_asin.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/w_atan2.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/w_fmod.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/w_log10.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/w_pow.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/w_sqrt.c"),
        Object(Matching, "MSL_C/PPC_EABI/math_ppc.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/k_cos.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/k_rem_pio2.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/k_sin.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/k_tan.c"),
        Object(Matching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_atan.c"),
        Object(Matching, "Runtime/__mem.c", cflags=cflags_runtime_ppc),
        Object(Matching, "Runtime/NMWException.cp", cflags=cflags_runtime_ppc, extra_cflags=["-Cpp_exceptions","on"]),
        Object(Matching, "Runtime/MWRTTI.cp", cflags=cflags_runtime_ppc, extra_cflags=["-Cpp_exceptions","on","-RTTI","on"]),
        Object(Matching, "Runtime/Gecko_ExceptionPPC.cp", cflags=cflags_runtime_ppc, extra_cflags=["-Cpp_exceptions","on","-RTTI","on"]),
        Object(Matching, "Runtime/__init_cpp_exceptions.cpp", cflags=cflags_runtime_ppc),
    ],
})
config.libs.append({
    "lib": "gamespy_vendored",
    "src_dir": "libs/gamespy",
    "mw_version": "Wii/1.5",
    "cflags": cflags_gamespy,
    "progress_category": "sdk",
    "objects": [
        Object(Matching, "common/gsUdpEngine.c"),
        Object(Matching, "common/gsXML.c"),
        Object(Matching, "hashtable.c"),
        Object(Matching, "darray.c"),
        Object(Matching, "md5c.c"),
        Object(Matching, "common/gsAvailable.c"),
        Object(Matching, "common/gsMemory.c"),
        Object(Matching, "common/gsPlatformSocket.c"),
        Object(Matching, "common/gsPlatformThread.c"),
        Object(Matching, "common/gsPlatformUtil.c"),
        Object(Matching, "GP/gp.c"),
        Object(Matching, "GP/gpi.c"),
        Object(Matching, "GP/gpiBuddy.c"),
        Object(Matching, "GP/gpiBuffer.c"),
        Object(Matching, "GP/gpiCallback.c"),
        Object(Matching, "GP/gpiConnect.c"),
        Object(Matching, "GP/gpiInfo.c"),
        Object(Matching, "GP/gpiKeys.c"),
        Object(Matching, "GP/gpiOperation.c"),
        Object(Matching, "GP/gpiPeer.c"),
        Object(Matching, "GP/gpiProfile.c"),
        Object(Matching, "GP/gpiSearch.c"),
        Object(Matching, "GP/gpiTransfer.c"),
        Object(Matching, "GP/gpiUnique.c"),
        Object(Matching, "GP/gpiUtility.c"),
        Object(Matching, "qr2/qr2.c"),
        Object(Matching, "qr2/qr2regkeys.c"),
        Object(Matching, "ghttp/ghttpBuffer.c"),
        Object(Matching, "ghttp/ghttpCallbacks.c"),
        Object(Matching, "ghttp/ghttpCommon.c"),
        Object(Matching, "ghttp/ghttpConnection.c"),
        Object(Matching, "ghttp/ghttpEncryption.c"),
        Object(Matching, "ghttp/ghttpMain.c"),
        Object(Matching, "ghttp/ghttpPost.c"),
        Object(Matching, "ghttp/ghttpProcess.c"),
        Object(Matching, "gstats/gbucket.c"),
        Object(Matching, "gstats/gstats.c"),
        Object(Matching, "natneg/NATify.c"),
        Object(Matching, "natneg/natneg.c"),
        Object(Matching, "serverbrowsing/sb_crypt.c"),
        Object(Matching, "serverbrowsing/sb_queryengine.c"),
        Object(Matching, "serverbrowsing/sb_server.c"),
        Object(Matching, "serverbrowsing/sb_serverlist.c"),
        Object(Matching, "serverbrowsing/sb_serverbrowsing.c"),
        Object(Matching, "gt2/gt2Auth.c"),
        Object(Matching, "gt2/gt2Buffer.c"),
        Object(Matching, "gt2/gt2Callback.c"),
        Object(Matching, "gt2/gt2Connection.c"),
        Object(Matching, "gt2/gt2Main.c"),
        Object(Matching, "gt2/gt2Message.c"),
        Object(Matching, "gt2/gt2Socket.c"),
        Object(Matching, "gt2/gt2Utility.c"),
    ],
})
# ==== END GENERATED: named TU objects ====

if args.mode == "configure":
    # Write build.ninja and objdiff.json
    generate_build(config)
elif args.mode == "progress":
    # Print progress information
    calculate_progress(config)
else:
    sys.exit("Unknown mode: " + args.mode)




# ==== BEGIN GENERATED: auto TU inventory ====
    # ==== AUTO TUs: rename in splits.txt then add to 'game' above ====
    # Each line: <unit name>: <function count>. To enable a TU, give it a
    # name in splits.txt (e.g. atn/Model.cpp) and add Object() to 'game'.
    # auto_00_80004000_init: 12 functions
    # auto_03_800081C0_text: 2 functions
    # auto_03_8000CBD0_text: 38 functions
    # auto_03_8000EE8C_text: 107 functions
    # auto_03_8001A2DC_text: 1 functions
    # auto_03_8001A444_text: 118 functions
    # auto_03_8001FB08_text: 406 functions
    # auto_03_8003E6B8_text: 20 functions
    # auto_03_80041A80_text: 49 functions
    # auto_03_800457A4_text: 2 functions
    # auto_03_80046214_text: 214 functions
    # auto_03_8005DC74_text: 206 functions
    # auto_03_8007708C_text: 67 functions
    # auto_03_80081E54_text: 36 functions
    # auto_03_80084FD8_text: 230 functions
    # auto_03_8009F70C_text: 29 functions
    # auto_03_800A2978_text: 53 functions
    # auto_03_800A686C_text: 9 functions
    # auto_03_800A73A4_text: 135 functions
    # auto_03_800B66A4_text: 107 functions
    # auto_03_800C37FC_text: 8 functions
    # auto_03_800C41D0_text: 21 functions
    # auto_03_800C6E60_text: 175 functions
    # auto_03_800D5738_text: 17 functions
    # auto_03_800D6BA0_text: 36 functions
    # auto_03_800D9410_text: 118 functions
    # auto_03_800E2A10_text: 333 functions
    # auto_03_8010DB88_text: 1 functions
    # auto_03_8010EB58_text: 93 functions
    # auto_03_8011770C_text: 143 functions
    # auto_03_80121F00_text: 30 functions
    # auto_03_80125320_text: 930 functions
    # auto_03_801A2290_text: 418 functions
    # auto_03_801CCE50_text: 36 functions
    # auto_03_801CFD68_text: 24 functions
    # auto_03_801D54C0_text: 22 functions
    # auto_03_801D80A0_text: 90 functions
    # auto_03_801E7FF8_text: 26 functions
    # auto_03_801EA4B0_text: 18 functions
    # auto_03_801EEE54_text: 2 functions
    # auto_03_801EF9B4_text: 37 functions
    # auto_03_801F2398_text: 7 functions
    # auto_03_801F33D4_text: 85 functions
    # auto_03_801FDE94_text: 35 functions
    # auto_03_80201E78_text: 20 functions
    # auto_03_80204230_text: 4 functions
    # auto_03_80204954_text: 130 functions
    # auto_03_8020FBC4_text: 63 functions
    # auto_03_80216A2C_text: 75 functions
    # auto_03_8021CC50_text: 100 functions
    # auto_03_8022513C_text: 115 functions
    # auto_03_80234A8C_text: 13 functions
    # auto_03_802371BC_text: 14 functions
    # auto_03_8023793C_text: 50 functions
    # auto_03_8024067C_text: 2 functions
    # auto_03_8024372C_text: 15 functions
    # auto_03_80244228_text: 95 functions
    # auto_03_8025457C_text: 33 functions
    # auto_03_8025A060_text: 166 functions
    # auto_03_8027278C_text: 129 functions
    # auto_03_80287E7C_text: 289 functions
    # auto_03_802B77AC_text: 90 functions
    # auto_03_802C7BE4_text: 28 functions
    # auto_03_802CCB20_text: 28 functions
    # auto_03_802D0038_text: 79 functions
    # auto_03_802DDD1C_text: 38 functions
    # auto_03_802E211C_text: 241 functions
    # auto_03_8030DA20_text: 99 functions
    # auto_03_8031B0A8_text: 496 functions
    # auto_03_80363C28_text: 150 functions
    # auto_03_80376B68_text: 341 functions
    # auto_03_803B27AC_text: 15 functions
    # auto_03_803B33F8_text: 305 functions
    # auto_03_803CCF64_text: 216 functions
    # auto_03_803E836C_text: 695 functions
    # auto_03_8042335C_text: 28 functions
    # auto_03_80426108_text: 304 functions
    # auto_03_804405F8_text: 167 functions
    # auto_03_80458270_text: 89 functions
    # auto_03_80468F54_text: 217 functions
    # auto_03_80479998_text: 198 functions
    # auto_03_80490884_text: 141 functions
    # auto_03_8049CDBC_text: 159 functions
    # auto_03_804AE4C4_text: 2 functions
    # auto_03_804AE820_text: 34 functions
    # auto_03_804B4C50_text: 88 functions
    # auto_03_804C2FF8_text: 15 functions
    # auto_03_804C566C_text: 19 functions
    # auto_03_804C8778_text: 25 functions
    # auto_03_804CD97C_text: 394 functions
    # auto_03_804FF9C0_text: 2 functions
    # auto_03_80500738_text: 197 functions
    # auto_03_805010C4_text: 164 functions
    # auto_03_8050DC5C_text: 103 functions
    # auto_03_80514724_text: 59 functions
    # auto_03_8051B924_text: 25 functions
    # auto_03_80521E20_text: 58 functions
    # auto_03_8052911C_text: 74 functions
    # auto_03_80531018_text: 46 functions
    # auto_03_8053A4E0_text: 4 functions
    # auto_03_8053AD28_text: 4 functions
    # auto_03_8053AFBC_text: 14 functions
    # auto_03_8053C6A8_text: 1 functions
    # auto_03_8053C754_text: 5 functions
    # auto_03_8053D0F8_text: 117 functions
    # auto_03_80545FFC_text: 30 functions
    # auto_03_80548D58_text: 70 functions
    # auto_03_8055353C_text: 5 functions
    # auto_03_805553D8_text: 1 functions
    # auto_03_80557E04_text: 2 functions
    # auto_03_8055936C_text: 1 functions
    # auto_03_8055A3E4_text: 5 functions
    # auto_03_8055B72C_text: 1 functions
    # auto_03_8055BB0C_text: 2 functions
    # auto_03_8055D6B8_text: 2 functions
    # auto_03_8055DBE0_text: 4 functions
    # auto_03_8055F040_text: 1 functions
    # auto_03_8055F328_text: 1 functions
    # auto_03_8055FE0C_text: 4 functions
    # auto_03_80560E9C_text: 4 functions
    # auto_03_8056142C_text: 4 functions
    # auto_03_80561B54_text: 1 functions
    # auto_03_805625A0_text: 6 functions
    # auto_03_80562BEC_text: 2 functions
    # auto_03_805630A4_text: 19 functions
    # auto_03_805634D4_text: 135 functions
    # auto_03_80574D20_text: 2 functions
    # auto_03_80575F10_text: 283 functions
    # auto_03_8059E0A8_text: 20 functions
    # auto_03_8059E7F0_text: 10 functions
    # auto_03_805A1F30_text: 100 functions
    # auto_03_805AE270_text: 166 functions
    # auto_03_805C02F0_text: 158 functions
    # auto_03_805CD448_text: 12 functions
    # auto_03_805CD9A4_text: 25 functions
    # auto_03_805CF6D8_text: 5 functions
    # auto_03_805D2A3C_text: 30 functions
    # auto_03_805D3CA0_text: 10 functions
    # auto_03_805D41F4_text: 18 functions
    # auto_03_805D56A4_text: 19 functions
    # auto_03_805D7CD4_text: 48 functions
    # auto_03_805DA5CC_text: 3 functions
    # auto_03_805DAB94_text: 3 functions
    # auto_03_805DB0F4_text: 84 functions
    # auto_03_805E06D4_text: 290 functions
    # auto_03_805F3DEC_text: 51 functions
    # auto_03_805F7034_text: 16 functions
    # auto_03_805F8428_text: 40 functions
    # auto_03_805FA6F8_text: 2114 functions
    # auto_03_8068B730_text: 1 functions
    # auto_03_8068BA50_text: 4 functions
    # auto_03_8068BC10_text: 2 functions
    # auto_03_8068C220_text: 2 functions
    # auto_03_8068CD1C_text: 2 functions
    # auto_03_8068D0A8_text: 2 functions
    # auto_03_8068D40C_text: 1 functions
    # auto_03_8068D7AC_text: 1 functions
    # auto_03_8068DCF0_text: 1 functions
    # auto_03_8068E080_text: 2 functions
    # auto_03_8068EA10_text: 4 functions
    # auto_03_8068EAF8_text: 3 functions
    # auto_03_8068EBA8_text: 4 functions
    # auto_03_8068F630_text: 1 functions
    # auto_03_80690068_text: 2 functions
    # auto_03_806901D0_text: 1 functions
    # auto_03_80690D60_text: 1 functions
    # auto_03_80690E9C_text: 1 functions
    # auto_03_80691B44_text: 4 functions
    # auto_03_80691C90_text: 1 functions
    # auto_03_80691CFC_text: 1 functions
    # auto_03_80691E1C_text: 4 functions
    # auto_03_8069293C_text: 1 functions
    # auto_03_806930D4_text: 6 functions
    # auto_03_80693730_text: 2 functions
    # auto_03_80693798_text: 3 functions
    # auto_03_806939C8_text: 1 functions
    # auto_03_806940A8_text: 3 functions
    # auto_03_8069512C_text: 1 functions
    # auto_03_8069533C_text: 10 functions
    # auto_03_80695AD0_text: 2 functions
    # auto_03_80695D84_text: 14 functions
    # auto_03_806965E8_text: 3 functions
    # auto_03_80697D34_text: 6 functions
    # auto_03_806985B0_text: 314 functions
    # auto_03_806A8F3C_text: 956 functions
    # auto_03_80705340_text: 112 functions
    # auto_03_8070B06C_text: 196 functions
    # auto_03_8071348C_text: 52 functions
    # auto_03_8071603C_text: 68 functions
    # auto_03_807187C8_text: 86 functions
    # auto_03_8071D0DC_text: 105 functions
    # auto_03_8072188C_text: 126 functions
    # auto_03_80725C8C_text: 2 functions
    # auto_03_80725D9C_text: 17 functions
    # auto_03_807263DC_text: 7 functions
    # auto_03_807267CC_text: 62 functions
    # auto_03_8072D204_text: 2 functions
    # auto_dt__Q210Metrowerks37_text: 1 functions
    # auto_dtor_8068BA80_text: 1 functions
    # auto_dtor_8068C0D4_text: 1 functions
    # auto_dtor_8068C3E8_text: 1 functions
    # auto_dtor_80691AC0_text: 1 functions
    # auto_dtor_80691E68_text: 1 functions
    # auto_dtor_80691EE4_text: 1 functions
    # auto_dtor_80692EFC_text: 1 functions
    # auto_dtor_80692F78_text: 1 functions
    # auto_dtor_80695138_text: 1 functions
    # auto_dtor_80695824_text: 1 functions
    # auto_fn_800082AC_text: 1 functions
    # auto_fn_8003E688_text: 1 functions
    # auto_fn_80041A50_text: 1 functions
    # auto_fn_80077058_text: 1 functions
    # auto_fn_80081DC8_text: 1 functions
    # auto_fn_800A291C_text: 1 functions
    # auto_fn_800B6684_text: 1 functions
    # auto_fn_800C41B4_text: 1 functions
    # auto_fn_800D5714_text: 1 functions
    # auto_fn_800E29B4_text: 1 functions
    # auto_fn_8010DB68_text: 1 functions
    # auto_fn_801175EC_text: 1 functions
    # auto_fn_80121EB0_text: 1 functions
    # auto_fn_80124FFC_text: 1 functions
    # auto_fn_801A226C_text: 1 functions
    # auto_fn_801CCE18_text: 1 functions
    # auto_fn_801CFC58_text: 1 functions
    # auto_fn_801D54A0_text: 1 functions
    # auto_fn_801D8080_text: 1 functions
    # auto_fn_801E7FD8_text: 1 functions
    # auto_fn_801EA390_text: 1 functions
    # auto_fn_801F1EA0_text: 1 functions
    # auto_fn_801F33A8_text: 1 functions
    # auto_fn_80201E1C_text: 1 functions
    # auto_fn_80216994_text: 1 functions
    # auto_fn_8021CB7C_text: 1 functions
    # auto_fn_80224A2C_text: 1 functions
    # auto_fn_80234A60_text: 1 functions
    # auto_fn_802371AC_text: 1 functions
    # auto_fn_802378E0_text: 1 functions
    # auto_fn_80243700_text: 1 functions
    # auto_fn_802441CC_text: 1 functions
    # auto_fn_80254530_text: 1 functions
    # auto_fn_8025A03C_text: 1 functions
    # auto_fn_8027276C_text: 1 functions
    # auto_fn_80287E54_text: 1 functions
    # auto_fn_802B753C_text: 1 functions
    # auto_fn_802C7BC8_text: 1 functions
    # auto_fn_802CCAFC_text: 1 functions
    # auto_fn_802CFFC8_text: 1 functions
    # auto_fn_802DDCFC_text: 1 functions
    # auto_fn_802E20FC_text: 1 functions
    # auto_fn_8030DA1C_text: 1 functions
    # auto_fn_8031B09C_text: 1 functions
    # auto_fn_80376AD4_text: 1 functions
    # auto_fn_803B2780_text: 1 functions
    # auto_fn_803B338C_text: 1 functions
    # auto_fn_803CCF38_text: 1 functions
    # auto_fn_803E78B4_text: 1 functions
    # auto_fn_80423340_text: 1 functions
    # auto_fn_80425FB0_text: 1 functions
    # auto_fn_804405CC_text: 1 functions
    # auto_fn_8045824C_text: 1 functions
    # auto_fn_80468F48_text: 1 functions
    # auto_fn_80479940_text: 1 functions
    # auto_fn_80490850_text: 1 functions
    # auto_fn_8049CDA0_text: 1 functions
    # auto_fn_804AE7C4_text: 1 functions
    # auto_fn_804B4C20_text: 1 functions
    # auto_fn_804C2FC8_text: 1 functions
    # auto_fn_804C563C_text: 1 functions
    # auto_fn_804C8748_text: 1 functions
    # auto_fn_804CD94C_text: 1 functions
    # auto_fn_804FF47C_text: 1 functions
    # auto_fn_804FF964_text: 1 functions
    # auto_fn_80501068_text: 1 functions
    # auto_fn_80514580_text: 1 functions
    # auto_fn_8051B904_text: 1 functions
    # auto_fn_80521DFC_text: 1 functions
    # auto_fn_805290FC_text: 1 functions
    # auto_fn_80530FB4_text: 1 functions
    # auto_fn_8053AF38_text: 1 functions
    # auto_fn_8053C564_text: 1 functions
    # auto_fn_8053C6CC_text: 1 functions
    # auto_fn_8053CF48_text: 1 functions
    # auto_fn_80545CEC_text: 1 functions
    # auto_fn_80548C9C_text: 1 functions
    # auto_fn_8055A444_text: 1 functions
    # auto_fn_8056313C_text: 1 functions
    # auto_fn_8057501C_text: 1 functions
    # auto_fn_805AE250_text: 1 functions
    # auto_fn_805CD990_text: 1 functions
    # auto_fn_805D3C90_text: 1 functions
    # auto_fn_805D41E0_text: 1 functions
    # auto_fn_805D5690_text: 1 functions
    # auto_fn_805D7CC0_text: 1 functions
    # auto_fn_805E0630_text: 1 functions
    # auto_fn_8068B39C_text: 1 functions
    # auto_fn_8068B770_text: 1 functions
    # auto_fn_8068BAC0_text: 1 functions
    # auto_fn_8068BB54_text: 1 functions
    # auto_fn_8068BC30_text: 1 functions
    # auto_fn_8068BD60_text: 1 functions
    # auto_fn_8068C040_text: 1 functions
    # auto_fn_8068C164_text: 1 functions
    # auto_fn_8068C240_text: 1 functions
    # auto_fn_8068C370_text: 1 functions
    # auto_fn_8068C440_text: 1 functions
    # auto_fn_8068C4B8_text: 1 functions
    # auto_fn_8068C72C_text: 1 functions
    # auto_fn_8068C9A0_text: 1 functions
    # auto_fn_8068CD2C_text: 1 functions
    # auto_fn_8068D0B8_text: 1 functions
    # auto_fn_8068D170_text: 1 functions
    # auto_fn_8068D3A0_text: 1 functions
    # auto_fn_8068D414_text: 1 functions
    # auto_fn_8068D7B8_text: 1 functions
    # auto_fn_8068DCF8_text: 1 functions
    # auto_fn_8068E09C_text: 1 functions
    # auto_fn_8068E270_text: 1 functions
    # auto_fn_8068E3FC_text: 1 functions
    # auto_fn_8068E554_text: 1 functions
    # auto_fn_8068E6E8_text: 1 functions
    # auto_fn_8068E878_text: 1 functions
    # auto_fn_8068EA70_text: 1 functions
    # auto_fn_8068EB20_text: 1 functions
    # auto_fn_8068EBF8_text: 1 functions
    # auto_fn_8068EC74_text: 1 functions
    # auto_fn_8068ECF4_text: 1 functions
    # auto_fn_8068EF6C_text: 1 functions
    # auto_fn_8068EFFC_text: 1 functions
    # auto_fn_8068F138_text: 1 functions
    # auto_fn_8068F410_text: 1 functions
    # auto_fn_8068F658_text: 1 functions
    # auto_fn_8068F6D0_text: 1 functions
    # auto_fn_8068F74C_text: 1 functions
    # auto_fn_8068F9B8_text: 1 functions
    # auto_fn_8068FA48_text: 1 functions
    # auto_fn_8068FB84_text: 1 functions
    # auto_fn_8068FE5C_text: 1 functions
    # auto_fn_80690094_text: 1 functions
    # auto_fn_80690230_text: 1 functions
    # auto_fn_806903A8_text: 1 functions
    # auto_fn_80690524_text: 1 functions
    # auto_fn_80690630_text: 1 functions
    # auto_fn_80690A98_text: 1 functions
    # auto_fn_8069172C_text: 1 functions
    # auto_fn_8069194C_text: 1 functions
    # auto_fn_80691B80_text: 1 functions
    # auto_fn_80691C9C_text: 1 functions
    # auto_fn_80691D08_text: 1 functions
    # auto_fn_80691F24_text: 1 functions
    # auto_fn_806920C0_text: 1 functions
    # auto_fn_806926D4_text: 1 functions
    # auto_fn_80692C3C_text: 1 functions
    # auto_fn_80692FF4_text: 1 functions
    # auto_fn_806936C0_text: 1 functions
    # auto_fn_80693758_text: 1 functions
    # auto_fn_80693884_text: 1 functions
    # auto_fn_80693AB8_text: 1 functions
    # auto_fn_80694008_text: 1 functions
    # auto_fn_80694048_text: 1 functions
    # auto_fn_8069407C_text: 1 functions
    # auto_fn_806943B8_text: 1 functions
    # auto_fn_806945A4_text: 1 functions
    # auto_fn_80694790_text: 1 functions
    # auto_fn_80694C38_text: 1 functions
    # auto_fn_806950E0_text: 1 functions
    # auto_fn_8069519C_text: 1 functions
    # auto_fn_80695230_text: 1 functions
    # auto_fn_80695270_text: 1 functions
    # auto_fn_806952C4_text: 1 functions
    # auto_fn_80695720_text: 1 functions
    # auto_fn_806958E0_text: 1 functions
    # auto_fn_806959D8_text: 1 functions
    # auto_fn_80695A50_text: 1 functions
    # auto_fn_80695B28_text: 1 functions
    # auto_fn_806966F4_text: 1 functions
    # auto_fn_806968A4_text: 1 functions
    # auto_fn_80696A54_text: 1 functions
    # auto_fn_80696FA8_text: 1 functions
    # auto_fn_806974B4_text: 1 functions
    # auto_fn_80705300_text: 1 functions
    # auto_fn_8070B060_text: 1 functions
    # auto_fn_80713480_text: 1 functions
    # auto_fn_80716030_text: 1 functions
    # auto_fn_80718780_text: 1 functions
    # auto_fn_8071D0D0_text: 1 functions
    # auto_fn_80721880_text: 1 functions
    # auto_fn_80725C80_text: 1 functions
    # auto_fn_80725D90_text: 1 functions
    # auto_fn_807263D0_text: 1 functions
    # auto_fn_807267C0_text: 1 functions
    # auto_fn_8072D180_text: 1 functions
    # auto_imbue__Q210Metrowerk_text: 1 functions
    # auto_overflow__Q210Metrow_text: 1 functions
    # auto_seekoff__Q210Metrowe_text: 1 functions
    # auto_seekpos__Q210Metrowe_text: 1 functions
    # auto_setbuf__Q210Metrower_text: 1 functions
    # auto_sync__Q210Metrowerks_text: 1 functions
    # auto_underflow__Q210Metro_text: 1 functions
# ==== END GENERATED: auto TU inventory ====
