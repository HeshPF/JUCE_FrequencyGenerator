#pragma once

#include <JuceHeader.h>

class MainComponent : public juce::AudioAppComponent,
                      private juce::Slider::Listener
{
public:
    MainComponent();
    ~MainComponent() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

    void prepareToPlay(int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

private:
    void sliderValueChanged(juce::Slider* slider) override;

    juce::Label title;
    juce::Label frequencyLabel;
    juce::Label gainLabel;
    juce::Slider frequencySlider;
    juce::Slider gainSlider;

    double currentSampleRate = 44100.0;
    double currentAngle = 0.0;
    double angleDelta = 0.0;
    float gain = 0.15f;
};
