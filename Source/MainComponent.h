#pragma once

#include "ScreenLogger.h"
#include "TemporaryWindow.h"
#include <juce_events/juce_events.h>
#include <juce_gui_basics/juce_gui_basics.h>
#include <memory>

/**
 * JUCEのDisplay::keyboardInsetsがAndroidで更新されなくなる現象の再現用画面。
 * 状態の変化を画面とlogcat(タグJUCE)に出す。
 */
class MainComponent : public juce::Component, private juce::Timer {
  public:
    MainComponent();
    ~MainComponent() override;

    void paint(juce::Graphics& g) override;
    void resized() override;
    void parentSizeChanged() override;

  private:
    void timerCallback() override;

    void openAndCloseTemporaryWindow();
    void refreshDisplays();
    void copyLog();
    void log(const juce::String& message);
    void appendToLogView(const juce::String& message);
    juce::String describeDisplayState() const;

    juce::Label instructionLabel;
    juce::TextEditor input;
    juce::TextButton temporaryWindowButton;
    juce::TextButton refreshButton;
    juce::TextButton copyLogButton;
    juce::TextButton clearLogButton;
    juce::TextEditor logView;

    std::unique_ptr<TemporaryWindow> temporaryWindow;
    ScreenLogger screenLogger;
    juce::String lastState;

    static constexpr int kPollIntervalMs = 100;
    static constexpr int kTemporaryWindowMs = 1500;
    static constexpr int kRefreshDelayMs = 5000;
    static constexpr int kMargin = 8;
    static constexpr int kRowHeight = 48;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainComponent)
};
