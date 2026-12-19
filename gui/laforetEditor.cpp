#include "laforetEditor.h"
#include "laforetProcessor.h"

#if HAS_WEB_UI_DATA
#include "WebUIData.h"
#endif

static const char* getMimeForExtension(const juce::String& extension)
{
    static const std::unordered_map<juce::String, const char*> mimeMap = {
        {"html", "text/html"},        {"htm", "text/html"},
        {"js", "text/javascript"},    {"css", "text/css"},
        {"json", "application/json"}, {"png", "image/png"},
        {"jpg", "image/jpeg"},        {"jpeg", "image/jpeg"},
        {"svg", "image/svg+xml"},     {"ico", "image/vnd.microsoft.icon"},
        {"woff2", "font/woff2"},      {"woff", "font/woff"},
        {"ttf", "font/ttf"},          {"txt", "text/plain"},
        {"map", "application/json"},
    };

    if (const auto it = mimeMap.find(extension.toLowerCase()); it != mimeMap.end())
        return it->second;

    return "application/octet-stream";
}

static juce::String getExtension(const juce::String& filename)
{
    return filename.fromLastOccurrenceOf(".", false, false);
}

#if JUCE_ANDROID
static const juce::String localDevServerAddress = "http://10.0.2.2:5173/";
#else
static const juce::String localDevServerAddress = "http://localhost:5173/";
#endif

juce::AudioProcessorEditor* laforetProcessor::createEditor() {
    return new laforetEditor(*this);
}

bool SinglePageBrowser::pageAboutToLoad(const juce::String& newURL)
{
    return newURL == localDevServerAddress || newURL == getResourceProviderRoot();
}

laforetEditor::laforetEditor(laforetProcessor& p)
    : AudioProcessorEditor(&p),
      processorRef(p),
      gainAttachment(*processorRef.apvts.getParameter("gain"), gainSliderRelay,
                     processorRef.apvts.undoManager)
{
    addAndMakeVisible(webComponent);

#if HAS_WEB_UI_DATA
    webComponent.goToURL(juce::WebBrowserComponent::getResourceProviderRoot());
#else
    webComponent.goToURL(localDevServerAddress);
#endif

    setSize(400, 300);
}

laforetEditor::~laforetEditor() = default;

void laforetEditor::paint(juce::Graphics&) {}

void laforetEditor::resized()
{
    webComponent.setBounds(getLocalBounds());
}

std::optional<juce::WebBrowserComponent::Resource> laforetEditor::getResource(
    const juce::String& url)
{
    const auto urlToRetrieve =
        url == "/" ? juce::String{"index.html"} : url.fromFirstOccurrenceOf("/", false, false);

#if HAS_WEB_UI_DATA
    for (int i = 0; i < WebUIData::namedResourceListSize; ++i)
    {
        if (juce::String(WebUIData::originalFilenames[i]) == urlToRetrieve ||
            juce::String(WebUIData::originalFilenames[i]) ==
                urlToRetrieve.fromLastOccurrenceOf("/", false, false))
        {
            int size = 0;
            const auto* data = WebUIData::getNamedResource(WebUIData::namedResourceList[i], size);

            if (data != nullptr)
            {
                std::vector<std::byte> bytes(reinterpret_cast<const std::byte*>(data),
                                             reinterpret_cast<const std::byte*>(data) + size);
                auto mime = getMimeForExtension(getExtension(WebUIData::originalFilenames[i]));
                return juce::WebBrowserComponent::Resource{std::move(bytes), juce::String{mime}};
            }
        }
    }
#endif

    return std::nullopt;
}
