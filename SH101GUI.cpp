#include "SH101GUI.h"

SH101GUI::SH101GUI(RolandSH101AudioProcessor& processor)
    : audioProcessor(processor)
{
    // Setup all controls
    setupSlider(masterVolumeSlider, masterVolumeLabel, "VOLUME");
    setupSlider(pulseWidthSlider, pulseWidthLabel, "PULSE WIDTH");
    setupSlider(subOscLevelSlider, subOscLevelLabel, "SUB OSC");
    setupSlider(noiseLevelSlider, noiseLevelLabel, "NOISE");
    
    setupComboBox(oscRangeCombo, oscRangeLabel, "RANGE");
    oscRangeCombo.addItem("16'", 1);
    oscRangeCombo.addItem("8'", 2);
    oscRangeCombo.addItem("4'", 3);
    oscRangeCombo.addItem("2'", 4);
    oscRangeCombo.setSelectedId(2); // Default to 8'
    
    setupComboBox(subOscOctaveCombo, subOscOctaveLabel, "SUB OCT");
    subOscOctaveCombo.addItem("1 OCT", 1);
    subOscOctaveCombo.addItem("2 OCT", 2);
    subOscOctaveCombo.setSelectedId(1);
    
    // Filter controls
    setupSlider(filterCutoffSlider, filterCutoffLabel, "CUTOFF");
    setupSlider(filterResonanceSlider, filterResonanceLabel, "RESONANCE");
    setupSlider(filterKeyFollowSlider, filterKeyFollowLabel, "KEY FOLLOW");
    setupSlider(filterEnvAmountSlider, filterEnvAmountLabel, "ENV AMT");
    setupSlider(filterLFOAmountSlider, filterLFOAmountLabel, "LFO AMT");
    
    // Envelope controls
    setupSlider(attackSlider, attackLabel, "ATTACK");
    setupSlider(decaySlider, decayLabel, "DECAY");
    setupSlider(sustainSlider, sustainLabel, "SUSTAIN");
    setupSlider(releaseSlider, releaseLabel, "RELEASE");
    
    // LFO controls
    setupSlider(lfoFrequencySlider, lfoFrequencyLabel, "LFO RATE");
    setupSlider(lfoToPitchSlider, lfoToPitchLabel, "LFO->PITCH");
    setupSlider(lfoToPulseWidthSlider, lfoToPulseWidthLabel, "LFO->PW");
    
    setupComboBox(lfoWaveformCombo, lfoWaveformLabel, "LFO WAVE");
    lfoWaveformCombo.addItem("SINE", 1);
    lfoWaveformCombo.addItem("SQUARE", 2);
    lfoWaveformCombo.addItem("S&H", 3);
    lfoWaveformCombo.addItem("NOISE", 4);
    lfoWaveformCombo.setSelectedId(1);
    
    // Global controls
    setupSlider(portamentoSlider, portamentoLabel, "PORTAMENTO");
    
    // Set slider ranges and styles
    masterVolumeSlider.setRange(0.0, 1.0, 0.01);
    pulseWidthSlider.setRange(0.05, 0.95, 0.01);
    subOscLevelSlider.setRange(0.0, 1.0, 0.01);
    noiseLevelSlider.setRange(0.0, 1.0, 0.01);
    
    filterCutoffSlider.setRange(10.0, 20000.0, 1.0);
    filterCutoffSlider.setSkewFactor(0.3); // Logarithmic
    filterResonanceSlider.setRange(0.0, 1.0, 0.01);
    filterKeyFollowSlider.setRange(0.0, 1.0, 0.01);
    filterEnvAmountSlider.setRange(-1.0, 1.0, 0.01);
    filterLFOAmountSlider.setRange(-1.0, 1.0, 0.01);
    
    attackSlider.setRange(0.0015, 4.0, 0.001);
    attackSlider.setSkewFactor(0.3);
    decaySlider.setRange(0.002, 10.0, 0.001);
    decaySlider.setSkewFactor(0.3);
    sustainSlider.setRange(0.0, 1.0, 0.01);
    releaseSlider.setRange(0.002, 10.0, 0.001);
    releaseSlider.setSkewFactor(0.3);
    
    lfoFrequencySlider.setRange(0.1, 30.0, 0.1);
    lfoFrequencySlider.setSkewFactor(0.3);
    lfoToPitchSlider.setRange(-1.0, 1.0, 0.01);
    lfoToPulseWidthSlider.setRange(-1.0, 1.0, 0.01);
    
    portamentoSlider.setRange(0.0, 5.0, 0.01);
    portamentoSlider.setSkewFactor(0.3);
    
    // Add listeners
    masterVolumeSlider.addListener(this);
    pulseWidthSlider.addListener(this);
    subOscLevelSlider.addListener(this);
    noiseLevelSlider.addListener(this);
    oscRangeCombo.addListener(this);
    subOscOctaveCombo.addListener(this);
    
    filterCutoffSlider.addListener(this);
    filterResonanceSlider.addListener(this);
    filterKeyFollowSlider.addListener(this);
    filterEnvAmountSlider.addListener(this);
    filterLFOAmountSlider.addListener(this);
    
    attackSlider.addListener(this);
    decaySlider.addListener(this);
    sustainSlider.addListener(this);
    releaseSlider.addListener(this);
    
    lfoFrequencySlider.addListener(this);
    lfoWaveformCombo.addListener(this);
    lfoToPitchSlider.addListener(this);
    lfoToPulseWidthSlider.addListener(this);
    
    portamentoSlider.addListener(this);
    
    // Start timer for parameter updates
    startTimerHz(30);
}

SH101GUI::~SH101GUI()
{
    stopTimer();
}

void SH101GUI::setupSlider(juce::Slider& slider, juce::Label& label, const juce::String& labelText)
{
    slider.setSliderStyle(juce::Slider::RotaryVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 70, 20);
    addAndMakeVisible(slider);
    
    label.setText(labelText, juce::dontSendNotification);
    label.attachToComponent(&slider, false);
    label.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(label);
}

void SH101GUI::setupComboBox(juce::ComboBox& combo, juce::Label& label, const juce::String& labelText)
{
    addAndMakeVisible(combo);
    
    label.setText(labelText, juce::dontSendNotification);
    label.attachToComponent(&combo, false);
    label.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(label);
}

void SH101GUI::paint(juce::Graphics& g)
{
    // SH-101 inspired color scheme
    g.fillAll(juce::Colour(0xff2a2a2a)); // Dark background
    
    // Draw title
    g.setColour(juce::Colours::white);
    g.setFont(juce::FontOptions(24.0f, juce::Font::bold));
    g.drawText("ROLAND SH-101", 0, 10, getWidth(), 40, juce::Justification::centred);
    
    // Draw section dividers
    g.setColour(juce::Colour(0xff555555));
    
    // Oscillator section
    g.drawText("OSCILLATOR", 20, 60, 200, 20, juce::Justification::left);
    g.drawLine(20, 85, 320, 85, 2.0f);
    
    // Filter section  
    g.drawText("FILTER", 340, 60, 200, 20, juce::Justification::left);
    g.drawLine(340, 85, 640, 85, 2.0f);
    
    // Envelope section
    g.drawText("ENVELOPE", 20, 220, 200, 20, juce::Justification::left);
    g.drawLine(20, 245, 400, 245, 2.0f);
    
    // LFO section
    g.drawText("LFO", 420, 220, 200, 20, juce::Justification::left);
    g.drawLine(420, 245, 640, 245, 2.0f);
    
    // Global section
    g.drawText("GLOBAL", 20, 380, 200, 20, juce::Justification::left);
    g.drawLine(20, 405, 320, 405, 2.0f);
}

void SH101GUI::resized()
{
    const int knobSize = 80;
    const int comboWidth = 80;
    const int comboHeight = 25;
    const int spacing = 100;
    
    // Oscillator section (top left)
    int oscY = 100;
    masterVolumeSlider.setBounds(30, oscY, knobSize, knobSize);
    oscRangeCombo.setBounds(130, oscY + 30, comboWidth, comboHeight);
    pulseWidthSlider.setBounds(230, oscY, knobSize, knobSize);
    
    // Second row of oscillator
    subOscLevelSlider.setBounds(30, oscY + 80, knobSize, knobSize);
    subOscOctaveCombo.setBounds(130, oscY + 110, comboWidth, comboHeight);
    noiseLevelSlider.setBounds(230, oscY + 80, knobSize, knobSize);
    
    // Filter section (top right)
    int filterX = 350;
    filterCutoffSlider.setBounds(filterX, oscY, knobSize, knobSize);
    filterResonanceSlider.setBounds(filterX + spacing, oscY, knobSize, knobSize);
    filterKeyFollowSlider.setBounds(filterX + spacing*2, oscY, knobSize, knobSize);
    
    filterEnvAmountSlider.setBounds(filterX, oscY + 80, knobSize, knobSize);
    filterLFOAmountSlider.setBounds(filterX + spacing, oscY + 80, knobSize, knobSize);
    
    // Envelope section (bottom left)
    int envY = 260;
    attackSlider.setBounds(30, envY, knobSize, knobSize);
    decaySlider.setBounds(130, envY, knobSize, knobSize);
    sustainSlider.setBounds(230, envY, knobSize, knobSize);
    releaseSlider.setBounds(330, envY, knobSize, knobSize);
    
    // LFO section (bottom right)
    int lfoX = 440;
    lfoFrequencySlider.setBounds(lfoX, envY, knobSize, knobSize);
    lfoWaveformCombo.setBounds(lfoX + spacing, envY + 30, comboWidth, comboHeight);
    
    lfoToPitchSlider.setBounds(lfoX, envY + 80, knobSize, knobSize);
    lfoToPulseWidthSlider.setBounds(lfoX + spacing, envY + 80, knobSize, knobSize);
    
    // Global section (bottom)
    portamentoSlider.setBounds(30, 420, knobSize, knobSize);
}

void SH101GUI::timerCallback()
{
    // Update sliders from parameters
    masterVolumeSlider.setValue(audioProcessor.masterVolumeParam->get(), juce::dontSendNotification);
    pulseWidthSlider.setValue(audioProcessor.pulseWidthParam->get(), juce::dontSendNotification);
    subOscLevelSlider.setValue(audioProcessor.subOscLevelParam->get(), juce::dontSendNotification);
    noiseLevelSlider.setValue(audioProcessor.noiseLevelParam->get(), juce::dontSendNotification);
    
    filterCutoffSlider.setValue(audioProcessor.filterCutoffParam->get(), juce::dontSendNotification);
    filterResonanceSlider.setValue(audioProcessor.filterResonanceParam->get(), juce::dontSendNotification);
    filterKeyFollowSlider.setValue(audioProcessor.filterKeyFollowParam->get(), juce::dontSendNotification);
    filterEnvAmountSlider.setValue(audioProcessor.filterEnvAmountParam->get(), juce::dontSendNotification);
    filterLFOAmountSlider.setValue(audioProcessor.filterLFOAmountParam->get(), juce::dontSendNotification);
    
    attackSlider.setValue(audioProcessor.attackTimeParam->get(), juce::dontSendNotification);
    decaySlider.setValue(audioProcessor.decayTimeParam->get(), juce::dontSendNotification);
    sustainSlider.setValue(audioProcessor.sustainLevelParam->get(), juce::dontSendNotification);
    releaseSlider.setValue(audioProcessor.releaseTimeParam->get(), juce::dontSendNotification);
    
    lfoFrequencySlider.setValue(audioProcessor.lfoFrequencyParam->get(), juce::dontSendNotification);
    lfoToPitchSlider.setValue(audioProcessor.lfoToPitchParam->get(), juce::dontSendNotification);
    lfoToPulseWidthSlider.setValue(audioProcessor.lfoToPulseWidthParam->get(), juce::dontSendNotification);
    
    portamentoSlider.setValue(audioProcessor.portamentoTimeParam->get(), juce::dontSendNotification);
    
    // Update combo boxes
    oscRangeCombo.setSelectedId(audioProcessor.oscRangeParam->getIndex() + 1, juce::dontSendNotification);
    subOscOctaveCombo.setSelectedId(audioProcessor.subOscOctaveParam->getIndex() + 1, juce::dontSendNotification);
    lfoWaveformCombo.setSelectedId(audioProcessor.lfoWaveformParam->getIndex() + 1, juce::dontSendNotification);
}

void SH101GUI::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &masterVolumeSlider)
        audioProcessor.masterVolumeParam->setValueNotifyingHost((float)slider->getValue());
    else if (slider == &pulseWidthSlider)
        audioProcessor.pulseWidthParam->setValueNotifyingHost((float)slider->getValue());
    else if (slider == &subOscLevelSlider)
        audioProcessor.subOscLevelParam->setValueNotifyingHost((float)slider->getValue());
    else if (slider == &noiseLevelSlider)
        audioProcessor.noiseLevelParam->setValueNotifyingHost((float)slider->getValue());
    else if (slider == &filterCutoffSlider)
        audioProcessor.filterCutoffParam->setValueNotifyingHost((float)slider->getValue());
    else if (slider == &filterResonanceSlider)
        audioProcessor.filterResonanceParam->setValueNotifyingHost((float)slider->getValue());
    else if (slider == &filterKeyFollowSlider)
        audioProcessor.filterKeyFollowParam->setValueNotifyingHost((float)slider->getValue());
    else if (slider == &filterEnvAmountSlider)
        audioProcessor.filterEnvAmountParam->setValueNotifyingHost((float)slider->getValue());
    else if (slider == &filterLFOAmountSlider)
        audioProcessor.filterLFOAmountParam->setValueNotifyingHost((float)slider->getValue());
    else if (slider == &attackSlider)
        audioProcessor.attackTimeParam->setValueNotifyingHost((float)slider->getValue());
    else if (slider == &decaySlider)
        audioProcessor.decayTimeParam->setValueNotifyingHost((float)slider->getValue());
    else if (slider == &sustainSlider)
        audioProcessor.sustainLevelParam->setValueNotifyingHost((float)slider->getValue());
    else if (slider == &releaseSlider)
        audioProcessor.releaseTimeParam->setValueNotifyingHost((float)slider->getValue());
    else if (slider == &lfoFrequencySlider)
        audioProcessor.lfoFrequencyParam->setValueNotifyingHost((float)slider->getValue());
    else if (slider == &lfoToPitchSlider)
        audioProcessor.lfoToPitchParam->setValueNotifyingHost((float)slider->getValue());
    else if (slider == &lfoToPulseWidthSlider)
        audioProcessor.lfoToPulseWidthParam->setValueNotifyingHost((float)slider->getValue());
    else if (slider == &portamentoSlider)
        audioProcessor.portamentoTimeParam->setValueNotifyingHost((float)slider->getValue());
}

void SH101GUI::comboBoxChanged(juce::ComboBox* comboBox)
{
    if (comboBox == &oscRangeCombo)
        audioProcessor.oscRangeParam->setValueNotifyingHost(audioProcessor.oscRangeParam->convertTo0to1((float)(comboBox->getSelectedId() - 1)));
    else if (comboBox == &subOscOctaveCombo)
        audioProcessor.subOscOctaveParam->setValueNotifyingHost(audioProcessor.subOscOctaveParam->convertTo0to1((float)(comboBox->getSelectedId() - 1)));
    else if (comboBox == &lfoWaveformCombo)
        audioProcessor.lfoWaveformParam->setValueNotifyingHost(audioProcessor.lfoWaveformParam->convertTo0to1((float)(comboBox->getSelectedId() - 1)));
}