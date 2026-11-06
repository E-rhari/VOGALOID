/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once


#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic ignored "-Woverloaded-virtual=1"
#endif

#define _USE_MATH_DEFINES

#include <juce_audio_processors/juce_audio_processors.h>
#include "../JuceLibraryCode/JuceHeader.h"


class VocalSynthProcessor  : public juce::AudioProcessor //, private juce::ValueTree::Listener
{
public:
    VocalSynthProcessor();
    ~VocalSynthProcessor() override;

    // * Audio Processing * //

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void releaseResources() override;
    
    // * MIDI * //
    
    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;

    // * GUI * //

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;
    
    // * Preset Management * //
    
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;
    
    // * General * //
    
    const juce::String getName() const override;
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    double getTailLengthSeconds() const override;
    
private:
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VocalSynthProcessor)

    // * Parameter Management * // 
    // Waiting to be implemented...

    // juce::AudioProcessorValueTreeState apvts {*this, nullptr, "Parameters", createParameterLayout() };
    // juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    // int currentProgram;
    // std::atomic<bool> parametersChanged { false };    

    // void valueTreePropertyChanged(juce::ValueTree&, const juce::Identifier&) override;
    // void createPrograms();

    // template<typename T>
    // inline static void castParameter(juce::AudioProcessorValueTreeState& apvts, const juce::ParameterID& id, T& destination);
  };
