#include "Fourier.h"
#include "Debug.h"


Fourier::Fourier(int _order) : order(_order), length(1 << _order)
{
    inputCopy  = (Complexf*)malloc((long unsigned)length*sizeof(Complexf));
    outputCopy = (Complexf*)malloc((long unsigned)length*sizeof(Complexf));

    rootsOfUnityTable = (Complexf*)malloc((long unsigned)length*sizeof(Complexf));

    for(int i=0; i<length; i++)
        rootsOfUnityTable[i] = exp(rootExponent*float(i));
}

Fourier::~Fourier()
{
    free(inputCopy);
    free(outputCopy);
    free(rootsOfUnityTable);
}


void Fourier::FFT(Complexf* inputBuffer, Complexf* outputBuffer, bool preserveInput)
{
    Complexf* transformInput;
    if(preserveInput){
        copy(inputBuffer, inputBuffer+length, inputCopy);
        transformInput = inputCopy;
    }
    else
        transformInput = inputBuffer;

    basicTransform(transformInput, outputBuffer,1);
}


void Fourier::iFFT(Complexf* inputBuffer, Complexf* outputBuffer, bool preserveInput)
{    
    // The only difference between the forward and inverse transforms are the sign 
    // of the root exponent and a scalar multiplication

    exponentSign *= -1; // changing the sign of the root exponent 
    // basicTransform(inputBuffer, outputBuffer, 1);
    FFT(inputBuffer, outputBuffer, preserveInput);
    exponentSign *= -1;

    for(int i=0; i<length; i++) // scalar mutiplication
        outputBuffer[i] /= float(length);
}


void Fourier::FFTReal(float* inputBuffer, Complexf* outputBuffer)
{
    for(int i=0; i<length; i++)
        inputCopy[i]  = {inputBuffer[i],  0};
    FFT(inputCopy, outputBuffer);
}


void Fourier::iFFTReal(Complexf* inputBuffer, float* outputBuffer, bool preserveInput)
{
    for(int i=0; i<length; i++)
        outputCopy[i] = {outputBuffer[i],  0};

    // length /= 2;    // Half of the spectrum already contains all the frequencies for real valued signals 
    iFFT(inputBuffer, outputCopy, preserveInput);
    // length *= 2;

    for(int i=0; i<length; i++)
        outputBuffer[i] = outputCopy[i].real();
}


void Fourier::basicTransform(Complexf* inputBuffer, Complexf* outputBuffer, int hop=1)
{
    if(hop == length)
        return;

    // Split into even and odd positionsrootExponent
    // If you walk through the pointer in 2*hop sized steps, you'll
    // get the even and odds for that configuration
    Complexf* evens = inputBuffer;
    Complexf* odds  = inputBuffer + hop;

    // Apply recursevely to the even and odd parts
    basicTransform(evens, outputBuffer, hop*2); 
    basicTransform(odds,  outputBuffer, hop*2);

    // Combine them through butterfly
    int halfLength = length/2;
    for(int i=0; i<halfLength; i+=hop){
        Complexf root = getRootOfUnity(exponentSign*i);

        outputBuffer[i]              = evens[i*2] + root*odds[i*2];
        outputBuffer[i+(halfLength)] = evens[i*2] - root*odds[i*2];
    }
    // Set the output as the new input // slow!!
    for(int i=0; i<halfLength; i+=hop){
        inputBuffer[i]              = outputBuffer[i];
        inputBuffer[i+(halfLength)] = outputBuffer[i+(halfLength)]; 
    }
}


Complexf Fourier::getRootOfUnity(int i) { return rootsOfUnityTable[(length+i)%length]; }



// int main(){
//     // Complex test[16] {21,22,27,99,103,102,101,100,99,98,97,63,47,34,29,11};
//     // Complex test[16] {Complex(65.8125,0),Complex(-21.4434,9.90453),Complex(-4.83601,1.1718),Complex(-0.698091,-5.1484),Complex(1,-1.0625),Complex(3.49924,1.67482),Complex(1.08601,1.9218),Complex(-0.857699,2.72776),Complex(-0.3125,0),Complex(-0.857698,-2.72776),Complex(1.08601,-1.9218),Complex(3.49924,-1.67482),Complex(1,1.0625),Complex(-0.698091,5.1484),Complex(-4.83601,-1.1718),Complex(-21.4434,-9.90454)};
//     // Complex test [16] {0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
//     int order = 3;
//     int length = 1 << order; 
//     Complexf inp[length];
//     float out[length];

//     for(int i=0; i<length; i++){
//         inp[i] = 0;
//         out[i] = 0;
//     }
//     inp[1] = 1;

//     Fourier fourier(order);
//     // for(int i=0; i<10000; i++)
//     for(int i=0; i<1000; i++)
//         fourier.iFFTReal(inp, out, true);
//     // cout << "OUTPUT:\n";
//     // for(int i=0; i<16; i++)
//     //     cout << out[i] << " ";
//     // cout << "\n";
//     Debug::printVec<float>(out, length);
// }