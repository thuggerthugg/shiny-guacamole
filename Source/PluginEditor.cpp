#include "PluginEditor.h"

StickkyDoseAudioProcessorEditor::StickkyDoseAudioProcessorEditor(StickkyDoseAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p) {
    setSize(920, 520);
}

void StickkyDoseAudioProcessorEditor::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xff14151a));

    auto shell = getLocalBounds().toFloat().reduced(14.0f);
    g.setColour(juce::Colour(0xffcfd4de));
    g.fillRoundedRectangle(shell, 20.0f);

    g.setColour(juce::Colour(0xff1e222b));
    g.setFont(juce::Font(juce::FontOptions(16.0f).withStyle("Bold")));
    g.drawText("STICKKYDOSE // SD-CRT01", 28, 20, 320, 24, juce::Justification::left);
    g.drawText("PURPLE EDITION", shell.getRight() - 200.0f, 20.0f, 180.0f, 24.0f, juce::Justification::right);

    auto crt = juce::Rectangle<float>(28.0f, 54.0f, shell.getWidth() - 250.0f, shell.getHeight() - 56.0f);
    g.setColour(juce::Colour(0xff9a9fa9));
    g.fillRoundedRectangle(crt, 26.0f);

    auto screen = crt.reduced(10.0f);
    juce::ColourGradient grad(juce::Colour(0xffb36bff), screen.getCentreX(), screen.getY(),
                             juce::Colour(0xff19092b), screen.getCentreX(), screen.getBottom(), false);
    grad.addColour(0.55, juce::Colour(0xff7c2ae8));
    g.setGradientFill(grad);
    g.fillRoundedRectangle(screen, 20.0f);

    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(juce::FontOptions(24.0f).withStyle("Bold")));
    g.drawText("what are we cooking?", screen.getX() + 24.0f, screen.getY() + 24.0f, 420.0f, 36.0f, juce::Justification::left);

    g.setFont(juce::Font(juce::FontOptions(15.0f)));
    g.drawText("132 Scales Ready  |  talk / type  |  sound like anyone  |  steal a mix",
               screen.getX() + 24.0f, screen.getY() + 70.0f, screen.getWidth() - 48.0f, 28.0f, juce::Justification::left);

    auto rightPanel = juce::Rectangle<float>(crt.getRight() + 14.0f, 54.0f, 196.0f, shell.getHeight() - 56.0f);
    g.setColour(juce::Colour(0xffbcc2ce));
    g.fillRoundedRectangle(rightPanel, 16.0f);

    auto knob = juce::Rectangle<float>(rightPanel.getCentreX() - 48.0f, rightPanel.getBottom() - 140.0f, 96.0f, 96.0f);
    g.setColour(juce::Colour(0xff343842));
    g.fillEllipse(knob);
    g.setColour(juce::Colour(0xff8b2cf5));
    g.drawLine(knob.getCentreX(), knob.getCentreY(), knob.getCentreX(), knob.getY() + 10.0f, 4.0f);
}

void StickkyDoseAudioProcessorEditor::resized() {}
