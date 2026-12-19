#include "laforetProcessor.h"
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

TEST_CASE("laforet processor instantiates", "[basics]") {
    laforetProcessor processor;
    REQUIRE(processor.getName() == juce::String(JucePlugin_Name));
}

TEST_CASE("laforet processor accepts stereo", "[basics]") {
    laforetProcessor processor;
    auto layout = processor.getBusesLayout();
    REQUIRE(layout.getMainInputChannelSet() == juce::AudioChannelSet::stereo());
    REQUIRE(layout.getMainOutputChannelSet() == juce::AudioChannelSet::stereo());
}

TEST_CASE("laforet processor has editor", "[basics]") {
    laforetProcessor processor;
    REQUIRE(processor.hasEditor());
}

TEST_CASE("laforet processor has gain parameter", "[basics]") {
    laforetProcessor processor;
    auto* param = processor.apvts.getParameter("gain");
    REQUIRE(param != nullptr);
    REQUIRE(param->getName(50) == juce::String("Gain"));
}

TEST_CASE("laforet processor saves and restores state", "[basics]") {
    laforetProcessor processor;
    processor.apvts.getParameter("gain")->setValueNotifyingHost(0.5f);

    juce::MemoryBlock stateData;
    processor.getStateInformation(stateData);

    laforetProcessor processor2;
    processor2.setStateInformation(stateData.getData(), static_cast<int>(stateData.getSize()));

    REQUIRE(processor2.apvts.getParameter("gain")->getValue() == Catch::Approx(0.5f));
}

TEST_CASE("getNumPrograms returns 1", "[basics]") {
    laforetProcessor processor;
    REQUIRE(processor.getNumPrograms() == 1);
}

TEST_CASE("getCurrentProgram returns 0", "[basics]") {
    laforetProcessor processor;
    REQUIRE(processor.getCurrentProgram() == 0);
}

TEST_CASE("gain parameter exists in apvts", "[parameter]") {
    laforetProcessor processor;
    auto* param = processor.apvts.getParameter("gain");
    REQUIRE(param != nullptr);
}

TEST_CASE("gain parameter range is -60 to 20 with default 0", "[parameter]") {
    laforetProcessor processor;
    auto* param = dynamic_cast<juce::AudioParameterFloat*>(processor.apvts.getParameter("gain"));
    REQUIRE(param != nullptr);

    auto range = param->getNormalisableRange();
    REQUIRE(range.start == Catch::Approx(-60.0f));
    REQUIRE(range.end == Catch::Approx(20.0f));

    float rawDefault = processor.apvts.getRawParameterValue("gain")->load();
    REQUIRE(rawDefault == Catch::Approx(0.0f));
}
