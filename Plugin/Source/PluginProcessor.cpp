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
    castParameter(apvts, ParamID::f3,   formant3Param);
    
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
    presets.emplace_back(Preset("Default", 1.f, 500.f, 750.f, 2000.f));
    presets.emplace_back(Preset("/a/", 1.f, 713.f, 1366.f, 2436.f)); 
    presets.emplace_back(Preset("/ã/", 1.f, 510.f, 1235.f, 2337.f));
    presets.emplace_back(Preset("/e/", 1.f, 403.f, 2084.f, 2808.f));
    presets.emplace_back(Preset("/ε/", 1.f, 525.f, 2264.f, 3192.f));
    presets.emplace_back(Preset("/ẽ/", 1.f, 510.f, 2200.f, 3569.f));
    presets.emplace_back(Preset("/i/", 1.f, 294.f, 2344.f, 2915.f));
    presets.emplace_back(Preset("/ĩ/", 1.f, 351.f, 2337.f, 3569.f));
    presets.emplace_back(Preset("/o/", 1.f, 426.f, 864.f, 2229.f));
    presets.emplace_back(Preset("/ɔ/", 1.f, 539.f, 858.f, 2366.f));
    presets.emplace_back(Preset("/õ2/", 1.f, 486.f, 987.f, 2362.f));
    presets.emplace_back(Preset("/u/", 1.f, 293.f, 713.f, 2357.f));
    presets.emplace_back(Preset("/ũ/", 1.f, 318.f, 900.f, 2371.f));
    
    // presets.emplace_back(Preset("/a2/", 1.f, 626.f, 1326.f, 2339.f)); 
    // presets.emplace_back(Preset("/ã2/", 1.f, 556.f, 1434.f, 2381.f));
    // presets.emplace_back(Preset("/ε2/", 1.f, 501.f, 1893.f, 2546.f));
    // presets.emplace_back(Preset("/ĩ2/", 1.f, 294.f, 2344.f, 3013.f));
    // presets.emplace_back(Preset("/ɔ2/", 1.f, 531.f, 994.f, 2295.f));
    // presets.emplace_back(Preset("/u2/", 1.f, 315.f, 678.f, 2357.f));
    
    // presets.emplace_back(Preset("/e/", 1.f, 336.f, 2003.f, 2830.f));
    // presets.emplace_back(Preset("/i/", 1.f, 249.f, 2148.f, 3308.f));
    // presets.emplace_back(Preset("/o/", 1.f, 365.f, 597.f, 2438.f));
    // presets.emplace_back(Preset("/õ/", 1.f, 510.f, 2438.f, 2975.f));
    // presets.emplace_back(Preset("/ũ/", 1.f, 235.f, 2192.f, 2699.f));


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
        formant2Param,
        formant3Param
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
    layout.add(std::make_unique<juce::AudioParameterFloat>(
        ParamID::f3,
        "Formant 3",
        juce::NormalisableRange(250.f, 2500.f), // probably should take a look into this range
        2000.0f  //random value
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
    formant3 = formant2Param->get();

    fft[0].setFormants(formant1, formant2, formant3);
    fft[1].setFormants(formant1, formant2, formant3);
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