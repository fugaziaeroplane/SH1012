#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <cmath>

enum class SH101LFOWaveform
{
    Sine,
    Square, 
    SampleAndHold,
    Noise
};

// SH-101 LFO - can modulate pitch, pulse width, and filter
class SH101LFO
{
public:
    SH101LFO();
    
    void setSampleRate(double sampleRate);
    void setFrequency(float frequency); // 0.1 Hz - 30 Hz (SH-101 spec)
    void setWaveform(SH101LFOWaveform waveform);
    
    void reset();
    float process();
    
    // Get current LFO value for different modulation targets
    float getValue() const { return currentValue; }

private:
    double sampleRate = 44100.0;
    float frequency = 1.0f;
    SH101LFOWaveform waveform = SH101LFOWaveform::Sine;
    
    // LFO state
    double phase = 0.0;
    float currentValue = 0.0f;
    
    // Sample and hold state
    float sampleHoldValue = 0.0f;
    double sampleHoldTimer = 0.0;
    
    // Noise generator for noise and S&H
    juce::Random noiseGenerator;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SH101LFO)
};