#include "SH101Synthesizer.h"

SH101Synthesizer::SH101Synthesizer()
{
    // Add single voice for monophonic SH-101 behavior
    synthesiser.addVoice(new SH101Voice());
    synthesiser.addSound(new SH101Sound());
}

void SH101Synthesizer::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    synthesiser.setCurrentPlaybackSampleRate(sampleRate);
}

void SH101Synthesizer::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    buffer.clear();
    synthesiser.renderNextBlock(buffer, midiMessages, 0, buffer.getNumSamples());
}

// Update all voices with parameter changes
void SH101Synthesizer::setOscillatorRange(SH101OctaveRange range)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setOscillatorRange(range);
    }
}

void SH101Synthesizer::setPulseWidth(float width)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setPulseWidth(width);
    }
}

void SH101Synthesizer::setSubOscLevel(float level)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setSubOscLevel(level);
    }
}

void SH101Synthesizer::setSubOscOctave(int octave)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setSubOscOctave(octave);
    }
}

void SH101Synthesizer::setNoiseLevel(float level)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setNoiseLevel(level);
    }
}

void SH101Synthesizer::setFilterCutoff(float frequency)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setFilterCutoff(frequency);
    }
}

void SH101Synthesizer::setFilterResonance(float resonance)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setFilterResonance(resonance);
    }
}

void SH101Synthesizer::setFilterKeyFollow(float keyFollow)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setFilterKeyFollow(keyFollow);
    }
}

void SH101Synthesizer::setFilterEnvAmount(float amount)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setFilterEnvAmount(amount);
    }
}

void SH101Synthesizer::setFilterLFOAmount(float amount)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setFilterLFOAmount(amount);
    }
}

void SH101Synthesizer::setAttackTime(float time)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setAttackTime(time);
    }
}

void SH101Synthesizer::setDecayTime(float time)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setDecayTime(time);
    }
}

void SH101Synthesizer::setSustainLevel(float level)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setSustainLevel(level);
    }
}

void SH101Synthesizer::setReleaseTime(float time)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setReleaseTime(time);
    }
}

void SH101Synthesizer::setLFOFrequency(float frequency)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setLFOFrequency(frequency);
    }
}

void SH101Synthesizer::setLFOWaveform(SH101LFOWaveform waveform)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setLFOWaveform(waveform);
    }
}

void SH101Synthesizer::setLFOToPitchAmount(float amount)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setLFOToPitchAmount(amount);
    }
}

void SH101Synthesizer::setLFOToPulseWidthAmount(float amount)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setLFOToPulseWidthAmount(amount);
    }
}

void SH101Synthesizer::setPortamentoTime(float time)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setPortamentoTime(time);
    }
}

void SH101Synthesizer::setMasterVolume(float volume)
{
    for (auto i = 0; i < synthesiser.getNumVoices(); ++i)
    {
        if (auto voice = dynamic_cast<SH101Voice*>(synthesiser.getVoice(i)))
            voice->setMasterVolume(volume);
    }
}