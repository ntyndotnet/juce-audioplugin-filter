#include "Filter.h"

Filter::Filter()
{
    
}

Filter::~Filter()
{
    
}

void Filter::setIsHighpass(bool isHighpass)
{
    this->isHighpass = isHighpass;
}

void Filter::setCutoff(float frequency)
{
    this->frequency = frequency;
}

void Filter::setSampleRate(float sampleRate)
{
    this->sampleRate = sampleRate;
}

void Filter::process(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(buffer, midiMessages);

    const int numChannels{buffer.getNumChannels()};
    const int numSamples{buffer.getNumSamples()};

    filterBuffer.resize(numChannels, 0.0f);
    
    const float sign{this->isHighpass ? -1.0f : 1.0f};
    const float t{std::tanf(pi * this->frequency / this->sampleRate)};
    const float alpha{(t - 1.0f) / (t + 1.0f)};

    for (int channel = 0; channel < numChannels; ++channel) // go through each channel first
    {
        float* channelSamples{buffer.getWritePointer(channel)};

        for (int sampleIndex = 0; sampleIndex < numSamples; sampleIndex++) // then through each sample
        {
            const float inputSample{channelSamples[sampleIndex]};
            const float filteredSample{(alpha * inputSample) + filterBuffer[channel]};

            filterBuffer[channel] = inputSample - (alpha * filteredSample);

            const float filterOutput{0.5f * (inputSample + sign * filteredSample)};

            channelSamples[sampleIndex] = filterOutput;
        }
    } 
}
