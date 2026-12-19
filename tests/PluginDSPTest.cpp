#include "laforetProcessor.h"
#include <catch2/catch_approx.hpp>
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
            REQUIRE(buffer.getSample(i, j) != Catch::Approx(0.0f));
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
            REQUIRE(buffer.getSample(channel, sample) == Catch::Approx(0.0f));
        }
    }
}

TEST_CASE("Buffer silence stays silence after processing", "[DSP]") {
    laforetProcessor processor;
    constexpr double sampleRate = 44100.0;
    constexpr int blockSize = 512;
    juce::MidiBuffer midi;
    juce::AudioBuffer<float> buffer(2, blockSize);

    buffer.clear();
    processor.prepareToPlay(sampleRate, blockSize);

    auto* param = processor.apvts.getParameter("gain");
    param->setValueNotifyingHost(1.0f);

    processor.processBlock(buffer, midi);

    for (int channel = 0; channel < buffer.getNumChannels(); ++channel) {
        for (int sample = 0; sample < blockSize; ++sample) {
            REQUIRE(buffer.getSample(channel, sample) == Catch::Approx(0.0f));
        }
    }
}

TEST_CASE("Mono layout supported", "[DSP]") {
    laforetProcessor processor;
    juce::AudioProcessor::BusesLayout mono;
    mono.inputBuses.add(juce::AudioChannelSet::mono());
    mono.outputBuses.add(juce::AudioChannelSet::mono());
    REQUIRE(processor.isBusesLayoutSupported(mono));
}

TEST_CASE("Stereo layout supported", "[DSP]") {
    laforetProcessor processor;
    juce::AudioProcessor::BusesLayout stereo;
    stereo.inputBuses.add(juce::AudioChannelSet::stereo());
    stereo.outputBuses.add(juce::AudioChannelSet::stereo());
    REQUIRE(processor.isBusesLayoutSupported(stereo));
}

TEST_CASE("Unsupported layout rejected", "[DSP]") {
    laforetProcessor processor;
    juce::AudioProcessor::BusesLayout surround;
    surround.inputBuses.add(juce::AudioChannelSet::create5point1());
    surround.outputBuses.add(juce::AudioChannelSet::create5point1());
    REQUIRE_FALSE(processor.isBusesLayoutSupported(surround));
}
