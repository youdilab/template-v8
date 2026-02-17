/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "Config.h"

//==============================================================================
/**
*/
class TemplateV8AudioProcessor  : public juce::AudioProcessor
{
public:
    //==============================================================================
    TemplateV8AudioProcessor();
    ~TemplateV8AudioProcessor() override;

    //==============================================================================
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
   #endif

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    //==============================================================================
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    void setFloatParameterValue(juce::RangedAudioParameter* parameter, float newValue);
private:
    //value tree state
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    juce::AudioProcessorValueTreeState parameters;
    
    //parameter reading
    std::atomic<float>* paramReadVolumeLeft{nullptr};
    std::atomic<float>* paramReadVolumeRight{nullptr};
    
    //parmeter value updating
    juce::RangedAudioParameter* paramVolumeLeft;
    juce::RangedAudioParameter* paramVolumeRight;
    
    std::array<float, 2> volumes;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TemplateV8AudioProcessor)
};
