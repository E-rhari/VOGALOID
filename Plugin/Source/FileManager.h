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
    }

    void closeCurrentFile()
    {
        pos = 0;
        free(reader);
    }

    
    float* getNextSample()
    {
        if(pos >= getFileSize())
            sampleBuffer = {0,0};
        else
            reader->getSample(++pos, sampleBuffer.data());
        return sampleBuffer.data(); 
    }


    int getFileSize()
    {
        return reader->getNumBytesUsed()/sizeof(float);
    }

    void reset()
    {
        pos = 0;
    }


private:

    AudioFormat* audioFormat;
    AudioFormatManager formatManager;
    MemoryMappedAudioFormatReader* reader = nullptr;

    int pos = 0;
    std::array<float, 2> sampleBuffer;

};