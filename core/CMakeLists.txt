cmake_minimum_required(VERSION 3.16)
project(openrom VERSION 5.3.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Strictly opt-in crash reporting (Sentry). The DSN is baked in at build time;
# an empty default keeps local builds free of any network activity.
set(OPENROM_SENTRY_DSN "" CACHE STRING "Sentry DSN compiled into the build (empty disables crash reporting)")

include(FetchContent)
set(SENTRY_BACKEND "inproc" CACHE STRING "Sentry crash backend" FORCE)
set(SENTRY_BUILD_SHARED_LIBS OFF CACHE BOOL "Build sentry statically" FORCE)
set(SENTRY_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SENTRY_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SENTRY_BUILD_BENCHMARKS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
  sentry_native
  URL https://github.com/getsentry/sentry-native/archive/refs/tags/0.17.8.tar.gz
  URL_HASH SHA256=415c204da6d2cf83f9af2598eb4494e0370953678e2ff500a92548b1a2877c71
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
if(WIN32)
  # sentry-native picks its _WIN32_WINNT from CMAKE_SYSTEM_VERSION. Force the
  # Windows 7 SP1 target for the SDK itself even on newer build hosts.
  set(_OPENROM_SAVED_SYSTEM_VERSION "${CMAKE_SYSTEM_VERSION}")
  set(CMAKE_SYSTEM_VERSION "6.1")
endif()
FetchContent_MakeAvailable(sentry_native)
if(WIN32)
  set(CMAKE_SYSTEM_VERSION "${_OPENROM_SAVED_SYSTEM_VERSION}")
endif()

add_library(openrom SHARED
  src/hash.cpp
  src/detector.cpp
  src/modules.cpp
  src/rom_tools.cpp
  src/organize.cpp
  src/presets.cpp
  src/sync.cpp
  src/c_api.cpp
  src/process.cpp
  src/tools.cpp
  src/converter.cpp
  src/patcher.cpp
  src/patch_archive.cpp
  src/patch_builder.cpp
  src/checksum.cpp
  src/bz2_decompress.cpp
  src/zip.cpp
  src/compressor.cpp
  src/xml.cpp
  src/config.cpp
  src/mame_auditor.cpp
  src/renamer.cpp
  src/plugin.cpp
  src/watch_folder.cpp
  src/crash_reporting.cpp
  third_party/bz2/decompress.c
  third_party/bz2/bzlib.c
  third_party/bz2/compress.c
  third_party/bz2/blocksort.c
  third_party/bz2/huffman.c
  third_party/bz2/crctable.c
  third_party/bz2/randtable.c
  third_party/miniz/miniz.c
  third_party/miniz/miniz_tdef.c
  third_party/miniz/miniz_tinfl.c
  third_party/miniz/miniz_zip.c
)
target_include_directories(openrom
  PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}/include
  PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/third_party/miniz ${CMAKE_CURRENT_SOURCE_DIR}/third_party ${CMAKE_CURRENT_SOURCE_DIR}/third_party/bz2
)
target_compile_definitions(openrom PRIVATE OPENROM_CORE_BUILD OPENROM_WITH_SENTRY
  OPENROM_SENTRY_DSN="${OPENROM_SENTRY_DSN}")
target_link_libraries(openrom PRIVATE sentry::sentry)
set_target_properties(openrom PROPERTIES
  OUTPUT_NAME openrom
  VERSION ${PROJECT_VERSION}
  SOVERSION 1
)
if(WIN32)
  # Keep the shared library and CLI loadable on Windows 7 SP1.
  target_compile_definitions(openrom PRIVATE _WIN32_WINNT=0x0601 WINVER=0x0601)
  # The C++ unit tests exercise internal symbols, so the DLL must export them.
  set_target_properties(openrom PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
endif()
if(MSVC)
  target_compile_options(openrom PRIVATE /W4)
else()
  target_compile_options(openrom PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-Wall -Wextra -Wpedantic>)
endif()

# The CLI is deliberately not named "openrom" as a CMake target because the
# shared library owns that target name. It is always shipped as "openrom"
# ("openrom.exe" on Windows) so it can never collide with "OpenROM-GUI.exe".
add_executable(openrom-cli src/cli.cpp)
target_link_libraries(openrom-cli PRIVATE openrom)
set_target_properties(openrom-cli PROPERTIES OUTPUT_NAME openrom)
if(WIN32)
  target_compile_definitions(openrom-cli PRIVATE _WIN32_WINNT=0x0601 WINVER=0x0601)
endif()

# Resolve libopenrom.so from the binary's own directory so the standalone
# Core CLI archive runs wherever it is unpacked, and so the build tree path
# never leaks into a shipped binary.
if(UNIX AND NOT APPLE)
  set_target_properties(openrom-cli PROPERTIES
    BUILD_WITH_INSTALL_RPATH TRUE
    INSTALL_RPATH "$ORIGIN")
elseif(APPLE)
  # The core is shipped next to the executable inside the .app bundle, and the
  # CMake build-tree rpath (/Users/runner/...) must not leak into the binary.
  set_target_properties(openrom-cli PROPERTIES
    BUILD_WITH_INSTALL_RPATH TRUE
    INSTALL_RPATH "@executable_path")
endif()

option(OPENROM_BUILD_TESTS "Build OpenROM core tests" ON)
if(OPENROM_BUILD_TESTS)
  enable_testing()

  include(FetchContent)
  FetchContent_Declare(
    catch2_header
    URL https://github.com/catchorg/Catch2/releases/download/v2.13.10/catch.hpp
    URL_HASH SHA256=3725c0f0a75f376a5005dde31ead0feb8f7da7507644c201b814443de8355170
    DOWNLOAD_NO_EXTRACT TRUE
  )
  FetchContent_MakeAvailable(catch2_header)

  add_executable(openrom_core_tests
    tests/test_main.cpp
    tests/test_detector.cpp
    tests/test_nds_trim.cpp
    tests/test_organize.cpp
    tests/test_presets.cpp
    tests/test_sync.cpp
    tests/test_hasher.cpp
    tests/test_bin_merger.cpp
    tests/test_cue_generator.cpp
    tests/test_header_remover.cpp
    tests/test_argument_parsing.cpp
    tests/test_converter.cpp
    tests/test_patcher.cpp
    tests/test_patcher_upgrades.cpp
    tests/test_patch_builder.cpp
    tests/test_patch_archive.cpp
    tests/test_compressor.cpp
    tests/test_process.cpp
    tests/test_tools.cpp
    tests/test_c_api.cpp
    tests/test_mame_auditor.cpp
    tests/test_renamer.cpp
    tests/test_plugin.cpp
    tests/test_watch_folder.cpp
    tests/test_crash_reporting.cpp
    tests/test_phase3_c_api.cpp
    tests/test_phase2_c_api.cpp
  )
  if(WIN32)
    target_compile_definitions(openrom_core_tests PRIVATE _WIN32_WINNT=0x0601 WINVER=0x0601)
  endif()
  target_include_directories(openrom_core_tests PRIVATE ${catch2_header_SOURCE_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/src ${CMAKE_CURRENT_SOURCE_DIR}/third_party ${CMAKE_CURRENT_SOURCE_DIR}/third_party/bz2 ${CMAKE_CURRENT_SOURCE_DIR}/third_party/miniz)
  target_link_libraries(openrom_core_tests PRIVATE openrom)

  add_test(NAME cpp_unit COMMAND openrom_core_tests)
  add_test(NAME cli_help COMMAND openrom-cli --help)
  add_test(NAME cli_version COMMAND openrom-cli --version)
  add_test(NAME cli_detect COMMAND openrom-cli --detect ${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/smoke.iso)
  set_tests_properties(cli_detect PROPERTIES PASS_REGULAR_EXPRESSION "\"format\"[ ]*:[ ]*\"ISO\"")
  add_test(NAME cli_hash COMMAND openrom-cli --hash ${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/smoke.txt --json)
  set_tests_properties(cli_hash PROPERTIES PASS_REGULAR_EXPRESSION "CBF43926")
  add_test(NAME cli_patch_format COMMAND openrom-cli --patch-format game.bps)
  set_tests_properties(cli_patch_format PROPERTIES PASS_REGULAR_EXPRESSION "BPS")
  add_test(NAME cli_build_patch COMMAND openrom-cli --build-patch
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/smoke.txt
    ${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/smoke_modified.txt
    ${CMAKE_CURRENT_BINARY_DIR}/cli_build_patch.ips --format IPS)
  set_tests_properties(cli_build_patch PROPERTIES PASS_REGULAR_EXPRESSION "Built")
  add_test(NAME cli_simd_available COMMAND openrom-cli --simd-available)
  set_tests_properties(cli_simd_available PROPERTIES PASS_REGULAR_EXPRESSION "yes|no")
endif()
