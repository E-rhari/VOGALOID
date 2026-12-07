#include "Synth.h"


Synth::Synth()
{
    sampleRate = 44100.0f; // Will probably change when the plugin starts executing
    fileManager.openFile("/home/erhari/Desktop/Pastas/python-stuff/VocalSynth/Plugin/Source/Singers/Trumpet/vintage-trumpet-g_G.wav");
}

Synth::~Synth()
{
    // To-do!!!
}


// * -- Audio Processing -- * //

void Synth::render(float** outputBuffers, int sampleCount, float gain)
{
    // Under construction...

    float* channelL = outputBuffers[0];
    float* channelR = outputBuffers[1];

    for(int sample = 0; sample < sampleCount; sample++){
        if(voice.note == -1)
            continue;

        // double sampleValue = voice.render() * gain;
        double sampleValue = fileManager.getNextSample();

        channelL[sample] = fft[0].processSample(sampleValue) * gain;
        if(channelR != nullptr)
            channelR[sample] = fft[1].processSample(sampleValue) * gain;
        // Debug::log(std::format("{}", channelL[sample]));
    }
}


// * --------- MIDI --------- * //

void Synth::handleMidi(uint8_t data0, uint8_t data1, uint8_t data2)
{
    // uint8_t channel = data0 & 0x0F;  // We could do this if we wanted

    switch(data0 & 0xF0){   // Reads the command, that is, the 4 most significant bits of the status byte
        case 0x80:          // Note Off
            noteOff(data1 & 0x7F);
            break;

        case 0x90:          // Note On
            uint8_t note = data1 & 0x7F;
            uint8_t velo = data2 & 0x7F;

            // For optimization, MIDI will at times send a Note On command with velocity 0 meaning Note Off
            if(velo > 0)
                noteOn(note, velo);
            else
                noteOff(note);
            break;
    }
}


float Synth::midiNoteToFrequency(int note)
{
    const float refFreq = 440.f;
    const int   refNote = 69;

    return refFreq * exp2((note-refNote)/12.f);   // refFreq * (¹²√2)^(note-refNote). 12TET equal temperament frequency conversion
}


void Synth::noteOn(int note, int velocity)
{
    voice.note = note;
    voice.velocity = velocity;

    voice.osc.amplitude = (velocity / 127.f) * 0.5f;
    voice.osc.inc = midiNoteToFrequency(note) / sampleRate;

    // voice.osc.reset();
}


void Synth::noteOff(int note)
{
    if(voice.note == note){
        voice.note = -1;
        voice.velocity = 0;
    }
    fileManager.reset();
}


// * ------ Management ------ * //

void Synth::prepareToPlay() 
{
    fft[0].reset();
    fft[1].reset();
}

void Synth::allocateResorces(double sampleRate_, int /*samplesPerBlock*/)
{
    sampleRate = static_cast<float>(sampleRate_);
    fileManager.interpolate(sampleRate_);
    fft[0].allocateResorces(sampleRate_);
    fft[1].allocateResorces(sampleRate_);
}

void Synth::deallocateResources()
{
    // do nothing
}

void Synth::reset()
{
    voice.reset();
}