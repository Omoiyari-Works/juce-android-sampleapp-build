#include "MainComponent.h"

namespace {
juce::String toString(const juce::BorderSize<int>& b) {
    return "T" + juce::String(b.getTop()) + " L" + juce::String(b.getLeft()) + " B" + juce::String(b.getBottom())
         + " R" + juce::String(b.getRight());
}
}  // namespace

MainComponent::MainComponent()
    : screenLogger([this](const juce::String& message) { appendToLogView(message); }) {
    instructionLabel.setText(
        "1. Tap the text box (keyboard shows). Note keyboardInsets in the log.\n"
        "2. Close the keyboard.\n"
        "3. Tap 'Open & close a temporary window'.\n"
        "4. Tap the text box again. If keyboardInsets stays B0, the bug is reproduced.\n"
        "5. Tap 'Refresh Displays in 5 s', then tap the text box and wait with the keyboard open.",
        juce::dontSendNotification);
    instructionLabel.setFont(juce::Font(juce::FontOptions(13.0f)));
    instructionLabel.setMinimumHorizontalScale(1.0f);
    addAndMakeVisible(instructionLabel);

    input.setFont(juce::Font(juce::FontOptions(18.0f)));
    input.setTextToShowWhenEmpty("Tap here to show the keyboard", juce::Colours::grey);
    addAndMakeVisible(input);

    temporaryWindowButton.setButtonText("Open & close a temporary window");
    temporaryWindowButton.onClick = [this]() { openAndCloseTemporaryWindow(); };
    addAndMakeVisible(temporaryWindowButton);

    refreshButton.setButtonText("Refresh Displays in 5 s (JUCE internal API)");
    refreshButton.onClick = [this]() { refreshDisplays(); };
    addAndMakeVisible(refreshButton);

    copyLogButton.setButtonText("Copy log");
    copyLogButton.onClick = [this]() { copyLog(); };
    addAndMakeVisible(copyLogButton);

    clearLogButton.setButtonText("Clear log");
    clearLogButton.onClick = [this]() { logView.clear(); };
    addAndMakeVisible(clearLogButton);

    logView.setMultiLine(true, true);
    logView.setReadOnly(true);
    logView.setCaretVisible(false);
    logView.setScrollbarsShown(true);
    logView.setFont(juce::Font(juce::FontOptions(11.0f)));
    addAndMakeVisible(logView);

    // 以降のjuce::Logger::writeToLog()（JUCE内部のログを含む）を画面にも出す
    juce::Logger::setCurrentLogger(&screenLogger);

    startTimer(kPollIntervalMs);
    log("started");
}

MainComponent::~MainComponent() {
    stopTimer();
    juce::Logger::setCurrentLogger(nullptr);
}

void MainComponent::paint(juce::Graphics& g) {
    g.fillAll(juce::Colour(0xFF202020));
}

void MainComponent::resized() {
    auto area = getLocalBounds();
    if (const auto* display = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay())
        area = display->safeAreaInsets.subtractedFrom(area);
    area.reduce(kMargin, kMargin);

    instructionLabel.setBounds(area.removeFromTop(kRowHeight * 2));
    area.removeFromTop(kMargin);
    input.setBounds(area.removeFromTop(kRowHeight));
    area.removeFromTop(kMargin);
    temporaryWindowButton.setBounds(area.removeFromTop(kRowHeight));
    area.removeFromTop(kMargin);
    refreshButton.setBounds(area.removeFromTop(kRowHeight));
    area.removeFromTop(kMargin);

    auto buttonRow = area.removeFromTop(kRowHeight);
    copyLogButton.setBounds(buttonRow.removeFromLeft(buttonRow.getWidth() / 2).reduced(2, 0));
    clearLogButton.setBounds(buttonRow.reduced(2, 0));
    area.removeFromTop(kMargin);

    logView.setBounds(area);
    log("resized " + getLocalBounds().toString());
}

void MainComponent::parentSizeChanged() {
    log("parentSizeChanged");
}

void MainComponent::timerCallback() {
    const auto state = describeDisplayState();
    if (state != lastState) {
        lastState = state;
        log("changed " + state);
    }
}

void MainComponent::openAndCloseTemporaryWindow() {
    log("temporary window: open");
    temporaryWindow = std::make_unique<TemporaryWindow>();
    temporaryWindow->addToDesktop(0);
    temporaryWindow->setBounds(getScreenBounds());
    temporaryWindow->setVisible(true);

    juce::Component::SafePointer<MainComponent> safeThis(this);
    juce::Timer::callAfterDelay(kTemporaryWindowMs, [safeThis]() {
        if (safeThis == nullptr)
            return;
        safeThis->temporaryWindow.reset();
        safeThis->log("temporary window: closed (its peer was destroyed)");
    });
}

void MainComponent::refreshDisplays() {
    // ボタンを押した時点でテキストボックスがフォーカスを失いキーボードが閉じてしまうため、
    // 押した後にテキストボックスをタップしてキーボードを出す時間を取ってから実行する。
    log("refresh: scheduled in " + juce::String(kRefreshDelayMs / 1000) + " s. Tap the text box now and keep the keyboard open");
    juce::Component::SafePointer<MainComponent> safeThis(this);
    juce::Timer::callAfterDelay(kRefreshDelayMs, [safeThis]() {
        if (safeThis == nullptr)
            return;
        // Displays::refresh() はJUCEの内部API(@internal)。getDisplays()はconst参照しか返さないためconstを外す。
        auto& displays = const_cast<juce::Displays&>(juce::Desktop::getInstance().getDisplays());
        const auto before = safeThis->describeDisplayState();
        displays.refresh();
        safeThis->log("refresh: before " + before);
        safeThis->log("refresh: after  " + safeThis->describeDisplayState());
    });
}

void MainComponent::copyLog() {
    juce::SystemClipboard::copyTextToClipboard(logView.getText());
    log("log copied to the clipboard");
}

void MainComponent::log(const juce::String& message) {
    juce::Logger::writeToLog("[Repro] " + message);
}

void MainComponent::appendToLogView(const juce::String& message) {
    const auto line = juce::Time::getCurrentTime().toString(false, true, true, true) + " " + message;
    logView.moveCaretToEnd();
    logView.insertTextAtCaret(line + "\n");
}

juce::String MainComponent::describeDisplayState() const {
    juce::String s;
    if (const auto* d = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay()) {
        s << "keyboardInsets(" << toString(d->keyboardInsets) << ") safeAreaInsets(" << toString(d->safeAreaInsets)
          << ") userBounds(" << d->userBounds.toString() << ")";
    }
    return s;
}
