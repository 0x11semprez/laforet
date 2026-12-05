#include <catch2/catch_test_macros.hpp>

#include "PluginProcessor.h"

TEST_CASE("Here is for testing the name", "[metadata]")
{
    std::unique_ptr<AudioPluginAudioProcessor> testPlugin =
        std::make_unique<AudioPluginAudioProcessor>();
    REQUIRE(testPlugin->getName() == "laforet");
}
