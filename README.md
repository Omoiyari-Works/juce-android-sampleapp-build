# juce-android-sampleapp-build

JUCE 9.0.7 の素のAndroidサンプルアプリ。FlashMash（https://github.com/Omoiyari-Works/FlashMashApp）で見つかった、
**`juce::Displays::Display::keyboardInsets` がキーボード表示に追従しなくなる現象**が、FlashMash固有ではなく
JUCE側の問題かを切り分けるために作った再現用アプリ。FlashMashのissue #752 が調査の元になっている。

## 何を確かめるか
JUCEは `AndroidComponentPeer` の生成時に Activity の `decorView` へ `OnApplyWindowInsetsListener` を1つ設定し、
**破棄時に無条件で `nullptr` に戻す**（`juce_Windowing_android.cpp` の `AndroidComponentPeer` のコンストラクタ/デストラクタ）。
別ウィンドウ（`addToDesktop`したコンポーネント）を開いて閉じると、メインウィンドウのピアが生きていてもリスナーが外れ、
以降キーボードやシステムバーの変化が `Display` に反映されない、という仮説を検証する。

## 再現手順（アプリ画面にも同じ説明が出る）
1. テキストボックスをタップしてキーボードを出す。ログの `keyboardInsets` に `B...`（0より大きい値）が出る。
2. キーボードを閉じる。
3. 「Open & close a temporary window」を押す（別ウィンドウを1.5秒表示して閉じる）。
4. もう一度テキストボックスをタップしてキーボードを出す。
5. `keyboardInsets` が `B0` のままなら再現。
6. 「Refresh Displays in 5 s (JUCE internal API)」を押し、その後テキストボックスをタップしてキーボードを開いたまま5秒待つ。
   `Displays::refresh()` が実行され、`keyboardInsets` が正しい値になれば、更新が止まっていただけと分かる。
   （ボタンを押すとテキストボックスがフォーカスを失いキーボードが閉じるため、押してからキーボードを出す必要がある）

「Copy log」でログをクリップボードにコピーできる。同じログは logcat（タグ `JUCE`、接頭辞 `[Repro]`）にも出る。

## ビルド
- JUCEは git submodule（`JUCE/`、タグ 9.0.7）。クローン時は `git clone --recurse-submodules` を使う。
- GitHub Actions の `Build APK` が、push と手動実行でdebug APKをビルドする。
  - APKは `latest` プレリリースのアセットとして公開する（ログイン不要）:
    `https://github.com/Omoiyari-Works/juce-android-sampleapp-build/releases/download/latest/keyboard-insets-repro.apk`
  - 手動実行で `apply_diag_patch` を有効にすると、`patches/juce-keyboard-diag.patch` をJUCEに当てて
    `[JuceDiag]` ログ（リスナーの生成・破棄・発火）をlogcatに出す版（`keyboard-insets-repro-diag.apk`）を作る。
- ローカルビルド: Android SDK/NDK 29.0.14206865/CMake 3.22.1 を用意して `cd Android && ./gradlew assembleDebug`。
