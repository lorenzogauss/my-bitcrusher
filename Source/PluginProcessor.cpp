#include "PluginProcessor.h"
#include "PluginEditor.h"

MyBitCrusherAudioProcessor::MyBitCrusherAudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
#endif
       apvts(*this, nullptr, "Parameters", createParameterLayout())
{
}

MyBitCrusherAudioProcessor::~MyBitCrusherAudioProcessor() {}

juce::AudioProcessorValueTreeState::ParameterLayout MyBitCrusherAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back (std::make_unique<juce::AudioParameterInt> ("BITS", "Bits", 1, 24, 24));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("RATE", "Downsample", 1.0f, 50.0f, 1.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("MIX", "Mix", 0.0f, 1.0f, 1.0f));

    return { params.begin(), params.end() };
}

void MyBitCrusherAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    for (int i = 0; i < 2; ++i)
    {
        lastSamplePressed[i] = 0.0f;
        sampleCount[i] = 0.0f;
    }
}

void MyBitCrusherAudioProcessor::releaseResources() {}

void MyBitCrusherAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    float bits = *apvts.getRawParameterValue ("BITS");
    float rate = *apvts.getRawParameterValue ("RATE");
    float mix  = *apvts.getRawParameterValue ("MIX");

    float numberOfLevels = std::pow (2.0f, bits);

    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        if (channel >= 2) break; // Evita out-of-bounds sull'array stereo fisso

        auto* channelData = buffer.getWritePointer (channel);

        for (int sample = 0; sample < buffer.getNumSamples(); ++sample)
        {
            float drySample = channelData[sample];

            // --- A. DOWNSAMPLING ---
            sampleCount[channel] += 1.0f;
            if (sampleCount[channel] >= rate)
            {
                lastSamplePressed[channel] = drySample;
                sampleCount[channel] = 0.0f;
            }
            
            float wetSample = lastSamplePressed[channel];

            // --- B. BIT REDUCTION ---
            wetSample = (wetSample + 1.0f) * 0.5f;
            wetSample = std::round (wetSample * numberOfLevels) / numberOfLevels;
            wetSample = (wetSample * 2.0f) - 1.0f;

            // --- C. DRY / WET MIX ---
            channelData[sample] = (wetSample * mix) + (drySample * (1.0f - mix));
        }
    }
}

const juce::String MyBitCrusherAudioProcessor::getName() const { return JucePlugin_Name; }
bool MyBitCrusherAudioProcessor::acceptsMidi() const { return false; }
bool MyBitCrusherAudioProcessor::producesMidi() const { return false; }
bool MyBitCrusherAudioProcessor::isMidiEffect() const { return false; }
double MyBitCrusherAudioProcessor::getTailLengthSeconds() const { return 0.0; }
int MyBitCrusherAudioProcessor::getNumPrograms() { return 1; }
int MyBitCrusherAudioProcessor::getCurrentProgram() { return 0; }
void MyBitCrusherAudioProcessor::setCurrentProgram (int index) {}
const juce::String MyBitCrusherAudioProcessor::getProgramName (int index) { return {}; }
void MyBitCrusherAudioProcessor::changeProgramName (int index, const juce::String& newName) {}
bool MyBitCrusherAudioProcessor::hasEditor() const { return true; }
juce::AudioProcessorEditor* MyBitCrusherAudioProcessor::createEditor() { return new MyBitCrusherAudioProcessorEditor (*this); }

void MyBitCrusherAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void MyBitCrusherAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState.get() != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool MyBitCrusherAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    return layouts.getMainOutputChannelSet() == layouts.getMainInputChannelSet();
}
#endif

// --- LA FUNZIONE MANCANTE CHE CAUSAVA L'ERRORE SU XCODE ---
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MyBitCrusherAudioProcessor();
}
