cmake_minimum_required(VERSION 3.25)

file(READ "${CMAKE_CURRENT_SOURCE_DIR}/VERSION" CURRENT_VERSION)
string(STRIP "${CURRENT_VERSION}" CURRENT_VERSION)

set(PROJECT_NAME "laforet")
set(PRODUCT_NAME "laforet")
set(COMPANY_NAME "semprez")
set(BUNDLE_ID "com.semprez.laforet")
set(FORMATS AU VST3 Standalone)

project(${PROJECT_NAME} VERSION ${CURRENT_VERSION})

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 9.0.6
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(JUCE)

FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.8.1
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(Catch2)

juce_add_plugin("${PROJECT_NAME}"
    COMPANY_NAME "${COMPANY_NAME}"
    BUNDLE_ID "${BUNDLE_ID}"
    COPY_PLUGIN_AFTER_BUILD TRUE
    PLUGIN_MANUFACTURER_CODE SMPZ
    PLUGIN_CODE Lfrt
    FORMATS ${FORMATS}
    PRODUCT_NAME "${PRODUCT_NAME}"
    NEEDS_WEB_BROWSER TRUE
    NEEDS_CURL FALSE)

file(GLOB_RECURSE EngineFiles CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/engine/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/engine/*.h")
file(GLOB_RECURSE GUIFiles CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/gui/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/gui/*.h")
file(GLOB_RECURSE ProcessFiles CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/pluginprocess/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/pluginprocess/*.h")

# SharedCode: full plugin code (GUI + engine + processor)
add_library(SharedCode INTERFACE)
target_sources(SharedCode INTERFACE
    ${EngineFiles}
    ${GUIFiles}
    ${ProcessFiles})
target_compile_definitions(SharedCode
    INTERFACE
    JUCE_WEB_BROWSER=1
    JUCE_USE_WIN_WEBVIEW2=1
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    CMAKE_BUILD_TYPE="${CMAKE_BUILD_TYPE}"
    VERSION="${CURRENT_VERSION}"
    PRODUCT_NAME_WITHOUT_VERSION="laforet"
    $<$<BOOL:${HAS_WEB_UI}>:HAS_WEB_UI_DATA=1>)
target_include_directories(SharedCode
    INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/engine
    ${CMAKE_CURRENT_SOURCE_DIR}/gui
    ${CMAKE_CURRENT_SOURCE_DIR}/pluginprocess)
target_link_libraries(SharedCode
    INTERFACE
    juce_audio_utils
    juce_audio_processors
    juce_dsp
    juce_gui_basics
    juce_gui_extra
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags)

# SharedCodeCore: processor + engine only (no GUI, no web browser)
add_library(SharedCodeCore INTERFACE)
target_sources(SharedCodeCore INTERFACE
    ${EngineFiles}
    ${ProcessFiles})
target_compile_definitions(SharedCodeCore
    INTERFACE
    JUCE_WEB_BROWSER=0
    JUCE_USE_WIN_WEBVIEW2=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
    CMAKE_BUILD_TYPE="${CMAKE_BUILD_TYPE}"
    VERSION="${CURRENT_VERSION}"
    PRODUCT_NAME_WITHOUT_VERSION="laforet")
target_include_directories(SharedCodeCore
    INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/engine
    ${CMAKE_CURRENT_SOURCE_DIR}/gui
    ${CMAKE_CURRENT_SOURCE_DIR}/pluginprocess)
target_link_libraries(SharedCodeCore
    INTERFACE
    juce_audio_utils
    juce_audio_processors
    juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags)

# Web UI binary data
set(WEB_UI_DIST_DIR "${CMAKE_CURRENT_SOURCE_DIR}/gui/web/dist")
set(HAS_WEB_UI FALSE)

if(EXISTS "${WEB_UI_DIST_DIR}/index.html")
    file(GLOB_RECURSE WebUIDistFiles CONFIGURE_DEPENDS "${WEB_UI_DIST_DIR}/*")
    juce_add_binary_data(WebUIData
        HEADER_NAME "WebUIData.h"
        NAMESPACE WebUIData
        SOURCES ${WebUIDistFiles})
    set(HAS_WEB_UI TRUE)
endif()

if(HAS_WEB_UI)
    target_link_libraries(SharedCode INTERFACE WebUIData)
endif()

target_link_libraries("${PROJECT_NAME}" PRIVATE SharedCode)

enable_testing()

add_executable(Tests tests/PluginBasicsTest.cpp tests/PluginDSPTest.cpp)
target_link_libraries(Tests PRIVATE Catch2::Catch2WithMain SharedCodeCore "${PROJECT_NAME}")

include(CTest)
include(Catch)
catch_discover_tests(Tests)

add_executable(Benchmarks benchmarks/PluginBenchmark.cpp)
target_link_libraries(Benchmarks PRIVATE Catch2::Catch2WithMain SharedCodeCore "${PROJECT_NAME}")
catch_discover_tests(Benchmarks)

set(ENV_FILE "${CMAKE_CURRENT_SOURCE_DIR}/.env")
file(WRITE "${ENV_FILE}" "PROJECT_NAME=${PROJECT_NAME}\n")
file(APPEND "${ENV_FILE}" "PRODUCT_NAME=${PRODUCT_NAME}\n")
file(APPEND "${ENV_FILE}" "VERSION=${CURRENT_VERSION}\n")
file(APPEND "${ENV_FILE}" "BUNDLE_ID=${BUNDLE_ID}\n")
