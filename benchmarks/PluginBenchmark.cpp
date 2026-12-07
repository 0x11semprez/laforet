#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/catch_test_macros.hpp>
#include <vector>

#include "PluginProcessor.h"

TEST_CASE("laforet processBlock benchmark", "[benchmark]")
{
    AudioPluginAudioProcessor processor;
    juce::MidiBuffer midi;

    double sampleRate = 44000;
    std::vector<int> number{64, 128, 256, 512, 1024};

    juce::AudioBuffer<float> buffer1(2, 64);
    juce::AudioBuffer<float> buffer2(2, 128);
    juce::AudioBuffer<float> buffer3(2, 256);
    juce::AudioBuffer<float> buffer4(2, 512);
    juce::AudioBuffer<float> buffer5(2, 1024);

    BENCHMARK("processBlock 1024 samples")
    {
        processor.prepareToPlay(sampleRate, 1024);
        processor.processBlock(buffer5, midi);
        return buffer5.getSample(0, 0);
    };

    BENCHMARK("processBlock 512 samples")
    {
        processor.prepareToPlay(sampleRate, 512);
        processor.processBlock(buffer4, midi);
        return buffer4.getSample(0, 0);
    };

    BENCHMARK("processBlock 256 samples")
    {
        processor.prepareToPlay(sampleRate, 256);
        processor.processBlock(buffer3, midi);
        return buffer3.getSample(0, 0);
    };

    BENCHMARK("processBlock 128 samples")
    {
        processor.prepareToPlay(sampleRate, 128);
        processor.processBlock(buffer2, midi);
        return buffer2.getSample(0, 0);
    };

    BENCHMARK("processBlock 64 samples")
    {
        processor.prepareToPlay(sampleRate, 64);
        processor.processBlock(buffer1, midi);
        return buffer1.getSample(0, 0);
    };
}
