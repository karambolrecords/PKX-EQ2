
#pragma once

#include <JuceHeader.h>
#include <array>

class PKXEQ2AudioProcessor : public juce::AudioProcessor
{
public:
    PKXEQ2AudioProcessor();
    ~PKXEQ2AudioProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;

    void processBlock(
        juce::AudioBuffer<float>&,
        juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;

    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    static constexpr int NUM_BANDS = 6;

    juce::AudioProcessorValueTreeState parameters;

private:
    using Filter = juce::dsp::IIR::Filter<float>;

    std::array<Filter, NUM_BANDS> leftFilters;
    std::array<Filter, NUM_BANDS> rightFilters;

    std::array<juce::dsp::IIR::Coefficients<float>::Ptr, NUM_BANDS>
        leftCoefficients;

    std::array<juce::dsp::IIR::Coefficients<float>::Ptr, NUM_BANDS>
        rightCoefficients;

    double currentSampleRate = 44100.0;

    void updateFilters();

    static juce::AudioProcessorValueTreeState::ParameterLayout
        createParameterLayout();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PKXEQ2AudioProcessor)
};
