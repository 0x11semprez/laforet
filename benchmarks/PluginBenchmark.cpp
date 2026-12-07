#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/catch_test_macros.hpp>

#include "PluginProcessor.h"

TEST_CASE("laforet processBlock benchmark", "[benchmark]")
{
    AudioPluginAudioProcessor processor1;
    AudioPluginAudioProcessor processor2;
    processor1.prepareToPlay(44100.0, 512);
    processor2.prepareToPlay(44100.0, 456);

    juce::AudioBuffer<float> buffer1(2, 512);
    juce::MidiBuffer midi;

    juce::AudioBuffer<float> buffer2(2, 456);

    BENCHMARK("processBlock 512 samples")
    {
        processor1.processBlock(buffer1, midi);
        return buffer1.getSample(0, 0);
    };

    BENCHMARK("processBlock 456 samples")
    {
        processor2.processBlock(buffer2, midi);
        return buffer2.getSample(0, 0);
    };
}
