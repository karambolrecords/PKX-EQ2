
#include "PluginEditor.h"
#include <cmath>

PKXEQ2AudioProcessorEditor::PKXEQ2AudioProcessorEditor(
    PKXEQ2AudioProcessor& processor)
    : AudioProcessorEditor(&processor),
      audioProcessor(processor),
      bypassAttachment(
          audioProcessor.parameters,
          "BYPASS",
          bypassButton),
      outputAttachment(
          audioProcessor.parameters,
          "OUTPUT",
          outputSlider)
{
    setSize(1100, 700);

    titleLabel.setText("PKX AUDIO", juce::dontSendNotification);
    titleLabel.setFont(juce::Font(26.0f, juce::Font::bold));
    titleLabel.setColour(
        juce::Label::textColourId,
        juce::Colour(0xffe7d9bd));
    addAndMakeVisible(titleLabel);

    subtitleLabel.setText(
        "PKX-EQ2  |  PARAMETRIC EQUALIZER",
        juce::dontSendNotification);
    subtitleLabel.setFont(juce::Font(12.0f));
    subtitleLabel.setColour(
        juce::Label::textColourId,
        juce::Colour(0xffa99c84));
    addAndMakeVisible(subtitleLabel);

    bypassButton.setClickingTogglesState(true);
    bypassButton.setColour(
        juce::TextButton::buttonColourId,
        juce::Colour(0xff39362e));
    bypassButton.setColour(
        juce::TextButton::buttonOnColourId,
        juce::Colour(0xffc18b43));
    bypassButton.setColour(
        juce::TextButton::textColourOffId,
        juce::Colour(0xffe7d9bd));
    bypassButton.setColour(
        juce::TextButton::textColourOnId,
        juce::Colour(0xff171714));
    addAndMakeVisible(bypassButton);

    outputLabel.setText("OUTPUT", juce::dontSendNotification);
    outputLabel.setJustificationType(juce::Justification::centred);
    outputLabel.setColour(
        juce::Label::textColourId,
        juce::Colour(0xffc7b99d));
    addAndMakeVisible(outputLabel);

    outputSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    outputSlider.setTextBoxStyle(
        juce::Slider::TextBoxBelow, false, 75, 22);
    outputSlider.setColour(
        juce::Slider::rotarySliderFillColourId,
        juce::Colour(0xffc18b43));
    outputSlider.setColour(
        juce::Slider::thumbColourId,
        juce::Colour(0xffead9b5));
    outputSlider.setColour(
        juce::Slider::textBoxTextColourId,
        juce::Colour(0xffead9b5));
    outputSlider.setColour(
        juce::Slider::textBoxBackgroundColourId,
        juce::Colour(0xff292720));
    addAndMakeVisible(outputSlider);

    const std::array<juce::String, NUM_BANDS> bandNames =
    {
        "LOW",
        "LOW MID",
        "MID",
        "HIGH MID",
        "HIGH",
        "AIR"
    };

    for (int i = 0; i < NUM_BANDS; ++i)
    {
        const juce::String prefix = "BAND" + juce::String(i + 1);

        bandLabels[i].setText(
            bandNames[static_cast<size_t>(i)],
            juce::dontSendNotification);

        bandLabels[i].setJustificationType(
            juce::Justification::centred);

        bandLabels[i].setFont(
            juce::Font(13.0f, juce::Font::bold));

        bandLabels[i].setColour(
            juce::Label::textColourId,
            juce::Colour(0xffd8c7a4));

        addAndMakeVisible(bandLabels[i]);

        frequencySliders[i].setSliderStyle(
            juce::Slider::RotaryHorizontalVerticalDrag);

        frequencySliders[i].setTextBoxStyle(
            juce::Slider::TextBoxBelow, false, 85, 22);

        frequencySliders[i].setTextValueSuffix(" Hz");

        frequencySliders[i].setColour(
            juce::Slider::rotarySliderFillColourId,
            juce::Colour(0xffc18b43));

        frequencySliders[i].setColour(
            juce::Slider::thumbColourId,
            juce::Colour(0xffead9b5));

        frequencySliders[i].setColour(
            juce::Slider::textBoxTextColourId,
            juce::Colour(0xffead9b5));

        frequencySliders[i].setColour(
            juce::Slider::textBoxBackgroundColourId,
            juce::Colour(0xff292720));

        addAndMakeVisible(frequencySliders[i]);

        gainSliders[i].setSliderStyle(
            juce::Slider::RotaryHorizontalVerticalDrag);

        gainSliders[i].setTextBoxStyle(
            juce::Slider::TextBoxBelow, false, 85, 22);

        gainSliders[i].setTextValueSuffix(" dB");

        gainSliders[i].setColour(
            juce::Slider::rotarySliderFillColourId,
            juce::Colour(0xffc18b43));

        gainSliders[i].setColour(
            juce::Slider::thumbColourId,
            juce::Colour(0xffead9b5));

        gainSliders[i].setColour(
            juce::Slider::textBoxTextColourId,
            juce::Colour(0xffead9b5));

        gainSliders[i].setColour(
            juce::Slider::textBoxBackgroundColourId,
            juce::Colour(0xff292720));

        addAndMakeVisible(gainSliders[i]);

        qSliders[i].setSliderStyle(
            juce::Slider::RotaryHorizontalVerticalDrag);

        qSliders[i].setTextBoxStyle(
            juce::Slider::TextBoxBelow, false, 85, 22);

        qSliders[i].setColour(
            juce::Slider::rotarySliderFillColourId,
            juce::Colour(0xffc18b43));

        qSliders[i].setColour(
            juce::Slider::thumbColourId,
            juce::Colour(0xffead9b5));

        qSliders[i].setColour(
            juce::Slider::textBoxTextColourId,
            juce::Colour(0xffead9b5));

        qSliders[i].setColour(
            juce::Slider::textBoxBackgroundColourId,
            juce::Colour(0xff292720));

        addAndMakeVisible(qSliders[i]);

        frequencyAttachments[i] =
            std::make_unique<
                juce::AudioProcessorValueTreeState::SliderAttachment>(
                    audioProcessor.parameters,
                    prefix + "_FREQ",
                    frequencySliders[i]);

        gainAttachments[i] =
            std::make_unique<
                juce::AudioProcessorValueTreeState::SliderAttachment>(
                    audioProcessor.parameters,
                    prefix + "_GAIN",
                    gainSliders[i]);

        qAttachments[i] =
            std::make_unique<
                juce::AudioProcessorValueTreeState::SliderAttachment>(
                    audioProcessor.parameters,
                    prefix + "_Q",
                    qSliders[i]);
    }

    startTimerHz(30);
}

PKXEQ2AudioProcessorEditor::~PKXEQ2AudioProcessorEditor()
{
    stopTimer();
}

void PKXEQ2AudioProcessorEditor::paint(juce::Graphics& g)
{
    const auto background = juce::Colour(0xff201f1a);
    const auto panel = juce::Colour(0xff2b2922);
    const auto accent = juce::Colour(0xffc18b43);
    const auto text = juce::Colour(0xffc7b99d);

    g.fillAll(background);

    auto bounds = getLocalBounds().toFloat();

    g.setColour(juce::Colour(0xff81745c));
    g.drawRoundedRectangle(
        bounds.reduced(8.0f),
        8.0f,
        1.5f);

    g.setColour(panel);
    g.fillRoundedRectangle(
        20.0f,
        75.0f,
        1060.0f,
        300.0f,
        8.0f);

    g.setColour(accent);
    g.drawRoundedRectangle(
        20.0f,
        75.0f,
        1060.0f,
        300.0f,
        8.0f,
        1.0f);

    const juce::Rectangle<float> graph(
        55.0f, 110.0f, 990.0f, 225.0f);

    g.setColour(juce::Colour(0xff494438));

    for (int i = 0; i <= 10; ++i)
    {
        const float x = graph.getX()
            + graph.getWidth() * i / 10.0f;

        g.drawVerticalLine(
            static_cast<int>(x),
            graph.getY(),
            graph.getBottom());
    }

    for (int i = 0; i <= 6; ++i)
    {
        const float y = graph.getY()
            + graph.getHeight() * i / 6.0f;

        g.drawHorizontalLine(
            static_cast<int>(y),
            graph.getX(),
            graph.getRight());
    }

    g.setColour(text);
    g.setFont(11.0f);

    g.drawText(
        "20 Hz",
        45, 338, 70, 20,
        juce::Justification::left);

    g.drawText(
        "1 kHz",
        510, 338, 70, 20,
        juce::Justification::centred);

    g.drawText(
        "20 kHz",
        970, 338, 70, 20,
        juce::Justification::right);

    g.drawText(
        "+18 dB",
        25, 105, 50, 15,
        juce::Justification::left);

    g.drawText(
        "0 dB",
        25, 215, 50, 15,
        juce::Justification::left);

    g.drawText(
        "-18 dB",
        25, 320, 50, 15,
        juce::Justification::left);

    g.setColour(accent);
    g.setFont(14.0f);

    g.drawText(
        "PARAMETRIC CONTROL",
        35, 390, 250, 25,
        juce::Justification::left);

    g.setColour(juce::Colour(0xff81745c));

    g.drawHorizontalLine(
        420, 25.0f, 1075.0f);
}

void PKXEQ2AudioProcessorEditor::resized()
{
    titleLabel.setBounds(30, 18, 220, 35);
    subtitleLabel.setBounds(250, 23, 350, 25);

    bypassButton.setBounds(850, 20, 100, 32);

    outputLabel.setBounds(970, 15, 100, 20);
    outputSlider.setBounds(970, 35, 100, 100);

    const int startX = 35;
    const int columnWidth = 165;
    const int topY = 440;

    for (int i = 0; i < NUM_BANDS; ++i)
    {
        const int x = startX + i * columnWidth;

        bandLabels[i].setBounds(x, topY, 150, 25);

        frequencySliders[i].setBounds(
            x + 15, topY + 35, 120, 105);

        gainSliders[i].setBounds(
            x + 15, topY + 145, 120, 105);

        qSliders[i].setBounds(
            x + 15, topY + 255, 120, 105);
    }
}

void PKXEQ2AudioProcessorEditor::timerCallback()
{
    repaint();
}
