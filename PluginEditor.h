#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "SH101GUI.h"

class RolandSH101AudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    RolandSH101AudioProcessorEditor(RolandSH101AudioProcessor&);
    ~RolandSH101AudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    RolandSH101AudioProcessor& audioProcessor;
    std::unique_ptr<SH101GUI> sh101GUI;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(RolandSH101AudioProcessorEditor)
};