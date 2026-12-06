cmake_minimum_required(VERSION 3.16.0)
project(Tondeo LANGUAGES C CXX)

if (NOT ELEMENTS_ROOT)
   set(ELEMENTS_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/external/elements)
endif()

# Make sure ELEMENTS_ROOT is an absolute path to add to the CMake module path
get_filename_component(ELEMENTS_ROOT "${ELEMENTS_ROOT}" ABSOLUTE)
set (CMAKE_MODULE_PATH "${CMAKE_MODULE_PATH};${ELEMENTS_ROOT}/cmake")

# If we are building outside the project, you need to set ELEMENTS_ROOT:
if (NOT ELEMENTS_BUILD_EXAMPLES)
   include(ElementsConfigCommon)
   set(ELEMENTS_BUILD_EXAMPLES OFF)
   add_subdirectory(${ELEMENTS_ROOT} elements)
endif()

set(ELEMENTS_APP_PROJECT "Tondeo")
set(ELEMENTS_APP_TITLE "Tondeo")
set(ELEMENTS_APP_COPYRIGHT "Copyright (c) 2026 Joshua Gilgallon")
set(ELEMENTS_APP_ID "com.joshuagilgallon.tondeo")
set(ELEMENTS_APP_VERSION "1.0")

set(ELEMENTS_APP_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp)

set(TONDEO_RESOURCES ${CMAKE_CURRENT_SOURCE_DIR}/resources)

set(FONT_NAME "Manrope") # gets inserted into dirs below, so structure of /fonts needs to be consistent

file(GLOB ELEMENTS_FONTS
   CONFIGURE_DEPENDS
   "${TONDEO_RESOURCES}/fonts/${FONT_NAME}/${FONT_NAME}-*.ttf"
)

if(NOT ELEMENTS_FONTS)
   message(FATAL_ERROR "No fonts found for ${FONT_NAME}")
endif()

message(STATUS "Fonts: ${ELEMENTS_FONTS}")

# ALTERNATIVE HARDCODED WAY:
# set(ELEMENTS_FONTS
#    ${TONDEO_RESOURCES}/fonts/${FONT_NAME}/${FONT_NAME}-Regular.ttf
#    ${TONDEO_RESOURCES}/fonts/${FONT_NAME}/${FONT_NAME}-SemiBold.ttf
#    ${TONDEO_RESOURCES}/fonts/${FONT_NAME}/${FONT_NAME}-Bold.ttf
# )

# --- IMAGES/OTHER RESOURCES ---

file (GLOB_RECURSE ELEMENTS_APP_RESOURCES # GLOB_RESURSE because it now looks thru subfolders
   CONFIGURE_DEPENDS
   "${TONDEO_RESOURCES}/images/*.png"
)

# Don't check if it's empty and crash like fonts, because there doesn't have to be resources.

message(STATUS "Resources: ${ELEMENTS_APP_RESOURCES}")

include(AppIcon)
include(ElementsConfigApp)
