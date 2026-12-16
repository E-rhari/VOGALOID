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

void FFTProcessor::processBlock(float* data, int numSamples)
{
    for (int i = 0; i < numSamples; ++i) {
        data[i] = processSample(data[i]);
    }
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
    Complexf* spectrum = reinterpret_cast<Complexf*>(ptr);

    for (int i = 0; i < numBins; ++i) {
        float magnitude = std::abs(spectrum[i]);
        float phase = std::arg(spectrum[i]);

        float binFreq = (i+1/2)*getResolution();

        if (binFreq>12000) // Nyquist limit
            magnitude = 0;
        else
        {
            magnitude *= 1.f + Curves::gaussian(binFreq, f1, 70)*pow(10, 3);
            magnitude *= 1.f + Curves::gaussian(binFreq, f2, 100)*pow(10, 2.7f);
            magnitude *= 1.f + Curves::gaussian(binFreq, f3, 100)*pow(10, 2.7f);
            
            // magnitude *= 0.5f + Curves::invertedCusp(binFreq, f1, 150);
            // magnitude *= 0.5f + Curves::invertedCusp(binFreq, f2, 250);
            // magnitude *= 0.5f + Curves::invertedCusp(binFreq, f3, 500);
        }

        if(isnan(magnitude) || magnitude < 0)
            continue;

        spectrum[i] = std::polar(magnitude, phase);
    }
}


void FFTProcessor::processFrame()
{
    const float* inputPtr = inputFifo.data();
    float* fftPtr = fftData.data();
    Complexf* spectrumPtr = spectrumBuff.data();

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


void FFTProcessor::allocateResorces(float sampleRate_)
{  
    sampleRate = sampleRate_;
}

void FFTProcessor::setFormants(float f1_, float f2_/*=-1*/, float f3_/*=-1*/)
{
    if(f1_ > 0)
        f1 = f1_;
    if(f2_ > 0)
        f2 = f2_;
    if(f3_ > 0)
        f3 = f3_;
    }