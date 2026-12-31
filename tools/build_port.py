#!/usr/bin/env python3
"""Build the native tools of the port for 32-bit Windows: GS replay, platform, file system, input, water
and level script scheduler.

Compiler: `zig c++`, target x86-windows-gnu, C++20. Output goes under local-data/build/.
"""
from __future__ import annotations

import argparse
import contextlib
import hashlib
import os
import shutil
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

try:
    import fcntl
    msvcrt = None
except ImportError:  # Windows
    import msvcrt

import sdl3

ROOT = Path(__file__).resolve().parents[1]
PORT = ROOT / "port"
GRAPHICS = PORT / "graphics"
DEFAULT_OUT = ROOT / "local-data" / "build" / "port"
TARGET = "x86-windows-gnu"
SOURCE_SUFFIXES = (".c", ".cpp", ".h", ".hpp")
LIBRARIES = ("d3d11", "d3dcompiler_47", "dxgi", "dxguid")
# name -> (source folder, extra libraries); the executable is <name>.exe. One folder = one tool.
TOOLS = {
    "gs_replay": ("graphics", LIBRARIES),
    "ee_tool": ("platform", ()),
    "fs_tool": ("filesystem", ()),
    "pad_tool": ("input", ("SDL3",)),
    "vu1_tool": ("graphics", ()),
    "water_tool": ("game", ()),
    "script_tool": ("game", ()),
    "objects_tool": ("game", ()),
    "game_tool": ("game", ()),
    "camera_tool": ("game", ()),
    "audio_tool": ("audio", ()),
    "video_tool": ("video", ()),
    "import_tool": ("saves", ("ole32", "shell32", "uuid")),
    "pack_tool": ("textures/tool", ("ole32", "shell32", "uuid", "windowscodecs")),
}
# Files of a folder that belong to a tool of their own (own main): other tools of the folder skip
# them, and the tool builds only these. Folders without an entry here compile every *.cpp.
OWN_SOURCES = {"audio_tool": ("audio_tool.cpp", "mixer.cpp"), "vu1_tool": ("vu1_interp.cpp", "vu1_tool.cpp"), "water_tool": ("globals.cpp", "water.cpp", "water_tool.cpp"),
               "script_tool": ("cxx_runtime.cpp", "fake_scripts.cpp", "globals.cpp", "script_tool.cpp", "script_types.cpp"),
               "objects_tool": ("fake_objects.cpp", "globals.cpp", "libc.cpp", "objects_tool.cpp"),
               "game_tool": ("automap.cpp", "camera.cpp", "character_select.cpp", "console_memory.cpp", "controls.cpp", "cxx_runtime.cpp", "fake_objects.cpp", "fake_scripts.cpp", "flash_classes.cpp", "flash_commands.cpp", "flash_draw.cpp", "flash_frame.cpp", "flash_load.cpp", "flash_run.cpp", "flash_settings.cpp", "floor.cpp", "game_loop.cpp", "game_tool.cpp", "ground.cpp", "hud.cpp", "hud_draw.cpp", "misc_state.cpp", "misc_sync.cpp", "models.cpp", "particle_draw.cpp", "particles.cpp", "pathfinding.cpp", "pose.cpp", "pose_vu0.cpp",
                             "globals.cpp", "libc.cpp", "math.cpp", "script_types.cpp", "triangulate.cpp", "water.cpp", "world.cpp"),
               "camera_tool": ("camera.cpp", "camera_tool.cpp", "controls.cpp", "globals.cpp", "libc.cpp", "math.cpp")}
# Functions of decomp/src linked into a tool, unchanged (EE assembly is neutralized by host_check.h).
DECOMP_SOURCES = {
    "water_tool": ("FUN_001bb850", "FUN_001b8988", "FUN_00162de0"),
    "script_tool": (
        "FUN_00171f18", "FUN_00171ea0", "FUN_00171e18", "FUN_00171e50", "FUN_00171e78", "FUN_00171f48",  # scheduler
        "FUN_003812a8", "FUN_00386bd8", "FUN_00386528", "FUN_00386c58", "FUN_00386cf8", "FUN_00386d38",
        "FUN_0019d000", "FUN_0019d090", "FUN_0019d0c0", "FUN_0019d108", "FUN_0019d150", "FUN_0038ab80",  # slots
        "FUN_00380dd0", "FUN_00380ef8", "FUN_00380f18",
        "FUN_00148240", "FUN_001484b0", "FUN_00380ec0",  # task list, debug print
        "FUN_0017c7e8", "FUN_0017c548", "FUN_0017b880", "FUN_0017bf38", "FUN_0017c068", "FUN_0017c138",  # free
        "FUN_0017c160", "FUN_0017c1a0", "FUN_0017c1f8", "FUN_0017cc70", "FUN_0017cd00"),
    "objects_tool": (
        "FUN_00160310", "FUN_0010a8b0",  # visibility and player positions
        "FUN_00388870", "func_00388888",  # hero position and height
        "FUN_00183a58", "FUN_00182188", "FUN_00162de0", "FUN_00174ce0", "FUN_00174dc8", "FUN_00174d78",  # update
        "FUN_00188fc8", "FUN_00196cc0", "FUN_00196a78", "FUN_00189ff8", "FUN_001cce68", "FUN_0017b3d8",
        "func_001831D8", "FUN_001b84e8", "FUN_001b8628", "FUN_001819c8", "FUN_001819d0", "FUN_00181b10",  # draw
        "func_00181AC0", "FUN_001817f8", "FUN_00181778", "FUN_00380ec0",
        "FUN_0017c7e8", "FUN_0017c548", "FUN_0017b880", "FUN_0017bf38", "FUN_0017c068", "FUN_0017c138",  # free
        "FUN_0017c160", "FUN_0017c1a0", "FUN_0017c1f8", "FUN_0017cc70", "FUN_0017cd00"),
}
# The camera task and everything it calls; the debug free camera and the text of a camera mode are stubbed.
DECOMP_SOURCES["camera_tool"] = (
    "FUN_0015f5f8", "FUN_001099e0", "FUN_00109ca8", "FUN_00109c30", "FUN_0015f4a8", "FUN_0015f4d0",  # task, modes
    "FUN_0010b060", "FUN_0010b608", "FUN_0010d208", "FUN_0010d370", "FUN_0010d888", "FUN_0010ddb8",  # per mode
    "FUN_0010e250", "FUN_0010e608", "FUN_0010e960",
    "FUN_0010b890", "FUN_0010bd10", "FUN_0010c100", "FUN_0010c150", "FUN_0010c6d0", "FUN_0010c830",  # follow
    "FUN_0010cf60", "FUN_0010d120", "FUN_0010d130", "FUN_00166b68", "FUN_00142e28",
    "FUN_00109db0", "FUN_00109db8", "FUN_00109dc0", "FUN_00109f40", "FUN_0010a5e8", "FUN_0010a5f0",
    "FUN_0010a648", "FUN_001bbe20", "FUN_001b8028",  # matrices and view volume
    "FUN_00140fb0", "FUN_00141158", "FUN_001411b8", "FUN_00141430", "FUN_00141bf0", "FUN_00141fc8",
    "FUN_00142038", "FUN_001420d0", "FUN_00142168", "FUN_00142318", "FUN_00142640", "FUN_00142880",
    "FUN_00142c98", "FUN_00142d50", "FUN_00142d70", "FUN_00142db0", "FUN_00144098", "FUN_001440e0",
    "FUN_0014fd40", "FUN_001c96c0", "FUN_00117160", "FUN_00145d00", "FUN_00147c78", "FUN_00162de0",
    "FUN_001690a0", "FUN_00181650", "FUN_00188fc8", "FUN_00189e88", "FUN_0018a0a8", "FUN_0019c088",
    "FUN_0019c1c8", "FUN_001cce68", "FUN_0031c480", "FUN_0031c488", "FUN_0031cde8", "FUN_00380ec0")
# The game frame: the subsystems above, the task list and the logic steps.
DECOMP_SOURCES["game_tool"] = tuple(dict.fromkeys(
    DECOMP_SOURCES["water_tool"] + DECOMP_SOURCES["script_tool"] + DECOMP_SOURCES["objects_tool"]
    + DECOMP_SOURCES["camera_tool"]
    + ("FUN_00148530", "FUN_001483d0", "FUN_00148140", "FUN_00116ec0", "FUN_001481c8", "FUN_00189e88",
       "FUN_00162668", "FUN_00181650", "FUN_001ccca8",  # player lists
       "FUN_001627b0", "FUN_001628f8", "FUN_00162950", "FUN_00149228", "FUN_00147c78", "FUN_00169c58",  # death
       "FUN_00169c70", "FUN_0031c480", "FUN_0031c488", "FUN_00164e10", "FUN_00169bc0", "FUN_00181690",
       "FUN_00181698", "FUN_00179d48", "FUN_00179e90",
       "FUN_0018a308", "FUN_0031cc08", "FUN_0031cde8",  # rumble
       "FUN_0018a390", "FUN_0018a110", "FUN_0018a700", "FUN_0018a8b0",  # controls
       "FUN_00160430", "FUN_00160400", "FUN_00166b60", "FUN_001bc0a0",  # scenery drawing
       "FUN_001bb878", "FUN_001ba550", "FUN_00162c70", "FUN_00143508", "FUN_00175d30",
       "FUN_001b9260", "FUN_001b8e80", "FUN_001b8ef0", "FUN_001bb550", "FUN_001bb270",  # water surfaces
       "FUN_001bdac8", "FUN_001bd9e8", "FUN_00173128", "FUN_001730a8", "FUN_00143e48", "FUN_0018c218",  # pulsing lights
       "FUN_0031c688",
       "FUN_001bd8e0", "FUN_001916d0", "FUN_0018b7e0", "FUN_00191e88", "FUN_00191e40", "FUN_001c5090",  # particles
       "FUN_001623d8", "FUN_0018bf70", "FUN_0018bcd8", "FUN_0018ae58", "FUN_0018c1b0", "FUN_0018c0a8", "FUN_0018e2d0",
       "FUN_0018a9f8", "FUN_00190418", "FUN_0018f598", "FUN_00190028", "FUN_0018c4b8", "FUN_0018cfc0",  # their drawing
       "FUN_0018ef40", "FUN_00141618", "FUN_00142558", "FUN_00177090", "FUN_0018df68", "FUN_0018e298", "FUN_0018e6b0",
       "FUN_0018e900", "FUN_0018eaf8",
       "FUN_0014be00", "FUN_00177078",  # floor sprites
       "FUN_00160408", "FUN_0015f950", "FUN_00177ac8", "FUN_00178f48", "FUN_00179158", "FUN_00179450",  # level map
       "FUN_00179800", "FUN_00179850", "FUN_00179858", "FUN_00182890", "FUN_0010a650", "FUN_00148358",
       "FUN_0019d2d8", "FUN_001a43f8", "func_0015F6C8",
       "FUN_0015ec98", "FUN_003300f0", "FUN_003301d8", "FUN_0019bf68", "FUN_00189f80", "FUN_001ccd58", "FUN_001e3790",  # misc
       "FUN_001a5fb0", "FUN_0019a390", "FUN_001651b0", "FUN_001a2eb8", "FUN_00119268", "FUN_001197e0",
       "FUN_001113a8", "FUN_00111370", "FUN_00111458", "FUN_001115d8", "FUN_00111750", "FUN_00111780",  # secret codes
       "FUN_00110da8", "FUN_00110e08", "FUN_001acf48", "FUN_001aa3b0", "FUN_001110e8", "FUN_001c02c8", "FUN_001c0338", "FUN_001111e0", "FUN_00119820",
       "FUN_00110c68", "FUN_00110c88", "FUN_00110d30", "FUN_00110d68", "FUN_00110d88",
       "FUN_00117188", "FUN_001b6ee0",  # plotroute
       "FUN_0032fc70", "FUN_00118980", "FUN_0032f5e0", "FUN_0032a618", "FUN_00332ab8", "FUN_00328aa0",  # Flash movies
       "FUN_00329640", "FUN_00327c50", "FUN_00327c80", "FUN_003297d0", "FUN_00327dd0", "FUN_0033b300", "FUN_0033b488",
       "FUN_00327af8", "FUN_003296c0", "FUN_00327cc0", "FUN_0032a780", "FUN_0033d030", "FUN_0019c268", "FUN_0019c1f0",
       "FUN_003276b0", "FUN_0033d068", "FUN_0033cd30", "FUN_0033f598", "FUN_00327928", "FUN_0032a688", "FUN_0032a710",
       "FUN_00332828", "FUN_00335298", "FUN_003285b0", "FUN_00335240", "FUN_0033d008", "FUN_00335160", "FUN_0033f5b8", "FUN_0033e868", "FUN_001485d0", "FUN_0033b238", "FUN_0033f8d0",
       "func_0039FCF0", "func_0039FD00",
       "FUN_00332418", "FUN_00334b58", "FUN_00331b40", "FUN_00331da0", "FUN_00331c70", "FUN_00328630", "FUN_00328880",  # a movie frame: display list, scripts, variables and texts
       "FUN_00328910", "FUN_00332028", "FUN_00333438", "FUN_00333550", "FUN_00333668", "FUN_00333780", "FUN_00333c48",
       "FUN_00333918", "FUN_00333a78", "FUN_00333b60", "FUN_003339d8", "FUN_00333350", "FUN_00334050", "FUN_00334110",
       "FUN_00334370", "FUN_003343e0", "FUN_003338a8", "FUN_00333ed8", "FUN_00334858", "FUN_003323c8", "FUN_003323f0",
       "FUN_00335250", "FUN_00333e58", "FUN_00333da8", "FUN_003341f0", "FUN_00334180", "FUN_003342c0", "FUN_00334508",
       "FUN_003344a8", "FUN_00334270", "FUN_00332348", "FUN_0032f128", "FUN_00334590", "FUN_00332088", "FUN_00333310",
       "FUN_00334898", "FUN_00333330", "FUN_00334a18", "FUN_003321a0", "FUN_0033d9d8", "FUN_0033dad0", "FUN_0033f840",
       "FUN_0033f7b0", "FUN_003332f0", "FUN_00333fb0", "FUN_00332e40", "FUN_00332c18", "FUN_00335578", "FUN_0031c6a0",
       "FUN_0032f160", "FUN_0032f228", "FUN_00331ad0", "FUN_00335370", "FUN_00340108", "FUN_00327ac8", "FUN_0032ee78",
       "FUN_00340050", "FUN_0033ff40", "FUN_00331e50", "FUN_0033b0d0", "FUN_00328930", "FUN_0033fee0", "FUN_0033fe38",
       "FUN_0033e188", "FUN_001a74d8", "FUN_001a7560", "FUN_001486b0", "FUN_00148708",
       "func_0039FCD0", "func_0039FCD8", "func_0039FEF0",
       "FUN_00335898", "FUN_00338008", "FUN_001105a0", "FUN_00335778", "FUN_001aa800", "FUN_001aa6a8", "FUN_001aa650", "FUN_001acaf0",  # the commands of a movie: GET and UNICODE
       "FUN_001719b8", "FUN_00171a88", "FUN_001105c0", "FUN_001c01b0", "FUN_00111718", "FUN_00111728", "FUN_0018a808", "FUN_001c0210",
       "FUN_001198b0", "FUN_00119840", "FUN_00331ef0", "FUN_00110580", "FUN_00110560", "FUN_00166340", "FUN_0019be28", "FUN_001abd20",
       "FUN_00110340",
       "FUN_0032eee0", "FUN_0032a900", "FUN_0033b860", "FUN_0033bcd0", "FUN_0033bd50", "FUN_0033be58", "func_0033BFA0", "FUN_0033bfb0",  # opening and dropping a whole movie: the reader, the objects it makes and all their methods
       "func_0033B9D0", "FUN_0033b8b8", "FUN_0033b928", "func_0033B9E8", "func_0033BA88", "func_0033BB28", "func_0033BC00", "func_0033BC60",
       "FUN_0033bf60", "func_0039FCB8", "FUN_00327560", "func_00327B18", "FUN_0033cfb0", "FUN_0033da78", "FUN_00326e38", "FUN_00329a78",
       "FUN_00329b18", "FUN_00329b48", "FUN_00329b78", "FUN_00329bb0", "FUN_00329be8", "func_00329D38", "FUN_0033d3f8", "func_0033C4F0",
       "FUN_0033cd50", "FUN_00327948", "FUN_0033d188", "FUN_0033f618", "FUN_00327408", "FUN_0032a4f0", "FUN_0033d8f8", "func_00326FB0",
       "func_0033C0A0", "func_0039FD10", "func_0033D060", "func_0033F610", "FUN_00329c20", "func_0039FD08", "FUN_0032a868", "FUN_0032ead8",
       "FUN_003283a8", "FUN_00328358", "FUN_0032a940", "FUN_00328230", "FUN_0039fe68", "FUN_0033b638", "FUN_0033c108", "FUN_0033c468", "FUN_00330a08",
       "FUN_0033b670", "FUN_00326988", "FUN_003316c8", "FUN_00331278", "FUN_0033d2b8", "FUN_00328220", "FUN_0032aa70", "FUN_0032aea8", "FUN_00331158",
       "FUN_0032e748", "FUN_00328470", "FUN_003401a8", "FUN_003306e0", "FUN_00330a78", "FUN_003307a8", "FUN_00328610", "FUN_003317c8", "FUN_003315a8",
       "FUN_00340080", "FUN_00331be8", "FUN_0033f748", "FUN_0033fdf0", "FUN_00328548", "FUN_0032af18", "FUN_0032aeb8", "FUN_0017ca68", "FUN_0033fde0",
       "FUN_0033f738", "FUN_0033f790", "FUN_0032a9b0", "FUN_0032afc0", "FUN_0032afd0", "FUN_003352d0", "FUN_0032afd8", "FUN_0032b008", "FUN_0032b140",
       "FUN_0032b360", "FUN_0032b418", "FUN_0032b4a0", "FUN_0032ca40", "FUN_0032b4a8", "FUN_0032b4b8", "FUN_0032bef8", "FUN_0032c030", "FUN_0032c050",
       "FUN_0032c070", "FUN_0032c078", "FUN_0032c080", "FUN_0032c088", "FUN_0032c090", "FUN_0032c190", "FUN_0032c368", "FUN_0032c430", "FUN_0032d410",
       "FUN_0032ce70", "FUN_0032e2d0", "FUN_0032d000", "FUN_0032e2d8", "FUN_0032e2e0", "FUN_0032e300", "FUN_0032e3c8", "FUN_0032e4f0", "FUN_0032e650",
       "FUN_0032e590", "FUN_0032e5e8", "FUN_0032c098", "FUN_0032e720", "FUN_003305f0", "FUN_0017cc90", "FUN_00330f28", "FUN_00330ee0", "FUN_0017cb00",
       "FUN_00330e78", "FUN_00328310", "FUN_0032ab40", "FUN_0032acc8", "FUN_003352e0", "FUN_003310f0", "FUN_0032c5d0", "FUN_00331098", "FUN_0033b7d0",
       "FUN_0032b9e8", "FUN_0032b4c0", "FUN_003282c8", "FUN_003274f8", "FUN_0032c228", "FUN_003275b8", "FUN_00327660", "FUN_00327600", "FUN_003299c8",
       "FUN_00329ae8", "FUN_00329af8", "FUN_0033d388", "FUN_0032cab0", "FUN_0033d450", "FUN_0033dcd0", "FUN_0033ddf8", "FUN_0033dd48", "FUN_0033dd60",
       "FUN_0033dea0", "FUN_0032dc08", "FUN_0032da58", "FUN_0033ce60", "FUN_00335018", "FUN_00326dd8", "FUN_00326e90", "FUN_0017cff8", "FUN_00326948",
       "FUN_00326cd8", "FUN_00326b70", "FUN_00326be8", "FUN_00326c60", "FUN_0039fde0", "FUN_00329670", "FUN_0033d288", "FUN_0032da50", "FUN_0033c0a8",
       "func_0039FCC0", "func_0039FCC8", "func_0039FCE0", "func_0039FCE8", "func_0039FCF8", "func_0039FD18", "func_0039FD20", "func_0039FC50",
       "func_0039FC58", "func_0039FC60", "func_0039FC68", "func_0039FC70", "func_0039FC78", "func_0039FC80", "func_0039FC88", "func_0039FC90",
       "func_0039FC98", "func_0039FCA0", "func_0039FCA8", "func_0039FCB0", "func_0039FBC8",
       "FUN_0033d138", "FUN_0033d160", "FUN_0039fc10", "func_0039FD28", "func_0039FD88", "func_0039FD90", "FUN_00331630",
      
       "FUN_00338800", "FUN_00339b40", "FUN_0033af58", "FUN_00161cf0", "FUN_00335400",  # and the ones that act on the game
       "FUN_001abf10", "FUN_00171798", "FUN_001c02a8", "FUN_00110568", "FUN_00110600", "FUN_00110760", "FUN_00110320", "FUN_0019a028",
       "FUN_0019a040", "FUN_0019a078", "FUN_001715b0", "FUN_0018a848", "FUN_0019a0a0", "FUN_0019a0c8", "FUN_0019a0f0", "FUN_0019a1f8",
       "FUN_003303e8", "FUN_00330d60", "FUN_0019a178", "FUN_00110350", "FUN_00189fa8", "FUN_0010f230", "FUN_0019a020", "FUN_001bf978",
       "FUN_00106a88", "FUN_00108588", "FUN_00113170", "FUN_00112e30", "FUN_001c0750", "FUN_00176b68", "FUN_001c04b8", "FUN_001c0478",
       "FUN_00112988", "FUN_003811b0", "FUN_00381290", "FUN_00112d00",
       "FUN_00337a30", "FUN_00337e00", "FUN_00339ff0", "FUN_00166348", "FUN_001a1278", "FUN_001cccc8", "FUN_001cce40", "FUN_00331f90",  # options, cheats and the last group
       "FUN_00110f38", "FUN_00171580", "FUN_00111260", "FUN_001abb80", "FUN_001abe00", "FUN_001ad0d0", "FUN_001c77d8", "FUN_00110348",
       "FUN_00110400", "FUN_00118780", "FUN_00161d90", "FUN_001aa820", "FUN_001aaaa8", "FUN_001aaec8", "FUN_001abe48", "FUN_001ac9b0",
       "FUN_001ac7d0", "FUN_001ad2b0", "FUN_001bf6d0", "FUN_001be3a0", "FUN_001bf4e8", "FUN_001c0070", "FUN_001c0230", "FUN_001aa628",
       "FUN_001aa750", "FUN_001aa720", "FUN_001ab2d0", "FUN_001ab4b0", "FUN_003354b8", "FUN_0033e980", "FUN_0033e9e8", "FUN_0033eb20",
       "FUN_0014fe28", "FUN_001c87a0",
       "FUN_0033ccc8", "FUN_0033cb80", "FUN_0033f9d0", "FUN_00329810", "FUN_00326fb8", "FUN_003280d8", "FUN_00330aa0",  # shapes
       "FUN_0033fbc0", "FUN_00327f90", "FUN_00328038", "FUN_0033f940", "FUN_00327e28", "FUN_00327e88", "FUN_00327ee8", "FUN_00327f48",
       "FUN_0033ebb0", "FUN_00148758", "FUN_00148788", "FUN_0014f2e8", "FUN_0014eaa0", "FUN_0014f668", "FUN_0014f4b0",  # text
       "FUN_0014ed48", "FUN_0014f040", "FUN_0014dcb0",
       "FUN_001a6b40", "FUN_0010f958", "FUN_00172c30", "FUN_00172ac0", "FUN_00106c80", "FUN_00143570", "FUN_0017e048",  # characters
       "FUN_001a6818", "FUN_00180d48", "FUN_0017d9b0", "FUN_00180e30", "FUN_00180e10", "FUN_00180d78", "FUN_00180de0",
       "FUN_00181338", "FUN_00107ef8", "FUN_001085e0", "FUN_00104f40", "FUN_001430c8", "FUN_00142708",
       "FUN_001c8d90", "FUN_00143018", "FUN_00112eb0", "FUN_00180f88", "FUN_00140f80", "FUN_001419e8", "FUN_0017e2c0",  # cape
       "FUN_0017e1f0", "FUN_00112d58", "FUN_00112e40", "FUN_00112f30", "FUN_00112f88", "FUN_001481d0",
       "FUN_0032fb58", "FUN_0032f280", "FUN_00332b38", "FUN_003329d0", "FUN_00329278", "FUN_00329018", "FUN_0032eab8", "FUN_003351f8",  # a frame of the Flash player: keys, buttons, sprites
       "FUN_00335238", "FUN_00327868", "FUN_00327810", "FUN_00327840", "FUN_0033d0e8", "FUN_003289e8", "FUN_00327798", "FUN_0033d0c8", "FUN_00332770",
       "FUN_00328f20", "FUN_001188c8", "FUN_0032f790", "FUN_00332118", "FUN_00330de8", "FUN_00330d90", "FUN_0014fe18", "FUN_0019a258", "FUN_0032fe50",
       "FUN_0032fa88", "FUN_0014fe68", "FUN_0014fd50", "FUN_00119140", "FUN_00110808", "FUN_001c0380", "FUN_001c0278", "FUN_001a5ff8",
       "FUN_0032f710", "FUN_0032f6c0", "FUN_0032fb00", "FUN_00331928", "FUN_0033cee0", "FUN_00331868", "FUN_0032eea8", "FUN_003350c0",  # starting, stopping and closing a list of movies
       "FUN_003312e0", "FUN_00328408", "FUN_003322e0", "FUN_00331390", "FUN_00331328", "FUN_00330f98", "FUN_0033b0f8", "FUN_00326a30",
       "FUN_00110150", "FUN_00119690", "FUN_0032fcb8", "FUN_0014fd48", "FUN_00176d30", "FUN_00176d40",  # character select
       "FUN_001960e8", "FUN_0031c6e8", "FUN_00194ed0", "FUN_001961b0", "FUN_00194b60", "FUN_00194848", "FUN_001964b0",  # paths
       "FUN_003889f8", "FUN_001b3530", "FUN_00193ab0", "FUN_001924c8", "FUN_00196008", "FUN_001926a8", "FUN_001947d8",
       "FUN_00195fe8", "FUN_001942c0", "FUN_001938f0", "FUN_00196340", "FUN_00194358", "FUN_00193de8", "FUN_001961d8",
       "FUN_00388a48", "FUN_00388b38", "FUN_00388a98", "FUN_00192e50", "FUN_00193b38", "FUN_00195e38", "FUN_00192620",
       "FUN_00192570", "FUN_00192c28", "FUN_00388bd0", "FUN_00192f40", "FUN_00192f70", "FUN_00193780", "FUN_00195238",
       "FUN_00195a90", "FUN_00193738", "FUN_00192a10", "FUN_00192d98", "FUN_00192710", "FUN_00193290", "FUN_00193538",
       "FUN_00192460", "FUN_0017cbf8", "FUN_00192ab8", "FUN_001928f0", "FUN_00193498", "FUN_00193570", "FUN_001934c8",
       "FUN_0017cd50", "FUN_001923e0", "FUN_00192390", "FUN_001936b8", "FUN_00196028", "FUN_00196070", "FUN_001960b8",
       "FUN_00196580", "FUN_001951a8", "FUN_001961a0", "FUN_001938a0", "FUN_001929e0", "FUN_001929a8", "FUN_00192980",
       "FUN_001937d8", "FUN_00196140", "FUN_00193cf8", "FUN_00193cc0", "FUN_00193d90", "FUN_00193830", "FUN_0017ce48",
       "FUN_0017d480", "FUN_0017d4e0", "FUN_0017cb78", "FUN_0017b478", "func_0017CB50",
       "FUN_001b9ac8", "FUN_00176f38", "FUN_00175c30", "FUN_001068b8", "FUN_00106d38", "FUN_00104eb8",  # scenery models
       "FUN_00107fc8", "FUN_0017d720",
       "FUN_001725d8", "FUN_00172050", "FUN_001726d8", "FUN_00172710", "FUN_00172758", "FUN_00172898",  # current light
       "FUN_001736a8", "FUN_00172090", "FUN_001427d0", "FUN_001bd1c0", "FUN_00173cb0", "FUN_00173da0", "FUN_00173e90",
       "FUN_00172488",
       "FUN_001072f8", "FUN_00107290", "FUN_00104db8", "FUN_00106398", "FUN_00106fe8",  # their animation and its sounds
       "FUN_00105950", "FUN_00105130", "FUN_00105050", "FUN_00104e78", "FUN_00104e10", "FUN_00142a10",  # their pose
       "FUN_00142ae0", "FUN_00142bb0",
       "FUN_001b5ec0", "FUN_001b5360",
       "func_001694A0", "FUN_00170f98", "FUN_00386628", "FUN_00386610", "FUN_00170c10", "FUN_00386768",  # HUD windows
       "FUN_00170958", "FUN_0016b868", "FUN_00170b28", "FUN_00167fb0", "FUN_0019a250",
       "FUN_0016a1b0", "FUN_0017c778", "FUN_0016a160", "FUN_0016b250", "FUN_0025a200",  # notices of the two players
       "FUN_00174b78", "FUN_00174ae0", "FUN_00174910", "FUN_00174bc8", "FUN_001748d8", "FUN_00174928",
       "FUN_001694f0", "FUN_001686d8", "FUN_00168728", "FUN_00168000", "FUN_00171170", "FUN_00169dd8",  # HUD Draw
       "FUN_001691a8", "FUN_0016a580", "FUN_0016abf0", "FUN_0025a298",
       "FUN_0019c4d0", "FUN_0019c350", "FUN_0019c408", "FUN_0019c300", "FUN_0019c328", "FUN_0019c2e0",  # positions
       "FUN_0019c2f0", "FUN_0019c588", "FUN_0019c1a0", "FUN_0019bf70", "FUN_0031c490",
       "FUN_0014d520", "FUN_0014da78", "FUN_0014d8b0", "FUN_0014ddb0", "FUN_0014df28", "FUN_0014f0b0",  # text
       "FUN_0014e6d8", "FUN_0014e0b0", "FUN_0014df48", "FUN_0014d788", "FUN_0014f820", "FUN_0014f120",
       "FUN_0014efd0", "FUN_0014d410", "FUN_0014d500", "FUN_0014dbd8", "FUN_0014dc30", "FUN_0014e6b8",
       "FUN_00148600", "FUN_00148630", "FUN_00147e10", "FUN_001aea70",
       "FUN_001b0e00", "FUN_001b01c0", "FUN_001b0578", "FUN_001af5f0", "FUN_001b3450", "FUN_001b3470",  # sprites
       "FUN_001afa90",
       "FUN_00181658", "FUN_001abcf0", "FUN_001cd4d0", "FUN_001682c8", "FUN_001682e8", "FUN_00168310",  # player panel
       "FUN_00168248", "FUN_00168180", "FUN_0016ab90", "FUN_0016abc0", "FUN_001cd0f0", "FUN_001cd0c0",
       "FUN_0019f950", "FUN_001aa6d0", "FUN_001aa5a0", "FUN_001116f0", "FUN_0019a030",
       "FUN_00110318", "FUN_001cd970", "FUN_001cce80", "FUN_00189f38", "FUN_0015ebf8", "FUN_0016c900",  # no controller
       "FUN_0016cdc0", "FUN_00164d40", "FUN_0016ce28", "FUN_00148668", "FUN_0016ba80", "FUN_0016ba78",
       "FUN_00169160", "FUN_0016cca0", "FUN_00171380", "FUN_0014feb8")))


class BuildError(Exception):
    pass


# The code of the Flash player: its memory does not come from the game heap (port/game/flash_frame.cpp).
PLAYER = range(0x00326000, 0x00341000), range(0x0039FBC8, 0x0039FF00)  # and the small methods of its classes
MOVIE_MEMORY = {"FUN_0017c778": "movie_new", "FUN_0017c7a0": "movie_new_text", "FUN_0017c7e8": "movie_release",
                "FUN_0017c808": "movie_release_text"}
# The functions that ask for a size shared by two kinds of object: the port has to know where the pointers of each one are.
MOVIE_KINDS = {"FUN_0032eee0": "opened", "FUN_0032c368": "button", "FUN_0032c430": "button", "FUN_0032c228": "record", "FUN_0032cab0": "line",
               "func_0033C4F0": "mesh", "FUN_00327600": "mesh"}


# A cape is made and destroyed by the select screen; port/game/flash_commands.cpp owns its memory.
CAPE_FUNCTIONS = ("FUN_001c0750", "FUN_00112988", "FUN_00112d00")
CAPE_MEMORY = {"FUN_0017c778": "cape_new", "FUN_0017b478": "cape_new_points", "FUN_0017b458": "cape_release", "FUN_0017c7e8": "cape_release"}


# The pause screen of the whole frame test uses movies made by hand, which cannot be closed: misc_sync.cpp decides.
MOVIE_LISTS = {"FUN_0032f710": "movie_list_start", "FUN_0032f6c0": "movie_list_stop", "FUN_0032fb00": "movie_list_close"}


def renames(function: str) -> list[str]:
    if function in CAPE_FUNCTIONS:
        return [f"-D{old}={new}" for old, new in CAPE_MEMORY.items()]
    if function in MOVIE_LISTS:
        return [f"-D{function}={MOVIE_LISTS[function]}"]
    if function != "FUN_00119140" and not any(int(function[-8:], 16) in part for part in PLAYER):  # 00119140: the lines of the scrolling text
        return []
    names = dict(MOVIE_MEMORY)
    if function in MOVIE_KINDS:
        names["FUN_0017c778"] = "movie_new_" + MOVIE_KINDS[function]
    if function == "FUN_00331158":
        names["FUN_0017c7a0"] = "movie_new_frames"
    return [f"-D{old}={new}" for old, new in names.items()]


def compiler() -> str | None:
    return shutil.which("zig")


WITH_ICON = ("import_tool", "pack_tool")  # as que vão no pacote, com o ícone do jogo (port/app/icon.rc)


def stamp_of(name: str, zig: str) -> str:
    """Of all that a tool may be made of: it only changes with the sources."""
    files = [Path(__file__), *(p for p in PORT.rglob("*") if p.suffix in SOURCE_SUFFIXES), *(ROOT / "decomp" / "include").glob("*.h"),
             *(ROOT / "decomp" / "src" / f"{f}.c" for f in DECOMP_SOURCES.get(name, ())),
             *((PORT / "app" / "icon.rc", PORT / "app" / "icon.ico") if name in WITH_ICON else ())]
    digest = hashlib.sha1(zig.encode() + sdl3.SHA256.encode())
    for path in sorted(files):
        digest.update(str(path.relative_to(ROOT)).encode() + hashlib.sha1(path.read_bytes()).digest())
    return digest.hexdigest()


@contextlib.contextmanager
def only_one(path: Path):
    """One process at a time in here."""
    with open(path, "a+b") as lock:
        if msvcrt is None:
            fcntl.flock(lock, fcntl.LOCK_EX)  # closing the file lets it go
            yield
            return
        while True:
            try:
                lock.seek(0)
                msvcrt.locking(lock.fileno(), msvcrt.LK_LOCK, 1)
                break
            except OSError:  # it gives up after 10 seconds
                pass
        try:
            yield
        finally:
            lock.seek(0)
            msvcrt.locking(lock.fileno(), msvcrt.LK_UNLCK, 1)


def put_in_place(made: Path, exe: Path, patience: float = 120) -> None:
    """Another test may be running the old one: Windows only lets it go afterwards."""
    end = time.monotonic() + patience
    while True:
        try:
            os.replace(made, exe)
            return
        except PermissionError as error:
            if time.monotonic() > end:
                raise BuildError(f"{exe} continua em uso") from error
            time.sleep(.05)


def build_tool(name: str, out_dir: Path = DEFAULT_OUT) -> Path:
    """The tool, made again only if a source changed: two suites that use it can run at the same time."""
    folder, libraries = TOOLS[name]
    zig = compiler()
    if zig is None:
        raise BuildError("zig não está no PATH")
    out_dir = Path(out_dir).resolve()
    out_dir.mkdir(parents=True, exist_ok=True)
    exe = out_dir / f"{name}.exe"
    own = {f for names in OWN_SOURCES.values() for f in names}
    if name in OWN_SOURCES:
        sources = [PORT / folder / f for f in OWN_SOURCES[name]]
    else:
        sources = [p for p in sorted((PORT / folder).glob("*.cpp")) if p.name not in own]
    if name == "gs_replay":
        sources.append(PORT / folder / "vu1_interp.cpp")  # the exact arithmetic of the meshes
    if name == "pack_tool":
        sources.append(PORT / "textures" / "images.cpp")  # opens the pictures as the game does
    objects = out_dir / "obj" / name  # one folder per tool: tools can be built at the same time
    objects.mkdir(parents=True, exist_ok=True)
    with only_one(objects / "lock"):
        done, stamp = objects / "stamp", stamp_of(name, zig)
        if not (exe.exists() and done.exists() and done.read_text() == stamp):
            done.unlink(missing_ok=True)
            compile_tool(name, zig, sources, libraries, objects, out_dir, exe)
            done.write_text(stamp)
    return exe


def compile_tool(name: str, zig: str, sources: list[Path], libraries, objects: Path, out_dir: Path, exe: Path) -> None:
    made = objects / exe.name
    env = dict(os.environ)
    env["ZIG_LOCAL_CACHE_DIR"] = str(out_dir / "zig-cache")
    env.setdefault("ZIG_GLOBAL_CACHE_DIR", str(ROOT / "local-data/build/zig-global"))  # not in the system drive

    def compile_function(function: str) -> Path:
        source = ROOT / "decomp" / "src" / f"{function}.c"
        obj = objects / f"{function}.o"
        run_zig([zig, "cc", "-target", TARGET, "-std=gnu99", "-O2", "-fno-strict-aliasing", "-fwrapv", "-mno-ms-bitfields",
                 "-frounding-math",  # the port truncates like the EE: arithmetic done by the compiler would round to nearest
                 *renames(function),
                 "-Dfabsf=__builtin_fabsf",  # an instruction on the console: used without <math.h>
                 "-include", str(ROOT / "decomp" / "include" / "host_check.h"),
                 "-c", str(source), "-o", str(obj)], out_dir, env)
        return obj

    with ThreadPoolExecutor(min(4, os.cpu_count() or 1)) as pool:  # each .c is independent of the others
        sources += pool.map(compile_function, DECOMP_SOURCES.get(name, ()))
    if name in WITH_ICON:
        resources = objects / "icon.res"
        run_zig([zig, "rc", "/fo", str(resources), str(PORT / "app" / "icon.rc")], PORT / "app", env)
        sources.append(resources)
    links = ["-l" + lib for lib in libraries if lib != "SDL3"]
    if "SDL3" in libraries:
        sdl3.put_dll(out_dir)
        links = [*sdl3.FLAGS, str(sdl3.LIBRARY), *links]
    command = [zig, "c++", "-target", TARGET, "-std=c++20", "-O2", "-mno-ms-bitfields", "-Wall", "-Wextra",
               # relative to the working folder: with full paths the line passes the 32K limit of Windows
               *[str(p.relative_to(out_dir)) if p.is_relative_to(out_dir) else str(p) for p in sources], "-o", str(made),
               *links]
    run_zig(command, out_dir, env)
    put_in_place(made, exe)


def run_zig(command: list[str], out_dir: Path, env: dict[str, str]) -> None:
    result = subprocess.run(command, cwd=out_dir, env=env, capture_output=True, text=True,
                            encoding="utf-8", errors="replace")
    if result.returncode:
        raise BuildError(f"zig {command[1]} falhou ({result.returncode}):\n{result.stdout}{result.stderr}")
    if result.stderr.strip():
        print(result.stderr, file=sys.stderr)


def build(out_dir: Path = DEFAULT_OUT) -> Path:
    """The GS replay (kept for gs_replay.py and its tests)."""
    return build_tool("gs_replay", out_dir)


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--out-dir", type=Path, default=DEFAULT_OUT)
    parser.add_argument("tools", nargs="*", metavar="tool",
                        help="tools to build (default: all): " + ", ".join(TOOLS))
    args = parser.parse_args(argv)
    names = args.tools or list(TOOLS)
    unknown = [n for n in names if n not in TOOLS]
    if unknown:
        print(f"erro: ferramenta desconhecida: {', '.join(unknown)}", file=sys.stderr)
        return 2
    try:
        for name in names:
            print(build_tool(name, args.out_dir))
    except BuildError as error:
        print(f"erro: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
