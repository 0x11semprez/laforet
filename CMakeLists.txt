cmake_minimum_required(VERSION 3.22)
project(laforet VERSION 0.0.1)

# Generate compile_commands.json so clangd knows the JUCE include paths and flags.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(JUCE CONFIG REQUIRED)

juce_add_plugin(laforet
    PLUGIN_MANUFACTURER_CODE SMPZ
    PLUGIN_CODE Lfrt
    FORMATS AU VST3 Standalone
    PRODUCT_NAME "laforet"
    NEEDS_WEB_BROWSER FALSE
    NEEDS_CURL FALSE
)


target_sources(laforet
    PRIVATE
        src/PluginEditor.cpp
        src/PluginProcessor.cpp)


target_compile_definitions(laforet
    PUBLIC
        JUCE_VST3_CAN_REPLACE_VST2=0
)


target_link_libraries(laforet
    PRIVATE
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags)

include(FetchContent)

fetchcontent_declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1
)

fetchcontent_makeavailable(Catch2)

add_executable(tests ./tests/src/informationTests.cpp)
target_link_libraries(tests
    PRIVATE
        Catch2::Catch2WithMain
        laforet
        juce::juce_audio_utils)
