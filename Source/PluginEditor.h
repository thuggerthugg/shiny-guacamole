#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class StickkyDoseAudioProcessorEditor : public juce::AudioProcessorEditor {
public:
    explicit StickkyDoseAudioProcessorEditor(StickkyDoseAudioProcessor&);
    ~StickkyDoseAudioProcessorEditor() override = default;
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    StickkyDoseAudioProcessor& audioProcessor;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StickkyDoseAudioProcessorEditor)
};
