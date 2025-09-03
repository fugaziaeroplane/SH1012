#include "SH101Voice.h"

SH101Voice::SH101Voice()
{
    // Initialize smoothed frequency for click-free portamento
    currentFrequency.setCurrentAndTargetValue(440.0f);
}

bool SH101Voice::canPlaySound(juce::SynthesiserSound* sound)
{
    return dynamic_cast<SH101Sound*>(sound) != nullptr;
}

// Remove the prepareToPlay method - not needed with authentic components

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
    
    // Check if we should use legato (no envelope retrigger)
    bool isLegato = (envelope.getCurrentLevel() > 0.01f && envelope.isActive());
    bool envelopeAtZero = envelope.getCurrentLevel() <= 0.001f;
    
    if (envelopeAtZero)
    {
        // Starting from silence - reset components and set frequency immediately
        oscillator.reset();
        filter.reset();
        lfo.reset();
        currentFrequency.setCurrentAndTargetValue(frequency);
        isFirstNote = false;
    }
    else if (isLegato)
    {
        // Legato playing - DON'T retrigger envelope, just change frequency smoothly
        // This prevents clicks during rapid playing
        currentFrequency.setTargetValue(frequency);
    }
    else
    {
        // Normal retrigger
        currentFrequency.setTargetValue(frequency);
    }
    
    // Only retrigger envelope when not playing legato
    if (!isLegato)
    {
        envelope.noteOn();
    }
    
    // Set sample rates
    oscillator.setSampleRate(getSampleRate());
    filter.setSampleRate(getSampleRate());
    envelope.setSampleRate(getSampleRate());
    lfo.setSampleRate(getSampleRate());
    
    // Initialize smoothed frequency with proper timing for click-free operation
    currentFrequency.reset(getSampleRate(), usePortamento ? 0.1f : 0.01f); // Longer if portamento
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
        // Voice stealing or immediate stop
        envelope.reset();
        clearCurrentNote();
        isFirstNote = true;
    }
}

void SH101Voice::pitchWheelMoved(int /*newPitchWheelValue*/)
{
    // Can implement pitch wheel later if needed
}

void SH101Voice::controllerMoved(int /*controllerNumber*/, int /*newControllerValue*/)
{
    // Can implement CC later if needed
}

void SH101Voice::renderNextBlock(juce::AudioBuffer<float>& outputBuffer,
                                int startSample, int numSamples)
{
    if (!isVoiceActive())
        return;

    while (--numSamples >= 0)
    {
        // Update frequency with smooth portamento/glide
        float smoothedFreq = currentFrequency.getNextValue();
        oscillator.setFrequency(smoothedFreq);
        
        // Process LFO
        float lfoValue = lfo.process();
        
        // Apply LFO to pitch
        if (lfoToPitchAmount != 0.0f)
        {
            float pitchMod = lfoValue * lfoToPitchAmount;
            float modifiedFreq = smoothedFreq * std::pow(2.0f, pitchMod * 0.1f); // +/-10% approx
            oscillator.setFrequency(modifiedFreq);
        }
        
        // Apply LFO to pulse width
        if (lfoToPulseWidthAmount != 0.0f)
        {
            float pwMod = 0.5f + (lfoValue * lfoToPulseWidthAmount * 0.4f); // 0.1 to 0.9
            oscillator.setPulseWidth(juce::jlimit(0.1f, 0.9f, pwMod));
        }
        
        // Process oscillator - authentic SH-101 signal path
        float oscOutput = oscillator.process();
        
        // Process envelope
        float envValue = envelope.process();
        
        // Process filter with envelope and LFO modulation
        float filteredOutput = filter.process(oscOutput, envValue, lfoValue);
        
        // Apply envelope to amplitude (VCA) 
        float scaledVelocity = std::sqrt(velocity); // More natural velocity response
        float finalOutput = filteredOutput * envValue * scaledVelocity * masterVolume;
        
        // Remove power supply noise simulation - was causing clicks
        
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
            isFirstNote = true;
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
    envelope.setAttackTime(juce::jmax(0.0015f, time)); // SH-101 minimum 1.5ms attack (service manual spec)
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
        currentFrequency.reset(getSampleRate(), 0.01f); // Fast smoothing when portamento off
    }
    else
    {
        usePortamento = true;
        // Calculate smooth transition time based on portamento setting
        float smoothTime = time * 0.2f; // Scale for musical response
        currentFrequency.reset(getSampleRate(), smoothTime);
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