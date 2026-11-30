#include "Fourier.h"




void printVec(complex<float>* vec, int len, bool lineBreak=true){
    for(int i=0; i<len; i++)
        cout <<vec[i];
    if(lineBreak)
        cout << "\n";
}



void Fourier::FFT(complex<float>* inputBuffer, complex<float>* outputBuffer, int length, bool preserveInput=false){
    
    if(preserveInput){
        complex<float>* transformInput = (complex<float>*)malloc(sizeof(complex<float>)*length);
        copy(inputBuffer, inputBuffer+length, transformInput);
        basicTransform(transformInput, outputBuffer, length, -complex<float>(0,1)*float(numbers::pi)/float(length),1);
        free(transformInput);
        return;
    }
    basicTransform(inputBuffer, outputBuffer, length, -complex<float>(0,1)*float(numbers::pi)/float(length),1);
}


void Fourier::iFFT(complex<float>* inputBuffer, complex<float>* outputBuffer, int length, bool preserveInput=false){
    basicTransform(inputBuffer, outputBuffer, length, complex<float>(0,1)*float(numbers::pi)/float(length),1);
    for(int i=0; i<length; i++)
        outputBuffer[i] /= float(length);
}


void Fourier::basicTransform(complex<float>* inputBuffer, complex<float>* outputBuffer, int length, complex<float> rootExp, int hop=1){
    if(hop == length)
        return;

    // Apply recursevely to the even and odd parts
    basicTransform(inputBuffer,     outputBuffer, length, rootExp, hop*2); // even
    basicTransform(inputBuffer+hop, outputBuffer, length, rootExp, hop*2); // odd

    complex<float>* evens = inputBuffer;
    complex<float>* odds  = inputBuffer + hop;

    // Combine them through butterfly
    int inc = hop*2;
    for(int i=0; i<length; i+=inc){
        complex<float> root = getRootOfUnity(i, length, rootExp); // to-do!!!

        complex<float> temp[2] {0,0};
        temp[0] = evens[i] + root*odds[i];
        temp[1] = evens[i] - root*odds[i];

        outputBuffer[i/2]            = temp[0];
        outputBuffer[i/2+(length/2)] = temp[1];
    }
    // Set the output as the new input
    for(int i=0; i<length; i+=inc){
        inputBuffer[i/2]            = outputBuffer[i/2];
        inputBuffer[i/2+(length/2)] = outputBuffer[i/2+(length/2)]; 
    }
}


complex<float> Fourier::getRootOfUnity(int j, int n, complex<float> c){
    return exp(c*float(j));
}



int main(){
    // complex<float> test[16] {21,22,27,99,103,102,101,100,99,98,97,63,47,34,29,11};
    complex<float> test[16] {complex<float>(65.8125,0),complex<float>(-21.4434,9.90453),complex<float>(-4.83601,1.1718),complex<float>(-0.698091,-5.1484),complex<float>(1,-1.0625),complex<float>(3.49924,1.67482),complex<float>(1.08601,1.9218),complex<float>(-0.857699,2.72776),complex<float>(-0.3125,0),complex<float>(-0.857698,-2.72776),complex<float>(1.08601,-1.9218),complex<float>(3.49924,-1.67482),complex<float>(1,1.0625),complex<float>(-0.698091,5.1484),complex<float>(-4.83601,-1.1718),complex<float>(-21.4434,-9.90454)};
    complex<float> out [16] {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};

    Fourier fourier;
    fourier.FFT(test, out, 16);
    cout << "\nOUTPUT:\n";
    printVec(out, 16);
}