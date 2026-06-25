#include "PluginProcessor.h"
#include "PluginEditor.h"

MyBitCrusherAudioProcessorEditor::MyBitCrusherAudioProcessorEditor (MyBitCrusherAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    auto setupRotarySlider = [this](juce::Slider& slider)
    {
        slider.setSliderStyle (juce::Slider::SliderStyle::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 60, 20);
        addAndMakeVisible (slider);
    };

    setupRotarySlider (bitsSlider);
    setupRotarySlider (rateSlider);
    setupRotarySlider (mixSlider);

    bitsAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "BITS", bitsSlider);
    rateAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "RATE", rateSlider);
    mixAttachment  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "MIX",  mixSlider);

    setSize (450, 200);
}

MyBitCrusherAudioProcessorEditor::~MyBitCrusherAudioProcessorEditor() {}

void MyBitCrusherAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colours::darkgrey.darker (0.5f));
    
    g.setColour (juce::Colours::white);
    g.setFont (16.0f);

    g.drawText ("Bits", 0, 20, 150, 20, juce::Justification::centred, true);
    g.drawText ("Downsample", 150, 20, 150, 20, juce::Justification::centred, true);
    g.drawText ("Dry / Wet", 300, 20, 150, 20, juce::Justification::centred, true);
}


void MyBitCrusherAudioProcessorEditor::resized()
{
    auto sliderWidth = 150;
    auto sliderHeight = 120;
    auto yPosition = 50;

    bitsSlider.setBounds (0,   yPosition, sliderWidth, sliderHeight);
    rateSlider.setBounds (150, yPosition, sliderWidth, sliderHeight);
    mixSlider.setBounds  (300, yPosition, sliderWidth, sliderHeight);
}
