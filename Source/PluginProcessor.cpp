/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
TemplateV8AudioProcessor::TemplateV8AudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
, parameters(*this, nullptr, juce::Identifier("valueTree"), createParameterLayout())
, paramReadVolumeLeft(parameters.getRawParameterValue(config::params::volumeLeft.id))
, paramReadVolumeRight(parameters.getRawParameterValue(config::params::volumeRight.id))
, paramVolumeLeft(parameters.getParameter(config::params::volumeLeft.id))
, paramVolumeRight(parameters.getParameter(config::params::volumeRight.id))
{
}

TemplateV8AudioProcessor::~TemplateV8AudioProcessor()
{
}

//==============================================================================
const juce::String TemplateV8AudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool TemplateV8AudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool TemplateV8AudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool TemplateV8AudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double TemplateV8AudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int TemplateV8AudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int TemplateV8AudioProcessor::getCurrentProgram()
{
    return 0;
}

void TemplateV8AudioProcessor::setCurrentProgram (int index)
{
}

const juce::String TemplateV8AudioProcessor::getProgramName (int index)
{
    return {};
}

void TemplateV8AudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void TemplateV8AudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
}

void TemplateV8AudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool TemplateV8AudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void TemplateV8AudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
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

    //reading parameter values
    volumes[0] = paramReadVolumeLeft->load();
    volumes[1] = paramReadVolumeRight->load();
    
    // This is the place where you'd normally do the guts of your plugin's
    // audio processing...
    // Make sure to reset the state if your inner loop is processing
    // the samples and the outer loop is handling the channels.
    // Alternatively, you can process the samples with the channels
    // interleaved by keeping the same state.
    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer (channel);

        for (int sample = 0; sample < buffer.getNumSamples(); sample++)
        {
            channelData[sample] = channelData[sample] * volumes[channel];
        }
    }
    
    juce::Logger::writeToLog("Process Block Left Volume: "+juce::String(volumes[0]));
    juce::Logger::writeToLog("Process Block Right Volume: "+juce::String(volumes[1]));
}

//==============================================================================
bool TemplateV8AudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* TemplateV8AudioProcessor::createEditor()
{
    return new TemplateV8AudioProcessorEditor (*this, parameters);
}

//==============================================================================
void TemplateV8AudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
}

void TemplateV8AudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.
}

void TemplateV8AudioProcessor::setFloatParameterValue(juce::RangedAudioParameter* parameter, float newValue)
{
    jassert(parameter!=nullptr);
    
    const float newValueNormalized = parameter->convertTo0to1(newValue);
    
    parameter->beginChangeGesture();
    parameter->setValueNotifyingHost(newValueNormalized);
    parameter->endChangeGesture();
}

//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new TemplateV8AudioProcessor();
}

juce::AudioProcessorValueTreeState::ParameterLayout TemplateV8AudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout params;
    
    //addition parameters to value tree state
    
    //Volume Left
    params.add(std::make_unique<juce::AudioParameterFloat>(
                                                           juce::ParameterID{config::params::volumeLeft.id, config::params::volumeLeft.version},
                                                           config::params::volumeLeft.name,
                                                           config::params::volumeLeft.minValue,
                                                           config::params::volumeLeft.maxValue,
                                                           config::params::volumeLeft.defaultValue
                                                           )
               );
    
    //Volume Right
    params.add(std::make_unique<juce::AudioParameterFloat>(
                                                           juce::ParameterID{config::params::volumeRight.id, config::params::volumeRight.version},
                                                           config::params::volumeRight.name,
                                                           config::params::volumeRight.minValue,
                                                           config::params::volumeRight.maxValue,
                                                           config::params::volumeRight.defaultValue)
               );
    
    return params;
}
