/** @brief Manages the rendering of one musical voice. Useful for polyphonic synths. */

#pragma once

#include "Oscillator.h"
#include "Debug.h"


struct Voice
{
    int note;
    int velocity;
    Oscillator osc;

    void reset()
    {
        note = -1;
        velocity = 0;
        osc.reset();
    }

    float render()
    {
        return osc.nextSample();
    }
};