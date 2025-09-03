#include "SH101Filter.h"

SH101Filter::SH101Filter()
{
}

void SH101Filter::setSampleRate(double newSampleRate)
{
    sampleRate = newSampleRate;
    updateCoefficients();
    
    // Initialize coefficient smoothing with very short ramp to prevent filter clicks
    coefficientSmoothing.reset(sampleRate, 0.001); // 1ms smoothing
    // Initialize with current coefficient
    float initialCoeff = juce::jlimit(0.0001f, 0.99f, cutoffFrequency / ((float)sampleRate * 0.5f));
    coefficientSmoothing.setCurrentAndTargetValue(initialCoeff);
}

void SH101Filter::setCutoffFrequency(float frequency)
{
    cutoffFrequency = juce::jlimit(10.0f, 20000.0f, frequency);
    updateCoefficients();
}

void SH101Filter::setResonance(float newResonance)
{
    resonance = juce::jlimit(0.0f, 1.0f, newResonance);
    updateCoefficients();
}

void SH101Filter::setKeyFollow(float follow)
{
    keyFollow = juce::jlimit(0.0f, 1.0f, follow);
}

void SH101Filter::setEnvelopeAmount(float amount)
{
    envelopeAmount = juce::jlimit(-1.0f, 1.0f, amount);
}

void SH101Filter::setLFOAmount(float amount)
{
    lfoAmount = juce::jlimit(-1.0f, 1.0f, amount);
}

void SH101Filter::setBaseNoteFrequency(float noteFreq)
{
    baseNoteFrequency = noteFreq;
}

void SH101Filter::reset()
{
    state1 = state2 = state3 = state4 = 0.0f;
    feedback = 0.0f;
}

void SH101Filter::updateCoefficients()
{
    // IR3109 authentic feedback characteristics
    // No Q compensation - allows true self-oscillation at max resonance
    feedback = resonance * 5.2f; // Adjusted for authentic IR3109 self-oscillation behavior
}

float SH101Filter::calculateActualCutoff(float envelopeValue, float lfoValue) const
{
    float actualCutoff = cutoffFrequency;
    
    // Apply key follow (tracks keyboard frequency)
    if (keyFollow > 0.0f)
    {
        float keyFollowAmount = (baseNoteFrequency / 440.0f); // Normalized to A4
        actualCutoff *= (1.0f + (keyFollowAmount - 1.0f) * keyFollow);
    }
    
    // Apply envelope modulation - authentic SH-101 range
    // Service manual: ADSR outputs 0-10V, affects IR3109 exponentially
    if (envelopeAmount != 0.0f)
    {
        float envMod = envelopeAmount * envelopeValue;
        // IR3109 responds exponentially to CV - authentic behavior
        actualCutoff *= std::pow(2.0f, envMod * 6.0f); // Up to 6 octaves like real SH-101
    }
    
    // Apply LFO modulation
    if (lfoAmount != 0.0f)
    {
        float lfoMod = lfoAmount * lfoValue;
        actualCutoff *= std::pow(2.0f, lfoMod * 2.0f); // Up to 2 octaves modulation
    }
    
    return juce::jlimit(10.0f, 20000.0f, actualCutoff);
}

float SH101Filter::process(float input, float envelopeValue, float lfoValue)
{
    float actualCutoff = calculateActualCutoff(envelopeValue, lfoValue);
    
    // IR3109 authentic coefficient calculation
    // The IR3109 uses exponential control over frequency with 300mV CV range
    float normalizedFreq = actualCutoff / (float)sampleRate;
    float targetCoeff = juce::jlimit(0.001f, 0.999f, normalizedFreq * juce::MathConstants<float>::twoPi);
    
    // Apply exponential curve like the real IR3109 chip
    targetCoeff = 1.0f - std::exp(-targetCoeff);
    targetCoeff = juce::jlimit(0.001f, 0.999f, targetCoeff);
    
    coefficientSmoothing.setTargetValue(targetCoeff);
    float coeff = coefficientSmoothing.getNextValue();
    
    // IR3109-style 4-pole lowpass filter with feedback
    // No Q compensation - characteristic volume drop at high resonance
    float inputWithFeedback = input - feedback * state4;
    
    // Add subtle analog behavior - filter overdrive when driven hard
    if (std::abs(inputWithFeedback) > 0.8f)
    {
        inputWithFeedback = std::tanh(inputWithFeedback * 1.2f) * 0.85f; // Gentle saturation
    }
    
    // Four cascaded one-pole lowpass stages with subtle component variations
    // IR3109 uses matched capacitors but real-world variations exist
    float stage1Coeff = coeff * 1.001f; // Tiny component tolerance simulation
    float stage2Coeff = coeff * 0.999f;
    float stage3Coeff = coeff * 1.002f;
    float stage4Coeff = coeff * 0.998f;
    
    state1 += stage1Coeff * (inputWithFeedback - state1);
    state2 += stage2Coeff * (state1 - state2);
    state3 += stage3Coeff * (state2 - state3);
    state4 += stage4Coeff * (state3 - state4);
    
    // IR3109 self-oscillation with diode limiting
    float output = state4;
    
    if (resonance > 0.95f)
    {
        // Self-oscillation mode: clean sine wave output
        float selfOscFreq = actualCutoff;
        selfOscPhase += 2.0f * juce::MathConstants<float>::pi * selfOscFreq / (float)sampleRate;
        if (selfOscPhase >= 2.0f * juce::MathConstants<float>::pi)
            selfOscPhase -= 2.0f * juce::MathConstants<float>::pi;
            
        float selfOsc = std::sin(selfOscPhase) * (resonance - 0.95f) * 15.0f;
        
        // IR3109 uses clipping diodes to ground for limiting
        // Provides controlled limiting without harsh distortion
        if (selfOsc > 0.7f) selfOsc = 0.7f + (selfOsc - 0.7f) * 0.1f; // Soft clip positive
        if (selfOsc < -0.7f) selfOsc = -0.7f + (selfOsc + 0.7f) * 0.1f; // Soft clip negative
        
        output += selfOsc;
    }
    
    // Characteristic IR3109 volume drop at high resonance (no Q compensation)
    if (resonance > 0.1f)
    {
        float volumeCompensation = 1.0f + resonance * 0.3f; // Slight compensation, not full
        output *= volumeCompensation;
    }
    
    return output;
}