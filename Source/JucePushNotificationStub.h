#pragma once

namespace juce
{
    // appNewIntent()（JuceActivityNewIntentListener::appNewIntent,
    // juce_Windowing_android.cpp）はこの関数を呼び出すが、JUCE本体では
    // JUCE_PUSH_NOTIFICATIONS が有効な場合のみ宣言・実装される。
    // appNewIntent 自体の登録は独立したマクロ JUCE_PUSH_NOTIFICATIONS_ACTIVITY で
    // 制御されるため、本アプリのように後者だけを有効化する場合は宣言が失われ
    // コンパイルエラーになる（#366）。実際のPush通知APIは有効化せず、この宣言だけを
    // CMakeLists.txt から強制インクルードして補い、定義は
    // JucePushNotificationStub.cpp で提供する。
    bool juce_handleNotificationIntent (void* intentData);
}
