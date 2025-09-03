#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include "SH101Oscillator.h"
#include "SH101Filter.h"
#include "SH101Envelope.h"
#include "SH101LFO.h"

class SH101Voice : public juce::SynthesiserVoice
{
public:
    SH101Voice();
    
    bool canPlaySound(juce::SynthesiserSound* sound) override;
    
    void startNote(int midiNoteNumber, float velocity,
                   juce::SynthesiserSound* sound,
                   int currentPitchWheelPosition) override;
    
    void stopNote(float velocity, bool allowTailOff) override;
    
    void pitchWheelMoved(int newPitchWheelValue) override;
    void controllerMoved(int controllerNumber, int newControllerValue) override;
    
    void renderNextBlock(juce::AudioBuffer<float>& outputBuffer,
                        int startSample, int numSamples) override;

    // Parameter setters - called from processor
    void setOscillatorRange(SH101OctaveRange range);
    void setPulseWidth(float width);
    void setSubOscLevel(float level);
    void setSubOscOctave(int octave);
    void setNoiseLevel(float level);
    
    void setFilterCutoff(float frequency);
    void setFilterResonance(float resonance);
    void setFilterKeyFollow(float keyFollow);
    void setFilterEnvAmount(float amount);
    void setFilterLFOAmount(float amount);
    
    void setAttackTime(float time);
    void setDecayTime(float time);
    void setSustainLevel(float level);
    void setReleaseTime(float time);
    
    void setLFOFrequency(float frequency);
    void setLFOWaveform(SH101LFOWaveform waveform);
    void setLFOToPitchAmount(float amount);
    void setLFOToPulseWidthAmount(float amount);
    
    void setPortamentoTime(float time);
    void setMasterVolume(float volume);

private:
    SH101Oscillator oscillator;
    SH101Filter filter;
    SH101Envelope envelope;
    SH101LFO lfo;
    
    // Voice parameters
    float velocity = 1.0f;
    float masterVolume = 0.7f;
    
    // Portamento
    float currentFrequency = 440.0f;
    float targetFrequency = 440.0f;
    float portamentoRate = 0.0f;
    bool usePortamento = false;
    bool isFirstNote = true;
    
    // LFO modulation amounts
    float lfoToPitchAmount = 0.0f;     // -1 to +1
    float lfoToPulseWidthAmount = 0.0f; // -1 to +1
    
    // DC blocking filter
    float dcBlockerX1 = 0.0f;
    float dcBlockerY1 = 0.0f;
    
    // Removed crossfade mechanism - relying on frequency smoothing and envelope control
    
    // Removed amplitude smoothing - envelope handles all amplitude control
    
    void updatePortamento();
    float processDCBlocker(float input);
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SH101Voice)
};

class SH101Sound : public juce::SynthesiserSound
{
public:
    SH101Sound() {}

    bool appliesToNote(int midiNoteNumber) override { return true; }
    bool appliesToChannel(int midiChannel) override { return true; }

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SH101Sound)
};