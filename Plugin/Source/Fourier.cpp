#include "Fourier.h"

void printVec(complex<float>* vec, int len, bool lineBreak=true){
    for(int i=0; i<len; i++)
        cout <<vec[i];
    if(lineBreak)
        cout << "\n";
}


void Fourier::FFT(complex<float>* inputBuffer, complex<float>* outputBuffer, int length, int hop=1){
    if(hop == length){
        // outputBuffer = inputBuffer;
        cout << "\nHop: " << hop << ": ";
        cout << "c\n";
        return;
    }

    // Apply recursevely to the even and odd parts
    FFT(inputBuffer, outputBuffer, length, hop*2); // even
    FFT(inputBuffer+hop, outputBuffer, length, hop*2); // odd
    cout << "\nHop: " << hop << ": ";

    complex<float>* evens = inputBuffer;
    complex<float>* odds  = inputBuffer + hop;

    cout << "even: " << evens << "\n";
    cout << "\todd:  " << odds << "\n"; 
    cout << "\tbefore:\t";
    printVec(inputBuffer, length); 

    // Combine them through butterfly
    // int div = length/hop;
    int inc = hop*2;
    for(int i=0; i<length; i+=inc){
        complex<float> root = exp(complex<float>(0,1)*float(numbers::pi)*float(i)/float(length)); // to-do!!!
        cout << "\tRoot: " << root << '\n';

        complex<float> temp[2] {0,0};
        temp[0] = evens[i] + root*odds[i];
        temp[1] = evens[i] - root*odds[i];

        outputBuffer[i/2]            = temp[0];
        outputBuffer[i/2+(length/2)] = temp[1];

        cout << "\t";
        printVec(outputBuffer, length); 
    }
    for(int i=0; i<length; i+=inc){
        inputBuffer[i/2]            = outputBuffer[i/2];
        inputBuffer[i/2+(length/2)] = outputBuffer[i/2+(length/2)]; 
    }

    cout << "\tafter:\t";
    printVec(inputBuffer, length);  

}

void Fourier::iFFT(complex<float>* inputBuffer, complex<float>* outputBuffer, int length, int hop=1){
}


int main(){
    complex<float> test[16] {0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0};
    complex<float> out [16] {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};

    Fourier fourier;
    fourier.FFT(test, out, 16);
    cout << "\n\nOUTPUT:\n";
    printVec(test, 16);
}