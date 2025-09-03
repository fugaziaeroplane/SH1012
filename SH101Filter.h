#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <cmath>

// SH-101 IR3109 filter emulation
class SH101Filter
{
public:
    SH101Filter();
    
    void setSampleRate(double sampleRate);
    void setCutoffFrequency(float frequency); // 10Hz - 20kHz
    void setResonance(float resonance); // 0.0 to 1.0 (self-oscillation at 1.0)
    void setKeyFollow(float keyFollow); // 0.0 to 1.0
    void setEnvelopeAmount(float amount); // -1.0 to 1.0
    void setLFOAmount(float amount); // -1.0 to 1.0
    
    void setBaseNoteFrequency(float noteFreq); // For key follow
    
    void reset();
    float process(float input, float envelopeValue = 0.0f, float lfoValue = 0.0f);
    
    // For self-oscillation testing
    bool isSelfOscillating() const { return resonance > 0.95f; }

private:
    double sampleRate = 44100.0;
    float cutoffFrequency = 1000.0f;
    float resonance = 0.0f;
    float keyFollow = 0.0f;
    float envelopeAmount = 0.0f;
    float lfoAmount = 0.0f;
    float baseNoteFrequency = 440.0f;
    
    // IR3109-style state variables filter
    // Four cascaded one-pole filters for 24dB/octave response
    float state1 = 0.0f, state2 = 0.0f, state3 = 0.0f, state4 = 0.0f;
    float feedback = 0.0f;
    
    // Self-oscillation phase (non-static)
    float selfOscPhase = 0.0f;
    
    // Smoothing for coefficient to prevent filter clicks
    juce::LinearSmoothedValue<float> coefficientSmoothing;
    
    // Calculate filter coefficients
    void updateCoefficients();
    float calculateActualCutoff(float envelopeValue, float lfoValue) const;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SH101Filter)
};