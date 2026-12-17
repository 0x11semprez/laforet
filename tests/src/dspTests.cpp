#include <catch2/catch_test_macros.hpp>

#include "PluginProcessor.h"

TEST_CASE("Test DSP Basics", "[DSP]")
{
    AudioPluginAudioProcessor laforet;
    constexpr double sampleRate = 44100.0;
    constexpr int blockSize = 512;
    juce::MidiBuffer midi;
    juce::AudioBuffer<float> buffer(2, blockSize);

    buffer.clear();

    laforet.prepareToPlay(sampleRate, blockSize);

    for (int i = 0; i < buffer.getNumChannels(); ++i) {
        for (int j = 0; j < blockSize; ++j) {
            buffer.setSample(i, j, 0.5f);
        }
    }

    auto* param = laforet.apvts.getParameter("gain");
    param->setValueNotifyingHost(0.5f);

    laforet.processBlock(buffer, midi);

    for (int i = 0; i < buffer.getNumChannels(); ++i) {
        for (int j = 0; j < blockSize; ++j) {
            REQUIRE(buffer.getSample(i, j) != 0.0f);
        }
    }
}

TEST_CASE("Test DSP 0db", "[DSP]")
{
    AudioPluginAudioProcessor laforet;
    constexpr double samplerate = 44100.0;
    constexpr int blockSize = 512;
    juce::MidiBuffer midi;
    juce::AudioBuffer<float> buffer(2, blockSize);

    buffer.clear();

    laforet.prepareToPlay(samplerate, blockSize);

    for (int channel = 0; channel < buffer.getNumChannels(); ++channel) {
        for (int sample = 0; sample < blockSize; ++sample) {
            buffet.setSample(channel, sample, 0.0f);
        }
    }

    auto* param = laforet.apvts.getParameter("gain");
    param->setValueNotifyingHost(0.0f);

    laforet.processBlock(buffer, midi);

    for (int channels = 0; channels < buffer.getNumChannels(); ++channels) {
        for (int samples = 0; samples < blockSize; ++samples) {
            REQUIRE(buffer.getSample(channels, samples) == 0.0f)
        }
    }
}
