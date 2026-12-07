/** @brief Homebrewed debug functionalities. Mainly logs stuff in the terminal in a pretty and standardize form */

#pragma once

// #include "../JuceLibraryCode/JuceHeader.h"
#include <stdlib.h>
#include <chrono>
#include <ctime>


class Debug {
public:

    static inline bool active=true;

    // Logs into the terminal that's running the host. This signature allows for some output costumization.
    static void log(std::string string, bool printOrigin=true, bool printTime=true, bool lineBreak=true){
        if(!active)
            return;
        
        if(printTime){
            time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
            std::stringstream ss;
            ss << std::put_time(std::localtime(&now), "%X");
            std::cerr << "[" << ss.str() + "] ";
        }

        if(printOrigin)
            std::cerr << "VocalSynth: ";

        std::cerr << string;

        if(lineBreak)
            std::cerr << "\n";
    }

    template <typename T>
    static void printVec(T* vec, int length)
    {
        log("", true, true, false);
        std::cerr << "[ ";
        for(int i=0; i<length; i++)
            std::cerr << vec[i] << ", ";
        std::cerr << " ] \n";
    }

};