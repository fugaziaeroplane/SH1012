#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <cmath>

enum class SH101EnvelopeStage
{
    Idle,
    Attack,
    Decay,
    Sustain,
    Release
};

// SH-101 style ADSR envelope - shared between VCF and VCA
class SH101Envelope
{
public:
    SH101Envelope();
    
    void setSampleRate(double sampleRate);
    
    // SH-101 envelope times (based on service manual specs)
    void setAttackTime(float timeSeconds);  // 1.5ms - 4s
    void setDecayTime(float timeSeconds);   // 2ms - 10s  
    void setSustainLevel(float level);      // 0 - 100%
    void setReleaseTime(float timeSeconds); // 2ms - 10s
    
    void noteOn();
    void noteOff();
    void reset();
    
    float process();
    bool isActive() const { return stage != SH101EnvelopeStage::Idle; }
    SH101EnvelopeStage getStage() const { return stage; }
    float getCurrentLevel() const { return currentLevel; }

private:
    double sampleRate = 44100.0;
    
    // Envelope parameters (times in seconds)
    float attackTime = 0.01f;   // 10ms default
    float decayTime = 0.3f;     // 300ms default
    float sustainLevel = 0.7f;  // 70% default
    float releaseTime = 0.5f;   // 500ms default
    
    // Internal state
    SH101EnvelopeStage stage = SH101EnvelopeStage::Idle;
    float currentLevel = 0.0f;
    float targetLevel = 0.0f;
    float rate = 0.0f;
    
    // Calculate rate for exponential curves
    float calculateRate(float timeSeconds) const;
    void setStage(SH101EnvelopeStage newStage);
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SH101Envelope)
};