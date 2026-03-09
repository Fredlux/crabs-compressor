#include "PluginEditor.h"

CompressorAudioProcessorEditor::CompressorAudioProcessorEditor(CompressorAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    // Configure slider ranges
    thresholdSlider.setRange(-60.0f, 0.0f, 0.1f);
    ratioSlider.setRange(1.0f, 20.0f, 0.1f);
    attackSlider.setRange(0.1f, 500.0f, 0.1f);
    releaseSlider.setRange(10.0f, 2000.0f, 1.0f);
    makeupGainSlider.setRange(0.0f, 30.0f, 0.1f);

    // Add listeners
    thresholdSlider.onValueChange = [this]() { processor.threshold = thresholdSlider.getValue(); };
    ratioSlider.onValueChange = [this]() { processor.ratio = ratioSlider.getValue(); };
    attackSlider.onValueChange = [this]() { processor.attack = attackSlider.getValue(); };
    releaseSlider.onValueChange = [this]() { processor.release = releaseSlider.getValue(); };
    makeupGainSlider.onValueChange = [this]() { processor.makeupGain = makeupGainSlider.getValue(); };
    autoMakeupButton.onClick = [this]() { processor.autoMakeup = autoMakeupButton.getToggleState(); };
    sidechainButton.onClick = [this]() { processor.sidechainEnabled = sidechainButton.getToggleState(); };

    // Set slider styles
    thresholdSlider.setSliderStyle(Slider::SliderStyle::RotaryVerticalDrag);
    ratioSlider.setSliderStyle(Slider::SliderStyle::RotaryVerticalDrag);
    attackSlider.setSliderStyle(Slider::SliderStyle::RotaryVerticalDrag);
    releaseSlider.setSliderStyle(Slider::SliderStyle::RotaryVerticalDrag);
    makeupGainSlider.setSliderStyle(Slider::SliderStyle::RotaryVerticalDrag);

    // Set toggle button styles
    autoMakeupButton.setToggleState(processor.autoMakeup, NotificationType::dontSendNotification);
    sidechainButton.setToggleState(processor.sidechainEnabled, NotificationType::dontSendNotification);
    autoMakeupButton.setClickingTogglesState(true);
    sidechainButton.setClickingTogglesState(true);

    // Add labels
    thresholdLabel.setText("Threshold", NotificationType::dontSendNotification);
    ratioLabel.setText("Ratio", NotificationType::dontSendNotification);
    attackLabel.setText("Attack", NotificationType::dontSendNotification);
    releaseLabel.setText("Release", NotificationType::dontSendNotification);
    makeupGainLabel.setText("Makeup", NotificationType::dontSendNotification);
    autoMakeupLabel.setText("Auto", NotificationType::dontSendNotification);
    sidechainLabel.setText("SC", NotificationType::dontSendNotification);

    thresholdLabel.attachToComponent(&thresholdSlider, false);
    ratioLabel.attachToComponent(&ratioSlider, false);
    attackLabel.attachToComponent(&attackSlider, false);
    releaseLabel.attachToComponent(&releaseSlider, false);
    makeupGainLabel.attachToComponent(&makeupGainSlider, false);
    autoMakeupLabel.attachToComponent(&autoMakeupButton, false);
    sidechainLabel.attachToComponent(&sidechainButton, false);

    // Add all components
    addAndMakeVisible(thresholdSlider);
    addAndMakeVisible(ratioSlider);
    addAndMakeVisible(attackSlider);
    addAndMakeVisible(releaseSlider);
    addAndMakeVisible(makeupGainSlider);
    addAndMakeVisible(autoMakeupButton);
    addAndMakeVisible(sidechainButton);

    addAndMakeVisible(thresholdLabel);
    addAndMakeVisible(ratioLabel);
    addAndMakeVisible(attackLabel);
    addAndMakeVisible(releaseLabel);
    addAndMakeVisible(makeupGainLabel);
    addAndMakeVisible(autoMakeupLabel);
    addAndMakeVisible(sidechainLabel);

    setSize(900, 400);
}

CompressorAudioProcessorEditor::~CompressorAudioProcessorEditor()
{
}

void CompressorAudioProcessorEditor::paint(Graphics& g)
{
    // Background
    g.fillAll(Colours::greyLevel(0.2f));

    // Meter background
    Rectangle<float> meterRect(20, 20, 30, 360);
    g.setColour(Colours::darkgrey);
    g.fillRoundedRectangle(meterRect, 4.0f);

    // Meter fill based on gain reduction
    float gainReduction = processor.getGainReduction();
    float meterHeight = jmax(0.0f, 360.0f * (-gainReduction / 20.0f));

    g.setColour(gainReduction < 0 ? Colours::orange : Colours::green);
    g.fillRoundedRectangle(meterRect.withBottom(meterRect.getY() + meterHeight), 4.0f);

    // Meter scale
    g.setColour(Colours::white);
    g.setFont(10.0f);
    for (int db = -20; db <= 0; db += 5)
    {
        float y = 20 + 360.0f * (1.0f - (float)(-db) / 20.0f);
        g.drawText(String(db) + " dB", 55, y - 6, 20, 12, Justification::left);
    }

    // Title
    g.setColour(Colours::white);
    g.setFont(24.0f);
    g.drawText("VST Compressor", 410, 20, 240, 30, Justification::centred);
}

void CompressorAudioProcessorEditor::resized()
{
    // Layout for 900x400 window
    // Knobs arranged in two rows
    int knobSize = 80;
    int spacing = 20;

    int startX = 50;
    int startY = 250;

    // First row: Threshold, Ratio, Attack
    thresholdSlider.setBounds(startX, startY - knobSize, knobSize, knobSize);
    ratioSlider.setBounds(startX + knobSize + spacing, startY - knobSize, knobSize, knobSize);
    attackSlider.setBounds(startX + 2 * (knobSize + spacing), startY - knobSize, knobSize, knobSize);

    // Second row: Release, Makeup, AutoMakeup, Sidechain
    releaseSlider.setBounds(startX + 3 * (knobSize + spacing), startY - knobSize, knobSize, knobSize);
    makeupGainSlider.setBounds(startX + 4 * (knobSize + spacing), startY - knobSize, knobSize, knobSize);
    autoMakeupButton.setBounds(startX + 5 * (knobSize + spacing), startY - knobSize, knobSize, knobSize);
    sidechainButton.setBounds(startX + 6 * (knobSize + spacing), startY - knobSize, knobSize, knobSize);

    meterBounds = Rectangle<float>(20, 20, 30, 360);
}
