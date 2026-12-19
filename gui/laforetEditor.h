#pragma once

#include "laforetProcessor.h"

struct SinglePageBrowser : juce::WebBrowserComponent
{
    using WebBrowserComponent::WebBrowserComponent;
    bool pageAboutToLoad(const juce::String& newURL) override;
};

class laforetEditor : public juce::AudioProcessorEditor
{
public:
    explicit laforetEditor(laforetProcessor&);
    ~laforetEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

    int getControlParameterIndex(juce::Component&) override
    {
        return controlParameterIndexReceiver.getControlParameterIndex();
    }

private:
    std::optional<juce::WebBrowserComponent::Resource> getResource(const juce::String& url);

    laforetProcessor& processorRef;

    juce::WebSliderRelay gainSliderRelay{"gainSlider"};
    juce::WebControlParameterIndexReceiver controlParameterIndexReceiver;

    SinglePageBrowser webComponent{
        juce::WebBrowserComponent::Options{}
            .withBackend(juce::WebBrowserComponent::Options::Backend::webview2)
            .withWinWebView2Options(
                juce::WebBrowserComponent::Options::WinWebView2{}.withUserDataFolder(
                    juce::File::getSpecialLocation(juce::File::SpecialLocationType::tempDirectory)))
            .withNativeIntegrationEnabled()
            .withOptionsFrom(gainSliderRelay)
            .withOptionsFrom(controlParameterIndexReceiver)
            .withResourceProvider([this](const auto& url) { return getResource(url); },
                                  juce::URL{"http://localhost:5173"}.getOrigin())};

    juce::WebSliderParameterAttachment gainAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(laforetEditor)
};
