/** @brief Contains the basic framework code for a JUCE plugin processor. */


#pragma once


#if defined(__GNUC__) && !defined(__clang__)
#pragma GCC diagnostic ignored "-Woverloaded-virtual=1"
#endif

#define _USE_MATH_DEFINES

#include <juce_audio_processors/juce_audio_processors.h>
#include "../JuceLibraryCode/JuceHeader.h"

#include "Preset.h"
#include "Synth.h"
#include "Fourier.h"


class VocalSynthProcessor  : public juce::AudioProcessor , private juce::ValueTree::Listener
{
public:
    VocalSynthProcessor();
    ~VocalSynthProcessor() override;

    // * Audio Processing * //

    Synth synth;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;
    void releaseResources() override;

    void render(juce::AudioBuffer<float>& buffer, int sampleCount, int bufferOffset);
    void reset() override;

    // * MIDI * //
    
    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;

    void splitBufferByEvents(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages);
    void handleMidi(uint8_t data0, uint8_t data1, uint8_t data2);

    // * GUI * //

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;
    
    // * Preset Management * //
    
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    // * Paremeter State * //

    void setStateInformation (const void* data, int sizeInBytes) override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    
    // * General * //
    
    const juce::String getName() const override;
    void getStateInformation (juce::MemoryBlock& destData) override;
    double getTailLengthSeconds() const override;
    
private:
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (VocalSynthProcessor)

    // * Audio Processing * //

    FFTProcessor fft[2];

    // * Preset Management * // 
    
    std::vector<Preset> presets {};
    int currentProgram;
    
    void createPrograms();

    // * Parameters * //
    
    #define NUM_PARAMS 4

    juce::AudioParameterFloat* gainParam;       // amplitude multiplier
    juce::AudioParameterFloat* formant1Param;   // first formant
    juce::AudioParameterFloat* formant2Param;   // second formant
    juce::AudioParameterFloat* formant3Param;   // second formant

    float gain;
    float formant1;
    float formant2;
    float formant3;

    juce::AudioProcessorValueTreeState apvts {*this, nullptr, "Parameters", createParameterLayout() };
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    juce::LinearSmoothedValue<float> smoother;

    void updateParam();

    std::atomic<bool> parametersChanged { false };    
    void valueTreePropertyChanged(juce::ValueTree&, const juce::Identifier&) override;

    template<typename T>
    inline static void castParameter(juce::AudioProcessorValueTreeState& apvts, const juce::ParameterID& id, T& destination);
};



namespace ParamID 
{
    // Defines a model to instantiate ParaterIDs
    #define PARAMETER_ID(str) const juce::ParameterID str(#str, 1);

    // Initiates all parameters IDs
    PARAMETER_ID(gain)
    PARAMETER_ID(f1)
    PARAMETER_ID(f2)
    PARAMETER_ID(f3)
    
    // Undefines model so it won't be used unproperly outside the namespace
    #undef PARAMETER_ID
}