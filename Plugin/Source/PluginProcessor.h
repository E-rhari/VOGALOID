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

#include "Preset.h"


class VocalSynthProcessor  : public juce::AudioProcessor , private juce::ValueTree::Listener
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
    double getTailLengthSeconds() const override;

    // * Paremeter State * //

    void setStateInformation (const void* data, int sizeInBytes) override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    
private:
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VocalSynthProcessor)

    // * Preset Management * // 
    // Juce calls 'presets' 'programs' for some reason, so this code treats those as synonyms
    
    std::vector<Preset> presets;
    int currentProgram;
    
    void createPrograms();

    // * Parameters * //
    
    const long unsigned int NUM_PARAMS = 3;

    juce::AudioParameterFloat* gainParam;       // amplitude multiplier
    juce::AudioParameterFloat* formant1Param;   // first formant
    juce::AudioParameterFloat* formant2Param;   // second formant

    float gain;
    float formant1;
    float formant2;

    juce::AudioProcessorValueTreeState apvts {*this, nullptr, "Parameters", createParameterLayout() };
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    juce::LinearSmoothedValue<float> smoother;

    void updateParam();

    // std::atomic<bool> parametersChanged { false };    
    // void valueTreePropertyChanged(juce::ValueTree&, const juce::Identifier&) override;

    template<typename T>
    inline static void castParameter(juce::AudioProcessorValueTreeState& apvts, const juce::ParameterID& id, T& destination);
  };


  namespace ParamID {
    // Defines a model to instantiate ParaterIDs
    #define PARAMETER_ID(str) const juce::ParameterID str(#str, 1);

    // Initiates all parameters IDs
    PARAMETER_ID(gain)
    PARAMETER_ID(f1)
    PARAMETER_ID(f2)
    
    // Undefines model so it won't be used unproperly outside the namespace
    #undef PARAMETER_ID


    extern std::vector<juce::ParameterID> harmonicGains;
    
    void populateHarmonicGainsID(size_t size);
}