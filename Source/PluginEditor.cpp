/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
TemplateV8AudioProcessorEditor::TemplateV8AudioProcessorEditor (TemplateV8AudioProcessor& p)
    : AudioProcessorEditor (&p)
    , audioProcessor (p)
    , sldVolumeLeft(juce::Slider::SliderStyle::LinearHorizontal, juce::Slider::TextEntryBoxPosition::TextBoxBelow)
    , sldVolumeRight(juce::Slider::SliderStyle::LinearHorizontal, juce::Slider::TextEntryBoxPosition::TextBoxBelow)
{
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize (400, 300);
    
    sldVolumeLeft.setTextValueSuffix(" units");
    sldVolumeLeft.setRange(0.0, 100.0, 1.0);
    
    sldVolumeRight.setTextValueSuffix(" units");
    sldVolumeRight.setRange(0.0, 100.0, 1.0);
    
    addAndMakeVisible(sldVolumeLeft);
    addAndMakeVisible(sldVolumeRight);
}

TemplateV8AudioProcessorEditor::~TemplateV8AudioProcessorEditor()
{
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
}
