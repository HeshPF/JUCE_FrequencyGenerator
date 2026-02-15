#include "MainComponent.h"

#include <cmath>

namespace
{
constexpr auto twoPi = juce::MathConstants<double>::twoPi;
}

MainComponent::MainComponent()
{
    title.setText("Hello from JUCE on Raspberry Pi 5!", juce::dontSendNotification);
    title.setJustificationType(juce::Justification::centred);
    addAndMakeVisible(title);

    frequencyLabel.setText("Frequency (Hz)", juce::dontSendNotification);
    frequencyLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(frequencyLabel);

    frequencySlider.setRange(50.0, 2000.0, 1.0);
    frequencySlider.setValue(440.0);
    frequencySlider.setSliderStyle(juce::Slider::LinearHorizontal);
    frequencySlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 80, 24);
    frequencySlider.addListener(this);
    addAndMakeVisible(frequencySlider);

    gainLabel.setText("Gain", juce::dontSendNotification);
    gainLabel.setJustificationType(juce::Justification::centredLeft);
    addAndMakeVisible(gainLabel);

    gainSlider.setRange(0.0, 0.8, 0.01);
    gainSlider.setValue(gain);
    gainSlider.setSliderStyle(juce::Slider::LinearHorizontal);
    gainSlider.setTextBoxStyle(juce::Slider::TextBoxRight, false, 80, 24);
    gainSlider.addListener(this);
    addAndMakeVisible(gainSlider);

    setAudioChannels(2, 2);

    setSize(640, 360);
}

MainComponent::~MainComponent()
{
    shutdownAudio();
    frequencySlider.removeListener(this);
    gainSlider.removeListener(this);
}

void MainComponent::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colours::darkslategrey);
}

void MainComponent::resized()
{
    auto bounds = getLocalBounds().reduced(20);
    title.setBounds(bounds.removeFromTop(50));
    bounds.removeFromTop(12);

    frequencyLabel.setBounds(bounds.removeFromTop(24));
    frequencySlider.setBounds(bounds.removeFromTop(36));
    bounds.removeFromTop(8);
    gainLabel.setBounds(bounds.removeFromTop(24));
    gainSlider.setBounds(bounds.removeFromTop(36));
}

void MainComponent::prepareToPlay(int, double sampleRate)
{
    currentSampleRate = sampleRate > 0.0 ? sampleRate : 44100.0;
    currentAngle = 0.0;
    angleDelta = twoPi * frequencySlider.getValue() / currentSampleRate;
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    if (bufferToFill.buffer == nullptr)
        return;

    auto* buffer = bufferToFill.buffer;
    const auto numOutputChannels = buffer->getNumChannels();

    for (int sample = 0; sample < bufferToFill.numSamples; ++sample)
    {
        const auto synthSample = gain * static_cast<float>(std::sin(currentAngle));
        currentAngle += angleDelta;

        if (currentAngle >= twoPi)
            currentAngle -= twoPi;

        for (int channel = 0; channel < numOutputChannels; ++channel)
            buffer->setSample(channel, bufferToFill.startSample + sample, synthSample);
    }
}

void MainComponent::releaseResources()
{
}

void MainComponent::sliderValueChanged(juce::Slider* slider)
{
    if (slider == &frequencySlider)
        angleDelta = twoPi * frequencySlider.getValue() / currentSampleRate;

    if (slider == &gainSlider)
        gain = static_cast<float>(gainSlider.getValue());
}
