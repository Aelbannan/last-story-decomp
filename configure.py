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
    "-multibyte",  # For Wii compilers, replace with `-enc SJIS`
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

# Metrowerks library flags
cflags_runtime = [
    *cflags_base,
    "-use_lmw_stmw on",
    "-str reuse,pool,readonly",
    "-gccinc",
    "-common off",
    "-inline auto",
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
    "mw_version": "GC/3.0a5.2",
    "cflags": cflags_base,
    "progress_category": "game",
    "objects": [
        Object(NonMatching, "AI/Script/AI_archer_attack01.cpp"),
        Object(NonMatching, "Arms.cpp"),
        Object(NonMatching, "EquipItemData.cpp"),
        Object(NonMatching, "Event/Action.cpp"),
        Object(NonMatching, "Event/ActionActorEyes.cpp"),
        Object(NonMatching, "Event/ActionActorHeading.cpp"),
        Object(NonMatching, "Event/ActionActorMaterial.cpp"),
        Object(NonMatching, "Event/ActionActorNode.cpp"),
        Object(NonMatching, "Event/ActionActorPosition.cpp"),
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
        Object(NonMatching, "Event/Actor.cpp"),
        Object(NonMatching, "Event/AnimationData.cpp"),
        Object(NonMatching, "Event/BehaviorFollow.cpp"),
        Object(NonMatching, "Event/BehaviorGesture.cpp"),
        Object(NonMatching, "Event/BehaviorMoveTo.cpp"),
        Object(NonMatching, "Event/CameraData.cpp"),
        Object(NonMatching, "Event/EffectData.cpp"),
        Object(NonMatching, "Event/ModelData.cpp"),
        Object(NonMatching, "Event/MotionData.cpp"),
        Object(NonMatching, "Event/MovieData.cpp"),
        Object(NonMatching, "Event/PoseData.cpp"),
        Object(NonMatching, "MP/CryptMP.cpp"),
        Object(NonMatching, "MP/D2AMpMenu/RANKING_DATA_LIST_IMPL_FRIEND.cpp"),
        Object(NonMatching, "MP/D2AMpMenu/RANKING_DATA_LIST_IMPL_NEAR.cpp"),
        Object(NonMatching, "MP/D2AMpMenu/RANKING_DATA_LIST_IMPL_TOP.cpp"),
        Object(NonMatching, "MP/func_enter_setting.cpp"),
        Object(NonMatching, "__init_cpp_exceptions.cpp"),
        Object(NonMatching, "atn/AABBTree.cpp"),
        Object(NonMatching, "atn/CompositeIntensityTintMulti.cpp"),
        Object(NonMatching, "atn/D2A_Common.cpp"),
        Object(NonMatching, "atn/D2A_Data.cpp"),
        Object(NonMatching, "atn/D2A_Texture.cpp"),
        Object(NonMatching, "atn/DLAllocator.cpp"),
        Object(NonMatching, "atn/ModelInstance.cpp"),
        Object(NonMatching, "atn/OperatorNode.cpp"),
        Object(NonMatching, "atn/ParseTree.cpp"),
        Object(NonMatching, "atn/Polynomial2Curve.cpp"),
        Object(NonMatching, "atn/SequenceControl.cpp"),
        Object(NonMatching, "atn/SequenceHolder/SequenceUnit.cpp"),
        Object(NonMatching, "atn/SequenceHolder/SequenceUnitParam1_const_GameLoad_bd6428fb.cpp"),
        Object(NonMatching, "atn/SoftKeyboardBase_wchar_t__0_.cpp"),
        Object(NonMatching, "atn/TextureCacheManager4x128.cpp"),
        Object(NonMatching, "atn/ValueNode.cpp"),
        Object(NonMatching, "atn/VariableNode.cpp"),
        Object(NonMatching, "atn/net/PPDATAR.cpp"),
        Object(NonMatching, "atn/net/PPDATAU.cpp"),
        Object(NonMatching, "db/GrowthParseGlobal.cpp"),
        Object(NonMatching, "dwc_lanmatch.c"),
        Object(NonMatching, "homebutton/GroupAnmController.cpp"),
        Object(NonMatching, "ncdsystem.c"),
        Object(NonMatching, "nw4hbm/lyt/AnimTransformBasic.cpp"),
        Object(NonMatching, "nw4hbm/lyt/Layout.cpp"),
        Object(NonMatching, "nw4hbm/lyt/Material.cpp"),
        Object(NonMatching, "nw4hbm/ut/TagProcessorBase_char_.cpp"),
        Object(NonMatching, "nw4hbm/ut/TagProcessorBase_wchar_t_.cpp"),
        Object(NonMatching, "nw4hbm/ut/detail/ResFontBase.cpp"),
        Object(NonMatching, "nw4r/snd/SoundArchivePlayer.cpp"),
        Object(NonMatching, "os/OSPlayTime.c"),
        Object(NonMatching, "os/OSReset.c"),
        Object(NonMatching, "os/OSStateTM.c"),
        Object(NonMatching, "snd/DvdSoundArchive.cpp"),
        Object(NonMatching, "snd/SoundArchive.cpp"),
        Object(NonMatching, "std/bad_alloc.cpp"),
        Object(NonMatching, "std/bad_exception.cpp"),
        Object(NonMatching, "std/ctype_char_.cpp"),
        Object(NonMatching, "std/ios_base/failure.cpp"),
        Object(NonMatching, "std/logic_error.cpp"),
        Object(NonMatching, "std/num_put_char__std/ostreambuf_iterator_char__std/_0e2c2231.cpp"),
        Object(NonMatching, "std/numpunct_char_.cpp"),
        Object(NonMatching, "std/runtime_error.cpp"),
        Object(NonMatching, "std/tr1/detail/shared_ptr_deleter_char__std/detail/d_a25d18d5.cpp"),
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


