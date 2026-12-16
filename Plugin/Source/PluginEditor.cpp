#include "PluginProcessor.h"
#include "PluginEditor.h"


VocalSynthEditor::VocalSynthEditor (VocalSynthProcessor& processor_, juce::AudioProcessorValueTreeState& apvts_)
    : AudioProcessorEditor (&processor_), audioProcessor (processor_), apvts(apvts_)
{
    setSize (400, 300);
    setResizable(true, false);

    // Sliders
    addAndMakeVisible(gainSlider);
    addAndMakeVisible(formant1Slider);
    addAndMakeVisible(formant2Slider);
    addAndMakeVisible(formant3Slider);

    gainSlider.setRange(50, 5000);
    formant1Slider.setRange(250, 2500);
    formant2Slider.setRange(250, 2500);
    formant3Slider.setRange(250, 2500);

    gainAttachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(apvts, ParamID::gain.getParamID(), gainSlider));
    formant1Attachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(apvts, ParamID::f1.getParamID(), formant1Slider));
    formant2Attachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(apvts, ParamID::f2.getParamID(), formant2Slider));
    formant3Attachment.reset(new juce::AudioProcessorValueTreeState::SliderAttachment(apvts, ParamID::f3.getParamID(), formant3Slider));
}

VocalSynthEditor::~VocalSynthEditor()
{
}


void VocalSynthEditor::paint (juce::Graphics& g)
{
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));
    g.setColour (juce::Colours::white);
    g.setFont (15.0f);
}

void VocalSynthEditor::resized()
{
    float border = 30;
    float windowWidth = getWidth();

    gainSlider.setBounds(border, 140, windowWidth - 2*border, 20);
    formant1Slider.setBounds(border, 180, windowWidth - 2*border, 20);
    formant2Slider.setBounds(border, 220, windowWidth - 2*border, 20);
    formant3Slider.setBounds(border, 260, windowWidth - 2*border, 20);

}
