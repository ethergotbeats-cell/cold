#pragma once

#include "PluginProcessor.h"

class ColdAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit ColdAudioProcessorEditor (ColdAudioProcessor&);
    ~ColdAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    ColdAudioProcessor& audioProcessor;

    juce::Slider roomSizeSlider, dampingSlider, widthSlider, mixSlider;
    juce::Label  roomSizeLabel,  dampingLabel,  widthLabel,  mixLabel;

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<SliderAttachment> roomSizeAttachment, dampingAttachment, widthAttachment, mixAttachment;

    void setupSlider (juce::Slider& slider, juce::Label& label, const juce::String& text);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ColdAudioProcessorEditor)
};
