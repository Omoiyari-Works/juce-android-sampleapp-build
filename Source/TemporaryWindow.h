#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

/**
 * 一時的に別のOSウィンドウ(ピア)として表示するコンポーネント。
 * addToDesktop()で別ウィンドウにし、破棄時にJUCEのピアが破棄される。
 * FlashMashのLoadingDialogと同じ状況(ピアの生成と破棄)を再現するためのもの。
 */
class TemporaryWindow : public juce::Component {
  public:
    TemporaryWindow() {
        label.setText("Temporary window (separate native window)", juce::dontSendNotification);
        label.setJustificationType(juce::Justification::centred);
        label.setColour(juce::Label::textColourId, juce::Colours::white);
        addAndMakeVisible(label);
    }

    void paint(juce::Graphics& g) override {
        g.fillAll(juce::Colour(0xCC000000));
    }

    void resized() override {
        label.setBounds(getLocalBounds());
    }

  private:
    juce::Label label;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(TemporaryWindow)
};
