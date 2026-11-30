#pragma once

#include<iostream>
#include <numbers>
#include <bits/stdc++.h>
#include <complex>      
using namespace std;


class Fourier {
public:

    void FFT (complex<float>* inputBuffer, complex<float>* outputBuffer, int length, bool preserveInput);
    void iFFT(complex<float>* inputBuffer, complex<float>* outputBuffer, int length, bool preserveInput);
    
private:

    void basicTransform(complex<float>* inputBuffer, complex<float>* outputBuffer, int length, complex<float> rootExp, int hop);
    complex<float> getRootOfUnity(int j, int n, complex<float> c);
};