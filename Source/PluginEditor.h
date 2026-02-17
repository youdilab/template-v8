/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

//==============================================================================
/**
*/
class TemplateV8AudioProcessorEditor  : public juce::AudioProcessorEditor
, private juce::Slider::Listener
, private juce::Button::Listener
{
public:
    TemplateV8AudioProcessorEditor (TemplateV8AudioProcessor&, juce::AudioProcessorValueTreeState&);
    ~TemplateV8AudioProcessorEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    TemplateV8AudioProcessor& audioProcessor;
    
    juce::AudioProcessorValueTreeState& parametersRef;
    
    //UI elements
    juce::Slider sldVolumeLeft;
    juce::Slider sldVolumeRight;
    
    juce::TextButton btnReset;
    
    void sliderValueChanged(juce::Slider* slider) override;
    void buttonClicked(juce::Button* button) override;
    
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attchVolumeLeft;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attchVolumeRight;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TemplateV8AudioProcessorEditor)
};
