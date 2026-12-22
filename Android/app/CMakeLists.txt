cmake_minimum_required(VERSION 3.22)

project(keyboard_insets_repro)

# System.loadLibrary("juce_jni") はJUCE同梱のJava.javaに固定されている
set(BINARY_NAME "juce_jni")

# JUCEはgit submoduleで取得済み（リポジトリ直下のJUCE/）。モジュールのみ取り込む。
set(JUCE_MODULES_ONLY ON)
add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../../JUCE" juce)

add_library(${BINARY_NAME} SHARED)

target_compile_options(${BINARY_NAME} PRIVATE "-fsigned-char")

target_include_directories(${BINARY_NAME} PRIVATE
    "${CMAKE_CURRENT_LIST_DIR}/../../Source"
)

target_compile_definitions(${BINARY_NAME} PRIVATE
    JUCE_STANDALONE_APPLICATION=1
    JUCE_WEB_BROWSER=0
    JUCE_ANDROID_API_VERSION=29
)

# JuceActivityのネイティブメソッド(appNewIntent/appOnResume)をJUCEに登録させるため、
# JUCE_PUSH_NOTIFICATIONS_ACTIVITYにActivityのJNIクラスパスを渡す。
# JUCE本体はPush通知有効時にしかjuce_handleNotificationIntentを宣言しないため、
# 宣言を強制インクルードで補い、定義はJucePushNotificationStub.cppで提供する。
target_compile_definitions(${BINARY_NAME} PRIVATE
    JUCE_PUSH_NOTIFICATIONS_ACTIVITY="com/rmsl/juce/JuceActivity"
)
set_source_files_properties(
    "${CMAKE_CURRENT_LIST_DIR}/../../JUCE/modules/juce_gui_basics/juce_gui_basics.cpp"
    PROPERTIES COMPILE_OPTIONS "-include${CMAKE_CURRENT_LIST_DIR}/../../Source/JucePushNotificationStub.h"
)

target_sources(${BINARY_NAME} PRIVATE
    "../../Source/Main.cpp"
    "../../Source/MainComponent.cpp"
    "../../Source/MainComponent.h"
    "../../Source/ScreenLogger.h"
    "../../Source/TemporaryWindow.h"
    "../../Source/JucePushNotificationStub.cpp"
    "../../Source/JucePushNotificationStub.h"
)

target_link_libraries(${BINARY_NAME} PRIVATE
    juce::juce_core
    juce::juce_events
    juce::juce_graphics
    juce::juce_gui_basics
)
