#pragma once

#include <vector>
#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_core/juce_core.h>

class Filter
{
public:
    Filter();
    ~Filter();
    
    void setIsHighpass(bool);
    void setCutoff(float);
    void setSampleRate(float);
    void process(juce::AudioBuffer<float>&, juce::MidiBuffer&);

    static constexpr float pi{juce::MathConstants<float>::pi};

private:
    bool isHighpass{};
    float frequency{};
    float sampleRate{};
    std::vector<float> filterBuffer{};
};