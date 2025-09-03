#include "SH101Voice.h"

SH101Voice::SH101Voice()
{
}

bool SH101Voice::canPlaySound(juce::SynthesiserSound* sound)
{
    return dynamic_cast<SH101Sound*>(sound) != nullptr;
}

// Removed isVoiceActive override - let JUCE handle voice management with default behavior

void SH101Voice::startNote(int midiNoteNumber, float noteVelocity,
                          juce::SynthesiserSound* /*sound*/,
                          int /*currentPitchWheelPosition*/)
{
    velocity = noteVelocity;
    
    // Calculate frequency from MIDI note
    float frequency = juce::MidiMessage::getMidiNoteInHertz(midiNoteNumber);
    targetFrequency = frequency;
    
    // Set base note frequency for filter key follow
    filter.setBaseNoteFrequency(frequency);
    
    // For monophonic synthesizers, only reset oscillators if envelope level is truly at zero
    // This prevents clicks from phase discontinuities during note transitions
    bool envelopeAtZero = envelope.getCurrentLevel() <= 0.001f;
    
    if (envelopeAtZero)
    {
        // Only reset when truly starting from silence
        oscillator.reset();
        filter.reset();
        lfo.reset();
        
        // Reset state for new notes
    }
    
    // For authentic SH-101 behavior, envelope only retriggers when starting from silence
    // During legato playing, only frequency changes - envelope continues uninterrupted
    bool isLegato = (envelope.getCurrentLevel() > 0.01f && envelope.isActive());
    
    if (!isLegato)
    {
        // Only retrigger envelope when not playing legato
        envelope.noteOn();
    }
    
    // Handle frequency changes for monophonic behavior
    if (envelopeAtZero)
    {
        // Starting from silence - can change frequency immediately
        currentFrequency = frequency;
        targetFrequency = frequency;
        oscillator.setFrequency(currentFrequency);
        isFirstNote = false;
    }
    else
    {
        // Envelope is active - always use smooth transition
        // The oscillator's own 20ms smoothing will handle this
        targetFrequency = frequency;
        oscillator.setFrequency(targetFrequency);
    }
    
    // Set sample rates
    oscillator.setSampleRate(getSampleRate());
    filter.setSampleRate(getSampleRate());
    envelope.setSampleRate(getSampleRate());
    lfo.setSampleRate(getSampleRate());
    
    // Removed amplitude smoothing - let envelope handle all amplitude control
}

void SH101Voice::stopNote(float /*velocity*/, bool allowTailOff)
{
    if (allowTailOff)
    {
        // Normal key release - use envelope release
        envelope.noteOff();
    }
    else
    {
        // Voice stealing or immediate stop - force quick release
        envelope.reset();
        clearCurrentNote();
        isFirstNote = true;
        
        // Reset state for next note
    }
}

void SH101Voice::pitchWheelMoved(int /*newPitchWheelValue*/)
{
    // SH-101 doesn't have pitch wheel, but could be implemented
}

void SH101Voice::controllerMoved(int /*controllerNumber*/, int /*newControllerValue*/)
{
    // Could implement mod wheel -> LFO amount, etc.
}

void SH101Voice::updatePortamento()
{
    float frequencyDifference = std::abs(currentFrequency - targetFrequency);
    
    if (frequencyDifference > 0.1f)
    {
        if (usePortamento)
        {
            // User-enabled portamento with configured rate
            currentFrequency += (targetFrequency - currentFrequency) * portamentoRate;
        }
        else if (envelope.isActive() && envelope.getCurrentLevel() > 0.001f)
        {
            // Anti-click frequency smoothing when envelope is active
            // Use slower smoothing rate to prevent clicks during legato playing
            float antiClickRate = 1.0f - std::exp(-10.0f / (float)getSampleRate()); // ~5ms smoothing
            currentFrequency += (targetFrequency - currentFrequency) * antiClickRate;
        }
        else
        {
            // Envelope at zero - can change frequency immediately
            currentFrequency = targetFrequency;
        }
        
        oscillator.setFrequency(currentFrequency);
        filter.setBaseNoteFrequency(currentFrequency); // Update key follow
    }
}

void SH101Voice::renderNextBlock(juce::AudioBuffer<float>& outputBuffer,
                                int startSample, int numSamples)
{
    if (!isVoiceActive())
        return;

    while (--numSamples >= 0)
    {
        // Update portamento
        updatePortamento();
        
        // Process LFO
        float lfoValue = lfo.process();
        
        // Apply LFO to pitch
        if (lfoToPitchAmount != 0.0f)
        {
            float pitchMod = lfoValue * lfoToPitchAmount;
            float modifiedFreq = currentFrequency * std::pow(2.0f, pitchMod * 0.1f); // +/-10% approx
            oscillator.setFrequency(modifiedFreq);
        }
        
        // Apply LFO to pulse width
        if (lfoToPulseWidthAmount != 0.0f)
        {
            float pwMod = 0.5f + (lfoValue * lfoToPulseWidthAmount * 0.4f); // 0.1 to 0.9
            oscillator.setPulseWidth(juce::jlimit(0.1f, 0.9f, pwMod));
        }
        
        // Process oscillator
        float oscOutput = oscillator.process();
        
        // Process envelope
        float envValue = envelope.process();
        
        // Process filter with envelope and LFO modulation
        float filteredOutput = filter.process(oscOutput, envValue, lfoValue);
        
        // Apply envelope to amplitude (VCA) - let envelope handle all smoothing
        float scaledVelocity = std::sqrt(velocity); // More natural velocity response
        float finalOutput = filteredOutput * envValue * scaledVelocity * masterVolume;
        
        // Removed crossfade mechanism - relying on frequency smoothing and envelope control
        
        // Removed complex kill mechanism - use simpler envelope-based approach
        
        // Apply DC blocking filter to remove any DC offset
        finalOutput = processDCBlocker(finalOutput);
        
        // Output to all channels
        for (auto i = outputBuffer.getNumChannels(); --i >= 0;)
            outputBuffer.addSample(i, startSample, finalOutput);

        ++startSample;

        // Check if voice should be stopped
        if (!envelope.isActive())
        {
            clearCurrentNote();
            isFirstNote = true; // Reset flag when voice becomes completely inactive
            break;
        }
    }
}

// Parameter setters
void SH101Voice::setOscillatorRange(SH101OctaveRange range)
{
    oscillator.setOctaveRange(range);
}

void SH101Voice::setPulseWidth(float width)
{
    oscillator.setPulseWidth(width);
}

void SH101Voice::setSubOscLevel(float level)
{
    oscillator.setSubOscLevel(level);
}

void SH101Voice::setSubOscOctave(int octave)
{
    oscillator.setSubOscOctave(octave);
}

void SH101Voice::setNoiseLevel(float level)
{
    oscillator.setNoiseLevel(level);
}

void SH101Voice::setFilterCutoff(float frequency)
{
    filter.setCutoffFrequency(frequency);
}

void SH101Voice::setFilterResonance(float resonance)
{
    filter.setResonance(resonance);
}

void SH101Voice::setFilterKeyFollow(float keyFollow)
{
    filter.setKeyFollow(keyFollow);
}

void SH101Voice::setFilterEnvAmount(float amount)
{
    filter.setEnvelopeAmount(amount);
}

void SH101Voice::setFilterLFOAmount(float amount)
{
    filter.setLFOAmount(amount);
}

void SH101Voice::setAttackTime(float time)
{
    envelope.setAttackTime(time);
}

void SH101Voice::setDecayTime(float time)
{
    envelope.setDecayTime(time);
}

void SH101Voice::setSustainLevel(float level)
{
    envelope.setSustainLevel(level);
}

void SH101Voice::setReleaseTime(float time)
{
    envelope.setReleaseTime(time);
}

void SH101Voice::setLFOFrequency(float frequency)
{
    lfo.setFrequency(frequency);
}

void SH101Voice::setLFOWaveform(SH101LFOWaveform waveform)
{
    lfo.setWaveform(waveform);
}

void SH101Voice::setLFOToPitchAmount(float amount)
{
    lfoToPitchAmount = juce::jlimit(-1.0f, 1.0f, amount);
}

void SH101Voice::setLFOToPulseWidthAmount(float amount)
{
    lfoToPulseWidthAmount = juce::jlimit(-1.0f, 1.0f, amount);
}

void SH101Voice::setPortamentoTime(float time)
{
    if (time <= 0.0f)
    {
        usePortamento = false;
        portamentoRate = 0.0f;
    }
    else
    {
        usePortamento = true;
        // Exponential rate calculation
        portamentoRate = 1.0f - std::exp(-3.0f / (time * (float)getSampleRate()));
        portamentoRate = juce::jlimit(0.0001f, 0.9999f, portamentoRate);
    }
}

void SH101Voice::setMasterVolume(float volume)
{
    masterVolume = juce::jlimit(0.0f, 1.0f, volume);
}

float SH101Voice::processDCBlocker(float input)
{
    // More aggressive DC blocking to prevent DC-related clicks: y[n] = x[n] - x[n-1] + 0.999 * y[n-1]
    float output = input - dcBlockerX1 + 0.999f * dcBlockerY1;
    dcBlockerX1 = input;
    dcBlockerY1 = output;
    return output;
}