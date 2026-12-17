#include <catch2/catch_test_macros.hpp>

#include "PluginProcessor.h"

TEST_CASE("Testing metadatas", "[metadatas]")
{
    std::unique_ptr<AudioPluginAudioProcessor> testPlugin =
        std::make_unique<AudioPluginAudioProcessor>();
    REQUIRE(testPlugin->getName() == "laforet");
    REQUIRE(testPlugin->acceptsMidi() == false);
    REQUIRE(testPlugin->producesMidi() == false);
    REQUIRE(testPlugin->isMidiEffect() == false);
    REQUIRE(testPlugin->hasEditor() == true);
}
