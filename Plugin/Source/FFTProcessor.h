/** @brief STFT analysis and resynthesis of audio data. Each channel should have its own FFTProcessor. */

#pragma once


#include "../JuceLibraryCode/JuceHeader.h"

#include "Mathematics.h"
#include "Fourier.h"


class FFTProcessor 
{
public:

    FFTProcessor();
    int getLatencyInSamples() const{ return 0; };
    void reset();
    float processSample(float sample);
    void processBlock(float* data, int numSamples);
    void allocateResorces(float sampleRate);
    float getResolution() { return sampleRate/(float)fftSize; }
    float getBinBand() { return sampleRate/(float)numBins; }

private:

    static constexpr int fftOrder = 10;
    static constexpr int fftSize = 1 << fftOrder;   // 1024 samples
    static constexpr int numBins = fftSize/2 + 1;   // 513 bins. Nyquist limit.
    static constexpr int overlap = 4;               // 75% overlap
    static constexpr int hopSize = fftSize/overlap; // 256 samples

    static constexpr float windowCorrection = 2.0f / 3.0f;

    float sampleRate;
    int sampleCountInNote;

    Fourier fft;
    juce::dsp::FFT jucefft;
    juce::dsp::WindowingFunction<float> window;

    int count = 0;  // manages when to apply the FFT and hop the frame 
    int pos = 0;    // manages where to write in the FIFO
    std::array<float, fftSize> inputFifo;
    std::array<float, fftSize> outputFifo;

    std::array<Complexf, fftSize> spectrumBuff;

    std::array<float, fftSize*2> fftData;   /** The return value of the FFT is an array of complex numbers, which, implemented as
                                            *   Complexf (alias for std::complex<float>) is just two floats in sequence: the real
                                            *   and imaginary part. We will do an reinterpret cast when that happens, so the size
                                            *   should be doubled! */

    void processFrame();
    void processSpectrum(float* ptr, int numBins);
};