#include "FFTProcessor.h"
#include "Debug.h"


// TAKE IT SOMEWHERE ELSE!!
float lagrange(float x, float* xs, float* ys, int n)
{
    float sum = 0;
    for(int i=0; i<n; i++)
    {
        float prod = 1;
        for(int j=1; j<n; j++)
        {
            if(i==j)
                continue;
            prod *= (x-xs[j])/(xs[i]-xs[j]);
        }
        sum += ys[i]*prod;
    }
    return sum;
}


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
    Complexf* spectrum = reinterpret_cast<Complexf*>(ptr);

    float meanAmp = 0;
    for(int bin=0; bin<numBins;bin++)
        meanAmp += abs(spectrum[bin]);
    meanAmp = meanAmp/(float)numBins;

    vector<int> localMaxBins;
    for(int bin=1; bin<numBins-1; bin++)
    {
        float binAmp = abs(spectrum[bin]);

        if(binAmp < meanAmp)
            continue;

        if(binAmp>=abs(spectrum[bin-1]) && binAmp>=abs(spectrum[bin+1])
        && binAmp>=abs(spectrum[bin-2]) && binAmp>=abs(spectrum[bin+2]))
            localMaxBins.push_back(bin);
    }

    vector<float> peakFreqs;
    for(int i=0; i<localMaxBins.size(); i++)
    {
        int localMaxBin = localMaxBins[i];
        int left  = localMaxBin-1;
        int right = localMaxBin+1;

        float alpha = 20*log10(abs(spectrum[left]));
        float beta  = 20*log10(abs(spectrum[localMaxBin]));
        float gamma = 20*log10(abs(spectrum[right]));

        // Findind the peak of a 3rd-order spline (parable) centered at the localMaxBin
        float peakDisplacement = ((alpha-gamma)/(alpha-2*beta+gamma))/2;
        float peak = ((float)localMaxBin+peakDisplacement)*(sampleRate/fftSize);

        peakFreqs.push_back(peak);
    }

    float targetF0 = 440.f;   // temporary
    float curentF0 = 392.f;   // temporary
    float freqShift  = targetF0 - curentF0;
    Debug::log("\n---- Start! ----\n", false, false, true);
    for(int i=0; i<localMaxBins.size(); i++)
    {
        int bin = localMaxBins[i];

        // lagrange polynomial at frequency the new fraquency
        float targetFreq = peakFreqs[i] + freqShift;
        int index = (int)(targetFreq/getResolution());
        array<float, 3> freqs = {(index-1)*(sampleRate/fftSize), 
                                 (index)*(sampleRate/fftSize), 
                                 (index+1)*(sampleRate/fftSize)};
        array<float, 3> amps  = {abs(spectrum[index-1]),
                                 abs(spectrum[index]),
                                 abs(spectrum[index+1])};
        float interpolatedAmp = lagrange(targetFreq, freqs.data(), amps.data(), 3);

        Debug::log(format("Original: {} -- Shifted: {}", peakFreqs[i], targetFreq));
        Debug::log("Freqs:");
        Debug::printVec<float>(freqs.data(), 3);
        Debug::log("Amps:");
        Debug::printVec<float>(amps.data(), 3);
        Debug::log(format("{}\n", interpolatedAmp));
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