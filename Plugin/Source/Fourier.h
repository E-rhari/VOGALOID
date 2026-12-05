/** @brief A very slow and simple homebrew Fourier Transform class. */


#pragma once

#include<iostream>
#include <numbers>
#include <bits/stdc++.h>
#include <complex>   
using namespace std;

#define Complexf complex<float>


class Fourier {
public:
    Fourier(int _order);
    ~Fourier();

    void FFT (Complexf* inputBuffer, Complexf* outputBuffer, bool preserveInput=false);
    void iFFT(Complexf* inputBuffer, Complexf* outputBuffer, bool preserveInput=false);

    void FFTReal (float* inputBuffer, Complexf* outputBuffer);
    void iFFTReal(Complexf* inputBuffer, float* outputBuffer, bool preserveInput=false);
    
    int getLength() const { return length; };

    
private:

    int order;
    int length;

    Complexf rootExponent = -Complexf(0,1)*float(2.f*numbers::pi)/float(length); // 2*pi*i/length
    Complexf* rootsOfUnityTable;
    int exponentSign = -1;

    Complexf* inputCopy;
    Complexf* outputCopy;

    void basicTransform(Complexf* inputBuffer, Complexf* outputBuffer, int hop);
    Complexf getRootOfUnity(int i);
};
