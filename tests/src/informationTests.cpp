#include <../../cmake-build/_deps/catch2-src/src/catch2/catch_test_macros.hpp>
#include <../../src/PluginProcessor.cpp>

TEST_CASE("Here is for testing the name", "[metadata]")
{
    std::unique_ptr<AudioPluginAudioProcessor> testPlugin =
        std::make_unique<AudioPluginAudioProcessor>();
    REQUIRE(testPlugin->getName(), "laforet");
};
