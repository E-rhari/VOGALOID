#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include <bits/stdc++.h>
using namespace std;

#define Complexf complex<float>
#define PI juce::MathConstants<float>::pi
#define TWO_PI 2.f*PI


class Curves {
public:
    static float gaussian(float mean, float variance, float x)
    {
        float exponent = -(1.f/2.f)*pow(x-mean, 2)/variance;
        return (1.f/sqrt(TWO_PI*variance))*exp(exponent);
    }
};