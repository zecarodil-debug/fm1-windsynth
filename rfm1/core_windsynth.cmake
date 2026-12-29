# SPDX-License-Identifier: GPL-3.0-only
# Windsynth as .rfm1. See rfm1/README.md.
get_filename_component(_ws_glue ${CMAKE_CURRENT_LIST_DIR} REALPATH)
get_filename_component(_ws ${_ws_glue}/.. ABSOLUTE)
file(STRINGS ${_ws}/VERSION _ws_ver LIMIT_COUNT 1)
# the voice's C++ units: the same list as tools/wind_cxx.sh
file(READ ${_ws}/tools/wind_cxx.sh _ws_sh)
string(REGEX MATCHALL "firmware/[A-Za-z0-9_/]+\\.cc" _ws_cxx "${_ws_sh}")
list(TRANSFORM _ws_cxx PREPEND ${_ws}/)
set(_ws_cxxopt -std=c++11 -ffreestanding -fno-exceptions -fno-rtti -fno-threadsafe-statics -fno-use-cxa-atexit
    -I${_ws}/firmware/src/wind/shim -I${_ws}/firmware/third_party/mutable)
set(_ws_c "")
foreach(_u wind_ctl wind_matrix wind_app wind_fx)
    list(APPEND _ws_c ${_ws}/firmware/src/wind/${_u}.c)
endforeach()
# fm1_add_core takes EXTRA_SOURCES relative to the glue folder
set(_ws_extra "")
foreach(_f IN LISTS _ws_c _ws_cxx)
    file(RELATIVE_PATH _r ${_ws_glue} ${_f})
    list(APPEND _ws_extra ${_r})
endforeach()
fm1_add_core(windsynth ${_ws_glue} SOURCE ${_ws} UNIT core_windsynth.c DESC core_windsynth_desc.c
             EXTRA_SOURCES ${_ws_extra}
             FAMILY plat LICENSE GPL-3.0-only
             GEN felucca_font.h
             VERSION ${_ws_ver}
             FLAGS -ffp-contract=off
             INCLUDES ${CMAKE_SOURCE_DIR}/core-glue/plat ${_ws}/firmware/src ${_ws}/firmware/src/app)
# after fm1_add_core: it sets its own options on the extra sources
set_property(SOURCE ${_ws_cxx} APPEND PROPERTY COMPILE_OPTIONS ${_ws_cxxopt})
set_property(SOURCE ${_ws_cxx} APPEND PROPERTY COMPILE_DEFINITIONS TEST)
fm1_add_rfm1(windsynth AUTHORS "Jeff Croft")
