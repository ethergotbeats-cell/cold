#include "PluginProcessor.h"
#include "PluginEditor.h"

ColdAudioProcessorEditor::ColdAudioProcessorEditor (ColdAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setupSlider (roomSizeSlider, roomSizeLabel, "ROOM SIZE");
    setupSlider (dampingSlider,  dampingLabel,  "DAMPING");
    setupSlider (widthSlider,    widthLabel,    "WIDTH");
    setupSlider (mixSlider,      mixLabel,      "MIX");

    roomSizeAttachment = std::make_unique<SliderAttachment> (audioProcessor.apvts, "roomSize", roomSizeSlider);
    dampingAttachment  = std::make_unique<SliderAttachment> (audioProcessor.apvts, "damping",  dampingSlider);
    widthAttachment    = std::make_unique<SliderAttachment> (audioProcessor.apvts, "width",    widthSlider);
    mixAttachment      = std::make_unique<SliderAttachment> (audioProcessor.apvts, "mix",      mixSlider);

    // Explicit non-zero size so the AU window always displays in DAWs
    setSize (480, 260);
    setResizable (false, false);
}

ColdAudioProcessorEditor::~ColdAudioProcessorEditor() {}

void ColdAudioProcessorEditor::setupSlider (juce::Slider& slider, juce::Label& label, const juce::String& text)
{
    slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 20);
    slider.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour::fromRGB (110, 190, 255));
    slider.setColour (juce::Slider::thumbColourId, juce::Colours::white);
    slider.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (slider);

    label.setText (text, juce::dontSendNotification);
    label.setJustificationType (juce::Justification::centred);
    label.setFont (juce::FontOptions (12.0f, juce::Font::bold));
    label.setColour (juce::Label::textColourId, juce::Colour::fromRGB (190, 215, 235));
    addAndMakeVisible (label);
}

void ColdAudioProcessorEditor::paint (juce::Graphics& g)
{
    juce::ColourGradient bg (juce::Colour::fromRGB (16, 26, 38), 0, 0,
                             juce::Colour::fromRGB (9, 15, 24), 0, static_cast<float> (getHeight()), false);
    g.setGradientFill (bg);
    g.fillAll();

    g.setColour (juce::Colour::fromRGB (45, 70, 96));
    g.drawRoundedRectangle (getLocalBounds().toFloat().reduced (10.0f), 10.0f, 1.5f);

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (28.0f, juce::Font::bold));
    g.drawText ("COLD", 0, 24, getWidth(), 36, juce::Justification::centred);

    g.setColour (juce::Colour::fromRGB (130, 175, 215));
    g.setFont (juce::FontOptions (12.0f));
    g.drawText ("AUDIO UNIT REVERB", 0, 56, getWidth(), 18, juce::Justification::centred);
}

void ColdAudioProcessorEditor::resized()
{
    const int margin = 24;
    const int knobWidth = (getWidth() - margin * 2) / 4;
    const int labelY = 98;
    const int knobY = 118;
    const int knobHeight = 112;

    roomSizeLabel.setBounds (margin + knobWidth * 0, labelY, knobWidth, 18);
    dampingLabel.setBounds  (margin + knobWidth * 1, labelY, knobWidth, 18);
    widthLabel.setBounds    (margin + knobWidth * 2, labelY, knobWidth, 18);
    mixLabel.setBounds      (margin + knobWidth * 3, labelY, knobWidth, 18);

    roomSizeSlider.setBounds (margin + knobWidth * 0, knobY, knobWidth, knobHeight);
    dampingSlider.setBounds  (margin + knobWidth * 1, knobY, knobWidth, knobHeight);
    widthSlider.setBounds    (margin + knobWidth * 2, knobY, knobWidth, knobHeight);
    mixSlider.setBounds      (margin + knobWidth * 3, knobY, knobWidth, knobHeight);
}
