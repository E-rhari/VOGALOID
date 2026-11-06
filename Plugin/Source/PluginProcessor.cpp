#include "PluginProcessor.h"
#include "PluginEditor.h"



VocalSynthProcessor::VocalSynthProcessor() : AudioProcessor (BusesProperties()
                                                // Define plugin as stereo
                                                .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                                                .withOutput ("Output", juce::AudioChannelSet::stereo(), true))
{
    // apvts.state.addListener(this);
    createPrograms();
    setCurrentProgram(0);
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

void VocalSynthProcessor::createPrograms() 
{
    presets.emplace_back(Preset("Default", 1.f, -1.f, -1.f));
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
    // Under construction...

    // not validanting index because if bad value can
    // only be provided by the programmer, so it should break
    currentProgram = index;

}

const juce::String VocalSynthProcessor::getProgramName (int index)
{
    return {presets[index].name};
}

void VocalSynthProcessor::changeProgramName (int index, const juce::String& newName)
{
    // this plugin won't allow that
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