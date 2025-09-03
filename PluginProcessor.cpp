#include "PluginProcessor.h"
#include "PluginEditor.h"

RolandSH101AudioProcessor::RolandSH101AudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
     : AudioProcessor (BusesProperties()
                     #if ! JucePlugin_IsMidiEffect
                      #if ! JucePlugin_IsSynth
                       .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput ("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       )
#endif
{
    // Add all parameters
    addParameter(masterVolumeParam = new juce::AudioParameterFloat(
        "masterVolume", "Master Volume",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f, 0.4f), 0.7f)); // Audio taper like SH-101
        
    addParameter(oscRangeParam = new juce::AudioParameterChoice(
        "oscRange", "Oscillator Range",
        juce::StringArray { "16'", "8'", "4'", "2'" }, 1)); // Default to 8'
        
    addParameter(pulseWidthParam = new juce::AudioParameterFloat(
        "pulseWidth", "Pulse Width",
        juce::NormalisableRange<float>(0.05f, 0.95f, 0.01f), 0.5f));
        
    addParameter(subOscLevelParam = new juce::AudioParameterFloat(
        "subOscLevel", "Sub Osc Level",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.0f));
        
    addParameter(subOscOctaveParam = new juce::AudioParameterChoice(
        "subOscOctave", "Sub Osc Octave",
        juce::StringArray { "1 Oct", "2 Oct" }, 0)); // Default to 1 octave down
        
    addParameter(noiseLevelParam = new juce::AudioParameterFloat(
        "noiseLevel", "Noise Level",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.0f));
        
    // Filter parameters
    addParameter(filterCutoffParam = new juce::AudioParameterFloat(
        "filterCutoff", "Filter Cutoff",
        juce::NormalisableRange<float>(10.0f, 20000.0f, 1.0f, 0.25f), 2000.0f)); // More authentic default and curve
        
    addParameter(filterResonanceParam = new juce::AudioParameterFloat(
        "filterResonance", "Filter Resonance",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.0f));
        
    addParameter(filterKeyFollowParam = new juce::AudioParameterFloat(
        "filterKeyFollow", "Key Follow",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.0f));
        
    addParameter(filterEnvAmountParam = new juce::AudioParameterFloat(
        "filterEnvAmount", "Filter Env Amount",
        juce::NormalisableRange<float>(-1.0f, 1.0f, 0.01f), 0.0f));
        
    addParameter(filterLFOAmountParam = new juce::AudioParameterFloat(
        "filterLFOAmount", "Filter LFO Amount",
        juce::NormalisableRange<float>(-1.0f, 1.0f, 0.01f), 0.0f));
        
    // Envelope parameters
    addParameter(attackTimeParam = new juce::AudioParameterFloat(
        "attackTime", "Attack Time",
        juce::NormalisableRange<float>(0.050f, 4.0f, 0.001f, 0.3f), 0.050f));
        
    addParameter(decayTimeParam = new juce::AudioParameterFloat(
        "decayTime", "Decay Time",
        juce::NormalisableRange<float>(0.002f, 10.0f, 0.001f, 0.3f), 0.3f));
        
    addParameter(sustainLevelParam = new juce::AudioParameterFloat(
        "sustainLevel", "Sustain Level",
        juce::NormalisableRange<float>(0.0f, 1.0f, 0.01f), 0.7f));
        
    addParameter(releaseTimeParam = new juce::AudioParameterFloat(
        "releaseTime", "Release Time",
        juce::NormalisableRange<float>(0.002f, 10.0f, 0.001f, 0.3f), 0.5f));
        
    // LFO parameters
    addParameter(lfoFrequencyParam = new juce::AudioParameterFloat(
        "lfoFrequency", "LFO Frequency",
        juce::NormalisableRange<float>(0.1f, 30.0f, 0.1f, 0.3f), 1.0f));
        
    addParameter(lfoWaveformParam = new juce::AudioParameterChoice(
        "lfoWaveform", "LFO Waveform",
        juce::StringArray { "Sine", "Square", "S&H", "Noise" }, 0));
        
    addParameter(lfoToPitchParam = new juce::AudioParameterFloat(
        "lfoToPitch", "LFO to Pitch",
        juce::NormalisableRange<float>(-1.0f, 1.0f, 0.01f), 0.0f));
        
    addParameter(lfoToPulseWidthParam = new juce::AudioParameterFloat(
        "lfoToPulseWidth", "LFO to Pulse Width",
        juce::NormalisableRange<float>(-1.0f, 1.0f, 0.01f), 0.0f));
        
    // Portamento
    addParameter(portamentoTimeParam = new juce::AudioParameterFloat(
        "portamentoTime", "Portamento Time",
        juce::NormalisableRange<float>(0.0f, 5.0f, 0.01f, 0.3f), 0.0f));
        
    // Add parameter listeners
    masterVolumeParam->addListener(this);
    oscRangeParam->addListener(this);
    pulseWidthParam->addListener(this);
    subOscLevelParam->addListener(this);
    subOscOctaveParam->addListener(this);
    noiseLevelParam->addListener(this);
    
    filterCutoffParam->addListener(this);
    filterResonanceParam->addListener(this);
    filterKeyFollowParam->addListener(this);
    filterEnvAmountParam->addListener(this);
    filterLFOAmountParam->addListener(this);
    
    attackTimeParam->addListener(this);
    decayTimeParam->addListener(this);
    sustainLevelParam->addListener(this);
    releaseTimeParam->addListener(this);
    
    lfoFrequencyParam->addListener(this);
    lfoWaveformParam->addListener(this);
    lfoToPitchParam->addListener(this);
    lfoToPulseWidthParam->addListener(this);
    
    portamentoTimeParam->addListener(this);
}

RolandSH101AudioProcessor::~RolandSH101AudioProcessor()
{
}

const juce::String RolandSH101AudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool RolandSH101AudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool RolandSH101AudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool RolandSH101AudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double RolandSH101AudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int RolandSH101AudioProcessor::getNumPrograms()
{
    return 1;
}

int RolandSH101AudioProcessor::getCurrentProgram()
{
    return 0;
}

void RolandSH101AudioProcessor::setCurrentProgram(int index)
{
}

const juce::String RolandSH101AudioProcessor::getProgramName(int index)
{
    return {};
}

void RolandSH101AudioProcessor::changeProgramName(int index, const juce::String& newName)
{
}

void RolandSH101AudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    sh101Synth.prepareToPlay(sampleRate, samplesPerBlock);
    
    // Initialize synthesizer with current parameter values
    sh101Synth.setMasterVolume(masterVolumeParam->get());
    sh101Synth.setOscillatorRange((SH101OctaveRange)oscRangeParam->getIndex());
    sh101Synth.setPulseWidth(pulseWidthParam->get());
    sh101Synth.setSubOscLevel(subOscLevelParam->get());
    sh101Synth.setSubOscOctave(subOscOctaveParam->getIndex() + 1);
    sh101Synth.setNoiseLevel(noiseLevelParam->get());
    
    sh101Synth.setFilterCutoff(filterCutoffParam->get());
    sh101Synth.setFilterResonance(filterResonanceParam->get());
    sh101Synth.setFilterKeyFollow(filterKeyFollowParam->get());
    sh101Synth.setFilterEnvAmount(filterEnvAmountParam->get());
    sh101Synth.setFilterLFOAmount(filterLFOAmountParam->get());
    
    sh101Synth.setAttackTime(attackTimeParam->get());
    sh101Synth.setDecayTime(decayTimeParam->get());
    sh101Synth.setSustainLevel(sustainLevelParam->get());
    sh101Synth.setReleaseTime(releaseTimeParam->get());
    
    sh101Synth.setLFOFrequency(lfoFrequencyParam->get());
    sh101Synth.setLFOWaveform((SH101LFOWaveform)lfoWaveformParam->getIndex());
    sh101Synth.setLFOToPitchAmount(lfoToPitchParam->get());
    sh101Synth.setLFOToPulseWidthAmount(lfoToPulseWidthParam->get());
    
    sh101Synth.setPortamentoTime(portamentoTimeParam->get());
}

void RolandSH101AudioProcessor::releaseResources()
{
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool RolandSH101AudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused(layouts);
    return true;
  #else
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

void RolandSH101AudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();

    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    // Only update parameters when they have changed to prevent unnecessary clicking
    // For now, remove all parameter updates from processBlock
    // Parameters will be updated via parameter listeners or when UI changes them

    // Process audio
    sh101Synth.processBlock(buffer, midiMessages);
}

bool RolandSH101AudioProcessor::hasEditor() const
{
    return true;
}

juce::AudioProcessorEditor* RolandSH101AudioProcessor::createEditor()
{
    return new RolandSH101AudioProcessorEditor(*this);
}

void RolandSH101AudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = juce::ValueTree("RolandSH101State");
    
    for (auto* param : getParameters())
        if (auto* p = dynamic_cast<juce::AudioProcessorParameterWithID*>(param))
            state.setProperty(p->paramID, p->getValue(), nullptr);
    
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void RolandSH101AudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    
    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName("RolandSH101State"))
        {
            auto state = juce::ValueTree::fromXml(*xmlState);
            
            for (auto* param : getParameters())
                if (auto* p = dynamic_cast<juce::AudioProcessorParameterWithID*>(param))
                    p->setValue((float)state[p->paramID]);
        }
}

void RolandSH101AudioProcessor::parameterValueChanged(int parameterIndex, float newValue)
{
    // Update synthesizer parameters when they change
    auto param = getParameters()[parameterIndex];
    
    if (param == masterVolumeParam)
        sh101Synth.setMasterVolume(newValue);
    else if (param == oscRangeParam)
        sh101Synth.setOscillatorRange((SH101OctaveRange)oscRangeParam->getIndex());
    else if (param == pulseWidthParam)
        sh101Synth.setPulseWidth(newValue);
    else if (param == subOscLevelParam)
        sh101Synth.setSubOscLevel(newValue);
    else if (param == subOscOctaveParam)
        sh101Synth.setSubOscOctave(subOscOctaveParam->getIndex() + 1);
    else if (param == noiseLevelParam)
        sh101Synth.setNoiseLevel(newValue);
    else if (param == filterCutoffParam)
        sh101Synth.setFilterCutoff(newValue);
    else if (param == filterResonanceParam)
        sh101Synth.setFilterResonance(newValue);
    else if (param == filterKeyFollowParam)
        sh101Synth.setFilterKeyFollow(newValue);
    else if (param == filterEnvAmountParam)
        sh101Synth.setFilterEnvAmount(newValue);
    else if (param == filterLFOAmountParam)
        sh101Synth.setFilterLFOAmount(newValue);
    else if (param == attackTimeParam)
        sh101Synth.setAttackTime(newValue);
    else if (param == decayTimeParam)
        sh101Synth.setDecayTime(newValue);
    else if (param == sustainLevelParam)
        sh101Synth.setSustainLevel(newValue);
    else if (param == releaseTimeParam)
        sh101Synth.setReleaseTime(newValue);
    else if (param == lfoFrequencyParam)
        sh101Synth.setLFOFrequency(newValue);
    else if (param == lfoWaveformParam)
        sh101Synth.setLFOWaveform((SH101LFOWaveform)lfoWaveformParam->getIndex());
    else if (param == lfoToPitchParam)
        sh101Synth.setLFOToPitchAmount(newValue);
    else if (param == lfoToPulseWidthParam)
        sh101Synth.setLFOToPulseWidthAmount(newValue);
    else if (param == portamentoTimeParam)
        sh101Synth.setPortamentoTime(newValue);
}

void RolandSH101AudioProcessor::parameterGestureChanged(int parameterIndex, bool gestureIsStarting)
{
    // No special handling needed for gesture changes
    juce::ignoreUnused(parameterIndex, gestureIsStarting);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new RolandSH101AudioProcessor();
}