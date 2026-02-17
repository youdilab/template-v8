/*
  ==============================================================================

    Config.h

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>

namespace config
{
    namespace params
    {
        struct audioParameterFloat
        {
            const juce::String id;
            const int version;
            
            const juce::String name;
            
            const float minValue;
            const float maxValue;
            const float defaultValue;
        };

        static const audioParameterFloat volumeLeft{"volumeLeft", 1, "Volume L", 0.0f, 100.0f, 25.0f};
        static const audioParameterFloat volumeRight{"volumeRight", 1, "Volume R", 0.0f, 100.0f, 25.0f};
    }
}
