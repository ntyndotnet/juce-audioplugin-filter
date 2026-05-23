#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
AudioPluginAudioProcessorEditor::AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor& p,
                                                                  juce::AudioProcessorValueTreeState& apvts) :
    AudioProcessorEditor (&p),
    processorRef (p),
    frequencySliderAttachment{apvts, "frequency", frequencySlider},
    highpassButtonAttachment{apvts, "highpass", highpassButton}
{
    juce::ignoreUnused(processorRef);

    jassert(editorWidth != 0 && editorHeight != 0);
    setSize(editorWidth, editorHeight);

    frequencySlider.setSliderStyle(juce::Slider::SliderStyle::LinearVertical);
    frequencySlider.setTextBoxStyle(juce::Slider::TextEntryBoxPosition::TextBoxAbove, false, textBoxWidth, textBoxHeight);
    frequencySlider.setTextValueSuffix(" Hz");
    frequencySlider.setNumDecimalPlacesToDisplay(0);
    addAndMakeVisible(frequencySlider);

    highpassButton.setButtonText("highpass");
    highpassButton.setToggleState(true, juce::NotificationType::dontSendNotification);
    highpassButton.setClickingTogglesState(true);
    highpassButton.setColour(juce::TextButton::ColourIds::buttonOnColourId, juce::Colours::black);
    highpassButton.setColour(juce::TextButton::ColourIds::buttonColourId, juce::Colours::black);
    highpassButton.onClick = [this]()
    {
        const bool isHighpass{this->highpassButton.getToggleState()};
        this->highpassButton.setButtonText(isHighpass ? "highpass" : "lowpass");
    };
    addAndMakeVisible(highpassButton);
}

AudioPluginAudioProcessorEditor::~AudioPluginAudioProcessorEditor()
{
}

//==============================================================================
void AudioPluginAudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll(juce::Colours::darkgrey);

}

void AudioPluginAudioProcessorEditor::resized()
{
    frequencySlider.setBounds((this->getWidth() - sliderWidth) / 2, borderPadding,
                               sliderWidth, sliderHeight);
    highpassButton.setBounds((this->getWidth() - buttonWidth) / 2, (this->getHeight() - buttonHeight - borderPadding),
                              buttonWidth, buttonHeight);
}
