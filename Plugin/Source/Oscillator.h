/** @brief Generates sound wave values */

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "Debug.h"


#define PI juce::MathConstants<float>::pi
#define TWO_PI 2*PI

class Oscillator
{
public:
    float amplitude;
    float inc;
    float phase;


    void reset()
    {
        phase = 0;
    }
    
    
    float nextSample()
    {
        phase += inc;
        
        if (phase >= 1.f)
            phase -= 1.f;

        return amplitude * sin(TWO_PI*phase);
    }
};