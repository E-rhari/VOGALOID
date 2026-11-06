#include "PluginProcessor.h"
#include "PluginEditor.h"



VocalSynthProcessor::VocalSynthProcessor() : AudioProcessor (BusesProperties()
                                                // Define plugin as stereo
                                                .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                                                .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
    // apvts.state.addListener(this);
    // createPrograms();
    // setCurrentProgram(0);
}

VocalSynthProcessor::~VocalSynthProcessor()
{
    // apvts.state.removeListener(this);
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
    return new VocalSynthEditor (*this);
}

bool VocalSynthProcessor::hasEditor() const { return true; }



// * ------- Preset Management ------- * //

int VocalSynthProcessor::getNumPrograms()
{
    // to-do!!!!

    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int VocalSynthProcessor::getCurrentProgram()
{
    return 0;
    // return currentProgram;
}

void VocalSynthProcessor::setCurrentProgram (int index)
{
    // to-do!!!
}

const juce::String VocalSynthProcessor::getProgramName (int index)
{
    // to-do!!!!
    return {};
}

void VocalSynthProcessor::changeProgramName (int index, const juce::String& newName)
{
    // do nothing for now
    juce::ignoreUnused(index, newName);
}



// * ------ General ------ * //

// Creates plugin
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new VocalSynthProcessor(); }

const juce::String VocalSynthProcessor::getName() const { return "VocalSynth"; }
double VocalSynthProcessor::getTailLengthSeconds() const { return 0.0; }

void VocalSynthProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // to-do!!!

    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void VocalSynthProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // to-do!!!!

    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

bool VocalSynthProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}