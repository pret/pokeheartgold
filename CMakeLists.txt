cmake_minimum_required (VERSION 3.15)
set(CMAKE_TRY_COMPILE_TARGET_TYPE "STATIC_LIBRARY")
set(CMAKE_SHARED_LIBRARY_LINK_C_FLAGS "")
set(CMAKE_SHARED_LIBRARY_LINK_CXX_FLAGS "")
# Override the default system to cross-compile for ARM processors
set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR ARM)
project(PokeHeartGold)

enable_language(ASM)

if(APPLE)
    include_directories(/usr/local/include)
endif(APPLE)

# TODO: Create custom commands
SET(GAME_SRC_DIR ${CMAKE_SOURCE_DIR}/src/)
SET(GAME_ASM_DIR ${CMAKE_SOURCE_DIR}/asm/)
SET(LIBS_SRC_DIR ${CMAKE_SOURCE_DIR}/lib/)
SET(LIBS_ASM_DIR ${CMAKE_SOURCE_DIR}/lib/)
file(GLOB_RECURSE C_SOURCES_GAME "${GAME_SRC_DIR}/*.c")
# file(GLOB_RECURSE C_SOURCES_LIBS "${LIBS_SRC_DIR}/*.c")
# file(GLOB_RECURSE CXX_SOURCES_LIBS "${LIBS_SRC_DIR}/*.cpp")
file(GLOB_RECURSE ASM_SOURCES_GAME "${GAME_ASM_DIR}/*.s")
# file(GLOB_RECURSE ASM_SOURCES_LIBS "${LIBS_ASM_DIR}/*.s")
set(SOURCES ${C_SOURCES_GAME} ${ASM_SOURCES_GAME})

list(JOIN SOURCES "\n" sources_join)

foreach(SRC IN LISTS C_SOURCES_GAME C_SOURCES_LIBS)
    # add_custom_command(OUTPUT ${CMAKE_BUILD_DIR}/${SRC}.o)
endforeach()

add_executable(PokeHeartGold ${SOURCES})
target_include_directories(PokeHeartGold PUBLIC
    ${CMAKE_SOURCE_DIR}
    src
    include
    build
    build/heartgold.us
    build/files
    build/heartgold.us/files
    lib/include
    lib/spl/include
    ${CMAKE_SOURCE_DIR}/files
    ${CMAKE_SOURCE_DIR}/tools/metroskrew/lib/metroskrew/sdk/ds/2.0/sp2p3/msl/MSL_C/MSL_ARM/Include
    ${CMAKE_SOURCE_DIR}/tools/metroskrew/lib/metroskrew/sdk/ds/2.0/sp2p3/msl/MSL_C/MSL_Common_Embedded/Math/Include
    ${CMAKE_SOURCE_DIR}/tools/metroskrew/lib/metroskrew/sdk/ds/2.0/sp2p3/msl/MSL_C/MSL_Common/Include
    ${CMAKE_SOURCE_DIR}/tools/metroskrew/lib/metroskrew/sdk/ds/2.0/sp2p3/msl/MSL_C++/MSL_Common/Include
    ${CMAKE_SOURCE_DIR}/tools/metroskrew/lib/metroskrew/sdk/ds/2.0/sp2p3/msl/MSL_Extras/MSL_ARM/Include
    ${CMAKE_SOURCE_DIR}/tools/metroskrew/lib/metroskrew/sdk/ds/2.0/sp2p3/msl/MSL_Extras/MSL_Common/Include
    ${CMAKE_SOURCE_DIR}/tools/metroskrew/lib/metroskrew/sdk/ds/2.0/sp2p3/msl/MSL_Extras/MSL_Common/Include/sys
    ${CMAKE_SOURCE_DIR}/subprojects/NitroSDK-4.2.30001/include
    ${CMAKE_SOURCE_DIR}/build/heartgold.us/subprojects/NitroSDK-4.2.30001/gen
    ${CMAKE_SOURCE_DIR}/subprojects/NitroSystem-071126.1/include
    ${CMAKE_SOURCE_DIR}/subprojects/NitroWiFi-2.1.30003/include
    ${CMAKE_SOURCE_DIR}/subprojects/libvct-1.3.1/include
    ${CMAKE_SOURCE_DIR}/subprojects/NitroDWC-2.2.30008/include
    ${CMAKE_SOURCE_DIR}/subprojects/NitroDWC-2.2.30008/include/gs
    ${CMAKE_SOURCE_DIR}/subprojects/dsprot-1.23
    include/library)
target_compile_definitions(PokeHeartGold PUBLIC __CLION_IDE__ SDK_ARM9 SDK_CW SDK_CODE_ARM SDK_TS _NITRO __arm PLATFORM_INTRINSIC_FUNCTION_BIT_CLZ32=__builtin_clz wchar_t=__WCHAR_TYPE__ PM_KEEP_ASSERTS)
target_compile_options(PokeHeartGold PRIVATE -Wall -Wextra -pedantic -Wimplicit -Wno-sign-compare -Wno-unused-parameter -Wno-unused-variable -Wno-unused-but-set-variable -Wno-missing-field-initializers -Wno-endif-labels -fms-extensions -nostdinc -Wno-builtin-declaration-mismatch -Wno-implicit-int -Wno-multichar -Wno-address-of-packed-member -Wno-language-extension-token -mcpu=arm946e-s -include "global.h")
target_compile_features(PokeHeartGold PRIVATE c_std_99 cxx_std_98)

# add_subdirectory(tools)
