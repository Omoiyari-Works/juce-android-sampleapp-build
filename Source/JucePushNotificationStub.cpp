#include "JucePushNotificationStub.h"

namespace juce
{
    // JUCEのAndroidネイティブ層から呼ばれるスタブ。Push通知は使わないため常にfalseを返す。
    bool juce_handleNotificationIntent (void* /*intentData*/)
    {
        return false;
    }
}
