/** 
 * @brief A very slow ans simple homebrew Fourier Transform class.
 */


#pragma once

#include<iostream>
#include <numbers>
#include <bits/stdc++.h>
#include <complex>      
using namespace std;


class Fourier {
public:
    Fourier(int _length) : length(_length){
    }
    ~Fourier(){};

    void FFT (complex<float>* inputBuffer, complex<float>* outputBuffer, bool preserveInput);
    void iFFT(complex<float>* inputBuffer, complex<float>* outputBuffer, bool preserveInput);
    
    int getLength() const { return length; };

    
private:

    int length;
    complex<float> rootExponent = -complex<float>(0,1)*float(2.f*numbers::pi)/float(length); // 2*pi*i/length

    void basicTransform(complex<float>* inputBuffer, complex<float>* outputBuffer, int hop);
    complex<float> getRootOfUnity(int i);
};