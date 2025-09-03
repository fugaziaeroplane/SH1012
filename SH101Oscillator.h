#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <cmath>

enum class SH101Waveform
{
    Sawtooth,
    Pulse,
    Noise
};

enum class SH101OctaveRange
{
    Range16 = 0,  // 16'
    Range8 = 1,   // 8'
    Range4 = 2,   // 4'
    Range2 = 3    // 2'
};

class SH101Oscillator
{
public:
    SH101Oscillator();
    
    void setSampleRate(double sampleRate);
    void setFrequency(float frequency);
    void setOctaveRange(SH101OctaveRange range);
    void setPulseWidth(float width); // 0.0 to 1.0
    void setSubOscLevel(float level); // 0.0 to 1.0
    void setSubOscOctave(int octave); // 1 or 2 octaves down
    void setNoiseLevel(float level); // 0.0 to 1.0
    
    void reset();
    
    // Process and return mixed oscillator output
    float process();
    
    // Individual waveform outputs for testing
    float processSawtooth();
    float processPulse();
    float processNoise();
    float processSubOsc();

private:
    double sampleRate = 44100.0;
    float frequency = 440.0f;
    SH101OctaveRange octaveRange = SH101OctaveRange::Range8;
    
    // Oscillator state
    double mainPhase = 0.0;
    double subOscPhase = 0.0;
    float pulseWidth = 0.5f;
    
    // Smoothed parameters to prevent clicks
    juce::LinearSmoothedValue<float> frequencySmoothing;
    juce::LinearSmoothedValue<float> pulseWidthSmoothing;
    
    // Mix levels
    float subOscLevel = 0.0f;
    float noiseLevel = 0.0f;
    int subOscOctave = 1; // octaves down
    
    // Noise generator
    juce::Random noiseGenerator;
    
    // Calculate actual frequency based on range
    double getScaledFrequency() const;
    double getSmoothedScaledFrequency();
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SH101Oscillator)
};