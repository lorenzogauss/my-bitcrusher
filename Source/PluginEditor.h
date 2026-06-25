#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class MyBitCrusherAudioProcessorEditor  : public juce::AudioProcessorEditor
{
public:
    MyBitCrusherAudioProcessorEditor (MyBitCrusherAudioProcessor&);
    ~MyBitCrusherAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    juce::Slider bitsSlider;
    juce::Slider rateSlider;
    juce::Slider mixSlider;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> bitsAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> rateAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> mixAttachment;

    MyBitCrusherAudioProcessor& audioProcessor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MyBitCrusherAudioProcessorEditor)
};
