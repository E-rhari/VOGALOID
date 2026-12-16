/** @brief Generates sound wave values */

#pragma once

#include "../JuceLibraryCode/JuceHeader.h"

#include "Mathematics.h"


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

        return amplitude *( 2.0f * phase - 1.0f);
    }
};