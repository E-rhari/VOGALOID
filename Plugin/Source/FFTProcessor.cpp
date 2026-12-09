#include "FFTProcessor.h"
#include "Debug.h"


// TAKE IT SOMEWHERE ELSE
Complexf complexLagrange(float x, float* xs, Complexf* ys, int n)
{
    Complexf sum = 0;
    for(int i=0; i<n; i++)
    {
        Complexf prod = 1;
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
    sampleCountInNote = 0;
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
    }

    return ouputSample;
}


void FFTProcessor::processSpectrum(float* ptr, int numBins)
{
    sampleCountInNote++;

    Complexf* spectrum = reinterpret_cast<Complexf*>(ptr);

    float epslon = 0.1;
    float meanAmp = 0;
    for(int bin=0; bin<numBins;bin++)
        meanAmp += abs(spectrum[bin]);
    meanAmp = meanAmp/(float)numBins;

    // Find the bins that are local maximuns and their band limits
    vector<int> localMaxBins;
    vector<array<int,2>> peakBand;

    for(int bin=1; bin<numBins-1; bin++)
    {
        float binAmp = abs(spectrum[bin]);

        if(binAmp < meanAmp)
            continue;

        if(binAmp<abs(spectrum[bin-1]) || binAmp<abs(spectrum[bin+1]))
            continue;

        localMaxBins.push_back(bin);
        peakBand.push_back({-1,1});

        for(int j=2; bin-j>=0; j++)
        {
            if(abs(spectrum[bin-j+1])<abs(spectrum[bin-j]) 
            && abs(abs(spectrum[bin-j+1])-abs(spectrum[bin-j])) > epslon)
            {
                peakBand.back()[0] = -(j-1);
                break;
            }
        }
        for(int j=2; bin+j<numBins; j++)
        {
            if(abs(spectrum[bin+j-1])<abs(spectrum[bin+j])
            && abs(abs(spectrum[bin+j-1])-abs(spectrum[bin+j])) > epslon)
            {
                peakBand.back()[1] = j-1;
                break;
            }
        }
    }

    // Calculate the frequencies of the peaks for each local maximum bin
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

    // Shift the peaks and its regions to match the new frequency
    const float targetF0  = 880.f;   // temporary
    const float currentF0 = 392.f;   // temporary
    const float transpRatio = targetF0/currentF0;
    const float f0Shift  = targetF0 - currentF0;
    const float index2Freq = (sampleRate/fftSize);
    Complexf* specCopy = (Complexf*)malloc(numBins*sizeof(Complexf));
    copy(spectrum, spectrum+numBins, specCopy);

    for(int i=0; i<localMaxBins.size(); i++)
        for(int j=peakBand[i][0]; j<=peakBand[i][1]; j++)
            spectrum[localMaxBins[i]+j] = 0;

    for(int i=1; i<numBins-1; i++)
    {
        float freq = i*index2Freq;
        float freqShift  = (freq/currentF0)*f0Shift;
        float targetFreq = freq+freqShift;

        float freqs[3]   = {targetFreq-index2Freq,  targetFreq,     targetFreq+index2Freq};
        Complexf vals[3] = {specCopy[i-1],          specCopy[i],    specCopy[i+1]};

        int index = (int)(targetFreq/index2Freq);
        if(index < 0 || index >= numBins)
            continue;

        spectrum[index] = complexLagrange(floor(targetFreq/index2Freq)*index2Freq, freqs, vals, 3); 
    }
    // for(int i=0; i<localMaxBins.size(); i++)
    // {
    //     float freqShift  = (peakFreqs[i]/currentF0)*f0Shift;
    //     float targetFreq = peakFreqs[i] + freqShift;

    //     for(int j=peakBand[i][0]; j<=peakBand[i][1]; j++)
    //     {
    //         int index = (int)(targetFreq/index2Freq)+j;
    //         int indexFreq = index*index2Freq;
            
    //         if(index < 0 || index >= numBins)
    //             continue;

    //         array<float, 3>    freqs = {((targetFreq/index2Freq)+j-1)*index2Freq, 
    //                                     ((targetFreq/index2Freq)+j)*index2Freq, 
    //                                     ((targetFreq/index2Freq)+j+1)*index2Freq};
    //         array<Complexf, 3> vals  = {(specCopy[localMaxBins[i]-2+j]),
    //                                     (specCopy[localMaxBins[i]-1+j]),
    //                                     (specCopy[localMaxBins[i]+j])};
                                    
    //         Complexf shiftedVal = complexLagrange(indexFreq, freqs.data(), vals.data(), 3);
    //         float deltaPhase = 2*PI*indexFreq*(transpRatio-1)*(sampleCountInNote/sampleRate);

    //         spectrum[index] += shiftedVal;
    //         spectrum[index] += polar(0.f, deltaPhase);
    //     }
    // }
    free(specCopy);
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