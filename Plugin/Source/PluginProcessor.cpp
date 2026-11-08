#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "Debug.h"


VocalSynthProcessor::VocalSynthProcessor() : AudioProcessor (BusesProperties()
                                                // Define plugin as stereo
                                                .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                                                .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
    Debug::log("Hello, world!");
    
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
    // to-do!!!

    // Use this method as the place to do any pre-playback
    // initialisation that you need..
}

void VocalSynthProcessor::releaseResources()
{
    // to-do!!!

    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

void VocalSynthProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    // to-do!!!

    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    // This is the place where you'd normally do the guts of your plugin's
    // audio processing...
    // Make sure to reset the state if your inner loop is processing
    // the samples and the outer loop is handling the channels.
    // Alternatively, you can process the samples with the channels
    // interleaved by keeping the same state.
    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer (channel);

        // ..do something to the data...
    }
}



// * ------- MIDI ------- * //

bool VocalSynthProcessor::acceptsMidi() const { return true; }
bool VocalSynthProcessor::producesMidi() const { return false; }
bool VocalSynthProcessor::isMidiEffect() const { return false; }



// * ------- GUI ------- * //

juce::AudioProcessorEditor* VocalSynthProcessor::createEditor()
{
    return new VocalSynthEditor (*this, apvts);
}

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


// Updates parameters according to the apvts values - AUDIO THREAD!!!
void VocalSynthProcessor::updateParam() {
    smoother.setCurrentAndTargetValue(gainParam->get()); // look into this for the formants!

    gain = gainParam->get();
    formant1 = formant1Param->get();
    formant2 = formant2Param->get();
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
        // parametersChanged.store(true);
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