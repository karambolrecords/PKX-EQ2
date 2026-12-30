
#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

class PKXEQ2AudioProcessorEditor final
    : public juce::AudioProcessorEditor,
      private juce::Timer
{
public:
    explicit PKXEQ2AudioProcessorEditor(PKXEQ2AudioProcessor&);
    ~PKXEQ2AudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    PKXEQ2AudioProcessor& audioProcessor;

    static constexpr int NUM_BANDS = 6;

    juce::Component frequencyDisplay;

    juce::Label titleLabel;
    juce::Label subtitleLabel;

    juce::TextButton bypassButton { "BYPASS" };

    juce::Slider outputSlider;
    juce::Label outputLabel;

    std::array<juce::Slider, NUM_BANDS> frequencySliders;
    std::array<juce::Slider, NUM_BANDS> gainSliders;
    std::array<juce::Slider, NUM_BANDS> qSliders;

    std::array<juce::Label, NUM_BANDS> bandLabels;

    std::array<std::unique_ptr<
        juce::AudioProcessorValueTreeState::SliderAttachment>,
        NUM_BANDS> frequencyAttachments;

    std::array<std::unique_ptr<
        juce::AudioProcessorValueTreeState::SliderAttachment>,
        NUM_BANDS> gainAttachments;

    std::array<std::unique_ptr<
        juce::AudioProcessorValueTreeState::SliderAttachment>,
        NUM_BANDS> qAttachments;

    juce::AudioProcessorValueTreeState::ButtonAttachment
        bypassAttachment;

    juce::AudioProcessorValueTreeState::SliderAttachment
        outputAttachment;

    void timerCallback() override;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(
        PKXEQ2AudioProcessorEditor)
};
