#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/catch_test_macros.hpp>

#include "PluginProcessor.h"

TEST_CASE("laforet processBlock benchmark", "[benchmark]")
{
    AudioPluginAudioProcessor processor;
    processor.prepareToPlay(44100.0, 512);

    juce::AudioBuffer<float> buffer(2, 512);
    juce::MidiBuffer midi;

    BENCHMARK("processBlock 512 samples")
    {
        processor.processBlock(buffer, midi);
        return buffer.getSample(0, 0);
    };
}
