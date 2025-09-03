#include "SH101LFO.h"

SH101LFO::SH101LFO()
{
    noiseGenerator.setSeedRandomly();
}

void SH101LFO::setSampleRate(double newSampleRate)
{
    sampleRate = newSampleRate;
}

void SH101LFO::setFrequency(float newFrequency)
{
    frequency = juce::jlimit(0.1f, 30.0f, newFrequency); // SH-101 spec: 0.1 Hz - 30 Hz
}

void SH101LFO::setWaveform(SH101LFOWaveform newWaveform)
{
    waveform = newWaveform;
    
    // Reset sample and hold when switching to/from S&H
    if (waveform == SH101LFOWaveform::SampleAndHold)
    {
        sampleHoldValue = noiseGenerator.nextFloat() * 2.0f - 1.0f;
        sampleHoldTimer = 0.0;
    }
}

void SH101LFO::reset()
{
    phase = 0.0;
    currentValue = 0.0f;
    sampleHoldValue = 0.0f;
    sampleHoldTimer = 0.0;
}

float SH101LFO::process()
{
    double phaseIncrement = frequency / sampleRate;
    phase += phaseIncrement;
    
    if (phase >= 1.0)
        phase -= 1.0;
    
    switch (waveform)
    {
        case SH101LFOWaveform::Sine:
            // SH-101 LFO sine wave with subtle analog character
            currentValue = std::sin(2.0 * juce::MathConstants<double>::pi * phase);
            // Add tiny harmonic distortion for analog feel
            currentValue += std::sin(4.0 * juce::MathConstants<double>::pi * phase) * 0.02f;
            break;
            
        case SH101LFOWaveform::Square:
        {
            // Analog square wave with slight slew rate limiting
            float targetSquare = (phase < 0.5) ? 1.0f : -1.0f;
            currentValue += (targetSquare - currentValue) * 0.8f; // Slight smoothing
            break;
        }
            
        case SH101LFOWaveform::SampleAndHold:
            // Update sample and hold value at LFO frequency
            sampleHoldTimer += phaseIncrement;
            if (sampleHoldTimer >= 1.0)
            {
                sampleHoldValue = noiseGenerator.nextFloat() * 2.0f - 1.0f;
                sampleHoldTimer -= 1.0;
            }
            currentValue = sampleHoldValue;
            break;
            
        case SH101LFOWaveform::Noise:
            // Filtered noise - update every sample but with some smoothing
            float newNoise = noiseGenerator.nextFloat() * 2.0f - 1.0f;
            currentValue += (newNoise - currentValue) * 0.1f; // Simple lowpass
            break;
    }
    
    return juce::jlimit(-1.0f, 1.0f, currentValue);
}