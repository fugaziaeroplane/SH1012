#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include "SH101Synthesizer.h"

class RolandSH101AudioProcessor : public juce::AudioProcessor, private juce::AudioProcessorParameter::Listener
{
public:
    RolandSH101AudioProcessor();
    ~RolandSH101AudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

   #ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
   #endif

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Parameters
    juce::AudioParameterFloat* masterVolumeParam;
    juce::AudioParameterChoice* oscRangeParam;
    juce::AudioParameterFloat* pulseWidthParam;
    juce::AudioParameterFloat* subOscLevelParam;
    juce::AudioParameterChoice* subOscOctaveParam;
    juce::AudioParameterFloat* noiseLevelParam;
    
    juce::AudioParameterFloat* filterCutoffParam;
    juce::AudioParameterFloat* filterResonanceParam;
    juce::AudioParameterFloat* filterKeyFollowParam;
    juce::AudioParameterFloat* filterEnvAmountParam;
    juce::AudioParameterFloat* filterLFOAmountParam;
    
    juce::AudioParameterFloat* attackTimeParam;
    juce::AudioParameterFloat* decayTimeParam;
    juce::AudioParameterFloat* sustainLevelParam;
    juce::AudioParameterFloat* releaseTimeParam;
    
    juce::AudioParameterFloat* lfoFrequencyParam;
    juce::AudioParameterChoice* lfoWaveformParam;
    juce::AudioParameterFloat* lfoToPitchParam;
    juce::AudioParameterFloat* lfoToPulseWidthParam;
    
    juce::AudioParameterFloat* portamentoTimeParam;

private:
    SH101Synthesizer sh101Synth;
    
    // AudioProcessorParameter::Listener interface
    void parameterValueChanged(int parameterIndex, float newValue) override;
    void parameterGestureChanged(int parameterIndex, bool gestureIsStarting) override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(RolandSH101AudioProcessor)
};