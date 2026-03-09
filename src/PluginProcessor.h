#pragma once
#include <JuceHeader.h>

class CompressorAudioProcessor : public AudioProcessor
{
public:
    CompressorAudioProcessor();
    ~CompressorAudioProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (AudioBuffer<float>&, MidiBuffer&) override;
    void processBlock (AudioBuffer<double>&, MidiBuffer&) override;

    AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const String getName() const override;

    int getNumParameters() override;
    float getParameter(int index) override;
    void setParameter(int index, float newValue) override;

    const String getParameterName(int index) override;
    const String getParameterText(int index) override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const String getProgramName(int index) override;
    void changeProgramName(int index, const String& newName) override;

    void getStateInformation(MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    // Getters for editor
    float getGainReduction() const { return gainReduction; }
    float getRMSLevel() const { return rmsLevel; }

private:
    // Parameters
    float threshold = -20.0f;    // dB
    float ratio = 4.0f;
    float attack = 10.0f;        // ms
    float release = 100.0f;      // ms
    float makeupGain = 0.0f;     // dB
    bool autoMakeup = true;      // Auto makeup gain

    // Sidechain
    bool sidechainEnabled = false;
    float sidechainLowCut = 100.0f;   // Hz
    float sidechainHighCut = 5000.0f; // Hz

    // RMS detector
    float rmsLevel = 0.0f;
    float gainReduction = 0.0f;

    // Coefficients for smoothing
    float attackCoeff = 0.0f;
    float releaseCoeff = 0.0f;
    double lastSampleRate = 0.0;

    // Lookahead
    static constexpr int maxDelaySamples = 100;
    float lookaheadBuffer[2][maxDelaySamples];
    int writePosition = 0;

    void updateCoefficients();
    float calculateGainReduction(float inputLevel);
    void applySidechainFilter(float& left, float& right);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(CompressorAudioProcessor)
};
