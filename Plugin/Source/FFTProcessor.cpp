#pragma once

#include "FFTProcessor.h"
#include "Debug.h"


FFTProcessor::FFTProcessor() :
    fft(fftOrder),
    jucefft(fftOrder),
    window(fftSize+1,                                                     
            juce::dsp::WindowingFunction<float>::WindowingMethod::hann, 
            /*normalize=*/false)  
{
    // JUCE's windowing functions are symmetrical rather than periodic,
    // so we add one to fix it
}


void FFTProcessor::reset()
{
    count = 0;
    pos = 0;
    std::fill(outputFifo.begin(), outputFifo.end(), 0.f);
}


float FFTProcessor::processSample(float sample)
{
    inputFifo[pos] = sample;

    float ouputSample = outputFifo[pos];
    outputFifo[pos] = 0.f;

    pos = (pos+1) % fftSize; // loops back when pos gets to fftSize

    count += 1;
    if(count == hopSize){
        count = 0;
        processFrame();
        // Debug::printVec<float>(outputFifo.data(), outputFifo.size());
    }

    return ouputSample;
}


void FFTProcessor::processSpectrum(float* ptr, int numBins)
{

}


void FFTProcessor::processFrame()
{
    const float* inputPtr = inputFifo.data();
    float* fftPtr = fftData.data();
    Complexf* spectrumPtr = spectrum.data();

    std::memcpy(fftPtr, inputPtr+pos, (fftSize-pos)*sizeof(float));
    if(pos>0)
        std::memcpy(fftPtr+fftSize-pos, inputPtr, pos*sizeof(float));

    window.multiplyWithWindowingTable(fftPtr, fftSize);

    // Probably wrong
    // Perform the forward FFT.
    // fft.FFTReal(fftPtr, temp.data());
    jucefft.performRealOnlyForwardTransform(fftPtr, true);

    // Do stuff with the FFT data.
    // processSpectrum(reinterpret_cast<float*>(temp.data()), numBins);
    processSpectrum(fftPtr, numBins);

    // Perform the inverse FFT.
    // fft.iFFTReal(temp.data(),fftPtr);
    jucefft.performRealOnlyInverseTransform(fftPtr);

    window.multiplyWithWindowingTable(fftPtr, fftSize);

    for(int i=0; i<fftSize; ++i)
        fftPtr[i] *= windowCorrection;
 
    for (int i = 0; i < pos; ++i) 
        outputFifo[i] += fftData[i + fftSize - pos];
    for (int i = 0; i < fftSize - pos; ++i) 
        outputFifo[i + pos] += fftData[i];
}