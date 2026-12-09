/** @brief Generically defined plugin presets' structs and functions */

#pragma once

#include <string>


/** @brief Generically defined plugin preset */
struct Preset
{
    Preset(const char* pname,  float gain_, float formant1, float formant2, float formant3) : name(pname, 40), 
                                                                                            gain(gain_), 
                                                                                            f1(formant1), 
                                                                                            f2(formant2),
                                                                                            f3(formant3) 
    {
    }

    std::string name;   // Program name
    float gain;         // Amplitude multiplier
    float f1;           // First formant
    float f2;           // Second formant
    float f3;

    // allows for simple iteration of parameters
    float& operator[] (long unsigned int index) {
        switch(index){
            case 0:  return gain;
            case 1:  return f1;
            case 2:  return f2;
            case 3:  return f3;
            default: throw std::out_of_range("Preset: Index out of range.");
        }
    }
};



