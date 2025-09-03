#include "SH101Oscillator.h"

SH101Oscillator::SH101Oscillator()
{
    noiseGenerator.setSeedRandomly();
}

void SH101Oscillator::setSampleRate(double newSampleRate)
{
    sampleRate = newSampleRate;
    
    // Initialize smoothing with longer ramps to prevent clicks during rapid frequency changes
    frequencySmoothing.reset(sampleRate, 0.020); // 20ms smoothing for anti-click
    pulseWidthSmoothing.reset(sampleRate, 0.002); // 2ms smoothing
    
    // Set current values
    frequencySmoothing.setCurrentAndTargetValue(frequency);
    pulseWidthSmoothing.setCurrentAndTargetValue(pulseWidth);
}

void SH101Oscillator::setFrequency(float newFrequency)
{
    frequency = newFrequency;
    frequencySmoothing.setTargetValue(newFrequency);
}

void SH101Oscillator::setOctaveRange(SH101OctaveRange range)
{
    octaveRange = range;
}

void SH101Oscillator::setPulseWidth(float width)
{
    pulseWidth = juce::jlimit(0.05f, 0.95f, width);
    pulseWidthSmoothing.setTargetValue(pulseWidth);
}

void SH101Oscillator::setSubOscLevel(float level)
{
    subOscLevel = juce::jlimit(0.0f, 1.0f, level);
}

void SH101Oscillator::setSubOscOctave(int octave)
{
    subOscOctave = juce::jlimit(1, 2, octave);
}

void SH101Oscillator::setNoiseLevel(float level)
{
    noiseLevel = juce::jlimit(0.0f, 1.0f, level);
}

void SH101Oscillator::reset()
{
    mainPhase = 0.0;
    subOscPhase = 0.0;
}

double SH101Oscillator::getScaledFrequency() const
{
    double scaledFreq = frequency;
    
    switch (octaveRange)
    {
        case SH101OctaveRange::Range16: scaledFreq *= 0.5;   break; // 16' = -1 octave
        case SH101OctaveRange::Range8:  scaledFreq *= 1.0;   break; // 8' = normal
        case SH101OctaveRange::Range4:  scaledFreq *= 2.0;   break; // 4' = +1 octave  
        case SH101OctaveRange::Range2:  scaledFreq *= 4.0;   break; // 2' = +2 octaves
    }
    
    return scaledFreq;
}

double SH101Oscillator::getSmoothedScaledFrequency()
{
    double smoothedFreq = frequencySmoothing.getNextValue();
    
    switch (octaveRange)
    {
        case SH101OctaveRange::Range16: smoothedFreq *= 0.5;   break; // 16' = -1 octave
        case SH101OctaveRange::Range8:  smoothedFreq *= 1.0;   break; // 8' = normal
        case SH101OctaveRange::Range4:  smoothedFreq *= 2.0;   break; // 4' = +1 octave  
        case SH101OctaveRange::Range2:  smoothedFreq *= 4.0;   break; // 2' = +2 octaves
    }
    
    return smoothedFreq;
}

float SH101Oscillator::processSawtooth()
{
    double scaledFreq = getSmoothedScaledFrequency();
    double phaseIncrement = scaledFreq / sampleRate;
    
    mainPhase += phaseIncrement;
    if (mainPhase >= 1.0)
        mainPhase -= 1.0;
    
    // CEM3340 sawtooth: 0→10V output (2/3 positive supply at +15V)
    // Add subtle analog imperfection for authenticity
    float baseOutput = (float)(2.0 * mainPhase - 1.0);
    
    // Add tiny amount of temperature-stable analog character
    // CEM3340 was highly temperature-compensated but not perfect
    float subtleNonlinearity = baseOutput * baseOutput * baseOutput * 0.003f; // Very subtle cubic
    
    return baseOutput + subtleNonlinearity;
}

float SH101Oscillator::processPulse()
{
    // Use smoothed pulse width to prevent clicks
    float smoothedPW = pulseWidthSmoothing.getNextValue();
    
    // CEM3340 pulse: 0→13.7V output (positive supply minus 1.3V at +15V)
    // Linear PWM response with minimal frequency modulation
    float pulseOutput = (mainPhase < smoothedPW) ? 1.0f : -1.0f;
    
    // CEM3340 pulse outputs have slight rise/fall time - not perfect square
    // Add minimal analog slewing for authenticity
    static float lastPulseOutput = 0.0f;
    float slewRate = 0.95f; // Very fast slew rate (CEM3340 is quite fast)
    pulseOutput = lastPulseOutput + (pulseOutput - lastPulseOutput) * slewRate;
    lastPulseOutput = pulseOutput;
    
    return pulseOutput;
}

float SH101Oscillator::processNoise()
{
    // White noise generator
    return noiseGenerator.nextFloat() * 2.0f - 1.0f;
}

float SH101Oscillator::processSubOsc()
{
    // Note: We need to get a separate smoothed value for sub-osc to avoid phase drift
    double scaledFreq = frequencySmoothing.getCurrentValue();
    switch (octaveRange)
    {
        case SH101OctaveRange::Range16: scaledFreq *= 0.5;   break; // 16' = -1 octave
        case SH101OctaveRange::Range8:  scaledFreq *= 1.0;   break; // 8' = normal
        case SH101OctaveRange::Range4:  scaledFreq *= 2.0;   break; // 4' = +1 octave  
        case SH101OctaveRange::Range2:  scaledFreq *= 4.0;   break; // 2' = +2 octaves
    }
    
    double subFreq = scaledFreq / (1 << subOscOctave); // Divide by 2^octave
    double subPhaseIncrement = subFreq / sampleRate;
    
    subOscPhase += subPhaseIncrement;
    if (subOscPhase >= 1.0)
        subOscPhase -= 1.0;
    
    // Sub-oscillator is a square wave
    return (subOscPhase < 0.5) ? 1.0f : -1.0f;
}

float SH101Oscillator::process()
{
    // Process main oscillator (sawtooth) - SH-101 has sawtooth as primary waveform
    float mainOsc = processSawtooth();
    
    // Add sub-oscillator if enabled
    float subOsc = 0.0f;
    if (subOscLevel > 0.0f)
    {
        subOsc = processSubOsc() * subOscLevel;
    }
    
    // Add noise if enabled
    float noise = 0.0f;
    if (noiseLevel > 0.0f)
    {
        noise = processNoise() * noiseLevel;
    }
    
    // Mix all sources
    float output = mainOsc + subOsc + noise;
    
    // Apply gentle scaling
    return output * 0.7f;
}