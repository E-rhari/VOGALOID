/** @brief STFT analysis and resynthesis of audio data. Each channel should have its own FFTProcessor. */

#pragma once


#include "../JuceLibraryCode/JuceHeader.h"

#include "Mathematics.h"
#include "Fourier.h"


class FFTProcessor 
{
public:

    FFTProcessor();

    // * Audio Processing * //

    float processSample(float sample);
    void processBlock(float* data, int numSamples);
    float getBinBand() { return sampleRate/(float)numBins; }

    // * Management * //
    
    void allocateResorces(float sampleRate);
    float getResolution() { return sampleRate/(float)fftSize; }
    int getLatencyInSamples() const{ return 0; };
    void reset();

    // * Parameters * //

    void setFormants(float f1_, float f2_=-1, float f3_=-1);



private:

    // * Parameters * //

    float f1 = 713.f;   // First formant frequency
    float f2 = 1366.f;   // Second formant frequency
    float f3 = 2438.f;   // Third formant frequency

    // * Audio Processing * //

    static constexpr int fftOrder = 10;
    static constexpr int fftSize = 1 << fftOrder;   // 1024 samples
    static constexpr int numBins = fftSize/2 + 1;   // 513 bins. Nyquist limit.
    static constexpr int overlap = 4;               // 75% overlap
    static constexpr int hopSize = fftSize/overlap; // 256 samples

    static constexpr float windowCorrection = 2.0f / 3.0f;

    float sampleRate;

    Fourier fft;
    juce::dsp::FFT jucefft;
    juce::dsp::WindowingFunction<float> window;

    int count = 0;  // manages when to apply the FFT and hop the frame 
    int pos = 0;    // manages where to write in the FIFO
    std::array<float, fftSize> inputFifo;
    std::array<float, fftSize> outputFifo;

    std::array<Complexf, fftSize> spectrumBuff;

    std::array<float, fftSize*2> fftData;   // The return value of the FFT is an array of complex numbers, which, implemented as
                                            //   Complexf (alias for std::complex<float>) is just two floats in sequence: the real
                                            //   and imaginary part. We will do an reinterpret cast when that happens, so the size
                                            //   should be doubled!


    void processFrame();
    void processSpectrum(float* ptr, int numBins);
};