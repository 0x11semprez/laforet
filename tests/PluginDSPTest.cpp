#include "laforetProcessor.h"
#include <catch2/catch_test_macros.hpp>

TEST_CASE("DSP processes non-zero samples", "[DSP]") {
    laforetProcessor processor;
    constexpr double sampleRate = 44100.0;
    constexpr int blockSize = 512;
    juce::MidiBuffer midi;
    juce::AudioBuffer<float> buffer(2, blockSize);

    buffer.clear();

    processor.prepareToPlay(sampleRate, blockSize);

    for (int i = 0; i < buffer.getNumChannels(); ++i) {
        for (int j = 0; j < blockSize; ++j) {
            buffer.setSample(i, j, 0.5f);
        }
    }

    auto* param = processor.apvts.getParameter("gain");
    param->setValueNotifyingHost(0.5f);

    processor.processBlock(buffer, midi);

    for (int i = 0; i < buffer.getNumChannels(); ++i) {
        for (int j = 0; j < blockSize; ++j) {
            REQUIRE(buffer.getSample(i, j) != 0.0f);
        }
    }
}

TEST_CASE("DSP silence in silence out", "[DSP]") {
    laforetProcessor processor;
    constexpr double sampleRate = 44100.0;
    constexpr int blockSize = 512;
    juce::MidiBuffer midi;
    juce::AudioBuffer<float> buffer(2, blockSize);

    buffer.clear();

    processor.prepareToPlay(sampleRate, blockSize);

    for (int channel = 0; channel < buffer.getNumChannels(); ++channel) {
        for (int sample = 0; sample < blockSize; ++sample) {
            buffer.setSample(channel, sample, 0.0f);
        }
    }

    auto* param = processor.apvts.getParameter("gain");
    param->setValueNotifyingHost(0.0f);

    processor.processBlock(buffer, midi);

    for (int channel = 0; channel < buffer.getNumChannels(); ++channel) {
        for (int sample = 0; sample < blockSize; ++sample) {
            REQUIRE(buffer.getSample(channel, sample) == 0.0f);
        }
    }
}

TEST_CASE() {
    laforetProcessor processor;
    constexpr double sampleRate = 44100.0;
    constexpr int blockSize = 512;
    juce::MidiBuffer midi;
    juce::AudioBuffer<float> buffer(2, blockSize);

    buffer.clear();

    processor.prepareToPlay(sampleRate, blockSize);

    for (int channel = 0; channel < buffer.getNumChannels(); ++channel) {
        for (int sample = 0; sample < blockSize; ++sample) {
            buffer.setSample(channel, sample, 0.0f);
        }
    }

    auto* param = processor.apvts.getParameter("gain");
    param->setValueNotifyingHost(0.0f);

    processor.processBlock(buffer, midi);

    for (int channel = 0; channel < buffer.getNumChannels(); ++channel) {
        for (int sample = 0; sample < blockSize; ++sample) {
            REQUIRE(buffer.getSample(channel, sample) == 0.0f);
        }
    }
}
