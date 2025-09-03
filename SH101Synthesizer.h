#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include "SH101Voice.h"

class SH101Synthesizer
{
public:
    SH101Synthesizer();
    ~SH101Synthesizer() = default;

    void prepareToPlay(double sampleRate, int samplesPerBlock);
    void processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages);

    // Oscillator parameters
    void setOscillatorRange(SH101OctaveRange range);
    void setPulseWidth(float width);
    void setSubOscLevel(float level);
    void setSubOscOctave(int octave);
    void setNoiseLevel(float level);
    
    // Filter parameters  
    void setFilterCutoff(float frequency);
    void setFilterResonance(float resonance);
    void setFilterKeyFollow(float keyFollow);
    void setFilterEnvAmount(float amount);
    void setFilterLFOAmount(float amount);
    
    // Envelope parameters
    void setAttackTime(float time);
    void setDecayTime(float time);
    void setSustainLevel(float level);
    void setReleaseTime(float time);
    
    // LFO parameters
    void setLFOFrequency(float frequency);
    void setLFOWaveform(SH101LFOWaveform waveform);
    void setLFOToPitchAmount(float amount);
    void setLFOToPulseWidthAmount(float amount);
    
    // Global parameters
    void setPortamentoTime(float time);
    void setMasterVolume(float volume);

private:
    juce::Synthesiser synthesiser;
    double currentSampleRate = 44100.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SH101Synthesizer)
};