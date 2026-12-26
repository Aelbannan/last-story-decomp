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
    *[f for f in cflags_base if f != "-RTTI off"],
    "-RTTI on",
    "-func_align 4",
    "-sdata 4",
    "-sdata2 4",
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

config.linker_version = "GC/1.3.2"

# Determined toolchain (verified against the original binary, see README):
# - Linker:  GC/1.3.2 (mwld 2.4.2) — the ONLY linker that reproduces the DOL
#   byte-exactly (newer mwlds drop the leading __init_cpp_exceptions entry from
#   .ctors; 4.x mwlds crash under wibo).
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
    "mw_version": "Wii/1.3",
    "cflags": cflags_game,
    "progress_category": "game",
    "objects": [
        Object(NonMatching, "AI/Script/AI_archer_attack01.cpp"),
        Object(NonMatching, "AI/Script/AI_em_bridge_archer.cpp"),
        Object(NonMatching, "AI/Script/AI_fr_type005.cpp"),
        Object(NonMatching, "AI/Script/AI_np_follow_player.cpp"),
        Object(NonMatching, "AI/Script/AI_np_tagger_random.cpp"),
        Object(NonMatching, "AI/Script/AI_np_type004.cpp"),
        Object(NonMatching, "AI/Script/AI_quark02.cpp"),
        Object(NonMatching, "AI/Script/AI_silence_guard01.cpp"),
        Object(NonMatching, "AI/Script/AI_fr_follow_player.cpp"),
        Object(NonMatching, "AI/Script/AI_fr_magic_pick01.cpp"),
        Object(NonMatching, "AI/Script/AI_fr_runaway.cpp"),
        Object(NonMatching, "AI/Script/AI_fr_sword_attack01.cpp"),
        Object(NonMatching, "AI/Script/AI_fr_sword_pointguard.cpp"),
        Object(NonMatching, "AI/Script/AI_fr_warppointescape.cpp"),
        Object(NonMatching, "AI/Script/AI_magic_attack01.cpp"),
        Object(NonMatching, "AI/Script/AI_magic_attack01_2.cpp"),
        Object(NonMatching, "AI/Script/AI_magic_attackstable01.cpp"),
        Object(NonMatching, "AI/Script/AI_magic_guard01.cpp"),
        Object(NonMatching, "AI/Script/AI_magic_guard01_2.cpp"),
        Object(NonMatching, "AI/Script/AI_np_approach.cpp"),
        Object(NonMatching, "AI/Script/AI_np_approach_plus.cpp"),
        Object(NonMatching, "AI/Script/AI_np_type001.cpp"),
        Object(NonMatching, "AI/Script/AI_np_type002.cpp"),
        Object(NonMatching, "AI/Script/AI_np_type003.cpp"),
        Object(NonMatching, "AI/Script/AI_np_type005.cpp"),
        Object(NonMatching, "AI/Script/AI_np_wait_reaction.cpp"),
        Object(NonMatching, "AI/Script/AI_np_wait_reaction_minus.cpp"),
        Object(NonMatching, "AI/Script/AI_np_wait_reaction_minus2.cpp"),
        Object(NonMatching, "AI/Script/AI_np_wait_reaction_plus.cpp"),
        Object(NonMatching, "AI/Script/AI_quark01.cpp"),
        Object(NonMatching, "AI/Script/AI_return_guard01.cpp"),
        Object(NonMatching, "AI/Script/AI_sword_guard01.cpp"),
        Object(NonMatching, "AI/Script/AI_arganan01.cpp"),
        Object(NonMatching, "AI/Script/AI_buffer_attackstable01.cpp"),
        Object(NonMatching, "AI/Script/AI_em_monster_attack01.cpp"),
        Object(NonMatching, "AI/Script/AI_em_scout.cpp"),
        Object(NonMatching, "AI/Script/AI_em_sword_attack01.cpp"),
        Object(NonMatching, "AI/Script/AI_em_sword_attack02.cpp"),
        Object(NonMatching, "AI/Script/AI_em_type003.cpp"),
        Object(NonMatching, "AI/Script/AI_em_type010.cpp"),
        Object(NonMatching, "AI/Script/AI_em_type102.cpp"),
        Object(NonMatching, "AI/Script/AI_em_type103.cpp"),
        Object(NonMatching, "AI/Script/AI_em_type104.cpp"),
        Object(NonMatching, "AI/Script/AI_em_type105.cpp"),
        Object(NonMatching, "AI/Script/AI_em_type106.cpp"),
        Object(NonMatching, "Arms.cpp"),
        Object(NonMatching, "MapPartsBase.cpp", extra_cflags=["-use_lmw_stmw on"]),
        Object(NonMatching, "MapPartsColliTree.cpp", extra_cflags=["-use_lmw_stmw on"]),
        Object(NonMatching, "MapPartsEfp.cpp", extra_cflags=["-use_lmw_stmw on"]),
        Object(NonMatching, "AreaEffConfig.cpp"),
        Object(NonMatching, "AIManager.cpp"),
        Object(NonMatching, "EquipItemData.cpp"),
        Object(NonMatching, "HomeButtonMenu.cpp"),
        Object(NonMatching, "atn/EffectManager.cpp"),
        Object(NonMatching, "atn/Sound3dEngine.cpp"),
        Object(NonMatching, "atn/TaskBase.cpp"),
        Object(NonMatching, "atn/TaskQuery.cpp"),
        Object(NonMatching, "atn/TaskSetPause.cpp"),
        Object(NonMatching, "MiniMapTask.cpp"),
        Object(NonMatching, "Event/Action.cpp"),
        Object(NonMatching, "Event/ActionActorEyes.cpp"),
        Object(NonMatching, "Event/ActionActorHeading.cpp"),
        Object(NonMatching, "Event/ActionActorMaterial.cpp"),
        Object(NonMatching, "Event/ActionActorWind.cpp"),
        Object(NonMatching, "Event/ActionActorPose.cpp"),
        Object(NonMatching, "Event/ActionActorFacial.cpp"),
        Object(NonMatching, "Event/ActionActorMotion.cpp"),
        Object(NonMatching, "Event/ActionCameraMotion.cpp"),
        Object(NonMatching, "Event/ActionCameraFocus.cpp"),
        Object(NonMatching, "Event/ActionCameraShake.cpp"),
        Object(NonMatching, "Event/ActionDialogText.cpp"),
        Object(NonMatching, "Event/ActionDialogSpeaker.cpp"),
        Object(NonMatching, "Event/ActionMapReflect.cpp"),
        Object(NonMatching, "Event/ActionLocatorHide.cpp"),
        Object(NonMatching, "Event/ActionColorGradation.cpp"),
        Object(NonMatching, "Event/ActionBrightness.cpp"),
        Object(NonMatching, "Event/ActionLightSurround.cpp"),
        Object(NonMatching, "Event/ActionSpotLight.cpp"),
        Object(NonMatching, "Event/ActionPointLight.cpp"),
        Object(NonMatching, "Event/ActionAmbientLight.cpp"),
        Object(NonMatching, "Event/ActionSunLight.cpp"),
        Object(NonMatching, "Event/ActionGodRay.cpp"),
        Object(NonMatching, "Event/ActionVoicePlay.cpp"),
        Object(NonMatching, "Event/ActionAudioEffect.cpp"),
        Object(NonMatching, "Event/ActionMusicPlay.cpp"),
        Object(NonMatching, "Event/ActionEnvSound.cpp"),
        Object(NonMatching, "Event/ActionMessageWindow.cpp"),
        Object(NonMatching, "Event/ActionNotify.cpp"),
        Object(NonMatching, "Event/ActionEffectPlay.cpp"),

        Object(NonMatching, "Event/ActionActorNode.cpp"),
        Object(NonMatching, "Event/ActionActorPosition.cpp"),
        Object(NonMatching, "Event/ActionActorBehavior.cpp"),
        Object(NonMatching, "Event/ActionActorSetting.cpp"),
        Object(NonMatching, "Event/ActionAnimationPlay.cpp"),
        Object(NonMatching, "Event/ActionCameraChange.cpp"),
        Object(NonMatching, "Event/ActionCameraEffect.cpp"),
        Object(NonMatching, "Event/ActionCameraInertia.cpp"),
        Object(NonMatching, "Event/ActionCameraMode.cpp"),
        Object(NonMatching, "Event/ActionCameraSetting.cpp"),
        Object(NonMatching, "Event/ActionCheck.cpp"),
        Object(NonMatching, "Event/ActionCloudMap.cpp"),
        Object(NonMatching, "Event/ActionColorMatrix.cpp"),
        Object(NonMatching, "Event/ActionCutAdjust.cpp"),
        Object(NonMatching, "Event/ActionGameSetting.cpp"),
        Object(NonMatching, "Event/ActionMessageChoice.cpp"),
        Object(NonMatching, "Event/ActionMessagePrint.cpp"),
        Object(NonMatching, "Event/ActionMoviePlay.cpp"),
        Object(NonMatching, "Event/ActionMultiAudio.cpp"),
        Object(NonMatching, "Event/ActionSoundPlay.cpp"),
        Object(NonMatching, "Event/Puppeteer.cpp"),
        Object(NonMatching, "Event/Actor.cpp"),
        Object(NonMatching, "Event/AnimationData.cpp", extra_cflags=['-str reuse,pool,readonly']),
        Object(NonMatching, "Event/BehaviorFollow.cpp"),
        Object(NonMatching, "Event/BehaviorGesture.cpp"),
        Object(NonMatching, "Event/BehaviorMoveTo.cpp"),
        Object(NonMatching, "Event/CameraData.cpp"),
        Object(NonMatching, "Event/EffectData.cpp", extra_cflags=['-str reuse,pool,readonly']),
        Object(NonMatching, "Event/ModelData.cpp"),
        Object(NonMatching, "Event/MotionData.cpp"),
        Object(NonMatching, "Event/MovieData.cpp", extra_cflags=['-str reuse,pool,readonly']),
        Object(NonMatching, "Event/PoseData.cpp"),
        Object(NonMatching, "Event/StringData.cpp"),
        Object(NonMatching, "Event/DummyData.cpp"),
        Object(NonMatching, "Event/Path.cpp"),
        Object(NonMatching, "GameLoadBackground.cpp", extra_cflags=["-use_lmw_stmw on"]),
        Object(NonMatching, "BootTask.cpp"),
        Object(NonMatching, "CharaManager.cpp"),
        Object(NonMatching, "atn/LoadCore.cpp"),
        Object(NonMatching, "GimmickManager.cpp"),
        Object(NonMatching, "MarketTask.cpp"),
        Object(NonMatching, "atn/D2A_Task.cpp"),
        Object(NonMatching, "BattleCharaTask.cpp"),
        Object(NonMatching, "BattleCharaTaskLeaf.cpp"),
        Object(NonMatching, "BattleCharaTaskLeafB.cpp"),
        Object(NonMatching, "BattleResult.cpp"),
        Object(NonMatching, "BattleCharaTaskMisc.cpp"),
        Object(NonMatching, "atn/D2A_TaskInstanceBase_32__8_.cpp"),
        Object(NonMatching, "atn/D2A_TaskInstanceBase_64__8_.cpp"),
        Object(NonMatching, "atn/D2A_TaskInstanceBase_8__2_.cpp"),
        Object(NonMatching, "GameSaveLoadBackgroundCommon.cpp"),
        Object(NonMatching, "GameSaveLoadCommon.cpp"),
        Object(NonMatching, "MP/CryptMP.cpp"),
        Object(NonMatching, "MP/Text.cpp"),
        Object(NonMatching, "MP/D2AMpMenu/RANKING_DATA_LIST_IMPL_FRIEND.cpp"),
        Object(NonMatching, "MP/D2AMpMenu/RANKING_DATA_LIST_IMPL_NEAR.cpp"),
        Object(NonMatching, "MP/D2AMpMenu/RANKING_DATA_LIST_IMPL_TOP.cpp"),
        Object(NonMatching, "MP/func_enter_setting.cpp"),
        Object(NonMatching, "MP/func_request_time.cpp"),
        Object(NonMatching, "MP/func_responce_game_start.cpp"),
        Object(NonMatching, "MP/func_request_game_start.cpp"),
        Object(NonMatching, "MP/func_start_result.cpp"),
        Object(NonMatching, "MP/func_sync_complete.cpp"),
        Object(NonMatching, "MP/func_sync_dummy.cpp"),
        Object(NonMatching, "MP/func_syncallmessage_lobby_host.cpp"),
        Object(NonMatching, "MP/func_syncallmessage_host.cpp"),
        Object(NonMatching, "MP/func_player_result_item_id.cpp"),
        Object(NonMatching, "MP/func_player_score.cpp"),
        Object(NonMatching, "MP/func_enemy_reinforce.cpp"),
        Object(NonMatching, "MP/func_chat.cpp"),
        Object(NonMatching, "MP/func_player_warp.cpp"),
        Object(NonMatching, "MP/func_rule_match_type.cpp"),
        Object(NonMatching, "MP/func_player_life.cpp"),
        Object(NonMatching, "MP/func_player_beatable.cpp"),
        Object(NonMatching, "MP/func_notify_character.cpp"),
        Object(NonMatching, "MP/func_request_character.cpp"),
        Object(NonMatching, "MP/func_query_team_request.cpp"),
        Object(NonMatching, "MP/func_ack.cpp"),
        Object(NonMatching, "MP/func_bot_on_team.cpp"),
        Object(NonMatching, "MP/func_rule_player_number.cpp"),
        Object(NonMatching, "MP/func_game_open.cpp"),
        Object(NonMatching, "MP/func_game_close.cpp"),
        Object(NonMatching, "MP/func_client_timeout.cpp"),
        Object(NonMatching, "MP/func_game_end.cpp"),
        Object(NonMatching, "MP/func_game_start.cpp"),
        Object(NonMatching, "MP/func_client_update.cpp"),
        Object(NonMatching, "MP/func_resolve_team_balance.cpp"),
        Object(NonMatching, "MP/func_player_weapon_temp.cpp"),
        Object(NonMatching, "MP/func_damaged_enemy_sp.cpp"),
        Object(NonMatching, "MP/func_enemy_update_loc_mot1.cpp"),
        Object(NonMatching, "MP/func_enemy_update_loc.cpp"),
        Object(NonMatching, "MP/func_enemy_sync.cpp"),
        Object(NonMatching, "MP/func_enemy_status_sp.cpp"),
        Object(NonMatching, "MP/func_enemy_status.cpp"),
        Object(NonMatching, "MP/func_player_play_end.cpp"),
        Object(NonMatching, "MP/func_player_load_end.cpp"),
        Object(NonMatching, "MP/func_player_info_status.cpp"),
        Object(NonMatching, "MP/func_player_info_weapon.cpp"),
        Object(NonMatching, "MP/func_player_info_protector.cpp"),
        Object(NonMatching, "MP/func_player_info_for_host.cpp"),
        Object(NonMatching, "MP/func_player_info.cpp"),
        Object(NonMatching, "MP/func_player_team.cpp"),
        Object(NonMatching, "MP/func_player_notready.cpp"),
        Object(NonMatching, "MP/func_player_ready.cpp"),
        Object(NonMatching, "MP/func_rule_gamestart.cpp"),
        Object(NonMatching, "MP/func_rule_score_limit.cpp"),
        Object(NonMatching, "MP/func_rule_time_limit.cpp"),
        Object(NonMatching, "MP/func_rule_stage.cpp"),
        Object(NonMatching, "MP/func_apply_item.cpp"),
        Object(NonMatching, "MP/func_apply_skill.cpp"),
        Object(NonMatching, "MP/func_play_message.cpp"),
        Object(NonMatching, "MP/func_explode_fx_reliable.cpp"),
        Object(NonMatching, "MP/func_explode_fx.cpp"),
        Object(NonMatching, "MP/func_hit_force.cpp"),
        Object(NonMatching, "MP/func_gimmick_trigger.cpp"),
        Object(NonMatching, "MP/func_homing_bullet_register.cpp"),
        Object(NonMatching, "MP/func_bullet_register.cpp"),
        Object(NonMatching, "MP/func_player_update_loc_mot1.cpp"),
        Object(NonMatching, "MP/func_player_sync.cpp"),
        Object(NonMatching, "MP/func_player_status.cpp"),
        Object(NonMatching, "MP/func_player_update_loc.cpp"),
        Object(NonMatching, "atn/AABBTree.cpp"),
        Object(NonMatching, "atn/CompositeIntensityTintMulti.cpp"),
        Object(NonMatching, "atn/D2A_Common.cpp"),
        Object(NonMatching, "atn/D2A_Data.cpp"),
        Object(NonMatching, "atn/D2A_Texture.cpp"),
        Object(NonMatching, "atn/D2A_Frame.cpp", extra_cflags=["-use_lmw_stmw on"]),
        Object(NonMatching, "atn/D2A_Line.cpp"),
        Object(NonMatching, "atn/D2A_Message.cpp"),
        Object(NonMatching, "atn/D2A_Reference.cpp"),
        Object(NonMatching, "atn/D2A_Window.cpp"),
        Object(NonMatching, "atn/GameMessageWindow.cpp"),
        Object(NonMatching, "atn/DLAllocator.cpp"),
        Object(NonMatching, "atn/LH_Efp.cpp"),
        Object(NonMatching, "atn/LH_EfpDtor.cpp"),
        Object(NonMatching, "atn/LH_ColliObject.cpp"),
        Object(NonMatching, "atn/LH_ColliObjectDtor.cpp"),
        Object(NonMatching, "atn/LH_ColliTree.cpp"),
        Object(NonMatching, "atn/LH_ColliTreeDtor.cpp"),
        Object(NonMatching, "atn/LH_Model.cpp"),
        Object(NonMatching, "atn/LH_ModelDtor.cpp"),
        Object(NonMatching, "atn/LH_Material.cpp"),
        Object(NonMatching, "atn/LH_MaterialDtor.cpp"),
        Object(NonMatching, "atn/LH_Motion.cpp"),
        Object(NonMatching, "atn/LH_MotionDtor.cpp"),
        Object(NonMatching, "atn/LH_Scene.cpp"),
        Object(NonMatching, "atn/LH_SceneDtor.cpp"),
        Object(NonMatching, "atn/LH_Texture.cpp"),
        Object(NonMatching, "atn/LH_TextureDtor.cpp"),
        Object(NonMatching, "atn/LH_Xsca.cpp"),
        Object(NonMatching, "atn/LH_XscaDtor.cpp"),
        Object(NonMatching, "atn/LH_MotionCommandData.cpp"),
        Object(NonMatching, "atn/LH_MotionCommandDataDtor.cpp"),
        Object(NonMatching, "atn/LH_MotionSet.cpp"),
        Object(NonMatching, "atn/LH_MotionSetDtor.cpp"),
        Object(NonMatching, "atn/LH_Effect.cpp"),
        Object(NonMatching, "atn/LH_EffectDtor.cpp"),
        Object(NonMatching, "atn/LoadColliTree.cpp"),
        Object(NonMatching, "atn/LoadColliObject.cpp"),
        Object(NonMatching, "atn/LoadEfp.cpp"),
        Object(NonMatching, "atn/LoadXsca.cpp"),
        Object(NonMatching, "atn/LoadTexture.cpp"),
        Object(NonMatching, "atn/LoadMotion.cpp"),
        Object(NonMatching, "atn/LoadScene.cpp"),
        Object(NonMatching, "atn/LoadMotionSet.cpp"),
        Object(NonMatching, "atn/LoadMotionCommandData.cpp"),
        Object(NonMatching, "atn/LoadEffect.cpp", extra_cflags=["-use_lmw_stmw on"]),
        Object(NonMatching, "atn/LoadMaterial.cpp"),
        Object(NonMatching, "atn/LoadModel.cpp"),
        Object(NonMatching, "atn/LH_Binary.cpp"),
        Object(NonMatching, "atn/LH_BinaryDtor.cpp"),
        Object(NonMatching, "atn/MindowsCommon.cpp", extra_cflags=["-use_lmw_stmw on"]),
        Object(NonMatching, "atn/ModelInstance.cpp"),
        Object(NonMatching, "atn/DrawHelper/ComDraw.cpp"),
        Object(NonMatching, "atn/D3Anime.cpp"),
        Object(NonMatching, "atn/D3AnimeInstance.cpp"),
        Object(NonMatching, "atn/FadeCapture.cpp"),
        Object(NonMatching, "atn/FadeColor.cpp", mw_version="GC/3.0a5.2"),
        Object(NonMatching, "atn/TextAnimation.cpp"),
        Object(NonMatching, "atn/OperatorNode.cpp"),
        Object(NonMatching, "atn/PostFxDestroy.cpp"),
        Object(NonMatching, "atn/ParseTree.cpp"),
        Object(NonMatching, "atn/Polynomial2Curve.cpp"),
        Object(NonMatching, "atn/ColliBase.cpp"),
        Object(NonMatching, "atn/ColliBaseDtor.cpp"),
        Object(NonMatching, "atn/ColliCapsuleDtor.cpp"),
        Object(NonMatching, "atn/ColliBoxDtor.cpp"),
        Object(NonMatching, "atn/ColliObjectDtor.cpp"),
        Object(NonMatching, "atn/ColliTreeDtor.cpp"),
        Object(NonMatching, "atn/ColliSphere.cpp"),
        Object(NonMatching, "atn/ColliSphereDtor.cpp"),
        Object(NonMatching, "atn/LinearAllocator.cpp"),
        Object(NonMatching, "atn/LinearAllocatorDtor.cpp"),
        Object(NonMatching, "atn/PostFxManager.cpp"),
        Object(NonMatching, "atn/PostFxManagerDtor.cpp"),
        Object(NonMatching, "atn/Layer.cpp"),
        Object(NonMatching, "atn/SinusCurve.cpp"),
        Object(NonMatching, "atn/CosinusCurve.cpp"),
        Object(NonMatching, "atn/ConstantCurve.cpp"),
        Object(NonMatching, "atn/Polynomial1Curve.cpp"),
        Object(NonMatching, "atn/Curve.cpp"),
        Object(NonMatching, "atn/TextureCompositeCommand.cpp"),
        Object(NonMatching, "atn/Rain.cpp"),
        Object(NonMatching, "atn/LensFlare.cpp"),
        Object(NonMatching, "atn/TextureComposite.cpp"),
        Object(NonMatching, "atn/SequenceControl.cpp"),
        Object(NonMatching, "atn/SequenceHolder/SequenceUnit.cpp"),
        Object(NonMatching, "atn/SequenceHolder/SequenceUnitParam1_const_GameLoad_bd6428fb.cpp"),
        Object(NonMatching, "atn/SoftKeyboardBase_wchar_t__0_.cpp"),
        Object(NonMatching, "atn/TextureCacheManager4x128.cpp"),
        Object(NonMatching, "atn/TextureCacheManager8x32.cpp"),
        Object(NonMatching, "atn/ValueNode.cpp"),
        Object(NonMatching, "atn/VariableNode.cpp"),
        Object(NonMatching, "atn/net/PPDATAR.cpp"),
        Object(NonMatching, "atn/net/PPDATAU.cpp"),
        Object(NonMatching, "db/GrowthParseGlobal.cpp"),
        Object(NonMatching, "chr/ControlAppearCoffin.cpp"),
        Object(NonMatching, "chr/ControlAppear.cpp"),
        Object(NonMatching, "chr/ControlAppearSkelton.cpp"),
        Object(NonMatching, "chr/ControlAttackSetup.cpp"),
        Object(NonMatching, "chr/ControlAttackDtors.cpp"),
        Object(NonMatching, "chr/ControlStickByQuark.cpp"),
        Object(NonMatching, "chr/ControlThrustForQuarkStand.cpp"),
        Object(NonMatching, "chr/ControlThrustForGhoul.cpp"),
        Object(NonMatching, "chr/ControlCdnRestoreDtors.cpp"),
        Object(NonMatching, "chr/ControlCliffhangDtors.cpp"),
        Object(NonMatching, "chr/ControlCannonDtors.cpp"),
        Object(NonMatching, "chr/ControlChaseReleased.cpp"),
        Object(NonMatching, "chr/ControlInteractionBase.cpp"),
        Object(NonMatching, "chr/ControlDuckUnderB.cpp"),
        Object(NonMatching, "chr/ControlDuckJoist.cpp"),
        Object(NonMatching, "chr/ControlConstrict.cpp"),
        Object(NonMatching, "chr/ControlBumpHead.cpp"),
        Object(NonMatching, "chr/ControlStepOn.cpp"),
        Object(NonMatching, "chr/ControlThroughRope.cpp"),
        Object(NonMatching, "chr/ControlClimbDeck.cpp"),
        Object(NonMatching, "chr/ControlLookAround.cpp"),
        Object(NonMatching, "chr/ControlRide.cpp"),
        Object(NonMatching, "chr/ControlBreakOpen.cpp"),
        Object(NonMatching, "chr/ControlRelease.cpp"),
        Object(NonMatching, "chr/ControlShoot.cpp"),
        Object(NonMatching, "chr/ControlDropDownQuadruped.cpp"),
        Object(NonMatching, "chr/ControlWarp.cpp"),
        Object(NonMatching, "gmk/ItemSlotAnime.cpp"),
        Object(NonMatching, "gmk/ItemSlotTextCache.cpp"),
        Object(NonMatching, "gmk/ItemSlotAnimeBuffer.cpp", extra_cflags=['-use_lmw_stmw on']),
        Object(NonMatching, "gmk/ShakeCamera.cpp", extra_cflags=['-use_lmw_stmw on', '-str reuse,pool,readonly']),
        Object(NonMatching, "gmk/PlayEffect.cpp", extra_cflags=['-use_lmw_stmw on', '-str reuse,pool,readonly']),
        Object(NonMatching, "gmk/RainDrops.cpp", extra_cflags=['-use_lmw_stmw on', '-str reuse,pool,readonly']),
        Object(NonMatching, "gmk/DoorSeal.cpp", extra_cflags=['-use_lmw_stmw on', '-str reuse,pool,readonly']),
        Object(NonMatching, "gmk/RotaryRoom.cpp", extra_cflags=['-use_lmw_stmw on', '-str reuse,pool,readonly']),
        Object(NonMatching, "gmk/SparkCube.cpp", extra_cflags=['-use_lmw_stmw on', '-str reuse,pool,readonly']),
        Object(NonMatching, "gmk/InteractionSpot.cpp", extra_cflags=['-use_lmw_stmw on', '-str reuse,pool,readonly']),
        Object(NonMatching, "gmk/MapLift.cpp", extra_cflags=['-use_lmw_stmw on', '-str reuse,pool,readonly']),
        Object(NonMatching, "gmk/TodomeCountUp.cpp", extra_cflags=['-use_lmw_stmw on', '-str reuse,pool,readonly']),
        Object(NonMatching, "gmk/RandomMerchant.cpp", extra_cflags=['-use_lmw_stmw on', '-str reuse,pool,readonly']),
        Object(NonMatching, "gmk/GmkChara.cpp", extra_cflags=['-use_lmw_stmw on', '-str reuse,pool,readonly']),
        Object(NonMatching, "gmk/CharaObj.cpp", extra_cflags=['-use_lmw_stmw on', '-str reuse,pool,readonly']),
        Object(NonMatching, "chr/family/ControlCdnFamily.cpp"),
        Object(NonMatching, "chr/family/ControlAbsorbedThreadFamily.cpp"),
        Object(NonMatching, "chr/family/ControlDamageFamily.cpp"),
        Object(NonMatching, "chr/family/ControlDragFamily.cpp"),
        Object(NonMatching, "chr/family/ControlGmkFamily.cpp"),
        Object(NonMatching, "Em203GreaterDaemon.cpp"),
        Object(NonMatching, "Em203GreaterDaemonRed.cpp"),
        Object(NonMatching, "Em204BigMulue.cpp"),
        Object(NonMatching, "Em204Mulue.cpp"),
        Object(NonMatching, "Em204MulueMp.cpp"),
        Object(NonMatching, "Em303KrakenFootMp.cpp"),
        Object(NonMatching, "Em305Vampire.cpp"),
        Object(NonMatching, "Em305VampireMp.cpp"),
        Object(NonMatching, "Em308InvertCrab.cpp"),
        Object(NonMatching, "Em308InvertCrabGetters.cpp"),
        Object(NonMatching, "Em308ParmCrab.cpp"),
        Object(NonMatching, "Em309GhoulSimple.cpp"),
        Object(NonMatching, "Em403WarLion.cpp"),
        Object(NonMatching, "EnemyFieldMagician.cpp"),
        Object(NonMatching, "EnemyQuarkStand.cpp"),
        Object(NonMatching, "GameBgm.cpp"),
        Object(NonMatching, "EnvSeBase.cpp"),
        Object(NonMatching, "EnvSePoint.cpp"),
        Object(NonMatching, "EnvSeLine.cpp"),
        Object(NonMatching, "EnvSeSphere.cpp"),
        Object(NonMatching, "EnvSeBox.cpp"),
        Object(NonMatching, "EnvSeGlobal.cpp"),
        Object(NonMatching, "EnvSeGlobalVfunc6.cpp"),
        Object(NonMatching, "EnvSeManager.cpp"),
        Object(NonMatching, "EnemyQuarkSecondVfunc17.cpp"),
        Object(NonMatching, "Em203GreaterDaemonRedVfunc24.cpp"),
        Object(NonMatching, "Em203GreaterDaemonDraw.cpp"),
        Object(NonMatching, "Em203GreaterDaemonFloat.cpp"),
        Object(NonMatching, "Em203GreaterDaemonRedMp.cpp"),
        Object(NonMatching, "Em203GreaterDaemonRedMpVfunc64.cpp"),
        Object(NonMatching, "Em204BigMulueDraw.cpp"),
        Object(NonMatching, "Em204BigMulueFloat.cpp"),
        Object(NonMatching, "Em204MulueQuery.cpp"),
        Object(NonMatching, "Em303KrakenFoot.cpp"),
        Object(NonMatching, "Em303KrakenFootMpDraw.cpp"),
        Object(NonMatching, "Em305VampireMpVfunc61.cpp"),
        Object(NonMatching, "Em306GurgBeastDraw.cpp"),
        Object(NonMatching, "Em308InvertCrabDraw.cpp"),
        Object(NonMatching, "Em309GhoulSimpleDraw.cpp"),
        Object(NonMatching, "Em316LastLaser.cpp"),
        Object(NonMatching, "EnemyJill.cpp"),
        Object(NonMatching, "EnemyJillVfunc15.cpp"),
        Object(NonMatching, "EnemyLizerdBlade.cpp"),
        Object(NonMatching, "EnemyLizerdBladeDraw.cpp"),
        Object(NonMatching, "EnemyQuarkSecond.cpp"),
        Object(NonMatching, "EnemySeaLizerd.cpp"),
    ],
})
config.libs.append({
    "lib": "nw4r",
    "mw_version": "Wii/1.3",
    "cflags": cflags_base,
    "progress_category": "sdk",
    "objects": [
        Object(NonMatching, "nw4r/snd/SoundArchivePlayer.cpp", mw_version="Wii/1.3", cflags=[*cflags_nw4r_vendored, "-func_align 4", "-use_lmw_stmw on", "-sdata2 4", "-str reuse,pool,readonly"]),
        Object(NonMatching, "snd/DvdSoundArchive.cpp", extra_cflags=['-i libs/nw4r/include']),
        Object(NonMatching, "snd/SoundArchive.cpp", extra_cflags=['-i libs/nw4r/include']),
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
    "mw_version": "Wii/1.5",
    "cflags": cflags_base,
    "progress_category": "sdk",
    "objects": [
        Object(NonMatching, "dwc_lanmatch.c"),
    ],
})
config.libs.append({
    "lib": "revoex",
    "mw_version": "GC/3.0a5.2",
    "cflags": cflags_base,
    "progress_category": "sdk",
    "objects": [
        Object(NonMatching, "ncdsystem.c"),
    ],
})
config.libs.append({
    "lib": "revoex_vendored",
    "src_dir": "libs/RVL_SDK/src",
    "mw_version": "GC/3.0a5.2",
    "cflags": [*cflags_rvl_sdk, "-lang=c99"],
    "progress_category": "sdk",
    "objects": [
        Object(NonMatching, "revolution/NWC24/NWC24Manage.c"),
        Object(NonMatching, "revolution/NWC24/NWC24Schedule.c"),
        Object(NonMatching, "revolution/NWC24/NWC24Ipc.c"),
    ],
})
config.libs.append({
    "lib": "revoex_time",
    "src_dir": "libs/RVL_SDK/src",
    "mw_version": "GC/3.0a5.2",
    "cflags": [*cflags_rvl_sdk, "-lang=c99", "-ipa file"],
    "progress_category": "sdk",
    "objects": [
        Object(NonMatching, "revolution/NWC24/NWC24Time.c"),
    ],
})
config.libs.append({
    "lib": "ndev_vendored",
    "src_dir": "libs/RVL_SDK/src",
    "mw_version": "GC/3.0a5.2",
    "cflags": [*cflags_rvl_sdk, "-lang=c99", "-fp_contract off", "-ipa file"],
    "progress_category": "sdk",
    "objects": [
        Object(NonMatching, "revolution/NdevExi2AD/DebuggerDriver.c"),
        Object(NonMatching, "revolution/NdevExi2AD/exi2.c"),
    ],
})
config.libs.append({
    "lib": "msl",
    "mw_version": "GC/3.0a5.2",
    "cflags": cflags_runtime,
    "progress_category": "sdk",
    "objects": [
        Object(NonMatching, "std/bad_alloc.cpp"),
        Object(NonMatching, "std/bad_exception.cpp"),
        Object(NonMatching, "std/ctype_char_.cpp"),
        Object(NonMatching, "std/ios_base/failure.cpp", extra_cflags=["-Cpp_exceptions","on"]),
        Object(NonMatching, "std/logic_error.cpp", extra_cflags=["-Cpp_exceptions","on"]),
        Object(NonMatching, "std/num_put_char__std/ostreambuf_iterator_char__std/_0e2c2231.cpp"),
        Object(NonMatching, "std/numpunct_char_.cpp"),
        Object(NonMatching, "std/runtime_error.cpp"),
        Object(NonMatching, "std/tr1/detail/shared_ptr_deleter_char__std/detail/d_a25d18d5.cpp"),
    ],
})
config.libs.append({
    "lib": "rvl_sdk_vendored",
    "src_dir": "libs/RVL_SDK/src",
    "mw_version": "Wii/1.1",
    "cflags": cflags_rvl_sdk_decomp,
    "progress_category": "sdk",
    "objects": [
        Object(NonMatching, "revolution/esp/esp.c"),
        Object(NonMatching, "revolution/exi/EXIUart.c"),
        Object(NonMatching, "revolution/os/OSAlloc.c"),
        Object(NonMatching, "revolution/os/OSAudioSystem.c"),
        Object(NonMatching, "revolution/os/OSCache.c"),
        Object(NonMatching, "revolution/os/OSContext.c"),
        Object(NonMatching, "revolution/os/OSFatal.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/os/OSFont.c"),
        Object(NonMatching, "revolution/os/OSMessage.c"),
        Object(NonMatching, "revolution/os/OSMemory.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/os/OSMutex.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/os/OSRtc.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/os/OSSync.c"),
        Object(NonMatching, "revolution/os/OSThread.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/os/OSTime.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/os/OSPlayRecord.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/os/OSStateFlags.c"),
        Object(NonMatching, "revolution/os/OSNandbootInfo.c"),
        Object(NonMatching, "revolution/os/__ppc_eabi_init.c", extra_cflags=cflags_rvl_sdk_decomp_o1),
        Object(NonMatching, "revolution/mtx/mtx.c"),
        Object(NonMatching, "revolution/mtx/mtx44.c"),
        Object(NonMatching, "revolution/mtx/vec.c"),
        Object(NonMatching, "revolution/dvd/dvdqueue.c"),
        Object(NonMatching, "revolution/dvd/dvderror.c"),
        Object(NonMatching, "revolution/dvd/dvd_broadway.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/vi/vi.c", mw_version="Wii/1.1", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/vi/i2c.c", mw_version="Wii/1.1", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/vi/vi3in1.c", mw_version="Wii/1.1", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/ax/AXAlloc.c"),
        Object(NonMatching, "revolution/ax/AXAux.c"),
        Object(NonMatching, "revolution/ax/AXCL.c"),
        Object(NonMatching, "revolution/base/PPCArch.c"),
        Object(NonMatching, "revolution/mtx/quat.c"),
        Object(NonMatching, "revolution/ax/AXSPB.c", extra_cflags=cflags_rvl_sdk_decomp_noauto),
        Object(NonMatching, "revolution/ax/AXVPB.c"),
        Object(NonMatching, "revolution/axfx/AXFXReverbHiExp.c", extra_cflags=["-fp_contract off"]),
        Object(NonMatching, "revolution/axfx/AXFXDelayExp.c", extra_cflags=["-fp_contract off"]),
        Object(NonMatching, "revolution/axfx/AXFXDelayExpDpl2.c", extra_cflags=["-fp_contract off"]),
        Object(NonMatching, "revolution/axfx/AXFXReverbStdExp.c", extra_cflags=["-fp_contract off"]),
        Object(NonMatching, "revolution/axfx/AXFXReverbStdExpDpl2.c", extra_cflags=["-fp_contract off"]),
        Object(NonMatching, "revolution/dsp/dsp.c"),
        Object(NonMatching, "revolution/dsp/dsp_task.c"),
        Object(NonMatching, "revolution/gx/GXInit.c"),
        Object(NonMatching, "revolution/gx/GXAttr.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/gx/GXGeometry.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/gx/GXFrameBuf.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/gx/GXTev.c"),
        Object(NonMatching, "revolution/gx/GXPixel.c"),
        Object(NonMatching, "revolution/gx/GXDisplayList.c"),
        Object(NonMatching, "revolution/gx/GXTransform.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/mem/mem_expHeap.c"),
        Object(NonMatching, "revolution/mem/mem_frameHeap.c"),
        Object(NonMatching, "revolution/euart/euart.c"),
        Object(NonMatching, "revolution/ipc/ipcMain.c"),
        Object(NonMatching, "revolution/ipc/memory.c"),
        Object(NonMatching, "revolution/nand/NANDCheck.c"),
        Object(NonMatching, "revolution/bte/gki/gki_buffer.c"),
        Object(NonMatching, "revolution/bte/gki/gki_time.c"),
        Object(NonMatching, "revolution/bte/hci/hcisu_h2.c"),
        Object(NonMatching, "revolution/bte/main/bte_hcisu.c"),
        Object(NonMatching, "revolution/bte/main/bte_main.c"),
        Object(NonMatching, "revolution/bte/main/btu_task1.c"),
        Object(NonMatching, "revolution/bte/bta/sys/bd.c"),
        Object(NonMatching, "revolution/bte/bta/sys/bta_sys_conn.c"),
        Object(NonMatching, "revolution/bte/bta/sys/bta_sys_main.c"),
        Object(NonMatching, "revolution/bte/bta/sys/ptim.c"),
        Object(NonMatching, "revolution/bte/bta/dm/bta_dm_main.c"),
        Object(NonMatching, "revolution/bte/stack/btm/btm_dev.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/btm/btm_devctl.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/btm/btm_discovery.c"),
        Object(NonMatching, "revolution/bte/stack/gap/gap_utils.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/l2cap/l2c_api.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/rfcomm/port_utils.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/rfcomm/rfc_l2cap_if.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/rfcomm/rfc_port_if.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/sdp/sdp_db.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/sdp/sdp_main.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/tpl/TPL.c"),
        Object(NonMatching, "revolution/si/SIBios.c"),
        Object(NonMatching, "revolution/axfx/AXFXChorusExp.c", extra_cflags=["-fp_contract off"]),
        Object(NonMatching, "revolution/axfx/AXFXChorusExpDpl2.c", extra_cflags=["-fp_contract off"]),
        Object(NonMatching, "revolution/axfx/AXFXReverbHi.c", extra_cflags=["-fp_contract off"]),
        Object(NonMatching, "revolution/axfx/AXFXSrcCoef.c", extra_cflags=["-fp_contract off"]),
        Object(NonMatching, "revolution/axfx/AXFXHooks.c", extra_cflags=["-fp_contract off"]),
        Object(NonMatching, "revolution/axfx/AXFXLfoTable.c", extra_cflags=["-fp_contract off"]),
        Object(NonMatching, "revolution/si/SISamplingRate.c"),
        Object(NonMatching, "revolution/pad/Pad.c"),
        Object(NonMatching, "revolution/os/OS.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/os/OSAlarm.c"),
        Object(NonMatching, "revolution/os/OSError.c"),
        Object(NonMatching, "revolution/os/OSExec.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/os/OSInterrupt.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/os/OSPlayTime.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/os/OSCrc.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/os/OSLink.c"),
        Object(NonMatching, "revolution/os/OSIpc.c"),
        Object(NonMatching, "revolution/os/OSLaunch.c"),
        Object(NonMatching, "revolution/os/OSReset.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/os/OSStateTM.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/os/OSReboot.c"),
        Object(NonMatching, "revolution/os/OSUtf.c", mw_version="GC/3.0a5.2", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/os/OSNet.c"),
        Object(NonMatching, "revolution/dvd/dvdfs.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/dvd/dvd.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/dvd/dvdidutils.c"),
        Object(NonMatching, "revolution/dvd/dvdFatal.c"),
        Object(NonMatching, "revolution/dvd/dvdDeviceError.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/ai/ai.c"),
        Object(NonMatching, "revolution/ax/AXOut.c"),
        Object(NonMatching, "revolution/gx/GXFifo.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/gx/GXMisc.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/gx/GXLight.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/gx/GXTexture.c", extra_cflags=cflags_rvl_sdk_decomp),
        Object(NonMatching, "revolution/gx/GXBump.c", mw_version="Wii/1.0", extra_cflags=cflags_rvl_sdk_decomp_noauto),
        Object(NonMatching, "revolution/gx/GXPerf.c"),
        Object(NonMatching, "revolution/mem/mem_allocator.c"),
        Object(NonMatching, "revolution/fs/fs.c"),
        Object(NonMatching, "revolution/ipc/ipcclt.c"),
        Object(NonMatching, "revolution/nand/nand.c"),
        Object(NonMatching, "revolution/nand/NANDCore.c"),
        Object(NonMatching, "revolution/sc/scapi.c"),
        Object(NonMatching, "revolution/arc/arc.c"),
        Object(NonMatching, "revolution/bte/hci/uusb_ppc.c"),
        Object(NonMatching, "revolution/bte/bta/dm/bta_dm_act.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/bta/dm/bta_dm_api.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/bta/dm/bta_dm_pm.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa off", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/btm/btm_sco.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/btm/btm_sec.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/btu/btu_hcif.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/hid/hidh_api.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/l2cap/l2c_link.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/rfcomm/port_rfc.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/rfcomm/rfc_utils.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/sdp/sdp_api.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/sdp/sdp_utils.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/wpad/WPAD.c", extra_cflags=["-ipa file", "-fp_contract off"]),
        Object(NonMatching, "revolution/wpad/WPADHIDParser.c", extra_cflags=["-ipa file", "-fp_contract off"]),
        Object(NonMatching, "revolution/kpad/KPAD.c", extra_cflags=["-ipa file", "-fp_contract off"]),
        Object(NonMatching, "revolution/wud/WUD.c", extra_cflags=["-ipa file", "-fp_contract off"]),
        Object(NonMatching, "revolution/bte/gki/gki_ppc.c", extra_cflags=["-ipa file", "-fp_contract off"]),
        Object(NonMatching, "revolution/bte/main/bte_logmsg.c"),
        Object(NonMatching, "revolution/bte/bta/hh/bta_hh_act.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/bta/hh/bta_hh_api.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/bta/hh/bta_hh_main.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/bta/hh/bta_hh_utils.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/btm/btm_acl.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/btm/btm_inq.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa off", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/btm/btm_main.c"),
        Object(NonMatching, "revolution/bte/stack/btm/btm_pm.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/btu/btu_init.c"),
        Object(NonMatching, "revolution/bte/stack/gap/gap_conn.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/hcic/hcicmds.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/hid/hidd_api.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/hid/hidd_conn.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/hid/hidd_mgmt.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/hid/hidd_pm.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/hid/hidh_conn.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/l2cap/l2c_csm.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/l2cap/l2c_utils.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/rfcomm/port_api.c"),
        Object(NonMatching, "revolution/bte/stack/rfcomm/rfc_port_fsm.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/sdp/sdp_discovery.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/bta/sys/utl.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/main/bte_init.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/gap/gap_api.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/l2cap/l2c_main.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/rfcomm/rfc_mx_fsm.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/rfcomm/rfc_ts_frames.c", mw_version="GC/3.0a3.4", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/sdp/sdp_server.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
        Object(NonMatching, "revolution/bte/stack/wbt/wbt_ext.c", mw_version="GC/3.0a5.2", extra_cflags=["-ipa file", "-fp_contract off", "-func_align 4"]),
    ],
})
config.libs.append({
    "lib": "hbm_vendored",
    "src_dir": "libs/RVL_SDK/src",
    "mw_version": "Wii/1.3",
    "cflags": cflags_hbm,
    "progress_category": "sdk",
    "objects": [
        Object(NonMatching, "revolution/hbm/mix.c"),
        Object(NonMatching, "revolution/hbm/syn.c"),
        Object(NonMatching, "revolution/hbm/synctrl.c"),
        Object(NonMatching, "revolution/hbm/synenv.c"),
        Object(NonMatching, "revolution/hbm/synmix.c"),
        Object(NonMatching, "revolution/hbm/synpitch.c"),
        Object(NonMatching, "revolution/hbm/synsample.c"),
        Object(NonMatching, "revolution/hbm/synvoice.c"),
        Object(NonMatching, "revolution/hbm/HBMFrameController.cpp"),
        Object(NonMatching, "revolution/hbm/HBMAnmController.cpp"),
        Object(NonMatching, "revolution/hbm/HBMGUIManager.cpp"),
        Object(NonMatching, "revolution/hbm/HBMController.cpp"),
        Object(NonMatching, "revolution/hbm/HBMRemoteSpk.cpp"),
        Object(NonMatching, "revolution/hbm/HBMAxSound.cpp"),
        Object(NonMatching, "revolution/hbm/HBMCommon.cpp"),
        Object(NonMatching, "revolution/hbm/HBMBase.cpp"),
        Object(NonMatching, "revolution/hbm/seq.c"),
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
        Object(NonMatching, "snd/snd_AxManager.cpp"),
        Object(NonMatching, "snd/snd_AxfxImpl.cpp"),
        Object(NonMatching, "snd/snd_BankFile.cpp"),
        Object(NonMatching, "snd/snd_BasicSound.cpp"),
        Object(NonMatching, "snd/snd_BiquadFilterPreset.cpp"),
        Object(NonMatching, "snd/snd_EnvGenerator.cpp"),
        Object(NonMatching, "snd/snd_FxChorusDpl2.cpp"),
        Object(NonMatching, "snd/snd_FxDelayDpl2.cpp"),
        Object(NonMatching, "snd/snd_FxReverbStdDpl2.cpp"),
        Object(NonMatching, "snd/snd_InstancePool.cpp"),
        Object(NonMatching, "snd/snd_Lfo.cpp"),
        Object(NonMatching, "snd/snd_PlayerHeap.cpp"),
        Object(NonMatching, "snd/snd_RemoteSpeakerManager.cpp"),
        Object(NonMatching, "snd/snd_SoundArchiveFile.cpp"),
        Object(NonMatching, "snd/snd_SoundHandle.cpp"),
        Object(NonMatching, "snd/snd_SoundHeap.cpp"),
        Object(NonMatching, "snd/snd_SoundSystem.cpp"),
        Object(NonMatching, "snd/snd_StrmChannel.cpp"),
        Object(NonMatching, "snd/snd_StrmFile.cpp"),
        Object(NonMatching, "snd/snd_TaskManager.cpp"),
        Object(NonMatching, "snd/snd_TaskThread.cpp"),
        Object(NonMatching, "snd/snd_Util.cpp"),
        Object(NonMatching, "snd/snd_WsdFile.cpp"),
        Object(NonMatching, "db/db_console.cpp"),
        Object(NonMatching, "db/db_assert.cpp"),
        Object(NonMatching, "snd/snd_AxVoice.cpp", mw_version="Wii/1.0"),
        Object(NonMatching, "snd/snd_AxVoiceManager.cpp"),
        Object(NonMatching, "snd/snd_BasicPlayer.cpp"),
        Object(NonMatching, "snd/snd_RemoteSpeaker.cpp"),
        Object(NonMatching, "snd/snd_SeqFile.cpp"),
        Object(NonMatching, "snd/snd_SeqTrack.cpp"),
        Object(NonMatching, "snd/snd_Voice.cpp", extra_cflags=['-fp_contract off']),
        Object(NonMatching, "snd/snd_WaveFile.cpp"),
        Object(NonMatching, "snd/snd_Channel.cpp"),
        Object(NonMatching, "snd/snd_DisposeCallbackManager.cpp"),
        Object(NonMatching, "snd/snd_FrameHeap.cpp"),
        Object(NonMatching, "snd/snd_MmlParser.cpp"),
        Object(NonMatching, "snd/snd_MmlSeqTrack.cpp"),
        Object(NonMatching, "snd/snd_MmlSeqTrackAllocator.cpp"),
        Object(NonMatching, "snd/snd_MidiSeqPlayer.cpp"),
        Object(NonMatching, "snd/snd_SeqPlayer.cpp"),
        Object(NonMatching, "snd/snd_SoundPlayer.cpp"),
        Object(NonMatching, "snd/snd_SoundStartable.cpp"),
        Object(NonMatching, "snd/snd_SoundThread.cpp"),
        Object(NonMatching, "snd/snd_StrmPlayer.cpp"),
        Object(NonMatching, "snd/snd_VoiceManager.cpp", mw_version="Wii/1.0"),
        Object(NonMatching, "snd/snd_ExternalSoundPlayer.cpp"),
        Object(NonMatching, "snd/snd_Sound3DManager.cpp"),
        Object(NonMatching, "snd/snd_debug.cpp"),
        Object(NonMatching, "ut/ut_CharWriter.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(NonMatching, "ut/ut_TextWriterBase.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(NonMatching, "ut/ut_list.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(NonMatching, "ut/ut_LinkList.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(NonMatching, "ut/ut_TagProcessorBase.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(NonMatching, "ut/ut_IOStream.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(NonMatching, "ut/ut_FileStream.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(NonMatching, "ut/ut_DvdFileStream.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(NonMatching, "ut/ut_DvdLockedFileStream.cpp", cflags=cflags_nw4r_ut_vendored),
        Object(NonMatching, "math/math_triangular.cpp"),
        Object(NonMatching, "math/math_types.cpp"),
    ],
})
config.libs.append({
    "lib": "nw4hbm_vendored",
    "src_dir": "libs",
    "mw_version": "Wii/1.1",
    "cflags": cflags_nw4hbm_vendored,
    "progress_category": "sdk",
    "objects": [
        Object(NonMatching, "nw4hbm/lyt/lyt_common.cpp"),
        Object(NonMatching, "nw4hbm/ut/ut_CharWriter.cpp"),
        Object(NonMatching, "nw4hbm/ut/ut_ResFontBase.cpp"),
        Object(NonMatching, "nw4hbm/ut/ut_TextWriterBase.cpp"),
        Object(NonMatching, "nw4hbm/lyt/lyt_animation.cpp"),
        Object(NonMatching, "nw4hbm/lyt/lyt_layout.cpp"),
        Object(NonMatching, "nw4hbm/lyt/lyt_material.cpp"),
        Object(NonMatching, "nw4hbm/lyt/lyt_pane.cpp"),
        Object(NonMatching, "nw4hbm/lyt/lyt_picture.cpp"),
        Object(NonMatching, "nw4hbm/lyt/lyt_textBox.cpp"),
        Object(NonMatching, "nw4hbm/lyt/lyt_window.cpp"),
        Object(NonMatching, "nw4hbm/lyt/lyt_arcResourceAccessor.cpp", mw_version="Wii/1.0a"),
        Object(NonMatching, "nw4hbm/lyt/lyt_bounding.cpp"),
        Object(NonMatching, "nw4hbm/lyt/lyt_drawInfo.cpp"),
        Object(NonMatching, "nw4hbm/lyt/lyt_group.cpp"),
        Object(NonMatching, "nw4hbm/lyt/lyt_resourceAccessor.cpp"),
        Object(NonMatching, "nw4hbm/ut/ut_CharStrmReader.cpp"),
        Object(NonMatching, "nw4hbm/ut/ut_Font.cpp"),
        Object(NonMatching, "nw4hbm/ut/ut_ResFont.cpp"),
        Object(NonMatching, "nw4hbm/ut/ut_binaryFileFormat.cpp"),
        Object(NonMatching, "nw4hbm/ut/ut_list.cpp"),
        Object(NonMatching, "nw4hbm/ut/ut_LinkList.cpp"),
        Object(NonMatching, "nw4hbm/ut/ut_TagProcessorBase.cpp"),
        Object(NonMatching, "nw4hbm/math/math_triangular.cpp"),
    ],
})
config.libs.append({
    "lib": "msl_vendored",
    "src_dir": "libs/PowerPC_EABI_Support/src",
    "mw_version": "Wii/1.1",
    "cflags": cflags_mslc,
    "progress_category": "sdk",
    "objects": [
        Object(NonMatching, "MetroTRK/custconn/CircleBuffer.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/mem_TRK.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/nubevent.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/serpoll.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/support.c", mw_version="Wii/1.0a", cflags=cflags_trk, extra_cflags=["-str","pool"]),
        Object(NonMatching, "MetroTRK/mpc_7xx_603e.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/msgbuf.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/msghndlr.c", mw_version="Wii/1.0a", cflags=cflags_trk, extra_cflags=["-str","pool"]),
        Object(NonMatching, "MetroTRK/targimpl.c", mw_version="Wii/1.0a", cflags=cflags_trk, extra_cflags=["-inline","auto","-pool","off"]),
        Object(NonMatching, "MSL_C/MSL_Common/file_io.c"),
        Object(NonMatching, "MSL_C/MSL_Common/mbstring.c"),
        Object(NonMatching, "MSL_C/MSL_Common/mem.c"),
        Object(NonMatching, "MSL_C/MSL_Common/math_api.c"),
        Object(NonMatching, "MSL_C/MSL_Common/printf.c"),
        Object(NonMatching, "MSL_C/MSL_Common/qsort.c"),
        Object(NonMatching, "MSL_C/MSL_Common/scanf.c"),
        Object(NonMatching, "Runtime/global_destructor_chain.c", cflags=cflags_runtime_ppc),
        Object(NonMatching, "Runtime/ptmf.c", cflags=cflags_runtime_ppc),
        Object(NonMatching, "Runtime/runtime.c", cflags=cflags_runtime_ppc),
        Object(NonMatching, "MetroTRK/dolphin_trk.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MSL_C/MSL_Common/string.c"),
        Object(NonMatching, "MSL_C/MSL_Common/wstring.c"),
        Object(NonMatching, "MetroTRK/custconn/MWCriticalSection_gc.cpp", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/dispatch.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/flush_cache.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/main_TRK.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/mainloop.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/msg.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/mslsupp.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/notify.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/nubinit.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/targcont.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MSL_C/MSL_Common/FILE_POS.c"),
        Object(NonMatching, "MSL_C/MSL_Common/alloc.c"),
        Object(NonMatching, "MSL_C/MSL_Common/ansi_files.c"),
        Object(NonMatching, "MSL_C/MSL_Common/buffer_io.c"),
        Object(NonMatching, "MSL_C/MSL_Common/char_io.c"),
        Object(NonMatching, "MSL_C/MSL_Common/mem_funcs.c"),
        Object(NonMatching, "MSL_C/MSL_Common/rand.c"),
        Object(NonMatching, "MSL_C/MSL_Common/signal.c"),
        Object(NonMatching, "MSL_C/MSL_Common/strtold.c"),
        Object(NonMatching, "MSL_C/MSL_Common/strtoul.c"),
        Object(NonMatching, "MSL_C/MSL_Common/wchar_io.c"),
        Object(NonMatching, "MSL_C/MSL_Common/wprintf.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/ansi_fp.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/math_sun.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_atan2.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_ceil.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_copysign.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_cos.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_floor.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_frexp.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_ldexp.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_modf.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_sin.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_tan.c"),
        Object(NonMatching, "MSL_C/PPC_EABI/abort_exit_ppc_eabi.c"),
        Object(NonMatching, "MSL_C/PPC_EABI/uart_console_io_gcn.c"),
        Object(NonMatching, "Runtime/__va_arg.c", cflags=cflags_runtime_ppc),
        Object(NonMatching, "MetroTRK/custconn/cc_gdev.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/dolphin_trk_glue.c", mw_version="Wii/1.0a", cflags=cflags_trk, extra_cflags=["-str","pool"]),
        Object(NonMatching, "MetroTRK/string_TRK.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/target_options.c", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MetroTRK/targsupp.s", mw_version="Wii/1.0a", cflags=cflags_trk),
        Object(NonMatching, "MSL_C/MSL_Common/arith.c"),
        Object(NonMatching, "MSL_C/MSL_Common/direct_io.c"),
        Object(NonMatching, "MSL_C/MSL_Common/extras.c"),
        Object(NonMatching, "MSL_C/MSL_Common/misc_io.c"),
        Object(NonMatching, "MSL_C/MSL_Common/secure_error.c"),
        Object(NonMatching, "MSL_C/MSL_Common/wmem.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_acos.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_asin.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_fmod.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_log.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_log10.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_pow.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_rem_pio2.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/e_sqrt.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/w_acos.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/w_asin.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/w_atan2.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/w_fmod.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/w_log10.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/w_pow.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/w_sqrt.c"),
        Object(NonMatching, "MSL_C/PPC_EABI/math_ppc.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/k_cos.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/k_rem_pio2.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/k_sin.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/k_tan.c"),
        Object(NonMatching, "MSL_C/MSL_Common_Embedded/Math/Double_precision/s_atan.c"),
        Object(NonMatching, "Runtime/__mem.c", cflags=cflags_runtime_ppc),
        Object(NonMatching, "Runtime/NMWException.cp", cflags=cflags_runtime_ppc, extra_cflags=["-Cpp_exceptions","on"]),
        Object(NonMatching, "Runtime/MWRTTI.cp", cflags=cflags_runtime_ppc, extra_cflags=["-Cpp_exceptions","on","-RTTI","on"]),
        Object(NonMatching, "Runtime/Gecko_ExceptionPPC.cp", cflags=cflags_runtime_ppc, extra_cflags=["-Cpp_exceptions","on"]),
        Object(NonMatching, "Runtime/__init_cpp_exceptions.cpp", cflags=cflags_runtime_ppc),
    ],
})
config.libs.append({
    "lib": "gamespy_vendored",
    "src_dir": "libs/gamespy",
    "mw_version": "Wii/1.5",
    "cflags": cflags_gamespy,
    "progress_category": "sdk",
    "objects": [
        Object(NonMatching, "common/gsUdpEngine.c"),
        Object(NonMatching, "hashtable.c"),
        Object(NonMatching, "darray.c"),
        Object(NonMatching, "md5c.c"),
        Object(NonMatching, "common/revolution/gsSocketRevolution.c"),
        Object(NonMatching, "GP/gp.c"),
        Object(NonMatching, "GP/gpi.c"),
        Object(NonMatching, "GP/gpiBuddy.c"),
        Object(NonMatching, "GP/gpiBuffer.c"),
        Object(NonMatching, "GP/gpiCallback.c"),
        Object(NonMatching, "GP/gpiConnect.c"),
        Object(NonMatching, "GP/gpiInfo.c"),
        Object(NonMatching, "GP/gpiKeys.c"),
        Object(NonMatching, "GP/gpiOperation.c"),
        Object(NonMatching, "GP/gpiPeer.c"),
        Object(NonMatching, "GP/gpiProfile.c"),
        Object(NonMatching, "GP/gpiSearch.c"),
        Object(NonMatching, "GP/gpiUtility.c"),
        Object(NonMatching, "qr2/qr2.c"),
        Object(NonMatching, "qr2/qr2regkeys.c"),
        Object(NonMatching, "ghttp/ghttpBuffer.c"),
        Object(NonMatching, "ghttp/ghttpCallbacks.c"),
        Object(NonMatching, "ghttp/ghttpCommon.c"),
        Object(NonMatching, "ghttp/ghttpEncryption.c"),
        Object(NonMatching, "ghttp/ghttpPost.c"),
        Object(NonMatching, "gstats/gbucket.c"),
        Object(NonMatching, "gstats/gstats.c"),
        Object(NonMatching, "serverbrowsing/sb_crypt.c"),
        Object(NonMatching, "serverbrowsing/sb_queryengine.c"),
        Object(NonMatching, "serverbrowsing/sb_server.c"),
        Object(NonMatching, "serverbrowsing/sb_serverlist.c"),
        Object(NonMatching, "serverbrowsing/sb_serverbrowsing.c"),
        Object(NonMatching, "gt2/gt2Auth.c"),
        Object(NonMatching, "gt2/gt2Buffer.c"),
        Object(NonMatching, "gt2/gt2Callback.c"),
        Object(NonMatching, "gt2/gt2Connection.c"),
        Object(NonMatching, "gt2/gt2Main.c"),
        Object(NonMatching, "gt2/gt2Socket.c"),
        Object(NonMatching, "gt2/gt2Utility.c"),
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
