#include "laforetProcessor.h"
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/catch_test_macros.hpp>

TEST_CASE("laforet processBlock benchmark", "[benchmark]") {
    laforetProcessor processor;
    juce::MidiBuffer midi;

    double sampleRate = 44100.0;

    juce::AudioBuffer<float> buffer64(2, 64);
    juce::AudioBuffer<float> buffer128(2, 128);
    juce::AudioBuffer<float> buffer256(2, 256);
    juce::AudioBuffer<float> buffer512(2, 512);
    juce::AudioBuffer<float> buffer1024(2, 1024);

    BENCHMARK("processBlock 1024 samples") {
        processor.prepareToPlay(sampleRate, 1024);
        processor.processBlock(buffer1024, midi);
        return buffer1024.getSample(0, 0);
    };

    BENCHMARK("processBlock 512 samples") {
        processor.prepareToPlay(sampleRate, 512);
        processor.processBlock(buffer512, midi);
        return buffer512.getSample(0, 0);
    };

    BENCHMARK("processBlock 256 samples") {
        processor.prepareToPlay(sampleRate, 256);
        processor.processBlock(buffer256, midi);
        return buffer256.getSample(0, 0);
    };

    BENCHMARK("processBlock 128 samples") {
        processor.prepareToPlay(sampleRate, 128);
        processor.processBlock(buffer128, midi);
        return buffer128.getSample(0, 0);
    };

    BENCHMARK("processBlock 64 samples") {
        processor.prepareToPlay(sampleRate, 64);
        processor.processBlock(buffer64, midi);
        return buffer64.getSample(0, 0);
    };
}
