#include "Synth.h"
#include "Debug.h"


Synth::Synth()
{
    sampleRate = 44100.0f;
}

Synth::~Synth()
{
    // To-do!!!
}

void Synth::allocateResorces(double sampleRate_, int /*samplesPerBlock*/)
{
    sampleRate = static_cast<float>(sampleRate_);
}

void Synth::deallocateResources()
{
    // do nothing
}

void Synth::reset()
{
    voice.reset();
}

void Synth::render(float** outputBuffers, int sampleCount)
{
    // to-do!!!
}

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


void Synth::noteOn(int note, int velocity)
{
    // to-do!!!
    Debug::log("Note on!");
    voice.note = note;
    voice.velocity = velocity;
}

void Synth::noteOff(int note)
{
    // to-do!!!
    Debug::log("Note off!");
    if(voice.note == note){
        voice.note = -1;
        voice.velocity = 0;
    }
}