/** @brief Preset.h: Generically defined plugin presets' structs and functions */

#pragma once

#include <string>


/** @brief Generically defined plugin preset */
struct Preset
{
    Preset(const char* pname,  float gain_, float formant1, float formant2) : name(pname, 40), 
                                                                              gain(gain_), f1(formant1), f2(formant2) 
    {
    }

    std::string name;   // Program name
    float gain;         // Amplitude multiplier
    float f1;           // First formant
    float f2;           // Second formant
};



