#pragma once

#include<iostream>
#include <numbers>
#include <complex>      
using namespace std;


class Fourier {
public:

    void FFT (complex<float>* inputBuffer, complex<float>* outputBuffer, int length, int hop);
    void iFFT(complex<float>* inputBuffer, complex<float>* outputBuffer, int length, int hop);
    
private:

};