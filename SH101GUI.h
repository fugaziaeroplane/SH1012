#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class SH101GUI : public juce::Component, public juce::Timer, 
                 public juce::Slider::Listener, public juce::ComboBox::Listener
{
public:
    SH101GUI(RolandSH101AudioProcessor& processor);
    ~SH101GUI() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    RolandSH101AudioProcessor& audioProcessor;
    
    // Oscillator controls
    juce::Slider masterVolumeSlider;
    juce::ComboBox oscRangeCombo;
    juce::Slider pulseWidthSlider;
    juce::Slider subOscLevelSlider;
    juce::ComboBox subOscOctaveCombo;
    juce::Slider noiseLevelSlider;
    
    // Filter controls
    juce::Slider filterCutoffSlider;
    juce::Slider filterResonanceSlider;
    juce::Slider filterKeyFollowSlider;
    juce::Slider filterEnvAmountSlider;
    juce::Slider filterLFOAmountSlider;
    
    // Envelope controls
    juce::Slider attackSlider;
    juce::Slider decaySlider;
    juce::Slider sustainSlider;
    juce::Slider releaseSlider;
    
    // LFO controls
    juce::Slider lfoFrequencySlider;
    juce::ComboBox lfoWaveformCombo;
    juce::Slider lfoToPitchSlider;
    juce::Slider lfoToPulseWidthSlider;
    
    // Global controls
    juce::Slider portamentoSlider;
    
    // Labels
    juce::Label masterVolumeLabel, oscRangeLabel, pulseWidthLabel;
    juce::Label subOscLevelLabel, subOscOctaveLabel, noiseLevelLabel;
    juce::Label filterCutoffLabel, filterResonanceLabel, filterKeyFollowLabel;
    juce::Label filterEnvAmountLabel, filterLFOAmountLabel;
    juce::Label attackLabel, decayLabel, sustainLabel, releaseLabel;
    juce::Label lfoFrequencyLabel, lfoWaveformLabel, lfoToPitchLabel, lfoToPulseWidthLabel;
    juce::Label portamentoLabel;
    
    // Timer callback for parameter updates
    void timerCallback() override;
    
    // Listeners
    void sliderValueChanged(juce::Slider* slider) override;
    void comboBoxChanged(juce::ComboBox* comboBox) override;
    
    // Helper methods
    void setupSlider(juce::Slider& slider, juce::Label& label, const juce::String& labelText);
    void setupComboBox(juce::ComboBox& combo, juce::Label& label, const juce::String& labelText);
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SH101GUI)
};