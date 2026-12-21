#include "MainComponent.h"
#include <juce_core/juce_core.h>
#include <juce_gui_basics/juce_gui_basics.h>

#if JUCE_ANDROID
#include <jni.h>
#endif

class ReproApplication : public juce::JUCEApplication {
  public:
    ReproApplication() = default;

    const juce::String getApplicationName() override {
        return "KeyboardInsetsRepro";
    }
    const juce::String getApplicationVersion() override {
        return "1.0";
    }
    bool moreThanOneInstanceAllowed() override {
        return true;
    }

    void initialise(const juce::String& /*commandLine*/) override {
        mainWindow = std::make_unique<MainWindow>(getApplicationName());
    }

    void shutdown() override {
        mainWindow.reset();
    }

    void systemRequestedQuit() override {
        quit();
    }

    class MainWindow : public juce::DocumentWindow {
      public:
        explicit MainWindow(juce::String name)
            : DocumentWindow(name, juce::Colours::darkgrey, DocumentWindow::allButtons) {
            setUsingNativeTitleBar(true);
            setContentOwned(new MainComponent(), true);
            setFullScreen(true);
            setVisible(true);
        }

        void closeButtonPressed() override {
            JUCEApplication::getInstance()->systemRequestedQuit();
        }

      private:
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainWindow)
    };

  private:
    std::unique_ptr<MainWindow> mainWindow;
};

START_JUCE_APPLICATION(ReproApplication)

#if JUCE_ANDROID
extern "C" {
// JuceActivity.appOnResume() のネイティブ実装。Push通知が無効なためJUCE側の実装は
// コンパイルされず、空の実装を提供する必要がある（FlashMashと同じ構成）
JNIEXPORT void JNICALL Java_com_rmsl_juce_JuceActivity_appOnResume(JNIEnv*, jobject) {}
}
#endif
