#include "PluginProcessor.h"
#include "PluginEditor.h"

CompressorAudioProcessor::CompressorAudioProcessor()
{
    updateCoefficients();
}

CompressorAudioProcessor::~CompressorAudioProcessor()
{
}

void CompressorAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    lastSampleRate = sampleRate;
    updateCoefficients();
    rmsLevel = 0.0f;
    gainReduction = 0.0f;
    writePosition = 0;
    // Clear lookahead buffer
    for (int i = 0; i < maxDelaySamples; ++i)
    {
        lookaheadBuffer[0][i] = 0.0f;
        lookaheadBuffer[1][i] = 0.0f;
    }
}

void CompressorAudioProcessor::releaseResources()
{
}

bool CompressorAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    if (layouts.getMainOutputLayout().getNumChannels() != 2)
        return false;

    return layouts.getMainInputLayout().getNumChannels() ==
           layouts.getMainOutputLayout().getNumChannels();
}

void CompressorAudioProcessor::updateCoefficients()
{
    // Convert ms to seconds
    double attackSec = attack / 1000.0;
    double releaseSec = release / 1000.0;

    // Calculate coefficients for exponential smoothing
    double sr = lastSampleRate > 0 ? lastSampleRate : getSampleRate();
    attackCoeff = 1.0 - exp(-1.0 / (sr * attackSec));
    releaseCoeff = 1.0 - exp(-1.0 / (sr * releaseSec));
}

void CompressorAudioProcessor::applySidechainFilter(float& left, float& right)
{
    // Simple first-order high-pass filter for sidechain
    static float hpState[2] = {0.0f, 0.0f};
    float cutoff = sidechainLowCut;
    float sr = lastSampleRate > 0 ? lastSampleRate : getSampleRate();
    float alpha = 1.0f / (1.0f + cutoff / (2.0f * (float)M_PI * sr));

    // Process left channel
    float filteredLeft = (left - hpState[0]) * alpha + hpState[0] * (1.0f - alpha);
    hpState[0] = filteredLeft;
    left = filteredLeft;

    // Process right channel
    float filteredRight = (right - hpState[1]) * alpha + hpState[1] * (1.0f - alpha);
    hpState[1] = filteredRight;
    right = filteredRight;
}

float CompressorAudioProcessor::calculateGainReduction(float inputLevel)
{
    // Convert to dB
    float inputDb = 20.0f * log10(inputLevel + 0.0001f);

    // Calculate gain reduction
    float diff = threshold - inputDb;
    if (diff > 0)
    {
        // Apply compression
        float compression = diff * (1.0f - 1.0f / ratio);

        // Calculate makeup gain if auto Make-up is enabled
        float finalGain = compression;
        if (autoMakeup)
        {
            // Auto makeup = ratio-1 dB boost
            float autoMakeupDb = diff * (1.0f - 1.0f / ratio);
            finalGain -= autoMakeupDb;
        }
        else
        {
            finalGain -= makeupGain;
        }

        return jmin(0.0f, finalGain);
    }

    return 0.0f;
}

void CompressorAudioProcessor::processBlock(AudioBuffer<float>& buffer, MidiBuffer& midiMessages)
{
    auto numChannels = buffer.getNumChannels();
    auto numSamples = buffer.getNumSamples();

    // Update coefficients if sample rate changed
    if (getSampleRate() != lastSampleRate)
    {
        updateCoefficients();
        lastSampleRate = getSampleRate();
    }

    // Process each sample with lookahead
    for (int sample = 0; sample < numSamples; ++sample)
    {
        // Store current sample in lookahead buffer
        lookaheadBuffer[0][writePosition] = buffer.getSample(0, sample);
        lookaheadBuffer[1][writePosition] = buffer.getSample(1, sample);

        // Calculate RMS from lookahead buffer (previous samples)
        float sumSq = 0.0f;
        int lookaheadSize = 20; // ~1ms at 44.1kHz
        int readPos = writePosition;
        for (int i = 0; i < lookaheadSize && i < numSamples; ++i)
        {
            float left = lookaheadBuffer[0][readPos];
            float right = lookaheadBuffer[1][readPos];

            if (sidechainEnabled)
                applySidechainFilter(left, right);

            sumSq += left * left + right * right;
            readPos = (readPos + 1) % maxDelaySamples;
        }

        float magnitude = sqrtf(sumSq / (lookaheadSize * 2));

        // Smooth RMS detector
        if (magnitude > rmsLevel)
            rmsLevel += attackCoeff * (magnitude - rmsLevel);
        else
            rmsLevel += releaseCoeff * (magnitude - rmsLevel);

        // Calculate gain reduction
        float targetGain = calculateGainReduction(rmsLevel + 0.0001f);

        // Smooth the gain transition
        if (targetGain < gainReduction)
            gainReduction += attackCoeff * (targetGain - gainReduction);
        else
            gainReduction += releaseCoeff * (targetGain - gainReduction);

        // Read from lookahead buffer (with delay for lookahead)
        int delaySamples = 10; // 10 samples lookahead
        int readSample = (writePosition - delaySamples + maxDelaySamples) % maxDelaySamples;
        float left = lookaheadBuffer[0][readSample];
        float right = lookaheadBuffer[1][readSample];

        // Apply gain reduction
        float gain = powf(10.0f, gainReduction / 20.0f);
        buffer.setSample(0, sample, left * gain);
        buffer.setSample(1, sample, right * gain);

        writePosition = (writePosition + 1) % maxDelaySamples;
    }
}

void CompressorAudioProcessor::processBlock(AudioBuffer<double>& buffer, MidiBuffer& midiMessages)
{
    auto numChannels = buffer.getNumChannels();
    auto numSamples = buffer.getNumSamples();

    for (int sample = 0; sample < numSamples; ++sample)
    {
        double left = buffer.getSample(0, sample);
        double right = buffer.getSample(1, sample);

        if (sidechainEnabled)
        {
            // Simple sidechain filter for double precision
            static double hpState[2] = {0.0, 0.0};
            float cutoff = sidechainLowCut;
            double sr = lastSampleRate > 0 ? lastSampleRate : getSampleRate();
            double alpha = 1.0 / (1.0 + cutoff / (2.0 * M_PI * sr));

            left = (left - hpState[0]) * alpha + hpState[0] * (1.0 - alpha);
            hpState[0] = left;
            right = (right - hpState[1]) * alpha + hpState[1] * (1.0 - alpha);
            hpState[1] = right;
        }

        double magnitude = sqrt(left * left + right * right) / sqrt(2.0);

        if (magnitude > rmsLevel)
            rmsLevel += attackCoeff * (magnitude - rmsLevel);
        else
            rmsLevel += releaseCoeff * (magnitude - rmsLevel);

        double targetGain = calculateGainReduction((float)(rmsLevel + 0.0001));
        if (targetGain < gainReduction)
            gainReduction += attackCoeff * (targetGain - gainReduction);
        else
            gainReduction += releaseCoeff * (targetGain - gainReduction);

        double gain = pow(10.0, gainReduction / 20.0);
        buffer.setSample(0, sample, left * gain);
        buffer.setSample(1, sample, right * gain);
    }
}

AudioProcessorEditor* CompressorAudioProcessor::createEditor()
{
    return new CompressorAudioProcessorEditor(*this);
}

bool CompressorAudioProcessor::hasEditor() const
{
    return true;
}

const String CompressorAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

int CompressorAudioProcessor::getNumParameters()
{
    return 7;
}

float CompressorAudioProcessor::getParameter(int index)
{
    switch (index)
    {
    case 0: return threshold;
    case 1: return ratio;
    case 2: return attack;
    case 3: return release;
    case 4: return makeupGain;
    case 5: return autoMakeup ? 1.0f : 0.0f;
    case 6: return sidechainEnabled ? 1.0f : 0.0f;
    default: return 0.0f;
    }
}

void CompressorAudioProcessor::setParameter(int index, float newValue)
{
    switch (index)
    {
    case 0:
        threshold = newValue;
        break;
    case 1:
        ratio = newValue;
        break;
    case 2:
        attack = newValue;
        updateCoefficients();
        break;
    case 3:
        release = newValue;
        updateCoefficients();
        break;
    case 4:
        makeupGain = newValue;
        break;
    case 5:
        autoMakeup = (newValue > 0.5f);
        break;
    case 6:
        sidechainEnabled = (newValue > 0.5f);
        break;
    }
}

const String CompressorAudioProcessor::getParameterName(int index)
{
    switch (index)
    {
    case 0: return "Threshold";
    case 1: return "Ratio";
    case 2: return "Attack";
    case 3: return "Release";
    case 4: return "Makeup";
    case 5: return "AutoMakeup";
    case 6: return "Sidechain";
    default: return "";
    }
}

const String CompressorAudioProcessor::getParameterText(int index)
{
    switch (index)
    {
    case 0: return String(threshold, 1) + " dB";
    case 1: return String(ratio, 1) + ":1";
    case 2: return String(attack, 0) + " ms";
    case 3: return String(release, 0) + " ms";
    case 4: return String(makeupGain, 1) + " dB";
    case 5: return autoMakeup ? "ON" : "OFF";
    case 6: return sidechainEnabled ? "ON" : "OFF";
    default: return "";
    }
}

int CompressorAudioProcessor::getNumPrograms()
{
    return 1;
}

int CompressorAudioProcessor::getCurrentProgram()
{
    return 0;
}

void CompressorAudioProcessor::setCurrentProgram(int index)
{
}

const String CompressorAudioProcessor::getProgramName(int index)
{
    return "Default";
}

void CompressorAudioProcessor::changeProgramName(int index, const String& newName)
{
}

void CompressorAudioProcessor::getStateInformation(MemoryBlock& destData)
{
    auto state = std::unique_ptr<XmlElement>(new XmlElement("CompressorState"));
    state->setAttribute("threshold", threshold);
    state->setAttribute("ratio", ratio);
    state->setAttribute("attack", attack);
    state->setAttribute("release", release);
    state->setAttribute("makeupGain", makeupGain);
    state->setAttribute("autoMakeup", autoMakeup ? "1" : "0");
    state->setAttribute("sidechainEnabled", sidechainEnabled ? "1" : "0");

    copyXmlToBinary(*state, destData);
}

void CompressorAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    auto state = getXmlFromBinary(data, sizeInBytes);
    if (state != nullptr)
    {
        threshold = state->getDoubleAttribute("threshold", -20.0);
        ratio = state->getDoubleAttribute("ratio", 4.0);
        attack = state->getDoubleAttribute("attack", 10.0);
        release = state->getDoubleAttribute("release", 100.0);
        makeupGain = state->getDoubleAttribute("makeupGain", 0.0);
        autoMakeup = state->getIntAttribute("autoMakeup", 1) == 1;
        sidechainEnabled = state->getIntAttribute("sidechainEnabled", 0) == 1;
    }
}

JUCE_IMPLEMENT_NON_COPYABLE_WITH_LEAK_DETECTOR(CompressorAudioProcessor)
