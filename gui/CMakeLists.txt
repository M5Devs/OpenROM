cmake_minimum_required(VERSION 3.16)
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/../VERSION" OPENROM_APP_VERSION
     LIMIT_COUNT 1)
string(STRIP "${OPENROM_APP_VERSION}" OPENROM_APP_VERSION)
# Nightly builds append "-nightly.YYYYMMDD.N"; project() needs a numeric X.Y.Z.
string(REGEX MATCH "^[0-9]+\\.[0-9]+\\.[0-9]+" OPENROM_APP_VERSION_NUMERIC
       "${OPENROM_APP_VERSION}")
if(OPENROM_APP_VERSION_NUMERIC STREQUAL "")
  message(FATAL_ERROR "VERSION must start with numeric X.Y.Z, got '${OPENROM_APP_VERSION}'")
endif()
project(OpenROMQt VERSION "${OPENROM_APP_VERSION_NUMERIC}" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(OPENROM_QT_MAJOR "" CACHE STRING "Select Qt major version (5 or 6; empty auto-detects)")
set_property(CACHE OPENROM_QT_MAJOR PROPERTY STRINGS "" "5" "6")
find_package(QT NAMES Qt5 Qt6 REQUIRED COMPONENTS Widgets Network LinguistTools Test)
if(NOT OPENROM_QT_MAJOR STREQUAL "")
  if(NOT OPENROM_QT_MAJOR MATCHES "^[56]$")
    message(FATAL_ERROR "OPENROM_QT_MAJOR must be 5 or 6")
  endif()
  set(QT_VERSION_MAJOR "${OPENROM_QT_MAJOR}")
endif()
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Network LinguistTools Test)
find_package(Python3 REQUIRED COMPONENTS Interpreter)

set(OPENROM_BUILD_TESTS OFF)
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../core"
                 "${CMAKE_CURRENT_BINARY_DIR}/core" EXCLUDE_FROM_ALL)

set(OPENROM_QT_SOURCES
  src/main.cpp
  src/main_window.cpp
  src/main_window.h
  src/about_page.cpp
  src/about_page.h
  src/core_bridge.cpp
  src/core_bridge.h
  src/conversion_worker.cpp
  src/conversion_worker.h
  src/operation_worker.cpp
  src/operation_worker.h
  src/phase2_pages.cpp
  src/plugin_store.cpp
  src/plugin_store.h
  src/plugin_action_panel.cpp
  src/plugin_action_panel.h
  src/plugin_hub_page.cpp
  src/plugin_hub_page.h
  src/settings_page.cpp
  src/settings_page.h
  src/theme_engine.cpp
  src/theme_engine.h
  src/ui_icons.cpp
  src/ui_icons.h
  resources/openrom.qrc
)

add_executable(OpenROM-GUI WIN32 MACOSX_BUNDLE ${OPENROM_QT_SOURCES})
add_dependencies(OpenROM-GUI openrom-cli)
set_target_properties(OpenROM-GUI PROPERTIES
  MACOSX_BUNDLE_GUI_IDENTIFIER "io.github.M5Devs.OpenROM"
  MACOSX_BUNDLE_BUNDLE_NAME "OpenROM"
  MACOSX_BUNDLE_ICON_FILE "icon.icns"
)
if(APPLE)
  set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/../assets/icons/icon.icns"
    PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
  target_sources(OpenROM-GUI PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../assets/icons/icon.icns")
endif()
if(WIN32)
  configure_file("${CMAKE_CURRENT_SOURCE_DIR}/../assets/icons/icon.ico"
    "${CMAKE_CURRENT_BINARY_DIR}/openrom.ico" COPYONLY)
  configure_file("${CMAKE_CURRENT_SOURCE_DIR}/resources/openrom.rc.in"
    "${CMAKE_CURRENT_BINARY_DIR}/openrom.rc" @ONLY)
  target_sources(OpenROM-GUI PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/openrom.rc")
endif()
target_include_directories(OpenROM-GUI PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(OpenROM-GUI PRIVATE
  openrom
  Qt${QT_VERSION_MAJOR}::Widgets
  Qt${QT_VERSION_MAJOR}::Network
)
target_compile_definitions(OpenROM-GUI PRIVATE
  OPENROM_QT_VERSION="${OPENROM_APP_VERSION}"
)
if(WIN32)
  target_compile_definitions(OpenROM-GUI PRIVATE _WIN32_WINNT=0x0601 WINVER=0x0601)
endif()
if(MSVC)
  target_compile_options(OpenROM-GUI PRIVATE /W4)
else()
  target_compile_options(OpenROM-GUI PRIVATE -Wall -Wextra -Wpedantic)
endif()

set(OPENROM_LOCALES en ar de es fr it ja pt ru tr zh zh_TW)
set(OPENROM_QM_FILES)
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/i18n")
foreach(locale IN LISTS OPENROM_LOCALES)
  set(ts "${CMAKE_CURRENT_SOURCE_DIR}/i18n/openrom_${locale}.ts")
  set(qm "${CMAKE_CURRENT_BINARY_DIR}/i18n/openrom_${locale}.qm")
  add_custom_command(
    OUTPUT "${qm}"
    COMMAND $<TARGET_FILE:Qt${QT_VERSION_MAJOR}::lrelease> "${ts}" -qm "${qm}"
    DEPENDS "${ts}"
    VERBATIM
  )
  list(APPEND OPENROM_QM_FILES "${qm}")
endforeach()
add_custom_target(openrom-translations ALL DEPENDS ${OPENROM_QM_FILES})
add_dependencies(OpenROM-GUI openrom-translations)

install(TARGETS OpenROM-GUI
  BUNDLE DESTINATION .
  RUNTIME DESTINATION bin
)
if(APPLE)
  set_target_properties(OpenROM-GUI PROPERTIES
    INSTALL_RPATH "@executable_path/../Frameworks")
  install(TARGETS openrom LIBRARY DESTINATION OpenROM-GUI.app/Contents/Frameworks)
  install(FILES ${OPENROM_QM_FILES}
    DESTINATION OpenROM-GUI.app/Contents/Resources/i18n)
elseif(WIN32)
  install(TARGETS openrom RUNTIME DESTINATION bin)
  install(FILES ${OPENROM_QM_FILES} DESTINATION share/OpenROM/i18n)
elseif(UNIX)
  set_target_properties(OpenROM-GUI PROPERTIES INSTALL_RPATH "$ORIGIN")
  install(TARGETS openrom LIBRARY DESTINATION bin)
  install(FILES ${OPENROM_QM_FILES} DESTINATION share/OpenROM/i18n)
endif()

enable_testing()
add_executable(openrom-qt-tests tests/test_qt.cpp
  src/main_window.cpp src/main_window.h
  src/about_page.cpp src/about_page.h
  src/conversion_worker.cpp src/conversion_worker.h
  src/operation_worker.cpp src/operation_worker.h
  src/phase2_pages.cpp
  src/plugin_store.cpp
  src/plugin_store.h
  src/plugin_action_panel.cpp
  src/plugin_action_panel.h
  src/plugin_hub_page.cpp
  src/plugin_hub_page.h
  src/settings_page.cpp
  src/settings_page.h
  src/core_bridge.cpp src/core_bridge.h
  src/theme_engine.cpp src/theme_engine.h
  src/ui_icons.cpp src/ui_icons.h
  resources/openrom.qrc)
target_include_directories(openrom-qt-tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_link_libraries(openrom-qt-tests PRIVATE
  openrom
  Qt${QT_VERSION_MAJOR}::Widgets
  Qt${QT_VERSION_MAJOR}::Network
  Qt${QT_VERSION_MAJOR}::Test
)
target_compile_definitions(openrom-qt-tests PRIVATE
  OPENROM_REPO_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/.."
  OPENROM_TRANSLATION_CHECKER="${CMAKE_CURRENT_SOURCE_DIR}/../scripts/check_qt_translations.py"
  OPENROM_PYTHON="${Python3_EXECUTABLE}"
  OPENROM_QT_VERSION="${OPENROM_APP_VERSION}"
)
add_dependencies(openrom-qt-tests openrom-translations)
if(WIN32)
  target_compile_definitions(openrom-qt-tests PRIVATE _WIN32_WINNT=0x0601 WINVER=0x0601)
endif()
add_test(NAME openrom-qt-tests COMMAND openrom-qt-tests)
set_tests_properties(openrom-qt-tests PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
