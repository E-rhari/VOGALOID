#include "PluginProcessor.h"
#include "PluginEditor.h"


VocalSynthProcessor::VocalSynthProcessor() : AudioProcessor (BusesProperties()
                                                // Define plugin as stereo
                                                .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                                                .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
    Debug::log("Hello, world!");

    gain = 1;

    castParameter(apvts, ParamID::gain, gainParam);
    castParameter(apvts, ParamID::f1,   formant1Param);
    castParameter(apvts, ParamID::f2,   formant2Param);
    
    apvts.state.addListener(this);
    
    createPrograms();
    setCurrentProgram(0);
}

VocalSynthProcessor::~VocalSynthProcessor()
{
    apvts.state.removeListener(this);
}



// * ---- Audio Processing ---- * //

void VocalSynthProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Under construction...
    
    setLatencySamples(fft[0].getLatencyInSamples());

    synth.allocateResorces(sampleRate, samplesPerBlock);
    fft[0].allocateResorces(sampleRate);
    fft[1].allocateResorces(sampleRate);
    
    fft[0].reset();
    fft[1].reset();

    reset();
}

void VocalSynthProcessor::releaseResources()
{
    // Under construction...

    synth.deallocateResources();
}

void VocalSynthProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    // Under construction...

    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // clears any output channels that don't contain input data
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    splitBufferByEvents(buffer, midiMessages);

    // Detects change in any of the apvts parameters.
    // The variable parametersChanged changes trough the event valueTreePropertyChanged, executed in the GUI thread (located at Common.h)
    bool expected = true;
    if (parametersChanged.compare_exchange_strong(expected, false)) 
        updateParam();
}


void VocalSynthProcessor::render(juce::AudioBuffer<float>& buffer, int sampleCount, int bufferOffset)
{
    // Under construction...

    float* outputBuffers[2] = {nullptr, nullptr};

    outputBuffers[0] = buffer.getWritePointer(0) + bufferOffset;
    if(getTotalNumOutputChannels() > 1)
        outputBuffers[1] = buffer.getWritePointer(1) + bufferOffset;
    
    synth.render(outputBuffers, sampleCount, gain);
    fft[0].processBlock(outputBuffers[0], sampleCount);
    fft[1].processBlock(outputBuffers[1], sampleCount);
}

void VocalSynthProcessor::reset(){
    synth.reset();
}



// * ------- MIDI ------- * //

bool VocalSynthProcessor::acceptsMidi() const { return true; }
bool VocalSynthProcessor::producesMidi() const { return false; }
bool VocalSynthProcessor::isMidiEffect() const { return false; }

void VocalSynthProcessor::splitBufferByEvents(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) 
{
    int bufferOffset = 0;

    for(const juce::MidiMessageMetadata metadata : midiMessages){
        // Render the audio that happens before this event (if any)
        int samplesThisSegment = metadata.samplePosition - bufferOffset;
        if(samplesThisSegment > 0){
            render(buffer, samplesThisSegment, bufferOffset);
            bufferOffset += samplesThisSegment;
        }

        // Handle the event. Ignore MIDI messages such as sysex.
        if(metadata.numBytes <= 3){
            uint8_t data1 = (metadata.numBytes >= 2) ? metadata.data[1] : 0;
            uint8_t data2 = (metadata.numBytes == 3) ? metadata.data[2] : 0;
            handleMidi(metadata.data[0], data1, data2);
        }
    }

    // Render the audio after the last MIDI event. 
    // If there were no MIDI events at all, this renders the entire buffer.
    int samplesLastSegment = buffer.getNumSamples() - bufferOffset;
    if(samplesLastSegment > 0)
        render(buffer, samplesLastSegment, bufferOffset);
    
    midiMessages.clear();
}


void VocalSynthProcessor::handleMidi(uint8_t data0, uint8_t data1, uint8_t data2)
{
    synth.handleMidi(data0, data1, data2);
}


// * ------- GUI ------- * //

juce::AudioProcessorEditor* VocalSynthProcessor::createEditor() { return new VocalSynthEditor (*this, apvts); }
bool VocalSynthProcessor::hasEditor() const { return true; }



// * ------- Preset Management ------- * //

void VocalSynthProcessor::createPrograms() 
{
    presets.emplace_back(Preset("Default", 1.f, 500.f, 750.f));
    presets.emplace_back(Preset("/i/", 1.f, 294.f, 2344.f));
}

int VocalSynthProcessor::getNumPrograms()
{
    return int(presets.size());
}

int VocalSynthProcessor::getCurrentProgram()
{
    return currentProgram;
}

void VocalSynthProcessor::setCurrentProgram (int index)
{
    juce::RangedAudioParameter* params[NUM_PARAMS] = {
        gainParam,
        formant1Param,
        formant2Param
    };

    Preset& preset = presets[(unsigned int)index];


    for(long unsigned int i=0; i<NUM_PARAMS; i++)
        params[i]->setValueNotifyingHost(params[i]->convertTo0to1(preset[i]));

    currentProgram = index; // not validanting index because a bad value can only be 
                            // provided by the programmer, so it should break
}

const juce::String VocalSynthProcessor::getProgramName (int index)
{
    return {presets[(unsigned int)index].name};
}

void VocalSynthProcessor::changeProgramName (int index, const juce::String& newName)
{
    // this plugin won't allow that
    juce::ignoreUnused(index, newName);
}


// * ---- Parameters ---- * //

juce::AudioProcessorValueTreeState::ParameterLayout VocalSynthProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        ParamID::gain,
        "Gain",
        juce::NormalisableRange(0.f, 2.f),
        1.0f
    ));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        ParamID::f1,
        "Formant 1",
        juce::NormalisableRange(250.f, 2500.f), // probably should take a look into this range
        500.0f  // random value
    ));
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        ParamID::f2,
        "Formant 2",
        juce::NormalisableRange(250.f, 2500.f), // probably should take a look into this range
        750.0f  //random value
    ));

    return layout;
}


void VocalSynthProcessor::valueTreePropertyChanged(juce::ValueTree&, const juce::Identifier&) 
{
        parametersChanged.store(true);
}


// Updates parameters according to the apvts values - AUDIO THREAD!!!
void VocalSynthProcessor::updateParam() 
{
    smoother.setCurrentAndTargetValue(gainParam->get()); // look into this for the formants!

    gain = gainParam->get();
    formant1 = formant1Param->get();
    formant2 = formant2Param->get();

    fft[0].setFormants(formant1, formant2);
    fft[1].setFormants(formant1, formant2);
}


void VocalSynthProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    copyXmlToBinary(*apvts.copyState().createXml(), destData);
}

void VocalSynthProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));

    if (xml.get() != nullptr && xml->hasTagName(apvts.state.getType())) {
        apvts.replaceState(juce::ValueTree::fromXml(*xml));
        parametersChanged.store(true);
    }
}

template<typename T>
void VocalSynthProcessor::castParameter(juce::AudioProcessorValueTreeState& apvts, const juce::ParameterID& id, T& destination)
{
    destination = dynamic_cast<T>(apvts.getParameter(id.getParamID())); // T is infered
    jassert(destination); // Debug only
}

// * ------ General ------ * //

// Creates plugin
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new VocalSynthProcessor(); }

const juce::String VocalSynthProcessor::getName() const { return "VocalSynth"; }
double VocalSynthProcessor::getTailLengthSeconds() const { return 0.0; }


bool VocalSynthProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}