#pragma once

#include "../JuceLibraryCode/JuceHeader.h"
#include "Debug.h"

using namespace juce;


class FileManager 
{
public:
    FileManager()
    {
        formatManager.registerBasicFormats();
        audioFormat = formatManager.getDefaultFormat();
    }
    
    
    void openFile(String path)
    {
        // change to relative path!!!!
        if(reader != nullptr && reader->getFile().getFullPathName().compare(path))
            closeCurrentFile();

        reader = audioFormat->createMemoryMappedReader(File(path));
        reader->mapEntireFile();

        buffer.setSize(reader->numChannels, getFileSizeInSamples(), false, false, true);
        reader->read(&buffer, 0, getFileSizeInSamples(), 0, true, true);

        currentSampleRate = reader->sampleRate;
    }


    void closeCurrentFile()
    {
        pos = 0;
        free(reader);
    }

    
    float getNextSample()
    {
        if(pos >= getInterpolatedSize())
            return 0;
        else
            return buffer.getSample(0, ++pos);
    }


    void interpolate(int sampleRate)
    {
        if(sampleRate == currentSampleRate)
            return;

        interpolator.reset();

        ratio = (double)currentSampleRate/(double)sampleRate;
        int outputSize = getInterpolatedSize();

        AudioSampleBuffer inputBuffer = AudioSampleBuffer(buffer);
        float* inputBufferPtr = inputBuffer.getWritePointer(0);

        buffer.setSize(reader->numChannels, outputSize, false, false, true);
        float* outputBufferPtr = buffer.getWritePointer(0);

        interpolator.process(ratio, inputBufferPtr, outputBufferPtr, outputSize);

        pos = (int)(pos*ratio);
        currentSampleRate = sampleRate;
    }


    void reset()
    {
        pos = 0;
    }


    int getInterpolatedSize() { return (int)(getFileSizeInSamples()*ratio); }
    int getFileSizeInSamples() { return reader->lengthInSamples; }
    int getSampleRate() { return currentSampleRate; }


private:

    AudioFormat* audioFormat;
    AudioFormatManager formatManager;
    MemoryMappedAudioFormatReader* reader = nullptr;

    LagrangeInterpolator interpolator;

    int pos = 0;
    double ratio=1;
    int currentSampleRate;
    AudioSampleBuffer buffer;
    

};