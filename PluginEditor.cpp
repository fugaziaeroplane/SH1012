#include "PluginProcessor.h"
#include "PluginEditor.h"

RolandSH101AudioProcessorEditor::RolandSH101AudioProcessorEditor(RolandSH101AudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    // Create and setup SH-101 GUI
    sh101GUI = std::make_unique<SH101GUI>(audioProcessor);
    addAndMakeVisible(sh101GUI.get());
    
    // Set window size to accommodate SH-101 layout
    setSize(680, 520);
}

RolandSH101AudioProcessorEditor::~RolandSH101AudioProcessorEditor()
{
}

void RolandSH101AudioProcessorEditor::paint(juce::Graphics& g)
{
    // Background is handled by SH101GUI
}

void RolandSH101AudioProcessorEditor::resized()
{
    // Resize SH101GUI to match editor size
    if (sh101GUI)
    {
        sh101GUI->setBounds(getLocalBounds());
    }
}