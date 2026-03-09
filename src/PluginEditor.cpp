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
    thresholdLabel.setText("THRESH", NotificationType::dontSendNotification);
    ratioLabel.setText("RATIO", NotificationType::dontSendNotification);
    attackLabel.setText("ATTACK", NotificationType::dontSendNotification);
    releaseLabel.setText("RELEASE", NotificationType::dontSendNotification);
    makeupGainLabel.setText("MAKEUP", NotificationType::dontSendNotification);
    autoMakeupLabel.setText("AUTO", NotificationType::dontSendNotification);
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

    setSize(960, 480);
}

CompressorAudioProcessorEditor::~CompressorAudioProcessorEditor()
{
}

void CompressorAudioProcessorEditor::drawCrabsLogo(Graphics& g, Rectangle<float> bounds)
{
    // Draw a stylized crab logo
    g.setColour(Colours::orange);
    
    // Crab body (hexagon-like)
    Path body;
    body.addEllipse(bounds.withSize(40, 30));
    g.fillPath(body);
    
    // Crab claws
    g.setColour(Colours::white);
    g.fillRect(bounds.getX() - 10, bounds.getY() - 10, 5, 20);
    g.fillRect(bounds.getX() + 45, bounds.getY() - 10, 5, 20);
    
    // Crab eyes
    g.setColour(Colours::black);
    g.fillEllipse(bounds.getX() + 5, bounds.getY() - 5, 4, 4);
    g.fillEllipse(bounds.getX() + 31, bounds.getY() - 5, 4, 4);
}

void CompressorAudioProcessorEditor::paint(Graphics& g)
{
    // Background - Dark theme with crab accent colors
    g.fillAll(Colours::greyLevel(0.15f));
    
    // Top banner with Crabs Corp branding
    Rectangle<float> banner(0, 0, getWidth(), 60);
    g.setColour(Colours::greyLevel(0.25f));
    g.fillRoundedRectangle(banner, 8.0f);
    
    // Draw Crabs Corp logo
    drawCrabsLogo(g, banner.withX(20).withY(15));

    // Title with Crabs Corp branding
    g.setColour(Colours::white);
    g.setFont(32.0f);
    g.drawText("Crabs Compressor 2026", 
               banner.withX(80), 
               Justification::centredLeft);
    
    g.setFont(14.0f);
    g.setColour(Colours::orange);
    g.drawText("CRABS CORP", 
               banner.withX(80).withY(40), 
               Justification::centredLeft);

    // Meter background - premium dark metal look
    Rectangle<float> meterRect(20, 90, 40, 350);
    g.setColour(Colours::greyLevel(0.35f));
    g.fillRoundedRectangle(meterRect, 6.0f);
    
    // Meter border
    g.setColour(Colours::orange);
    g.drawRoundedRectangle(meterRect, 6.0f, 2.0f);

    // Meter segments (20 segments)
    float segmentHeight = 350.0f / 20.0f;
    float gainReduction = processor.getGainReduction();
    
    for (int i = 0; i < 20; ++i)
    {
        float segmentY = meterRect.getY() + 350.0f - ((i + 1) * segmentHeight);
        Rectangle<float> segment(meterRect.getX() + 2, segmentY, meterRect.getWidth() - 4, segmentHeight - 2);
        
        // Color based on level (green to orange to red)
        if (i < 15)
            g.setColour(Colours::green);
        else if (i < 18)
            g.setColour(Colours::orange);
        else
            g.setColour(Colours::red);
        
        // Only fill segments up to the current gain reduction
        if (gainReduction < -((20 - i) * 1.0f))
        {
            g.fillRoundedRectangle(segment, 3.0f);
        }
        else
        {
            // Draw empty segment outline
            g.setColour(Colours::greyLevel(0.2f));
            g.drawRoundedRectangle(segment, 3.0f, 1.0f);
        }
    }

    // Meter scale
    g.setColour(Colours::white);
    g.setFont(11.0f);
    for (int db = -20; db <= 0; db += 4)
    {
        float y = meterRect.getY() + 350.0f - (20 + db) * (350.0f / 20.0f);
        g.drawText(String(db), meterRect.getRight() + 5, y - 6, 25, 12, Justification::left);
    }

    // Branding footer
    Rectangle<float> footer(0, getHeight() - 20, getWidth(), 20);
    g.setColour(Colours::greyLevel(0.2f));
    g.fillRect(footer);
    
    g.setColour(Colours::orange);
    g.setFont(10.0f);
    g.drawText("Made with 🦀 by Crabs Corp", 
               footer.withX(10), 
               Justification::centredLeft);
}

void CompressorAudioProcessorEditor::resized()
{
    // Layout for 960x480 window
    // Knobs arranged in two rows with Crabs Corp branding
    
    int knobSize = 90;
    int spacing = 25;
    
    int startX = 40;
    int startY = 200;
    
    // First row: Threshold, Ratio, Attack
    thresholdSlider.setBounds(startX, startY - knobSize, knobSize, knobSize);
    ratioSlider.setBounds(startX + knobSize + spacing, startY - knobSize, knobSize, knobSize);
    attackSlider.setBounds(startX + 2 * (knobSize + spacing), startY - knobSize, knobSize, knobSize);
    
    // Second row: Release, Makeup, AutoMakeup, Sidechain
    releaseSlider.setBounds(startX + 3 * (knobSize + spacing), startY - knobSize, knobSize, knobSize);
    makeupGainSlider.setBounds(startX + 4 * (knobSize + spacing), startY - knobSize, knobSize, knobSize);
    autoMakeupButton.setBounds(startX + 5 * (knobSize + spacing), startY - knobSize, knobSize, knobSize);
    sidechainButton.setBounds(startX + 6 * (knobSize + spacing), startY - knobSize, knobSize, knobSize);
    
    meterBounds = Rectangle<float>(20, 90, 40, 350);
}
