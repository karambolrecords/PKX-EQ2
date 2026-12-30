
#include "PluginProcessor.h"
#include "PluginEditor.h"

PKXEQ2AudioProcessor::PKXEQ2AudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PKX_EQ2_PARAMETERS", createParameterLayout())
{
}

PKXEQ2AudioProcessor::~PKXEQ2AudioProcessor() = default;

juce::AudioProcessorValueTreeState::ParameterLayout
PKXEQ2AudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    for (int i = 0; i < NUM_BANDS; ++i)
    {
        const juce::String prefix = "BAND" + juce::String(i + 1);

        layout.add(std::make_unique<juce::AudioParameterBool>(
            prefix + "_ON",
            "Band " + juce::String(i + 1) + " On",
            true));

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            prefix + "_FREQ",
            "Band " + juce::String(i + 1) + " Frequency",
            juce::NormalisableRange<float>(20.0f, 20000.0f, 1.0f, 0.25f),
            100.0f * std::pow(4.0f, static_cast<float>(i))));

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            prefix + "_GAIN",
            "Band " + juce::String(i + 1) + " Gain",
            juce::NormalisableRange<float>(-18.0f, 18.0f, 0.1f),
            0.0f));

        layout.add(std::make_unique<juce::AudioParameterFloat>(
            prefix + "_Q",
            "Band " + juce::String(i + 1) + " Q",
            juce::NormalisableRange<float>(0.1f, 10.0f, 0.01f),
            1.0f));
    }

    layout.add(std::make_unique<juce::AudioParameterBool>(
        "BYPASS", "Bypass", false));

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        "OUTPUT",
        "Output",
        juce::NormalisableRange<float>(-24.0f, 12.0f, 0.1f),
        0.0f));

    return layout;
}

void PKXEQ2AudioProcessor::prepareToPlay(
    double sampleRate,
    int samplesPerBlock)
{
    juce::ignoreUnused(samplesPerBlock);

    currentSampleRate = sampleRate;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    spec.numChannels = 1;

    for (int i = 0; i < NUM_BANDS; ++i)
    {
        leftFilters[i].reset();
        rightFilters[i].reset();
    }

    updateFilters();
}

void PKXEQ2AudioProcessor::releaseResources()
{
}

bool PKXEQ2AudioProcessor::isBusesLayoutSupported(
    const BusesLayout& layouts) const
{
    const auto mainInput = layouts.getMainInputChannelSet();
    const auto mainOutput = layouts.getMainOutputChannelSet();

    return mainInput == mainOutput
        && (mainOutput == juce::AudioChannelSet::mono()
            || mainOutput == juce::AudioChannelSet::stereo());
}

void PKXEQ2AudioProcessor::updateFilters()
{
    for (int i = 0; i < NUM_BANDS; ++i)
    {
        const juce::String prefix = "BAND" + juce::String(i + 1);

        const float frequency = juce::jlimit(
            20.0f, static_cast<float>(currentSampleRate * 0.45),
            parameters.getRawParameterValue(prefix + "_FREQ")->load());

        const float gain = parameters.getRawParameterValue(
            prefix + "_GAIN")->load();

        const float q = parameters.getRawParameterValue(
            prefix + "_Q")->load();

        const bool enabled = parameters.getRawParameterValue(
            prefix + "_ON")->load() > 0.5f;

        if (enabled)
        {
            auto coefficients =
                juce::dsp::IIR::Coefficients<float>::makePeakFilter(
                    currentSampleRate,
                    frequency,
                    q,
                    juce::Decibels::decibelsToGain(gain));

            *leftFilters[i].coefficients = *coefficients;
            *rightFilters[i].coefficients = *coefficients;
        }
        else
        {
            auto coefficients =
                juce::dsp::IIR::Coefficients<float>::makeAllPass(
                    currentSampleRate, frequency, q);

            *leftFilters[i].coefficients = *coefficients;
            *rightFilters[i].coefficients = *coefficients;
        }
    }
}

void PKXEQ2AudioProcessor::processBlock(
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages)
{
    juce::ignoreUnused(midiMessages);

    juce::ScopedNoDenormals noDenormals;

    if (parameters.getRawParameterValue("BYPASS")->load() < 0.5f)
    {
        updateFilters();

        for (int channel = 0; channel < buffer.getNumChannels(); ++channel)
        {
            auto& filters = channel == 0 ? leftFilters : rightFilters;

            juce::dsp::AudioBlock<float> block(buffer);
            auto singleChannelBlock = block.getSingleChannelBlock(
                static_cast<size_t>(channel));

            juce::dsp::ProcessContextReplacing<float> context(
                singleChannelBlock);

            for (int i = 0; i < NUM_BANDS; ++i)
                filters[i].process(context);
        }
    }

    const float outputGain = juce::Decibels::decibelsToGain(
        parameters.getRawParameterValue("OUTPUT")->load());

    buffer.applyGain(outputGain);
}

juce::AudioProcessorEditor* PKXEQ2AudioProcessor::createEditor()
{
    return new PKXEQ2AudioProcessorEditor(*this);
}

bool PKXEQ2AudioProcessor::hasEditor() const
{
    return true;
}

const juce::String PKXEQ2AudioProcessor::getName() const
{
    return "PKX-EQ2";
}

bool PKXEQ2AudioProcessor::acceptsMidi() const
{
    return false;
}

bool PKXEQ2AudioProcessor::producesMidi() const
{
    return false;
}

bool PKXEQ2AudioProcessor::isMidiEffect() const
{
    return false;
}

double PKXEQ2AudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int PKXEQ2AudioProcessor::getNumPrograms()
{
    return 1;
}

int PKXEQ2AudioProcessor::getCurrentProgram()
{
    return 0;
}

void PKXEQ2AudioProcessor::setCurrentProgram(int index)
{
    juce::ignoreUnused(index);
}

const juce::String PKXEQ2AudioProcessor::getProgramName(int index)
{
    juce::ignoreUnused(index);
    return {};
}

void PKXEQ2AudioProcessor::changeProgramName(
    int index,
    const juce::String& newName)
{
    juce::ignoreUnused(index, newName);
}

void PKXEQ2AudioProcessor::getStateInformation(
    juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void PKXEQ2AudioProcessor::setStateInformation(
    const void* data,
    int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml(
        getXmlFromBinary(data, sizeInBytes));

    if (xml != nullptr && xml->hasTagName(parameters.state.getType()))
        parameters.replaceState(juce::ValueTree::fromXml(*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new PKXEQ2AudioProcessor();
}
