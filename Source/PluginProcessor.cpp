#include "PluginProcessor.h"
#include "PluginEditor.h"

ColdAudioProcessor::ColdAudioProcessor()
    : AudioProcessor (BusesProperties()
                      .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "Parameters", createParameterLayout())
{
}

ColdAudioProcessor::~ColdAudioProcessor() {}

juce::AudioProcessorValueTreeState::ParameterLayout ColdAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        "roomSize", "Room Size", juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.55f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        "damping", "Damping", juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.45f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        "width", "Width", juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.85f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        "mix", "Mix", juce::NormalisableRange<float> (0.0f, 1.0f, 0.01f), 0.35f));

    return { params.begin(), params.end() };
}

const juce::String ColdAudioProcessor::getName() const { return "Cold"; }
bool ColdAudioProcessor::acceptsMidi() const { return false; }
bool ColdAudioProcessor::producesMidi() const { return false; }
bool ColdAudioProcessor::isMidiEffect() const { return false; }
double ColdAudioProcessor::getTailLengthSeconds() const { return 2.5; }

int ColdAudioProcessor::getNumPrograms() { return 1; }
int ColdAudioProcessor::getCurrentProgram() { return 0; }
void ColdAudioProcessor::setCurrentProgram (int) {}
const juce::String ColdAudioProcessor::getProgramName (int) { return {}; }
void ColdAudioProcessor::changeProgramName (int, const juce::String&) {}

void ColdAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32> (samplesPerBlock);
    spec.numChannels = static_cast<juce::uint32> (getTotalNumOutputChannels());
    reverb.prepare (spec);
}

void ColdAudioProcessor::releaseResources()
{
    reverb.reset();
}

bool ColdAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;

    return true;
}

void ColdAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    float wet = *apvts.getRawParameterValue ("mix");
    reverbParams.roomSize   = *apvts.getRawParameterValue ("roomSize");
    reverbParams.damping    = *apvts.getRawParameterValue ("damping");
    reverbParams.width      = *apvts.getRawParameterValue ("width");
    reverbParams.wetLevel   = wet;
    reverbParams.dryLevel   = 1.0f - wet;
    reverbParams.freezeMode = 0.0f;

    reverb.setParameters (reverbParams);

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);
    reverb.process (context);
}

bool ColdAudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* ColdAudioProcessor::createEditor()
{
    return new ColdAudioProcessorEditor (*this);
}

void ColdAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void ColdAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new ColdAudioProcessor();
}
