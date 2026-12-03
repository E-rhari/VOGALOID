#include "Fourier.h"


void Fourier::FFT(complex<float>* inputBuffer, complex<float>* outputBuffer, bool preserveInput=false){
    complex<float>* transformInput;
    if(preserveInput){
        transformInput = (complex<float>*)malloc(sizeof(complex<float>)*length);
        copy(inputBuffer, inputBuffer+length, transformInput);
    }
    else
        transformInput = inputBuffer;

    basicTransform(transformInput, outputBuffer,1);

    if(preserveInput)
        free(transformInput);
}


void Fourier::iFFT(complex<float>* inputBuffer, complex<float>* outputBuffer, bool preserveInput=false){
    
    // The only difference between the forward and inverse transforms are the sign 
    // of the root exponent and a scalar multiplication

    rootExponent *= -1; // changing the sign of the root exponent 
    // basicTransform(inputBuffer, outputBuffer, 1);
    FFT(inputBuffer, outputBuffer, preserveInput);
    rootExponent *= -1;

    for(int i=0; i<length; i++) // scalar mutiplication
        outputBuffer[i] /= float(length);
}


void Fourier::basicTransform(complex<float>* inputBuffer, complex<float>* outputBuffer, int hop=1){
    if(hop == length)
        return;

    // Split into even and odd positions
    // If you walk through the pointer in 2*hop sized steps, you'll
    // get the even and odds for that configuration
    complex<float>* evens = inputBuffer;
    complex<float>* odds  = inputBuffer + hop;

    // Apply recursevely to the even and odd parts
    basicTransform(evens, outputBuffer, hop*2); 
    basicTransform(odds,  outputBuffer, hop*2);

    // Combine them through butterfly
    int halfLength = length/2;
    for(int i=0; i<halfLength; i+=hop){
        complex<float> root = getRootOfUnity(i); // slow!! to-do better!!!

        complex<float> temp[2] {0,0};
        temp[0] = evens[i*2] + root*odds[i*2];
        temp[1] = evens[i*2] - root*odds[i*2];

        outputBuffer[i]            = temp[0];
        outputBuffer[i+(halfLength)] = temp[1];
    }
    // Set the output as the new input // slow!!
    for(int i=0; i<halfLength; i+=hop){
        inputBuffer[i]              = outputBuffer[i];
        inputBuffer[i+(halfLength)] = outputBuffer[i+(halfLength)]; 
    }
}


complex<float> Fourier::getRootOfUnity(int i){
    return exp(rootExponent*float(i));
}



int main(){
    // complex<float> test[16] {21,22,27,99,103,102,101,100,99,98,97,63,47,34,29,11};
    complex<float> test[16] {complex<float>(65.8125,0),complex<float>(-21.4434,9.90453),complex<float>(-4.83601,1.1718),complex<float>(-0.698091,-5.1484),complex<float>(1,-1.0625),complex<float>(3.49924,1.67482),complex<float>(1.08601,1.9218),complex<float>(-0.857699,2.72776),complex<float>(-0.3125,0),complex<float>(-0.857698,-2.72776),complex<float>(1.08601,-1.9218),complex<float>(3.49924,-1.67482),complex<float>(1,1.0625),complex<float>(-0.698091,5.1484),complex<float>(-4.83601,-1.1718),complex<float>(-21.4434,-9.90454)};
    // complex<float> test [16] {0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
    complex<float> out  [16] {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};

    Fourier fourier(16);
    // for(int i=0; i<10000; i++)
        fourier.FFT(test, out);
    cout << "OUTPUT:\n";
    for(int i=0; i<16; i++)
        cout << out[i] << " ";
    cout << "\n";
}