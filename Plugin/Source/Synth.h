/** @brief Handles MIDI and processes audio */

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"

#include "Voice.h"
#include "FFTProcessor.h"
#include "Debug.h"
#include "FileManager.h"


class Synth
{
public:
    Synth();
    ~Synth();

    // * Audio Processing * //

    void render(float** outputBuffers, int sampleCount, float gain);
    int getLatencyInSamples() { return fft[0].getLatencyInSamples(); };
    
    // * MIDI * //
    
    void handleMidi(uint8_t data0, uint8_t data1, uint8_t data2);
    
    // * Management * //
    
    void prepareToPlay();
    void allocateResorces(double sampleRate, int samplesPerBlock);
    void deallocateResources();
    void reset();
    
private:

    // * Audio Processing * //

    float sampleRate;
    Voice voice;
    FFTProcessor fft[2];

    FileManager fileManager;

    // * MIDI * //
    
    float midiNoteToFrequency(int note);
    void noteOn(int note, int velocity);
    void noteOff(int note);
};