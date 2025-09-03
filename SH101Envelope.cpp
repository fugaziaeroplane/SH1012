#include "SH101Envelope.h"

SH101Envelope::SH101Envelope()
{
}

void SH101Envelope::setSampleRate(double newSampleRate)
{
    sampleRate = newSampleRate;
}

void SH101Envelope::setAttackTime(float timeSeconds)
{
    attackTime = juce::jlimit(0.0015f, 4.0f, timeSeconds); // 1.5ms - 4s (SH-101 spec)
}

void SH101Envelope::setDecayTime(float timeSeconds)
{
    decayTime = juce::jlimit(0.002f, 10.0f, timeSeconds); // 2ms - 10s (SH-101 spec)
}

void SH101Envelope::setSustainLevel(float level)
{
    sustainLevel = juce::jlimit(0.0f, 1.0f, level); // 0 - 100%
}

void SH101Envelope::setReleaseTime(float timeSeconds)
{
    releaseTime = juce::jlimit(0.002f, 10.0f, timeSeconds); // 2ms - 10s (SH-101 spec)
}

float SH101Envelope::calculateRate(float timeSeconds) const
{
    if (timeSeconds <= 0.0f)
        return 0.0f;
    
    // SH-101 authentic timing ranges:
    // Attack: 1.5ms - 4 seconds
    // Decay/Release: 2ms - 10 seconds
    // Enforce minimum times for authentic analog behavior
    timeSeconds = juce::jmax(0.002f, timeSeconds); // Minimum 2ms for all stages
    
    // Exponential rate calculation with authentic analog curve
    // SH-101 uses exponential scaling for all time parameters
    float rate = 1.0f - std::exp(-3.0f / (timeSeconds * (float)sampleRate));
    
    // Clamp to prevent numerical issues
    return juce::jlimit(0.0001f, 0.9999f, rate);
}

void SH101Envelope::setStage(SH101EnvelopeStage newStage)
{
    stage = newStage;
    
    switch (stage)
    {
        case SH101EnvelopeStage::Idle:
            targetLevel = 0.0f;
            rate = 0.0f;
            break;
            
        case SH101EnvelopeStage::Attack:
        {
            targetLevel = 1.0f;
            // Use constant attack rate for authentic behavior
            // This allows smooth transitions from any current level
            rate = calculateRate(attackTime);
            break;
        }
            
        case SH101EnvelopeStage::Decay:
            targetLevel = sustainLevel;
            rate = calculateRate(decayTime);
            break;
            
        case SH101EnvelopeStage::Sustain:
            targetLevel = sustainLevel;
            rate = 0.0f; // No movement during sustain
            currentLevel = sustainLevel;
            break;
            
        case SH101EnvelopeStage::Release:
            targetLevel = 0.0f;
            rate = calculateRate(releaseTime);
            break;
    }
}

void SH101Envelope::noteOn()
{
    setStage(SH101EnvelopeStage::Attack);
}

void SH101Envelope::noteOff()
{
    setStage(SH101EnvelopeStage::Release);
}

void SH101Envelope::reset()
{
    currentLevel = 0.0f;
    setStage(SH101EnvelopeStage::Idle);
}

float SH101Envelope::process()
{
    switch (stage)
    {
        case SH101EnvelopeStage::Idle:
            return 0.0f;
            
        case SH101EnvelopeStage::Attack:
            // Exponential approach to target
            currentLevel += (targetLevel - currentLevel) * rate;
            
            // Switch to decay when we're close enough to peak
            if (currentLevel >= 0.99f)
            {
                currentLevel = 1.0f;
                setStage(SH101EnvelopeStage::Decay);
            }
            break;
            
        case SH101EnvelopeStage::Decay:
            // Exponential approach to sustain level
            currentLevel += (targetLevel - currentLevel) * rate;
            
            // Switch to sustain when close enough
            if (std::abs(currentLevel - sustainLevel) < 0.001f)
            {
                setStage(SH101EnvelopeStage::Sustain);
            }
            break;
            
        case SH101EnvelopeStage::Sustain:
            // Hold at sustain level
            currentLevel = sustainLevel;
            break;
            
        case SH101EnvelopeStage::Release:
            // Exponential approach to zero
            currentLevel += (targetLevel - currentLevel) * rate;
            
            // Go to idle when close enough to zero
            if (currentLevel <= 0.001f)
            {
                currentLevel = 0.0f;
                setStage(SH101EnvelopeStage::Idle);
            }
            break;
    }
    
    return juce::jlimit(0.0f, 1.0f, currentLevel);
}