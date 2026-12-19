#include "laforetProcessor.h"
#include "laforetEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout laforetProcessor::createParameterLayout() {
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add(std::make_unique<juce::AudioParameterFloat>(juce::ParameterID{"gain", 1}, "Gain", -60.0f, 20.0f, 0.0f));
    return layout;
}

laforetProcessor::laforetProcessor()
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createParameterLayout()) {}

laforetProcessor::~laforetProcessor() = default;

void laforetProcessor::prepareToPlay(double /*sampleRate*/, int /*samplesPerBlock*/) {}

void laforetProcessor::releaseResources() {}

void laforetProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& /*midiMessages*/) {
    juce::ScopedNoDenormals noDenormals;

    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    float gainDb = apvts.getRawParameterValue("gain")->load();
    float gainLinear = juce::Decibels::decibelsToGain(gainDb);

    for (int channel = 0; channel < totalNumInputChannels; ++channel)
        buffer.applyGain(channel, 0, buffer.getNumSamples(), gainLinear);
}

bool laforetProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const {
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono() &&
        layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;

    return true;
}

juce::AudioProcessorEditor* laforetProcessor::createEditor() {
    return new laforetEditor(*this);
}

bool laforetProcessor::hasEditor() const {
    return true;
}

const juce::String laforetProcessor::getName() const {
    return JucePlugin_Name;
}

bool laforetProcessor::acceptsMidi() const {
    return false;
}
bool laforetProcessor::producesMidi() const {
    return false;
}
bool laforetProcessor::isMidiEffect() const {
    return false;
}
double laforetProcessor::getTailLengthSeconds() const {
    return 0.0;
}

int laforetProcessor::getNumPrograms() {
    return 1;
}
int laforetProcessor::getCurrentProgram() {
    return 0;
}
void laforetProcessor::setCurrentProgram(int /*index*/) {}
const juce::String laforetProcessor::getProgramName(int /*index*/) {
    return {};
}
void laforetProcessor::changeProgramName(int /*index*/, const juce::String& /*newName*/) {}

void laforetProcessor::getStateInformation(juce::MemoryBlock& destData) {
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void laforetProcessor::setStateInformation(const void* data, int sizeInBytes) {
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName(apvts.state.getType()))
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new laforetProcessor();
}
