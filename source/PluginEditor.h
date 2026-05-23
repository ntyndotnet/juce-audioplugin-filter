#pragma once

#include "PluginProcessor.h"

//==============================================================================
class AudioPluginAudioProcessorEditor final : public juce::AudioProcessorEditor
{
public:
    explicit AudioPluginAudioProcessorEditor (AudioPluginAudioProcessor&, juce::AudioProcessorValueTreeState&);
    ~AudioPluginAudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    AudioPluginAudioProcessor& processorRef;
    //==============================================================================
    juce::Slider frequencySlider{};
    juce::AudioProcessorValueTreeState::SliderAttachment frequencySliderAttachment;

    static constexpr int sliderWidth{80};
    static constexpr int sliderHeight{320};
    static constexpr int textBoxWidth{80};
    static constexpr int textBoxHeight{40};

    juce::TextButton highpassButton{};
    juce::AudioProcessorValueTreeState::ButtonAttachment highpassButtonAttachment;

    static constexpr int buttonWidth{80};
    static constexpr int buttonHeight{40};

    static constexpr int borderPadding{40};

    static constexpr int editorWidth{240};
    static constexpr int editorHeight{480};

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AudioPluginAudioProcessorEditor)
};
