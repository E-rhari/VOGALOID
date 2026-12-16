/** @brief Plugin's GUI */


#pragma once

#include "PluginProcessor.h"


class VocalSynthEditor  : public juce::AudioProcessorEditor
{
public:
    VocalSynthEditor (VocalSynthProcessor&, juce::AudioProcessorValueTreeState&);
    ~VocalSynthEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // * Processor References * //

    VocalSynthProcessor& audioProcessor;        // Reference for the processor that created this editor
    juce::AudioProcessorValueTreeState& apvts;  // Referece for the apvts of the audioprocessor. Shortcut for audioProcessor.apvts.

    // * Parameter Knobs * //

    juce::Slider gainSlider;
    juce::Slider formant1Slider;
    juce::Slider formant2Slider;
    juce::Slider formant3Slider;

    // * Parameters apvts attachments * //

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> gainAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> formant1Attachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> formant2Attachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> formant3Attachment;


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VocalSynthEditor)
};
