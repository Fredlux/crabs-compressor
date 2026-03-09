#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class CompressorAudioProcessorEditor : public AudioProcessorEditor
{
public:
    CompressorAudioProcessorEditor(CompressorAudioProcessor& p);
    ~CompressorAudioProcessorEditor() override;

    void paint(Graphics& g) override;
    void resized() override;

private:
    CompressorAudioProcessor& processor;

    // Knob components with Crabs Corp theme
    Slider thresholdSlider;
    Slider ratioSlider;
    Slider attackSlider;
    Slider releaseSlider;
    Slider makeupGainSlider;

    // Labels
    Label thresholdLabel;
    Label ratioLabel;
    Label attackLabel;
    Label releaseLabel;
    Label makeupGainLabel;

    // Toggle buttons
    ToggleButton autoMakeupButton;
    ToggleButton sidechainButton;
    Label autoMakeupLabel;
    Label sidechainLabel;

    // Meter display
    Rectangle<float> meterBounds;

    // Crabs Corp branding
    void drawCrabsLogo(Graphics& g, Rectangle<float> bounds);

    void updateSliderRanges();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CompressorAudioProcessorEditor)
};
