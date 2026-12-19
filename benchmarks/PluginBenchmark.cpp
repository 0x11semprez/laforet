#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include "laforetProcessor.h"

TEST_CASE("laforet processBlock benchmark", "[benchmark]")
{
    laforetProcessor processor;
    processor.prepareToPlay(44100.0, 512);

    juce::AudioBuffer<float> buffer(2, 512);
    juce::MidiBuffer midi;

    BENCHMARK("processBlock 512 samples")
    {
        processor.processBlock(buffer, midi);
        return buffer.getSample(0, 0);
    };
}
