#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include <bits/stdc++.h>
using namespace std;

#define Complexf complex<float>
#define PI juce::MathConstants<float>::pi
#define TWO_PI 2.f*PI


class Curves {
public:
    static float gaussian(float x, float mean=0, float standardDeviation=1)
    {
        float exponent = -(1.f/2.f)*pow((x-mean)/standardDeviation, 2);
        return (1.f/(sqrt(TWO_PI)*standardDeviation))*exp(exponent);
    }

    static float invertedCusp(float x, float center=0, float rootDist=1, float a=8, float b=37)
    {
        if(abs(x-center)>rootDist)
            return 0;

        return 1-pow((1/rootDist)*(x-center), 2*a/b);
    }
};