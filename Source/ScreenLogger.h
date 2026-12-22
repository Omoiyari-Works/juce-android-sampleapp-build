#pragma once

#include <juce_core/juce_core.h>
#include <juce_events/juce_events.h>
#include <functional>

/**
 * juce::Logger::writeToLog() の出力を、画面のログ表示にも流すロガー。
 * JUCE内部のログ(診断パッチ版の[JuceDiag]など)も画面に出て、Copy logでコピーできるようにする。
 * 元のlogcatへの出力(タグJUCE)も維持する。
 */
class ScreenLogger : public juce::Logger {
  public:
    using Sink = std::function<void(const juce::String&)>;

    explicit ScreenLogger(Sink sinkIn) : sink(std::move(sinkIn)) {}

    void logMessage(const juce::String& message) override {
        juce::Logger::outputDebugString(message);

        if (juce::MessageManager::getInstance()->isThisTheMessageThread()) {
            sink(message);
        } else {
            juce::MessageManager::callAsync([this, message]() { sink(message); });
        }
    }

  private:
    Sink sink;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ScreenLogger)
};
