/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
TemplateV8AudioProcessorEditor::TemplateV8AudioProcessorEditor (TemplateV8AudioProcessor& p, juce::AudioProcessorValueTreeState& parametersIn)
    : AudioProcessorEditor (&p)
    , audioProcessor (p)
    , parametersRef(parametersIn)
    , sldVolumeLeft(juce::Slider::SliderStyle::LinearHorizontal, juce::Slider::TextEntryBoxPosition::TextBoxBelow)
    , sldVolumeRight(juce::Slider::SliderStyle::LinearHorizontal, juce::Slider::TextEntryBoxPosition::TextBoxBelow)
    , btnReset(juce::String("Reset"))
    , attchVolumeLeft(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parametersIn,config::params::volumeLeft.id,sldVolumeLeft))
    , attchVolumeRight(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(parametersIn,config::params::volumeRight.id,sldVolumeRight))
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (400, 300);
    
    sldVolumeLeft.setTextValueSuffix(" units");
    sldVolumeLeft.addListener(this);
    
    sldVolumeRight.setTextValueSuffix(" units");
    sldVolumeRight.addListener(this);
    
    addAndMakeVisible(sldVolumeLeft);
    addAndMakeVisible(sldVolumeRight);
    
    addAndMakeVisible(btnReset);
    btnReset.addListener(this);
}

TemplateV8AudioProcessorEditor::~TemplateV8AudioProcessorEditor()
{
    sldVolumeLeft.removeListener(this);
    sldVolumeRight.removeListener(this);
    
    btnReset.removeListener(this);
}

//==============================================================================
void TemplateV8AudioProcessorEditor::paint (juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
    g.fillAll (getLookAndFeel().findColour (juce::ResizableWindow::backgroundColourId));

    g.setColour (juce::Colours::white);
    g.setFont (juce::FontOptions (15.0f));
    g.drawFittedText ("Stereo Volume", juce::Rectangle(10, 10, getWidth(), 30), juce::Justification::centred, 1);
}

void TemplateV8AudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
    
    sldVolumeLeft.setBounds(40, 50, 300, 50);
    sldVolumeRight.setBounds(40, 130, 300, 50);
    
    btnReset.setBounds(40, 210, 100, 50);
}


void TemplateV8AudioProcessorEditor::sliderValueChanged(juce::Slider* slider)
{
    if(slider == &sldVolumeLeft)
    {
        juce::Logger::writeToLog(juce::String(sldVolumeLeft.getValue()));
    }
    else if (slider == &sldVolumeRight)
    {
        juce::Logger::writeToLog(juce::String(sldVolumeRight.getValue()));
    }
}

void TemplateV8AudioProcessorEditor::buttonClicked(juce::Button* button)
{
    if(button == &btnReset)
    {        
        audioProcessor.setFloatParameterValue(parametersRef.getParameter(config::params::volumeLeft.id), config::params::volumeLeft.defaultValue);
        audioProcessor.setFloatParameterValue(parametersRef.getParameter(config::params::volumeRight.id), config::params::volumeRight.defaultValue);
    }
}
